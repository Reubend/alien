// [Alien pure view (cpp) | 157 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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

[[nodiscard]] AlVal xa_be_a64_peep_leading_lbl_p(auto xs, auto target_lbl);
[[nodiscard]] AlVal xa_be_a64_peep_pair_ldst_loop(auto xs, auto acc, auto fp_only, auto x16_ok, auto x17_ok);
[[nodiscard]] AlVal xa_be_a64_peep_single_gpr_def_p(auto op);
[[nodiscard]] AlVal xa_be_a64_peep_fpd_src_p(auto r, auto fpd);
[[nodiscard]] AlVal xa_be_a64_post_mids_no_write_p(auto mids, auto wbit);

/// Read-only presence check for `r` in copy alist to avoid allocating when absent.
[[nodiscard]] bool xa_be_a64_peep_al_has_copy_p(int64_t r, XaBeA64RegPairList al) {
  if (al_is_null(al)) {
    return false;
  } else if ((al_head(al_head(al)) == r) || (al_tail(al_head(al)) == r)) {
    return true;
  } else {
    return xa_be_a64_peep_al_has_copy_p(r, al_tail(al));
  }
}

/// Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
[[nodiscard]] XaBeA64RegPairList xa_be_a64_peep_al_del_copy_loop(int64_t r, XaBeA64RegPairList al, int64_t peer, XaBeA64RegPairList acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if ((al_head(p) == r) || (al_tail(p) == r)) {
      const auto other = al_if((al_head(p) == r), [&]() { return al_tail(p); }, [&]() { return al_head(p); });
      if (other == r) {
        return xa_be_a64_peep_al_del_copy_loop(r, al_tail(al), peer, acc);
      } else if (peer < int64_t{0}) {
        return xa_be_a64_peep_al_del_copy_loop(r, al_tail(al), other, acc);
      } else if (other == peer) {
        return xa_be_a64_peep_al_del_copy_loop(r, al_tail(al), peer, acc);
      } else {
        return xa_be_a64_peep_al_del_copy_loop(
          r,
          al_tail(al),
          peer,
          al_cons(al_cons(other, peer), acc)
        );
      }
    } else {
      return xa_be_a64_peep_al_del_copy_loop(r, al_tail(al), peer, al_cons(p, acc));
    }
  }
}

/// Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent.
[[nodiscard]] XaBeA64RegPairList xa_be_a64_peep_al_del_copy(int64_t r, XaBeA64RegPairList al, XaBeA64RegPairList acc) {
  if (al_is_null(acc) && (!(xa_be_a64_peep_al_has_copy_p(r, al)))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_copy_loop(r, al, int64_t{-1}, acc);
  }
}

/// Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent.
[[nodiscard]] bool xa_be_a64_peep_al_has_and_p(int64_t r, auto al) {
  if (al_is_null(al)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto p = al_head(al);
    return ((al_head(p) == r) ||
      (al_head(al_tail(p)) == r) ||
      (al_eq(al_nth(int64_t{1}, al_tail(p)), al_sym("orr-r")) &&
        (al_nth(int64_t{2}, al_tail(p)) == r)));
  }())) {
    return true;
  } else {
    return xa_be_a64_peep_al_has_and_p(r, al_tail(al));
  }
}

/// Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries).
[[nodiscard]] AlVal xa_be_a64_peep_al_del_and_loop(int64_t r, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if ((al_head(p) == r) ||
      (al_head(al_tail(p)) == r) ||
      (al_eq(al_nth(int64_t{1}, al_tail(p)), al_sym("orr-r")) &&
        (al_nth(int64_t{2}, al_tail(p)) == r))) {
      return xa_be_a64_peep_al_del_and_loop(r, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_and_loop(r, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_a64_peep_al_del_and(int64_t r, auto al, auto acc) {
  if (al_is_null(acc) && (!(xa_be_a64_peep_al_has_and_p(r, al)))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_and_loop(r, al, acc);
  }
}

/// Read-only presence check for register `r` in slot cache alist.
[[nodiscard]] bool xa_be_a64_peep_al_has_slot_reg_p(int64_t r, XaBeA64RegPairList al) {
  if (al_is_null(al)) {
    return false;
  } else if (al_tail(al_head(al)) == r) {
    return true;
  } else {
    return xa_be_a64_peep_al_has_slot_reg_p(r, al_tail(al));
  }
}

/// Tail-recursive filter removing slot-cache entries holding register `r`.
[[nodiscard]] XaBeA64RegPairList xa_be_a64_peep_al_del_slot_reg_loop(int64_t r, XaBeA64RegPairList al, XaBeA64RegPairList acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if (al_tail(p) == r) {
      return xa_be_a64_peep_al_del_slot_reg_loop(r, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_slot_reg_loop(r, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent).
[[nodiscard]] XaBeA64RegPairList xa_be_a64_peep_al_del_slot_reg(int64_t r, XaBeA64RegPairList al, XaBeA64RegPairList acc) {
  if (al_is_null(acc) && (!(xa_be_a64_peep_al_has_slot_reg_p(r, al)))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_slot_reg_loop(r, al, acc);
  }
}

/// Read-only presence check for offset `off` in slot cache alist.
template <typename V = AlVal>
[[nodiscard]] bool xa_be_a64_peep_al_has_slot_off_p(int64_t off, XaBeA64Alist<int64_t, V> al) {
  if (al_is_null(al)) {
    return false;
  } else if (al_head(al_head(al)) == off) {
    return true;
  } else {
    return xa_be_a64_peep_al_has_slot_off_p(off, al_tail(al));
  }
}

/// Tail-recursive filter removing slot-cache entries for frame offset `off`.
template <typename V = AlVal>
[[nodiscard]] XaBeA64Alist<int64_t, V> xa_be_a64_peep_al_del_slot_off_loop(int64_t off, XaBeA64Alist<int64_t, V> al, XaBeA64Alist<int64_t, V> acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if (al_head(p) == off) {
      return xa_be_a64_peep_al_del_slot_off_loop(off, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_slot_off_loop(off, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent).
template <typename V = AlVal>
[[nodiscard]] XaBeA64Alist<int64_t, V> xa_be_a64_peep_al_del_slot_off(int64_t off, XaBeA64Alist<int64_t, V> al, XaBeA64Alist<int64_t, V> acc) {
  if (al_is_null(acc) && (!(xa_be_a64_peep_al_has_slot_off_p(off, al)))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_slot_off_loop(off, al, acc);
  }
}

/// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
template <typename V = AlVal>
[[nodiscard]] XaBeA64Alist<int64_t, V> xa_be_a64_peep_al_del_slot_overlap(int64_t off, int64_t w, XaBeA64Alist<int64_t, V> al, XaBeA64Alist<int64_t, V> acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    const auto k = al_head(p);
    if ((al_fx_add(k, w) > off) && (k < al_fx_add(off, w))) {
      return xa_be_a64_peep_al_del_slot_overlap(off, w, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_slot_overlap(off, w, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list.
[[nodiscard]] AlVal xa_be_a64_peep_count_refs(auto xs, auto ref_m) {
  if (al_is_null(xs)) {
    return ref_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      const auto l = al_nth(int64_t{1}, ins);
      return xa_be_a64_peep_count_refs(
        al_tail(xs),
        al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); })
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      const auto l = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_count_refs(
        al_tail(xs),
        al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); })
      );
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
      const auto l = al_nth(int64_t{3}, ins);
      return xa_be_a64_peep_count_refs(
        al_tail(xs),
        al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); })
      );
    } else {
      return xa_be_a64_peep_count_refs(al_tail(xs), ref_m);
    }
  }
}

/// Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_first_nonlbl_tail(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl"))) {
    return xa_be_a64_peep_first_nonlbl_tail(al_tail(xs));
  } else {
    return xs;
  }
}

/// Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
/// `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
[[nodiscard]] AlVal xa_be_a64_peep_build_jmp_map_ex(auto xs, auto jmp_m, auto cond_m, auto has_ft) {
  if (al_is_null(xs)) {
    return al_list(jmp_m, cond_m, has_ft);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto tl = xa_be_a64_peep_first_nonlbl_tail(r1);
      const auto nxt = al_if(al_is_null(tl), [&]() { return nullptr; }, [&]() { return al_head(tl); });
      const auto nop = al_if(al_is_null(nxt), [&]() { return nullptr; }, [&]() { return al_head(nxt); });
      if (al_is_pair(r1) &&
        al_eq(al_head(al_head(r1)), al_sym("lbl")) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1)))) &&
        (!(al_equal(al_nth(int64_t{1}, al_head(r1)), l)))) {
        return xa_be_a64_peep_build_jmp_map_ex(
          r1,
          al_put(jmp_m, l, al_nth(int64_t{1}, al_head(r1))),
          cond_m,
          has_ft
        );
      } else if (al_eq(nop, al_sym("b")) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, nxt))) &&
        (!(al_equal(al_nth(int64_t{1}, nxt), l)))) {
        return xa_be_a64_peep_build_jmp_map_ex(
          r1,
          al_put(jmp_m, l, al_nth(int64_t{1}, nxt)),
          cond_m,
          has_ft
        );
      } else if (al_eq(nop, al_sym("cbz")) || al_eq(nop, al_sym("cbnz"))) {
        const auto aft = al_tail(tl);
        const auto fl = [&]() -> AlVal {
          if (al_is_pair(aft) &&
            al_eq(al_head(al_head(aft)), al_sym("lbl")) &&
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(aft))))) {
            return al_nth(int64_t{1}, al_head(aft));
          } else {
            return nullptr;
          }
        }();
        return xa_be_a64_peep_build_jmp_map_ex(
          r1,
          jmp_m,
          al_put(cond_m, l, al_list(nop, al_nth(int64_t{1}, nxt), nullptr, al_nth(int64_t{2}, nxt), fl)),
          has_ft
        );
      } else if (al_eq(nop, al_sym("tbz")) || al_eq(nop, al_sym("tbnz"))) {
        const auto aft = al_tail(tl);
        const auto fl = [&]() -> AlVal {
          if (al_is_pair(aft) &&
            al_eq(al_head(al_head(aft)), al_sym("lbl")) &&
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(aft))))) {
            return al_nth(int64_t{1}, al_head(aft));
          } else {
            return nullptr;
          }
        }();
        return xa_be_a64_peep_build_jmp_map_ex(
          r1,
          jmp_m,
          al_put(cond_m, l, al_list(
            nop,
            al_nth(int64_t{1}, nxt),
            al_nth(int64_t{2}, nxt),
            al_nth(int64_t{3}, nxt),
            fl
          )),
          has_ft
        );
      } else {
        return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft);
      }
    } else if ((!al_truthy(has_ft)) &&
      al_eq(op, al_sym("b")) &&
      al_truthy(xa_be_a64_peep_leading_lbl_p(r1, al_nth(int64_t{1}, ins)))) {
      return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, true);
    } else {
      return xa_be_a64_peep_build_jmp_map_ex(r1, jmp_m, cond_m, has_ft);
    }
  }
}

/// Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets.
[[nodiscard]] AlVal xa_be_a64_peep_resolve_jmp(auto lbl, auto jmp_m, auto fuel) {
  if (fuel <= int64_t{0}) {
    return lbl;
  } else {
    const auto nxt = al_get(jmp_m, lbl);
    if (al_is_null(nxt) || al_equal(nxt, lbl)) {
      return lbl;
    } else {
      return xa_be_a64_peep_resolve_jmp(nxt, jmp_m, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_thread_cond_tgt(auto op, auto r, auto bit, auto l, auto jmp_m, auto cond_m, auto fuel) {
  if ((fuel <= int64_t{0}) || al_is_null(cond_m) || (!(al_has(cond_m, l)))) {
    return l;
  } else {
    const auto ci = al_get(cond_m, l);
    const auto cop = al_nth(int64_t{0}, ci);
    const auto cr = al_nth(int64_t{1}, ci);
    const auto cbit = al_nth(int64_t{2}, ci);
    const auto ctgt = al_nth(int64_t{3}, ci);
    const auto cfl = al_nth(int64_t{4}, ci);
    if ((!(al_equal(cr, r))) || (!(al_equal(cbit, bit)))) {
      return l;
    } else if (al_eq(op, cop) && al_truthy(xa_be_x64_peep_local_lbl_p(ctgt)) && (!(al_equal(ctgt, l)))) {
      const auto nl = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, ctgt)), [&]() { return xa_be_a64_peep_resolve_jmp(ctgt, jmp_m, int64_t{8}); }, [&]() { return ctgt; });
      if (al_equal(nl, l)) {
        return l;
      } else {
        return xa_be_a64_peep_thread_cond_tgt(
          op,
          r,
          bit,
          nl,
          jmp_m,
          cond_m,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((!al_is_null(cfl)) &&
      (!(al_equal(cfl, l))) &&
      ((al_eq(op, al_sym("cbz")) && al_eq(cop, al_sym("cbnz"))) ||
        (al_eq(op, al_sym("cbnz")) && al_eq(cop, al_sym("cbz"))) ||
        (al_eq(op, al_sym("tbz")) && al_eq(cop, al_sym("tbnz"))) ||
        (al_eq(op, al_sym("tbnz")) && al_eq(cop, al_sym("tbz"))))) {
      const auto nl = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, cfl)), [&]() { return xa_be_a64_peep_resolve_jmp(cfl, jmp_m, int64_t{8}); }, [&]() { return cfl; });
      if (al_equal(nl, l)) {
        return l;
      } else {
        return xa_be_a64_peep_thread_cond_tgt(
          op,
          r,
          bit,
          nl,
          jmp_m,
          cond_m,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else {
      return l;
    }
  }
}

/// Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`.
[[nodiscard]] AlVal xa_be_a64_peep_rewrite_jmps_ex(auto xs, auto jmp_m, auto cond_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("b"))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto nl = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, l)), [&]() { return xa_be_a64_peep_resolve_jmp(l, jmp_m, int64_t{8}); }, [&]() { return l; });
      if (al_truthy(xa_be_a64_peep_leading_lbl_p(r1, nl))) {
        return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, acc);
      } else {
        return xa_be_a64_peep_rewrite_jmps_ex(
          r1,
          jmp_m,
          cond_m,
          al_cons(al_if(al_equal(nl, l), [&]() { return ins; }, [&]() { return al_list(al_sym("b"), nl); }), acc)
        );
      }
    } else if (al_equal(xar_case_k, al_sym("bcond"))) {
      const auto l = al_nth(int64_t{2}, ins);
      const auto nl = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, l)), [&]() { return xa_be_a64_peep_resolve_jmp(l, jmp_m, int64_t{8}); }, [&]() { return l; });
      const auto nins = al_if(al_equal(nl, l), [&]() { return ins; }, [&]() { return al_list(al_sym("bcond"), al_nth(int64_t{1}, ins), nl); });
      return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, al_cons(nins, acc));
    } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto l = al_nth(int64_t{2}, ins);
      const auto l1 = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, l)), [&]() { return xa_be_a64_peep_resolve_jmp(l, jmp_m, int64_t{8}); }, [&]() { return l; });
      const auto nl = xa_be_a64_peep_thread_cond_tgt(op, r, nullptr, l1, jmp_m, cond_m, int64_t{4});
      const auto nins = al_if(al_equal(nl, l), [&]() { return ins; }, [&]() { return al_list(op, r, nl); });
      return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, al_cons(nins, acc));
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto bit = al_nth(int64_t{2}, ins);
      const auto l = al_nth(int64_t{3}, ins);
      const auto l1 = al_if(((!al_is_null(jmp_m)) && al_has(jmp_m, l)), [&]() { return xa_be_a64_peep_resolve_jmp(l, jmp_m, int64_t{8}); }, [&]() { return l; });
      const auto nl = xa_be_a64_peep_thread_cond_tgt(op, r, bit, l1, jmp_m, cond_m, int64_t{4});
      const auto nins = al_if(al_equal(nl, l), [&]() { return ins; }, [&]() { return al_list(op, r, bit, nl); });
      return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, al_cons(nins, acc));
    } else {
      return xa_be_a64_peep_rewrite_jmps_ex(r1, jmp_m, cond_m, al_cons(ins, acc));
    }
  }
}

/// Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`.
[[nodiscard]] AlVal xa_be_a64_peep_thread_jmps(auto ir_list) {
  const auto r = xa_be_a64_peep_build_jmp_map_ex(ir_list, AlMap{}, AlMap{}, nullptr);
  const auto jm = al_nth(int64_t{0}, r);
  const auto cm = al_nth(int64_t{1}, r);
  const auto has_jm = (al_len(jm) > int64_t{0});
  const auto has_cm = (al_len(cm) > int64_t{0});
  if (al_truthy(has_jm) || al_truthy(has_cm) || al_truthy(al_nth(int64_t{2}, r))) {
    return xa_be_a64_peep_rewrite_jmps_ex(
      ir_list,
      al_if(al_truthy(has_jm), [&]() { return jm; }, [&]() { return nullptr; }),
      al_if(al_truthy(has_cm), [&]() { return cm; }, [&]() { return nullptr; }),
      nullptr
    );
  } else {
    return ir_list;
  }
}

/// Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse.
[[nodiscard]] AlVal xa_be_a64_peep_strip_unref_lbls_loop(auto xs, auto ref_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(ref_m, al_nth(int64_t{1}, ins))))) {
      return xa_be_a64_peep_strip_unref_lbls_loop(al_tail(xs), ref_m, acc);
    } else {
      return xa_be_a64_peep_strip_unref_lbls_loop(al_tail(xs), ref_m, al_cons(ins, acc));
    }
  }
}

/// Check whether `xs` contains any unreferenced local `(lbl L)` entry.
[[nodiscard]] AlVal xa_be_a64_peep_has_unref_lbl_p(auto xs, auto ref_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    (!(al_has(ref_m, al_nth(int64_t{1}, al_head(xs)))))) {
    return true;
  } else {
    return xa_be_a64_peep_has_unref_lbl_p(al_tail(xs), ref_m);
  }
}

/// Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path).
[[nodiscard]] AlVal xa_be_a64_peep_strip_unref_lbls(auto xs, auto ref_m) {
  if (al_truthy(xa_be_a64_peep_has_unref_lbl_p(xs, ref_m))) {
    return xa_be_a64_peep_strip_unref_lbls_loop(xs, ref_m, nullptr);
  } else {
    return xs;
  }
}

/// Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`.
[[nodiscard]] AlVal xa_be_a64_peep_skip_unref_lbls(auto xs, auto ref_m) {
  if (al_is_null(xs)) {
    return xs;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    (!(al_has(ref_m, al_nth(int64_t{1}, al_head(xs)))))) {
    return xa_be_a64_peep_skip_unref_lbls(al_tail(xs), ref_m);
  } else {
    return xs;
  }
}

/// Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary.
[[nodiscard]] AlVal xa_be_a64_peep_flag_sink_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`).
[[nodiscard]] AlVal xa_be_a64_peep_flag_reader_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead.
[[nodiscard]] AlVal xa_be_a64_peep_flags_dead_next_p(auto rest, auto flag_m, auto fuel) {
  if (al_is_null(rest)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op))) {
      return true;
    } else if (al_truthy(xa_be_a64_peep_flag_reader_p(op))) {
      return nullptr;
    } else if (al_eq(op, al_sym("b"))) {
      return ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{1}, ins))));
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      if ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{2}, ins)))) {
        return xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      if ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{3}, ins))))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{3}, ins)))) {
        return xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("b-far")) || al_eq(op, al_sym("br"))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
/// Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
[[nodiscard]] AlVal xa_be_a64_peep_flags_dead_blk_p(auto rest, auto flag_m, auto fuel) {
  if (al_is_null(rest) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op))) {
      return true;
    } else if (al_truthy(xa_be_a64_peep_flag_reader_p(op))) {
      return nullptr;
    } else if (al_eq(op, al_sym("b"))) {
      return ((!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))) ||
        ((!al_is_null(flag_m)) && al_has(flag_m, al_nth(int64_t{1}, ins))));
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("br"))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_flags_dead_blk_p(al_tail(rest), flag_m, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_flags_dead_or_jmp(auto rest, auto fuel) {
  if (al_is_null(rest)) {
    return al_sym("dead");
  } else if (fuel <= int64_t{0}) {
    return al_sym("live");
  } else {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_flag_sink_p(op))) {
      return al_sym("dead");
    } else if (al_truthy(xa_be_a64_peep_flag_reader_p(op))) {
      return al_sym("live");
    } else if (al_eq(op, al_sym("b"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return al_cons(al_sym("jmp"), tgt);
      } else {
        return al_sym("dead");
      }
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("br"))) {
      return al_sym("live");
    } else {
      return xa_be_a64_peep_flags_dead_or_jmp(al_tail(rest), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes).
// local
[[nodiscard]] AlVal xa_be_a64_peep_flag_jmp_pass(auto fjmps, auto flag_m, auto rem, auto changed) {
  if (al_is_null(fjmps)) {
    return al_cons(changed, al_cons(flag_m, rem));
  } else {
    const auto pr = al_head(fjmps);
    const auto l = al_head(pr);
    const auto tgt = al_tail(pr);
    if (al_has(flag_m, tgt)) {
      return xa_be_a64_peep_flag_jmp_pass(al_tail(fjmps), al_put(flag_m, l, true), rem, true);
    } else {
      return xa_be_a64_peep_flag_jmp_pass(al_tail(fjmps), flag_m, al_cons(pr, rem), changed);
    }
  }
}

/// Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps.
// local
[[nodiscard]] AlVal xa_be_a64_peep_flag_jmp_resolve(auto fjmps, auto flag_m, auto iters) {
  if (al_is_null(fjmps) || (iters <= int64_t{0})) {
    return flag_m;
  } else {
    const auto r = xa_be_a64_peep_flag_jmp_pass(fjmps, flag_m, nullptr, nullptr);
    if (al_truthy(al_head(r))) {
      return xa_be_a64_peep_flag_jmp_resolve(
        al_tail(al_tail(r)),
        al_head(al_tail(r)),
        al_fx_sub(iters, int64_t{1})
      );
    } else {
      return al_head(al_tail(r));
    }
  }
}

/// Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`.
[[nodiscard]] AlVal xa_be_a64_peep_flags_dead_both_p(auto rest, auto tgt, auto flag_m) {
  return al_and(
    xa_be_a64_peep_flags_dead_next_p(rest, flag_m, int64_t{16}),
    [&]() -> AlVal {
      return ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt));
    }
  );
}

/// Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
/// without reading any caller-saved GPR `x1..x17`.
[[nodiscard]] AlVal xa_be_a64_peep_ret1_body_p(auto xs, auto seen_clr, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ret"))) {
      return seen_clr;
    } else if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
    } else if (al_equal(xar_case_k, al_sym("str-x"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), true, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{0})) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
      if ((al_equal(al_nth(int64_t{1}, ins), int64_t{0}) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{0})) ||
        (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
          (al_nth(int64_t{1}, ins) <= int64_t{28}))) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
      if (al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
        (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
        (al_nth(int64_t{1}, ins) <= int64_t{28}) &&
        (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
        (al_nth(int64_t{2}, ins) <= int64_t{28})) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
      if (al_equal(al_nth((al_eq(op, al_sym("ldp-d-off")) ? int64_t{3} : int64_t{2}), ins), int64_t{29})) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      if ((al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{29})) ||
        (al_equal(al_nth(int64_t{1}, ins), int64_t{0}) &&
          (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
          (al_nth(int64_t{2}, ins) <= int64_t{28}))) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{29}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{30}) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{31})) {
        return xa_be_a64_peep_ret1_body_p(al_tail(xs), seen_clr, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2.
[[nodiscard]] AlVal xa_be_a64_peep_bump_ref(auto ref_m, auto l) {
  const auto c = al_get(ref_m, l);
  if (al_is_null(c)) {
    return al_put(ref_m, l, int64_t{1});
  } else if (c == int64_t{1}) {
    return al_put(ref_m, l, int64_t{2});
  } else {
    return ref_m;
  }
}

/// Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels.
// local
[[nodiscard]] AlVal xa_be_a64_peep_label_info_loop(auto xs, auto ref_m, auto flag_m, auto fjmps, auto ret1_m, auto seen, auto back_m) {
  if (al_is_null(xs)) {
    return al_list(
      ref_m,
      xa_be_a64_peep_flag_jmp_resolve(fjmps, flag_m, int64_t{3}),
      ret1_m,
      back_m
    );
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto fd = xa_be_a64_peep_flags_dead_or_jmp(rest, int64_t{16});
      const auto fm1 = al_if(al_eq(fd, al_sym("dead")), [&]() { return al_put(flag_m, l, true); }, [&]() { return flag_m; });
      const auto fj1 = al_if(al_is_pair(fd), [&]() { return al_cons(al_cons(l, al_tail(fd)), fjmps); }, [&]() { return fjmps; });
      const auto r1m = al_if(al_truthy(xa_be_a64_peep_ret1_body_p(rest, nullptr, int64_t{14})), [&]() { return al_put(ret1_m, l, true); }, [&]() { return ret1_m; });
      return xa_be_a64_peep_label_info_loop(
        rest,
        ref_m,
        fm1,
        fj1,
        r1m,
        al_put(seen, l, true),
        back_m
      );
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      const auto l = al_head(al_tail(ins));
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if((al_has(seen, l) && (!(al_has(back_m, l)))), [&]() { return al_put(back_m, l, true); }, [&]() { return back_m; })
      );
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      const auto l = al_head(al_tail(ins));
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if(al_has(back_m, l), [&]() { return back_m; }, [&]() { return al_put(back_m, l, true); })
      );
    } else if (al_equal(xar_case_k, al_sym("bl"))) {
      const auto l = al_head(al_tail(ins));
      if (al_truthy(xa_be_x64_peep_local_lbl_p(l))) {
        return xa_be_a64_peep_label_info_loop(
          rest,
          xa_be_a64_peep_bump_ref(ref_m, l),
          flag_m,
          fjmps,
          ret1_m,
          seen,
          al_if(al_has(back_m, l), [&]() { return back_m; }, [&]() { return al_put(back_m, l, true); })
        );
      } else {
        return xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m);
      }
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
      const auto l = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if((al_has(seen, l) && (!(al_has(back_m, l)))), [&]() { return al_put(back_m, l, true); }, [&]() { return back_m; })
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      const auto l = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if(al_has(back_m, l), [&]() { return back_m; }, [&]() { return al_put(back_m, l, true); })
      );
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto l = al_nth(int64_t{3}, ins);
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if((al_has(seen, l) && (!(al_has(back_m, l)))), [&]() { return al_put(back_m, l, true); }, [&]() { return back_m; })
      );
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      const auto l = al_nth(int64_t{3}, ins);
      return xa_be_a64_peep_label_info_loop(
        rest,
        xa_be_a64_peep_bump_ref(ref_m, l),
        flag_m,
        fjmps,
        ret1_m,
        seen,
        al_if(al_has(back_m, l), [&]() { return back_m; }, [&]() { return al_put(back_m, l, true); })
      );
    } else {
      return xa_be_a64_peep_label_info_loop(rest, ref_m, flag_m, fjmps, ret1_m, seen, back_m);
    }
  }
}

/// Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
/// single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
[[nodiscard]] AlVal xa_be_a64_peep_label_info_ex(auto xs, auto ref_m, auto flag_m, auto ret1_m, auto seen, auto back_m) {
  return xa_be_a64_peep_label_info_loop(xs, ref_m, flag_m, nullptr, ret1_m, seen, back_m);
}

/// Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
[[nodiscard]] AlVal xa_be_a64_peep_load_rx_info(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x"))) {
    return al_cons(al_sym("ldr-rx"), int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w"))) {
    return al_cons(al_sym("ldr-rw"), int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x"))) {
    return al_cons(al_sym("ldrsw-rx"), int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h"))) {
    return al_cons(al_sym("ldr-rh"), int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x"))) {
    return al_cons(al_sym("ldrsh-rx"), int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b"))) {
    return al_cons(al_sym("ldr-rb"), int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x"))) {
    return al_cons(al_sym("ldrsb-rx"), int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d"))) {
    return al_cons(al_sym("ldr-rd"), int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-s"))) {
    return al_cons(al_sym("ldr-rs"), int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q"))) {
    return al_cons(al_sym("ldr-rq"), int64_t{4});
  } else {
    return nullptr;
  }
}

/// Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
[[nodiscard]] AlVal xa_be_a64_peep_store_rx_info(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
    return al_cons(al_sym("str-rx"), int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w"))) {
    return al_cons(al_sym("str-rw"), int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h"))) {
    return al_cons(al_sym("str-rh"), int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
    return al_cons(al_sym("str-rb"), int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    return al_cons(al_sym("str-rd"), int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s"))) {
    return al_cons(al_sym("str-rs"), int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return al_cons(al_sym("str-rq"), int64_t{4});
  } else {
    return nullptr;
  }
}

/// Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR).
[[nodiscard]] AlVal xa_be_a64_peep_fp_rx_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil.
[[nodiscard]] AlVal xa_be_a64_peep_load_wk(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    return al_sym("x");
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w"))) {
    return al_sym("w");
  } else if (al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x"))) {
    return al_sym("sw");
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h"))) {
    return al_sym("h");
  } else if (al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x"))) {
    return al_sym("sh");
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b"))) {
    return al_sym("b");
  } else if (al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
    return al_sym("sb");
  } else {
    return nullptr;
  }
}

/// Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_fold_add_load(auto ins, auto ins1) {
  const auto op = al_head(ins);
  const auto rd = al_nth(int64_t{1}, ins);
  const auto base = al_nth(int64_t{2}, ins);
  const auto imm = al_nth(int64_t{3}, ins);
  const auto wk = xa_be_a64_peep_load_wk(al_head(ins1));
  if (al_is_null(wk) ||
    (!(rd < int64_t{31})) ||
    (!(base < int64_t{31})) ||
    (!(al_equal(al_nth(int64_t{1}, ins1), rd))) ||
    (!(al_equal(al_nth(int64_t{2}, ins1), rd)))) {
    return nullptr;
  } else {
    const auto delta = al_if(al_eq(op, al_sym("sub-i")), [&]() { return (int64_t{0} - imm); }, [&]() { return imm; });
    const auto sum = (delta + al_nth(int64_t{3}, ins1));
    const auto sc = xa_be_a64_wk_scale(wk);
    if ((sum >= int64_t{0}) &&
      (sum <= al_fx_mul(int64_t{4095}, sc)) &&
      (al_mod(sum, sc) == int64_t{0})) {
      return al_list(xa_be_a64_ld_scaled_op(wk), rd, base, sum);
    } else if ((sum >= int64_t{-256}) && (sum <= int64_t{255})) {
      return al_list(xa_be_a64_ld_unscaled_op(wk), rd, base, sum);
    } else {
      return nullptr;
    }
  }
}

/// Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`.
[[nodiscard]] AlVal xa_be_a64_peep_invert_br(auto ins, auto tgt) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bcond"))) {
    const auto cc = al_nth(int64_t{1}, ins);
    if (xa_be_a64_cc_code(cc) >= int64_t{14}) {
      return nullptr;
    } else {
      return al_list(al_sym("bcond"), xa_be_a64_invert_cc(cc), tgt);
    }
  } else if (al_equal(xar_case_k, al_sym("cbz"))) {
    return al_list(al_sym("cbnz"), al_nth(int64_t{1}, ins), tgt);
  } else if (al_equal(xar_case_k, al_sym("cbnz"))) {
    return al_list(al_sym("cbz"), al_nth(int64_t{1}, ins), tgt);
  } else if (al_equal(xar_case_k, al_sym("tbz"))) {
    return al_list(al_sym("tbnz"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), tgt);
  } else if (al_equal(xar_case_k, al_sym("tbnz"))) {
    return al_list(al_sym("tbz"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), tgt);
  } else {
    return nullptr;
  }
}

/// Extract the target label of a conditional branch instruction, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_br_tgt(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
    return al_nth(int64_t{2}, ins);
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    return al_nth(int64_t{3}, ins);
  } else {
    return nullptr;
  }
}

/// Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`.
[[nodiscard]] AlVal xa_be_a64_peep_leading_lbl_p(auto xs, auto target_lbl) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (!(al_eq(al_head(al_head(xs)), al_sym("lbl")))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(xs)), target_lbl)) {
    return true;
  } else {
    return xa_be_a64_peep_leading_lbl_p(al_tail(xs), target_lbl);
  }
}

/// Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`.
[[nodiscard]] AlVal xa_be_a64_peep_kills_gpr_p(auto ins, auto d) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-ldr-w")) || al_equal(xar_case_k, al_sym("adr-ldr-h")) || al_equal(xar_case_k, al_sym("adr-ldr-b")) || al_equal(xar_case_k, al_sym("adrp-lbl")) || al_equal(xar_case_k, al_sym("adrp-add-lbl")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return (al_nth(int64_t{1}, ins) == d);
  } else if (al_equal(xar_case_k, al_sym("mov-fp-sp"))) {
    return (d == int64_t{29});
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x"))) {
    return ((al_nth(int64_t{1}, ins) == d) && (!(al_nth(int64_t{2}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return ((al_nth(int64_t{1}, ins) == d) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return ((al_nth(int64_t{1}, ins) == d) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)) &&
      (!(al_nth(int64_t{4}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    return (((al_nth(int64_t{1}, ins) == d) || (al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("adr-str-w")) || al_equal(xar_case_k, al_sym("adr-str-h")) || al_equal(xar_case_k, al_sym("adr-str-b")) || al_equal(xar_case_k, al_sym("adrp-str-lbl"))) {
    return ((al_nth(int64_t{2}, ins) == d) && (!(al_nth(int64_t{1}, ins) == d)));
  } else {
    return nullptr;
  }
}

/// Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_mov_op(auto d, auto s, auto ins1) {
  const auto op1 = al_head(ins1);
  const auto xar_case_k = op1;
  if (al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32"))) {
    if ((al_nth(int64_t{1}, ins1) == d) && (al_nth(int64_t{2}, ins1) == d)) {
      return al_list(op1, d, s);
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x"))) {
    if ((al_nth(int64_t{1}, ins1) == d) && (al_nth(int64_t{2}, ins1) == d)) {
      return al_list(op1, d, s, al_nth(int64_t{3}, ins1));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    if ((al_nth(int64_t{1}, ins1) == d) && (al_nth(int64_t{2}, ins1) == d)) {
      return al_list(op1, d, s, al_nth(int64_t{3}, ins1), al_nth(int64_t{4}, ins1));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32"))) {
    if ((al_nth(int64_t{1}, ins1) == d) &&
      ((al_nth(int64_t{2}, ins1) == d) || (al_nth(int64_t{3}, ins1) == d))) {
      return xa_be_leaf_keep_div_tag(
        ins1,
        al_list(
          op1,
          d,
          al_if((al_nth(int64_t{2}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, ins1); }),
          al_if((al_nth(int64_t{3}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{3}, ins1); })
        )
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    if ((al_nth(int64_t{1}, ins1) == d) &&
      ((al_nth(int64_t{2}, ins1) == d) || (al_nth(int64_t{3}, ins1) == d))) {
      return al_list(
        op1,
        d,
        al_if((al_nth(int64_t{2}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, ins1); }),
        al_if((al_nth(int64_t{3}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{3}, ins1); }),
        al_nth(int64_t{4}, ins1)
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    if ((al_nth(int64_t{1}, ins1) == d) &&
      ((al_nth(int64_t{2}, ins1) == d) ||
        (al_nth(int64_t{3}, ins1) == d) ||
        (al_nth(int64_t{4}, ins1) == d))) {
      return al_list(
        op1,
        d,
        al_if((al_nth(int64_t{2}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, ins1); }),
        al_if((al_nth(int64_t{3}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{3}, ins1); }),
        al_if((al_nth(int64_t{4}, ins1) == d), [&]() { return s; }, [&]() { return al_nth(int64_t{4}, ins1); })
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return true when straight-line instruction `ins` definitely does not read GPR `d`.
[[nodiscard]] AlVal xa_be_a64_peep_not_reads_gpr_p(auto ins, auto d) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-ldr-w")) || al_equal(xar_case_k, al_sym("adr-ldr-h")) || al_equal(xar_case_k, al_sym("adr-ldr-b")) || al_equal(xar_case_k, al_sym("adrp-lbl")) || al_equal(xar_case_k, al_sym("adrp-add-lbl")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mov-fp-sp")) || al_equal(xar_case_k, al_sym("sub-sp")) || al_equal(xar_case_k, al_sym("add-sp"))) {
    return (!(d == int64_t{31}));
  } else if (al_equal(xar_case_k, al_sym("mov-sp-fp"))) {
    return (!(d == int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("sub-sp-r"))) {
    return ((!(d == int64_t{31})) && (!(al_nth(int64_t{1}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return (!(al_nth(int64_t{1}, ins) == d));
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return (!(al_nth(int64_t{2}, ins) == d));
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return (!(al_nth(int64_t{3}, ins) == d));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return ((!(al_nth(int64_t{2}, ins) == d)) && (!(al_nth(int64_t{3}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return ((!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)) &&
      (!(al_nth(int64_t{4}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("adr-str-w")) || al_equal(xar_case_k, al_sym("adr-str-h")) || al_equal(xar_case_k, al_sym("adr-str-b")) || al_equal(xar_case_k, al_sym("adrp-str-lbl"))) {
    return (!(al_nth(int64_t{1}, ins) == d));
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return ((!(al_nth(int64_t{1}, ins) == d)) && (!(al_nth(int64_t{2}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return ((!(al_nth(int64_t{1}, ins) == d)) && (!(al_nth(int64_t{2}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return ((!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return (!(al_nth(int64_t{2}, ins) == d));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
    return ((!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d)));
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return (!(al_nth(int64_t{3}, ins) == d));
  } else {
    return nullptr;
  }
}

/// Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b).
[[nodiscard]] AlVal xa_be_a64_peep_gpr_dead_in_p(auto xs, auto d, auto fuel) {
  const auto tmp_p = ((d >= int64_t{12}) && (d <= int64_t{17}));
  if (al_is_null(xs)) {
    return ((d == int64_t{16}) || (d == int64_t{17}));
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, d))) {
      return true;
    } else if (al_truthy(tmp_p) &&
      (al_eq(op, al_sym("bl")) ||
        al_eq(op, al_sym("ret")) ||
        (al_eq(op, al_sym("b")) &&
          (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))))))) {
      return true;
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, d))) {
      return xa_be_a64_peep_gpr_dead_in_p(al_tail(xs), d, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead.
[[nodiscard]] AlVal xa_be_a64_peep_fold_mov_mem(auto d, auto s, auto ins1, auto rest) {
  if (!((d == int64_t{16}) || (d == int64_t{17}))) {
    return nullptr;
  } else {
    const auto op1 = al_head(ins1);
    const auto xar_case_k = op1;
    if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      if (al_equal(al_nth(int64_t{2}, ins1), d) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, int64_t{4}))) {
        return al_list(op1, al_nth(int64_t{1}, ins1), s, al_nth(int64_t{3}, ins1));
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
      if ((al_equal(al_nth(int64_t{1}, ins1), d) || al_equal(al_nth(int64_t{2}, ins1), d)) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, int64_t{4}))) {
        return al_list(
          op1,
          al_if(al_equal(al_nth(int64_t{1}, ins1), d), [&]() { return s; }, [&]() { return al_nth(int64_t{1}, ins1); }),
          al_if(al_equal(al_nth(int64_t{2}, ins1), d), [&]() { return s; }, [&]() { return al_nth(int64_t{2}, ins1); }),
          al_nth(int64_t{3}, ins1)
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`.
[[nodiscard]] AlVal xa_be_a64_peep_try_retarget(auto ins, auto r1) {
  if (!(al_is_pair(r1) && al_eq(al_head(al_head(r1)), al_sym("mov-rr")) && al_is_pair(al_tail(r1)))) {
    return nullptr;
  } else {
    const auto rd = al_nth(int64_t{1}, ins);
    const auto mv = al_head(r1);
    const auto rd2 = al_nth(int64_t{1}, mv);
    const auto ms = al_nth(int64_t{2}, mv);
    if ((rd < int64_t{31}) &&
      (!(rd == int64_t{29})) &&
      al_equal(ms, rd) &&
      (rd2 < int64_t{31}) &&
      (!(rd2 == int64_t{29})) &&
      (!(rd2 == rd)) &&
      (!(al_truthy(xa_be_a64_in_list_p(
          al_head(ins),
          sexp(al_sym("ldr-x"), al_sym("ldr-w"), al_sym("ldrsw-x"), al_sym("ldr-b"))
        )) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        al_is_int(al_nth(int64_t{3}, ins)) &&
        (al_nth(int64_t{3}, ins) >= int64_t{16}))) &&
      al_truthy(xa_be_a64_peep_kills_gpr_p(al_head(al_tail(r1)), rd))) {
      return al_cons(al_head(ins), al_cons(rd2, al_tail(al_tail(ins))));
    } else {
      return nullptr;
    }
  }
}

/// True when `ins` unconditionally overwrites scalar FP register `d` without reading it.
[[nodiscard]] AlVal xa_be_a64_peep_kills_fpr_p(auto ins, auto d) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s"))) {
    return al_equal(al_nth(int64_t{1}, ins), d);
  } else if (al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd"))) {
    return (al_equal(al_nth(int64_t{1}, ins), d) && (!(al_equal(al_nth(int64_t{2}, ins), d))));
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s"))) {
    return (al_equal(al_nth(int64_t{1}, ins), d) &&
      (!(al_equal(al_nth(int64_t{2}, ins), d))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), d))));
  } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
    return (al_equal(al_nth(int64_t{1}, ins), d) &&
      (!(al_equal(al_nth(int64_t{2}, ins), d))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), d))) &&
      (!(al_equal(al_nth(int64_t{4}, ins), d))));
  } else {
    return nullptr;
  }
}

/// Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed.
[[nodiscard]] AlVal xa_be_a64_peep_try_fp_retarget(auto ins, auto r1) {
  if (!(al_is_pair(r1) && al_is_pair(al_tail(r1)))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto mv = al_head(r1);
    const auto mop = al_head(mv);
    const auto is_d = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcvt-ds"))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    const auto is_s = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcvt-sd"))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    const auto ok_mv = al_or(
      al_and(is_d, [&]() -> AlVal { return al_eq(mop, al_sym("fmov-dd")); }),
      [&]() -> AlVal {
        return al_and(is_s, [&]() -> AlVal { return al_eq(mop, al_sym("fmov-ss")); });
      }
    );
    if (!al_truthy(ok_mv)) {
      return nullptr;
    } else {
      const auto rd = al_nth(int64_t{1}, ins);
      const auto rd2 = al_nth(int64_t{1}, mv);
      const auto ms = al_nth(int64_t{2}, mv);
      if (al_equal(ms, rd) &&
        (!(al_equal(rd2, rd))) &&
        al_truthy(xa_be_a64_peep_kills_fpr_p(al_head(al_tail(r1)), rd))) {
        return al_cons(op, al_cons(rd2, al_tail(al_tail(ins))));
      } else {
        return nullptr;
      }
    }
  }
}

/// Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_add_add(auto ins, auto ins1) {
  const auto op2 = al_head(ins1);
  if (!(al_eq(op2, al_sym("add-i")) || al_eq(op2, al_sym("sub-i")))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto base = al_nth(int64_t{2}, ins);
    if ((!(d < int64_t{29})) ||
      (!(base < int64_t{29})) ||
      (!(al_equal(al_nth(int64_t{1}, ins1), d))) ||
      (!(al_equal(al_nth(int64_t{2}, ins1), d)))) {
      return nullptr;
    } else {
      const auto d1 = al_if(al_eq(al_head(ins), al_sym("sub-i")), [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins)); }, [&]() { return al_nth(int64_t{3}, ins); });
      const auto d2 = al_if(al_eq(op2, al_sym("sub-i")), [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins1)); }, [&]() { return al_nth(int64_t{3}, ins1); });
      const auto tot = al_fx_add(d1, d2);
      if (tot == int64_t{0}) {
        if (d == base) {
          return al_sym("nop");
        } else {
          return al_list(al_sym("mov-rr"), d, base);
        }
      } else if ((tot > int64_t{0}) && (tot <= int64_t{4095})) {
        return al_list(al_sym("add-i"), d, base, tot);
      } else if ((tot < int64_t{0}) && (tot >= int64_t{-4095})) {
        return al_list(al_sym("sub-i"), d, base, al_fx_sub(int64_t{0}, tot));
      } else {
        return nullptr;
      }
    }
  }
}

/// Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_mul_add_ex(auto ins, auto ins1, auto rest) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto op1 = al_head(ins1);
  if ((!(d < int64_t{31})) ||
    (d == int64_t{29}) ||
    (!(al_eq(op1, al_sym("add-r")) || al_eq(op1, al_sym("sub-r"))))) {
    return nullptr;
  } else {
    const auto xd = al_nth(int64_t{1}, ins1);
    const auto a = al_nth(int64_t{2}, ins1);
    const auto b = al_nth(int64_t{3}, ins1);
    if ((!(xd < int64_t{31})) ||
      (xd == int64_t{29}) ||
      (!(al_equal(xd, d) || al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, d, int64_t{16}))))) {
      return nullptr;
    } else if (al_eq(op1, al_sym("add-r"))) {
      if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
        return al_list(al_sym("madd"), xd, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), b);
      } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(al_sym("madd"), xd, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), a);
      } else {
        return nullptr;
      }
    } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
      return al_list(al_sym("msub"), xd, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), a);
    } else {
      return nullptr;
    }
  }
}

/// Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
[[nodiscard]] AlVal xa_be_a64_peep_sh_op(auto op1, auto sk) {
  const auto xar_case_k = op1;
  if (al_equal(xar_case_k, al_sym("add-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("add-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("add-r-lsr");
    } else {
      return al_sym("add-r-asr");
    }
  } else if (al_equal(xar_case_k, al_sym("sub-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("sub-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("sub-r-lsr");
    } else {
      return al_sym("sub-r-asr");
    }
  } else if (al_equal(xar_case_k, al_sym("and-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("and-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("and-r-lsr");
    } else {
      return al_sym("and-r-asr");
    }
  } else if (al_equal(xar_case_k, al_sym("orr-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("orr-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("orr-r-lsr");
    } else {
      return al_sym("orr-r-asr");
    }
  } else if (al_equal(xar_case_k, al_sym("eor-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("eor-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("eor-r-lsr");
    } else {
      return al_sym("eor-r-asr");
    }
  } else {
    return nullptr;
  }
}

/// Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
[[nodiscard]] AlVal xa_be_a64_peep_sh_cmp_op(auto op1, auto sk) {
  const auto xar_case_k = op1;
  if (al_equal(xar_case_k, al_sym("cmp-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("cmp-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("cmp-r-lsr");
    } else {
      return al_sym("cmp-r-asr");
    }
  } else if (al_equal(xar_case_k, al_sym("tst-r"))) {
    const auto xar_case_k_2 = sk;
    if (al_equal(xar_case_k_2, al_sym("lsl"))) {
      return al_sym("tst-r-lsl");
    } else if (al_equal(xar_case_k_2, al_sym("lsr"))) {
      return al_sym("tst-r-lsr");
    } else {
      return al_sym("tst-r-asr");
    }
  } else {
    return nullptr;
  }
}

/// Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten).
[[nodiscard]] AlVal xa_be_a64_peep_fold_shift_alu_core(auto ins, auto ins1, auto d_dead_p) {
  const auto op0 = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto immr = al_nth(int64_t{3}, ins);
  const auto imms = al_nth(int64_t{4}, ins);
  const auto op1 = al_head(ins1);
  const auto sh_info = [&]() -> AlVal {
    if (al_eq(op0, al_sym("ubfm")) && (imms == int64_t{63})) {
      return al_cons(al_sym("lsr"), immr);
    } else if (al_eq(op0, al_sym("sbfm")) && (imms == int64_t{63})) {
      return al_cons(al_sym("asr"), immr);
    } else if (al_eq(op0, al_sym("ubfm")) &&
      (immr >= int64_t{1}) &&
      (imms == al_fx_sub(immr, int64_t{1}))) {
      return al_cons(al_sym("lsl"), al_fx_sub(int64_t{64}, immr));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(sh_info) || (!(d < int64_t{31})) || (d == int64_t{29}) || (!(rn < int64_t{31}))) {
    return nullptr;
  } else {
    const auto mop = xa_be_a64_peep_sh_op(op1, al_head(sh_info));
    if (!al_is_null(mop)) {
      const auto xd = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      if ((xd < int64_t{31}) && (!(xd == int64_t{29})) && (al_equal(xd, d) || al_truthy(d_dead_p))) {
        if (al_eq(op1, al_sym("sub-r")) &&
          al_eq(al_head(sh_info), al_sym("lsl")) &&
          (al_tail(sh_info) == int64_t{2}) &&
          al_equal(a, d) &&
          al_equal(b, rn) &&
          (!(al_equal(d, rn)))) {
          return al_list(al_sym("add-r-lsl"), xd, rn, rn, int64_t{1});
        } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
          return al_list(mop, xd, a, rn, al_tail(sh_info));
        } else if ((!(al_eq(op1, al_sym("sub-r")))) &&
          al_equal(a, d) &&
          (!(al_equal(b, d))) &&
          (b < int64_t{31})) {
          return al_list(mop, xd, b, rn, al_tail(sh_info));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      const auto cop = xa_be_a64_peep_sh_cmp_op(op1, al_head(sh_info));
      if ((!al_is_null(cop)) && al_truthy(d_dead_p)) {
        const auto a = al_nth(int64_t{1}, ins1);
        const auto b = al_nth(int64_t{2}, ins1);
        if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
          return al_list(cop, a, rn, al_tail(sh_info));
        } else if (al_eq(op1, al_sym("tst-r")) && al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
          return al_list(cop, b, rn, al_tail(sh_info));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
/// when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
[[nodiscard]] AlVal xa_be_a64_peep_fold_shift_alu_ex(auto ins, auto ins1, auto rest) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto op1 = al_head(ins1);
  const auto ov = ((!(al_eq(op1, al_sym("cmp-r")))) &&
    (!(al_eq(op1, al_sym("tst-r")))) &&
    al_equal(al_nth(int64_t{1}, ins1), d));
  const auto dead_p = al_or(
    ov,
    [&]() -> AlVal {
      return al_and(
        (d < int64_t{31}),
        [&]() -> AlVal {
          return xa_be_a64_peep_gpr_dead_in_p(rest, d, int64_t{16});
        }
      );
    }
  );
  if (al_truthy(dead_p)) {
    return xa_be_a64_peep_fold_shift_alu_core(ins, ins1, dead_p);
  } else {
    return nullptr;
  }
}

/// Tail-recursive filter removing extension-knowledge entries for register `r`.
[[nodiscard]] AlVal xa_be_a64_peep_al_del_ext_loop(auto r, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if (al_head(p) == r) {
      return xa_be_a64_peep_al_del_ext_loop(r, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_ext_loop(r, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent).
[[nodiscard]] AlVal xa_be_a64_peep_al_del_ext(auto r, auto al, auto acc) {
  if (al_is_null(acc) && (!(al_truthy(xa_be_x64_peep_al_has_slot_off_p(r, al))))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_ext_loop(r, al, acc);
  }
}

/// Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_movz_ext(auto imm, auto hw) {
  if (!(hw == int64_t{0})) {
    return nullptr;
  } else if (imm <= int64_t{1}) {
    return al_cons(al_sym("zext"), int64_t{0});
  } else if (imm <= int64_t{127}) {
    return al_cons(al_sym("zext"), int64_t{6});
  } else if (imm <= int64_t{255}) {
    return al_cons(al_sym("zext"), int64_t{7});
  } else if (imm <= int64_t{32767}) {
    return al_cons(al_sym("zext"), int64_t{14});
  } else {
    return al_cons(al_sym("zext"), int64_t{15});
  }
}

/// Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_movn_ext(auto imm, auto hw) {
  if (!(hw == int64_t{0})) {
    return nullptr;
  } else if (imm <= int64_t{127}) {
    return al_cons(al_sym("sext"), int64_t{7});
  } else if (imm <= int64_t{32767}) {
    return al_cons(al_sym("sext"), int64_t{15});
  } else {
    return al_cons(al_sym("sext"), int64_t{31});
  }
}

/// Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
/// lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
[[nodiscard]] AlVal xa_be_a64_peep_cp_reg(auto r, auto copy_m) {
  if (al_is_null(copy_m) || (!(r < int64_t{31})) || (r == int64_t{29}) || (r == int64_t{9})) {
    return r;
  } else {
    const auto s = xa_air_ra_alist_get_int(r, copy_m);
    if ((!al_is_null(s)) &&
      (s >= int64_t{0}) &&
      (s <= int64_t{28}) &&
      ((r == int64_t{16}) ||
        (r == int64_t{17}) ||
        ((!(s == int64_t{16})) && (!(s == int64_t{17}))))) {
      return s;
    } else {
      return r;
    }
  }
}

/// Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
/// registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
/// save/reload plans keep exact register identity.
[[nodiscard]] AlVal xa_be_a64_peep_copy_prop_fpd(auto ins, auto copy_m, auto fpd) {
  if (al_is_null(copy_m)) {
    return ins;
  } else {
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      const auto s = al_nth(int64_t{2}, ins);
      const auto ns = xa_be_a64_peep_cp_reg(s, copy_m);
      if (ns == s) {
        return ins;
      } else {
        return al_list(al_sym("mov-rr"), al_nth(int64_t{1}, ins), ns);
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(op, na, al_nth(int64_t{2}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(
          al_sym("ccmp-i"),
          na,
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins)
        );
      }
    } else if (al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(op, na, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if ((na == a) && (nb == b)) {
        return ins;
      } else {
        return al_list(op, na, nb);
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if ((na == a) && (nb == b)) {
        return ins;
      } else {
        return al_list(op, na, nb, al_nth(int64_t{3}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("cmp-sp"))) {
      const auto b = al_nth(int64_t{2}, ins);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if (nb == b) {
        return ins;
      } else {
        return al_list(al_sym("cmp-sp"), al_nth(int64_t{1}, ins), nb);
      }
    } else if (al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(op, al_nth(int64_t{1}, ins), na);
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(op, al_nth(int64_t{1}, ins), na, al_nth(int64_t{3}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if (na == a) {
        return ins;
      } else {
        return al_list(
          op,
          al_nth(int64_t{1}, ins),
          na,
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins)
        );
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{3}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if ((na == a) && (nb == b)) {
        return ins;
      } else {
        return xa_be_leaf_keep_div_tag(ins, al_list(op, al_nth(int64_t{1}, ins), na, nb));
      }
    } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{3}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if ((na == a) && (nb == b)) {
        return ins;
      } else {
        return al_list(op, al_nth(int64_t{1}, ins), na, nb, al_nth(int64_t{4}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{3}, ins);
      const auto c = al_nth(int64_t{4}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      const auto nc = xa_be_a64_peep_cp_reg(c, copy_m);
      if ((na == a) && (nb == b) && (nc == c)) {
        return ins;
      } else {
        return al_list(op, al_nth(int64_t{1}, ins), na, nb, nc);
      }
    } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto fp_base = al_or(xa_be_a64_peep_fpd_src_p(b, fpd), [&]() -> AlVal { return (b == int64_t{17}); });
      const auto na = al_if((al_truthy(fp_base) && (!(a == int64_t{17}))), [&]() { return a; }, [&]() { return xa_be_a64_peep_cp_reg(a, copy_m); });
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      if ((na == a) && (nb == b)) {
        return ins;
      } else {
        return al_list(op, na, nb, al_nth(int64_t{3}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto c = al_nth(int64_t{3}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      const auto nb = xa_be_a64_peep_cp_reg(b, copy_m);
      const auto nc = xa_be_a64_peep_cp_reg(c, copy_m);
      if ((na == a) && (nb == b) && (nc == c)) {
        return ins;
      } else {
        return al_list(op, na, nb, nc, al_nth(int64_t{4}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto rd = al_nth(int64_t{2}, ins);
      const auto na = xa_be_a64_peep_cp_reg(a, copy_m);
      if ((na == a) || (na == rd)) {
        return ins;
      } else {
        return al_list(al_sym("adr-str-x"), na, rd, al_nth(int64_t{3}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
      const auto a = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto c = al_nth(int64_t{3}, ins);
      const auto fp_base = al_or(xa_be_a64_peep_fpd_src_p(c, fpd), [&]() -> AlVal { return (c == int64_t{17}); });
      const auto na = al_if((al_truthy(fp_base) && (!(a == int64_t{17}))), [&]() { return a; }, [&]() { return xa_be_a64_peep_cp_reg(a, copy_m); });
      const auto nb = al_if((al_truthy(fp_base) && (!(b == int64_t{17}))), [&]() { return b; }, [&]() { return xa_be_a64_peep_cp_reg(b, copy_m); });
      const auto nc = xa_be_a64_peep_cp_reg(c, copy_m);
      if ((na == a) && (nb == b) && (nc == c)) {
        return ins;
      } else {
        return al_list(al_sym("stp-off"), na, nb, nc, al_nth(int64_t{4}, ins));
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
      const auto c = al_nth(int64_t{3}, ins);
      const auto nc = xa_be_a64_peep_cp_reg(c, copy_m);
      if (nc == c) {
        return ins;
      } else {
        return al_list(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          nc,
          al_nth(int64_t{4}, ins)
        );
      }
    } else {
      return ins;
    }
  }
}

/// Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown.
[[nodiscard]] AlVal xa_be_a64_peep_join_ext(auto ea, auto eb) {
  if (al_is_null(ea) || al_is_null(eb)) {
    return nullptr;
  } else {
    const auto ka = al_head(ea);
    const auto ba = al_tail(ea);
    const auto kb = al_head(eb);
    const auto bb = al_tail(eb);
    if (al_eq(ka, al_sym("zext")) && al_eq(kb, al_sym("zext"))) {
      return al_cons(al_sym("zext"), al_if((ba >= bb), [&]() { return ba; }, [&]() { return bb; }));
    } else if (al_eq(ka, al_sym("sext")) && al_eq(kb, al_sym("sext"))) {
      return al_cons(al_sym("sext"), al_if((ba >= bb), [&]() { return ba; }, [&]() { return bb; }));
    } else {
      const auto bz = al_if(al_eq(ka, al_sym("zext")), [&]() { return ba; }, [&]() { return bb; });
      const auto bs = al_if(al_eq(ka, al_sym("sext")), [&]() { return ba; }, [&]() { return bb; });
      const auto b1 = al_fx_add(bz, int64_t{1});
      if (b1 <= int64_t{63}) {
        return al_cons(al_sym("sext"), al_if((b1 >= bs), [&]() { return b1; }, [&]() { return bs; }));
      } else {
        return nullptr;
      }
    }
  }
}

/// Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`).
[[nodiscard]] AlVal xa_be_a64_peep_reg_ext(auto r, auto ext_m) {
  if (r == int64_t{31}) {
    return al_cons(al_sym("zext"), int64_t{0});
  } else if (al_is_null(ext_m)) {
    return nullptr;
  } else {
    return xa_air_ra_alist_get_int(r, ext_m);
  }
}

/// Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_op_ext(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return al_cons(al_sym("sext"), int64_t{7});
  } else if (al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-rx"))) {
    return al_cons(al_sym("sext"), int64_t{15});
  } else if (al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-rx"))) {
    return al_cons(al_sym("sext"), int64_t{31});
  } else if (al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb"))) {
    return al_cons(al_sym("zext"), int64_t{7});
  } else if (al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh"))) {
    return al_cons(al_sym("zext"), int64_t{15});
  } else if (al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("udiv32"))) {
    return al_cons(al_sym("zext"), int64_t{31});
  } else if (al_equal(xar_case_k, al_sym("clz"))) {
    return al_cons(al_sym("zext"), int64_t{6});
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    return al_cons(al_sym("zext"), int64_t{0});
  } else {
    return nullptr;
  }
}

/// Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension).
[[nodiscard]] AlVal xa_be_a64_peep_ext_redundant_p(auto ext_entry, auto sxt_p, auto imms) {
  if (al_is_null(ext_entry)) {
    return nullptr;
  } else {
    const auto ek = al_head(ext_entry);
    const auto eb = al_tail(ext_entry);
    if (al_truthy(sxt_p)) {
      return ((al_eq(ek, al_sym("sext")) && (eb <= imms)) || (al_eq(ek, al_sym("zext")) && (eb < imms)));
    } else {
      return (al_eq(ek, al_sym("zext")) && (eb <= imms));
    }
  }
}

/// Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil.
[[nodiscard]] AlVal xa_be_a64_peep_mem_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    return al_list(
      al_sym("x"),
      true,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{8}
    );
  } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x"))) {
    return al_list(
      al_sym("x"),
      nullptr,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{8}
    );
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d"))) {
    return al_list(
      al_sym("d"),
      true,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{8}
    );
  } else if (al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d"))) {
    return al_list(
      al_sym("d"),
      nullptr,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{8}
    );
  } else if (al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q"))) {
    return al_list(
      al_sym("q"),
      true,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{16}
    );
  } else if (al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    return al_list(
      al_sym("q"),
      nullptr,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      int64_t{16}
    );
  } else {
    return nullptr;
  }
}

/// Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil.
[[nodiscard]] AlVal xa_be_a64_peep_try_pair_ldst(auto ins0, auto ins1) {
  const auto m0 = xa_be_a64_peep_mem_info(ins0);
  if (al_is_null(m0)) {
    return nullptr;
  } else {
    const auto m1 = xa_be_a64_peep_mem_info(ins1);
    if (al_is_null(m1)) {
      return nullptr;
    } else {
      const auto k0 = al_nth(int64_t{0}, m0);
      const auto ld0 = al_nth(int64_t{1}, m0);
      const auto rt0 = al_nth(int64_t{2}, m0);
      const auto rn0 = al_nth(int64_t{3}, m0);
      const auto o0 = al_nth(int64_t{4}, m0);
      const auto sz = al_nth(int64_t{5}, m0);
      const auto k1 = al_nth(int64_t{0}, m1);
      const auto ld1 = al_nth(int64_t{1}, m1);
      const auto rt1 = al_nth(int64_t{2}, m1);
      const auto rn1 = al_nth(int64_t{3}, m1);
      const auto o1 = al_nth(int64_t{4}, m1);
      if (!(al_eq(k0, k1) && al_eq(ld0, ld1) && (rn0 == rn1))) {
        return nullptr;
      } else {
        const auto fwd = (o1 == al_fx_add(o0, sz));
        const auto rev = ((!al_truthy(fwd)) && (o0 == al_fx_add(o1, sz)));
        if (!(al_truthy(fwd) || al_truthy(rev))) {
          return nullptr;
        } else {
          const auto lo = al_if(al_truthy(fwd), [&]() { return o0; }, [&]() { return o1; });
          const auto rlo = al_if(al_truthy(fwd), [&]() { return rt0; }, [&]() { return rt1; });
          const auto rhi = al_if(al_truthy(fwd), [&]() { return rt1; }, [&]() { return rt0; });
          const auto ok_align = (al_mod(lo, sz) == int64_t{0});
          const auto q = al_if(al_truthy(ok_align), [&]() { return al_div(lo, sz); }, [&]() { return int64_t{999}; });
          const auto ok_range = al_and(
            ok_align,
            [&]() -> AlVal {
              return al_and(
                (q >= int64_t{-64}),
                [&]() -> AlVal {
                  return al_and(
                    (q <= int64_t{63}),
                    [&]() -> AlVal {
                      return al_or(ld0, [&]() -> AlVal { return ((!(rn0 == int64_t{28})) || (lo >= int64_t{232})); });
                    }
                  );
                }
              );
            }
          );
          const auto ok_regs = [&]() -> AlVal {
            if (al_truthy(ld0)) {
              return ((!(rt0 == rt1)) &&
                ((!(al_eq(k0, al_sym("x")))) ||
                  ((rt0 < int64_t{31}) && (rt1 < int64_t{31}) && (!(rt0 == rn0)))));
            } else {
              return true;
            }
          }();
          if (al_truthy(ok_range) && al_truthy(ok_regs)) {
            const auto pop = [&]() -> AlVal {
              const auto xar_case_k = k0;
              if (al_equal(xar_case_k, al_sym("x"))) {
                if (al_truthy(ld0)) {
                  return al_sym("ldp-off");
                } else {
                  return al_sym("stp-off");
                }
              } else if (al_equal(xar_case_k, al_sym("d"))) {
                if (al_truthy(ld0)) {
                  return al_sym("ldp-d-off");
                } else {
                  return al_sym("stp-d-off");
                }
              } else {
                if (al_truthy(ld0)) {
                  return al_sym("ldp-q-off");
                } else {
                  return al_sym("stp-q-off");
                }
              }
            }();
            return al_list(pop, rlo, rhi, rn0, q);
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store.
[[nodiscard]] AlVal xa_be_a64_peep_pure_reg_mid_p(auto mid) {
  const auto op = al_head(mid);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    return ((al_nth(int64_t{1}, mid) < int64_t{31}) && (!(al_nth(int64_t{1}, mid) == int64_t{29})));
  } else {
    return nullptr;
  }
}

/// Check whether pure register op `mid` reads GPR `r`.
[[nodiscard]] AlVal xa_be_a64_peep_mid_reads_p(auto mid, auto r) {
  const auto op = al_head(mid);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    return nullptr;
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return al_equal(al_nth(int64_t{1}, mid), r);
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64"))) {
    return al_equal(al_nth(int64_t{2}, mid), r);
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return (al_equal(al_nth(int64_t{2}, mid), r) ||
      al_equal(al_nth(int64_t{3}, mid), r) ||
      al_equal(al_nth(int64_t{4}, mid), r));
  } else {
    return (al_equal(al_nth(int64_t{2}, mid), r) || al_equal(al_nth(int64_t{3}, mid), r));
  }
}

/// A pure register instruction can cross a load/store only if it preserves the base and transferred value.
// local
[[nodiscard]] AlVal xa_be_a64_peep_mem_cross_p(auto mem, auto mid) {
  const auto d = al_head(al_tail(mid));
  const auto r = al_nth(int64_t{2}, mem);
  return ((!(al_equal(d, al_nth(int64_t{3}, mem)))) &&
    ((!(al_eq(al_head(mem), al_sym("x")))) ||
      ((!(al_equal(d, r))) &&
        ((!(al_truthy(al_nth(int64_t{1}, mem)))) ||
          (!(al_truthy(xa_be_a64_peep_mid_reads_p(mid, r))))))));
}

/// Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fp_mid_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{8},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{8},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{4},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{4},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{2},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{2},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{1},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{1},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{8},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{8},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{4},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{4},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        true,
        al_nth(int64_t{3}, ins),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_nth(int64_t{3}, ins),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        int64_t{-1},
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        true,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("x")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        true,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("stp-d-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}),
        int64_t{16},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        true,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16}),
        int64_t{32},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return al_list(
        nullptr,
        al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16}),
        int64_t{32},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_sym("f")
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access).
// local
[[nodiscard]] AlVal xa_be_a64_peep_mid_can_cross_p(auto mem, auto mid) {
  if (al_truthy(xa_be_a64_peep_pure_reg_mid_p(mid))) {
    return xa_be_a64_peep_mem_cross_p(mem, mid);
  } else if (al_nth(int64_t{3}, mem) == int64_t{29}) {
    const auto fi = xa_be_a64_peep_fp_mid_info(mid);
    if (al_is_null(fi)) {
      return nullptr;
    } else {
      const auto o0 = al_nth(int64_t{4}, mem);
      const auto sz0 = al_nth(int64_t{5}, mem);
      const auto mld = al_nth(int64_t{0}, fi);
      const auto mo = al_nth(int64_t{1}, fi);
      const auto mw = al_nth(int64_t{2}, fi);
      const auto mr1 = al_nth(int64_t{3}, fi);
      const auto mr2 = al_nth(int64_t{4}, fi);
      const auto mk = al_nth(int64_t{5}, fi);
      const auto k0 = (al_eq(al_nth(int64_t{0}, mem), al_sym("x")) ? al_sym("x") : al_sym("f"));
      const auto ld0 = al_nth(int64_t{1}, mem);
      const auto rt0 = al_nth(int64_t{2}, mem);
      return al_and(
        ((al_fx_add(o0, sz0) <= mo) || (al_fx_add(mo, mw) <= o0)),
        [&]() -> AlVal {
          return al_and(
            ((!al_truthy(ld0)) || (!(al_eq(k0, al_sym("x")))) || (!(rt0 == int64_t{29}))),
            [&]() -> AlVal {
              return al_and(
                ((!al_truthy(mld)) ||
                  (!(al_eq(mk, al_sym("x")))) ||
                  ((!(mr1 == int64_t{29})) && (!(mr2 == int64_t{29})))),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_eq(k0, mk))),
                    [&]() -> AlVal {
                      return (al_truthy(ld0) ? ((!(rt0 == mr1)) && (!(rt0 == mr2))) : ((!al_truthy(mld)) || ((!(rt0 == mr1)) && (!(rt0 == mr2)))));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_mid_cand_p(auto m0, auto mid) {
  return al_or(
    xa_be_a64_peep_pure_reg_mid_p(mid),
    [&]() -> AlVal {
      return ((al_nth(int64_t{3}, m0) == int64_t{29}) && (!al_is_null(xa_be_a64_peep_fp_mid_info(mid))));
    }
  );
}

/// Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement).
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_over_one(auto i0, auto m0, auto r1) {
  const auto mid = al_head(r1);
  const auto i2 = al_head(al_tail(r1));
  const auto p = xa_be_a64_peep_try_pair_ldst(i0, i2);
  if (al_is_null(p)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_peep_mid_can_cross_p(m0, mid))) {
    return al_cons(al_tail(al_tail(r1)), al_list(mid, p));
  } else if (al_truthy(xa_be_a64_peep_mid_can_cross_p(xa_be_a64_peep_mem_info(i2), mid))) {
    return al_cons(al_tail(al_tail(r1)), al_list(p, mid));
  } else {
    return nullptr;
  }
}

/// Pair across two middle instructions without swapping the two middle instructions.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_over_two(auto i0, auto m0, auto mid0, auto r2) {
  const auto mid1 = al_head(r2);
  const auto i3 = al_head(al_tail(r2));
  const auto p = xa_be_a64_peep_try_pair_ldst(i0, i3);
  if (al_is_null(p)) {
    return nullptr;
  } else {
    const auto sink0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0);
    const auto m3 = xa_be_a64_peep_mem_info(i3);
    if (al_truthy(sink0) && al_truthy(xa_be_a64_peep_mid_can_cross_p(m0, mid1))) {
      return al_cons(al_tail(al_tail(r2)), al_list(mid0, mid1, p));
    } else if (al_truthy(sink0) && al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid1))) {
      return al_cons(al_tail(al_tail(r2)), al_list(mid0, p, mid1));
    } else if (al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid0)) &&
      al_truthy(xa_be_a64_peep_mid_can_cross_p(m3, mid1))) {
      return al_cons(al_tail(al_tail(r2)), al_list(p, mid0, mid1));
    } else {
      return nullptr;
    }
  }
}

/// Pair across three middle instructions without reordering the middle instructions.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_over_three(auto i0, auto m0, auto mid0, auto mid1, auto r3) {
  const auto mid2 = al_head(r3);
  const auto i4 = al_head(al_tail(r3));
  const auto p = xa_be_a64_peep_try_pair_ldst(i0, i4);
  if (al_is_null(p)) {
    return nullptr;
  } else {
    const auto s0 = xa_be_a64_peep_mid_can_cross_p(m0, mid0);
    const auto s1 = al_and(s0, [&]() -> AlVal { return xa_be_a64_peep_mid_can_cross_p(m0, mid1); });
    const auto s2 = al_and(s1, [&]() -> AlVal { return xa_be_a64_peep_mid_can_cross_p(m0, mid2); });
    const auto m4 = xa_be_a64_peep_mem_info(i4);
    const auto h2 = xa_be_a64_peep_mid_can_cross_p(m4, mid2);
    const auto h1 = al_and(h2, [&]() -> AlVal { return xa_be_a64_peep_mid_can_cross_p(m4, mid1); });
    const auto h0 = al_and(h1, [&]() -> AlVal { return xa_be_a64_peep_mid_can_cross_p(m4, mid0); });
    if (al_truthy(s2)) {
      return al_cons(al_tail(al_tail(r3)), al_list(mid0, mid1, mid2, p));
    } else if (al_truthy(s1) && al_truthy(h2)) {
      return al_cons(al_tail(al_tail(r3)), al_list(mid0, mid1, p, mid2));
    } else if (al_truthy(s0) && al_truthy(h1)) {
      return al_cons(al_tail(al_tail(r3)), al_list(mid0, p, mid1, mid2));
    } else if (al_truthy(h0)) {
      return al_cons(al_tail(al_tail(r3)), al_list(p, mid0, mid1, mid2));
    } else {
      return nullptr;
    }
  }
}

/// Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
/// and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
/// both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_copy16(auto xs, auto x16_ok, auto x17_ok) {
  if (!(al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_tail(al_tail(al_tail(xs)))))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto m0 = xa_be_a64_peep_mem_info(i0);
    const auto m1 = xa_be_a64_peep_mem_info(i1);
    const auto m2 = xa_be_a64_peep_mem_info(i2);
    const auto m3 = xa_be_a64_peep_mem_info(i3);
    const auto treg = al_if((!al_is_null(m0)), [&]() { return al_nth(int64_t{2}, m0); }, [&]() { return int64_t{-1}; });
    const auto otreg = ((treg == int64_t{16}) ? int64_t{17} : int64_t{16});
    const auto ot_ok = al_if((otreg == int64_t{17}), [&]() { return x17_ok; }, [&]() { return x16_ok; });
    if (al_truthy(ot_ok) &&
      ((treg == int64_t{16}) || (treg == int64_t{17})) &&
      (!al_is_null(m0)) &&
      (!al_is_null(m1)) &&
      (!al_is_null(m2)) &&
      (!al_is_null(m3)) &&
      al_eq(al_nth(int64_t{0}, m0), al_sym("x")) &&
      al_truthy(al_nth(int64_t{1}, m0)) &&
      (al_nth(int64_t{2}, m0) == treg) &&
      al_eq(al_nth(int64_t{0}, m1), al_sym("x")) &&
      (!(al_truthy(al_nth(int64_t{1}, m1)))) &&
      (al_nth(int64_t{2}, m1) == treg) &&
      al_eq(al_nth(int64_t{0}, m2), al_sym("x")) &&
      al_truthy(al_nth(int64_t{1}, m2)) &&
      (al_nth(int64_t{2}, m2) == treg) &&
      al_eq(al_nth(int64_t{0}, m3), al_sym("x")) &&
      (!(al_truthy(al_nth(int64_t{1}, m3)))) &&
      (al_nth(int64_t{2}, m3) == treg) &&
      (al_nth(int64_t{3}, m0) == al_nth(int64_t{3}, m2)) &&
      (al_nth(int64_t{3}, m1) == al_nth(int64_t{3}, m3)) &&
      (((al_nth(int64_t{3}, m0) == int64_t{28}) && (al_nth(int64_t{3}, m1) == int64_t{29})) ||
        ((al_nth(int64_t{3}, m0) == int64_t{29}) && (al_nth(int64_t{3}, m1) == int64_t{28})) ||
        ((al_nth(int64_t{3}, m0) == int64_t{29}) &&
          (al_nth(int64_t{3}, m1) == int64_t{29}) &&
          al_truthy([&]() -> AlVal {
            const auto s0 = al_nth(int64_t{4}, m0);
            const auto s1 = al_nth(int64_t{4}, m2);
            const auto d0 = al_nth(int64_t{4}, m1);
            const auto d1 = al_nth(int64_t{4}, m3);
            return (((al_fx_add(s0, int64_t{8}) <= d0) || (al_fx_add(d0, int64_t{8}) <= s0)) &&
              ((al_fx_add(s0, int64_t{8}) <= d1) || (al_fx_add(d1, int64_t{8}) <= s0)) &&
              ((al_fx_add(s1, int64_t{8}) <= d0) || (al_fx_add(d0, int64_t{8}) <= s1)) &&
              ((al_fx_add(s1, int64_t{8}) <= d1) || (al_fx_add(d1, int64_t{8}) <= s1)));
          }())))) {
      const auto s0 = al_nth(int64_t{4}, m0);
      const auto s1 = al_nth(int64_t{4}, m2);
      const auto d0 = al_nth(int64_t{4}, m1);
      const auto d1 = al_nth(int64_t{4}, m3);
      const auto sfwd = (s1 == al_fx_add(s0, int64_t{8}));
      const auto srev = ((!al_truthy(sfwd)) && (s0 == al_fx_add(s1, int64_t{8})));
      const auto dfwd = (d1 == al_fx_add(d0, int64_t{8}));
      const auto drev = ((!al_truthy(dfwd)) && (d0 == al_fx_add(d1, int64_t{8})));
      const auto tail = al_tail(al_tail(al_tail(al_tail(xs))));
      if ((al_truthy(dfwd) || al_truthy(drev)) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{16}, int64_t{8})) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{17}, int64_t{8}))) {
        const auto dlo = al_if(al_truthy(dfwd), [&]() { return d0; }, [&]() { return d1; });
        const auto dq = al_if((al_mod(dlo, int64_t{8}) == int64_t{0}), [&]() { return al_div(dlo, int64_t{8}); }, [&]() { return int64_t{999}; });
        const auto dq_ok = ((dq >= int64_t{-64}) &&
          (dq <= int64_t{63}) &&
          ((!(al_nth(int64_t{3}, m1) == int64_t{28})) || (dlo >= int64_t{232})) &&
          (!((al_nth(int64_t{3}, m1) == int64_t{29}) && (dlo >= int64_t{-16}) && (dlo <= int64_t{8}))));
        if (!al_truthy(dq_ok)) {
          return nullptr;
        } else if (al_truthy(sfwd) || al_truthy(srev)) {
          const auto slo = al_if(al_truthy(sfwd), [&]() { return s0; }, [&]() { return s1; });
          const auto sq = al_if((al_mod(slo, int64_t{8}) == int64_t{0}), [&]() { return al_div(slo, int64_t{8}); }, [&]() { return int64_t{999}; });
          if ((sq >= int64_t{-64}) && (sq <= int64_t{63})) {
            const auto lr0 = (al_truthy(sfwd) ? int64_t{16} : int64_t{17});
            const auto lr1 = (al_truthy(sfwd) ? int64_t{17} : int64_t{16});
            const auto sr0 = (al_truthy(dfwd) ? int64_t{16} : int64_t{17});
            const auto sr1 = (al_truthy(dfwd) ? int64_t{17} : int64_t{16});
            return al_cons(tail, al_list(
              al_list(al_sym("ldp-off"), lr0, lr1, al_nth(int64_t{3}, m0), sq),
              al_list(al_sym("stp-off"), sr0, sr1, al_nth(int64_t{3}, m1), dq)
            ));
          } else {
            return nullptr;
          }
        } else if ((al_nth(int64_t{3}, m0) == int64_t{29}) && (al_nth(int64_t{3}, m1) == int64_t{29})) {
          const auto sr0 = al_if(al_truthy(dfwd), [&]() { return treg; }, [&]() { return otreg; });
          const auto sr1 = al_if(al_truthy(dfwd), [&]() { return otreg; }, [&]() { return treg; });
          const auto ld1 = al_list(al_head(i2), otreg, int64_t{29}, s1);
          return al_cons(tail, al_list(i0, ld1, al_list(al_sym("stp-off"), sr0, sr1, int64_t{29}, dq)));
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

/// Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
/// using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_st2imm(auto xs, auto x17_ok) {
  if (!(al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_tail(al_tail(al_tail(xs)))))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto op0 = al_head(i0);
    const auto op2 = al_head(i2);
    if ((al_eq(op0, al_sym("movz")) || al_eq(op0, al_sym("movn"))) &&
      al_equal(al_nth(int64_t{1}, i0), int64_t{16}) &&
      (al_eq(op2, al_sym("movz")) || al_eq(op2, al_sym("movn"))) &&
      al_equal(al_nth(int64_t{1}, i2), int64_t{16}) &&
      (al_eq(al_head(i1), al_sym("str-x")) || al_eq(al_head(i1), al_sym("stur-x"))) &&
      al_equal(al_nth(int64_t{1}, i1), int64_t{16}) &&
      (al_eq(al_head(i3), al_sym("str-x")) || al_eq(al_head(i3), al_sym("stur-x"))) &&
      al_equal(al_nth(int64_t{1}, i3), int64_t{16})) {
      const auto b = al_nth(int64_t{2}, i1);
      const auto o0 = al_nth(int64_t{3}, i1);
      const auto o1 = al_nth(int64_t{3}, i3);
      const auto fwd = (o1 == al_fx_add(o0, int64_t{8}));
      const auto rev = ((!al_truthy(fwd)) && (o0 == al_fx_add(o1, int64_t{8})));
      const auto lo = al_if(al_truthy(fwd), [&]() { return o0; }, [&]() { return o1; });
      const auto q = al_if(((al_truthy(fwd) || al_truthy(rev)) && (al_mod(lo, int64_t{8}) == int64_t{0})), [&]() { return al_div(lo, int64_t{8}); }, [&]() { return int64_t{999}; });
      const auto tail = al_tail(al_tail(al_tail(al_tail(xs))));
      if ((b == al_nth(int64_t{2}, i3)) &&
        (b < int64_t{31}) &&
        (!(b == int64_t{16})) &&
        (!(b == int64_t{17})) &&
        (al_truthy(fwd) || al_truthy(rev)) &&
        (q >= int64_t{-64}) &&
        (q <= int64_t{63}) &&
        ((!(b == int64_t{28})) || (lo >= int64_t{232})) &&
        (!((b == int64_t{29}) && (lo >= int64_t{-16}) && (lo <= int64_t{8})))) {
        if (al_equal(i0, i2)) {
          return al_cons(tail, al_list(i0, al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, b, q)));
        } else if (al_truthy(x17_ok) &&
          al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{17}, int64_t{8}))) {
          const auto rlo = (al_truthy(fwd) ? int64_t{17} : int64_t{16});
          const auto rhi = (al_truthy(fwd) ? int64_t{16} : int64_t{17});
          return al_cons(tail, al_list(
            al_list(op0, int64_t{17}, al_nth(int64_t{2}, i0), al_nth(int64_t{3}, i0)),
            i2,
            al_list(al_sym("stp-off"), rlo, rhi, b, q)
          ));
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

/// Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
/// When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_at(auto xs, auto fp_only, auto x16_ok, auto x17_ok) {
  const auto i0 = al_head(xs);
  const auto st2 = al_if(al_truthy(fp_only), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_pair_st2imm(xs, x17_ok); });
  if (!al_is_null(st2)) {
    return st2;
  } else {
    const auto m0 = xa_be_a64_peep_mem_info(i0);
    const auto r1 = al_tail(xs);
    if (al_is_null(m0) ||
      al_is_null(r1) ||
      (al_truthy(fp_only) && (!(al_nth(int64_t{3}, m0) == int64_t{29})))) {
      return nullptr;
    } else {
      const auto i1 = al_head(r1);
      const auto r2 = al_tail(r1);
      const auto p = xa_be_a64_peep_try_pair_ldst(i0, i1);
      if (al_truthy(p)) {
        return al_cons(r2, al_list(p));
      } else if ((!al_truthy(fp_only)) && al_truthy(xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok))) {
        return xa_be_a64_peep_pair_copy16(xs, x16_ok, x17_ok);
      } else if ((!al_truthy(fp_only)) && al_truthy(xa_be_a64_pair_gap1_store(xs, x17_ok))) {
        return xa_be_a64_pair_gap1_store(xs, x17_ok);
      } else if (al_is_pair(r2) && al_truthy(xa_be_a64_peep_mid_cand_p(m0, i1))) {
        return al_or(
          xa_be_a64_peep_pair_over_one(i0, m0, r1),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(r2)),
              [&]() -> AlVal {
                return al_and(
                  xa_be_a64_peep_mid_cand_p(m0, al_head(r2)),
                  [&]() -> AlVal {
                    return al_or(
                      xa_be_a64_peep_pair_over_two(i0, m0, i1, r2),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_tail(al_tail(r2))),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_a64_peep_mid_cand_p(m0, al_head(al_tail(r2))),
                              [&]() -> AlVal {
                                return xa_be_a64_peep_pair_over_three(i0, m0, i1, al_head(r2), al_tail(r2));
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
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan for the first pair so pair-free functions can retain their original list.
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_pair_p(auto xs, auto fp_only, auto x16_ok, auto x17_ok) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(xs)),
        [&]() -> AlVal {
          return al_or(
            xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok),
            [&]() -> AlVal {
              return xa_be_a64_peep_has_pair_p(al_tail(xs), fp_only, x16_ok, x17_ok);
            }
          );
        }
      );
    }
  );
}

/// True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_rq_p(auto xs) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_or(
        al_eq(al_head(al_head(xs)), al_sym("ldr-rq")),
        [&]() -> AlVal {
          return al_or(
            al_eq(al_head(al_head(xs)), al_sym("str-rq")),
            [&]() -> AlVal {
              return xa_be_a64_peep_has_rq_p(al_tail(xs));
            }
          );
        }
      );
    }
  );
}

/// Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_a16_kill(auto ks, auto r, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else if (al_equal(al_head(ks), r) || al_equal(al_get(m, al_head(ks)), r)) {
    return xa_be_a64_peep_a16_kill(al_tail(ks), r, al_del(m, al_head(ks)));
  } else {
    return xa_be_a64_peep_a16_kill(al_tail(ks), r, m);
  }
}

/// Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_a16_step(auto ins, auto m) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("add-i")) && al_equal(al_nth(int64_t{3}, ins), int64_t{16})) {
    const auto rd = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto m1 = xa_be_a64_peep_a16_kill(al_map_keys(m), rd, m);
    if ((rd < int64_t{28}) &&
      (rn < int64_t{28}) &&
      (!(rd == rn)) &&
      (!(rd == int64_t{16})) &&
      (!(rn == int64_t{16})) &&
      (!(rd == int64_t{17})) &&
      (!(rn == int64_t{17}))) {
      return al_put(m1, rd, rn);
    } else {
      return m1;
    }
  } else if (al_truthy(xa_be_a64_peep_single_gpr_def_p(op))) {
    return xa_be_a64_peep_a16_kill(al_map_keys(m), al_nth(int64_t{1}, ins), m);
  } else if (al_eq(op, al_sym("ldp-off"))) {
    const auto m1 = xa_be_a64_peep_a16_kill(al_map_keys(m), al_nth(int64_t{1}, ins), m);
    return xa_be_a64_peep_a16_kill(al_map_keys(m1), al_nth(int64_t{2}, ins), m1);
  } else if (al_eq(op, al_sym("ldp-post"))) {
    const auto m1 = xa_be_a64_peep_a16_kill(al_map_keys(m), al_nth(int64_t{1}, ins), m);
    const auto m2 = xa_be_a64_peep_a16_kill(al_map_keys(m1), al_nth(int64_t{2}, ins), m1);
    return xa_be_a64_peep_a16_kill(al_map_keys(m2), al_nth(int64_t{3}, ins), m2);
  } else if (al_eq(op, al_sym("stp-pre"))) {
    return xa_be_a64_peep_a16_kill(al_map_keys(m), al_nth(int64_t{3}, ins), m);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return m;
  } else {
    return AlMap{};
  }
}

/// Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_try_pair_rq(auto i0, auto i1, auto a16) {
  const auto op0 = al_head(i0);
  const auto op1 = al_head(i1);
  if (!(al_eq(op0, op1) &&
    (al_eq(op0, al_sym("ldr-rq")) || al_eq(op0, al_sym("str-rq"))) &&
    (al_nth(int64_t{4}, i0) == int64_t{0}) &&
    (al_nth(int64_t{4}, i1) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto ld_p = al_eq(op0, al_sym("ldr-rq"));
    const auto rt0 = al_nth(int64_t{1}, i0);
    const auto rn0 = al_nth(int64_t{2}, i0);
    const auto rm0 = al_nth(int64_t{3}, i0);
    const auto rt1 = al_nth(int64_t{1}, i1);
    const auto rn1 = al_nth(int64_t{2}, i1);
    const auto rm1 = al_nth(int64_t{3}, i1);
    const auto fwd = (al_has(a16, rm1) && al_equal(al_get(a16, rm1), rm0));
    const auto rev = ((!al_truthy(fwd)) && al_has(a16, rm0) && al_equal(al_get(a16, rm0), rm1));
    const auto boff = al_if(al_truthy(fwd), [&]() { return rm0; }, [&]() { return rm1; });
    const auto rlo = al_if(al_truthy(fwd), [&]() { return rt0; }, [&]() { return rt1; });
    const auto rhi = al_if(al_truthy(fwd), [&]() { return rt1; }, [&]() { return rt0; });
    if ((al_truthy(fwd) || al_truthy(rev)) &&
      (rn0 == rn1) &&
      (rn0 < int64_t{28}) &&
      (!(rn0 == int64_t{16})) &&
      (!(rn0 == int64_t{17})) &&
      (boff < int64_t{28}) &&
      (!(boff == int64_t{16})) &&
      (!(boff == int64_t{17})) &&
      ((!al_truthy(ld_p)) || (!(rt0 == rt1)))) {
      return al_list(
        al_list(al_sym("add-r"), int64_t{16}, rn0, boff),
        al_list(
          (al_truthy(ld_p) ? al_sym("ldp-q-off") : al_sym("stp-q-off")),
          rlo,
          rhi,
          int64_t{16},
          int64_t{0}
        )
      );
    } else {
      return nullptr;
    }
  }
}

/// Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
/// only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_rq_loop(auto xs, auto a16, auto x16_ok, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto i0 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto tail = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto pr = [&]() -> AlVal {
      if (al_is_pair(r1) &&
        (al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{16}, int64_t{16})) ||
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail, x16_ok, int64_t{16})))) {
        return xa_be_a64_peep_try_pair_rq(i0, al_head(r1), a16);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(pr)) {
      return xa_be_a64_peep_pair_rq_loop(tail, a16, x16_ok, xa_rev_prepend(pr, acc));
    } else {
      return xa_be_a64_peep_pair_rq_loop(
        r1,
        xa_be_a64_peep_a16_step(i0, a16),
        x16_ok,
        al_cons(i0, acc)
      );
    }
  }
}

/// True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fpinit_cross_p(auto ins, auto off) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("lbl")) ||
    al_eq(op, al_sym("b")) ||
    al_eq(op, al_sym("b-far")) ||
    al_eq(op, al_sym("bcond")) ||
    al_eq(op, al_sym("bcond-far")) ||
    al_eq(op, al_sym("cbz")) ||
    al_eq(op, al_sym("cbnz")) ||
    al_eq(op, al_sym("cbz-far")) ||
    al_eq(op, al_sym("cbnz-far")) ||
    al_eq(op, al_sym("tbz")) ||
    al_eq(op, al_sym("tbnz")) ||
    al_eq(op, al_sym("tbz-far")) ||
    al_eq(op, al_sym("tbnz-far")) ||
    al_eq(op, al_sym("bl")) ||
    al_eq(op, al_sym("blr")) ||
    al_eq(op, al_sym("br")) ||
    al_eq(op, al_sym("ret")) ||
    al_eq(op, al_sym("brk")) ||
    al_eq(op, al_sym("svc"))) {
    return nullptr;
  } else if (al_eq(op, al_sym("stp-off"))) {
    return al_and(
      (al_nth(int64_t{3}, ins) == int64_t{29}),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto o = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
          return ((al_fx_add(o, int64_t{16}) <= off) || (al_fx_add(off, int64_t{8}) <= o));
        }();
      }
    );
  } else if (al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) {
    return al_and(
      (al_nth(int64_t{2}, ins) == int64_t{29}),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto o = al_nth(int64_t{3}, ins);
          return ((al_fx_add(o, int64_t{8}) <= off) || (al_fx_add(off, int64_t{8}) <= o));
        }();
      }
    );
  } else if (al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) {
    return al_and(
      (al_nth(int64_t{2}, ins) == int64_t{29}),
      [&]() -> AlVal {
        return al_and(
          (!(al_nth(int64_t{1}, ins) == int64_t{29})),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto o = al_nth(int64_t{3}, ins);
              return ((al_fx_add(o, int64_t{8}) <= off) || (al_fx_add(off, int64_t{8}) <= o));
            }();
          }
        );
      }
    );
  } else if (al_eq(op, al_sym("ldp-off"))) {
    return al_and(
      (al_nth(int64_t{3}, ins) == int64_t{29}),
      [&]() -> AlVal {
        return al_and(
          (!(al_nth(int64_t{1}, ins) == int64_t{29})),
          [&]() -> AlVal {
            return al_and(
              (!(al_nth(int64_t{2}, ins) == int64_t{29})),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto o = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
                  return ((al_fx_add(o, int64_t{16}) <= off) || (al_fx_add(off, int64_t{8}) <= o));
                }();
              }
            );
          }
        );
      }
    );
  } else if (al_truthy(xa_be_a64_peep_pure_reg_mid_p(ins))) {
    return (!(al_equal(al_nth(int64_t{1}, ins), int64_t{29})));
  } else {
    return nullptr;
  }
}

/// Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
/// whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fpinit_find(auto xs, auto off, auto fuel, auto written_m, auto pref_rev) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{3}, ins) == off) &&
      al_truthy([&]() -> AlVal {
        const auto rv = al_nth(int64_t{1}, ins);
        return ((rv >= int64_t{0}) &&
          (rv <= int64_t{31}) &&
          (!(rv == int64_t{29})) &&
          (!(al_has(written_m, rv))));
      }())) {
      return al_cons(al_nth(int64_t{1}, ins), xa_rev_prepend(pref_rev, al_tail(xs)));
    } else if (al_truthy(xa_be_a64_peep_fpinit_cross_p(ins, off))) {
      const auto wm1 = [&]() -> AlVal {
        if (al_eq(op, al_sym("ldp-off"))) {
          return al_put(al_put(written_m, al_nth(int64_t{1}, ins), true), al_nth(int64_t{2}, ins), true);
        } else if (al_eq(op, al_sym("ldur-x")) ||
          al_eq(op, al_sym("ldr-x")) ||
          al_truthy(xa_be_a64_peep_single_gpr_def_p(op))) {
          return al_put(written_m, al_nth(int64_t{1}, ins), true);
        } else {
          return written_m;
        }
      }();
      return xa_be_a64_peep_fpinit_find(
        al_tail(xs),
        off,
        al_fx_sub(fuel, int64_t{1}),
        wm1,
        al_cons(ins, pref_rev)
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
/// `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fold_dead_fp_init(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((!al_is_null(acc)) && al_eq(op, al_sym("lbl"))) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk")) ||
      al_eq(op, al_sym("svc"))) {
      return xa_rev_prepend(acc, xs);
    } else if (al_eq(op, al_sym("stp-off")) &&
      (al_nth(int64_t{3}, ins) == int64_t{29}) &&
      ((al_nth(int64_t{1}, ins) == int64_t{16}) || (al_nth(int64_t{2}, ins) == int64_t{16}))) {
      const auto rt1 = al_nth(int64_t{1}, ins);
      const auto rt2 = al_nth(int64_t{2}, ins);
      const auto q = al_nth(int64_t{4}, ins);
      const auto o1 = al_fx_mul(q, int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto h1 = al_if(((rt1 == int64_t{16}) && (o1 < int64_t{-8})), [&]() { return xa_be_a64_peep_fpinit_find(r1, o1, int64_t{16}, AlMap{}, nullptr); }, [&]() { return nullptr; });
      const auto rt1n = al_if(al_is_null(h1), [&]() { return rt1; }, [&]() { return al_head(h1); });
      const auto r1a = al_if(al_is_null(h1), [&]() { return r1; }, [&]() { return al_tail(h1); });
      const auto h2 = al_if(((rt2 == int64_t{16}) && (o2 < int64_t{-8})), [&]() { return xa_be_a64_peep_fpinit_find(r1a, o2, int64_t{16}, AlMap{}, nullptr); }, [&]() { return nullptr; });
      const auto rt2n = al_if(al_is_null(h2), [&]() { return rt2; }, [&]() { return al_head(h2); });
      const auto r1b = al_if(al_is_null(h2), [&]() { return r1a; }, [&]() { return al_tail(h2); });
      if (al_is_null(h1) && al_is_null(h2)) {
        return xa_be_a64_peep_fold_dead_fp_init(r1, al_cons(ins, acc));
      } else {
        return xa_be_a64_peep_fold_dead_fp_init(
          r1b,
          al_cons(al_list(al_sym("stp-off"), rt1n, rt2n, int64_t{29}, q), acc)
        );
      }
    } else {
      return xa_be_a64_peep_fold_dead_fp_init(r1, al_cons(ins, acc));
    }
  }
}

/// True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
/// `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_op_p(auto ins) {
  const auto op = al_head(ins);
  return (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) ||
    al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) ||
    (al_eq(op, al_sym("ldp-off")) &&
      (al_nth(int64_t{3}, ins) == int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{28}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{28})) ||
    ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{28})) ||
    (al_eq(op, al_sym("ldp-d-off")) &&
      (al_nth(int64_t{3}, ins) == int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{15})) ||
    ((al_eq(op, al_sym("ldur-d")) || al_eq(op, al_sym("ldr-d"))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15})) ||
    (al_eq(op, al_sym("add-i")) &&
      (al_nth(int64_t{1}, ins) == int64_t{31}) &&
      (al_nth(int64_t{2}, ins) == int64_t{31})));
}

/// Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_take(auto rev_pref, auto acc, auto n) {
  if (al_is_null(rev_pref) ||
    (n >= int64_t{12}) ||
    (!al_truthy(xa_be_a64_peep_epi_op_p(al_head(rev_pref))))) {
    return al_list(n, acc, rev_pref);
  } else {
    return xa_be_a64_peep_epi_take(
      al_tail(rev_pref),
      al_cons(al_head(rev_pref), acc),
      al_fx_add(n, int64_t{1})
    );
  }
}

/// True when `ins` is a tail-mergeable return or external tail-call terminator.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_term_p(auto ins) {
  const auto op = al_head(ins);
  return (al_eq(op, al_sym("ret")) ||
    (al_eq(op, al_sym("b")) &&
      al_is_str(al_nth(int64_t{1}, ins)) &&
      (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))))));
}

/// True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_const_lbl_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_or(
        al_equal(lbl, "rt_val_t"),
        [&]() -> AlVal {
          return al_or(
            al_equal(lbl, "rt_val_empty_str"),
            [&]() -> AlVal {
              return al_and(
                (al_len(lbl) >= int64_t{5}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto p5 = al_sub(lbl, int64_t{0}, int64_t{5});
                    return (al_equal(p5, "xsym_") || al_equal(p5, "xstr_") || al_equal(p5, "xbig_"));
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

/// True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_mv_store_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return (al_is_pair(ins) &&
      (al_eq(al_head(ins), al_sym("str-x")) || al_eq(al_head(ins), al_sym("stur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{216}));
  }())) {
    return true;
  } else {
    return xa_be_a64_peep_has_mv_store_p(al_tail(xs));
  }
}

/// Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
/// Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_mv_pref(auto rem) {
  const auto s0 = al_head(rem);
  const auto r = al_nth(int64_t{1}, s0);
  const auto r1 = al_tail(rem);
  const auto has_ldr = (al_equal(r, int64_t{16}) &&
    al_is_pair(r1) &&
    (al_equal(al_head(r1), sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0})) ||
      al_equal(al_head(r1), sexp(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{0}))));
  const auto r2 = al_if(al_truthy(has_ldr), [&]() { return al_tail(r1); }, [&]() { return r1; });
  const auto has_cnt = (al_is_pair(r2) &&
    (al_equal(al_head(r2), sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{216})) ||
      al_equal(al_head(r2), sexp(al_sym("stur-x"), int64_t{16}, int64_t{28}, int64_t{216}))));
  const auto r3 = al_if(al_truthy(has_cnt), [&]() { return al_tail(r2); }, [&]() { return r2; });
  const auto has_mov = al_and(
    has_cnt,
    [&]() -> AlVal {
      return (al_is_pair(r3) &&
        al_eq(al_head(al_head(r3)), al_sym("movz")) &&
        al_equal(al_nth(int64_t{1}, al_head(r3)), int64_t{16}) &&
        al_equal(al_nth(int64_t{3}, al_head(r3)), int64_t{0}));
    }
  );
  const auto p0 = al_list(s0);
  const auto p1 = al_if(al_truthy(has_ldr), [&]() { return al_cons(al_head(r1), p0); }, [&]() { return p0; });
  const auto p2 = al_if(al_truthy(has_cnt), [&]() { return al_cons(al_head(r2), p1); }, [&]() { return p1; });
  const auto p3 = al_if(al_truthy(has_mov), [&]() { return al_cons(al_head(r3), p2); }, [&]() { return p2; });
  const auto n = al_fx_add(int64_t{1}, al_fx_add((al_truthy(has_ldr) ? int64_t{1} : int64_t{0}), al_fx_add((al_truthy(has_cnt) ? int64_t{1} : int64_t{0}), (al_truthy(has_mov) ? int64_t{1} : int64_t{0}))));
  return al_cons(n, p3);
}

/// Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
/// returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
/// their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_match(auto term, auto rev_pref, auto has_mv) {
  if (al_is_pair(rev_pref) &&
    al_equal(al_head(rev_pref), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
    const auto tk = xa_be_a64_peep_epi_take(rev_pref, nullptr, int64_t{0});
    const auto n = al_nth(int64_t{0}, tk);
    const auto core = al_nth(int64_t{1}, tk);
    const auto rem = al_nth(int64_t{2}, tk);
    const auto has_clr = (al_is_pair(rem) &&
      al_equal(al_head(rem), sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})));
    const auto is_mv_pub = al_and(
      has_mv,
      [&]() -> AlVal {
        return (al_is_pair(rem) &&
          al_eq(al_head(al_head(rem)), al_sym("str-x")) &&
          al_equal(al_nth(int64_t{2}, al_head(rem)), int64_t{28}) &&
          al_equal(al_nth(int64_t{3}, al_head(rem)), int64_t{224}) &&
          (!(al_equal(al_nth(int64_t{1}, al_head(rem)), int64_t{31}))));
      }
    );
    if (n < int64_t{2}) {
      return nullptr;
    } else if (al_truthy(is_mv_pub)) {
      const auto mv = xa_be_a64_peep_epi_mv_pref(rem);
      return al_list(
        al_fx_add(n, al_head(mv)),
        nullptr,
        al_cons(term, xa_append_fast(al_tail(mv), core))
      );
    } else {
      return al_list(n, has_clr, al_cons(term, core));
    }
  } else if (al_eq(al_head(term), al_sym("ret")) &&
    al_is_pair(rev_pref) &&
    al_equal(al_head(rev_pref), sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})) &&
    al_is_pair(al_tail(rev_pref)) &&
    al_eq(al_head(al_head(al_tail(rev_pref))), al_sym("adr-ldr-x")) &&
    al_equal(al_nth(int64_t{1}, al_head(al_tail(rev_pref))), int64_t{0}) &&
    al_truthy(xa_be_a64_peep_epi_const_lbl_p(al_nth(int64_t{2}, al_head(al_tail(rev_pref)))))) {
    return al_list(
      int64_t{2},
      nullptr,
      al_list(
        term,
        al_head(al_tail(rev_pref)),
        sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
      )
    );
  } else if (al_eq(al_head(term), al_sym("ret")) &&
    al_is_pair(rev_pref) &&
    al_eq(al_head(al_head(rev_pref)), al_sym("adr-ldr-x")) &&
    al_equal(al_nth(int64_t{1}, al_head(rev_pref)), int64_t{0}) &&
    al_truthy(xa_be_a64_peep_epi_const_lbl_p(al_nth(int64_t{2}, al_head(rev_pref))))) {
    return al_list(int64_t{1}, nullptr, al_list(term, al_head(rev_pref)));
  } else {
    return nullptr;
  }
}

/// Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_scan(auto xs, auto rev_pref, auto lbls_m, auto cnt_m, auto order, auto has_mv) {
  if (al_is_null(xs)) {
    return al_list(lbls_m, cnt_m, al_reverse(order));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_peep_epi_scan(
        al_tail(xs),
        nullptr,
        al_put(lbls_m, al_nth(int64_t{1}, ins), true),
        cnt_m,
        order,
        has_mv
      );
    } else if (al_truthy(xa_be_a64_peep_epi_term_p(ins))) {
      const auto mt = xa_be_a64_peep_epi_match(ins, rev_pref, has_mv);
      if (al_is_null(mt)) {
        return xa_be_a64_peep_epi_scan(al_tail(xs), nullptr, lbls_m, cnt_m, order, has_mv);
      } else {
        const auto has_clr = al_nth(int64_t{1}, mt);
        const auto key = al_nth(int64_t{2}, mt);
        const auto prev = al_get(cnt_m, key);
        const auto tot = al_fx_add(al_if(al_is_null(prev), [&]() { return int64_t{0}; }, [&]() { return al_head(prev); }), int64_t{1});
        const auto clr = al_fx_add(al_if(al_is_null(prev), [&]() { return int64_t{0}; }, [&]() { return al_tail(prev); }), (al_truthy(has_clr) ? int64_t{1} : int64_t{0}));
        const auto ord1 = al_if(al_is_null(prev), [&]() { return al_cons(key, order); }, [&]() { return order; });
        return xa_be_a64_peep_epi_scan(
          al_tail(xs),
          nullptr,
          lbls_m,
          al_put(cnt_m, key, al_cons(tot, clr)),
          ord1,
          has_mv
        );
      }
    } else {
      return xa_be_a64_peep_epi_scan(
        al_tail(xs),
        al_cons(ins, rev_pref),
        lbls_m,
        cnt_m,
        order,
        has_mv
      );
    }
  }
}

/// Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_fresh_lbl(auto pfx, auto lbls_m, auto idx) {
  const auto cand = al_cat(pfx, al_str(idx));
  if (al_has(lbls_m, cand)) {
    return xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, al_fx_add(idx, int64_t{1}));
  } else {
    return al_cons(cand, al_fx_add(idx, int64_t{1}));
  }
}

/// Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_plan(auto order, auto cnt_m, auto pfx, auto lbls_m, auto idx, auto plan_m) {
  if (al_is_null(order)) {
    return plan_m;
  } else {
    const auto key = al_head(order);
    const auto cc = al_get(cnt_m, key);
    const auto tot = al_head(cc);
    const auto clr = al_tail(cc);
    if (tot < int64_t{2}) {
      return xa_be_a64_peep_epi_plan(al_tail(order), cnt_m, pfx, lbls_m, idx, plan_m);
    } else {
      const auto f0 = xa_be_a64_peep_epi_fresh_lbl(pfx, lbls_m, idx);
      const auto l0 = al_head(f0);
      const auto lm1 = al_put(lbls_m, l0, true);
      const auto idx1 = al_tail(f0);
      if (clr == tot) {
        return xa_be_a64_peep_epi_plan(
          al_tail(order),
          cnt_m,
          pfx,
          lm1,
          idx1,
          al_put(plan_m, key, al_list(al_sym("clr-only"), l0))
        );
      } else if (clr == int64_t{0}) {
        return xa_be_a64_peep_epi_plan(
          al_tail(order),
          cnt_m,
          pfx,
          lm1,
          idx1,
          al_put(plan_m, key, al_list(al_sym("core-only"), l0))
        );
      } else if (clr == int64_t{1}) {
        return xa_be_a64_peep_epi_plan(
          al_tail(order),
          cnt_m,
          pfx,
          lm1,
          idx1,
          al_put(plan_m, key, al_list(al_sym("one-clr"), l0))
        );
      } else {
        const auto f1 = xa_be_a64_peep_epi_fresh_lbl(pfx, lm1, idx1);
        const auto l1 = al_head(f1);
        return xa_be_a64_peep_epi_plan(
          al_tail(order),
          cnt_m,
          pfx,
          al_put(lm1, l1, true),
          al_tail(f1),
          al_put(plan_m, key, al_list(al_sym("dual"), l0, l1))
        );
      }
    }
  }
}

/// Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_epi_rw(auto xs, auto plan_m, auto emitted_m, auto acc, auto chg, auto has_mv) {
  if (al_is_null(xs)) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto ins = al_head(xs);
    if (al_truthy(xa_be_a64_peep_epi_term_p(ins))) {
      const auto mt = xa_be_a64_peep_epi_match(ins, acc, has_mv);
      const auto plan = al_if(al_is_null(mt), [&]() { return nullptr; }, [&]() { return al_get(plan_m, al_nth(int64_t{2}, mt)); });
      if (al_is_null(plan)) {
        return xa_be_a64_peep_epi_rw(al_tail(xs), plan_m, emitted_m, al_cons(ins, acc), chg, has_mv);
      } else {
        const auto n = al_nth(int64_t{0}, mt);
        const auto has_clr = al_nth(int64_t{1}, mt);
        const auto key = al_nth(int64_t{2}, mt);
        const auto seq = al_tail(key);
        const auto base_core = xa_obj_bss_drop(acc, n);
        const auto base_clr = al_if(al_truthy(has_clr), [&]() { return al_tail(base_core); }, [&]() { return base_core; });
        const auto pk = al_nth(int64_t{0}, plan);
        const auto l0 = al_nth(int64_t{1}, plan);
        const auto done = al_has(emitted_m, key);
        if (al_eq(pk, al_sym("clr-only"))) {
          if (al_truthy(done)) {
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              emitted_m,
              al_cons(al_list(al_sym("b"), l0), base_clr),
              true,
              has_mv
            );
          } else {
            const auto acc1 = al_cons(ins, xa_rev_prepend(
              seq,
              al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), al_cons(al_list(al_sym("lbl"), l0), base_clr))
            ));
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              al_put(emitted_m, key, true),
              acc1,
              true,
              has_mv
            );
          }
        } else if (al_eq(pk, al_sym("core-only"))) {
          if (al_truthy(done)) {
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              emitted_m,
              al_cons(al_list(al_sym("b"), l0), base_core),
              true,
              has_mv
            );
          } else {
            const auto acc1 = al_cons(ins, xa_rev_prepend(seq, al_cons(al_list(al_sym("lbl"), l0), base_core)));
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              al_put(emitted_m, key, true),
              acc1,
              true,
              has_mv
            );
          }
        } else if (al_eq(pk, al_sym("one-clr"))) {
          if (al_truthy(has_clr)) {
            const auto acc1 = al_cons(ins, xa_rev_prepend(seq, al_cons(al_list(al_sym("lbl"), l0), base_core)));
            return xa_be_a64_peep_epi_rw(al_tail(xs), plan_m, emitted_m, acc1, true, has_mv);
          } else {
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              emitted_m,
              al_cons(al_list(al_sym("b"), l0), base_core),
              true,
              has_mv
            );
          }
        } else {
          const auto l1 = al_nth(int64_t{2}, plan);
          if (!al_truthy(has_clr)) {
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              emitted_m,
              al_cons(al_list(al_sym("b"), l1), base_core),
              true,
              has_mv
            );
          } else if (al_truthy(done)) {
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              emitted_m,
              al_cons(al_list(al_sym("b"), l0), base_clr),
              true,
              has_mv
            );
          } else {
            const auto acc1 = al_cons(ins, xa_rev_prepend(
              seq,
              al_cons(al_list(al_sym("lbl"), l1), al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), al_cons(al_list(al_sym("lbl"), l0), base_clr)))
            ));
            return xa_be_a64_peep_epi_rw(
              al_tail(xs),
              plan_m,
              al_put(emitted_m, key, true),
              acc1,
              true,
              has_mv
            );
          }
        }
      }
    } else {
      return xa_be_a64_peep_epi_rw(al_tail(xs), plan_m, emitted_m, al_cons(ins, acc), chg, has_mv);
    }
  }
}

/// Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_retblk_take(auto xs, auto acc, auto n) {
  if (al_is_null(xs) || (n >= int64_t{12})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("ret"))) {
      if (n >= int64_t{1}) {
        return al_cons(al_reverse(al_cons(ins, acc)), al_tail(xs));
      } else {
        return nullptr;
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("bytes")) || al_equal(xar_case_k, al_sym("zeros")) || al_equal(xar_case_k, al_sym("u32")) || al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr")) || al_equal(xar_case_k, al_sym("air-mark"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return nullptr;
    } else {
      return xa_be_a64_peep_retblk_take(al_tail(xs), al_cons(ins, acc), al_fx_add(n, int64_t{1}));
    }
  }
}

/// Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_retblk_scan(auto xs, auto dead_ft, auto nonbr_m, auto seen_m, auto dup_m) {
  if (al_is_null(xs)) {
    return dup_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_truthy(dead_ft) &&
      al_eq(op, al_sym("lbl")) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(nonbr_m, al_nth(int64_t{1}, ins))))) {
      const auto tk = xa_be_a64_peep_retblk_take(r1, nullptr, int64_t{0});
      if (al_is_null(tk)) {
        return xa_be_a64_peep_retblk_scan(r1, nullptr, nonbr_m, seen_m, dup_m);
      } else {
        const auto l = al_nth(int64_t{1}, ins);
        const auto body = al_head(tk);
        const auto first = al_get(seen_m, body);
        if (al_is_null(first)) {
          return xa_be_a64_peep_retblk_scan(al_tail(tk), true, nonbr_m, al_put(seen_m, body, l), dup_m);
        } else {
          return xa_be_a64_peep_retblk_scan(al_tail(tk), true, nonbr_m, seen_m, al_put(dup_m, l, first));
        }
      }
    } else {
      const auto dft1 = (al_eq(op, al_sym("b")) ||
        al_eq(op, al_sym("b-far")) ||
        al_eq(op, al_sym("ret")) ||
        al_eq(op, al_sym("brk")) ||
        al_eq(op, al_sym("br")));
      return xa_be_a64_peep_retblk_scan(r1, dft1, nonbr_m, seen_m, dup_m);
    }
  }
}

/// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks.
// local
[[nodiscard]] AlVal xa_be_a64_peep_retblk_rw(auto xs, auto dup_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("lbl")) && al_has(dup_m, al_nth(int64_t{1}, ins))) {
      const auto tk = xa_be_a64_peep_retblk_take(r1, nullptr, int64_t{0});
      if (al_is_null(tk)) {
        return xa_be_a64_peep_retblk_rw(r1, dup_m, al_cons(ins, acc));
      } else {
        return xa_be_a64_peep_retblk_rw(al_tail(tk), dup_m, acc);
      }
    } else if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{1}, ins));
      return xa_be_a64_peep_retblk_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, hit); }), acc)
      );
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{2}, ins));
      return xa_be_a64_peep_retblk_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, al_nth(int64_t{1}, ins), hit); }), acc)
      );
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{3}, ins));
      return xa_be_a64_peep_retblk_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), hit); }), acc)
      );
    } else {
      return xa_be_a64_peep_retblk_rw(r1, dup_m, al_cons(ins, acc));
    }
  }
}

/// Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns).
// local
[[nodiscard]] AlVal xa_be_a64_peep_dedup_ret_blks(auto xs, auto bp_lbls) {
  if ((xa_be_a64_ir_count_op_loop(xs, al_sym("ret"), int64_t{0}) < int64_t{2}) ||
    al_truthy(xa_be_a64_peep_has_op_p(xs, al_sym("br")))) {
    return xs;
  } else {
    const auto nonbr0 = al_if(al_is_null(bp_lbls), [&]() { return AlMap{}; }, [&]() { return bp_lbls; });
    const auto nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, nonbr0);
    const auto dup_m = xa_be_a64_peep_retblk_scan(xs, nullptr, nonbr_m, AlMap{}, AlMap{});
    if (al_len(dup_m) == int64_t{0}) {
      return xs;
    } else {
      return xa_be_a64_peep_retblk_rw(xs, dup_m, nullptr);
    }
  }
}

/// Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
/// and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_merge_epilogues_bp(auto xs, auto bp_lbls) {
  if ((!(al_is_pair(xs) &&
      al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
      al_is_str(al_head(al_tail(al_head(xs)))))) ||
    al_truthy(xa_be_a64_str_pfx_p(al_head(al_tail(al_head(xs))), "__xat_"))) {
    return xs;
  } else {
    const auto has_mv = xa_be_a64_peep_has_mv_store_p(xs);
    const auto sc = xa_be_a64_peep_epi_scan(xs, nullptr, AlMap{}, AlMap{}, nullptr, has_mv);
    const auto lbls_m = al_nth(int64_t{0}, sc);
    const auto cnt_m = al_nth(int64_t{1}, sc);
    const auto order = al_nth(int64_t{2}, sc);
    const auto xs1 = [&]() -> AlVal {
      if (al_len(cnt_m) == int64_t{0}) {
        return xs;
      } else {
        const auto pfx = al_cat(".Ltm_", al_cat(al_head(al_tail(al_head(xs))), "_"));
        const auto plan_m = xa_be_a64_peep_epi_plan(order, cnt_m, pfx, lbls_m, int64_t{0}, AlMap{});
        if (al_len(plan_m) == int64_t{0}) {
          return xs;
        } else {
          const auto rw = xa_be_a64_peep_epi_rw(xs, plan_m, AlMap{}, nullptr, nullptr, has_mv);
          if (al_truthy(al_head(rw))) {
            return xa_be_a64_peep_strip_dead_blks(xa_be_a64_peep_thread_jmps_bp(al_tail(rw), bp_lbls));
          } else {
            return xs;
          }
        }
      }
    }();
    return xa_be_a64_peep_dedup_ret_blks(xs1, bp_lbls);
  }
}

/// Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
/// Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
[[nodiscard]] AlVal xa_be_a64_peep_pair_ldst_ex_bp(auto xs, auto acc, auto fp_only, auto bp_lbls) {
  const auto ue = al_if(al_truthy(fp_only), [&]() { return int64_t{3}; }, [&]() { return xa_be_a64_peep_regs1617_ue_loop(xs, nullptr, nullptr, int64_t{0}); });
  const auto x16_ok = ((ue & int64_t{1}) == int64_t{0});
  const auto x17_ok = ((ue & int64_t{2}) == int64_t{0});
  const auto xs1 = al_if((al_is_null(acc) && (!(al_truthy(xa_be_a64_peep_has_pair_p(xs, fp_only, x16_ok, x17_ok))))), [&]() { return xs; }, [&]() { return xa_be_a64_peep_pair_ldst_loop(xs, acc, fp_only, x16_ok, x17_ok); });
  const auto xs2 = al_if(((!(al_eq(xs1, xs))) && al_truthy(xa_be_a64_peep_has_pair_p(xs1, fp_only, x16_ok, x17_ok))), [&]() { return xa_be_a64_peep_pair_ldst_loop(xs1, nullptr, fp_only, x16_ok, x17_ok); }, [&]() { return xs1; });
  const auto xs3 = [&]() -> AlVal {
    if ((!al_truthy(fp_only)) && al_truthy(xa_be_a64_peep_has_rq_p(xs2))) {
      return xa_be_a64_peep_pair_rq_loop(
        xs2,
        AlMap{},
        (!(al_truthy(xa_be_a64_peep_x16_ue_p(xs2, nullptr)))),
        nullptr
      );
    } else {
      return xs2;
    }
  }();
  const auto xs4 = al_if(((!al_truthy(fp_only)) && al_is_null(acc)), [&]() { return xa_be_a64_peep_fold_dead_fp_init(xs3, nullptr); }, [&]() { return xs3; });
  if ((!al_truthy(fp_only)) && al_is_null(acc)) {
    return xa_be_a64_peep_merge_epilogues_bp(xs4, bp_lbls);
  } else {
    return xs4;
  }
}

[[nodiscard]] AlVal xa_be_a64_peep_pair_ldst_ex(auto xs, auto acc, auto fp_only) {
  return xa_be_a64_peep_pair_ldst_ex_bp(xs, acc, fp_only, nullptr);
}

/// Emit each replacement in order and advance past its consumed instructions.
// local
[[nodiscard]] AlVal xa_be_a64_peep_pair_ldst_loop(auto xs, auto acc, auto fp_only, auto x16_ok, auto x17_ok) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto paired = xa_be_a64_peep_pair_at(xs, fp_only, x16_ok, x17_ok);
    if (al_is_null(paired)) {
      return xa_be_a64_peep_pair_ldst_loop(
        al_tail(xs),
        al_cons(al_head(xs), acc),
        fp_only,
        x16_ok,
        x17_ok
      );
    } else {
      return xa_be_a64_peep_pair_ldst_loop(
        al_head(paired),
        xa_rev_prepend(al_tail(paired), acc),
        fp_only,
        x16_ok,
        x17_ok
      );
    }
  }
}

/// Return true when opcode `op` defines a single GPR in operand slot 1.
[[nodiscard]] AlVal xa_be_a64_peep_single_gpr_def_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl.
[[nodiscard]] AlVal xa_be_a64_peep_trim_acc_lbl(auto acc, auto lbl) {
  if (al_is_null(acc)) {
    return acc;
  } else {
    const auto p0 = al_head(acc);
    const auto op0 = al_head(p0);
    if (al_eq(op0, al_sym("b")) && al_equal(al_nth(int64_t{1}, p0), lbl)) {
      return xa_be_a64_peep_trim_acc_lbl(al_tail(acc), lbl);
    } else if ((al_eq(op0, al_sym("bcond")) ||
        al_eq(op0, al_sym("cbz")) ||
        al_eq(op0, al_sym("cbnz")) ||
        al_eq(op0, al_sym("tbz")) ||
        al_eq(op0, al_sym("tbnz"))) &&
      al_equal(xa_be_a64_peep_br_tgt(p0), lbl)) {
      return xa_be_a64_peep_trim_acc_lbl(al_tail(acc), lbl);
    } else if (al_eq(op0, al_sym("b")) &&
      al_is_pair(al_tail(acc)) &&
      al_truthy([&]() -> AlVal {
        const auto p1 = al_head(al_tail(acc));
        const auto op1 = al_head(p1);
        return ((al_eq(op1, al_sym("bcond")) ||
            al_eq(op1, al_sym("cbz")) ||
            al_eq(op1, al_sym("cbnz")) ||
            al_eq(op1, al_sym("tbz")) ||
            al_eq(op1, al_sym("tbnz"))) &&
          al_equal(xa_be_a64_peep_br_tgt(p1), lbl));
      }())) {
      const auto inv = xa_be_a64_peep_invert_br(al_head(al_tail(acc)), al_nth(int64_t{1}, p0));
      if (!al_is_null(inv)) {
        return al_cons(inv, al_tail(al_tail(acc)));
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  }
}

/// Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
/// or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_addr_rx(auto ins, auto ins1, auto rest) {
  const auto op = al_head(ins);
  const auto rd = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto rm = al_nth(int64_t{3}, ins);
  const auto sh = al_if(al_eq(op, al_sym("add-r-lsl")), [&]() { return al_nth(int64_t{4}, ins); }, [&]() { return int64_t{0}; });
  if (!((rd < int64_t{31}) &&
    (rn < int64_t{31}) &&
    (rm < int64_t{31}) &&
    (!(rd == int64_t{29})) &&
    al_equal(al_nth(int64_t{2}, ins1), rd) &&
    al_equal(al_nth(int64_t{3}, ins1), int64_t{0}))) {
    return nullptr;
  } else {
    const auto li = xa_be_a64_peep_load_rx_info(al_head(ins1));
    if ((!al_is_null(li)) &&
      al_truthy([&]() -> AlVal {
        if (al_truthy(xa_be_a64_peep_fp_rx_op_p(al_head(li)))) {
          return xa_be_a64_peep_gpr_dead_in_p(rest, rd, int64_t{4});
        } else {
          return al_or(
            al_equal(al_nth(int64_t{1}, ins1), rd),
            [&]() -> AlVal {
              return xa_be_a64_peep_gpr_dead_in_p(rest, rd, int64_t{4});
            }
          );
        }
      }())) {
      if (sh == int64_t{0}) {
        return al_list(al_head(li), al_nth(int64_t{1}, ins1), rn, rm, int64_t{0});
      } else if ((al_tail(li) > int64_t{0}) && (sh == al_tail(li))) {
        return al_list(al_head(li), al_nth(int64_t{1}, ins1), rn, rm, int64_t{1});
      } else {
        return nullptr;
      }
    } else {
      const auto si = xa_be_a64_peep_store_rx_info(al_head(ins1));
      if ((!al_is_null(si)) &&
        (al_truthy(xa_be_a64_peep_fp_rx_op_p(al_head(si))) ||
          (!(al_equal(al_nth(int64_t{1}, ins1), rd)))) &&
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(rest, rd, int64_t{4}))) {
        if (sh == int64_t{0}) {
          return al_list(al_head(si), al_nth(int64_t{1}, ins1), rn, rm, int64_t{0});
        } else if ((al_tail(si) > int64_t{0}) && (sh == al_tail(si))) {
          return al_list(al_head(si), al_nth(int64_t{1}, ins1), rn, rm, int64_t{1});
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_mov_cmp_br(auto d, auto s, auto r1, auto ret1_m) {
  if (!((d >= int64_t{1}) &&
    (d <= int64_t{17}) &&
    al_is_pair(r1) &&
    al_is_pair(al_tail(r1)) &&
    al_is_pair(al_tail(al_tail(r1))))) {
    return nullptr;
  } else {
    const auto ins1 = al_head(r1);
    const auto op1 = al_head(ins1);
    const auto ins2 = al_head(al_tail(r1));
    const auto ins3 = al_head(al_tail(al_tail(r1)));
    if ((al_eq(op1, al_sym("cmp-i")) ||
        al_eq(op1, al_sym("tst-bm")) ||
        al_eq(op1, al_sym("tst-bm0"))) &&
      al_equal(al_nth(int64_t{1}, ins1), d) &&
      al_eq(al_head(ins2), al_sym("bcond")) &&
      al_has(ret1_m, al_nth(int64_t{2}, ins2))) {
      const auto f3 = xa_be_a64_peep_fold_mov_op(d, s, ins3);
      if (al_is_null(f3)) {
        return nullptr;
      } else {
        const auto i1p = al_if(al_eq(op1, al_sym("cmp-i")), [&]() { return al_list(al_sym("cmp-i"), s, al_nth(int64_t{2}, ins1)); }, [&]() { return al_list(op1, s, al_nth(int64_t{2}, ins1), al_nth(int64_t{3}, ins1)); });
        return al_cons(i1p, al_cons(ins2, al_cons(f3, al_tail(al_tail(al_tail(r1))))));
      }
    } else {
      return nullptr;
    }
  }
}

/// Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`.
[[nodiscard]] AlVal xa_be_a64_peep_rt_sv_p(auto lbl) {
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
                              return (al_equal(lbl, "rt_add2") ||
                                al_equal(lbl, "rt_add2_fold") ||
                                al_equal(lbl, "rt_alloc") ||
                                al_equal(lbl, "rt_alloc_slow"));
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
                                al_equal(lbl, "rt_b_map_get_raw") ||
                                al_equal(lbl, "rt_b_map_get_sym_raw") ||
                                al_equal(lbl, "rt_b_map_get_id_sub") ||
                                al_equal(lbl, "rt_b_map_get_str_sub") ||
                                al_equal(lbl, "rt_b_map_has") ||
                                al_equal(lbl, "rt_b_map_del") ||
                                al_equal(lbl, "rt_b_map_keys") ||
                                al_equal(lbl, "rt_b_make_map") ||
                                al_equal(lbl, "rt_b_reverse") ||
                                al_equal(lbl, "rt_b_substring") ||
                                al_equal(lbl, "rt_b_lt") ||
                                al_equal(lbl, "rt_b_gt") ||
                                al_equal(lbl, "rt_b_le") ||
                                al_equal(lbl, "rt_b_ge") ||
                                al_equal(lbl, "rt_b_num_eq") ||
                                al_equal(lbl, "rt_b_char_code_at") ||
                                al_equal(lbl, "rt_b_char_code") ||
                                al_equal(lbl, "rt_b_int") ||
                                al_equal(lbl, "rt_b_string_ref") ||
                                al_equal(lbl, "rt_b_car") ||
                                al_equal(lbl, "rt_b_cdr") ||
                                al_equal(lbl, "rt_b_bytes_concat") ||
                                al_equal(lbl, "rt_b_string_append") ||
                                al_equal(lbl, "rt_b_string_downcase") ||
                                al_equal(lbl, "rt_b_format_sexp") ||
                                al_equal(lbl, "rt_b_str") ||
                                al_equal(lbl, "rt_b_sym") ||
                                al_equal(lbl, "rt_b_len") ||
                                al_equal(lbl, "rt_b_length") ||
                                al_equal(lbl, "rt_b_nth") ||
                                al_equal(lbl, "rt_b_elt") ||
                                al_equal(lbl, "rt_b_member") ||
                                al_equal(lbl, "rt_b_append") ||
                                al_equal(lbl, "rt_b_assoc") ||
                                al_equal(lbl, "rt_b_put"));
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
                              return (al_equal(lbl, "rt_fbip_reverse") || al_equal(lbl, "rt_fbip_map_put"));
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

/// Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected).
[[nodiscard]] AlVal xa_be_a64_peep_csig_kill(auto d, auto cmp_sig) {
  if (al_is_null(cmp_sig) ||
    ((!(d == al_nth(int64_t{1}, cmp_sig))) && (!(d == al_nth(int64_t{2}, cmp_sig))))) {
    return cmp_sig;
  } else {
    return nullptr;
  }
}

/// Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked).
[[nodiscard]] AlVal xa_be_a64_peep_fpd_set(auto d, auto derived_p, auto fpd) {
  const auto bit = xa_be_a64_peep_gbit(d);
  if (al_truthy(derived_p)) {
    return (fpd | bit);
  } else {
    return (fpd ^ (fpd & bit));
  }
}

/// True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_src_p(auto r, auto fpd) {
  return ((r == int64_t{29}) || (!((fpd & xa_be_a64_peep_gbit(r)) == int64_t{0})));
}

/// True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
/// the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
[[nodiscard]] AlVal xa_be_a64_peep_fpd_alu1_p(auto ins, auto op, auto fpd, auto ssm) {
  const auto s = al_nth(int64_t{2}, ins);
  if (!(s == int64_t{29})) {
    return (!((fpd & xa_be_a64_peep_gbit(s)) == int64_t{0}));
  } else if (al_eq(op, al_sym("mov-rr"))) {
    return (int64_t{0} >= ssm);
  } else if (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("adds-i"))) {
    return (al_nth(int64_t{3}, ins) >= ssm);
  } else if (al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("subs-i"))) {
    return (al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins)) >= ssm);
  } else if (al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("adds-i12"))) {
    return (al_fx_mul(al_nth(int64_t{3}, ins), int64_t{4096}) >= ssm);
  } else if (al_eq(op, al_sym("sub-i12")) || al_eq(op, al_sym("subs-i12"))) {
    return (al_fx_sub(int64_t{0}, al_fx_mul(al_nth(int64_t{3}, ins), int64_t{4096})) >= ssm);
  } else {
    return true;
  }
}

/// Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
/// at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_lbl_in(auto env, auto l) {
  const auto in0 = al_get(al_at_c<0>(env), l);
  const auto in = al_if(al_is_null(in0), [&]() { return int64_t{0}; }, [&]() { return in0; });
  const auto addr_p = al_has(al_at_c<3>(env), l);
  const auto in1 = [&]() -> AlVal {
    if (al_truthy(addr_p) ||
      ((!al_truthy(xa_be_x64_peep_local_lbl_p(l))) && (!(al_equal(l, al_at_c<4>(env)))))) {
      return (in | al_at_c<1>(env));
    } else {
      return in;
    }
  }();
  if (al_truthy(addr_p)) {
    return (in1 | al_at_c<2>(env));
  } else {
    return in1;
  }
}

/// Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
/// theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_step(auto ins, auto fpd, auto env, auto ssm) {
  const auto op = al_head(ins);
  const auto esc = al_at_c<5>(env);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    if (al_truthy(esc)) {
      return int64_t{536870911};
    } else {
      return (fpd | xa_be_a64_peep_fpd_lbl_in(env, al_nth(int64_t{1}, ins)));
    }
  } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    return xa_be_a64_peep_fpd_set(
      al_nth(int64_t{1}, ins),
      xa_be_a64_peep_fpd_alu1_p(ins, op, fpd, ssm),
      fpd
    );
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xa_be_a64_peep_fpd_set(
      al_nth(int64_t{1}, ins),
      xa_be_a64_peep_fpd_src_p(al_nth(int64_t{1}, ins), fpd),
      fpd
    );
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg"))) {
    return xa_be_a64_peep_fpd_set(
      al_nth(int64_t{1}, ins),
      al_or(
        xa_be_a64_peep_fpd_src_p(al_nth(int64_t{2}, ins), fpd),
        [&]() -> AlVal {
          return xa_be_a64_peep_fpd_src_p(al_nth(int64_t{3}, ins), fpd);
        }
      ),
      fpd
    );
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return xa_be_a64_peep_fpd_set(
      al_nth(int64_t{1}, ins),
      al_or(
        xa_be_a64_peep_fpd_src_p(al_nth(int64_t{2}, ins), fpd),
        [&]() -> AlVal {
          return al_or(
            xa_be_a64_peep_fpd_src_p(al_nth(int64_t{3}, ins), fpd),
            [&]() -> AlVal {
              return xa_be_a64_peep_fpd_src_p(al_nth(int64_t{4}, ins), fpd);
            }
          );
        }
      ),
      fpd
    );
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return xa_be_a64_peep_fpd_set(al_nth(int64_t{1}, ins), nullptr, fpd);
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return xa_be_a64_peep_fpd_set(al_nth(int64_t{2}, ins), nullptr, fpd);
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return xa_be_a64_peep_fpd_set(al_nth(int64_t{1}, ins), esc, fpd);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xa_be_a64_peep_fpd_set(al_nth(int64_t{2}, ins), esc, fpd);
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    return xa_be_a64_peep_fpd_set(
      al_nth(int64_t{2}, ins),
      esc,
      xa_be_a64_peep_fpd_set(al_nth(int64_t{1}, ins), esc, fpd)
    );
  } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    if (al_truthy(esc)) {
      return (fpd | int64_t{262143});
    } else {
      return (fpd ^ (fpd & int64_t{262143}));
    }
  } else if (al_equal(xar_case_k, al_sym("svc"))) {
    return xa_be_a64_peep_fpd_set(int64_t{0}, esc, fpd);
  } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("zeros")) || al_equal(xar_case_k, al_sym("bytes")) || al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
    return fpd;
  } else {
    return int64_t{536870911};
  }
}

/// True when store `ins` addresses memory through a base or index register that may hold an x29-derived address.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_store_hit_p(auto ins, auto fpd) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return (!((fpd & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}));
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return (!((fpd & (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)))) == int64_t{0}));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return (!((fpd & xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) == int64_t{0}));
  } else {
    return nullptr;
  }
}

/// True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
/// x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_esc_data_p(auto r, auto b, auto fpd) {
  if (!((fpd & xa_be_a64_peep_gbit(r)) == int64_t{0})) {
    return true;
  } else if (!(r == int64_t{29})) {
    return nullptr;
  } else {
    return ((b == int64_t{29}) ||
      (b == int64_t{31}) ||
      (!((fpd & xa_be_a64_peep_gbit(b)) == int64_t{0})));
  }
}

/// True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
/// `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
[[nodiscard]] AlVal xa_be_a64_peep_fpd_escape_p(auto ins, auto fpd) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return xa_be_a64_peep_fpd_esc_data_p(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), fpd);
  } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    return xa_be_a64_peep_fpd_esc_data_p(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), fpd);
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xa_be_a64_peep_fpd_esc_data_p(al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins), fpd);
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
    return al_and(
      (!((al_nth(int64_t{1}, ins) == int64_t{29}) &&
        (al_nth(int64_t{2}, ins) == int64_t{30}) &&
        (al_nth(int64_t{3}, ins) == int64_t{31}))),
      [&]() -> AlVal {
        return al_or(
          xa_be_a64_peep_fpd_esc_data_p(al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins), fpd),
          [&]() -> AlVal {
            return xa_be_a64_peep_fpd_esc_data_p(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), fpd);
          }
        );
      }
    );
  } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("msr-sysreg"))) {
    return xa_be_a64_peep_fpd_src_p(al_nth(int64_t{1}, ins), fpd);
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return xa_be_a64_peep_fpd_src_p(al_nth(int64_t{2}, ins), fpd);
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return xa_be_a64_peep_fpd_src_p(al_nth(int64_t{3}, ins), fpd);
  } else {
    return nullptr;
  }
}

/// Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_addr_lbls(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    return xa_be_a64_peep_fpd_addr_lbls(
      al_tail(xs),
      [&]() -> AlVal {
        const auto xar_case_k = al_head(ins);
        if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
          return al_put(acc, al_nth(int64_t{2}, ins), true);
        } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
          return al_put(acc, al_nth(int64_t{1}, ins), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_join(auto r, auto l, auto fpd) {
  const auto in_m = al_at_c<0>(r);
  const auto old0 = al_get(in_m, l);
  const auto old = al_if(al_is_null(old0), [&]() { return int64_t{0}; }, [&]() { return old0; });
  const auto new_ = (old | fpd);
  if (new_ == old) {
    return r;
  } else {
    return std::vector<AlVal>{al_put(in_m, l, new_), al_at_c<1>(r), al_at_c<2>(r), true};
  }
}

/// One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
/// and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_scan(auto xs, auto fpd, auto env, auto ssm, auto r) {
  if (al_is_null(xs)) {
    return r;
  } else {
    const auto ins = al_head(xs);
    if (al_truthy(xa_be_a64_peep_fpd_escape_p(ins, fpd))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_fpd_scan(
        al_tail(xs),
        xa_be_a64_peep_fpd_step(ins, fpd, env, ssm),
        env,
        ssm,
        [&]() -> AlVal {
          if (fpd == int64_t{0}) {
            return r;
          } else {
            const auto xar_case_k = al_head(ins);
            if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
              return xa_be_a64_peep_fpd_join(r, al_nth(int64_t{1}, ins), fpd);
            } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
              return xa_be_a64_peep_fpd_join(r, al_nth(int64_t{2}, ins), fpd);
            } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
              return xa_be_a64_peep_fpd_join(r, al_nth(int64_t{3}, ins), fpd);
            } else if (al_equal(xar_case_k, al_sym("br"))) {
              if ((al_at_c<1>(r) | fpd) == al_at_c<1>(r)) {
                return r;
              } else {
                return std::vector<AlVal>{al_at_c<0>(r), (al_at_c<1>(r) | fpd), al_at_c<2>(r), true};
              }
            } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
              if ((al_at_c<2>(r) | fpd) == al_at_c<2>(r)) {
                return r;
              } else {
                return std::vector<AlVal>{al_at_c<0>(r), al_at_c<1>(r), (al_at_c<2>(r) | fpd), true};
              }
            } else {
              return r;
            }
          }
        }()
      );
    }
  }
}

/// Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
/// for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
[[nodiscard]] AlVal xa_be_a64_peep_fpd_fix(auto xs, auto env, auto ssm, auto iters) {
  const auto r = xa_be_a64_peep_fpd_scan(
    xs,
    int64_t{0},
    env,
    ssm,
    std::vector<AlVal>{al_at_c<0>(env), al_at_c<1>(env), al_at_c<2>(env), nullptr}
  );
  if (al_is_null(r) || (al_truthy(al_at_c<3>(r)) && (iters <= int64_t{0}))) {
    return std::vector<AlVal>{
      AlMap{},
      int64_t{536870911},
      int64_t{536870911},
      al_at_c<3>(env),
      al_at_c<4>(env),
      true,
    };
  } else if (!al_truthy(al_at_c<3>(r))) {
    return env;
  } else {
    return xa_be_a64_peep_fpd_fix(
      xs,
      std::vector<AlVal>{
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_at_c<2>(r),
        al_at_c<3>(env),
        al_at_c<4>(env),
        nullptr,
      },
      ssm,
      al_fx_sub(iters, int64_t{1})
    );
  }
}

/// Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fpd_may_derive_p(auto xs, auto ssm) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("zeros")) || al_equal(xar_case_k, al_sym("bytes")) || al_equal(xar_case_k, al_sym("u64")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
    } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
      if ((al_nth(int64_t{2}, ins) == int64_t{29}) &&
        (al_head(al_tail(ins)) < int64_t{29}) &&
        al_truthy(xa_be_a64_peep_fpd_alu1_p(ins, op, int64_t{0}, ssm))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg"))) {
      if ((al_head(al_tail(ins)) < int64_t{29}) &&
        ((al_nth(int64_t{2}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{29}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
      if ((al_head(al_tail(ins)) < int64_t{29}) &&
        ((al_nth(int64_t{2}, ins) == int64_t{29}) ||
          (al_nth(int64_t{3}, ins) == int64_t{29}) ||
          (al_nth(int64_t{4}, ins) == int64_t{29}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
      if ((al_head(al_tail(ins)) == int64_t{29}) &&
        ((al_nth(int64_t{2}, ins) == int64_t{29}) || (al_nth(int64_t{2}, ins) == int64_t{31}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
      if ((al_nth(int64_t{2}, ins) == int64_t{29}) &&
        ((al_nth(int64_t{3}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{31}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
      if ((al_nth(int64_t{1}, ins) == int64_t{29}) &&
        ((al_nth(int64_t{3}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{31}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
      if ((!((al_head(al_tail(ins)) == int64_t{29}) &&
          (al_nth(int64_t{2}, ins) == int64_t{30}) &&
          (al_nth(int64_t{3}, ins) == int64_t{31}))) &&
        ((al_head(al_tail(ins)) == int64_t{29}) || (al_nth(int64_t{2}, ins) == int64_t{29})) &&
        ((al_nth(int64_t{3}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{31}))) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("msr-sysreg"))) {
      if (al_head(al_tail(ins)) == int64_t{29}) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
      if (al_nth(int64_t{2}, ins) == int64_t{29}) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
      if (al_nth(int64_t{3}, ins) == int64_t{29}) {
        return true;
      } else {
        return xa_be_a64_peep_fpd_may_derive_p(al_tail(xs), ssm);
      }
    } else {
      return true;
    }
  }
}

/// Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`).
[[nodiscard]] AlVal xa_be_a64_peep_fpd_env(auto xs, auto ssm) {
  if ((ssm >= int64_t{0}) || (!(al_truthy(xa_be_a64_peep_fpd_may_derive_p(xs, ssm))))) {
    return nullptr;
  } else {
    return xa_be_a64_peep_fpd_fix(
      xs,
      std::vector<AlVal>{
        AlMap{},
        int64_t{0},
        int64_t{0},
        xa_be_a64_peep_fpd_addr_lbls(xs, AlMap{}),
        al_if((al_is_pair(xs) && al_eq(al_head(al_head(xs)), al_sym("lbl"))), [&]() { return al_nth(int64_t{1}, al_head(xs)); }, [&]() { return nullptr; }),
        nullptr,
      },
      ssm,
      int64_t{64}
    );
  }
}

/// Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
/// when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_cset_bitop(auto ins, auto ins1, auto tail, auto ext_m) {
  const auto op1 = al_head(ins1);
  if (!(al_eq(al_head(ins), al_sym("cset")) &&
    (al_eq(op1, al_sym("and-r")) || al_eq(op1, al_sym("orr-r"))) &&
    (xa_be_a64_cc_code(al_nth(int64_t{2}, ins)) < int64_t{14}))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto cc = al_nth(int64_t{2}, ins);
    const auto xd = al_nth(int64_t{1}, ins1);
    const auto a = al_nth(int64_t{2}, ins1);
    const auto b = al_nth(int64_t{3}, ins1);
    const auto other = [&]() -> AlVal {
      if (al_equal(a, d) && (!(al_equal(b, d)))) {
        return b;
      } else if (al_equal(b, d) && (!(al_equal(a, d)))) {
        return a;
      } else {
        return int64_t{-1};
      }
    }();
    if ((d >= int64_t{0}) &&
      (d <= int64_t{28}) &&
      (xd >= int64_t{0}) &&
      (xd <= int64_t{28}) &&
      (other >= int64_t{0}) &&
      (other <= int64_t{28}) &&
      al_equal(xa_be_a64_peep_reg_ext(other, ext_m), al_cons(al_sym("zext"), int64_t{0})) &&
      ((xd == d) || al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, d, int64_t{16})))) {
      if (al_eq(op1, al_sym("and-r"))) {
        return al_list(al_sym("csel"), xd, other, int64_t{31}, cc);
      } else {
        return al_list(al_sym("csinc"), xd, other, int64_t{31}, xa_be_a64_invert_cc(cc));
      }
    } else {
      return nullptr;
    }
  }
}

/// Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
/// 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
/// 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
[[nodiscard]] AlVal xa_be_a64_peep_fold_cmp_1bit(auto r, auto a, auto r1, auto flag_m, auto x16_ok_p, auto copy_m) {
  if ((!al_truthy(x16_ok_p)) ||
    al_is_null(flag_m) ||
    (r < int64_t{0}) ||
    (r > int64_t{28}) ||
    (r == int64_t{16}) ||
    (a < int64_t{0}) ||
    (a > int64_t{4095}) ||
    (!(al_is_pair(r1) && al_is_pair(al_tail(r1)) && al_is_pair(al_tail(al_tail(r1)))))) {
    return nullptr;
  } else {
    const auto b1 = al_nth(int64_t{0}, r1);
    const auto c2 = al_nth(int64_t{1}, r1);
    const auto b2 = al_nth(int64_t{2}, r1);
    const auto tail = al_tail(al_tail(al_tail(r1)));
    if (!(al_eq(al_head(b1), al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, b1), "eq") || al_equal(al_nth(int64_t{1}, b1), "e")) &&
      al_eq(al_head(c2), al_sym("cmp-i")) &&
      (xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, c2), copy_m) == r) &&
      (al_nth(int64_t{2}, c2) >= int64_t{0}) &&
      (al_nth(int64_t{2}, c2) <= int64_t{4095}) &&
      al_eq(al_head(b2), al_sym("bcond")))) {
      return nullptr;
    } else {
      const auto b = al_nth(int64_t{2}, c2);
      const auto diff = (a ^ b);
      const auto k = al_if((diff == int64_t{1}), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_imm_pow2_k(diff); });
      const auto hi = (a | b);
      const auto l1 = al_nth(int64_t{2}, b1);
      const auto cc2 = al_nth(int64_t{1}, b2);
      const auto l2 = al_nth(int64_t{2}, b2);
      if ((k < int64_t{0}) || (k > int64_t{11}) || (hi > int64_t{4095})) {
        return nullptr;
      } else {
        const auto orr_ins = al_list(
          al_sym("orr-bm"),
          int64_t{16},
          r,
          (al_fx_sub(int64_t{64}, k) & int64_t{63}),
          int64_t{0}
        );
        const auto cmp_ins = al_list(al_sym("cmp-i"), int64_t{16}, hi);
        if ((al_equal(cc2, "eq") || al_equal(cc2, "e")) &&
          al_equal(l1, l2) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, l1, flag_m)) &&
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail, x16_ok_p, int64_t{12}))) {
          return al_cons(orr_ins, al_cons(cmp_ins, al_cons(al_list(al_sym("bcond"), "eq", l1), tail)));
        } else if (al_equal(cc2, "ne") &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail, l1)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, l2, flag_m)) &&
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail, x16_ok_p, int64_t{12}))) {
          return al_cons(orr_ins, al_cons(cmp_ins, al_cons(al_list(al_sym("bcond"), "ne", l2), tail)));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond.
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_s_ok_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("v-mov"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores).
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_t_ok_p(auto ins, auto tgt) {
  const auto op = al_head(ins);
  if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return nullptr;
  } else if (al_eq(op, al_sym("bcond")) ||
    al_eq(op, al_sym("cbz")) ||
    al_eq(op, al_sym("cbnz")) ||
    al_eq(op, al_sym("tbz")) ||
    al_eq(op, al_sym("tbnz"))) {
    return (!(al_equal(xa_be_a64_peep_br_tgt(ins), tgt)));
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
      return (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{28}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}));
    } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
      return (al_equal(al_nth(int64_t{3}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{28}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{31}));
    } else {
      return nullptr;
    }
  }())) {
    return nullptr;
  } else {
    return true;
  }
}

/// Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_take_s(auto xs, auto tgt, auto rem, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("b")) &&
    al_is_pair(al_tail(xs)) &&
    al_eq(al_head(al_head(al_tail(xs))), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_head(al_tail(xs))), tgt) &&
    (!(al_equal(al_nth(int64_t{1}, al_head(xs)), tgt)))) {
    return al_list(al_reverse(acc), al_nth(int64_t{1}, al_head(xs)), al_tail(al_tail(xs)));
  } else if ((rem <= int64_t{0}) || (!al_truthy(xa_be_a64_peep_td_s_ok_p(al_head(xs))))) {
    return nullptr;
  } else {
    return xa_be_a64_peep_td_take_s(
      al_tail(xs),
      tgt,
      al_fx_sub(rem, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

/// Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_match_seq(auto xs, auto seq) {
  if (al_is_null(seq)) {
    return xs;
  } else if (al_is_null(xs) || (!(al_equal(al_head(xs), al_head(seq))))) {
    return al_sym("no");
  } else {
    return xa_be_a64_peep_td_match_seq(al_tail(xs), al_tail(seq));
  }
}

/// Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_scan_t(auto xs, auto br, auto tgt, auto seq_s, auto ljoin, auto rem, auto t_acc) {
  if (al_is_null(xs) ||
    (rem <= int64_t{0}) ||
    (!(al_truthy(xa_be_a64_peep_td_t_ok_p(al_head(xs), tgt))))) {
    return nullptr;
  } else {
    const auto t1 = al_cons(al_head(xs), t_acc);
    const auto nxt = al_tail(xs);
    const auto aft = xa_be_a64_peep_td_match_seq(nxt, seq_s);
    if ((!(al_eq(aft, al_sym("no")))) &&
      ((al_is_pair(aft) &&
          al_eq(al_head(al_head(aft)), al_sym("b")) &&
          al_equal(al_nth(int64_t{1}, al_head(aft)), ljoin)) ||
        al_truthy(xa_be_a64_peep_leading_lbl_p(aft, ljoin)))) {
      if (!al_is_null(seq_s)) {
        return al_cons(xa_be_a64_peep_invert_br(br, tgt), xa_append_fast(al_reverse(t1), al_cons(al_list(al_sym("lbl"), tgt), nxt)));
      } else if (al_truthy(xa_be_x64_peep_local_lbl_p(ljoin))) {
        return al_cons(xa_be_a64_peep_invert_br(br, ljoin), xa_append_fast(al_reverse(t1), aft));
      } else {
        return nullptr;
      }
    } else {
      return xa_be_a64_peep_td_scan_t(nxt, br, tgt, seq_s, ljoin, al_fx_sub(rem, int64_t{1}), t1);
    }
  }
}

/// True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
/// (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
// local
[[nodiscard]] AlVal xa_be_a64_peep_td_s_no_x1617_ue_p(auto xs, auto defd) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, nullptr);
    const auto u = (ud & int64_t{536870911});
    const auto d = al_if(al_eq(op, al_sym("movk")), [&]() { return xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)); }, [&]() { return al_shr(ud, int64_t{29}); });
    if ((ud == int64_t{536870911}) ||
      (!(((u & (defd ^ int64_t{536870911})) & int64_t{196608}) == int64_t{0}))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_td_s_no_x1617_ue_p(al_tail(xs), (defd | d));
    }
  }
}

/// Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
/// `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
[[nodiscard]] AlVal xa_be_a64_peep_fold_tail_diamond(auto br, auto r1, auto tgt, auto ref_m, auto back_m) {
  if (al_is_null(ref_m) ||
    (!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) ||
    (!(al_equal(al_get(ref_m, tgt), int64_t{1}))) ||
    al_has(back_m, tgt) ||
    al_is_null(xa_be_a64_peep_invert_br(br, tgt))) {
    return nullptr;
  } else {
    const auto sp = xa_be_a64_peep_td_take_s(r1, tgt, int64_t{4}, nullptr);
    if (al_is_null(sp) ||
      (!(al_truthy(xa_be_a64_peep_td_s_no_x1617_ue_p(al_nth(int64_t{0}, sp), int64_t{0}))))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_td_scan_t(
        al_nth(int64_t{2}, sp),
        br,
        tgt,
        al_nth(int64_t{0}, sp),
        al_nth(int64_t{1}, sp),
        int64_t{6},
        nullptr
      );
    }
  }
}

/// True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads).
// local
[[nodiscard]] AlVal xa_be_a64_post_idx11_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest.
// local
[[nodiscard]] AlVal xa_be_a64_post_idx11_pair_p(auto i0, auto i1) {
  return al_and(
    al_eq(al_head(i0), al_sym("add-i")),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, i0), int64_t{16}),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{3}, i0), int64_t{11}),
            [&]() -> AlVal {
              return al_and(
                [&]() -> AlVal {
                  const auto b = al_nth(int64_t{2}, i0);
                  return ((b >= int64_t{0}) && (b <= int64_t{28}) && (!(b == int64_t{16})));
                }(),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_post_idx11_op_p(al_head(i1)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{2}, i1), int64_t{16}),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_nth(int64_t{4}, i1), int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                [&]() -> AlVal {
                                  const auto idx = al_nth(int64_t{3}, i1);
                                  return ((idx >= int64_t{0}) && (idx <= int64_t{28}) && (!(idx == int64_t{16})));
                                }(),
                                [&]() -> AlVal {
                                  return ((!(al_truthy([&]() -> AlVal {
                                      const auto xar_case_k = al_head(i1);
                                      if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw"))) {
                                        return true;
                                      } else {
                                        return nullptr;
                                      }
                                    }()))) ||
                                    (!(al_equal(al_nth(int64_t{1}, i1), int64_t{16}))));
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

/// Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
/// Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
// local
[[nodiscard]] AlVal xa_be_a64_post_idx11_run(auto xs, auto idx, auto cnt, auto rev_out) {
  if (al_is_null(xs)) {
    return al_list(cnt, rev_out, nullptr);
  } else if (al_is_pair(al_tail(xs)) &&
    al_truthy(xa_be_a64_post_idx11_pair_p(al_head(xs), al_head(al_tail(xs)))) &&
    al_equal(al_nth(int64_t{3}, al_head(al_tail(xs))), idx)) {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto ni1 = al_list(
      al_head(i1),
      al_nth(int64_t{1}, i1),
      al_nth(int64_t{2}, i0),
      int64_t{16},
      int64_t{0}
    );
    const auto tail = al_tail(al_tail(xs));
    const auto kills_idx = al_and(
      [&]() -> AlVal {
        const auto xar_case_k = al_head(i1);
        if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx"))) {
          return true;
        } else {
          return nullptr;
        }
      }(),
      [&]() -> AlVal {
        return al_equal(al_nth(int64_t{1}, i1), idx);
      }
    );
    if (al_truthy(kills_idx)) {
      return al_list(al_fx_add(cnt, int64_t{1}), al_cons(ni1, rev_out), tail);
    } else {
      return xa_be_a64_post_idx11_run(tail, idx, al_fx_add(cnt, int64_t{1}), al_cons(ni1, rev_out));
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, nullptr);
    const auto u = (ud & int64_t{536870911});
    const auto d = al_if(al_eq(op, al_sym("movk")), [&]() { return xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)); }, [&]() { return al_shr(ud, int64_t{29}); });
    if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk")) ||
      al_eq(op, al_sym("svc")) ||
      (!(((u | d) & int64_t{65536}) == int64_t{0})) ||
      (!((d & xa_be_a64_peep_gbit(idx)) == int64_t{0}))) {
      return al_list(cnt, rev_out, xs);
    } else {
      return xa_be_a64_post_idx11_run(al_tail(xs), idx, cnt, al_cons(ins, rev_out));
    }
  }
}

/// Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`).
[[nodiscard]] AlVal xa_be_a64_post_share_idx11_blk(auto fwd, auto lout, auto acc, auto chg) {
  if (al_is_null(fwd)) {
    return al_cons(chg, al_reverse(acc));
  } else if (al_is_pair(al_tail(fwd)) &&
    al_truthy(xa_be_a64_post_idx11_pair_p(al_head(fwd), al_head(al_tail(fwd))))) {
    const auto idx = al_nth(int64_t{3}, al_head(al_tail(fwd)));
    const auto run = xa_be_a64_post_idx11_run(fwd, idx, int64_t{0}, nullptr);
    const auto cnt = al_nth(int64_t{0}, run);
    const auto rev_out = al_nth(int64_t{1}, run);
    const auto tail = al_nth(int64_t{2}, run);
    if ((cnt >= int64_t{2}) && al_truthy(xa_be_a64_post_x16_dead_blk_p(tail, lout))) {
      return xa_be_a64_post_share_idx11_blk(
        tail,
        lout,
        xa_append_fast(
          rev_out,
          al_cons(al_list(al_sym("add-i"), int64_t{16}, idx, int64_t{11}), acc)
        ),
        true
      );
    } else {
      return xa_be_a64_post_share_idx11_blk(al_tail(fwd), lout, al_cons(al_head(fwd), acc), chg);
    }
  } else {
    return xa_be_a64_post_share_idx11_blk(al_tail(fwd), lout, al_cons(al_head(fwd), acc), chg);
  }
}

/// True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`).
// local
[[nodiscard]] AlVal xa_be_a64_post_cset_mid_ok_p(auto mid, auto rbit, auto extra_wbit) {
  const auto op = al_head(mid);
  if (al_truthy(xa_be_a64_peep_flag_sink_p(op)) ||
    al_truthy(xa_be_a64_peep_flag_reader_p(op)) ||
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("adcs")) || al_equal(xar_case_k, al_sym("adc")) || al_equal(xar_case_k, al_sym("msr-sysreg"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
    return nullptr;
  } else {
    const auto ud = xa_be_a64_peep_live_ud(mid, int64_t{477630463}, int64_t{477626369}, nullptr);
    const auto u = (ud & int64_t{536870911});
    const auto d = al_shr(ud, int64_t{29});
    return ((((u | d) & rbit) == int64_t{0}) &&
      ((extra_wbit == int64_t{0}) || ((d & extra_wbit) == int64_t{0})));
  }
}

/// Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
/// Returns `(cons new-br-op remaining-rev-without-def)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_post_find_cset_def(auto rev_tail, auto bop, auto r, auto rbit, auto tgt, auto fuel, auto mids_fwd) {
  if (al_is_null(rev_tail) || (fuel < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rev_tail);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("cset")) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      (xa_be_a64_cc_code(al_nth(int64_t{2}, ins)) < int64_t{14})) {
      const auto cc = al_if(al_eq(bop, al_sym("cbz")), [&]() { return xa_be_a64_invert_cc(al_nth(int64_t{2}, ins)); }, [&]() { return al_nth(int64_t{2}, ins); });
      return al_cons(al_list(al_sym("bcond"), cc, tgt), xa_rev_prepend(mids_fwd, al_tail(rev_tail)));
    } else if (al_eq(op, al_sym("and-bm")) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      al_equal(al_nth(int64_t{4}, ins), int64_t{0}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}) &&
      (al_is_null(mids_fwd) ||
        ((al_nth(int64_t{2}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{2}, ins) <= int64_t{28}) &&
          al_truthy(xa_be_a64_post_mids_no_write_p(mids_fwd, xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))))))) {
      const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins)) & int64_t{63});
      return al_cons(al_list(
        (al_eq(bop, al_sym("cbz")) ? al_sym("tbz") : al_sym("tbnz")),
        al_nth(int64_t{2}, ins),
        bit,
        tgt
      ), xa_rev_prepend(mids_fwd, al_tail(rev_tail)));
    } else if ((fuel > int64_t{0}) && al_truthy(xa_be_a64_post_cset_mid_ok_p(ins, rbit, int64_t{0}))) {
      return xa_be_a64_post_find_cset_def(
        al_tail(rev_tail),
        bop,
        r,
        rbit,
        tgt,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, mids_fwd)
      );
    } else {
      return nullptr;
    }
  }
}

/// True when no instruction in `mids` writes any GPR in bitmask `wbit`.
// local
[[nodiscard]] AlVal xa_be_a64_post_mids_no_write_p(auto mids, auto wbit) {
  if (al_is_null(mids) || (wbit == int64_t{0})) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto m = al_head(mids);
    const auto ud = xa_be_a64_peep_live_ud(m, int64_t{477630463}, int64_t{477626369}, nullptr);
    const auto d = [&]() -> AlVal {
      if (al_eq(al_head(m), al_sym("movk"))) {
        return xa_be_a64_peep_gbit(al_nth(int64_t{1}, m));
      } else if (ud == int64_t{536870911}) {
        return int64_t{536870911};
      } else {
        return al_shr(ud, int64_t{29});
      }
    }();
    return (!((d & wbit) == int64_t{0}));
  }())) {
    return nullptr;
  } else {
    return xa_be_a64_post_mids_no_write_p(al_tail(mids), wbit);
  }
}

/// True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function).
// local
[[nodiscard]] AlVal xa_be_a64_post_flags_dead_ft_p(auto next_fwd, auto flag_m) {
  if (al_is_null(next_fwd)) {
    return true;
  } else if (al_eq(al_head(al_head(next_fwd)), al_sym("lbl"))) {
    const auto l = al_nth(int64_t{1}, al_head(next_fwd));
    return al_or(
      ((!al_is_null(flag_m)) && al_has(flag_m, l)),
      [&]() -> AlVal {
        return xa_be_a64_peep_flags_dead_blk_p(
          xa_be_a64_peep_first_nonlbl_tail(next_fwd),
          flag_m,
          int64_t{16}
        );
      }
    );
  } else {
    return xa_be_a64_peep_flags_dead_blk_p(next_fwd, flag_m, int64_t{16});
  }
}

/// Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`.
// local
[[nodiscard]] AlVal xa_be_a64_post_b1_step(auto ins, auto b1m) {
  const auto op = al_head(ins);
  const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, nullptr);
  const auto d = [&]() -> AlVal {
    if (al_eq(op, al_sym("movk"))) {
      return xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins));
    } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      return (al_shr(ud, int64_t{29}) | int64_t{262144});
    } else if (ud == int64_t{536870911}) {
      return int64_t{536870911};
    } else {
      return al_shr(ud, int64_t{29});
    }
  }();
  const auto b1a = (b1m & (int64_t{536870911} ^ d));
  if (al_eq(op, al_sym("cset")) && (al_nth(int64_t{1}, ins) < int64_t{29})) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("movz")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{2}, ins) <= int64_t{1})) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("and-bm")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{4}, ins) == int64_t{0})) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("eor-bm")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{4}, ins) == int64_t{0}) &&
    (al_nth(int64_t{2}, ins) < int64_t{29}) &&
    (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("mov-rr")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{2}, ins) < int64_t{29}) &&
    (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("and-r")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (((al_nth(int64_t{2}, ins) < int64_t{29}) &&
        (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}))) ||
      ((al_nth(int64_t{3}, ins) < int64_t{29}) &&
        (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) == int64_t{0}))))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if ((al_eq(op, al_sym("orr-r")) || al_eq(op, al_sym("eor-r"))) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{2}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) < int64_t{29}) &&
    (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0})) &&
    (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) == int64_t{0}))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("csel")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    ((al_nth(int64_t{2}, ins) == int64_t{31}) ||
      ((al_nth(int64_t{2}, ins) < int64_t{29}) &&
        (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0})))) &&
    ((al_nth(int64_t{3}, ins) == int64_t{31}) ||
      ((al_nth(int64_t{3}, ins) < int64_t{29}) &&
        (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) == int64_t{0}))))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else if (al_eq(op, al_sym("csinc")) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) == int64_t{31}) &&
    ((al_nth(int64_t{2}, ins) == int64_t{31}) ||
      ((al_nth(int64_t{2}, ins) < int64_t{29}) &&
        (!((b1m & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}))))) {
    return (b1a | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
  } else {
    return b1a;
  }
}

/// Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`.
// local
[[nodiscard]] AlVal xa_be_a64_post_b1_mask(auto fwd, auto n, auto b1m) {
  if (al_is_null(fwd) || (n <= int64_t{0})) {
    return b1m;
  } else {
    return xa_be_a64_post_b1_mask(
      al_tail(fwd),
      al_fx_sub(n, int64_t{1}),
      xa_be_a64_post_b1_step(al_head(fwd), b1m)
    );
  }
}

/// Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND).
// local
[[nodiscard]] AlVal xa_be_a64_post_b1_meet(auto bm, auto sid, auto out, auto chg) {
  if (al_is_null(sid) || (sid < int64_t{0})) {
    return al_cons(chg, bm);
  } else {
    const auto prev = al_get(bm, sid);
    if (al_is_null(prev)) {
      return al_cons(true, al_put(bm, sid, out));
    } else if ((prev & out) == prev) {
      return al_cons(chg, bm);
    } else {
      return al_cons(true, al_put(bm, sid, (prev & out)));
    }
  }
}

/// Meet `out` into all local branch targets `tgts` via `lbl-m`.
// local
[[nodiscard]] AlVal xa_be_a64_post_b1_meet_tgts(auto tgts, auto lbl_m, auto out, auto bm, auto chg) {
  if (al_is_null(tgts)) {
    return al_cons(chg, bm);
  } else {
    const auto sid = al_get(lbl_m, al_head(tgts));
    const auto r = xa_be_a64_post_b1_meet(bm, sid, out, chg);
    return xa_be_a64_post_b1_meet_tgts(al_tail(tgts), lbl_m, out, al_tail(r), al_head(r));
  }
}

/// One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`.
// local
[[nodiscard]] AlVal xa_be_a64_post_b1_sweep(auto bvec, auto i, auto n, auto lbl_m, auto bm, auto chg) {
  if (i >= n) {
    return al_cons(chg, bm);
  } else {
    const auto cur = al_get(bm, i);
    if (al_is_null(cur)) {
      return xa_be_a64_post_b1_sweep(bvec, al_fx_add(i, int64_t{1}), n, lbl_m, bm, chg);
    } else {
      const auto blk = al_vec_ref(bvec, i);
      const auto fwd = al_reverse(al_nth(int64_t{1}, blk));
      const auto out = xa_be_a64_post_b1_mask(fwd, xa_list_len(fwd), cur);
      const auto r1 = al_if((al_truthy(al_nth(int64_t{6}, blk)) && (al_fx_add(i, int64_t{1}) < n)), [&]() { return xa_be_a64_post_b1_meet(bm, al_fx_add(i, int64_t{1}), out, chg); }, [&]() { return al_cons(chg, bm); });
      const auto r2 = xa_be_a64_post_b1_meet_tgts(
        al_nth(int64_t{4}, blk),
        lbl_m,
        out,
        al_tail(r1),
        al_head(r1)
      );
      return xa_be_a64_post_b1_sweep(
        bvec,
        al_fx_add(i, int64_t{1}),
        n,
        lbl_m,
        al_tail(r2),
        al_head(r2)
      );
    }
  }
}

/// Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
/// fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
[[nodiscard]] AlVal xa_be_a64_post_b1_solve(auto bvec, auto lbl_m, auto bm, auto rem) {
  if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_a64_post_b1_sweep(bvec, int64_t{0}, al_len(bvec), lbl_m, bm, nullptr);
    if (al_truthy(al_head(r))) {
      return xa_be_a64_post_b1_solve(bvec, lbl_m, al_tail(r), al_fx_sub(rem, int64_t{1}));
    } else {
      return al_tail(r);
    }
  }
}

/// Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`.
// local
[[nodiscard]] AlVal xa_be_a64_post_live_after(auto rev_ins, auto live, auto call_use_m, auto acc) {
  if (al_is_null(rev_ins)) {
    return acc;
  } else {
    const auto ins = al_head(rev_ins);
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, call_use_m);
    const auto u = (ud & int64_t{536870911});
    const auto d = al_shr(ud, int64_t{29});
    const auto lprev = (u | (live & (int64_t{536870911} ^ d)));
    return xa_be_a64_post_live_after(al_tail(rev_ins), lprev, call_use_m, al_cons(live, acc));
  }
}

/// Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`.
// local
[[nodiscard]] AlVal xa_be_a64_post_try_asr63_neg(auto i0, auto i1, auto i2, auto la2) {
  if (!(al_eq(al_head(i0), al_sym("sbfm")) &&
    al_equal(al_nth(int64_t{3}, i0), int64_t{63}) &&
    al_equal(al_nth(int64_t{4}, i0), int64_t{63}) &&
    al_eq(al_head(i1), al_sym("eor-r")) &&
    al_eq(al_head(i2), al_sym("sub-r")))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, i0);
    const auto s = al_nth(int64_t{2}, i0);
    const auto xd = al_nth(int64_t{1}, i1);
    const auto a = al_nth(int64_t{2}, i1);
    const auto b = al_nth(int64_t{3}, i1);
    const auto x = [&]() -> AlVal {
      if (al_equal(a, d) && (!(al_equal(b, d)))) {
        return b;
      } else if (al_equal(b, d) && (!(al_equal(a, d)))) {
        return a;
      } else {
        return int64_t{-1};
      }
    }();
    if ((d >= int64_t{0}) &&
      (d <= int64_t{28}) &&
      (s >= int64_t{0}) &&
      (s <= int64_t{28}) &&
      (xd >= int64_t{0}) &&
      (xd <= int64_t{28}) &&
      (x >= int64_t{0}) &&
      (x <= int64_t{28}) &&
      (!(xd == d)) &&
      (!(xd == s)) &&
      al_equal(al_nth(int64_t{1}, i2), xd) &&
      al_equal(al_nth(int64_t{2}, i2), xd) &&
      al_equal(al_nth(int64_t{3}, i2), d) &&
      ((la2 & xa_be_a64_peep_gbit(d)) == int64_t{0})) {
      return al_list(
        al_list(al_sym("eor-r-asr"), xd, x, s, int64_t{63}),
        al_list(al_sym("sub-r-asr"), xd, xd, s, int64_t{63})
      );
    } else {
      return nullptr;
    }
  }
}

/// Intra-block exact-liveness fold of:
/// 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
/// 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
/// 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
// local
[[nodiscard]] AlVal xa_be_a64_post_cset_bitop_loop(auto fwd, auto lafts, auto b1m, auto acc, auto chg) {
  if (al_is_null(fwd)) {
    return al_cons(chg, al_reverse(acc));
  } else if (al_is_pair(al_tail(fwd)) &&
    al_eq(al_head(al_head(fwd)), al_sym("cset")) &&
    al_truthy([&]() -> AlVal {
      const auto op1 = al_head(al_head(al_tail(fwd)));
      return (al_eq(op1, al_sym("and-r")) || al_eq(op1, al_sym("orr-r")));
    }())) {
    const auto i0 = al_head(fwd);
    const auto i1 = al_head(al_tail(fwd));
    const auto d = al_nth(int64_t{1}, i0);
    const auto cc = al_nth(int64_t{2}, i0);
    const auto op1 = al_head(i1);
    const auto xd = al_nth(int64_t{1}, i1);
    const auto a = al_nth(int64_t{2}, i1);
    const auto b = al_nth(int64_t{3}, i1);
    const auto other = [&]() -> AlVal {
      if (al_equal(a, d) && (!(al_equal(b, d)))) {
        return b;
      } else if (al_equal(b, d) && (!(al_equal(a, d)))) {
        return a;
      } else {
        return int64_t{-1};
      }
    }();
    const auto la1 = al_head(al_tail(lafts));
    if ((d >= int64_t{0}) &&
      (d <= int64_t{28}) &&
      (xd >= int64_t{0}) &&
      (xd <= int64_t{28}) &&
      (other >= int64_t{0}) &&
      (other <= int64_t{28}) &&
      (xa_be_a64_cc_code(cc) < int64_t{14}) &&
      (!((b1m & xa_be_a64_peep_gbit(other)) == int64_t{0})) &&
      ((xd == d) || ((la1 & xa_be_a64_peep_gbit(d)) == int64_t{0}))) {
      const auto ni = al_if(al_eq(op1, al_sym("and-r")), [&]() { return al_list(al_sym("csel"), xd, other, int64_t{31}, cc); }, [&]() { return al_list(al_sym("csinc"), xd, other, int64_t{31}, xa_be_a64_invert_cc(cc)); });
      const auto b1n = xa_be_a64_post_b1_step(ni, b1m);
      return xa_be_a64_post_cset_bitop_loop(
        al_tail(al_tail(fwd)),
        al_tail(al_tail(lafts)),
        b1n,
        al_cons(ni, acc),
        true
      );
    } else {
      return xa_be_a64_post_cset_bitop_loop(
        al_tail(fwd),
        al_tail(lafts),
        xa_be_a64_post_b1_step(i0, b1m),
        al_cons(i0, acc),
        chg
      );
    }
  } else if (al_is_pair(al_tail(fwd)) &&
    al_is_pair(al_tail(al_tail(fwd))) &&
    al_eq(al_head(al_head(fwd)), al_sym("sbfm")) &&
    al_truthy([&]() -> AlVal {
      const auto an = xa_be_a64_post_try_asr63_neg(
        al_head(fwd),
        al_head(al_tail(fwd)),
        al_head(al_tail(al_tail(fwd))),
        al_head(al_tail(al_tail(lafts)))
      );
      return (!al_is_null(an));
    }())) {
    const auto an = xa_be_a64_post_try_asr63_neg(
      al_head(fwd),
      al_head(al_tail(fwd)),
      al_head(al_tail(al_tail(fwd))),
      al_head(al_tail(al_tail(lafts)))
    );
    const auto b1a = xa_be_a64_post_b1_step(al_nth(int64_t{0}, an), b1m);
    const auto b1b = xa_be_a64_post_b1_step(al_nth(int64_t{1}, an), b1a);
    return xa_be_a64_post_cset_bitop_loop(
      al_tail(al_tail(al_tail(fwd))),
      al_tail(al_tail(al_tail(lafts))),
      b1b,
      al_cons(al_nth(int64_t{1}, an), al_cons(al_nth(int64_t{0}, an), acc)),
      true
    );
  } else if (al_is_pair(al_tail(fwd)) &&
    (al_eq(al_head(al_head(fwd)), al_sym("ubfm")) ||
      al_eq(al_head(al_head(fwd)), al_sym("sbfm"))) &&
    (al_nth(int64_t{1}, al_head(fwd)) >= int64_t{0}) &&
    (al_nth(int64_t{1}, al_head(fwd)) <= int64_t{28}) &&
    al_truthy([&]() -> AlVal {
      const auto d = al_nth(int64_t{1}, al_head(fwd));
      const auto la1 = al_head(al_tail(lafts));
      const auto dead_p = ((la1 & xa_be_a64_peep_gbit(d)) == int64_t{0});
      return (!(al_is_null(xa_be_a64_peep_fold_shift_alu_core(al_head(fwd), al_head(al_tail(fwd)), dead_p))));
    }())) {
    const auto d = al_nth(int64_t{1}, al_head(fwd));
    const auto dead_p = ((al_head(al_tail(lafts)) & xa_be_a64_peep_gbit(d)) == int64_t{0});
    const auto ni = xa_be_a64_peep_fold_shift_alu_core(al_head(fwd), al_head(al_tail(fwd)), dead_p);
    return xa_be_a64_post_cset_bitop_loop(
      al_tail(al_tail(fwd)),
      al_tail(al_tail(lafts)),
      xa_be_a64_post_b1_step(ni, b1m),
      al_cons(ni, acc),
      true
    );
  } else {
    return xa_be_a64_post_cset_bitop_loop(
      al_tail(fwd),
      al_tail(lafts),
      xa_be_a64_post_b1_step(al_head(fwd), b1m),
      al_cons(al_head(fwd), acc),
      chg
    );
  }
}

/// Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
/// 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
/// 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
/// 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
[[nodiscard]] AlVal xa_be_a64_post_rw_blk_tail_ex(auto rev_ins, auto lout, auto b1_in, auto next_fwd, auto flag_m, auto call_use_m) {
  if (!(al_is_pair(rev_ins) && al_is_pair(al_tail(rev_ins)))) {
    return al_cons(nullptr, rev_ins);
  } else {
    const auto fwd0 = al_reverse(rev_ins);
    const auto lafts = xa_be_a64_post_live_after(rev_ins, lout, call_use_m, nullptr);
    const auto cr = xa_be_a64_post_cset_bitop_loop(fwd0, lafts, b1_in, nullptr, nullptr);
    const auto chg0 = al_head(cr);
    const auto rev1 = al_if(al_truthy(chg0), [&]() { return al_reverse(al_tail(cr)); }, [&]() { return rev_ins; });
    const auto br = al_head(rev1);
    const auto bop = al_head(br);
    if (!al_is_pair(al_tail(rev1))) {
      return al_cons(chg0, rev1);
    } else if (al_eq(bop, al_sym("cbz")) || al_eq(bop, al_sym("cbnz"))) {
      const auto r = al_nth(int64_t{1}, br);
      const auto tgt = al_nth(int64_t{2}, br);
      const auto rbit = xa_be_a64_peep_gbit(r);
      if ((r >= int64_t{0}) && (r <= int64_t{28}) && ((lout & rbit) == int64_t{0})) {
        const auto hit = xa_be_a64_post_find_cset_def(al_tail(rev1), bop, r, rbit, tgt, int64_t{4}, nullptr);
        if (al_is_null(hit)) {
          return al_cons(chg0, rev1);
        } else {
          return al_cons(true, al_cons(al_head(hit), al_tail(hit)));
        }
      } else {
        return al_cons(chg0, rev1);
      }
    } else if (al_eq(bop, al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, br), "eq") ||
        al_equal(al_nth(int64_t{1}, br), "e") ||
        al_equal(al_nth(int64_t{1}, br), "ne")) &&
      (!al_is_null(flag_m)) &&
      al_is_pair(al_tail(al_tail(rev1))) &&
      al_eq(al_head(al_head(al_tail(rev1))), al_sym("tst-r")) &&
      al_eq(al_head(al_head(al_tail(al_tail(rev1)))), al_sym("cset"))) {
      const auto tst = al_head(al_tail(rev1));
      const auto cs = al_head(al_tail(al_tail(rev1)));
      const auto d = al_nth(int64_t{1}, cs);
      const auto cc = al_nth(int64_t{2}, cs);
      const auto a = al_nth(int64_t{1}, tst);
      const auto b = al_nth(int64_t{2}, tst);
      const auto other = [&]() -> AlVal {
        if (al_equal(a, d) && (!(al_equal(b, d)))) {
          return b;
        } else if (al_equal(b, d) && (!(al_equal(a, d)))) {
          return a;
        } else {
          return int64_t{-1};
        }
      }();
      const auto tgt = al_nth(int64_t{2}, br);
      if ((d >= int64_t{0}) &&
        (d <= int64_t{28}) &&
        (other >= int64_t{0}) &&
        (other <= int64_t{28}) &&
        (xa_be_a64_cc_code(cc) < int64_t{14}) &&
        ((lout & xa_be_a64_peep_gbit(d)) == int64_t{0}) &&
        ((!al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) || al_has(flag_m, tgt)) &&
        al_truthy(xa_be_a64_post_flags_dead_ft_p(next_fwd, flag_m)) &&
        al_truthy([&]() -> AlVal {
          const auto fwd1 = al_if(al_truthy(chg0), [&]() { return al_tail(cr); }, [&]() { return fwd0; });
          const auto b1m = xa_be_a64_post_b1_mask(fwd1, al_fx_sub(xa_list_len(fwd1), int64_t{3}), b1_in);
          return (!((b1m & xa_be_a64_peep_gbit(other)) == int64_t{0}));
        }())) {
        return al_cons(true, al_cons(br, al_cons(al_list(al_sym("ccmp-i"), other, int64_t{0}, int64_t{4}, cc), al_tail(al_tail(al_tail(rev1))))));
      } else {
        return al_cons(chg0, rev1);
      }
    } else {
      return al_cons(chg0, rev1);
    }
  }
}

