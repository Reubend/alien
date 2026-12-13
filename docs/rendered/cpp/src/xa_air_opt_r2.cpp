// [Alien pure view (cpp) | 203 fns, 0 structs | 0 effectful]
// effects: pmap=1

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_r2ss_emit_deps(auto wl, auto pm, auto acc, auto did, int64_t fuel);
[[nodiscard]] AlVal xa_air_r2ss_flush_ord(auto ks, auto pm, auto acc);
[[nodiscard]] AlVal xa_air_r2us_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto b0_defs, auto cnt_m, auto best);
[[nodiscard]] AlVal xa_air_r2us_sc_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname);
[[nodiscard]] AlVal xa_air_r2us_hi_match_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto pvar, int64_t pval, auto vt);
[[nodiscard]] int64_t xa_air_r2us_count_calls(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto fname, int64_t acc);
[[nodiscard]] int64_t xa_air_r2us_cc_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname, int64_t acc);
[[nodiscard]] AlVal xa_air_r2v_fop(auto op);
[[nodiscard]] AlVal xa_air_r2tc_find_inst(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname, int64_t np, int64_t nret);
[[nodiscard]] AlVal xa_air_opt_r2_gvn_fn(auto fn);
[[nodiscard]] int64_t xa_air_r2t_uses_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn, int64_t acc);
[[nodiscard]] AlVal xa_air_r2t_push_sp_succs(auto top, auto tas, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto wl);
[[nodiscard]] AlVal xa_air_r2t_push_refs(auto refs, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto wl);
[[nodiscard]] AlVal xa_air_opt_r2_tvec_clean_fn(auto fn);
[[nodiscard]] AlVal xa_air_r2u64_bp_defs(auto ps, int64_t b, auto def_m);
[[nodiscard]] AlVal xa_air_r2u64_ex_cr_ps(auto ps, int64_t slot, int64_t cb, auto eargs, int64_t b, std::vector<AlVal> blocks, auto fact_m, auto dm0, auto cr_m);
[[nodiscard]] AlVal xa_air_r2u64_is_i64ref_def(std::vector<AlVal> iv, int64_t i, int64_t n, auto vn);
[[nodiscard]] AlVal xa_air_r2u64_ex_grow_ps(auto ps, int64_t slot, auto es, auto fact_m, auto valtbl, auto hc_m, auto w_m, auto chg);
[[nodiscard]] AlVal xa_air_r2u64_other_preds_dom(auto es, int64_t p, int64_t b, auto idom, int64_t nb);
[[nodiscard]] AlVal xa_air_r2u64_match_fixchk(auto cv, auto def_m);
[[nodiscard]] AlVal xa_air_r2u64_f61_entry_fxe(auto vps, int64_t ok_b, auto vb_u, auto valtbl, int64_t tid, auto raw0, auto fix0, auto kve, auto head0, auto tail0);
[[nodiscard]] AlVal xa_air_opt_r2_unbox_i64_fn(auto fn);

/// Same-block `l.select` CSE and pure `i64`/`b1` def-near-use sinking.
// local
[[nodiscard]] AlVal xa_air_r2ss_cmp_p(auto op) {
  return (al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule"));
}

// local
[[nodiscard]] int64_t xa_air_r2ss_count_sels(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t ns) {
  if (i >= n) {
    return ns;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_equal(al_str(xa_air_inst_op(ins)), "l.select") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"));
    return xa_air_r2ss_count_sels(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(hit), [&]() { return al_fx_add(ns, int64_t{1}); }, [&]() { return ns; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2ss_op_key(auto o) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    return al_cat("v:", xa_air_v_op_arg1(o));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(o)));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r2ss_cse_sel(std::vector<AlVal> insts, int64_t i, int64_t n, auto seen, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      sub_m,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto ins = [&]() -> AlVal {
      if (al_len(sub_m) == int64_t{0}) {
        return ins0;
      } else {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins0),
          xa_air_inst_op(ins0),
          xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, nullptr),
          xa_air_inst_facts(ins0),
          xa_air_inst_src(ins0),
          xa_air_inst_attrs(ins0)
        );
      }
    }();
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(op, "l.select") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins))) {
      const auto k0 = xa_air_r2ss_op_key(al_nth(int64_t{0}, as));
      const auto k1 = xa_air_r2ss_op_key(al_nth(int64_t{1}, as));
      const auto k2 = xa_air_r2ss_op_key(al_nth(int64_t{2}, as));
      if (al_is_null(k0) || al_is_null(k1) || al_is_null(k2)) {
        return xa_air_r2ss_cse_sel(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          seen,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto sk = al_cat(al_str(xa_air_v_dst_type(al_head(ds))), al_cat("|", al_cat(k0, al_cat("|", al_cat(k1, al_cat("|", k2))))));
        const auto hit = al_get(seen, sk);
        if (!al_is_null(hit)) {
          return xa_air_r2ss_cse_sel(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            seen,
            al_put(sub_m, xa_air_v_dst_name(al_head(ds)), al_list(al_sym("var"), hit)),
            acc,
            true
          );
        } else {
          return xa_air_r2ss_cse_sel(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            al_put(seen, sk, xa_air_v_dst_name(al_head(ds))),
            sub_m,
            al_cons(ins, acc),
            chg
          );
        }
      }
    } else {
      return xa_air_r2ss_cse_sel(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        seen,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Pure non-pointer scalar ops eligible for same-block & NCA def-near-use sinking.
[[nodiscard]] AlVal xa_air_r2ss_pure_sink_p(auto op, auto dty) {
  return al_and(
    (al_equal(dty, "i64") || al_equal(dty, "b1")),
    [&]() -> AlVal {
      return al_or(
        xa_air_r2ss_cmp_p(op),
        [&]() -> AlVal {
          return (al_equal(op, "l.sub") ||
            al_equal(op, "l.add") ||
            al_equal(op, "l.sar") ||
            al_equal(op, "l.shl") ||
            al_equal(op, "l.select"));
        }
      );
    }
  );
}

/// Non-safepoint non-call ops that only need their own operand deps flushed (everything else flushes all pending defs).
// local
[[nodiscard]] AlVal xa_air_r2ss_no_barrier_p(auto op) {
  return (al_equal(op, "l.storex") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar"));
}

/// Sink pure `i64`/`b1` defs right before their first use in the same block; flush all pending defs at any call/safepoint.
/// Fail-closed: if the worklist fuel ever runs out (unreachable on acyclic SSA), return original `insts` unchanged.
// local
[[nodiscard]] AlVal xa_air_r2ss_sink_scan(std::vector<AlVal> insts, int64_t i, int64_t n, auto pend_m, auto order, auto acc, auto chg) {
  if (i >= n) {
    const auto tail = xa_air_r2ss_flush_ord(al_reverse(order), pend_m, acc);
    if (al_is_null(tail)) {
      return al_cons(insts, nullptr);
    } else {
      return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(tail)); }, [&]() { return insts; }), chg);
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    if (al_truthy(one) &&
      al_truthy(xa_air_r2ss_pure_sink_p(op, dty)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins))) {
      return xa_air_r2ss_sink_scan(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(pend_m, dn, ins),
        al_cons(dn, order),
        acc,
        chg
      );
    } else if ((!al_truthy(xa_air_r2ss_no_barrier_p(op))) ||
      (!al_is_null(xa_air_inst_facts(ins))) ||
      (!al_is_null(xa_air_inst_attrs(ins)))) {
      const auto acc1 = xa_air_r2ss_flush_ord(al_reverse(order), pend_m, acc);
      if (al_is_null(acc1)) {
        return al_cons(insts, nullptr);
      } else {
        return xa_air_r2ss_sink_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          AlMap{},
          nullptr,
          al_cons(ins, acc1),
          chg
        );
      }
    } else {
      const auto fl = xa_air_r2ss_emit_deps(
        as,
        pend_m,
        acc,
        nullptr,
        al_fx_add(al_fx_mul(int64_t{4}, al_len(pend_m)), int64_t{64})
      );
      if (al_is_null(fl)) {
        return al_cons(insts, nullptr);
      } else {
        return xa_air_r2ss_sink_scan(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_nth(int64_t{1}, fl),
          order,
          al_cons(ins, al_nth(int64_t{0}, fl)),
          al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, fl); })
        );
      }
    }
  }
}

/// Emit all pending defs needed by `wl` in dependency order; returns `nil` if fuel is exhausted (fail-closed).
// local
[[nodiscard]] AlVal xa_air_r2ss_emit_deps(auto wl, auto pm, auto acc, auto did, int64_t fuel) {
  if (al_is_null(wl)) {
    return al_list(acc, pm, did);
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto item = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_is_pair(item) && al_eq(al_head(item), al_sym("emit"))) {
      const auto vn = al_tail(item);
      if (al_has(pm, vn)) {
        return xa_air_r2ss_emit_deps(
          rest,
          al_del(pm, vn),
          al_cons(al_get(pm, vn), acc),
          true,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel);
      }
    } else if (al_is_pair(item) && al_eq(xa_air_v_op_tag(item), al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(item);
      if (al_has(pm, vn)) {
        const auto pi = al_get(pm, vn);
        return xa_air_r2ss_emit_deps(
          xa_append_fast(xa_air_inst_args(pi), al_cons(al_cons(al_sym("emit"), vn), rest)),
          pm,
          acc,
          did,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel);
      }
    } else {
      return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2ss_flush_ord(auto ks, auto pm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto vn = al_head(ks);
    if (al_has(pm, vn)) {
      const auto r = xa_air_r2ss_emit_deps(
        al_list(al_list(al_sym("var"), vn)),
        pm,
        acc,
        nullptr,
        al_fx_add(al_fx_mul(int64_t{4}, al_len(pm)), int64_t{64})
      );
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_air_r2ss_flush_ord(al_tail(ks), al_nth(int64_t{1}, r), al_nth(int64_t{0}, r));
      }
    } else {
      return xa_air_r2ss_flush_ord(al_tail(ks), pm, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2ss_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sub_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto ni = al_len(iv);
    if (xa_air_r2ss_count_sels(iv, int64_t{0}, ni, int64_t{0}) < int64_t{3}) {
      return xa_air_r2ss_blks(blocks, al_fx_add(b, int64_t{1}), nb, sub_m, al_cons(blk, acc), chg);
    } else {
      const auto cr = xa_air_r2ss_cse_sel(iv, int64_t{0}, ni, AlMap{}, AlMap{}, nullptr, nullptr);
      const auto sr = xa_air_r2ss_sink_scan(
        al_nth(int64_t{0}, cr),
        int64_t{0},
        al_len(al_nth(int64_t{0}, cr)),
        AlMap{},
        nullptr,
        nullptr,
        nullptr
      );
      const auto bchg = al_or(al_nth(int64_t{2}, cr), [&]() -> AlVal { return al_tail(sr); });
      const auto nblk = [&]() -> AlVal {
        if (al_truthy(bchg)) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_head(sr),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }();
      const auto sm1 = al_if((al_len(al_nth(int64_t{1}, cr)) == int64_t{0}), [&]() { return sub_m; }, [&]() { return xa_air_r2m_merge_map(al_map_keys(al_nth(int64_t{1}, cr)), al_nth(int64_t{1}, cr), sub_m); });
      return xa_air_r2ss_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        sm1,
        al_cons(nblk, acc),
        al_or(chg, [&]() -> AlVal { return bchg; })
      );
    }
  }
}

/// Runs typed-vector/counted-loop cleanups, R2 raw-i64 vector unboxing, GC-safe GVN, and `l.select` CSE + sinking.
[[nodiscard]] AlVal xa_air_opt_r2_sched_sel_fn(auto fn) {
  const auto fnu = xa_air_opt_r2_unbox_i64_fn(xa_air_opt_r2_tvec_clean_fn(fn));
  const auto fn0 = xa_air_opt_r2_gvn_fn(fnu);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn0))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "ffi-export"))) {
    return fn0;
  } else {
    const auto blocks = xa_air_fn_blocks(fn0);
    const auto nb = al_len(blocks);
    const auto r = xa_air_r2ss_blks(blocks, int64_t{0}, nb, AlMap{}, nullptr, nullptr);
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn0;
    } else {
      const auto blks1 = al_nth(int64_t{0}, r);
      const auto sm = al_nth(int64_t{1}, r);
      if ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn0, blocks, sm))))) {
        return fn0;
      } else {
        const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr); });
        return xa_air_opt_rebuild_fn(fn0, blks2);
      }
    }
  }
}

/// Entry-invariant branch unswitching for compact (`nb <= 24`) self-recursive functions.
// local
[[nodiscard]] AlVal xa_air_r2us_find_pred(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto b0_defs, auto cnt_m, auto best) {
  if (b >= nb) {
    return best;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r2us_scan_insts(iv, int64_t{0}, al_len(iv), b0_defs, cnt_m, best);
    return xa_air_r2us_find_pred(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      b0_defs,
      al_head(r),
      al_tail(r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto b0_defs, auto cnt_m, auto best) {
  if (i >= n) {
    return al_cons(cnt_m, best);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ok = al_and(
      (al_equal(op, "l.ge") || al_equal(op, "l.eq")),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(as) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_has(b0_defs, xa_air_v_op_arg1(al_nth(int64_t{0}, as))),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")),
                      [&]() -> AlVal {
                        return xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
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
    if (!al_truthy(ok)) {
      return xa_air_r2us_scan_insts(insts, al_fx_add(i, int64_t{1}), n, b0_defs, cnt_m, best);
    } else {
      const auto k = al_cat(op, al_cat(":", al_cat(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), al_cat(":", al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))))));
      const auto nc = [&]() -> AlVal {
        const auto o = al_get(cnt_m, k);
        if (al_is_null(o)) {
          return int64_t{1};
        } else {
          return al_fx_add(o, int64_t{1});
        }
      }();
      const auto nbest = [&]() -> AlVal {
        if ((nc >= int64_t{2}) && (al_is_null(best) || (nc > al_nth(int64_t{0}, best)))) {
          return al_list(
            nc,
            op,
            xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
            xa_air_v_op_arg1(al_nth(int64_t{1}, as))
          );
        } else {
          return best;
        }
      }();
      return xa_air_r2us_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b0_defs,
        al_put(cnt_m, k, nc),
        nbest
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_has_selfcall(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto fname) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto n = al_len(iv);
    if (al_truthy(xa_air_r2us_sc_insts(iv, int64_t{0}, n, fname))) {
      return true;
    } else {
      return xa_air_r2us_has_selfcall(blocks, al_fx_add(b, int64_t{1}), nb, fname);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_sc_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname)) {
      return true;
    } else {
      return xa_air_r2us_sc_insts(insts, al_fx_add(i, int64_t{1}), n, fname);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_fold_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto pop, auto pvar, int64_t pval, int64_t truth, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_equal(op, pop) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pvar) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), pval));
    const auto nins = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_inst(
          ds,
          "l.eq",
          al_if((truth == int64_t{1}), [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})); }, [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})); }),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r2us_fold_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      pop,
      pvar,
      pval,
      truth,
      al_cons(nins, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_clone_rest(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vren, auto bset_n, auto sfx, auto pop, auto pvar, int64_t pval, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr);
    const auto is0 = xa_air_r2us_fold_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      pop,
      pvar,
      pval,
      int64_t{1},
      nullptr
    );
    const auto nis = xa_air_r2u_ren_insts(is0, int64_t{0}, al_len(is0), vren, bset_n, "", "", sfx, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r2us_clone_rest(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vren,
      bset_n,
      sfx,
      pop,
      pvar,
      pval,
      al_cons(xa_air_mk_blk(int64_t{-1}, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_fold_false(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto pop, auto pvar, int64_t pval, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nis = xa_air_r2us_fold_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      pop,
      pvar,
      pval,
      int64_t{0},
      nullptr
    );
    return xa_air_r2us_fold_false(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      pop,
      pvar,
      pval,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        nis,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_dset(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto dset, auto bset_n) {
  if (b >= nb) {
    return al_cons(dset, bset_n);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto d1 = xa_air_opt_loop_dset(
      xa_air_blk_params(blk),
      xa_air_opt_loop_dset_insts(iv, int64_t{0}, al_len(iv), dset)
    );
    return xa_air_r2us_dset(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      d1,
      al_put(bset_n, al_str(xa_air_blk_name(blk)), true)
    );
  }
}

/// Check whether `pvar` is `i64` and (`pop == "l.eq"` or `pop == "l.ge"` with `(range _ hi)` where `pval == hi * 8`),
/// proving `pvar == pval` identically on the true arm!
// local
[[nodiscard]] AlVal xa_air_r2us_exact_const_p(auto pop, auto pvar, int64_t pval, auto b0, auto vt) {
  return al_and(
    al_equal(al_str(xa_air_v_val_type(pvar, vt)), "i64"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_equal(pop, "l.eq")) {
          return true;
        } else if (al_equal(pop, "l.ge")) {
          const auto iv = xa_air_blk_insts(b0);
          const auto n = al_len(iv);
          return xa_air_r2us_hi_match_p(iv, int64_t{0}, n, pvar, pval, vt);
        } else {
          return nullptr;
        }
      }();
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r2us_hi_match_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto pvar, int64_t pval, auto vt) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), pvar) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt);
      const auto rg = al_if(al_truthy(xa_air_opt_tags_has_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
      return al_and(
        (!al_is_null(rg)),
        [&]() -> AlVal {
          return al_and(
            xa_air_s3_fixnum_p(al_tail(rg)),
            [&]() -> AlVal {
              return al_equal((al_tail(rg) * int64_t{8}), pval);
            }
          );
        }
      );
    } else {
      return xa_air_r2us_hi_match_p(insts, al_fx_add(i, int64_t{1}), n, pvar, pval, vt);
    }
  }
}

/// Also propagate `pvar == pval` through pure `b0` derived defs (`l.sar pvar 3`, `l.add pvar k`, `l.sub pvar k`) on the true arm!
// local
[[nodiscard]] AlVal xa_air_r2us_b0_const_map(std::vector<AlVal> insts, int64_t i, int64_t n, auto sm) {
  if (i >= n) {
    return sm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto a0 = [&]() -> AlVal {
      if (al_truthy(one)) {
        const auto o = al_nth(int64_t{0}, as);
        if (al_eq(xa_air_v_op_tag(o), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(o);
        } else if (al_eq(xa_air_v_op_tag(o), al_sym("var")) && al_has(sm, xa_air_v_op_arg1(o))) {
          return xa_air_v_op_arg1(al_get(sm, xa_air_v_op_arg1(o)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto a1 = [&]() -> AlVal {
      if (al_truthy(one)) {
        const auto o = al_nth(int64_t{1}, as);
        if (al_eq(xa_air_v_op_tag(o), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(o);
        } else if (al_eq(xa_air_v_op_tag(o), al_sym("var")) && al_has(sm, xa_air_v_op_arg1(o))) {
          return xa_air_v_op_arg1(al_get(sm, xa_air_v_op_arg1(o)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto kv = [&]() -> AlVal {
      if (al_is_null(a0) ||
        al_is_null(a1) ||
        (!al_truthy(xa_air_s3_fixnum_p(a0))) ||
        (!al_truthy(xa_air_s3_fixnum_p(a1)))) {
        return nullptr;
      } else if (al_equal(op, "l.sar") && (a1 >= int64_t{0}) && (a1 <= int64_t{30})) {
        return xa_air_dp_sar_exact(a0, a1);
      } else if (al_equal(op, "l.add") &&
        (a0 >= int64_t{-1000000000}) &&
        (a0 <= int64_t{1000000000}) &&
        (a1 >= int64_t{-1000000000}) &&
        (a1 <= int64_t{1000000000})) {
        return (a0 + a1);
      } else if (al_equal(op, "l.sub") &&
        (a0 >= int64_t{-1000000000}) &&
        (a0 <= int64_t{1000000000}) &&
        (a1 >= int64_t{-1000000000}) &&
        (a1 <= int64_t{1000000000})) {
        return (a0 - a1);
      } else {
        return nullptr;
      }
    }();
    return xa_air_r2us_b0_const_map(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(kv), [&]() { return sm; }, [&]() { return al_put(sm, dn, al_list(al_sym("imm-i"), kv)); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2us_sub_blks(auto blks, auto sm, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(blks);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto ni = xa_air_r2rl_sub_insts(iv, sm);
    const auto nt = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(xa_air_term_args(tm), sm, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r2us_sub_blks(
      al_tail(blks),
      sm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ni,
        nt,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Allow `nb <= 96` when the folded true arm eliminates self-calls and stays compact (`nb1 <= nb + 32`, e.g. `c == 7` frameless leaf!).
[[nodiscard]] AlVal xa_air_opt_r2_unswitch_leaf_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{4}) ||
    (nb > int64_t{96}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    (!(al_truthy(xa_air_r2us_has_selfcall(blocks, int64_t{1}, nb, al_str(xa_air_fn_name(fn))))))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blocks);
    const auto tm0 = xa_air_blk_term(b0);
    const auto top0 = al_if(al_is_null(tm0), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm0)); });
    if ((!(al_equal(top0, "jump") || al_equal(top0, "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm0))) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))) {
      return fn;
    } else {
      const auto b0_defs = xa_air_opt_loop_dset(
        xa_air_blk_params(b0),
        xa_air_opt_loop_dset_insts(
          xa_air_blk_insts(b0),
          int64_t{0},
          al_len(xa_air_blk_insts(b0)),
          AlMap{}
        )
      );
      const auto best = xa_air_r2us_find_pred(blocks, int64_t{1}, nb, b0_defs, AlMap{}, nullptr);
      if (al_is_null(best)) {
        return fn;
      } else {
        const auto pop = al_nth(int64_t{1}, best);
        const auto pvar = al_nth(int64_t{2}, best);
        const auto pval = al_nth(int64_t{3}, best);
        const auto vt = xa_air_fn_valtbl(fn);
        const auto bi = xa_air_fn_blkidx(fn);
        const auto cnm = xa_air_opt_loop_fresh_blk("_r2us_c", "", int64_t{0}, vt, AlMap{});
        const auto b0f_nm = xa_air_opt_loop_fresh_blk("us_f0_", "", int64_t{0}, bi, AlMap{});
        const auto b0t_nm = xa_air_opt_loop_fresh_blk("us_t0_", "", int64_t{0}, bi, al_put(AlMap{}, b0f_nm, true));
        const auto db = xa_air_r2us_dset(blocks, int64_t{1}, nb, AlMap{}, AlMap{});
        const auto bset_n = al_tail(db);
        const auto tsm = [&]() -> AlVal {
          if (al_truthy(xa_air_r2us_exact_const_p(pop, pvar, pval, b0, vt))) {
            return xa_air_r2us_b0_const_map(
              xa_air_blk_insts(b0),
              int64_t{0},
              al_len(xa_air_blk_insts(b0)),
              al_put(AlMap{}, pvar, al_list(al_sym("imm-i"), pval))
            );
          } else {
            return AlMap{};
          }
        }();
        if (!(al_truthy(xa_air_r2u_facts_clean_p(
          fn,
          blocks,
          xa_air_r2m_merge_map(al_map_keys(tsm), tsm, al_head(db))
        )))) {
          return fn;
        } else {
          const auto vt1 = al_put(vt, cnm, true);
          const auto bi1 = al_put(al_put(bi, b0f_nm, true), b0t_nm, true);
          const auto sfx = xa_air_r2_pick_sfx(
            "_ust",
            al_map_keys(al_head(db)),
            al_map_keys(bset_n),
            vt1,
            bi1,
            int64_t{0}
          );
          const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
          const auto b0_is = xa_air_list_to_vec(
            xa_append_fast(
              al_reverse(xa_air_opt_gvn_prefix(
                xa_air_blk_insts(b0),
                int64_t{0},
                al_len(xa_air_blk_insts(b0)),
                nullptr
              )),
              al_list(
                xa_air_mk_inst(
                  al_list(al_list(cnm, "b1")),
                  pop,
                  al_list(al_list(al_sym("var"), pvar), al_list(al_sym("imm-i"), pval)),
                  nullptr,
                  nullptr,
                  nullptr
                )
              )
            )
          );
          const auto f_blks = xa_air_r2us_fold_false(blocks, int64_t{1}, nb, pop, pvar, pval, nullptr);
          const auto t_blks0 = xa_air_r2us_clone_rest(
            blocks,
            int64_t{1},
            nb,
            vren,
            bset_n,
            sfx,
            pop,
            pvar,
            pval,
            nullptr
          );
          const auto t_blks = al_if((al_len(tsm) > int64_t{0}), [&]() { return xa_air_r2us_sub_blks(t_blks0, tsm, nullptr); }, [&]() { return t_blks0; });
          const auto all_blks = [&]() -> AlVal {
            if (al_equal(top0, "jump")) {
              const auto t_ref = al_head(xa_air_term_args(tm0));
              const auto t_ref_cl = al_list(
                al_sym("blk-ref"),
                al_cat(al_str(xa_air_v_op_arg1(t_ref)), sfx),
                al_nth(int64_t{2}, t_ref)
              );
              const auto nb0 = xa_air_mk_blk(
                int64_t{0},
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                b0_is,
                xa_air_mk_term(
                  "br",
                  al_list(al_list(al_sym("var"), cnm), t_ref_cl, t_ref),
                  xa_air_term_src(tm0),
                  nullptr
                ),
                xa_air_blk_attrs(b0)
              );
              return al_cons(nb0, xa_append_fast(f_blks, t_blks));
            } else {
              const auto nb0 = xa_air_mk_blk(
                int64_t{0},
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                b0_is,
                xa_air_mk_term(
                  "br",
                  al_list(
                    al_list(al_sym("var"), cnm),
                    al_list(al_sym("blk-ref"), b0t_nm, nullptr),
                    al_list(al_sym("blk-ref"), b0f_nm, nullptr)
                  ),
                  xa_air_term_src(tm0),
                  nullptr
                ),
                xa_air_blk_attrs(b0)
              );
              const auto b0f = xa_air_mk_blk(int64_t{-1}, b0f_nm, nullptr, xa_air_list_to_vec(nullptr), tm0, nullptr);
              const auto b0t = xa_air_mk_blk(
                int64_t{-1},
                b0t_nm,
                nullptr,
                xa_air_list_to_vec(nullptr),
                xa_air_mk_term(
                  "br",
                  xa_air_r2u_ren_ops(xa_air_term_args(tm0), vren, bset_n, "", "", sfx, nullptr),
                  xa_air_term_src(tm0),
                  nullptr
                ),
                nullptr
              );
              return al_cons(nb0, al_cons(b0f, al_cons(b0t, xa_append_fast(f_blks, t_blks))));
            }
          }();
          const auto f1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(all_blks)));
          if ((al_len(xa_air_fn_blocks(f1)) <= al_fx_add(nb, int64_t{32})) &&
            (xa_air_r2us_count_calls(
              xa_air_fn_blocks(f1),
              int64_t{0},
              al_len(xa_air_fn_blocks(f1)),
              al_str(xa_air_fn_name(fn)),
              int64_t{0}
            ) <= xa_air_r2us_count_calls(blocks, int64_t{0}, nb, al_str(xa_air_fn_name(fn)), int64_t{0}))) {
            return f1;
          } else {
            return fn;
          }
        }
      }
    }
  }
}

/// Correlated-branch jump threading across 0/1-param `(l.eq x K)` join blocks (stops at handlers & `inst-tgts`).
// local
[[nodiscard]] AlVal xa_air_r2jt_facts(int64_t b, auto blocks, auto idom, auto pred_cnt, auto def_m, auto inst_tgts, auto eq_m, auto ne_m, int64_t fuel) {
  if ((b <= int64_t{0}) ||
    (fuel <= int64_t{0}) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")) ||
    al_has(inst_tgts, al_str(xa_air_blk_name(al_vec_ref(blocks, b))))) {
    return al_cons(eq_m, ne_m);
  } else {
    const auto p = al_get(idom, b);
    if (al_is_null(p) || (p == b)) {
      return al_cons(eq_m, ne_m);
    } else {
      const auto pblk = al_vec_ref(blocks, p);
      const auto bnm = al_str(xa_air_blk_name(al_vec_ref(blocks, b)));
      const auto tm = xa_air_blk_term(pblk);
      const auto tas = [&]() -> AlVal {
        if (al_equal(al_get(pred_cnt, b), int64_t{1}) &&
          (!al_is_null(tm)) &&
          al_equal(al_str(xa_air_term_op(tm)), "br")) {
          return xa_air_term_args(tm);
        } else {
          return nullptr;
        }
      }();
      const auto ok = ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
        (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))))));
      const auto is_t = al_and(
        ok,
        [&]() -> AlVal {
          return al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), bnm);
        }
      );
      const auto is_f = al_and(
        ok,
        [&]() -> AlVal {
          return al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), bnm);
        }
      );
      const auto ci = al_if((al_truthy(is_t) || al_truthy(is_f)), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
      const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
      const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
      const auto ceq = al_and(
        (al_equal(cop, "l.eq") || al_equal(cop, "l.ne")),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(cas) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto vn = al_if(al_truthy(ceq), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, cas)); }, [&]() { return nullptr; });
      const auto kv = al_if(al_truthy(ceq), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, cas)); }, [&]() { return int64_t{0}; });
      const auto holds_eq = al_and(
        ceq,
        [&]() -> AlVal {
          return al_or(
            al_and(is_t, [&]() -> AlVal { return al_equal(cop, "l.eq"); }),
            [&]() -> AlVal {
              return al_and(is_f, [&]() -> AlVal { return al_equal(cop, "l.ne"); });
            }
          );
        }
      );
      const auto holds_ne = al_and(
        ceq,
        [&]() -> AlVal {
          return al_or(
            al_and(is_f, [&]() -> AlVal { return al_equal(cop, "l.eq"); }),
            [&]() -> AlVal {
              return al_and(is_t, [&]() -> AlVal { return al_equal(cop, "l.ne"); });
            }
          );
        }
      );
      const auto em1 = al_if((al_truthy(holds_eq) && (!(al_has(eq_m, vn)))), [&]() { return al_put(eq_m, vn, kv); }, [&]() { return eq_m; });
      const auto nm1 = al_if(al_truthy(holds_ne), [&]() { return al_put(ne_m, al_cat(vn, al_cat(":", al_str(kv))), true); }, [&]() { return ne_m; });
      return xa_air_r2jt_facts(
        p,
        blocks,
        idom,
        pred_cnt,
        def_m,
        inst_tgts,
        em1,
        nm1,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Match a 1-instruction `(l.eq x (i K))` + `br` join block `J` (0/1 param; no `inst-tgts`, no `term-attrs`, no facts/escape).
// local
[[nodiscard]] AlVal xa_air_r2jt_match_join(auto fn, auto jblk, int64_t jid, auto blocks, int64_t nb, auto inst_tgts) {
  const auto iv = xa_air_blk_insts(jblk);
  const auto tm = xa_air_blk_term(jblk);
  const auto jat = xa_air_blk_attrs(jblk);
  const auto jps = xa_air_blk_params(jblk);
  if ((!(al_len(iv) == int64_t{1})) ||
    al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm))) ||
    al_has(inst_tgts, al_str(xa_air_blk_name(jblk))) ||
    al_truthy(xa_air_v_has_attr_p(jat, "handler")) ||
    al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) ||
    (al_is_pair(jps) && al_is_pair(al_tail(jps)))) {
    return nullptr;
  } else {
    const auto ci = al_at_c<0>(iv);
    const auto ds = xa_air_inst_dsts(ci);
    const auto cas = xa_air_inst_args(ci);
    const auto tas = xa_air_term_args(tm);
    const auto p0 = al_if(al_is_pair(jps), [&]() { return xa_air_v_param_name(al_head(jps)); }, [&]() { return nullptr; });
    const auto cd = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto esc_d = [&]() -> AlVal {
      if (al_is_null(cd)) {
        return AlMap{};
      } else if (al_is_null(p0)) {
        return al_put(AlMap{}, cd, true);
      } else {
        return al_put(al_put(AlMap{}, p0, true), cd, true);
      }
    }();
    const auto p0_ok = al_and(
      (!al_is_null(cd)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_air_inst_facts(ci)),
          [&]() -> AlVal {
            return al_and(
              xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)),
              [&]() -> AlVal {
                return al_and(
                  (al_is_null(p0) ||
                    (!(al_equal(p0, al_if((al_is_pair(cas) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var"))), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, cas)); }, [&]() { return ""; }))))),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_r2u_no_esc(blocks, int64_t{0}, nb, al_put(AlMap{}, jid, true), esc_d),
                      [&]() -> AlVal {
                        return xa_air_r2u_facts_clean_p(fn, blocks, esc_d);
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
    if (al_truthy(p0_ok) &&
      al_equal(al_str(xa_air_inst_op(ci)), "l.eq") &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), cd) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_truthy(xa_air_r2u_no_esc_ops(
        al_nth(int64_t{2}, al_nth(int64_t{1}, tas)),
        al_put(AlMap{}, cd, true)
      )) &&
      al_truthy(xa_air_r2u_no_esc_ops(
        al_nth(int64_t{2}, al_nth(int64_t{2}, tas)),
        al_put(AlMap{}, cd, true)
      ))) {
      return al_list(
        xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
        xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
        al_nth(int64_t{1}, tas),
        al_nth(int64_t{2}, tas),
        p0
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2jt_tgt_ok_p(auto bref, auto blkidx, auto blocks, auto inst_tgts) {
  const auto nm = al_str(xa_air_v_op_arg1(bref));
  const auto sid = al_get(blkidx, nm);
  return al_and(
    (!al_is_null(sid)),
    [&]() -> AlVal {
      return al_and(
        (!(al_has(inst_tgts, nm))),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto sat = xa_air_blk_attrs(al_vec_ref(blocks, sid));
            return ((!(al_truthy(xa_air_v_has_attr_p(sat, "handler")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(sat, "loop-header")))));
          }();
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r2jt_scan(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto idom, auto pred_cnt, auto def_m, auto inst_tgts, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "jump"))) ||
      (!al_is_null(xa_air_term_attrs(tm)))) {
      return xa_air_r2jt_scan(
        fn,
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        idom,
        pred_cnt,
        def_m,
        inst_tgts,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto bref = al_head(xa_air_term_args(tm));
      const auto jid = al_get(blkidx, al_str(xa_air_v_op_arg1(bref)));
      const auto mj = al_if(((!al_is_null(jid)) && (!(jid == b))), [&]() { return xa_air_r2jt_match_join(fn, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts); }, [&]() { return nullptr; });
      if (al_is_null(mj)) {
        return xa_air_r2jt_scan(
          fn,
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          idom,
          pred_cnt,
          def_m,
          inst_tgts,
          al_cons(blk, acc),
          chg
        );
      } else {
        const auto fs = xa_air_r2jt_facts(
          b,
          blocks,
          idom,
          pred_cnt,
          def_m,
          inst_tgts,
          AlMap{},
          AlMap{},
          int64_t{24}
        );
        const auto eq_v = al_get(al_head(fs), al_nth(int64_t{0}, mj));
        const auto is_t = ((!al_is_null(eq_v)) && al_equal(eq_v, al_nth(int64_t{1}, mj)));
        const auto is_f = (((!al_is_null(eq_v)) && (!(al_equal(eq_v, al_nth(int64_t{1}, mj))))) ||
          al_has(al_tail(fs), al_cat(al_nth(int64_t{0}, mj), al_cat(":", al_str(al_nth(int64_t{1}, mj))))));
        const auto raw_ref = al_if(al_truthy(is_t), [&]() { return al_nth(int64_t{2}, mj); }, [&]() { return al_nth(int64_t{3}, mj); });
        if ((!(al_truthy(is_t) || al_truthy(is_f))) ||
          (!(al_truthy(xa_air_r2jt_tgt_ok_p(raw_ref, blkidx, blocks, inst_tgts))))) {
          return xa_air_r2jt_scan(
            fn,
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            idom,
            pred_cnt,
            def_m,
            inst_tgts,
            al_cons(blk, acc),
            chg
          );
        } else {
          const auto p0 = al_nth(int64_t{4}, mj);
          const auto jargs = al_nth(int64_t{2}, bref);
          const auto new_ref = al_if(((!al_is_null(p0)) && al_is_pair(jargs)), [&]() { return al_head(xa_air_opt_subst_ops(al_list(raw_ref), al_put(AlMap{}, p0, al_head(jargs)), nullptr)); }, [&]() { return raw_ref; });
          const auto nbk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_mk_term("jump", al_list(new_ref), xa_air_term_src(tm), nullptr),
            xa_air_blk_attrs(blk)
          );
          return xa_air_r2jt_scan(
            fn,
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            idom,
            pred_cnt,
            def_m,
            inst_tgts,
            al_cons(nbk, acc),
            true
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2jt_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{4}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, bi));
      const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_r2jt_scan(
        fn,
        blocks,
        int64_t{0},
        nb,
        bi,
        idom,
        pred_cnt,
        def_m,
        inst_tgts,
        nullptr,
        nullptr
      );
      if (!al_truthy(al_tail(r))) {
        return fn;
      } else {
        return xa_air_r2jt_rounds(
          xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(r))),
          al_fx_sub(rem, int64_t{1})
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_jthread_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r2jt_rounds(fn, int64_t{4});
  }
}

// local
[[nodiscard]] int64_t xa_air_r2us_count_calls(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto fname, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_r2us_count_calls(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fname,
      xa_air_r2us_cc_insts(
        xa_air_blk_insts(al_vec_ref(blocks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blocks, b))),
        fname,
        acc
      )
    );
  }
}

// local
[[nodiscard]] int64_t xa_air_r2us_cc_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto hit = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname));
    return xa_air_r2us_cc_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fname,
      al_if(al_truthy(hit), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// W2B-2: Preheader-guarded 4x unrolling of tight strided single-store `nogc` inner loops
/// (`for (k = k0; k <= lim; k += step) buf[k] = val;`) -> 4 stores per branch + 0..3 cleanup tail.
// local
[[nodiscard]] AlVal xa_air_r2s2_find(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto preds_m, auto idom, auto inst_tgts) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto hblk = al_vec_ref(blocks, b);
    const auto hnm = al_str(xa_air_blk_name(hblk));
    const auto hat = xa_air_blk_attrs(hblk);
    const auto ps = al_get(preds_m, b);
    const auto hps = xa_air_blk_params(hblk);
    if ((!(al_truthy(xa_air_v_has_attr_p(hat, "loop-header")))) ||
      al_truthy(xa_air_v_has_attr_p(hat, "handler")) ||
      al_has(inst_tgts, hnm) ||
      (!(xa_list_len(ps) == int64_t{2}))) {
      return xa_air_r2s2_find(
        fn,
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        preds_m,
        idom,
        inst_tgts
      );
    } else {
      const auto p0 = al_nth(int64_t{0}, ps);
      const auto p1 = al_nth(int64_t{1}, ps);
      const auto pre = [&]() -> AlVal {
        if (al_truthy(xa_air_r1_dom_p(b, p0, idom, nb)) &&
          (!(al_truthy(xa_air_r1_dom_p(b, p1, idom, nb))))) {
          return p1;
        } else if (al_truthy(xa_air_r1_dom_p(b, p1, idom, nb)) &&
          (!(al_truthy(xa_air_r1_dom_p(b, p0, idom, nb))))) {
          return p0;
        } else {
          return int64_t{-1};
        }
      }();
      const auto lat = al_if((pre == p0), [&]() { return p1; }, [&]() { return p0; });
      const auto pblk = al_if((pre >= int64_t{0}), [&]() { return al_vec_ref(blocks, pre); }, [&]() { return nullptr; });
      const auto lblk = al_if((pre >= int64_t{0}), [&]() { return al_vec_ref(blocks, lat); }, [&]() { return nullptr; });
      const auto ptm = al_if(al_is_null(pblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(pblk); });
      const auto htm = xa_air_blk_term(hblk);
      const auto his = xa_air_blk_insts(hblk);
      const auto ltm = al_if(al_is_null(lblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(lblk); });
      const auto lis = al_if(al_is_null(lblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(lblk); });
      if ((pre < int64_t{0}) ||
        al_is_null(ptm) ||
        (!(al_equal(al_str(xa_air_term_op(ptm)), "jump"))) ||
        (!al_is_null(xa_air_term_attrs(ptm))) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(pblk), "handler")) ||
        al_has(inst_tgts, al_str(xa_air_blk_name(pblk))) ||
        al_is_null(htm) ||
        (!(al_equal(al_str(xa_air_term_op(htm)), "br"))) ||
        (!al_is_null(xa_air_term_attrs(htm))) ||
        (!(al_len(his) == int64_t{1})) ||
        al_is_null(ltm) ||
        (!(al_equal(al_str(xa_air_term_op(ltm)), "jump"))) ||
        (!al_is_null(xa_air_term_attrs(ltm))) ||
        (!(al_len(lis) == int64_t{2})) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(lblk), "handler")) ||
        al_has(inst_tgts, al_str(xa_air_blk_name(lblk))) ||
        (!(xa_list_len(hps) == int64_t{2})) ||
        (!(al_equal(al_str(xa_air_v_param_type(al_nth(int64_t{1}, hps))), "i64"))) ||
        (!al_is_null(xa_air_blk_params(lblk)))) {
        return xa_air_r2s2_find(
          fn,
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          preds_m,
          idom,
          inst_tgts
        );
      } else {
        const auto ci = al_at_c<0>(his);
        const auto cas = xa_air_inst_args(ci);
        const auto htas = xa_air_term_args(htm);
        const auto st_ins = al_at_c<0>(lis);
        const auto add_ins = al_at_c<1>(lis);
        const auto st_as = xa_air_inst_args(st_ins);
        const auto add_as = xa_air_inst_args(add_ins);
        const auto p0nm = xa_air_v_param_name(al_nth(int64_t{0}, hps));
        const auto ivnm = xa_air_v_param_name(al_nth(int64_t{1}, hps));
        const auto cds = xa_air_inst_dsts(ci);
        const auto cdnm = al_if((al_is_pair(cds) && al_is_null(al_tail(cds))), [&]() { return xa_air_v_dst_name(al_head(cds)); }, [&]() { return nullptr; });
        const auto ltas = al_nth(int64_t{2}, al_head(xa_air_term_args(ltm)));
        const auto ex_as = [&]() -> AlVal {
          if ((xa_list_len(htas) >= int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, htas)), al_sym("blk-ref"))) {
            return al_nth(int64_t{2}, al_nth(int64_t{1}, htas));
          } else {
            return nullptr;
          }
        }();
        const auto st_ty = al_if((al_is_pair(st_as) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, st_as)), al_sym("imm-type"))), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, st_as))); }, [&]() { return ""; });
        const auto raw_st = (al_equal(st_ty, "i8") ||
          al_equal(st_ty, "i16") ||
          al_equal(st_ty, "i32") ||
          al_equal(st_ty, "i64") ||
          al_equal(st_ty, "f32") ||
          al_equal(st_ty, "f64"));
        const auto ok = al_and(
          (!al_is_null(cdnm)),
          [&]() -> AlVal {
            return al_and(
              raw_st,
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_str(xa_air_inst_op(ci)), "l.gt"),
                  [&]() -> AlVal {
                    return al_and(
                      (xa_list_len(cas) == int64_t{2}),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(xa_air_inst_facts(ci)),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_null(xa_air_inst_facts(add_ins)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(add_ins)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), ivnm),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) > int64_t{8}),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) <= int64_t{1000000000}),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, htas)), al_sym("var")),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, htas)), cdnm),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          al_is_pair(ex_as),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              al_is_null(al_tail(ex_as)),
                                                                              [&]() -> AlVal {
                                                                                return al_and(
                                                                                  al_eq(xa_air_v_op_tag(al_head(ex_as)), al_sym("var")),
                                                                                  [&]() -> AlVal {
                                                                                    return al_and(
                                                                                      al_equal(xa_air_v_op_arg1(al_head(ex_as)), p0nm),
                                                                                      [&]() -> AlVal {
                                                                                        return al_and(
                                                                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, htas)), al_sym("blk-ref")),
                                                                                          [&]() -> AlVal {
                                                                                            return al_and(
                                                                                              al_equal(al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, htas))), lat),
                                                                                              [&]() -> AlVal {
                                                                                                return al_and(
                                                                                                  xa_air_r2u_no_esc(
                                                                                                    blocks,
                                                                                                    int64_t{0},
                                                                                                    nb,
                                                                                                    al_put(al_put(AlMap{}, b, true), lat, true),
                                                                                                    al_put(al_put(al_put(AlMap{}, p0nm, true), ivnm, true), cdnm, true)
                                                                                                  ),
                                                                                                  [&]() -> AlVal {
                                                                                                    return al_and(
                                                                                                      al_equal(al_str(xa_air_inst_op(st_ins)), "l.storex"),
                                                                                                      [&]() -> AlVal {
                                                                                                        return al_and(
                                                                                                          (xa_list_len(st_as) == int64_t{6}),
                                                                                                          [&]() -> AlVal {
                                                                                                            return al_and(
                                                                                                              al_is_null(xa_air_inst_attrs(st_ins)),
                                                                                                              [&]() -> AlVal {
                                                                                                                return al_and(
                                                                                                                  al_is_null(xa_air_inst_facts(st_ins)),
                                                                                                                  [&]() -> AlVal {
                                                                                                                    return al_and(
                                                                                                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, st_as)), al_sym("var")),
                                                                                                                      [&]() -> AlVal {
                                                                                                                        return al_and(
                                                                                                                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, st_as)), p0nm),
                                                                                                                          [&]() -> AlVal {
                                                                                                                            return al_and(
                                                                                                                              al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, st_as)), al_sym("var")),
                                                                                                                              [&]() -> AlVal {
                                                                                                                                return al_and(
                                                                                                                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, st_as)), ivnm),
                                                                                                                                  [&]() -> AlVal {
                                                                                                                                    return al_and(
                                                                                                                                      al_equal(al_str(xa_air_inst_op(add_ins)), "l.add"),
                                                                                                                                      [&]() -> AlVal {
                                                                                                                                        return al_and(
                                                                                                                                          (xa_list_len(add_as) == int64_t{2}),
                                                                                                                                          [&]() -> AlVal {
                                                                                                                                            return al_and(
                                                                                                                                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, add_as)), al_sym("var")),
                                                                                                                                              [&]() -> AlVal {
                                                                                                                                                return al_and(
                                                                                                                                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, add_as)), ivnm),
                                                                                                                                                  [&]() -> AlVal {
                                                                                                                                                    return al_and(
                                                                                                                                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, add_as)), al_sym("var")),
                                                                                                                                                      [&]() -> AlVal {
                                                                                                                                                        return al_and(
                                                                                                                                                          [&]() -> AlVal {
                                                                                                                                                            const auto anm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(add_ins)));
                                                                                                                                                            const auto loc_d = al_put(al_put(al_put(al_put(AlMap{}, p0nm, true), ivnm, true), cdnm, true), anm, true);
                                                                                                                                                            return al_and(
                                                                                                                                                              xa_air_r2u_no_esc_ops(
                                                                                                                                                                al_list(
                                                                                                                                                                  al_nth(int64_t{3}, st_as),
                                                                                                                                                                  al_nth(int64_t{4}, st_as),
                                                                                                                                                                  al_nth(int64_t{5}, st_as),
                                                                                                                                                                  al_nth(int64_t{1}, add_as)
                                                                                                                                                                ),
                                                                                                                                                                loc_d
                                                                                                                                                              ),
                                                                                                                                                              [&]() -> AlVal {
                                                                                                                                                                return xa_air_r2u_facts_clean_p(fn, blocks, loc_d);
                                                                                                                                                              }
                                                                                                                                                            );
                                                                                                                                                          }(),
                                                                                                                                                          [&]() -> AlVal {
                                                                                                                                                            return ((xa_list_len(ltas) == int64_t{2}) &&
                                                                                                                                                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ltas)), al_sym("var")) &&
                                                                                                                                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ltas)), p0nm) &&
                                                                                                                                                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ltas)), al_sym("var")) &&
                                                                                                                                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ltas)), xa_air_v_dst_name(al_head(xa_air_inst_dsts(add_ins)))));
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
        if (al_truthy(ok)) {
          return al_list(
            b,
            pre,
            lat,
            xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
            xa_air_v_op_arg1(al_nth(int64_t{1}, add_as))
          );
        } else {
          return xa_air_r2s2_find(
            fn,
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            preds_m,
            idom,
            inst_tgts
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_unroll2_strided_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, bi));
      const auto preds_m = xa_air_r2u_preds(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto hit = xa_air_r2s2_find(
        fn,
        blocks,
        int64_t{1},
        nb,
        bi,
        preds_m,
        idom,
        xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{})
      );
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto hbid = al_nth(int64_t{0}, hit);
        const auto pre = al_nth(int64_t{1}, hit);
        const auto lat = al_nth(int64_t{2}, hit);
        const auto lim = al_nth(int64_t{3}, hit);
        const auto sv = al_nth(int64_t{4}, hit);
        const auto hblk = al_vec_ref(blocks, hbid);
        const auto hnm = al_str(xa_air_blk_name(hblk));
        const auto pblk = al_vec_ref(blocks, pre);
        const auto ptm = xa_air_blk_term(pblk);
        const auto st_as = xa_air_inst_args(al_at_c<0>(xa_air_blk_insts(al_vec_ref(blocks, lat))));
        const auto p0 = al_nth(int64_t{0}, xa_air_blk_params(hblk));
        const auto p_args = al_nth(int64_t{2}, al_head(xa_air_term_args(ptm)));
        const auto h4p_nm = xa_air_opt_loop_fresh_blk(al_cat(hnm, "_s4p"), "", int64_t{0}, bi, AlMap{});
        const auto h4_nm = xa_air_opt_loop_fresh_blk(
          al_cat(hnm, "_s4h"),
          "",
          int64_t{0},
          bi,
          al_put(AlMap{}, h4p_nm, true)
        );
        const auto b4_nm = xa_air_opt_loop_fresh_blk(
          al_cat(hnm, "_s4b"),
          "",
          int64_t{0},
          bi,
          al_put(al_put(AlMap{}, h4p_nm, true), h4_nm, true)
        );
        const auto sm1 = xa_air_opt_loop_fresh_blk("_s4_m1", "", hbid, vt, AlMap{});
        const auto sg = xa_air_opt_loop_fresh_blk("_s4_g", "", hbid, vt, al_put(AlMap{}, sm1, true));
        const auto s2 = xa_air_opt_loop_fresh_blk(
          "_s4_s2",
          "",
          hbid,
          vt,
          al_put(al_put(AlMap{}, sm1, true), sg, true)
        );
        const auto s3 = xa_air_opt_loop_fresh_blk(
          "_s4_s3",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(AlMap{}, sm1, true), sg, true), s2, true)
        );
        const auto s4 = xa_air_opt_loop_fresh_blk(
          "_s4_s4",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(AlMap{}, sm1, true), sg, true), s2, true), s3, true)
        );
        const auto lm3 = xa_air_opt_loop_fresh_blk(
          "_s4_lm",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(al_put(AlMap{}, sm1, true), sg, true), s2, true), s3, true), s4, true)
        );
        const auto tk0 = al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, sm1, true), sg, true), s2, true), s3, true), s4, true), lm3, true);
        const auto p0_4 = xa_air_opt_loop_fresh_blk("_s4_v", "", hbid, vt, tk0);
        const auto k0 = xa_air_opt_loop_fresh_blk("_s4_k0", "", hbid, vt, al_put(tk0, p0_4, true));
        const auto c4 = xa_air_opt_loop_fresh_blk(
          "_s4_c",
          "",
          hbid,
          vt,
          al_put(al_put(tk0, p0_4, true), k0, true)
        );
        const auto k1 = xa_air_opt_loop_fresh_blk(
          "_s4_k1",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(tk0, p0_4, true), k0, true), c4, true)
        );
        const auto k2 = xa_air_opt_loop_fresh_blk(
          "_s4_k2",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(tk0, p0_4, true), k0, true), c4, true), k1, true)
        );
        const auto k3 = xa_air_opt_loop_fresh_blk(
          "_s4_k3",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(al_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true)
        );
        const auto k4 = xa_air_opt_loop_fresh_blk(
          "_s4_k4",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(al_put(al_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true), k3, true)
        );
        const auto maxs = al_shr(lim, int64_t{2});
        const auto h_ex = al_nth(int64_t{1}, xa_air_term_args(xa_air_blk_term(hblk)));
        const auto ck0 = xa_air_opt_loop_fresh_blk(
          "_s4_ck",
          "",
          hbid,
          vt,
          al_put(al_put(al_put(al_put(al_put(al_put(al_put(tk0, p0_4, true), k0, true), c4, true), k1, true), k2, true), k3, true), k4, true)
        );
        const auto chk_nm = xa_air_opt_loop_fresh_blk(
          al_cat(hnm, "_s4c"),
          "",
          int64_t{0},
          bi,
          al_put(al_put(al_put(AlMap{}, h4p_nm, true), h4_nm, true), b4_nm, true)
        );
        const auto pis = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(
              xa_air_blk_insts(pblk),
              int64_t{0},
              al_len(xa_air_blk_insts(pblk)),
              nullptr
            )),
            al_list(
              xa_air_mk_inst(
                al_list(al_list(ck0, "b1")),
                "l.gt",
                al_list(al_nth(int64_t{1}, p_args), al_list(al_sym("imm-i"), lim)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          )
        );
        const auto npblk = xa_air_mk_blk(
          pre,
          xa_air_blk_name(pblk),
          xa_air_blk_params(pblk),
          pis,
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), ck0),
              al_list(al_sym("blk-ref"), xa_air_v_op_arg1(h_ex), al_list(al_nth(int64_t{0}, p_args))),
              al_list(al_sym("blk-ref"), chk_nm, nullptr)
            ),
            xa_air_term_src(ptm),
            nullptr
          ),
          xa_air_blk_attrs(pblk)
        );
        const auto chk_blk = xa_air_mk_blk(
          int64_t{-1},
          chk_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(sm1, "i64")),
                "l.sub",
                al_list(al_list(al_sym("var"), sv), al_list(al_sym("imm-i"), int64_t{1})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(sg, "b1")),
                "l.ult",
                al_list(al_list(al_sym("var"), sm1), al_list(al_sym("imm-i"), maxs)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), sg),
              al_list(al_sym("blk-ref"), h4p_nm, nullptr),
              al_list(al_sym("blk-ref"), hnm, p_args)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto h4p_blk = xa_air_mk_blk(
          int64_t{-1},
          h4p_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(s2, "i64")),
                "l.shl",
                al_list(al_list(al_sym("var"), sv), al_list(al_sym("imm-i"), int64_t{1})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(s3, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), s2), al_list(al_sym("var"), sv)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(s4, "i64")),
                "l.shl",
                al_list(al_list(al_sym("var"), sv), al_list(al_sym("imm-i"), int64_t{2})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(lm3, "i64")),
                "l.sub",
                al_list(al_list(al_sym("imm-i"), lim), al_list(al_sym("var"), s3)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), h4_nm, p_args)),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto h4_blk = xa_air_mk_blk(
          int64_t{-1},
          h4_nm,
          al_list(al_cons(p0_4, al_tail(p0)), al_list(k0, "i64", nullptr)),
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(c4, "b1")),
                "l.gt",
                al_list(al_list(al_sym("var"), k0), al_list(al_sym("var"), lm3)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), c4),
              al_list(
                al_sym("blk-ref"),
                hnm,
                al_list(al_list(al_sym("var"), p0_4), al_list(al_sym("var"), k0))
              ),
              al_list(al_sym("blk-ref"), b4_nm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          al_list("loop-header")
        );
        const auto b4_blk = xa_air_mk_blk(
          int64_t{-1},
          b4_nm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_nth(int64_t{0}, st_as),
                  al_list(al_sym("var"), p0_4),
                  al_list(al_sym("var"), k0),
                  al_nth(int64_t{3}, st_as),
                  al_nth(int64_t{4}, st_as),
                  al_nth(int64_t{5}, st_as)
                ),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(k1, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), k0), al_list(al_sym("var"), sv)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_nth(int64_t{0}, st_as),
                  al_list(al_sym("var"), p0_4),
                  al_list(al_sym("var"), k1),
                  al_nth(int64_t{3}, st_as),
                  al_nth(int64_t{4}, st_as),
                  al_nth(int64_t{5}, st_as)
                ),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(k2, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), k0), al_list(al_sym("var"), s2)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_nth(int64_t{0}, st_as),
                  al_list(al_sym("var"), p0_4),
                  al_list(al_sym("var"), k2),
                  al_nth(int64_t{3}, st_as),
                  al_nth(int64_t{4}, st_as),
                  al_nth(int64_t{5}, st_as)
                ),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(k3, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), k0), al_list(al_sym("var"), s3)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_nth(int64_t{0}, st_as),
                  al_list(al_sym("var"), p0_4),
                  al_list(al_sym("var"), k3),
                  al_nth(int64_t{3}, st_as),
                  al_nth(int64_t{4}, st_as),
                  al_nth(int64_t{5}, st_as)
                ),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(k4, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), k0), al_list(al_sym("var"), s4)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "jump",
            al_list(
              al_list(
                al_sym("blk-ref"),
                h4_nm,
                al_list(al_list(al_sym("var"), p0_4), al_list(al_sym("var"), k4))
              )
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto blks1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, pre, npblk), nullptr);
        return xa_air_opt_rebuild_fn(
          fn,
          xa_air_opt_l_append_blks(
            blks1,
            int64_t{0},
            nb,
            al_list(chk_blk, h4p_blk, h4_blk, b4_blk),
            nullptr
          )
        );
      }
    }
  }
}

/// W2B-1: Store-Seeded Bottom-Up 2-Lane `(vec f64 2)` SLP Vectorizer (zero false cross-field pairings).
/// Step 1: Collect adjacent `f64` store seeds `(base, d) + (base, d+8)` and walk backwards through isomorphic
/// `l.fadd`/`l.fsub`/`l.fmul` trees to exact `(base, o) + (base, o+8)` load pairs (`want-ld`: `p0|p1 -> t`).
/// Step 2: Run the O(N) forward emitter ONLY on load pairs in `want-ld` (guaranteeing exact `(x,y)` & `(vx,vy)` pairing!).
// local
[[nodiscard]] AlVal xa_air_r2v_store_seeds(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc) {
  if (al_fx_add(i, int64_t{1}) >= n) {
    return acc;
  } else {
    const auto i0 = al_vec_ref(insts, i);
    const auto i1 = al_vec_ref(insts, al_fx_add(i, int64_t{1}));
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto ok = al_and(
      al_equal(al_str(xa_air_inst_op(i0)), "l.store"),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_inst_op(i1)), "l.store"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(a0) == int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(a1) == int64_t{4}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("imm-type")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a0))), "f64"),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("imm-type")),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a1))), "f64"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), xa_air_v_op_arg1(al_nth(int64_t{1}, a1))),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a1)), al_sym("imm-i")),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, a0))),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, a1))),
                                                              [&]() -> AlVal {
                                                                return ((al_fx_add(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{8}) == xa_air_v_op_arg1(al_nth(int64_t{2}, a1))) &&
                                                                  al_is_null(xa_air_inst_attrs(i0)) &&
                                                                  al_is_null(xa_air_inst_attrs(i1)) &&
                                                                  al_is_null(xa_air_inst_facts(i0)) &&
                                                                  al_is_null(xa_air_inst_facts(i1)) &&
                                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, a0)), al_sym("var")) &&
                                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, a1)), al_sym("var")));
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
          }
        );
      }
    );
    if (al_truthy(ok)) {
      return xa_air_r2v_store_seeds(
        insts,
        al_fx_add(i, int64_t{2}),
        n,
        al_cons(al_cons(xa_air_v_op_arg1(al_nth(int64_t{3}, a0)), xa_air_v_op_arg1(al_nth(int64_t{3}, a1))), acc)
      );
    } else {
      return xa_air_r2v_store_seeds(insts, al_fx_add(i, int64_t{1}), n, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_want_walk(auto wl, auto def_m, auto pos_m, auto seen, auto want_ld, auto want_bin, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return al_cons(want_ld, want_bin);
  } else {
    const auto pr = al_head(wl);
    const auto a = al_head(pr);
    const auto b = al_tail(pr);
    const auto pk = al_cat(a, al_cat("|", b));
    if (al_equal(a, b) || al_has(seen, pk)) {
      return xa_air_r2v_want_walk(al_tail(wl), def_m, pos_m, seen, want_ld, want_bin, fuel);
    } else {
      const auto seen1 = al_put(seen, pk, true);
      const auto ia = al_get(def_m, a);
      const auto ib = al_get(def_m, b);
      if (al_is_null(ia) || al_is_null(ib)) {
        return xa_air_r2v_want_walk(
          al_tail(wl),
          def_m,
          pos_m,
          seen1,
          want_ld,
          want_bin,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        const auto oa = al_str(xa_air_inst_op(ia));
        const auto ob = al_str(xa_air_inst_op(ib));
        const auto aa = xa_air_inst_args(ia);
        const auto ab = xa_air_inst_args(ib);
        const auto pa = al_get(pos_m, a);
        const auto pb = al_get(pos_m, b);
        if (al_equal(oa, "l.load") &&
          al_equal(ob, "l.load") &&
          (xa_list_len(aa) == int64_t{3}) &&
          (xa_list_len(ab) == int64_t{3}) &&
          al_is_null(xa_air_inst_attrs(ia)) &&
          al_is_null(xa_air_inst_attrs(ib)) &&
          al_is_null(xa_air_inst_facts(ia)) &&
          al_is_null(xa_air_inst_facts(ib)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aa)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, aa))), "f64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ab)), al_sym("imm-type")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, ab))), "f64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aa)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ab)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, aa)), xa_air_v_op_arg1(al_nth(int64_t{1}, ab))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, aa)), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ab)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, aa)))) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, ab)))) &&
          (al_fx_add(xa_air_v_op_arg1(al_nth(int64_t{2}, aa)), int64_t{8}) == xa_air_v_op_arg1(al_nth(int64_t{2}, ab)))) {
          return xa_air_r2v_want_walk(
            al_tail(wl),
            def_m,
            pos_m,
            seen1,
            al_put(want_ld, pk, al_cons(a, b)),
            want_bin,
            al_fx_sub(fuel, int64_t{1})
          );
        } else if ((!al_is_null(pa)) &&
          (!al_is_null(pb)) &&
          (pa < pb) &&
          al_is_null(xa_air_inst_attrs(ia)) &&
          al_is_null(xa_air_inst_attrs(ib)) &&
          al_is_null(xa_air_inst_facts(ia)) &&
          al_is_null(xa_air_inst_facts(ib)) &&
          al_equal(oa, ob) &&
          (!al_is_null(xa_air_r2v_fop(oa))) &&
          (xa_list_len(aa) == int64_t{2}) &&
          (xa_list_len(ab) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aa)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ab)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aa)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ab)), al_sym("var"))) {
          const auto wb1 = al_put(want_bin, a, al_list(
            b,
            oa,
            xa_air_v_op_arg1(al_nth(int64_t{0}, aa)),
            xa_air_v_op_arg1(al_nth(int64_t{1}, aa)),
            xa_air_v_op_arg1(al_nth(int64_t{0}, ab)),
            xa_air_v_op_arg1(al_nth(int64_t{1}, ab))
          ));
          return xa_air_r2v_want_walk(
            al_cons(al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, aa)), xa_air_v_op_arg1(al_nth(int64_t{0}, ab))), al_cons(al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, aa)), xa_air_v_op_arg1(al_nth(int64_t{1}, ab))), al_tail(wl))),
            def_m,
            pos_m,
            seen1,
            want_ld,
            wb1,
            al_fx_sub(fuel, int64_t{1})
          );
        } else {
          return xa_air_r2v_want_walk(
            al_tail(wl),
            def_m,
            pos_m,
            seen1,
            want_ld,
            want_bin,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      }
    }
  }
}

/// Resolve paired operand `(a, b)` into `'vec` or `'sca` (broadcast) when BOTH are already ready in `lane-m` / `def-before`.
// local
[[nodiscard]] AlVal xa_air_r2v_pair_ready(auto a, auto b, auto lane_m, auto pair_m) {
  if (al_equal(a, b)) {
    return al_cons(al_sym("sca"), a);
  } else if (!(al_is_null(al_get(pair_m, al_cat(a, al_cat("|", b)))))) {
    return al_cons(al_sym("vec"), al_get(pair_m, al_cat(a, al_cat("|", b))));
  } else {
    const auto la = al_get(lane_m, a);
    const auto lb = al_get(lane_m, b);
    if ((!al_is_null(la)) &&
      (!al_is_null(lb)) &&
      al_equal(al_nth(int64_t{0}, la), al_nth(int64_t{0}, lb)) &&
      (al_nth(int64_t{1}, la) == int64_t{0}) &&
      (al_nth(int64_t{1}, lb) == int64_t{1})) {
      return al_cons(al_sym("vec"), al_nth(int64_t{0}, la));
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_v2ty() {
  return al_list(al_sym("vec"), "f64", int64_t{2});
}

// local
[[nodiscard]] AlVal xa_air_r2v_fop(auto op) {
  if (al_equal(op, "l.fadd")) {
    return "v.add";
  } else if (al_equal(op, "l.fsub")) {
    return "v.sub";
  } else if (al_equal(op, "l.fmul")) {
    return "v.mul";
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_lkey(auto opnd, auto lane_m, int64_t want_lane) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto le = al_get(lane_m, vn);
    if ((!al_is_null(le)) && (al_nth(int64_t{1}, le) == want_lane)) {
      return al_cons(al_sym("vec"), al_nth(int64_t{0}, le));
    } else {
      return al_cons(al_sym("sca"), vn);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_emit_vec_op(auto opnd_k, auto v2ty, auto pfx, auto vt, auto taken, auto acc) {
  if (al_eq(al_head(opnd_k), al_sym("vec"))) {
    return al_list(al_list(al_sym("var"), al_tail(opnd_k)), acc, taken);
  } else {
    const auto bnm = xa_air_opt_loop_fresh_blk(pfx, "_bc", int64_t{0}, vt, taken);
    const auto bins = xa_air_mk_inst(
      al_list(al_list(bnm, v2ty)),
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), v2ty), al_list(al_sym("var"), al_tail(opnd_k))),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(al_list(al_sym("var"), bnm), al_cons(bins, acc), al_put(taken, bnm, true));
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_blk_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto p0_m, auto p1_m, auto want_bin, auto vt, auto taken, auto lane_m, auto pair_m, auto skip_b, auto bin_m, auto pend_st, auto fwd_m, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(al_if(al_is_null(pend_st), [&]() { return acc; }, [&]() { return al_cons(al_nth(int64_t{3}, pend_st), acc); }))); }, [&]() { return insts; }),
      taken,
      sub_m,
      chg
    );
  } else {
    const auto ins_raw = al_vec_ref(insts, i);
    const auto ins0 = [&]() -> AlVal {
      if (al_len(fwd_m) == int64_t{0}) {
        return ins_raw;
      } else {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins_raw),
          xa_air_inst_op(ins_raw),
          xa_air_opt_subst_ops(xa_air_inst_args(ins_raw), fwd_m, nullptr),
          xa_air_inst_facts(ins_raw),
          xa_air_inst_src(ins_raw),
          xa_air_inst_attrs(ins_raw)
        );
      }
    }();
    const auto op = al_str(xa_air_inst_op(ins0));
    const auto as = xa_air_inst_args(ins0);
    const auto ds = xa_air_inst_dsts(ins0);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dnm = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto v2ty = xa_air_r2v_v2ty();
    if ((!al_is_null(pend_st)) &&
      al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_is_null(xa_air_inst_attrs(ins0)) &&
      al_is_null(xa_air_inst_facts(ins0)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_nth(int64_t{0}, pend_st)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), al_fx_add(al_nth(int64_t{1}, pend_st), int64_t{8})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto blim = xa_air_r2v_f64_lim_scan(
          xa_air_v_val_facts(al_nth(int64_t{0}, pend_st), vt),
          int64_t{-1},
          nullptr
        );
        return ((blim > int64_t{0}) &&
          (al_nth(int64_t{1}, pend_st) >= int64_t{11}) &&
          (al_fx_add(al_nth(int64_t{1}, pend_st), int64_t{16}) <= blim));
      }()) &&
      (!(al_is_null(al_get(pair_m, al_cat(al_nth(int64_t{2}, pend_st), al_cat("|", xa_air_v_op_arg1(al_nth(int64_t{3}, as))))))))) {
      const auto vv = al_get(pair_m, al_cat(al_nth(int64_t{2}, pend_st), al_cat("|", xa_air_v_op_arg1(al_nth(int64_t{3}, as)))));
      const auto vst = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(
          al_list(al_sym("imm-type"), v2ty),
          al_nth(int64_t{1}, as),
          al_list(al_sym("imm-i"), al_nth(int64_t{1}, pend_st)),
          al_list(al_sym("var"), vv)
        ),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        taken,
        lane_m,
        pair_m,
        skip_b,
        bin_m,
        nullptr,
        fwd_m,
        sub_m,
        al_cons(vst, acc),
        true
      );
    } else if (al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_is_null(xa_air_inst_attrs(ins0)) &&
      al_is_null(xa_air_inst_facts(ins0)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("var"))) {
      const auto acc1 = al_if(al_is_null(pend_st), [&]() { return acc; }, [&]() { return al_cons(al_nth(int64_t{3}, pend_st), acc); });
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        taken,
        lane_m,
        pair_m,
        skip_b,
        bin_m,
        al_list(
          xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
          xa_air_v_op_arg1(al_nth(int64_t{2}, as)),
          xa_air_v_op_arg1(al_nth(int64_t{3}, as)),
          ins0
        ),
        fwd_m,
        sub_m,
        acc1,
        chg
      );
    } else if (!al_is_null(pend_st)) {
      return xa_air_r2v_blk_loop(
        insts,
        i,
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        taken,
        lane_m,
        pair_m,
        skip_b,
        bin_m,
        nullptr,
        fwd_m,
        sub_m,
        al_cons(al_nth(int64_t{3}, pend_st), acc),
        chg
      );
    } else if (al_truthy(one) && al_equal(op, "l.load") && al_has(p0_m, dnm)) {
      const auto p1 = al_get(p0_m, dnm);
      const auto vnm = xa_air_opt_loop_fresh_blk("_slp_ld", "", i, vt, taken);
      const auto vld = xa_air_mk_inst(
        al_list(al_list(vnm, v2ty)),
        "v.load",
        al_list(
          al_list(al_sym("imm-type"), v2ty),
          al_nth(int64_t{1}, as),
          al_nth(int64_t{2}, as)
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto e0 = xa_air_opt_loop_fresh_blk("_slp_e0_", "", i, vt, al_put(taken, vnm, true));
      const auto e1 = xa_air_opt_loop_fresh_blk(
        "_slp_e1_",
        "",
        i,
        vt,
        al_put(al_put(taken, vnm, true), e0, true)
      );
      const auto ex0 = xa_air_mk_inst(
        al_list(al_list(e0, "f64")),
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), vnm),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ex1 = xa_air_mk_inst(
        al_list(al_list(e1, "f64")),
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), vnm),
          al_list(al_sym("imm-i"), int64_t{1})
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto lm1 = al_put(al_put(al_put(al_put(lane_m, dnm, al_list(vnm, int64_t{0})), p1, al_list(vnm, int64_t{1})), e0, al_list(vnm, int64_t{0})), e1, al_list(vnm, int64_t{1}));
      const auto pm1 = al_put(al_put(pair_m, al_cat(dnm, al_cat("|", p1)), vnm), al_cat(e0, al_cat("|", e1)), vnm);
      const auto tk1 = al_put(al_put(al_put(taken, vnm, true), e0, true), e1, true);
      const auto fm1 = al_put(al_put(fwd_m, dnm, al_list(al_sym("var"), e0)), p1, al_list(al_sym("var"), e1));
      const auto sm1 = al_put(al_put(sub_m, dnm, al_list(al_sym("var"), e0)), p1, al_list(al_sym("var"), e1));
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        tk1,
        lm1,
        pm1,
        skip_b,
        bin_m,
        nullptr,
        fm1,
        sm1,
        al_cons(ex1, al_cons(ex0, al_cons(vld, acc))),
        true
      );
    } else if (al_truthy(one) && ((al_equal(op, "l.load") && al_has(p1_m, dnm)) || al_has(skip_b, dnm))) {
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        taken,
        lane_m,
        pair_m,
        skip_b,
        bin_m,
        nullptr,
        fwd_m,
        sub_m,
        acc,
        true
      );
    } else if (al_truthy(one) &&
      al_has(want_bin, dnm) &&
      al_truthy([&]() -> AlVal {
        const auto wb = al_get(want_bin, dnm);
        const auto ra = xa_air_r2v_pair_ready(al_nth(int64_t{2}, wb), al_nth(int64_t{4}, wb), lane_m, pair_m);
        const auto rb = xa_air_r2v_pair_ready(al_nth(int64_t{3}, wb), al_nth(int64_t{5}, wb), lane_m, pair_m);
        return ((!al_is_null(ra)) &&
          (!al_is_null(rb)) &&
          (al_eq(al_head(ra), al_sym("vec")) || al_eq(al_head(rb), al_sym("vec"))));
      }())) {
      const auto wb = al_get(want_bin, dnm);
      const auto bnm = al_nth(int64_t{0}, wb);
      const auto bop = al_nth(int64_t{1}, wb);
      const auto ra = xa_air_r2v_pair_ready(al_nth(int64_t{2}, wb), al_nth(int64_t{4}, wb), lane_m, pair_m);
      const auto rb = xa_air_r2v_pair_ready(al_nth(int64_t{3}, wb), al_nth(int64_t{5}, wb), lane_m, pair_m);
      const auto ea = xa_air_r2v_emit_vec_op(ra, v2ty, al_cat("_slp_a", al_str(i)), vt, taken, acc);
      const auto eb = xa_air_r2v_emit_vec_op(
        rb,
        v2ty,
        al_cat("_slp_b", al_str(i)),
        vt,
        al_nth(int64_t{2}, ea),
        al_nth(int64_t{1}, ea)
      );
      const auto vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, al_nth(int64_t{2}, eb));
      const auto vins = xa_air_mk_inst(
        al_list(al_list(vnm, v2ty)),
        xa_air_r2v_fop(bop),
        al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto e0 = xa_air_opt_loop_fresh_blk(
        "_slp_x0_",
        "",
        i,
        vt,
        al_put(al_nth(int64_t{2}, eb), vnm, true)
      );
      const auto e1 = xa_air_opt_loop_fresh_blk(
        "_slp_x1_",
        "",
        i,
        vt,
        al_put(al_put(al_nth(int64_t{2}, eb), vnm, true), e0, true)
      );
      const auto ex0 = xa_air_mk_inst(
        al_list(al_list(e0, "f64")),
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), vnm),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ex1 = xa_air_mk_inst(
        al_list(al_list(e1, "f64")),
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), vnm),
          al_list(al_sym("imm-i"), int64_t{1})
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto tk1 = al_put(al_put(al_put(al_nth(int64_t{2}, eb), vnm, true), e0, true), e1, true);
      const auto lm1 = al_put(al_put(al_put(al_put(lane_m, dnm, al_list(vnm, int64_t{0})), bnm, al_list(vnm, int64_t{1})), e0, al_list(vnm, int64_t{0})), e1, al_list(vnm, int64_t{1}));
      const auto pm1 = al_put(al_put(pair_m, al_cat(dnm, al_cat("|", bnm)), vnm), al_cat(e0, al_cat("|", e1)), vnm);
      const auto fm1 = al_put(al_put(fwd_m, dnm, al_list(al_sym("var"), e0)), bnm, al_list(al_sym("var"), e1));
      const auto sm1 = al_put(al_put(sub_m, dnm, al_list(al_sym("var"), e0)), bnm, al_list(al_sym("var"), e1));
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        tk1,
        lm1,
        pm1,
        al_put(skip_b, bnm, true),
        bin_m,
        nullptr,
        fm1,
        sm1,
        al_cons(ex1, al_cons(ex0, al_cons(vins, al_nth(int64_t{1}, eb)))),
        true
      );
    } else if (al_truthy(one) &&
      (!al_is_null(xa_air_r2v_fop(op))) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_null(xa_air_inst_attrs(ins0)) &&
      al_is_null(xa_air_inst_facts(ins0))) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto k0a = xa_air_r2v_lkey(a0, lane_m, int64_t{0});
      const auto k0b = xa_air_r2v_lkey(a1, lane_m, int64_t{0});
      const auto k1a = xa_air_r2v_lkey(a0, lane_m, int64_t{1});
      const auto k1b = xa_air_r2v_lkey(a1, lane_m, int64_t{1});
      const auto has_v0 = ((!al_is_null(k0a)) &&
        (!al_is_null(k0b)) &&
        (al_eq(al_head(k0a), al_sym("vec")) || al_eq(al_head(k0b), al_sym("vec"))));
      const auto has_v1 = ((!al_is_null(k1a)) &&
        (!al_is_null(k1b)) &&
        (al_eq(al_head(k1a), al_sym("vec")) || al_eq(al_head(k1b), al_sym("vec"))));
      const auto bkey1 = al_if(al_truthy(has_v1), [&]() { return al_cat(op, al_cat(":", al_cat(al_str(al_head(k1a)), al_cat(":", al_cat(al_tail(k1a), al_cat("|", al_cat(al_str(al_head(k1b)), al_cat(":", al_tail(k1b))))))))); }, [&]() { return nullptr; });
      const auto hit0 = al_if(al_is_null(bkey1), [&]() { return nullptr; }, [&]() { return al_get(bin_m, bkey1); });
      if (!al_is_null(hit0)) {
        const auto ea = xa_air_r2v_emit_vec_op(k1a, v2ty, al_cat("_slp_a", al_str(i)), vt, taken, acc);
        const auto eb = xa_air_r2v_emit_vec_op(
          k1b,
          v2ty,
          al_cat("_slp_b", al_str(i)),
          vt,
          al_nth(int64_t{2}, ea),
          al_nth(int64_t{1}, ea)
        );
        const auto vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, al_nth(int64_t{2}, eb));
        const auto vins = xa_air_mk_inst(
          al_list(al_list(vnm, v2ty)),
          xa_air_r2v_fop(op),
          al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
          nullptr,
          nullptr,
          nullptr
        );
        const auto e0 = xa_air_opt_loop_fresh_blk(
          "_slp_x0_",
          "",
          i,
          vt,
          al_put(al_nth(int64_t{2}, eb), vnm, true)
        );
        const auto e1 = xa_air_opt_loop_fresh_blk(
          "_slp_x1_",
          "",
          i,
          vt,
          al_put(al_put(al_nth(int64_t{2}, eb), vnm, true), e0, true)
        );
        const auto ex0 = xa_air_mk_inst(
          al_list(al_list(e0, "f64")),
          "v.extract",
          al_list(
            al_list(al_sym("imm-type"), "f64"),
            al_list(al_sym("var"), vnm),
            al_list(al_sym("imm-i"), int64_t{0})
          ),
          nullptr,
          nullptr,
          nullptr
        );
        const auto ex1 = xa_air_mk_inst(
          al_list(al_list(e1, "f64")),
          "v.extract",
          al_list(
            al_list(al_sym("imm-type"), "f64"),
            al_list(al_sym("var"), vnm),
            al_list(al_sym("imm-i"), int64_t{1})
          ),
          nullptr,
          nullptr,
          nullptr
        );
        const auto tk1 = al_put(al_put(al_put(al_nth(int64_t{2}, eb), vnm, true), e0, true), e1, true);
        const auto lm1 = al_put(al_put(al_put(al_put(lane_m, hit0, al_list(vnm, int64_t{0})), dnm, al_list(vnm, int64_t{1})), e0, al_list(vnm, int64_t{0})), e1, al_list(vnm, int64_t{1}));
        const auto pm1 = al_put(al_put(pair_m, al_cat(hit0, al_cat("|", dnm)), vnm), al_cat(e0, al_cat("|", e1)), vnm);
        const auto fm1 = al_put(al_put(fwd_m, hit0, al_list(al_sym("var"), e0)), dnm, al_list(al_sym("var"), e1));
        const auto sm1 = al_put(sub_m, dnm, al_list(al_sym("var"), e1));
        return xa_air_r2v_blk_loop(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          p0_m,
          p1_m,
          want_bin,
          vt,
          tk1,
          lm1,
          pm1,
          skip_b,
          al_del(bin_m, bkey1),
          nullptr,
          fm1,
          sm1,
          al_cons(ex1, al_cons(ex0, al_cons(vins, al_nth(int64_t{1}, eb)))),
          true
        );
      } else if (al_truthy(has_v0)) {
        const auto bkey0 = al_cat(op, al_cat(":", al_cat(al_str(al_head(k0a)), al_cat(":", al_cat(al_tail(k0a), al_cat("|", al_cat(al_str(al_head(k0b)), al_cat(":", al_tail(k0b)))))))));
        return xa_air_r2v_blk_loop(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          p0_m,
          p1_m,
          want_bin,
          vt,
          taken,
          lane_m,
          pair_m,
          skip_b,
          al_put(bin_m, bkey0, dnm),
          nullptr,
          fwd_m,
          sub_m,
          al_cons(ins0, acc),
          chg
        );
      } else {
        return xa_air_r2v_blk_loop(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          p0_m,
          p1_m,
          want_bin,
          vt,
          taken,
          lane_m,
          pair_m,
          skip_b,
          bin_m,
          nullptr,
          fwd_m,
          sub_m,
          al_cons(ins0, acc),
          chg
        );
      }
    } else {
      return xa_air_r2v_blk_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        p0_m,
        p1_m,
        want_bin,
        vt,
        taken,
        lane_m,
        pair_m,
        skip_b,
        bin_m,
        nullptr,
        fwd_m,
        sub_m,
        al_cons(ins0, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vt, auto taken, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sub_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto ni = al_len(iv);
    const auto seeds = al_if((ni >= int64_t{8}), [&]() { return xa_air_r2v_store_seeds(iv, int64_t{0}, ni, nullptr); }, [&]() { return nullptr; });
    const auto dp = al_if(al_is_null(seeds), [&]() { return nullptr; }, [&]() { return xa_air_r2v_def_pos(iv, int64_t{0}, ni, AlMap{}, AlMap{}); });
    const auto wr = [&]() -> AlVal {
      if (al_is_null(dp)) {
        return nullptr;
      } else {
        return xa_air_r2v_want_walk(
          seeds,
          al_head(dp),
          al_tail(dp),
          AlMap{},
          AlMap{},
          AlMap{},
          int64_t{256}
        );
      }
    }();
    const auto want_ld = al_if(al_is_null(wr), [&]() { return nullptr; }, [&]() { return al_head(wr); });
    const auto want_bin = al_if(al_is_null(wr), [&]() { return nullptr; }, [&]() { return al_tail(wr); });
    const auto ldms = [&]() -> AlVal {
      if ((!al_is_null(want_ld)) && (al_len(want_ld) > int64_t{0})) {
        return xa_air_r2v_build_ld_maps(
          al_map_keys(want_ld),
          want_ld,
          al_tail(dp),
          iv,
          vt,
          AlMap{},
          AlMap{}
        );
      } else {
        return nullptr;
      }
    }();
    const auto r = [&]() -> AlVal {
      if ((!al_is_null(ldms)) && (al_len(al_head(ldms)) > int64_t{0})) {
        return xa_air_r2v_blk_loop(
          iv,
          int64_t{0},
          ni,
          al_head(ldms),
          al_tail(ldms),
          want_bin,
          vt,
          taken,
          AlMap{},
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr,
          AlMap{},
          AlMap{},
          nullptr,
          nullptr
        );
      } else {
        return al_list(iv, taken, AlMap{}, nullptr);
      }
    }();
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{3}, r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    const auto sm1 = al_if((al_len(al_nth(int64_t{2}, r)) == int64_t{0}), [&]() { return sub_m; }, [&]() { return xa_air_r2m_merge_map(al_map_keys(al_nth(int64_t{2}, r)), al_nth(int64_t{2}, r), sub_m); });
    return xa_air_r2v_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      al_nth(int64_t{1}, r),
      sm1,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_slp2_fn(auto fn) {
  const auto as = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(as, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(as, "no-loop-vec"))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto r = xa_air_r2v_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_fn_valtbl(fn),
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn;
    } else {
      const auto blks1 = al_nth(int64_t{0}, r);
      const auto sm = al_nth(int64_t{1}, r);
      if ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm))))) {
        return fn;
      } else {
        const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr); });
        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2));
      }
    }
  }
}

/// Record derived-bound (`ubv:`/`ub8v:`) and dominating `ult` (`ul:`/`um:`) facts along one branch edge in dom-prop `ptr-m`.
[[nodiscard]] AlVal xa_air_opt_dp_rel_edge(auto cinfo, auto pol, auto ptr_m, auto srng) {
  if (!al_is_pair(cinfo)) {
    return ptr_m;
  } else {
    const auto op0 = al_head(cinfo);
    const auto op = al_if(al_truthy(pol), [&]() { return op0; }, [&]() { return xa_air_opt_l_dp_neg_cmp(op0); });
    const auto a = al_nth(int64_t{1}, cinfo);
    const auto b = al_nth(int64_t{2}, cinfo);
    if (al_equal(op, "l.ult") &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(b), al_sym("var"))) {
      const auto ia = xa_air_v_op_arg1(a);
      const auto lb = xa_air_v_op_arg1(b);
      const auto p1 = al_put(ptr_m, al_cat("ul:", al_cat(ia, al_cat(":", lb))), true);
      const auto ak = al_get(ptr_m, al_cat("ak:", ia));
      const auto br = al_if(al_is_null(ak), [&]() { return nullptr; }, [&]() { return al_get(srng, al_head(ak)); });
      if ((!al_is_null(ak)) &&
        al_is_pair(br) &&
        (!al_is_null(al_head(br))) &&
        (al_head(br) >= int64_t{0}) &&
        (!al_is_null(al_tail(br))) &&
        (al_tail(br) <= int64_t{4611686018427387903LL})) {
        const auto mk = al_cat("um:", al_cat(al_head(ak), al_cat(":", lb)));
        const auto old = al_get(p1, mk);
        const auto p2 = al_put(p1, al_cat("ul:", al_cat(al_head(ak), al_cat(":", lb))), true);
        if (al_is_int(old) && (old >= al_tail(ak))) {
          return p2;
        } else {
          return al_put(p2, mk, al_tail(ak));
        }
      } else {
        return p1;
      }
    } else if (al_equal(op, "l.le") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.gt")) {
      const auto sw = (al_equal(op, "l.ge") || al_equal(op, "l.gt"));
      const auto lo_op = al_if(al_truthy(sw), [&]() { return b; }, [&]() { return a; });
      const auto hi_op = al_if(al_truthy(sw), [&]() { return a; }, [&]() { return b; });
      const auto st_p = (al_equal(op, "l.lt") || al_equal(op, "l.gt"));
      if (!(al_eq(xa_air_v_op_tag(lo_op), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(hi_op), al_sym("var")))) {
        return ptr_m;
      } else {
        const auto an = xa_air_v_op_arg1(lo_op);
        const auto bn = xa_air_v_op_arg1(hi_op);
        const auto ra = al_get(srng, an);
        if (!(al_is_pair(ra) && (!al_is_null(al_head(ra))) && (al_head(ra) >= int64_t{0}))) {
          return ptr_m;
        } else {
          const auto b8 = al_get(ptr_m, al_cat("lb8:", bn));
          const auto bu = al_get(ptr_m, al_cat("lb:", bn));
          if (al_is_pair(b8) &&
            (al_fx_add(al_tail(b8), (al_truthy(st_p) ? int64_t{1} : int64_t{0})) >= int64_t{1})) {
            return al_put(ptr_m, al_cat("ub8v:", an), al_cons(al_head(b8), al_fx_add(al_tail(b8), (al_truthy(st_p) ? int64_t{1} : int64_t{0}))));
          } else if (al_is_pair(bu) &&
            (al_fx_add(al_tail(bu), (al_truthy(st_p) ? int64_t{1} : int64_t{0})) >= int64_t{1})) {
            return al_put(ptr_m, al_cat("ubv:", an), al_cons(al_head(bu), al_fx_add(al_tail(bu), (al_truthy(st_p) ? int64_t{1} : int64_t{0}))));
          } else {
            return ptr_m;
          }
        }
      }
    } else {
      return ptr_m;
    }
  }
}

/// True when `iv[i..end-1]` consists exclusively of strictly pure, non-trapping scalar instructions.
// local
[[nodiscard]] AlVal xa_air_r2tc_pure_prefix_p(std::vector<AlVal> iv, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "h.const")) {
      return xa_air_r2tc_pure_prefix_p(iv, al_fx_add(i, int64_t{1}), end);
    } else {
      return nullptr;
    }
  }
}

/// True when every operand in `ops` is an immediate or a direct `(var p)` belonging to entry parameter set `pset`.
// local
[[nodiscard]] AlVal xa_air_r2tc_args_in_params_p(auto ops, auto pset) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto tg = xa_air_v_op_tag(al_head(ops));
    if (al_eq(tg, al_sym("imm-i")) ||
      al_eq(tg, al_sym("imm-f")) ||
      al_eq(tg, al_sym("imm-nil")) ||
      al_eq(tg, al_sym("imm-t")) ||
      al_eq(tg, al_sym("imm-sym")) ||
      (al_eq(tg, al_sym("var")) && al_has(pset, xa_air_v_op_arg1(al_head(ops))))) {
      return xa_air_r2tc_args_in_params_p(al_tail(ops), pset);
    } else {
      return nullptr;
    }
  }
}

/// Match a self-recursive function whose entry block has a strictly pure prefix ending in `br (l.eq (l.val.bits p_k) K) base rec`
/// where `base` is empty and ends in `tailcall`/`tailcall.u` using ONLY entry parameters or immediates.
// local
[[nodiscard]] AlVal xa_air_r2tc_match(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto bi = xa_air_fn_blkidx(fn);
  if ((nb < int64_t{3}) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blocks);
    const auto iv0 = xa_air_blk_insts(b0);
    const auto n0 = al_len(iv0);
    const auto tm0 = xa_air_blk_term(b0);
    if (al_is_null(tm0) ||
      (!(al_equal(al_str(xa_air_term_op(tm0)), "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm0))) ||
      (n0 < int64_t{2}) ||
      (n0 > int64_t{4}) ||
      (!(al_truthy(xa_air_r2tc_pure_prefix_p(iv0, int64_t{0}, al_fx_sub(n0, int64_t{1})))))) {
      return nullptr;
    } else {
      const auto ci = al_vec_ref(iv0, al_fx_sub(n0, int64_t{1}));
      const auto cop = al_str(xa_air_inst_op(ci));
      const auto cas = xa_air_inst_args(ci);
      const auto tas = xa_air_term_args(tm0);
      const auto ok = al_and(
        al_equal(cop, "l.eq"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(cas) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))),
                        [&]() -> AlVal {
                          return ((xa_list_len(tas) >= int64_t{3}) &&
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
                            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(xa_air_inst_dsts(ci)))) &&
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
                            al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tas))));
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
      const auto bid = al_if(al_truthy(ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
      const auto bb = al_if(al_is_null(bid), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, bid); });
      const auto tmb = al_if(al_is_null(bb), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(bb); });
      const auto tcop = al_if(al_is_null(tmb), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tmb)); });
      const auto pset = xa_air_opt_loop_dset(xa_air_blk_params(b0), AlMap{});
      const auto tc_ok = al_and(
        (!al_is_null(bb)),
        [&]() -> AlVal {
          return al_and(
            (al_len(xa_air_blk_insts(bb)) == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "handler")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "loop-header")))),
                    [&]() -> AlVal {
                      return al_and(
                        (al_equal(tcop, "tailcall") || al_equal(tcop, "tailcall.u")),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(xa_air_term_args(tmb)),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tmb))), al_sym("imm-sym")),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tmb)))), al_str(xa_air_fn_name(fn))))),
                                    [&]() -> AlVal {
                                      return xa_air_r2tc_args_in_params_p(al_tail(xa_air_term_args(tmb)), pset);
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
      const auto pidx = [&]() -> AlVal {
        if (al_truthy(tc_ok)) {
          return xa_air_r2rl_param_of(
            xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
            xa_air_blk_params(b0),
            iv0,
            iv0,
            int64_t{0}
          );
        } else {
          return int64_t{-1};
        }
      }();
      if (pidx < int64_t{0}) {
        return nullptr;
      } else {
        return al_list(
          pidx,
          xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
          xa_air_term_args(tmb),
          xa_air_term_attrs(tmb),
          bid,
          (al_equal(tcop, "tailcall.u") ? "call.u" : "call")
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2tc_find_call(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto fname, int64_t np, int64_t nret, int64_t skip_b, auto inst_tgts) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if ((b == skip_b) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk))) ||
      (!(al_truthy(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk))))))) {
      return xa_air_r2tc_find_call(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        fname,
        np,
        nret,
        skip_b,
        inst_tgts
      );
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto hit = xa_air_r2tc_find_inst(iv, int64_t{0}, al_len(iv), fname, np, nret);
      if (al_is_null(hit)) {
        return xa_air_r2tc_find_call(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          fname,
          np,
          nret,
          skip_b,
          inst_tgts
        );
      } else {
        return al_cons(b, hit);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2tc_find_inst(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname, int64_t np, int64_t nret) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      (xa_list_len(ds) == nret) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
      (xa_list_len(al_tail(as)) == np)) {
      return al_list(i, ins);
    } else {
      return xa_air_r2tc_find_inst(insts, al_fx_add(i, int64_t{1}), n, fname, np, nret);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2tc_fresh_dsts(auto ds, auto pfx, int64_t k, auto vt, auto taken, auto dacc, auto vacc) {
  if (al_is_null(ds)) {
    return al_list(al_reverse(dacc), al_reverse(vacc), taken);
  } else {
    const auto d = al_head(ds);
    const auto nm = xa_air_opt_loop_fresh_blk(pfx, "", k, vt, taken);
    return xa_air_r2tc_fresh_dsts(
      al_tail(ds),
      pfx,
      al_fx_add(k, int64_t{1}),
      vt,
      al_put(taken, nm, true),
      al_cons(al_list(nm, xa_air_v_dst_type(d)), dacc),
      al_cons(al_list(al_sym("var"), nm), vacc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_rec_tc_peel_fn(auto fn) {
  const auto sp = xa_air_r2tc_match(fn);
  if (al_is_null(sp)) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto site = xa_air_r2tc_find_call(
      blocks,
      int64_t{1},
      nb,
      al_str(xa_air_fn_name(fn)),
      xa_list_len(xa_air_fn_params(fn)),
      xa_list_len(xa_air_fn_rets(fn)),
      al_nth(int64_t{4}, sp),
      inst_tgts
    );
    if (al_is_null(site) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(al_vec_ref(blocks, al_nth(int64_t{4}, sp)))))) {
      return fn;
    } else {
      const auto pidx = al_nth(int64_t{0}, sp);
      const auto kval = al_nth(int64_t{1}, sp);
      const auto tc_args = al_nth(int64_t{2}, sp);
      const auto tc_attrs = al_nth(int64_t{3}, sp);
      const auto bid = al_nth(int64_t{0}, site);
      const auto idx = al_nth(int64_t{1}, site);
      const auto cins = al_nth(int64_t{2}, site);
      const auto cds = xa_air_inst_dsts(cins);
      const auto cargs = al_tail(xa_air_inst_args(cins));
      const auto blk = al_vec_ref(blocks, bid);
      const auto iv = xa_air_blk_insts(blk);
      const auto ni = al_len(iv);
      const auto ps0 = xa_air_blk_params(al_at_c<0>(blocks));
      const auto pmap = xa_air_r2j_bind_params(ps0, cargs, AlMap{});
      if (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap)))) {
        return fn;
      } else {
        const auto argk = al_nth(pidx, cargs);
        const auto is_val = al_equal(al_str(xa_air_v_param_type(al_nth(pidx, ps0))), "val");
        const auto vb = xa_air_opt_loop_fresh_blk("_tcb_", "", int64_t{0}, vt, AlMap{});
        const auto cm = xa_air_opt_loop_fresh_blk("_tcc_", "", int64_t{0}, vt, al_put(AlMap{}, vb, true));
        const auto tk0 = al_put(al_put(AlMap{}, vb, true), cm, true);
        const auto df = xa_air_r2tc_fresh_dsts(cds, "_tcf_", int64_t{0}, vt, tk0, nullptr, nullptr);
        const auto ds = xa_air_r2tc_fresh_dsts(
          cds,
          "_tcs_",
          int64_t{0},
          vt,
          al_nth(int64_t{2}, df),
          nullptr,
          nullptr
        );
        const auto fnm = xa_air_opt_loop_fresh_blk("tc_fast_", "", int64_t{0}, bi, AlMap{});
        const auto snm = xa_air_opt_loop_fresh_blk("tc_slow_", "", int64_t{0}, bi, al_put(AlMap{}, fnm, true));
        const auto cnm = xa_air_opt_loop_fresh_blk(
          "tc_cont_",
          "",
          int64_t{0},
          bi,
          al_put(al_put(AlMap{}, fnm, true), snm, true)
        );
        const auto pre_is = al_reverse(xa_air_opt_gvn_prefix(iv, int64_t{0}, idx, nullptr));
        const auto chk_is = [&]() -> AlVal {
          if (al_truthy(is_val)) {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(vb, "i64")),
                "l.val.bits",
                al_list(argk),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(cm, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), vb), al_list(al_sym("imm-i"), kval)),
                nullptr,
                nullptr,
                nullptr
              )
            );
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(cm, "b1")),
                "l.eq",
                al_list(argk, al_list(al_sym("imm-i"), kval)),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }();
        const auto nb_hd = xa_air_mk_blk(
          bid,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), cm),
              al_list(al_sym("blk-ref"), fnm, nullptr),
              al_list(al_sym("blk-ref"), snm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_air_blk_attrs(blk)
        );
        const auto f_args = al_cons(al_head(tc_args), xa_air_opt_subst_ops(al_tail(tc_args), pmap, nullptr));
        const auto f_attrs = [&]() -> AlVal {
          const auto mva = xa_air_v_get_attr(xa_air_inst_attrs(cins), "mv-exact");
          if (al_is_null(mva) || (!(al_is_null(xa_air_v_get_attr(tc_attrs, "mv-exact"))))) {
            return tc_attrs;
          } else {
            return al_cons(al_list("mv-exact", mva), tc_attrs);
          }
        }();
        const auto nb_f = xa_air_mk_blk(
          int64_t{-1},
          fnm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_nth(int64_t{0}, df),
                al_nth(int64_t{5}, sp),
                f_args,
                nullptr,
                xa_air_inst_src(cins),
                f_attrs
              )
            )
          ),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), cnm, al_nth(int64_t{1}, df))),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto nb_s = xa_air_mk_blk(
          int64_t{-1},
          snm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_nth(int64_t{0}, ds),
                xa_air_inst_op(cins),
                xa_air_inst_args(cins),
                xa_air_inst_facts(cins),
                xa_air_inst_src(cins),
                xa_air_inst_attrs(cins)
              )
            )
          ),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), cnm, al_nth(int64_t{1}, ds))),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto nb_c = xa_air_mk_blk(
          int64_t{-1},
          cnm,
          cds,
          xa_air_r1_vec_slice(iv, al_fx_add(idx, int64_t{1}), ni, nullptr),
          xa_air_blk_term(blk),
          xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), nullptr)
        );
        const auto blks1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, bid, nb_hd), nullptr);
        return xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, al_list(nb_f, nb_s, nb_c), nullptr)
          )
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2u_ren_he_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto vren, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    return xa_air_r2u_ren_he_insts(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      vren,
      al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, AlMap{}, "", "", "", nullptr),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// True when any target in `he-blk`'s terminator jumps back into `lset` (must reject in-place `he-clone-p`).
// local
[[nodiscard]] AlVal xa_air_r2u_he_reenters_ops(auto ops, auto lset, auto bi) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    const auto bid = al_get(bi, al_str(xa_air_v_op_arg1(al_head(ops))));
    if ((!al_is_null(bid)) && al_has(lset, bid)) {
      return true;
    } else {
      return xa_air_r2u_he_reenters_ops(al_tail(ops), lset, bi);
    }
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_r2u_he_reenters_ops(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      lset,
      bi
    );
  } else {
    return xa_air_r2u_he_reenters_ops(al_tail(ops), lset, bi);
  }
}

[[nodiscard]] AlVal xa_air_r2u_he_reenters_p(auto he_blk, auto lset, auto bi) {
  const auto tm = xa_air_blk_term(he_blk);
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    return xa_air_r2u_he_reenters_ops(xa_air_term_args(tm), lset, bi);
  }
}

/// True when SSA name is a hoisted or CSE'd 64-bit constant (`_lhk_*` or `_c64_*`) that must never be folded back inline.
[[nodiscard]] AlVal xa_air_opt_r2_hoisted_var_p(auto name) {
  return al_and(
    al_is_str(name),
    [&]() -> AlVal {
      return al_and(
        (al_len(name) >= int64_t{5}),
        [&]() -> AlVal {
          return (al_string_eq_at(name, int64_t{0}, "_lhk_") || al_string_eq_at(name, int64_t{0}, "_c64_"));
        }
      );
    }
  );
}

/// True when AIR operand references a hoisted 64-bit constant variable (`_lhk_*` or `_c64_*`).
[[nodiscard]] AlVal xa_air_opt_r2_hoisted_op_p(auto opnd) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("var")),
    [&]() -> AlVal {
      return xa_air_opt_r2_hoisted_var_p(xa_air_v_op_arg1(opnd));
    }
  );
}

/// Base-2 exponent in 1..63 for exact wrapping 64-bit powers of two (including -2^63 === 2^63 mod 2^64), else -1.
[[nodiscard]] int64_t xa_air_opt_r2_pow2_exp64(auto n) {
  if ((!al_is_int(n)) || al_is_f64(n)) {
    return int64_t{-1};
  } else if (n == int64_t{-9223372036854775807LL-1}) {
    return int64_t{63};
  } else if (n < int64_t{2}) {
    return int64_t{-1};
  } else {
    return xa_air_opt_u64_pow2_exp(n);
  }
}

/// Wrapping signed 64-bit constant evaluation for l.add, l.sub, and l.mul using exact arbitrary-precision arithmetic.
[[nodiscard]] AlVal xa_air_opt_r2_eval_bin64_arith(auto opstr, auto a, auto b) {
  if (!(al_truthy(xa_air_opt_kb_word_p(a)) && al_truthy(xa_air_opt_kb_word_p(b)))) {
    return nullptr;
  } else if (al_equal(opstr, "l.mul")) {
    return al_cons(true, xa_air_opt_kb_wrap((a * b)));
  } else if (al_equal(opstr, "l.add")) {
    return al_cons(true, xa_air_opt_kb_wrap((a + b)));
  } else if (al_equal(opstr, "l.sub")) {
    return al_cons(true, xa_air_opt_kb_wrap((a - b)));
  } else {
    return nullptr;
  }
}

/// Records non-hoisted wrapping `l.mul x C` shapes into `def-m` for downstream constant-multiply reassociation.
[[nodiscard]] AlVal xa_air_opt_r2_rec_mul_def(auto def_m, auto d0, auto opstr, auto a0, auto a1, auto ca, auto cb, auto valtbl) {
  if (!(al_equal(opstr, "l.mul"))) {
    return def_m;
  } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    (!al_is_null(cb)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(cb))) &&
    (!al_truthy(xa_air_opt_r2_hoisted_op_p(a1))) &&
    al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(al_sym("mul-imm"), a0, al_tail(cb)));
  } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    (!al_is_null(ca)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(ca))) &&
    (!al_truthy(xa_air_opt_r2_hoisted_op_p(a0))) &&
    al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(al_sym("mul-imm"), a1, al_tail(ca)));
  } else {
    return def_m;
  }
}

/// Classifies combined wrapping 64-bit multiplier `c` on `x-op` into `'const`, `'copy`, `'neg`, `'shl`, or `'mul`.
// local
[[nodiscard]] AlVal xa_air_opt_r2_mul_combine(auto x_op, auto c) {
  if (c == int64_t{0}) {
    return al_list(al_sym("const"), nullptr, int64_t{0});
  } else if (c == int64_t{1}) {
    return al_list(al_sym("copy"), x_op, int64_t{0});
  } else if (c == int64_t{-1}) {
    return al_list(al_sym("neg"), x_op, int64_t{0});
  } else {
    const auto k = xa_air_opt_r2_pow2_exp64(c);
    if (k >= int64_t{1}) {
      return al_list(al_sym("shl"), x_op, k);
    } else {
      return al_list(al_sym("mul"), x_op, c);
    }
  }
}

/// Matches wrapping 64-bit `(l.mul (l.mul x C1) C2)`, `(l.mul (l.shl x k) C2)`, and `(l.mul x -1)`.
/// Never touches hoisted `_lhk_*`/`_c64_*` constants or attributed instructions.
[[nodiscard]] AlVal xa_air_opt_r2_match_mul_reassoc(auto opstr, auto a0, auto a1, auto ca, auto cb, auto def_m, auto attrs) {
  if ((!(al_equal(opstr, "l.mul"))) ||
    (!al_is_null(attrs)) ||
    al_truthy(xa_air_opt_r2_hoisted_op_p(a0)) ||
    al_truthy(xa_air_opt_r2_hoisted_op_p(a1))) {
    return nullptr;
  } else {
    const auto vf = al_and(
      al_eq(xa_air_v_op_tag(a0), al_sym("var")),
      [&]() -> AlVal {
        return al_and((!al_is_null(cb)), [&]() -> AlVal { return xa_air_opt_kb_word_p(al_tail(cb)); });
      }
    );
    const auto vs = al_and(
      (!al_truthy(vf)),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(a1), al_sym("var")),
          [&]() -> AlVal {
            return al_and((!al_is_null(ca)), [&]() -> AlVal { return xa_air_opt_kb_word_p(al_tail(ca)); });
          }
        );
      }
    );
    const auto vop = [&]() -> AlVal {
      if (al_truthy(vf)) {
        return a0;
      } else if (al_truthy(vs)) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    const auto k2 = [&]() -> AlVal {
      if (al_truthy(vf)) {
        return al_tail(cb);
      } else if (al_truthy(vs)) {
        return al_tail(ca);
      } else {
        return nullptr;
      }
    }();
    const auto dv = al_if(al_is_null(vop), [&]() { return nullptr; }, [&]() { return al_get(def_m, xa_air_v_op_arg1(vop)); });
    if (al_is_null(vop)) {
      return nullptr;
    } else if (al_is_pair(dv) && al_eq(al_head(dv), al_sym("mul-imm"))) {
      return xa_air_opt_r2_mul_combine(
        al_nth(int64_t{1}, dv),
        xa_air_opt_kb_wrap((al_nth(int64_t{2}, dv) * k2))
      );
    } else if (al_is_pair(dv) &&
      al_eq(al_head(dv), al_sym("shl")) &&
      (al_nth(int64_t{2}, dv) >= int64_t{1}) &&
      (al_nth(int64_t{2}, dv) <= int64_t{63})) {
      const auto c = xa_air_opt_kb_wrap((xa_air_opt_kb_pow2(al_nth(int64_t{2}, dv)) * k2));
      const auto pk = xa_air_opt_r2_pow2_exp64(c);
      if (c == int64_t{0}) {
        return al_list(al_sym("const"), nullptr, int64_t{0});
      } else if (pk >= int64_t{1}) {
        return al_list(al_sym("shl"), al_nth(int64_t{1}, dv), pk);
      } else if ((al_nth(int64_t{2}, dv) < int64_t{3}) && al_truthy(xa_air_opt_kb_imm32_p(c))) {
        return al_list(al_sym("mul"), al_nth(int64_t{1}, dv), c);
      } else {
        return nullptr;
      }
    } else if (k2 == int64_t{-1}) {
      return al_list(al_sym("neg"), vop, int64_t{0});
    } else {
      return nullptr;
    }
  }
}

/// Emits a matched wrapping constant-mul rewrite (`const`/`copy`/`neg`/`shl`/`mul`) and resumes `xa-air-opt-l-sr-insts`.
[[nodiscard]] AlVal xa_air_opt_r2_emit_mul_reassoc(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto d0, auto dsts, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1, auto mr) {
  const auto mk = al_head(mr);
  const auto mx = al_nth(int64_t{1}, mr);
  const auto mv = al_nth(int64_t{2}, mr);
  if (al_eq(mk, al_sym("const"))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), mv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_if((al_mod(mv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; }),
      al_put(ci64_m, d0, mv),
      cb1_m,
      not_b1_m,
      def_m,
      al_put(subst, d0, al_list(al_sym("imm-i"), mv)),
      al_list(
        al_if(al_truthy(xa_air_l_fixnum_fits(mv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; }),
        alloc_m,
        fstore1
      ),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_eq(mk, al_sym("copy"))) {
    const auto cr = xa_air_opt_l_copy_to_op(d0, mx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (al_eq(mk, al_sym("neg"))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.sub",
      al_list(al_list(al_sym("imm-i"), int64_t{0}), mx),
      facts,
      isrc,
      attrs
    );
    const auto ndef = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(mx), al_sym("var")) &&
        al_equal(al_str(xa_air_v_op_type(mx, valtbl)), "i64")) {
        return al_put(def_m, d0, al_list(al_sym("mul-imm"), mx, int64_t{-1}));
      } else {
        return def_m;
      }
    }();
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_eq(mk, al_sym("shl"))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.shl",
      al_list(mx, al_list(al_sym("imm-i"), mv)),
      facts,
      isrc,
      attrs
    );
    const auto nt0 = al_if(((mv >= int64_t{3}) || al_truthy(xa_air_opt_l_op_tag0_p(mx, tag0_m))), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto d1 = al_put(def_m, d0, al_list(al_sym("shl"), mx, mv));
    const auto ndef = al_if((mv == int64_t{3}), [&]() { return al_put(d1, "!s3!", true); }, [&]() { return d1; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      nt0,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.mul",
      al_list(mx, al_list(al_sym("imm-i"), mv)),
      facts,
      isrc,
      attrs
    );
    const auto nt0 = al_if(((al_mod(mv, int64_t{8}) == int64_t{0}) || al_truthy(xa_air_opt_l_op_tag0_p(mx, tag0_m))), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto ndef = al_put(def_m, d0, al_list(al_sym("mul-imm"), mx, mv));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      nt0,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  }
}

/// True when operand `op` has a cheap local witness of trailing zero bits for triggering KB analysis on `l.mul`.
// local
[[nodiscard]] AlVal xa_air_opt_r2_kb_tz_arg_p(auto op, auto valtbl, auto blocks) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(op);
    return (al_is_int(k) && (!al_is_f64(k)) && (al_mod(k, int64_t{2}) == int64_t{0}));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(op);
    if (al_truthy(xa_air_opt_r2_hoisted_var_p(vn))) {
      return nullptr;
    } else {
      const auto d = xa_air_opt_kb_def_of(op, valtbl, blocks);
      return al_and(
        al_is_pair(d),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto dop = al_head(d);
            return (al_equal(dop, "l.shl") ||
              al_equal(dop, "l.mul") ||
              al_equal(dop, "l.and") ||
              al_equal(dop, "l.val.bits"));
          }();
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Cheap KB scan trigger: returns t when `l.mul` has BOTH operands with trailing zeros so KB can fold `tz(a)+tz(b) >= 64` to 0.
[[nodiscard]] AlVal xa_air_opt_r2_kb_mul_trig_p(auto opstr, int64_t c2, auto ins, auto valtbl, auto blocks) {
  if (!((c2 == int64_t{109}) && al_equal(opstr, "l.mul"))) {
    return nullptr;
  } else {
    const auto args = xa_air_inst_args(ins);
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(args)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_r2_kb_tz_arg_p(al_head(args), valtbl, blocks),
              [&]() -> AlVal {
                return xa_air_opt_r2_kb_tz_arg_p(al_nth(int64_t{1}, args), valtbl, blocks);
              }
            );
          }
        );
      }
    );
  }
}

/// Lexicographic `a < b` comparison on strings in pure Stage-0 Lisp for deterministic commutative operand ordering.
// local
[[nodiscard]] bool xa_air_r2g_str_lt(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return (na < nb);
  } else if (i >= nb) {
    return false;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return true;
    } else if (ca > cb) {
      return false;
    } else {
      return xa_air_r2g_str_lt(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Self-delimiting key fragment for one scalar AIR-L operand (`var` or `imm-i`), else nil.
// local
[[nodiscard]] AlVal xa_air_r2g_opnd_key(auto o) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(o);
    if (al_is_str(vn)) {
      return al_cat("v", al_str(al_len(vn)), ":", vn);
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(o);
    if (al_is_int(v) && (!al_is_f64(v))) {
      return al_cat("i", al_str(v), ";");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when binary scalar op is commutative (`l.mul`, `l.xor`, `l.or`, `l.and`, `l.add`, `l.eq`, `l.ne`).
// local
[[nodiscard]] AlVal xa_air_r2g_comm_p(auto op) {
  return (al_equal(op, "l.mul") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"));
}

/// Canonical GVN key for same-block `b1` comparisons (`l.eq`/`l.ne`/`l.lt`..`l.uge`) feeding `l.select` CSE.
// local
[[nodiscard]] AlVal xa_air_r2g_cmp_key(auto op, auto args) {
  if (!((xa_list_len(args) == int64_t{2}) &&
    (al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.ugt") ||
      al_equal(op, "l.uge")))) {
    return nullptr;
  } else {
    const auto k0 = xa_air_r2g_opnd_key(al_nth(int64_t{0}, args));
    const auto k1 = xa_air_r2g_opnd_key(al_nth(int64_t{1}, args));
    if (al_is_null(k0) || al_is_null(k1)) {
      return nullptr;
    } else if (al_truthy(xa_air_r2g_comm_p(op)) &&
      xa_air_r2g_str_lt(k1, k0, int64_t{0}, al_len(k1), al_len(k0))) {
      return al_cat("#cmp|", op, "|", k1, "|", k0);
    } else {
      return al_cat("#cmp|", op, "|", k0, "|", k1);
    }
  }
}

/// Canonical GVN key for `l.mul`, `l.xor`, `l.or`, `l.and`, `l.shl`, `l.shr`, `l.sar`, `l.add`, `l.sub`, or `l.select`.
[[nodiscard]] AlVal xa_air_r2g_expr_key(auto op, auto args, auto allow_add_sel) {
  if (al_truthy(allow_add_sel) && al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3})) {
    const auto k0 = xa_air_r2g_opnd_key(al_nth(int64_t{0}, args));
    const auto k1 = xa_air_r2g_opnd_key(al_nth(int64_t{1}, args));
    const auto k2 = xa_air_r2g_opnd_key(al_nth(int64_t{2}, args));
    if (al_is_null(k0) || al_is_null(k1) || al_is_null(k2)) {
      return nullptr;
    } else {
      return al_cat("#sel|", k0, "|", k1, "|", k2);
    }
  } else if (!(xa_list_len(args) == int64_t{2})) {
    return nullptr;
  } else if (!(al_equal(op, "l.mul") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    (al_truthy(allow_add_sel) && (al_equal(op, "l.add") || al_equal(op, "l.sub"))))) {
    return nullptr;
  } else if (al_equal(op, "l.add") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
    al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0}))) {
    return nullptr;
  } else {
    const auto k0 = xa_air_r2g_opnd_key(al_nth(int64_t{0}, args));
    const auto k1 = xa_air_r2g_opnd_key(al_nth(int64_t{1}, args));
    if (al_is_null(k0) || al_is_null(k1)) {
      return nullptr;
    } else if (al_truthy(xa_air_r2g_comm_p(op)) &&
      xa_air_r2g_str_lt(k1, k0, int64_t{0}, al_len(k1), al_len(k0))) {
      return al_cat("#bw|", op, "|", k1, "|", k0);
    } else {
      return al_cat("#bw|", op, "|", k0, "|", k1);
    }
  }
}

/// Dom-prop fast-sub hook extending AIR-L GVN to `l.mul`, `l.xor`, `l.or`, `l.shr` (commutative canonicalized).
/// Leaves `l.shl`/`l.sar`/`l.and` intact for pre-R2 `uiv2`/`r1-bce-win`/`r2-post-dom` pattern matchers; all 7 ops
/// (`l.mul`, `l.xor`, `l.shr`, `l.shl`, `l.or`, `l.and`, `l.sar`) are GVN'd post-`uiv2` by `xa-air-opt-r2-gvn-fn`.
[[nodiscard]] AlVal xa_air_opt_r2_dp_bw_mul_sub(auto op, auto args, [[maybe_unused]] auto valtbl, auto add_m0) {
  if (!(al_equal(op, "l.mul") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.shr"))) {
    return nullptr;
  } else {
    const auto k = xa_air_r2g_expr_key(op, args, nullptr);
    if (al_is_null(k)) {
      return nullptr;
    } else {
      const auto hit = al_get(add_m0, k);
      if (al_is_null(hit)) {
        return al_cons(al_sym("rec"), k);
      } else {
        return al_cons(al_sym("hit"), hit);
      }
    }
  }
}

/// Intersects two availability maps, retaining `k -> v` only when both maps bind `k` to the exact same SSA name `v`.
// local
[[nodiscard]] AlVal xa_air_r2g_inter_ks(auto ks, auto m1, auto m2, auto out) {
  if (al_is_null(ks)) {
    return out;
  } else {
    const auto k = al_head(ks);
    const auto v1 = al_get(m1, k);
    const auto v2 = al_get(m2, k);
    return xa_air_r2g_inter_ks(
      al_tail(ks),
      m1,
      m2,
      al_if(((!al_is_null(v2)) && al_equal(v1, v2)), [&]() { return al_put(out, k, v1); }, [&]() { return out; })
    );
  }
}

/// Joins predecessor exit availability maps for a non-loop-header block; returns `(map)` if any predecessor is unvisited.
// local
[[nodiscard]] AlVal xa_air_r2g_join_preds(auto ps, auto exit_m, auto acc) {
  if (al_is_null(ps)) {
    if (al_is_null(acc)) {
      return AlMap{};
    } else {
      return acc;
    }
  } else {
    const auto em = al_get(exit_m, al_head(ps));
    if (al_is_null(em) || (al_len(em) == int64_t{0})) {
      return AlMap{};
    } else if (al_is_null(acc)) {
      return xa_air_r2g_join_preds(al_tail(ps), exit_m, em);
    } else {
      const auto n1 = al_len(acc);
      const auto n2 = al_len(em);
      const auto nx = al_if((n1 <= n2), [&]() { return xa_air_r2g_inter_ks(al_map_keys(acc), acc, em, AlMap{}); }, [&]() { return xa_air_r2g_inter_ks(al_map_keys(em), em, acc, AlMap{}); });
      if (al_len(nx) == int64_t{0}) {
        return AlMap{};
      } else {
        return xa_air_r2g_join_preds(al_tail(ps), exit_m, nx);
      }
    }
  }
}

/// Scans one block for GC-call-free commutative bitwise/mul/shift/select GVN; wipes `av` and `b1-av` at every call/alloc/safepoint.
// local
[[nodiscard]] AlVal xa_air_r2g_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto av, auto b1_av, auto subst, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      av,
      subst,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return ins0; }, [&]() { return xa_air_opt_subst_inst(ins0, subst); });
    const auto sub_chg = (!(al_eq(ins, ins0)));
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto attrs = xa_air_inst_attrs(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); }, [&]() { return ""; });
    const auto keep_acc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(sub_chg)) {
        return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    if (!(al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs)))) {
      return xa_air_r2g_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        AlMap{},
        AlMap{},
        subst,
        keep_acc,
        al_or(chg, [&]() -> AlVal { return sub_chg; })
      );
    } else if (al_truthy(one) &&
      al_equal(dty, "i64") &&
      al_is_null(facts) &&
      al_is_null(attrs) &&
      (!al_truthy(xa_air_opt_r2_hoisted_var_p(d0)))) {
      const auto k = xa_air_r2g_expr_key(op, xa_air_inst_args(ins), true);
      const auto hit = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(av, k); });
      if (!al_is_null(hit)) {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          b1_av,
          al_put(subst, d0, al_list(al_sym("var"), hit)),
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else if (!al_is_null(k)) {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(av, k, d0),
          b1_av,
          subst,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      } else {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          b1_av,
          subst,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else if (al_truthy(one) && al_equal(dty, "b1") && al_is_null(facts) && al_is_null(attrs)) {
      const auto k = xa_air_r2g_cmp_key(op, xa_air_inst_args(ins));
      const auto hit = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(b1_av, k); });
      if (!al_is_null(hit)) {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          b1_av,
          al_put(subst, d0, al_list(al_sym("var"), hit)),
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else if (!al_is_null(k)) {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          al_put(b1_av, k, d0),
          subst,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      } else {
        return xa_air_r2g_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          av,
          b1_av,
          subst,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else {
      return xa_air_r2g_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        av,
        b1_av,
        subst,
        keep_acc,
        al_or(chg, [&]() -> AlVal { return sub_chg; })
      );
    }
  }
}

/// Walks RPO blocks running `xa-air-r2g-insts` on non-cold blocks without ever stretching raw `i64` across calls/GC.
// local
[[nodiscard]] AlVal xa_air_r2g_rpo(auto rpo, std::vector<AlVal> blocks, auto preds_m, auto inst_tgts, auto exit_m, auto subst, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, subst, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bat = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(bat, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(bat, "pwf-cold");
      }
    );
    const auto reset_p = al_or(
      (b == int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          cold_p,
          [&]() -> AlVal {
            return al_or(
              xa_air_v_has_attr_p(bat, "handler"),
              [&]() -> AlVal {
                return al_or(
                  xa_air_v_has_attr_p(bat, "loop-header"),
                  [&]() -> AlVal {
                    return al_has(inst_tgts, bnm);
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto av0 = al_if(al_truthy(reset_p), [&]() { return AlMap{}; }, [&]() { return xa_air_r2g_join_preds(al_get(preds_m, b), exit_m, nullptr); });
    const auto iv = xa_air_blk_insts(blk);
    if (al_truthy(cold_p)) {
      return xa_air_r2g_rpo(
        al_tail(rpo),
        blocks,
        preds_m,
        inst_tgts,
        al_put(exit_m, b, AlMap{}),
        subst,
        edits,
        chg
      );
    } else {
      const auto r = xa_air_r2g_insts(iv, int64_t{0}, al_len(iv), av0, AlMap{}, subst, nullptr, nullptr);
      const auto tm0 = xa_air_blk_term(blk);
      const auto tm1 = al_if((al_is_null(tm0) || (al_len(al_nth(int64_t{2}, r)) == int64_t{0})), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, al_nth(int64_t{2}, r)); });
      const auto bchg = al_or(al_nth(int64_t{3}, r), [&]() -> AlVal { return (!(al_eq(tm1, tm0))); });
      const auto ed1 = [&]() -> AlVal {
        if (al_truthy(bchg)) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            tm1,
            bat
          ));
        } else {
          return edits;
        }
      }();
      return xa_air_r2g_rpo(
        al_tail(rpo),
        blocks,
        preds_m,
        inst_tgts,
        al_put(exit_m, b, al_nth(int64_t{1}, r)),
        al_nth(int64_t{2}, r),
        ed1,
        al_or(chg, [&]() -> AlVal { return bchg; })
      );
    }
  }
}

/// Post-`uiv2`/post-`r2u` R2 AIR-L GVN for commutative `l.mul`/`l.xor`/`l.or`/`l.and`/`l.add` + shifts/sub/select.
/// Strictly restricts cross-block reuse to GC-call-free dominating paths (R1-safe on x86-64 and AArch64).
[[nodiscard]] AlVal xa_air_opt_r2_gvn_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb == int64_t{0}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto pri = al_if((nb == int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_r2g_rpo(
        al_nth(int64_t{1}, pri),
        blocks,
        al_nth(int64_t{0}, pri),
        inst_tgts,
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{2}, r)))) {
        return fn;
      } else {
        const auto sm = al_nth(int64_t{1}, r);
        if ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm))))) {
          return fn;
        } else {
          const auto b0 = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_nth(int64_t{0}, r), nullptr);
          const auto b1 = al_if((al_len(sm) == int64_t{0}), [&]() { return b0; }, [&]() { return xa_air_opt_apply_subst_blks(b0, int64_t{0}, nb, sm, nullptr); });
          return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx));
        }
      }
    }
  }
}

/// Collects single-dst instruction defs (`def-m`) and packed-vector length loads (`plen-m`) across all blocks.
// local
[[nodiscard]] AlVal xa_air_r2t_prescan_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto def_m, auto plen_m) {
  if (i >= n) {
    return al_cons(def_m, plen_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_if(al_truthy(one), [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); }, [&]() { return ""; });
    const auto args = al_if(al_truthy(one), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
    const auto dm1 = al_if(al_truthy(one), [&]() { return al_put(def_m, d0, ins); }, [&]() { return def_m; });
    const auto is_plen = al_and(
      one,
      [&]() -> AlVal {
        return al_and(
          al_equal(op, "l.load"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(args) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "i64"),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{2}, args), sexp(al_sym("imm-i"), int64_t{3})),
                              [&]() -> AlVal {
                                return xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), valtbl));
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
    return xa_air_r2t_prescan_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      dm1,
      al_if(al_truthy(is_plen), [&]() { return al_put(plen_m, d0, true); }, [&]() { return plen_m; })
    );
  }
}

/// Block loop for `xa-air-r2t-prescan-is`.
// local
[[nodiscard]] AlVal xa_air_r2t_prescan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto def_m, auto plen_m) {
  if (b >= nb) {
    return al_cons(def_m, plen_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r2t_prescan_is(iv, int64_t{0}, al_len(iv), valtbl, def_m, plen_m);
    return xa_air_r2t_prescan(blocks, al_fx_add(b, int64_t{1}), nb, valtbl, al_head(r), al_tail(r));
  }
}

/// True when `vn` is provably bounded `|vn| <= lim` (used for overflow-free `(x + 8*k) >> 3` and narrowing folds).
// local
[[nodiscard]] AlVal xa_air_r2t_bounded_p(auto vn, auto def_m, auto valtbl, auto bnd_m, auto lim) {
  if (al_has(bnd_m, vn)) {
    return (lim >= int64_t{1125899906842624LL});
  } else {
    const auto ins = al_get(def_m, vn);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.zext") || al_equal(op, "l.sext")) && (xa_list_len(as) == int64_t{2})) {
        const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl));
        return ((w > int64_t{0}) && (lim >= int64_t{4294967295LL}));
      } else if (al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
        const auto k = [&]() -> AlVal {
          if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
            return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i"))) {
            return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
          } else {
            return nullptr;
          }
        }();
        return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= lim));
      } else if (al_equal(op, "l.val.bits") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), valtbl);
        const auto rg = al_if(al_truthy(xa_air_v_has_fact_p(fs, "fix")), [&]() { return xa_air_opt_kb_param_rng(fs); }, [&]() { return nullptr; });
        return (al_is_pair(rg) &&
          ((al_head(rg) * int64_t{8}) >= (int64_t{0} - lim)) &&
          ((al_tail(rg) * int64_t{8}) <= lim));
      } else if (al_equal(op, "l.shl") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3}))) {
        return xa_air_r2t_bounded_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
          def_m,
          valtbl,
          bnd_m,
          al_div(lim, int64_t{8})
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `vn` is provably in signed `i32` (`[-2^31, 2^31-1]`) or unsigned `[0, hi]` range.
// local
[[nodiscard]] AlVal xa_air_r2t_in_range_p(auto vn, auto def_m, auto valtbl, auto signed_i32, auto hi) {
  const auto ins = al_get(def_m, vn);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.zext") && (xa_list_len(as) == int64_t{2})) {
      const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl));
      return ((w > int64_t{0}) && ((xa_air_opt_kb_pow2(w) - int64_t{1}) <= hi));
    } else if (al_truthy(signed_i32) && al_equal(op, "l.sext") && (xa_list_len(as) == int64_t{2})) {
      const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl));
      return ((w > int64_t{0}) && (w <= int64_t{32}));
    } else if (al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
      const auto k = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        } else {
          return nullptr;
        }
      }();
      return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= hi));
    } else {
      return nullptr;
    }
  }
}

/// True when `vn` has low 3 bits provably zero (`l.and _ (8*m)` or `l.val.bits` of `fix`).
// local
[[nodiscard]] AlVal xa_air_r2t_tag0_p(auto vn, auto def_m, auto valtbl) {
  const auto ins = al_get(def_m, vn);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), valtbl), "fix");
    } else if (al_equal(op, "l.and") && (xa_list_len(as) == int64_t{2})) {
      const auto k = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        } else {
          return nullptr;
        }
      }();
      return (al_is_int(k) && (!al_is_f64(k)) && (al_mod(k, int64_t{8}) == int64_t{0}));
    } else {
      return nullptr;
    }
  }
}

/// Matches `(l.add (var x) (i c))` / `(l.add (i c) (var x))` / `(l.sub (var x) (i c))` with `c = 8*k`, `|c| <= 2^56`.
/// Returns `(cons xn k)` or nil.
// local
[[nodiscard]] AlVal xa_air_r2t_match_add8k(auto ins) {
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (!((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2}))) {
      return nullptr;
    } else {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto p = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(a0), al_if(al_equal(op, "l.sub"), [&]() { return (int64_t{0} - xa_air_v_op_arg1(a1)); }, [&]() { return xa_air_v_op_arg1(a1); }));
        } else if (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
        } else {
          return nullptr;
        }
      }();
      if (al_is_pair(p) &&
        al_is_int(al_tail(p)) &&
        (!al_is_f64(al_tail(p))) &&
        (al_mod(al_tail(p), int64_t{8}) == int64_t{0}) &&
        (al_tail(p) >= int64_t{-72057594037927936LL}) &&
        (al_tail(p) <= int64_t{72057594037927936LL})) {
        return al_cons(al_head(p), al_div(al_tail(p), int64_t{8}));
      } else {
        return nullptr;
      }
    }
  }
}

/// Counts all uses of SSA variable `vn` across instructions and terminators of `blocks[b..nb)`.
// local
[[nodiscard]] int64_t xa_air_r2t_total_uses(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vn, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto a1 = xa_air_r2t_uses_is(iv, int64_t{0}, al_len(iv), vn, acc);
    const auto tm = xa_air_blk_term(blk);
    const auto a2 = al_if(al_is_null(tm), [&]() { return a1; }, [&]() { return xa_air_uiv_count_ops(xa_air_term_args(tm), vn, a1); });
    return xa_air_r2t_total_uses(blocks, al_fx_add(b, int64_t{1}), nb, vn, a2);
  }
}

/// Counts uses of `vn` across `insts[i..n)`.
// local
[[nodiscard]] int64_t xa_air_r2t_uses_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_r2t_uses_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vn,
      xa_air_uiv_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), vn, acc)
    );
  }
}

/// True when instruction `ins` is a single-occurrence foldable `l.loadx`/`l.storex` index use of `vn` with `0 <= d + k*sc <= 4095`.
// local
[[nodiscard]] bool xa_air_r2t_foldable_memx_p(auto ins, auto vn, auto k) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto al = xa_list_len(args);
  const auto is_ld = al_equal(op, "l.loadx");
  const auto is_st = al_equal(op, "l.storex");
  return ((al_truthy(is_ld) || al_truthy(is_st)) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_truthy((al_truthy(is_ld) ? ((al == int64_t{4}) || (al == int64_t{5})) : ((al == int64_t{5}) || (al == int64_t{6})))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), vn) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i")) &&
    (!(al_truthy(xa_air_uiv_ops_mention_p(al_list(al_nth(int64_t{1}, args)), vn, "__none__")))) &&
    (al_truthy(is_ld) ||
      (!(al_truthy(xa_air_uiv_ops_mention_p(
        al_list(al_if((al == int64_t{6}), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); })),
        vn,
        "__none__"
      ))))) &&
    al_truthy([&]() -> AlVal {
      const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
      const auto has_d = (al_truthy(is_ld) ? (al == int64_t{5}) : (al == int64_t{6}));
      const auto d = [&]() -> AlVal {
        if (!al_truthy(has_d)) {
          return int64_t{0};
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
        } else {
          return int64_t{-1};
        }
      }();
      return (al_is_int(sc) &&
        (!al_is_f64(sc)) &&
        ((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8})) &&
        al_is_int(d) &&
        (!al_is_f64(d)) &&
        ((d + (k * sc)) >= int64_t{0}) &&
        ((d + (k * sc)) <= int64_t{4095}));
    }()));
}

/// Scans `insts[i..n)` stopping at the first call/GC barrier; returns `(cons count hit-barrier-p)` (`-1` on non-foldable use).
// local
[[nodiscard]] AlVal xa_air_r2t_gcfree_is(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn, auto k, int64_t acc) {
  if (i >= n) {
    return al_cons(acc, nullptr);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    if (!(al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, xa_air_inst_attrs(ins))))) {
      return al_cons(acc, true);
    } else if (!(al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__")))) {
      return xa_air_r2t_gcfree_is(insts, al_fx_add(i, int64_t{1}), n, vn, k, acc);
    } else if (xa_air_r2t_foldable_memx_p(ins, vn, k)) {
      return xa_air_r2t_gcfree_is(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vn,
        k,
        al_fx_add(acc, int64_t{1})
      );
    } else {
      return al_cons(int64_t{-1}, true);
    }
  }
}

/// Walks single-pred GC-free successor blocks from `(cur-b, cur-i)` counting foldable `l.loadx`/`l.storex` uses of `vn`.
// local
[[nodiscard]] int64_t xa_air_r2t_gcfree_wl(auto wl, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto vn, auto k, int64_t acc, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return acc;
  } else {
    const auto it = al_head(wl);
    const auto b = al_head(it);
    const auto i0 = al_tail(it);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto sr = xa_air_r2t_gcfree_is(iv, i0, al_len(iv), vn, k, acc);
    if (al_head(sr) < int64_t{0}) {
      return int64_t{-1};
    } else if (al_truthy(al_tail(sr))) {
      return xa_air_r2t_gcfree_wl(
        al_tail(wl),
        blocks,
        blkidx,
        preds_m,
        vn,
        k,
        al_head(sr),
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto nwl = xa_air_r2t_push_sp_succs(top, tas, blocks, blkidx, preds_m, al_tail(wl));
      return xa_air_r2t_gcfree_wl(
        nwl,
        blocks,
        blkidx,
        preds_m,
        vn,
        k,
        al_head(sr),
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Pushes single-pred non-loop non-cold `jump`/`br` target blocks onto worklist `wl`.
// local
[[nodiscard]] AlVal xa_air_r2t_push_sp_succs(auto top, auto tas, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto wl) {
  const auto refs = [&]() -> AlVal {
    if (al_equal(top, "jump") && al_is_pair(tas)) {
      return al_list(al_head(tas));
    } else if (al_equal(top, "br") && (xa_list_len(tas) >= int64_t{3})) {
      return al_list(al_nth(int64_t{1}, tas), al_nth(int64_t{2}, tas));
    } else {
      return nullptr;
    }
  }();
  return xa_air_r2t_push_refs(refs, blocks, blkidx, preds_m, wl);
}

/// Appends eligible single-pred target blocks from `refs` onto `wl`.
// local
[[nodiscard]] AlVal xa_air_r2t_push_refs(auto refs, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto wl) {
  if (al_is_null(refs)) {
    return wl;
  } else {
    const auto r = al_head(refs);
    const auto tid = al_if(al_eq(xa_air_v_op_tag(r), al_sym("blk-ref")), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(r))); }, [&]() { return nullptr; });
    const auto ps = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return al_get(preds_m, tid); });
    const auto ok = al_and(
      (!al_is_null(tid)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(ps),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(ps)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto at = xa_air_blk_attrs(al_vec_ref(blocks, tid));
                  return ((!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
                    (!(al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")))) &&
                    (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
                    (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))));
                }();
              }
            );
          }
        );
      }
    );
    return xa_air_r2t_push_refs(
      al_tail(refs),
      blocks,
      blkidx,
      preds_m,
      al_if(al_truthy(ok), [&]() { return al_cons(al_cons(tid, int64_t{0}), wl); }, [&]() { return wl; })
    );
  }
}

/// True iff every use of `vn` in the whole function is a foldable `l.loadx`/`l.storex` index reachable without crossing a call/GC.
// local
[[nodiscard]] bool xa_air_r2t_all_memx_uses_p(std::vector<AlVal> blocks, int64_t nb, int64_t cur_b, int64_t cur_i, auto blkidx, auto preds_m, auto vn, auto k) {
  const auto tot = xa_air_r2t_total_uses(blocks, int64_t{0}, nb, vn, int64_t{0});
  if (tot <= int64_t{0}) {
    return false;
  } else {
    return (xa_air_r2t_gcfree_wl(
      al_list(al_cons(cur_b, al_fx_add(cur_i, int64_t{1}))),
      blocks,
      blkidx,
      preds_m,
      vn,
      k,
      int64_t{0},
      int64_t{12}
    ) == tot);
  }
}

/// Matches `(= (d0 i64) (l.sar (var a) (i 3)))` where `a = x + 8*k` (defined in GC-free `ng-def`) and `x` cannot wrap 64-bit signed.
/// Returns `(list new-insts-rev tmp-id sar3-av1 addk-m1)` or nil.
// local
[[nodiscard]] AlVal xa_air_r2t_try_sar3_add(auto d0, auto dsts, auto isrc, auto args, std::vector<AlVal> blocks, int64_t nb, int64_t cur_b, int64_t cur_i, auto blkidx, auto preds_m, auto def_m, auto ng_def, auto valtbl, auto bnd_m, auto sar3_av, auto addk_m, int64_t tmp) {
  if (!((xa_list_len(args) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3})))) {
    return nullptr;
  } else {
    const auto ak = xa_air_r2t_match_add8k(al_get(ng_def, xa_air_v_op_arg1(al_nth(int64_t{0}, args))));
    if (al_is_null(ak) ||
      (!(al_truthy(xa_air_r2t_bounded_p(al_head(ak), def_m, valtbl, bnd_m, int64_t{1152921504606846975LL}))))) {
      return nullptr;
    } else {
      const auto xn = al_head(ak);
      const auto k = al_tail(ak);
      const auto dx_ng = al_get(ng_def, xn);
      const auto dx = al_get(def_m, xn);
      const auto dxop_ng = al_if(al_is_null(dx_ng), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(dx_ng)); });
      const auto dxas_ng = al_if(al_is_null(dx_ng), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(dx_ng); });
      const auto dxop = al_if(al_is_null(dx), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(dx)); });
      const auto hit = al_get(sar3_av, xn);
      if (al_equal(dxop_ng, "l.shl") &&
        (xa_list_len(dxas_ng) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, dxas_ng)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, dxas_ng), sexp(al_sym("imm-i"), int64_t{3})) &&
        al_truthy(xa_air_r2t_bounded_p(
          xa_air_v_op_arg1(al_nth(int64_t{0}, dxas_ng)),
          def_m,
          valtbl,
          bnd_m,
          int64_t{144115188075855871LL}
        ))) {
        const auto yn = xa_air_v_op_arg1(al_nth(int64_t{0}, dxas_ng));
        const auto ni = xa_air_mk_inst(
          dsts,
          "l.add",
          al_list(al_list(al_sym("var"), yn), al_list(al_sym("imm-i"), k)),
          nullptr,
          isrc,
          nullptr
        );
        return al_list(al_list(ni), tmp, sar3_av, al_put(addk_m, d0, al_cons(yn, k)));
      } else if (!al_is_null(hit)) {
        const auto ni = xa_air_mk_inst(
          dsts,
          "l.add",
          al_list(al_list(al_sym("var"), hit), al_list(al_sym("imm-i"), k)),
          nullptr,
          isrc,
          nullptr
        );
        return al_list(al_list(ni), tmp, sar3_av, al_put(addk_m, d0, al_cons(hit, k)));
      } else if (al_equal(dxop_ng, "l.and") &&
        (xa_list_len(dxas_ng) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, dxas_ng)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dxas_ng)), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, dxas_ng));
          return (al_is_int(m) &&
            (!al_is_f64(m)) &&
            (m >= int64_t{0}) &&
            (m <= int64_t{1152921504606846975LL}) &&
            (al_mod(m, int64_t{8}) == int64_t{0}));
        }()) &&
        xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k)) {
        const auto zn = xa_air_v_op_arg1(al_nth(int64_t{0}, dxas_ng));
        const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, dxas_ng));
        const auto dz = al_get(ng_def, zn);
        const auto dzop = al_if(al_is_null(dz), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(dz)); });
        const auto dzas = al_if(al_is_null(dz), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(dz); });
        if (al_equal(dzop, "l.sar") &&
          (xa_list_len(dzas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, dzas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dzas)), al_sym("imm-i")) &&
          al_truthy([&]() -> AlVal {
            const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, dzas));
            return (al_is_int(s) && (!al_is_f64(s)) && (s >= int64_t{1}) && (s <= int64_t{60}));
          }())) {
          const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, dzas));
          const auto fr1 = xa_air_opt_fresh_var("_r2ts_", tmp, valtbl);
          const auto fr2 = xa_air_opt_fresh_var("_r2tm_", al_tail(fr1), valtbl);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(al_head(fr1), "i64")),
            "l.sar",
            al_list(al_nth(int64_t{0}, dzas), al_list(al_sym("imm-i"), al_fx_add(s, int64_t{3}))),
            nullptr,
            isrc,
            nullptr
          );
          const auto i2 = xa_air_mk_inst(
            al_list(al_list(al_head(fr2), "i64")),
            "l.and",
            al_list(
              al_list(al_sym("var"), al_head(fr1)),
              al_list(al_sym("imm-i"), al_div(m, int64_t{8}))
            ),
            nullptr,
            isrc,
            nullptr
          );
          const auto i3 = xa_air_mk_inst(
            dsts,
            "l.add",
            al_list(al_list(al_sym("var"), al_head(fr2)), al_list(al_sym("imm-i"), k)),
            nullptr,
            isrc,
            nullptr
          );
          return al_list(
            al_list(i3, i2, i1),
            al_tail(fr2),
            al_put(sar3_av, xn, al_head(fr2)),
            al_put(addk_m, d0, al_cons(al_head(fr2), k))
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(dxop, "l.val.bits") &&
        xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k)) {
        const auto fr = xa_air_opt_fresh_var("_r2tu_", tmp, valtbl);
        const auto i1 = xa_air_mk_inst(
          al_list(al_list(al_head(fr), "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), xn), sexp(al_sym("imm-i"), int64_t{3})),
          nullptr,
          isrc,
          nullptr
        );
        const auto i2 = xa_air_mk_inst(
          dsts,
          "l.add",
          al_list(al_list(al_sym("var"), al_head(fr)), al_list(al_sym("imm-i"), k)),
          nullptr,
          isrc,
          nullptr
        );
        return al_list(
          al_list(i2, i1),
          al_tail(fr),
          al_put(sar3_av, xn, al_head(fr)),
          al_put(addk_m, d0, al_cons(al_head(fr), k))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Folds `(l.loadx/l.storex T base (var idx) sc [d] [val])` when `idx -> (base_idx . k)` in `addk-m` and `0 <= d+k*sc <= 4095`.
// local
[[nodiscard]] AlVal xa_air_r2t_fold_memx(auto ins, auto op, auto args, auto addk_m) {
  const auto is_ld = al_equal(op, "l.loadx");
  const auto n = xa_list_len(args);
  const auto ok_n = (al_truthy(is_ld) ? ((n == int64_t{4}) || (n == int64_t{5})) : ((n == int64_t{5}) || (n == int64_t{6})));
  if (!(al_truthy(ok_n) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i")))) {
    return nullptr;
  } else {
    const auto hit = al_get(addk_m, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
    const auto has_d = (al_truthy(is_ld) ? (n == int64_t{5}) : (n == int64_t{6}));
    const auto d = [&]() -> AlVal {
      if (!al_truthy(has_d)) {
        return int64_t{0};
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit) ||
      al_is_null(d) ||
      (!al_is_int(sc)) ||
      al_is_f64(sc) ||
      (!((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8})))) {
      return nullptr;
    } else {
      const auto nd = (d + (al_tail(hit) * sc));
      if ((nd >= int64_t{0}) && (nd <= int64_t{4095})) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          [&]() -> AlVal {
            if (al_truthy(is_ld)) {
              return al_list(
                al_nth(int64_t{0}, args),
                al_nth(int64_t{1}, args),
                al_list(al_sym("var"), al_head(hit)),
                al_nth(int64_t{3}, args),
                al_list(al_sym("imm-i"), nd)
              );
            } else {
              return al_list(
                al_nth(int64_t{0}, args),
                al_nth(int64_t{1}, args),
                al_list(al_sym("var"), al_head(hit)),
                al_nth(int64_t{3}, args),
                al_list(al_sym("imm-i"), nd),
                al_if(al_truthy(has_d), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); })
              );
            }
          }(),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrites signed compare `(cmp (l.shl narrow 3) tag0_var)` -> `(cmp narrow tag0_sar3)` when `tag0_sar3` already exists.
// local
[[nodiscard]] AlVal xa_air_r2t_try_cmp_shl3(auto ins, auto op, auto args, auto def_m, auto valtbl, auto bnd_m, auto sar3_av) {
  if (!((al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge")) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")))) {
    return nullptr;
  } else {
    const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
    const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto d0 = al_get(def_m, v0);
    const auto d1 = al_get(def_m, v1);
    const auto s0 = ((!al_is_null(d0)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(d0)), "l.shl") &&
      (xa_list_len(xa_air_inst_args(d0)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(d0))), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(d0)), sexp(al_sym("imm-i"), int64_t{3})));
    const auto s1 = ((!al_truthy(s0)) &&
      (!al_is_null(d1)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(d1)), "l.shl") &&
      (xa_list_len(xa_air_inst_args(d1)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(d1))), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(d1)), sexp(al_sym("imm-i"), int64_t{3})));
    if (al_truthy(s0) && al_truthy(xa_air_r2t_tag0_p(v1, def_m, valtbl)) && al_has(sar3_av, v1)) {
      const auto n0 = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(d0)));
      if (al_truthy(xa_air_r2t_bounded_p(n0, def_m, valtbl, bnd_m, int64_t{1152921504606846975LL}))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_list(al_list(al_sym("var"), n0), al_list(al_sym("var"), al_get(sar3_av, v1))),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(s1) && al_truthy(xa_air_r2t_tag0_p(v0, def_m, valtbl)) && al_has(sar3_av, v0)) {
      const auto n1 = xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(d1)));
      if (al_truthy(xa_air_r2t_bounded_p(n1, def_m, valtbl, bnd_m, int64_t{1152921504606846975LL}))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_list(al_list(al_sym("var"), al_get(sar3_av, v0)), al_list(al_sym("var"), n1)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Redundant width-mask / ext-of-trunc elimination (`l.and (l.zext narrow) full_mask`, `l.trunc (l.and x full_mask)`,
/// `l.sext/l.zext (l.trunc x)` when `x` already fits). Returns `('sub . var)`, `('inst . nins)`, or nil.
// local
[[nodiscard]] AlVal xa_air_r2t_try_narrow(auto ins, auto op, auto args, auto dty, auto def_m, auto valtbl, auto and_m, auto tr_m) {
  if ((!al_is_null(xa_air_inst_facts(ins))) || (!al_is_null(xa_air_inst_attrs(ins)))) {
    return nullptr;
  } else if (al_equal(op, "l.and") && al_equal(dty, "i64") && (xa_list_len(args) == int64_t{2})) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto pr = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
        return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
      } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
        return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
      } else {
        return nullptr;
      }
    }();
    const auto di = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return al_get(def_m, al_head(pr)); });
    if ((!al_is_null(di)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.zext") &&
      (xa_list_len(xa_air_inst_args(di)) == int64_t{2})) {
      const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, xa_air_inst_args(di)), valtbl));
      const auto full = al_if((w > int64_t{0}), [&]() { return (xa_air_opt_kb_pow2(w) - int64_t{1}); }, [&]() { return int64_t{0}; });
      if ((w > int64_t{0}) &&
        al_truthy(xa_air_opt_kb_word_p(al_tail(pr))) &&
        (xa_air_opt_kb_and(al_tail(pr), full) == full)) {
        return al_cons(al_sym("sub"), al_head(pr));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.trunc") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
    const auto w = xa_air_opt_kb_width(dty);
    const auto hit = al_if((w > int64_t{0}), [&]() { return al_get(and_m, xa_air_v_op_arg1(al_nth(int64_t{1}, args))); }, [&]() { return nullptr; });
    const auto full = al_if((w > int64_t{0}), [&]() { return (xa_air_opt_kb_pow2(w) - int64_t{1}); }, [&]() { return int64_t{0}; });
    if (al_is_pair(hit) && (xa_air_opt_kb_and(al_tail(hit), full) == full)) {
      return al_cons(al_sym("inst"), xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.trunc",
        al_list(al_nth(int64_t{0}, args), al_list(al_sym("var"), al_head(hit))),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      ));
    } else {
      return nullptr;
    }
  } else if ((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
    al_equal(dty, "i64") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
    const auto hit = al_get(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto tw = al_head(hit);
      const auto xv = al_tail(hit);
      if (al_equal(op, "l.sext") &&
        (tw == int64_t{32}) &&
        al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, true, int64_t{2147483647}))) {
        return al_cons(al_sym("sub"), xv);
      } else if (al_equal(op, "l.zext") &&
        (tw == int64_t{8}) &&
        al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, nullptr, int64_t{255}))) {
        return al_cons(al_sym("sub"), xv);
      } else if (al_equal(op, "l.zext") &&
        (tw == int64_t{32}) &&
        al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, nullptr, int64_t{4294967295LL}))) {
        return al_cons(al_sym("sub"), xv);
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Single-block instruction pass for `xa-air-opt-r2-tvec-clean-fn` (wipes GC-sensitive state on any call/safepoint).
// local
[[nodiscard]] AlVal xa_air_r2t_insts(std::vector<AlVal> insts, int64_t i, int64_t n, std::vector<AlVal> blocks, int64_t nb, int64_t cur_b, auto blkidx, auto preds_m, auto def_m, auto ng_def, auto valtbl, auto bnd_m, auto sar3_av, auto addk_m, auto and_m, auto tr_m, auto subst, int64_t tmp, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      ng_def,
      sar3_av,
      addk_m,
      and_m,
      tr_m,
      subst,
      tmp,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return ins0; }, [&]() { return xa_air_opt_subst_inst(ins0, subst); });
    const auto sub_chg = (!(al_eq(ins, ins0)));
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); }, [&]() { return ""; });
    const auto ng1 = al_if(al_truthy(one), [&]() { return al_put(ng_def, d0, ins); }, [&]() { return ng_def; });
    const auto keep_acc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(sub_chg)) {
        return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    if (!(al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs)))) {
      return xa_air_r2t_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blocks,
        nb,
        cur_b,
        blkidx,
        preds_m,
        def_m,
        AlMap{},
        valtbl,
        bnd_m,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        subst,
        tmp,
        keep_acc,
        al_or(chg, [&]() -> AlVal { return sub_chg; })
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      al_is_null(facts) &&
      al_is_null(attrs)) {
      const auto sr = xa_air_r2t_try_sar3_add(
        d0,
        dsts,
        xa_air_inst_src(ins),
        args,
        blocks,
        nb,
        cur_b,
        i,
        blkidx,
        preds_m,
        def_m,
        ng_def,
        valtbl,
        bnd_m,
        sar3_av,
        addk_m,
        tmp
      );
      if (!al_is_null(sr)) {
        const auto pfx = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng_def,
          valtbl,
          bnd_m,
          al_nth(int64_t{2}, sr),
          al_nth(int64_t{3}, sr),
          and_m,
          tr_m,
          subst,
          al_nth(int64_t{1}, sr),
          xa_append_fast(al_nth(int64_t{0}, sr), pfx),
          true
        );
      } else {
        const auto s1 = [&]() -> AlVal {
          if ((xa_list_len(args) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
            al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3}))) {
            return al_put(sar3_av, xa_air_v_op_arg1(al_nth(int64_t{0}, args)), d0);
          } else {
            return sar3_av;
          }
        }();
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          s1,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else if ((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) && (al_len(addk_m) > int64_t{0})) {
      const auto mf = xa_air_r2t_fold_memx(ins, op, args, addk_m);
      if (!al_is_null(mf)) {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          al_cons(mf, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else if (al_truthy(one) && al_equal(dty, "b1") && (al_len(sar3_av) > int64_t{0})) {
      const auto cf = xa_air_r2t_try_cmp_shl3(ins, op, args, ng_def, valtbl, bnd_m, sar3_av);
      if (!al_is_null(cf)) {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          al_cons(cf, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else if (al_truthy(one) &&
      (al_equal(op, "l.and") ||
        al_equal(op, "l.trunc") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.zext"))) {
      const auto nr = xa_air_r2t_try_narrow(ins, op, args, dty, ng_def, valtbl, and_m, tr_m);
      if (al_is_pair(nr) && al_eq(al_head(nr), al_sym("sub"))) {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng_def,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          al_put(subst, d0, al_list(al_sym("var"), al_tail(nr))),
          tmp,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else if (al_is_pair(nr) && al_eq(al_head(nr), al_sym("inst"))) {
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and_m,
          tr_m,
          subst,
          tmp,
          al_cons(al_tail(nr), al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else {
        const auto and1 = [&]() -> AlVal {
          if (al_equal(op, "l.and") &&
            al_equal(dty, "i64") &&
            (xa_list_len(args) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
            return al_put(and_m, d0, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), xa_air_v_op_arg1(al_nth(int64_t{1}, args))));
          } else {
            return and_m;
          }
        }();
        const auto tr1 = [&]() -> AlVal {
          if (al_equal(op, "l.trunc") &&
            (xa_list_len(args) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
            al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl)), "i64") &&
            (xa_air_opt_kb_width(dty) > int64_t{0})) {
            return al_put(tr_m, d0, al_cons(xa_air_opt_kb_width(dty), xa_air_v_op_arg1(al_nth(int64_t{1}, args))));
          } else {
            return tr_m;
          }
        }();
        return xa_air_r2t_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          blocks,
          nb,
          cur_b,
          blkidx,
          preds_m,
          def_m,
          ng1,
          valtbl,
          bnd_m,
          sar3_av,
          addk_m,
          and1,
          tr1,
          subst,
          tmp,
          keep_acc,
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      }
    } else {
      const auto ak1 = [&]() -> AlVal {
        if (al_truthy(one) &&
          al_equal(dty, "i64") &&
          al_is_null(facts) &&
          al_is_null(attrs) &&
          (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
          (xa_list_len(args) == int64_t{2})) {
          const auto a0 = al_nth(int64_t{0}, args);
          const auto a1 = al_nth(int64_t{1}, args);
          if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) {
            return al_put(addk_m, d0, al_cons(xa_air_v_op_arg1(a0), al_if(al_equal(op, "l.sub"), [&]() { return (int64_t{0} - xa_air_v_op_arg1(a1)); }, [&]() { return xa_air_v_op_arg1(a1); })));
          } else if (al_equal(op, "l.add") &&
            al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) {
            return al_put(addk_m, d0, al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)));
          } else {
            return addk_m;
          }
        } else {
          return addk_m;
        }
      }();
      return xa_air_r2t_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blocks,
        nb,
        cur_b,
        blkidx,
        preds_m,
        def_m,
        ng1,
        valtbl,
        bnd_m,
        sar3_av,
        ak1,
        and_m,
        tr_m,
        subst,
        tmp,
        keep_acc,
        al_or(chg, [&]() -> AlVal { return sub_chg; })
      );
    }
  }
}

/// Propagates `l.ult x pvec_len` bounds along a single-predecessor `br` true edge into `bnd-m`.
// local
[[nodiscard]] AlVal xa_air_r2t_edge_bnd(auto pblk, auto bnm, auto def_m, auto plen_m, auto bnd_m) {
  const auto tm = xa_air_blk_term(pblk);
  if (!((!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    (xa_list_len(xa_air_term_args(tm)) >= int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(tm))), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_term_args(tm))), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(tm)))), bnm) &&
    (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(tm)))), bnm))))) {
    return bnd_m;
  } else {
    const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(tm))));
    if ((!al_is_null(ci)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.ult") &&
      (xa_list_len(xa_air_inst_args(ci)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(ci))), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(ci))), al_sym("var")) &&
      al_has(plen_m, xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(ci))))) {
      return al_put(bnd_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(ci))), true);
    } else {
      return bnd_m;
    }
  }
}

/// RPO walk for `xa-air-opt-r2-tvec-clean-fn` inheriting GC-free state only across single-pred non-loop non-cold edges.
// local
[[nodiscard]] AlVal xa_air_r2t_rpo(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto preds_m, auto inst_tgts, auto def_m, auto plen_m, auto valtbl, auto ex_m, auto subst, int64_t tmp, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, subst, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bat = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(bat, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(bat, "pwf-cold");
      }
    );
    const auto ps = al_get(preds_m, b);
    const auto sp = [&]() -> AlVal {
      if ((b > int64_t{0}) &&
        (!al_truthy(cold_p)) &&
        (!(al_truthy(xa_air_v_has_attr_p(bat, "handler")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(bat, "loop-header")))) &&
        (!(al_has(inst_tgts, bnm))) &&
        al_is_pair(ps) &&
        al_is_null(al_tail(ps))) {
        return al_head(ps);
      } else {
        return int64_t{-1};
      }
    }();
    const auto pst = al_if((sp >= int64_t{0}), [&]() { return al_get(ex_m, sp); }, [&]() { return nullptr; });
    const auto bnd0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return xa_air_r2t_edge_bnd(al_vec_ref(blocks, sp), bnm, def_m, plen_m, al_nth(int64_t{0}, pst)); });
    const auto ng0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{1}, pst); });
    const auto sar0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{2}, pst); });
    const auto ak0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{3}, pst); });
    const auto and0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{4}, pst); });
    const auto tr0 = al_if(al_is_null(pst), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{5}, pst); });
    if (al_truthy(cold_p)) {
      return xa_air_r2t_rpo(
        al_tail(rpo),
        blocks,
        blkidx,
        preds_m,
        inst_tgts,
        def_m,
        plen_m,
        valtbl,
        ex_m,
        subst,
        tmp,
        edits,
        chg
      );
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto r = xa_air_r2t_insts(
        iv,
        int64_t{0},
        al_len(iv),
        blocks,
        al_len(blocks),
        b,
        blkidx,
        preds_m,
        def_m,
        ng0,
        valtbl,
        bnd0,
        sar0,
        ak0,
        and0,
        tr0,
        subst,
        tmp,
        nullptr,
        nullptr
      );
      const auto tm0 = xa_air_blk_term(blk);
      const auto tm1 = al_if((al_is_null(tm0) || (al_len(al_nth(int64_t{6}, r)) == int64_t{0})), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, al_nth(int64_t{6}, r)); });
      const auto bchg = al_or(al_nth(int64_t{8}, r), [&]() -> AlVal { return (!(al_eq(tm1, tm0))); });
      const auto ed1 = [&]() -> AlVal {
        if (al_truthy(bchg)) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            tm1,
            bat
          ));
        } else {
          return edits;
        }
      }();
      const auto ex1 = al_put(ex_m, b, al_list(
        bnd0,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{5}, r)
      ));
      return xa_air_r2t_rpo(
        al_tail(rpo),
        blocks,
        blkidx,
        preds_m,
        inst_tgts,
        def_m,
        plen_m,
        valtbl,
        ex1,
        al_nth(int64_t{6}, r),
        al_nth(int64_t{7}, r),
        ed1,
        al_or(chg, [&]() -> AlVal { return bchg; })
      );
    }
  }
}

/// General-purpose typed-vector / counted-loop AIR-L cleanup: `(x + 8*k) >> 3` folding into `l.loadx`/`l.storex`
/// displacements, `(l.shl narrow 3)` vs `tag0` compare untagging, and redundant width-mask/ext-of-trunc elimination.
[[nodiscard]] AlVal xa_air_opt_r2_tvec_clean_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb == int64_t{0}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto valtbl = xa_air_fn_valtbl(fn);
      const auto pri = al_if((nb == int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
      const auto ps = xa_air_r2t_prescan(blocks, int64_t{0}, nb, valtbl, AlMap{}, AlMap{});
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_r2t_rpo(
        al_nth(int64_t{1}, pri),
        blocks,
        blkidx,
        al_nth(int64_t{0}, pri),
        inst_tgts,
        al_head(ps),
        al_tail(ps),
        valtbl,
        AlMap{},
        AlMap{},
        int64_t{0},
        AlMap{},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{2}, r)))) {
        return fn;
      } else {
        const auto sm = al_nth(int64_t{1}, r);
        if ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm))))) {
          return fn;
        } else {
          const auto b0 = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_nth(int64_t{0}, r), nullptr);
          const auto b1 = al_if((al_len(sm) == int64_t{0}), [&]() { return b0; }, [&]() { return xa_air_opt_apply_subst_blks(b0, int64_t{0}, nb, sm, nullptr); });
          return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx));
        }
      }
    }
  }
}

/// Build a valid verified AIR-L 2-load window fixture whose `b3` has a backedge from `b4` (`lh-attr` toggles `loop-header`).
// local
[[nodiscard]] AlVal xa_air_opt_r2_st_l2_src(std::string lh_attr) {
  return al_cat("(air-module r2_l2_back\n", "  (func l2_back ((m val ((kind u8-vec))) (x i64) (lim i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((m val ((kind u8-vec))) (x i64) (lim i64))\n", "      (= (ln i64) (l.load (type i64) m (i 3)))\n", "      (= (c1 b1) (l.ult x ln)) (br c1 (b2 x) (trapb)))\n", "    (block b2 ((p1 i64))\n", "      (= (ld1 i8) (l.loadx (type i8) m p1 (i 1) (i 11)))\n", "      (= (ex1 i64) (l.zext (type i64) ld1))\n", "      (= (x2 i64) (l.add x (i 1))) (= (c2 b1) (l.ult x2 ln)) (br c2 (b3 x2) (trapb)))\n", "    (block b3 ((p2 i64)) ", lh_attr, "\n", "      (= (ld2 i8) (l.loadx (type i8) m p2 (i 1) (i 11)))\n", "      (= (ex2 i64) (l.zext (type i64) ld2))\n", "      (= (sum i64) (l.add ex1 ex2)) (= (done b1) (l.ge sum lim)) (br done (exit sum) (b4)))\n", "    (block b4 () (= (nx i64) (l.and ex2 (i 7))) (jump (b3 nx)))\n", "    (block exit ((res i64)) (ret res))\n", "    (block trapb () (attrs cold) (trap (sym bounds)))))\n");
}

/// Check that `xa-air-opt-r1-load2-win-fn` rejects a `b3` with a backedge and keeps `xa-air-verify-mod` clean.
// local
[[nodiscard]] AlVal xa_air_opt_r2_st_l2_ok_p(std::string lh_attr) {
  const auto p = xa_air_parse_str(xa_air_opt_r2_st_l2_src(lh_attr));
  const auto m0 = al_if(al_truthy(xa_air_err_p(p)), [&]() { return nullptr; }, [&]() { return al_tail(p); });
  const auto v0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(m0); });
  const auto f0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return al_head(xa_air_mod_funcs(m0)); });
  const auto f1 = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return xa_air_opt_r1_load2_win_fn(f0); });
  const auto v1 = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("r2_l2_back", nullptr, al_list(f1), nullptr)); });
  return ((!al_is_null(v0)) &&
    (!al_is_null(al_head(v0))) &&
    (!al_is_null(v1)) &&
    (!al_is_null(al_head(v1))) &&
    (al_len(xa_air_fn_blocks(f1)) == al_len(xa_air_fn_blocks(f0))));
}

/// Check that `xa-air-opt-r3-sink-dom-fn` preserves leading `h.refine` pinned-op prefix when sinking into a block.
// local
[[nodiscard]] AlVal xa_air_opt_r2_st_r3sd_ok_p() {
  const auto s = al_cat("(air-module r2_r3sd_pin\n", "  (func sink_pin ((v val) (x i64) (c b1)) -> (i64) (attrs (effects read) loop-opt)\n", "    (block entry ((v val) (x i64) (c b1))\n", "      (= (k i64) (l.add x (i 7))) (br c (hot) (cold)))\n", "    (block hot ()\n", "      (= (vr val) (h.refine v (fact (kind vec))))\n", "      (= (ln i64) (l.load (type i64) vr (i 3)))\n", "      (= (res i64) (l.add ln k)) (ret res))\n", "    (block cold () (ret (i 0)))))\n");
  const auto p = xa_air_parse_str(s);
  const auto m0 = al_if(al_truthy(xa_air_err_p(p)), [&]() { return nullptr; }, [&]() { return al_tail(p); });
  const auto v0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(m0); });
  const auto f0 = al_if(al_is_null(m0), [&]() { return nullptr; }, [&]() { return al_head(xa_air_mod_funcs(m0)); });
  const auto f1 = al_if(al_is_null(f0), [&]() { return nullptr; }, [&]() { return xa_air_opt_r3_sink_dom_fn(f0); });
  const auto v1 = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("r2_r3sd_pin", nullptr, al_list(f1), nullptr)); });
  return ((!al_is_null(v0)) &&
    (!al_is_null(al_head(v0))) &&
    (!al_is_null(v1)) &&
    (!al_is_null(al_head(v1))));
}

/// Soundness regressions: SROA `l.shr` 60/61/63, R1-H `load2-win` backedge guard, R3 `sink-dom`,
/// cold-sink, `uiv2`, and PWF store-chain pinned `h.refine` leading-prefix preservation.
[[nodiscard]] AlVal xa_air_opt_r2_selftest() {
  const auto sroa_u_ok = ((xa_air_sroa_pow2(int64_t{59}, int64_t{1}) == int64_t{576460752303423488LL}) &&
    (xa_air_sroa_pow2(int64_t{60}, int64_t{1}) == int64_t{1152921504606846976LL}) &&
    (xa_air_sroa_pow2(int64_t{61}, int64_t{1}) == int64_t{2305843009213693952LL}) &&
    al_equal(xa_air_sroa_fold_i64(
      "l.shr",
      sexp(
        sexp(al_sym("imm-i"), int64_t{1152921504606846975LL}),
        sexp(al_sym("imm-i"), int64_t{59})
      ),
      AlMap{}
    ), int64_t{1}) &&
    al_equal(xa_air_sroa_fold_i64(
      "l.shr",
      sexp(sexp(al_sym("imm-i"), int64_t{104}), sexp(al_sym("imm-i"), int64_t{60})),
      AlMap{}
    ), int64_t{0}) &&
    al_equal(xa_air_sroa_fold_i64(
      "l.shr",
      sexp(
        sexp(al_sym("imm-i"), int64_t{1152921504606846975LL}),
        sexp(al_sym("imm-i"), int64_t{60})
      ),
      AlMap{}
    ), int64_t{0}) &&
    al_equal(xa_air_sroa_fold_i64(
      "l.shr",
      sexp(
        sexp(al_sym("imm-i"), int64_t{1152921504606846975LL}),
        sexp(al_sym("imm-i"), int64_t{61})
      ),
      AlMap{}
    ), int64_t{0}) &&
    al_equal(xa_air_sroa_fold_i64(
      "l.shr",
      sexp(
        sexp(al_sym("imm-i"), int64_t{1152921504606846975LL}),
        sexp(al_sym("imm-i"), int64_t{63})
      ),
      AlMap{}
    ), int64_t{0}));
  const auto s_sr = al_cat("(air-module r2_sroa_shr\n", "  (func sroa_shr61 ((x val)) -> (i64) (attrs (effects read alloc) loop-opt)\n", "    (block entry ((x val))\n", "      (= (v val) (h.vec.new x))\n", "      (= (hdr i64) (l.load (type i64) v (i -5)))\n", "      (= (q60 i64) (l.shr hdr (i 60))) (= (q61 i64) (l.shr hdr (i 61)))\n", "      (= (c0 b1) (l.eq q60 (i 0))) (br c0 (ok) (bad)))\n", "    (block ok () (ret q61))\n", "    (block bad () (ret (i 99)))))\n");
  const auto p_sr = xa_air_parse_str(s_sr);
  const auto m_sr = al_if(al_truthy(xa_air_err_p(p_sr)), [&]() { return nullptr; }, [&]() { return al_tail(p_sr); });
  const auto f_sr = al_if(al_is_null(m_sr), [&]() { return nullptr; }, [&]() { return xa_air_opt_sroa_fn(al_head(xa_air_mod_funcs(m_sr))); });
  const auto v_sr = al_if(al_is_null(f_sr), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("r2_sroa_shr", nullptr, al_list(f_sr), nullptr)); });
  const auto sroa_ok = al_and(
    sroa_u_ok,
    [&]() -> AlVal {
      return ((!al_is_null(v_sr)) && (!al_is_null(al_head(v_sr))));
    }
  );
  const auto l2_lh_ok = xa_air_opt_r2_st_l2_ok_p("(attrs loop-header)");
  const auto l2_be_ok = xa_air_opt_r2_st_l2_ok_p("");
  const auto sd_pin_ok = xa_air_opt_r2_st_r3sd_ok_p();
  const auto cs_pin_ok = xa_air_r1_st_cs_pin_ok_p();
  const auto u2_pin_ok = xa_air_r1_st_uiv2_pin_ok_p();
  const auto pwf_pin_ok = xa_air_r1_st_pwf_pin_ok_p();
  return xa_air_opt_licm_st_fails(
    al_list(
      xa_air_opt_licm_st_check(sroa_ok, "sroa-shr60-shr61-no-wrap-div0"),
      xa_air_opt_licm_st_check(l2_lh_ok, "r1-l2-reject-loop-header-b3"),
      xa_air_opt_licm_st_check(l2_be_ok, "r1-l2-reject-unmarked-backedge-b3"),
      xa_air_opt_licm_st_check(sd_pin_ok, "r3-sink-dom-after-pinned-refine"),
      xa_air_opt_licm_st_check(cs_pin_ok, "cold-sink-after-pinned-refine"),
      xa_air_opt_licm_st_check(u2_pin_ok, "uiv2-after-pinned-refine"),
      xa_air_opt_licm_st_check(pwf_pin_ok, "pwf-chain-reject-pinned-refine")
    ),
    nullptr
  );
}

/// Self-test guards for R2 typed-vec trunc width check and R3 dom-NCA sinking past pinned `h.refine` prefixes.
[[nodiscard]] AlVal xa_air_opt_r2_st_guards_p() {
  const auto s1 = "(air-module r2_trm (func f ((x i8)) -> (i64) (attrs loop-opt) (block entry ((x i8)) (= (a i32) (l.zext (type i32) x)) (= (b i8) (l.trunc (type i8) a)) (= (c i64) (l.zext (type i64) b)) (ret c))))";
  const auto p1 = xa_air_parse_str(s1);
  const auto f1 = al_if(al_truthy(xa_air_err_p(p1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_r2_tvec_clean_fn(al_head(xa_air_mod_funcs(al_tail(p1)))); });
  const auto v1 = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("r2_trm", nullptr, al_list(f1), nullptr)); });
  const auto s2 = al_cat("(air-module r3_ref (func f ((c b1) (p val) (k i64)) -> (i64) (attrs loop-opt) ", "(block entry ((c b1) (p val) (k i64)) (= (s i64) (l.select c (i 8) (i 0))) (= (g b1) (l.eq k (i 0))) (br g t_blk f_blk)) ", "(block t_blk () (= (pr val) (h.refine p (fact fix))) (= (pb i64) (l.val.bits pr)) (= (r i64) (l.add pb s)) (ret r)) ", "(block f_blk () (ret (i 0)))))");
  const auto p2 = xa_air_parse_str(s2);
  const auto f2 = al_if(al_truthy(xa_air_err_p(p2)), [&]() { return nullptr; }, [&]() { return xa_air_opt_r3_sink_dom_fn(al_head(xa_air_mod_funcs(al_tail(p2)))); });
  const auto v2 = al_if(al_is_null(f2), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("r3_ref", nullptr, al_list(f2), nullptr)); });
  return ((!al_is_null(v1)) &&
    (!al_is_null(al_head(v1))) &&
    (!al_is_null(v2)) &&
    (!al_is_null(al_head(v2))));
}

/// If `av` is defined by `(l.fix.word (var w))` in a block dominating `b`, return `w`, else nil.
[[nodiscard]] AlVal xa_air_uiv2_fixword_src(auto av, int64_t b, auto valtbl, auto blocks, auto idom) {
  const auto st = xa_air_opt_licm_site(av, valtbl, blocks);
  if (al_is_null(st) ||
    al_is_null(al_nth(int64_t{1}, st)) ||
    (!(al_truthy(xa_air_v_dom_p(al_nth(int64_t{0}, st), b, idom))))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, st);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      return xa_air_v_op_arg1(al_head(as));
    } else {
      return nullptr;
    }
  }
}

/// Find an existing `(= (dn i64) (l.sar (var bn) (i 3)))` in instruction vector `iv[i..n)`, else nil.
[[nodiscard]] AlVal xa_air_uiv2_find_sar3(std::vector<AlVal> iv, int64_t i, int64_t n, auto bn) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.sar") &&
      al_is_pair(ds) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), bn) &&
      al_eq(xa_air_v_op_tag(al_head(al_tail(as))), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_head(al_tail(as))), int64_t{3})) {
      return xa_air_v_dst_name(al_head(ds));
    } else {
      return xa_air_uiv2_find_sar3(iv, al_fx_add(i, int64_t{1}), n, bn);
    }
  }
}

/// True when `blk` is a bare `(trap (sym int))` block with zero params and zero instructions.
// local
[[nodiscard]] AlVal xa_air_r2u64_trap_int_blk_p(auto blk) {
  const auto tm = xa_air_blk_term(blk);
  return al_and(
    al_is_null(xa_air_blk_params(blk)),
    [&]() -> AlVal {
      return al_and(
        (al_len(xa_air_blk_insts(blk)) == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(tm)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_term_op(tm)), "trap"),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto as = xa_air_term_args(tm);
                    return (al_is_pair(as) &&
                      al_is_null(al_tail(as)) &&
                      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
                      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), "int"));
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

/// Matches `((v_tag i64) (v_ov b1)) = (l.mul.ovf (var x) (i 8))` (either arg order, clean attrs/facts).
// local
[[nodiscard]] AlVal xa_air_r2u64_match_mul8(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto as = xa_air_inst_args(ins);
  if (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.mul.ovf") &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_pair(ds) &&
    al_is_pair(al_tail(ds)) &&
    al_is_null(al_tail(al_tail(ds))) &&
    al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, ds))), "i64") &&
    al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{1}, ds))), "b1") &&
    (xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{8}))) {
    return al_list(
      xa_air_v_dst_name(al_nth(int64_t{0}, ds)),
      xa_air_v_dst_name(al_nth(int64_t{1}, ds)),
      xa_air_v_op_arg1(al_nth(int64_t{0}, as))
    );
  } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{8}))) {
    return al_list(
      xa_air_v_dst_name(al_nth(int64_t{0}, ds)),
      xa_air_v_dst_name(al_nth(int64_t{1}, ds)),
      xa_air_v_op_arg1(al_nth(int64_t{1}, as))
    );
  } else {
    return nullptr;
  }
}

/// Matches `(d i64) = (l.loadx/l.load (type i64) (var vec) ...)` with clean attrs, returning `(d . vec)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_match_i64ld(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto as = xa_air_inst_args(ins);
  if ((al_equal(op, "l.loadx") || al_equal(op, "l.load")) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    return al_cons(xa_air_v_dst_name(al_head(ds)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
  } else {
    return nullptr;
  }
}

/// Counts `(var vn)` occurrences in operand list `args`.
// local
[[nodiscard]] int64_t xa_air_r2u64_occ(auto args, auto vn, int64_t n) {
  if (al_is_null(args)) {
    return n;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vn)) {
    return xa_air_r2u64_occ(al_tail(args), vn, al_fx_add(n, int64_t{1}));
  } else {
    return xa_air_r2u64_occ(al_tail(args), vn, n);
  }
}

/// Returns the 0-based index of `(var vn)` in operand list `args`, or -1 if absent.
// local
[[nodiscard]] int64_t xa_air_r2u64_find_slot(auto args, auto vn, int64_t idx) {
  if (al_is_null(args)) {
    return int64_t{-1};
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vn)) {
    return idx;
  } else {
    return xa_air_r2u64_find_slot(al_tail(args), vn, al_fx_add(idx, int64_t{1}));
  }
}

/// True for strictly non-trapping, non-writing, non-calling AIR-L ops allowed along trap-int paths.
[[nodiscard]] AlVal xa_air_r2u64_pure_op_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.copy") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "h.const") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.mul.ovf"));
}

/// True for pure non-load ops allowed inside a cold `rt_b_i64_vec_ref` block before/after the call.
// local
[[nodiscard]] AlVal xa_air_r2u64_cold_aux_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.copy") ||
    al_equal(op, "h.const"));
}

/// Matches fast block `((v_fix val) = (l.fix.word v_tag))` + `(jump (join_blk args...))`.
// local
[[nodiscard]] AlVal xa_air_r2u64_fast_fixw(auto blk, auto v_tag) {
  const auto iv = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  if (!(al_is_null(xa_air_blk_params(blk)) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
    (al_len(iv) == int64_t{1}) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(xa_air_term_args(tm)) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto ins = al_at_c<0>(iv);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto bref = al_head(xa_air_term_args(tm));
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "val") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), v_tag)) {
      return al_list(
        xa_air_v_dst_name(al_head(ds)),
        al_str(xa_air_v_op_arg1(bref)),
        xa_air_v_op_arg2(bref)
      );
    } else {
      return nullptr;
    }
  }
}

/// Scans cold block instructions verifying only aux ops + one `(call.rt rt_b_i64_vec_ref vec-v idx)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_cold_scan(std::vector<AlVal> iv, int64_t i, int64_t n, auto vec_v, auto found) {
  if (i >= n) {
    return found;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_null(found) &&
      al_equal(op, "call.rt") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "val") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "rt_b_i64_vec_ref") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vec_v)) {
      return xa_air_r2u64_cold_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vec_v,
        al_cons(xa_air_v_dst_name(al_head(ds)), i)
      );
    } else if (al_truthy(xa_air_r2u64_cold_aux_p(op))) {
      return xa_air_r2u64_cold_scan(iv, al_fx_add(i, int64_t{1}), n, vec_v, found);
    } else {
      return nullptr;
    }
  }
}

/// Matches cold block calling `rt_b_i64_vec_ref` on `vec-v` and jumping to `join-nm`.
// local
[[nodiscard]] AlVal xa_air_r2u64_cold_ref(auto blk, auto vec_v, auto join_nm) {
  const auto bat = xa_air_blk_attrs(blk);
  const auto tm = xa_air_blk_term(blk);
  if (!(al_is_null(xa_air_blk_params(blk)) &&
    al_truthy(xa_air_v_has_attr_p(bat, "cold")) &&
    (!(al_truthy(xa_air_v_has_attr_p(bat, "handler")))) &&
    (!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(xa_air_term_args(tm)) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))), join_nm))) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(blk);
    const auto sc = xa_air_r2u64_cold_scan(iv, int64_t{0}, al_len(iv), vec_v, nullptr);
    if (al_is_null(sc)) {
      return nullptr;
    } else {
      return al_list(al_head(sc), al_tail(sc), xa_air_v_op_arg2(al_head(xa_air_term_args(tm))));
    }
  }
}

/// Collects all `i64` loads `(d . vec)` in `iv[i..n)` into `ld-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_blk_lds(std::vector<AlVal> iv, int64_t i, int64_t n, auto ld_m) {
  if (i >= n) {
    return ld_m;
  } else {
    const auto m = xa_air_r2u64_match_i64ld(al_vec_ref(iv, i));
    return xa_air_r2u64_blk_lds(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(m), [&]() { return ld_m; }, [&]() { return al_put(ld_m, al_head(m), al_tail(m)); })
    );
  }
}

/// Finds `(v_tag v_ov v_raw)` for `ov-v` in `iv[i..n)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_find_mul8(std::vector<AlVal> iv, int64_t i, int64_t n, auto ov_v) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto m = xa_air_r2u64_match_mul8(al_vec_ref(iv, i));
    if ((!al_is_null(m)) && al_equal(al_nth(int64_t{1}, m), ov_v)) {
      return m;
    } else {
      return xa_air_r2u64_find_mul8(iv, al_fx_add(i, int64_t{1}), n, ov_v);
    }
  }
}

/// Matches an `i64-vec-ref` overflow join diamond rooted at block `b`.
// local
[[nodiscard]] AlVal xa_air_r2u64_match_diamond(std::vector<AlVal> blocks, int64_t b, auto blkidx, auto inst_tgts, auto fact_m) {
  const auto blk = al_vec_ref(blocks, b);
  const auto tm = xa_air_blk_term(blk);
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!((!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    (xa_list_len(tas) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
    al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))))) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(blk);
    const auto ni = al_len(iv);
    const auto m8 = xa_air_r2u64_find_mul8(iv, int64_t{0}, ni, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
    const auto vec_v = al_if(al_is_null(m8), [&]() { return nullptr; }, [&]() { return al_get(xa_air_r2u64_blk_lds(iv, int64_t{0}, ni, AlMap{}), al_nth(int64_t{2}, m8)); });
    const auto cb = al_if(al_is_null(vec_v), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); });
    const auto fb = al_if(al_is_null(vec_v), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); });
    const auto fw = [&]() -> AlVal {
      if (al_truthy(vec_v) &&
        al_truthy(cb) &&
        al_truthy(fb) &&
        (!(cb == fb)) &&
        (!(cb == b)) &&
        (!(fb == b))) {
        return xa_air_r2u64_fast_fixw(al_vec_ref(blocks, fb), al_nth(int64_t{0}, m8));
      } else {
        return nullptr;
      }
    }();
    const auto jnm = al_if(al_is_null(fw), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, fw); });
    const auto cr = al_if((al_is_null(jnm) || al_has(inst_tgts, jnm)), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_cold_ref(al_vec_ref(blocks, cb), vec_v, jnm); });
    const auto jb = al_if(al_is_null(cr), [&]() { return nullptr; }, [&]() { return al_get(blkidx, jnm); });
    if (al_is_null(jb)) {
      return nullptr;
    } else {
      const auto jblk = al_vec_ref(blocks, jb);
      const auto jps = xa_air_blk_params(jblk);
      const auto slot = xa_air_r2u64_find_slot(al_nth(int64_t{2}, fw), al_nth(int64_t{0}, fw), int64_t{0});
      const auto cslot = xa_air_r2u64_find_slot(al_nth(int64_t{2}, cr), al_nth(int64_t{0}, cr), int64_t{0});
      if ((slot < int64_t{0}) ||
        (!(slot == cslot)) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(jblk), "handler")) ||
        (xa_air_r2u64_occ(al_nth(int64_t{2}, fw), al_nth(int64_t{0}, fw), int64_t{0}) > int64_t{1}) ||
        (xa_air_r2u64_occ(al_nth(int64_t{2}, cr), al_nth(int64_t{0}, cr), int64_t{0}) > int64_t{1}) ||
        (xa_air_r2u64_occ(al_nth(int64_t{2}, fw), al_nth(int64_t{0}, m8), int64_t{0}) > int64_t{0}) ||
        (slot >= xa_list_len(jps)) ||
        (!(al_equal(al_str(xa_air_v_param_type(al_nth(slot, jps))), "val"))) ||
        al_has(fact_m, xa_air_v_param_name(al_nth(slot, jps)))) {
        return nullptr;
      } else {
        return al_list(
          b,
          fb,
          cb,
          jb,
          slot,
          al_nth(int64_t{2}, m8),
          al_nth(int64_t{0}, m8),
          al_nth(int64_t{1}, m8),
          al_nth(int64_t{0}, fw),
          al_nth(int64_t{0}, cr),
          al_nth(int64_t{2}, fw),
          al_nth(int64_t{2}, cr),
          al_nth(int64_t{1}, cr)
        );
      }
    }
  }
}

/// Propagates non-fixnum (`tag != 0`) taint across one block `iv[i..n)` for `xa-air-r2u64-must-trap-int`.
// local
[[nodiscard]] AlVal xa_air_r2u64_mti_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto nfv, auto nfi, auto nzt, auto fb1, auto tb1) {
  if (i >= n) {
    return al_list(nfv, nfi, nzt, fb1, tb1);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (!al_truthy(xa_air_r2u64_pure_op_p(op))) {
      return nullptr;
    } else if (al_truthy(one) &&
      al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(nfv, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        nfv,
        al_put(nfi, d0, true),
        nzt,
        fb1,
        tb1
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.or") &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_has(nfi, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(nfi, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))))) {
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        nfv,
        al_put(nfi, d0, true),
        nzt,
        fb1,
        tb1
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.and") &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_has(nfi, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{7}))) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(nfi, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
          al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{7}))))) {
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        nfv,
        nfi,
        al_put(nzt, d0, true),
        fb1,
        tb1
      );
    } else if (al_truthy(one) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_has(nzt, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{0}))) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_has(nzt, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
          al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{0}))))) {
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        nfv,
        nfi,
        nzt,
        al_if(al_equal(op, "l.eq"), [&]() { return al_put(fb1, d0, true); }, [&]() { return fb1; }),
        al_if(al_equal(op, "l.ne"), [&]() { return al_put(tb1, d0, true); }, [&]() { return tb1; })
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(nfv, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_has(nfv, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) {
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(nfv, d0, true),
        nfi,
        nzt,
        fb1,
        tb1
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.copy") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      const auto s = xa_air_v_op_arg1(al_head(as));
      return xa_air_r2u64_mti_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_has(nfv, s), [&]() { return al_put(nfv, d0, true); }, [&]() { return nfv; }),
        al_if(al_has(nfi, s), [&]() { return al_put(nfi, d0, true); }, [&]() { return nfi; }),
        nzt,
        fb1,
        tb1
      );
    } else {
      return xa_air_r2u64_mti_insts(iv, al_fx_add(i, int64_t{1}), n, nfv, nfi, nzt, fb1, tb1);
    }
  }
}

/// Propagates `nf-val` across a `blk-ref` edge into target block parameters.
// local
[[nodiscard]] AlVal xa_air_r2u64_mti_edge_nf(auto targs, auto bps, auto nfv) {
  if (al_is_null(targs) || al_is_null(bps)) {
    return nfv;
  } else {
    const auto add = (al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
      al_has(nfv, xa_air_v_op_arg1(al_head(targs))));
    return xa_air_r2u64_mti_edge_nf(
      al_tail(targs),
      al_tail(bps),
      al_if(al_truthy(add), [&]() { return al_put(nfv, xa_air_v_param_name(al_head(bps)), true); }, [&]() { return nfv; })
    );
  }
}

/// Tail-recursive worklist verifier proving every path from `wl` inevitably reaches `(trap (sym int))`.
// local
[[nodiscard]] AlVal xa_air_r2u64_must_trap_int(auto wl, std::vector<AlVal> blocks, auto blkidx, auto trap_nm, int64_t fuel) {
  if (al_is_null(wl)) {
    return trap_nm;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto it = al_head(wl);
    const auto rest = al_tail(wl);
    const auto bid = al_nth(int64_t{0}, it);
    const auto path = al_nth(int64_t{4}, it);
    const auto blk = al_vec_ref(blocks, bid);
    if (al_has(path, bid)) {
      return nullptr;
    } else if (al_truthy(xa_air_r2u64_trap_int_blk_p(blk))) {
      return xa_air_r2u64_must_trap_int(
        rest,
        blocks,
        blkidx,
        al_str(xa_air_blk_name(blk)),
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      const auto st = xa_air_r2u64_mti_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        al_nth(int64_t{1}, it),
        al_nth(int64_t{2}, it),
        al_nth(int64_t{3}, it),
        AlMap{},
        AlMap{}
      );
      if (al_is_null(st)) {
        return nullptr;
      } else {
        const auto nfv1 = al_nth(int64_t{0}, st);
        const auto nfi1 = al_nth(int64_t{1}, st);
        const auto nzt1 = al_nth(int64_t{2}, st);
        const auto fb1 = al_nth(int64_t{3}, st);
        const auto tb1 = al_nth(int64_t{4}, st);
        const auto path1 = al_put(path, bid, true);
        const auto tm = xa_air_blk_term(blk);
        const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
        const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
        if (al_equal(top, "jump") &&
          al_is_pair(tas) &&
          al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref"))) {
          const auto tid = al_get(blkidx, al_str(xa_air_v_op_arg1(al_head(tas))));
          if (al_is_null(tid)) {
            return nullptr;
          } else {
            return xa_air_r2u64_must_trap_int(
              al_cons(al_list(
                tid,
                xa_air_r2u64_mti_edge_nf(
                  xa_air_v_op_arg2(al_head(tas)),
                  xa_air_blk_params(al_vec_ref(blocks, tid)),
                  nfv1
                ),
                nfi1,
                nzt1,
                path1
              ), rest),
              blocks,
              blkidx,
              trap_nm,
              al_fx_sub(fuel, int64_t{1})
            );
          }
        } else if (al_equal(top, "br") &&
          (xa_list_len(tas) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          const auto cv = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, tas)); }, [&]() { return ""; });
          const auto tid = al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
          const auto fid = al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
          if (al_is_null(tid) || al_is_null(fid)) {
            return nullptr;
          } else {
            const auto wl1 = [&]() -> AlVal {
              if (al_has(tb1, cv)) {
                return rest;
              } else {
                return al_cons(al_list(
                  fid,
                  xa_air_r2u64_mti_edge_nf(
                    xa_air_v_op_arg2(al_nth(int64_t{2}, tas)),
                    xa_air_blk_params(al_vec_ref(blocks, fid)),
                    nfv1
                  ),
                  nfi1,
                  nzt1,
                  path1
                ), rest);
              }
            }();
            const auto wl2 = [&]() -> AlVal {
              if (al_has(fb1, cv)) {
                return wl1;
              } else {
                return al_cons(al_list(
                  tid,
                  xa_air_r2u64_mti_edge_nf(
                    xa_air_v_op_arg2(al_nth(int64_t{1}, tas)),
                    xa_air_blk_params(al_vec_ref(blocks, tid)),
                    nfv1
                  ),
                  nfi1,
                  nzt1,
                  path1
                ), wl1);
              }
            }();
            return xa_air_r2u64_must_trap_int(wl2, blocks, blkidx, trap_nm, al_fx_sub(fuel, int64_t{1}));
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Sub-pass 1 reverse-RPO loop redirecting proven-trapping `i64-vec-ref` overflow edges to `(trap int)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_tf_loop(auto rev_rpo, std::vector<AlVal> blocks, auto blkidx, auto inst_tgts, auto fact_m, auto chg) {
  if (al_is_null(rev_rpo)) {
    return al_cons(blocks, chg);
  } else {
    const auto b = al_head(rev_rpo);
    const auto dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m);
    const auto tnm = [&]() -> AlVal {
      if (al_is_null(dm)) {
        return nullptr;
      } else {
        const auto pnm = xa_air_v_param_name(al_nth(al_nth(int64_t{4}, dm), xa_air_blk_params(al_vec_ref(blocks, al_nth(int64_t{3}, dm)))));
        return xa_air_r2u64_must_trap_int(
          al_list(al_list(al_nth(int64_t{3}, dm), al_put(AlMap{}, pnm, true), AlMap{}, AlMap{}, AlMap{})),
          blocks,
          blkidx,
          nullptr,
          int64_t{48}
        );
      }
    }();
    if (al_is_null(tnm)) {
      return xa_air_r2u64_tf_loop(al_tail(rev_rpo), blocks, blkidx, inst_tgts, fact_m, chg);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto tm = xa_air_blk_term(blk);
      const auto tas = xa_air_term_args(tm);
      const auto nblk = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        xa_air_mk_term(
          "br",
          al_list(
            al_nth(int64_t{0}, tas),
            al_list(al_sym("blk-ref"), tnm, nullptr),
            al_nth(int64_t{2}, tas)
          ),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        ),
        xa_air_blk_attrs(blk)
      );
      return xa_air_r2u64_tf_loop(
        al_tail(rev_rpo),
        xa_air_opt_h_merge_blks(
          blocks,
          int64_t{0},
          al_len(blocks),
          al_put(AlMap{}, b, nblk),
          nullptr
        ),
        blkidx,
        inst_tgts,
        fact_m,
        true
      );
    }
  }
}

/// Sub-pass 1: redirects `i64-vec-ref` 61-bit overflow edges directly to `(trap (sym int))` when every path inevitably traps `int`.
// local
[[nodiscard]] AlVal xa_air_r2u64_trap_fold_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (nb < int64_t{4}) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto r = xa_air_r2u64_tf_loop(
      al_reverse(al_nth(int64_t{1}, pri)),
      blocks,
      blkidx,
      xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{}),
      xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      ),
      nullptr
    );
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r))));
    }
  }
}

/// Collects syntactic incoming edges `(from-bid . blk-ref-args)` per target block id from terminator ops.
// local
[[nodiscard]] AlVal xa_air_r2u64_in_ops(auto ops, int64_t b, auto blkidx, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
      return xa_air_r2u64_in_ops(
        al_tail(ops),
        b,
        blkidx,
        al_if(al_is_null(tid), [&]() { return acc; }, [&]() { return al_put(acc, tid, al_cons(al_cons(b, xa_air_v_op_arg2(op)), al_get(acc, tid))); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r2u64_in_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), b, blkidx, acc);
    } else {
      return xa_air_r2u64_in_ops(al_tail(ops), b, blkidx, acc);
    }
  }
}

/// Builds syntactic incoming-edge map `bid -> ((pred-bid . edge-args) ...)` across `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_in_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_r2u64_in_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return xa_air_r2u64_in_ops(xa_air_term_args(tm), b, blkidx, acc); })
    );
  }
}

/// True when `fn` already has read/write/alloc/move/hp/trap effects and no nogc/no-tc/wproof-body/ffi-export attrs.
// local
[[nodiscard]] AlVal xa_air_r2u64_can_rt_call_p(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  const auto ef = xa_air_fn_effects(fn);
  return (al_is_int(ef) &&
    ((ef & int64_t{63}) == int64_t{63}) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "nogc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))));
}

/// Maps generic compare runtime name to AIR-L signed/eq opcode, or nil.
[[nodiscard]] AlVal xa_air_r2u64_gen_cmp_op(auto rtn) {
  if (al_equal(rtn, "rt_b_lt")) {
    return "l.lt";
  } else if (al_equal(rtn, "rt_b_le")) {
    return "l.le";
  } else if (al_equal(rtn, "rt_b_gt")) {
    return "l.gt";
  } else if (al_equal(rtn, "rt_b_ge")) {
    return "l.ge";
  } else if (al_equal(rtn, "rt_b_num_eq")) {
    return "l.eq";
  } else {
    return nullptr;
  }
}

/// Replaces slot `slot` of operand list `args` with `new-op`.
// local
[[nodiscard]] AlVal xa_air_r2u64_set_slot(auto args, int64_t slot, auto new_op, int64_t i, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_air_r2u64_set_slot(
      al_tail(args),
      slot,
      new_op,
      al_fx_add(i, int64_t{1}),
      al_cons(al_if((i == slot), [&]() { return new_op; }, [&]() { return al_head(args); }), acc)
    );
  }
}

/// True when `opnd` is a proven `val (fix)` var or `h.const` fixnum.
[[nodiscard]] AlVal xa_air_r2u64_val_fix_p(auto opnd, auto valtbl, auto hc_m) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(opnd);
        return al_or(
          al_has(hc_m, vn),
          [&]() -> AlVal {
            return xa_air_v_has_fact_p(xa_air_v_val_facts(vn, valtbl), "fix");
          }
        );
      }();
    }
  );
}

/// Scans all blocks collecting single-dst defs (`def-m`), fixnum `h.const`s (`hc-m`), and `l.val.bits` (`vb-m`).
// local
[[nodiscard]] AlVal xa_air_r2u64_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto def_m, auto hc_m, auto vb_m) {
  if (i >= n) {
    return al_list(def_m, hc_m, vb_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dm1 = al_if(al_truthy(one), [&]() { return al_put(def_m, d0, al_cons(b, ins)); }, [&]() { return def_m; });
    const auto hc1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "h.const") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(as))))) {
        return al_put(hc_m, d0, xa_air_v_op_arg1(al_head(as)));
      } else {
        return hc_m;
      }
    }();
    const auto vb1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        return al_put(vb_m, d0, xa_air_v_op_arg1(al_head(as)));
      } else {
        return vb_m;
      }
    }();
    return xa_air_r2u64_scan_is(iv, al_fx_add(i, int64_t{1}), n, b, dm1, hc1, vb1);
  }
}

/// Block loop for `xa-air-r2u64-scan-is` (also records block-param defining blocks in `def-m`).
// local
[[nodiscard]] AlVal xa_air_r2u64_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m, auto hc_m, auto vb_m) {
  if (b >= nb) {
    return al_list(def_m, hc_m, vb_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto dm0 = xa_air_r2u64_bp_defs(xa_air_blk_params(blk), b, def_m);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r2u64_scan_is(iv, int64_t{0}, al_len(iv), b, dm0, hc_m, vb_m);
    return xa_air_r2u64_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Records block-param defining blocks in `def-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_bp_defs(auto ps, int64_t b, auto def_m) {
  if (al_is_null(ps)) {
    return def_m;
  } else {
    return xa_air_r2u64_bp_defs(
      al_tail(ps),
      b,
      al_put(def_m, xa_air_v_param_name(al_head(ps)), al_cons(b, nullptr))
    );
  }
}

/// Matches binary instruction `ins` with `want-op` and `imm-want` (or two vars when `imm-want` is nil).
// local
[[nodiscard]] AlVal xa_air_r2u64_ins_bin(auto ins, auto want_op, auto imm_want) {
  const auto as = xa_air_inst_args(ins);
  if (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), want_op) &&
    (xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else if (al_is_null(imm_want)) {
    if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else {
      return nullptr;
    }
  } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_equal(al_nth(int64_t{1}, as), imm_want)) {
    return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
  } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_equal(al_nth(int64_t{0}, as), imm_want)) {
    return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
  } else {
    return nullptr;
  }
}

/// Looks up `vn` in `(bid . ins)` map `def-m` and delegates to `xa-air-r2u64-ins-bin`.
[[nodiscard]] AlVal xa_air_r2u64_def_bin(auto def_m, auto vn, auto want_op, auto imm_want) {
  const auto e = al_get(def_m, vn);
  if (al_is_null(e) || al_is_null(al_tail(e))) {
    return nullptr;
  } else {
    return xa_air_r2u64_ins_bin(al_tail(e), want_op, imm_want);
  }
}

/// Collects exact-64-bit `i64-vec-ref` join diamonds across `blocks[b..nb)` into `dm-m` (keyed by join `p_val`).
// local
[[nodiscard]] AlVal xa_air_r2u64_find_dms(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto inst_tgts, auto fact_m, auto in_m, auto dm_m) {
  if (b >= nb) {
    return dm_m;
  } else {
    const auto dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m);
    if (al_is_null(dm)) {
      return xa_air_r2u64_find_dms(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        inst_tgts,
        fact_m,
        in_m,
        dm_m
      );
    } else {
      const auto fb = al_nth(int64_t{1}, dm);
      const auto cb = al_nth(int64_t{2}, dm);
      const auto jb = al_nth(int64_t{3}, dm);
      const auto slot = al_nth(int64_t{4}, dm);
      const auto pnm = xa_air_v_param_name(al_nth(slot, xa_air_blk_params(al_vec_ref(blocks, jb))));
      const auto fes = al_get(in_m, fb);
      const auto ces = al_get(in_m, cb);
      const auto ok = (al_is_pair(fes) &&
        al_is_null(al_tail(fes)) &&
        (al_head(al_head(fes)) == b) &&
        al_is_pair(ces) &&
        (!(al_has(dm_m, pnm))));
      return xa_air_r2u64_find_dms(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        inst_tgts,
        fact_m,
        in_m,
        al_if(al_truthy(ok), [&]() { return al_put(dm_m, pnm, dm); }, [&]() { return dm_m; })
      );
    }
  }
}

/// Finds single-pred cold `rt_b_i64_vec_ref` join params `(pnm -> (list cb v-slow slot eargs b))` for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_cold_refs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto in_m, auto inst_tgts, auto fact_m, auto dm0, auto cr_m) {
  if (b >= nb) {
    return cr_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(in_m, b);
    const auto ps = xa_air_blk_params(blk);
    const auto ok = al_and(
      (b > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(ps),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(es),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(es)),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(inst_tgts, al_str(xa_air_blk_name(blk))))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, al_head(al_head(es)))), "cold"),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto ctm = xa_air_blk_term(al_vec_ref(blocks, al_head(al_head(es))));
                                  return ((!al_is_null(ctm)) && al_equal(al_str(xa_air_term_op(ctm)), "jump"));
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
    const auto cr0 = [&]() -> AlVal {
      if (!al_truthy(ok)) {
        return cr_m;
      } else {
        return xa_air_r2u64_ex_cr_ps(
          ps,
          int64_t{0},
          al_head(al_head(es)),
          al_tail(al_head(es)),
          b,
          blocks,
          fact_m,
          dm0,
          cr_m
        );
      }
    }();
    const auto cr1 = al_if((al_len(cr0) > al_fx_add(al_len(cr_m), int64_t{1})), [&]() { return cr_m; }, [&]() { return cr0; });
    return xa_air_r2u64_ex_cold_refs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      in_m,
      inst_tgts,
      fact_m,
      dm0,
      cr1
    );
  }
}

/// Helper checking params of single-cold-pred block `b` against `call.rt rt_b_i64_vec_ref` in `cb`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_cr_ps(auto ps, int64_t slot, int64_t cb, auto eargs, int64_t b, std::vector<AlVal> blocks, auto fact_m, auto dm0, auto cr_m) {
  if (al_is_null(ps)) {
    return cr_m;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto a = al_nth(slot, eargs);
    const auto hit = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(fact_m, pn))),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(dm0, pn))),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(a), al_sym("var")),
                  [&]() -> AlVal {
                    return xa_air_r2u64_is_i64ref_def(
                      xa_air_blk_insts(al_vec_ref(blocks, cb)),
                      int64_t{0},
                      al_len(xa_air_blk_insts(al_vec_ref(blocks, cb))),
                      xa_air_v_op_arg1(a)
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_r2u64_ex_cr_ps(
      al_tail(ps),
      al_fx_add(slot, int64_t{1}),
      cb,
      eargs,
      b,
      blocks,
      fact_m,
      dm0,
      al_if(al_truthy(hit), [&]() { return al_put(cr_m, pn, al_list(cb, xa_air_v_op_arg1(a), slot, eargs, b)); }, [&]() { return cr_m; })
    );
  }
}

/// True when `vn` is defined in `iv[i..n)` by `(call.rt (sym rt_b_i64_vec_ref) ...)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_is_i64ref_def(std::vector<AlVal> iv, int64_t i, int64_t n, auto vn) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), vn) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), "rt_b_i64_vec_ref")) {
      return true;
    } else {
      return xa_air_r2u64_is_i64ref_def(iv, al_fx_add(i, int64_t{1}), n, vn);
    }
  }
}

/// True when every incoming edge at `slot` of `jb` is `v-fix`/`v-slow` (for diamond), in `w-m`, or `val (fix)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_edges_ok(auto edges, int64_t slot, auto dm, auto w_m, auto valtbl, auto hc_m) {
  if (al_is_null(edges)) {
    return true;
  } else {
    const auto e = al_head(edges);
    const auto pb = al_head(e);
    const auto a = al_nth(slot, al_tail(e));
    const auto ok = al_or(
      ((!al_is_null(dm)) &&
        (((pb == al_nth(int64_t{1}, dm)) &&
            al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(a), al_nth(int64_t{8}, dm))) ||
          ((pb == al_nth(int64_t{2}, dm)) &&
            al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(a), al_nth(int64_t{9}, dm))))),
      [&]() -> AlVal {
        return al_or(
          (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(w_m, xa_air_v_op_arg1(a))),
          [&]() -> AlVal {
            return xa_air_r2u64_val_fix_p(a, valtbl, hc_m);
          }
        );
      }
    );
    if (al_truthy(ok)) {
      return xa_air_r2u64_ex_edges_ok(al_tail(edges), slot, dm, w_m, valtbl, hc_m);
    } else {
      return nullptr;
    }
  }
}

/// Grows candidate Exact-64-bit web `w-m` through `l.select` and `val` block-params (fixed point).
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_grow_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto w_m, auto fact_m, auto valtbl, auto hc_m, auto chg) {
  if (i >= n) {
    return al_cons(w_m, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_truthy(one) &&
      al_equal(op, "l.select") &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "val") &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (!(al_has(w_m, d0))) &&
      (!(al_has(fact_m, d0))) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_truthy([&]() -> AlVal {
        const auto a = al_nth(int64_t{1}, as);
        const auto b = al_nth(int64_t{2}, as);
        return al_and(
          al_or(
            (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(w_m, xa_air_v_op_arg1(a))),
            [&]() -> AlVal {
              return xa_air_r2u64_val_fix_p(a, valtbl, hc_m);
            }
          ),
          [&]() -> AlVal {
            return al_or(
              (al_eq(xa_air_v_op_tag(b), al_sym("var")) && al_has(w_m, xa_air_v_op_arg1(b))),
              [&]() -> AlVal {
                return xa_air_r2u64_val_fix_p(b, valtbl, hc_m);
              }
            );
          }
        );
      }())) {
      return xa_air_r2u64_ex_grow_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(w_m, d0, al_sym("sel")),
        fact_m,
        valtbl,
        hc_m,
        true
      );
    } else {
      return xa_air_r2u64_ex_grow_is(iv, al_fx_add(i, int64_t{1}), n, w_m, fact_m, valtbl, hc_m, chg);
    }
  }
}

/// One pass of `w-m` growth over all blocks (selects + `val` join block params).
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_grow_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto in_m, auto inst_tgts, auto fact_m, auto valtbl, auto hc_m, auto w_m, auto chg) {
  if (b >= nb) {
    return al_cons(w_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto es = al_get(in_m, b);
    const auto w1 = [&]() -> AlVal {
      if ((b == int64_t{0}) ||
        al_is_null(es) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
        al_has(inst_tgts, bn)) {
        return al_cons(w_m, chg);
      } else {
        return xa_air_r2u64_ex_grow_ps(
          xa_air_blk_params(blk),
          int64_t{0},
          es,
          fact_m,
          valtbl,
          hc_m,
          w_m,
          chg
        );
      }
    }();
    const auto iv = xa_air_blk_insts(blk);
    const auto w2 = xa_air_r2u64_ex_grow_is(
      iv,
      int64_t{0},
      al_len(iv),
      al_head(w1),
      fact_m,
      valtbl,
      hc_m,
      al_tail(w1)
    );
    return xa_air_r2u64_ex_grow_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      in_m,
      inst_tgts,
      fact_m,
      valtbl,
      hc_m,
      al_head(w2),
      al_tail(w2)
    );
  }
}

/// Helper adding eligible `val` block-params into `w-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_grow_ps(auto ps, int64_t slot, auto es, auto fact_m, auto valtbl, auto hc_m, auto w_m, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(w_m, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto ok = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(w_m, pn))),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(fact_m, pn))),
              [&]() -> AlVal {
                return xa_air_r2u64_ex_edges_ok(es, slot, nullptr, w_m, valtbl, hc_m);
              }
            );
          }
        );
      }
    );
    return xa_air_r2u64_ex_grow_ps(
      al_tail(ps),
      al_fx_add(slot, int64_t{1}),
      es,
      fact_m,
      valtbl,
      hc_m,
      al_if(al_truthy(ok), [&]() { return al_put(w_m, pn, al_cons(al_sym("phi"), slot)); }, [&]() { return w_m; }),
      al_or(chg, [&]() -> AlVal { return ok; })
    );
  }
}

/// Scans block `iv[i..n)` for `(d i64) = (l.sar (var w) 3)` fed to an `i64` `l.storex`/`l.store`, returning `d`.
// local
[[nodiscard]] AlVal xa_air_r2u64_find_st_sar(std::vector<AlVal> iv, int64_t i, int64_t n, auto w, auto sarv) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto na = xa_list_len(as);
    if (al_is_null(sarv) &&
      al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (na == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), w) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3}))) {
      return xa_air_r2u64_find_st_sar(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        w,
        xa_air_v_dst_name(al_head(ds))
      );
    } else if ((!al_is_null(sarv)) &&
      ((al_equal(op, "l.storex") && (na >= int64_t{5})) ||
        (al_equal(op, "l.store") && (na == int64_t{4}))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_truthy([&]() -> AlVal {
        const auto vo = al_nth(al_fx_sub(na, int64_t{1}), as);
        return (al_eq(xa_air_v_op_tag(vo), al_sym("var")) && al_equal(xa_air_v_op_arg1(vo), sarv));
      }())) {
      return sarv;
    } else {
      return xa_air_r2u64_find_st_sar(iv, al_fx_add(i, int64_t{1}), n, w, sarv);
    }
  }
}

/// Scans block `iv[i..n)` for a matching `call.rt` (`iset` or generic compare) consuming `va` (and `vb` if non-nil).
// local
[[nodiscard]] AlVal xa_air_r2u64_has_rt_call(std::vector<AlVal> iv, int64_t i, int64_t n, auto cmp_op, auto va, auto vb) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call.rt") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym")) &&
      al_truthy([&]() -> AlVal {
        const auto rn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        if (al_is_null(cmp_op)) {
          return ((xa_list_len(as) == int64_t{4}) &&
            (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), va));
        } else {
          return ((xa_list_len(as) == int64_t{3}) &&
            al_equal(xa_air_r2u64_gen_cmp_op(rn), cmp_op) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), va) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), vb));
        }
      }())) {
      return true;
    } else {
      return xa_air_r2u64_has_rt_call(iv, al_fx_add(i, int64_t{1}), n, cmp_op, va, vb);
    }
  }
}

/// Finds `(cmp-dst cmp-op swapped-p)` matching `(l.lt/le/gt/ge/eq w0 w1)` in `iv[i..n)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_find_fcmp(std::vector<AlVal> iv, int64_t i, int64_t n, auto w0, auto w1) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      (al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.eq")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto a0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto a1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if (al_equal(a0, w0) && al_equal(a1, w1)) {
        return al_list(xa_air_v_dst_name(al_head(ds)), op, nullptr);
      } else if (al_equal(a0, w1) && al_equal(a1, w0)) {
        return al_list(xa_air_v_dst_name(al_head(ds)), op, true);
      } else {
        return xa_air_r2u64_find_fcmp(iv, al_fx_add(i, int64_t{1}), n, w0, w1);
      }
    } else {
      return xa_air_r2u64_find_fcmp(iv, al_fx_add(i, int64_t{1}), n, w0, w1);
    }
  }
}

/// Finds `(cmp-dst cmp-op q swapped-p)` matching `(l.lt/le/gt/ge/eq w (i 8*q))` or `((i 8*q) w)` with `fit61(q)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_find_fcmp_c(std::vector<AlVal> iv, int64_t i, int64_t n, auto w) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      (al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.eq"))) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(a0), w) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto c = xa_air_v_op_arg1(a1);
          return al_and(
            al_is_int(c),
            [&]() -> AlVal {
              return al_and(
                (!al_is_f64(c)),
                [&]() -> AlVal {
                  return al_and(
                    (al_mod(c, int64_t{8}) == int64_t{0}),
                    [&]() -> AlVal {
                      return xa_air_l_fixnum_fits(al_div(c, int64_t{8}));
                    }
                  );
                }
              );
            }
          );
        }())) {
        return al_list(
          xa_air_v_dst_name(al_head(ds)),
          op,
          al_div(xa_air_v_op_arg1(a1), int64_t{8}),
          nullptr
        );
      } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(a1), w) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto c = xa_air_v_op_arg1(a0);
          return al_and(
            al_is_int(c),
            [&]() -> AlVal {
              return al_and(
                (!al_is_f64(c)),
                [&]() -> AlVal {
                  return al_and(
                    (al_mod(c, int64_t{8}) == int64_t{0}),
                    [&]() -> AlVal {
                      return xa_air_l_fixnum_fits(al_div(c, int64_t{8}));
                    }
                  );
                }
              );
            }
          );
        }())) {
        return al_list(
          xa_air_v_dst_name(al_head(ds)),
          op,
          al_div(xa_air_v_op_arg1(a0), int64_t{8}),
          true
        );
      } else {
        return xa_air_r2u64_find_fcmp_c(iv, al_fx_add(i, int64_t{1}), n, w);
      }
    } else {
      return xa_air_r2u64_find_fcmp_c(iv, al_fx_add(i, int64_t{1}), n, w);
    }
  }
}

/// Scans block `iv[i..n)` for single-var generic compare `call.rt` (`va` in slot 1 if not swapped, slot 2 if swapped)
/// whose other operand is an `h.const` fixnum equal to `q`.
// local
[[nodiscard]] AlVal xa_air_r2u64_has_rt_cmp1(std::vector<AlVal> iv, int64_t i, int64_t n, auto cmp_op, auto va, auto q, auto hc_m, auto swapped) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto s = (al_truthy(swapped) ? int64_t{2} : int64_t{1});
    const auto o = (al_truthy(swapped) ? int64_t{1} : int64_t{2});
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym")) &&
      al_equal(xa_air_r2u64_gen_cmp_op(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))), cmp_op) &&
      al_eq(xa_air_v_op_tag(al_nth(s, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(s, as)), va) &&
      al_eq(xa_air_v_op_tag(al_nth(o, as)), al_sym("var")) &&
      al_has(hc_m, xa_air_v_op_arg1(al_nth(o, as))) &&
      (al_get(hc_m, xa_air_v_op_arg1(al_nth(o, as))) == q)) {
      return true;
    } else {
      return xa_air_r2u64_has_rt_cmp1(iv, al_fx_add(i, int64_t{1}), n, cmp_op, va, q, hc_m, swapped);
    }
  }
}

/// Collects verified `i64-vec-set` and generic-compare uses of `w-m` across `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_uses(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto in_m, auto def_m, auto vb_m, auto hc_m, auto w_m, auto gc_m, auto is_m, auto wok, auto gs) {
  if (b >= nb) {
    return al_list(gc_m, is_m, wok, gs);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto br_ok = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas))));
    const auto eqv = al_if(al_truthy(br_ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, tas)); }, [&]() { return nullptr; });
    const auto fb = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto sb = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    const auto andv = al_if(al_is_null(eqv), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_def_bin(def_m, eqv, "l.eq", sexp(al_sym("imm-i"), int64_t{0})); });
    const auto srcv = al_if(al_is_null(andv), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_def_bin(def_m, andv, "l.and", sexp(al_sym("imm-i"), int64_t{7})); });
    const auto f1 = al_and(
      (!al_is_null(fb)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(sb)),
          [&]() -> AlVal {
            return al_and(
              (!(fb == sb)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto fe = al_get(in_m, fb);
                  return (al_is_pair(fe) && al_is_null(al_tail(fe)) && (al_head(al_head(fe)) == b));
                }();
              }
            );
          }
        );
      }
    );
    if (al_is_null(srcv) || (!al_truthy(f1))) {
      return xa_air_r2u64_ex_uses(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        in_m,
        def_m,
        vb_m,
        hc_m,
        w_m,
        gc_m,
        is_m,
        wok,
        gs
      );
    } else {
      const auto vn = al_get(vb_m, srcv);
      const auto opair = al_if(al_is_null(vn), [&]() { return xa_air_r2u64_def_bin(def_m, srcv, "l.or", nullptr); }, [&]() { return nullptr; });
      if ((!al_is_null(vn)) && al_has(w_m, vn)) {
        const auto siv = xa_air_blk_insts(al_vec_ref(blocks, fb));
        const auto civ = xa_air_blk_insts(al_vec_ref(blocks, sb));
        const auto sarv = al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sb)), "cold")), [&]() { return xa_air_r2u64_find_st_sar(siv, int64_t{0}, al_len(siv), srcv, nullptr); }, [&]() { return nullptr; });
        const auto s1 = [&]() -> AlVal {
          const auto se = al_get(in_m, sb);
          return (al_is_pair(se) && al_is_null(al_tail(se)) && (al_head(al_head(se)) == b));
        }();
        const auto cmc = al_if((al_is_null(sarv) && al_truthy(s1)), [&]() { return xa_air_r2u64_find_fcmp_c(siv, int64_t{0}, al_len(siv), srcv); }, [&]() { return nullptr; });
        if ((!al_is_null(sarv)) &&
          al_truthy(xa_air_r2u64_has_rt_call(civ, int64_t{0}, al_len(civ), nullptr, vn, nullptr))) {
          return xa_air_r2u64_ex_uses(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            in_m,
            def_m,
            vb_m,
            hc_m,
            w_m,
            gc_m,
            al_put(is_m, b, al_list(eqv, sarv, b, fb, sb, srcv)),
            al_put(al_put(al_put(wok, srcv, al_sym("is")), sarv, true), andv, true),
            gs
          );
        } else if ((!al_is_null(cmc)) &&
          al_truthy(xa_air_r2u64_has_rt_cmp1(
            civ,
            int64_t{0},
            al_len(civ),
            al_nth(int64_t{1}, cmc),
            vn,
            al_nth(int64_t{2}, cmc),
            hc_m,
            al_nth(int64_t{3}, cmc)
          ))) {
          return xa_air_r2u64_ex_uses(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            in_m,
            def_m,
            vb_m,
            hc_m,
            w_m,
            al_put(gc_m, b, al_list(
              eqv,
              nullptr,
              srcv,
              nullptr,
              vn,
              al_list(al_sym("imm-i"), al_nth(int64_t{2}, cmc)),
              al_nth(int64_t{0}, cmc),
              al_nth(int64_t{1}, cmc),
              al_nth(int64_t{3}, cmc),
              b,
              fb,
              sb
            )),
            is_m,
            al_put(al_put(al_put(wok, srcv, al_sym("gc")), andv, true), al_nth(int64_t{0}, cmc), true),
            al_put(gs, sb, true)
          );
        } else {
          return xa_air_r2u64_ex_uses(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            in_m,
            def_m,
            vb_m,
            hc_m,
            w_m,
            gc_m,
            is_m,
            wok,
            gs
          );
        }
      } else if (al_is_pair(opair) &&
        al_truthy([&]() -> AlVal {
          const auto se = al_get(in_m, sb);
          return (al_is_pair(se) && al_is_null(al_tail(se)) && (al_head(al_head(se)) == b));
        }())) {
        const auto w0 = al_head(opair);
        const auto w1 = al_tail(opair);
        const auto v0 = al_get(vb_m, w0);
        const auto v1 = al_get(vb_m, w1);
        const auto fiv = xa_air_blk_insts(al_vec_ref(blocks, fb));
        const auto cm = al_if((al_truthy(v0) && al_truthy(v1) && (al_has(w_m, v0) || al_has(w_m, v1))), [&]() { return xa_air_r2u64_find_fcmp(fiv, int64_t{0}, al_len(fiv), w0, w1); }, [&]() { return nullptr; });
        const auto va = al_if((al_truthy(cm) && al_truthy(al_nth(int64_t{2}, cm))), [&]() { return v1; }, [&]() { return v0; });
        const auto vb = al_if((al_truthy(cm) && al_truthy(al_nth(int64_t{2}, cm))), [&]() { return v0; }, [&]() { return v1; });
        const auto wa = al_if((al_truthy(cm) && al_truthy(al_nth(int64_t{2}, cm))), [&]() { return w1; }, [&]() { return w0; });
        const auto wb = al_if((al_truthy(cm) && al_truthy(al_nth(int64_t{2}, cm))), [&]() { return w0; }, [&]() { return w1; });
        const auto siv = xa_air_blk_insts(al_vec_ref(blocks, sb));
        if (al_truthy(cm) &&
          al_truthy(xa_air_r2u64_has_rt_call(siv, int64_t{0}, al_len(siv), al_nth(int64_t{1}, cm), va, vb))) {
          const auto wo1 = al_put(al_put(al_put(wok, srcv, true), andv, true), al_nth(int64_t{0}, cm), true);
          const auto wo2 = al_if(al_has(w_m, va), [&]() { return al_put(wo1, wa, al_sym("gc")); }, [&]() { return wo1; });
          const auto wo3 = al_if(al_has(w_m, vb), [&]() { return al_put(wo2, wb, al_sym("gc")); }, [&]() { return wo2; });
          return xa_air_r2u64_ex_uses(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            in_m,
            def_m,
            vb_m,
            hc_m,
            w_m,
            al_put(gc_m, b, al_list(
              eqv,
              srcv,
              wa,
              wb,
              va,
              vb,
              al_nth(int64_t{0}, cm),
              al_nth(int64_t{1}, cm),
              nullptr,
              b,
              fb,
              sb
            )),
            is_m,
            wo3,
            al_put(gs, sb, true)
          );
        } else {
          return xa_air_r2u64_ex_uses(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            in_m,
            def_m,
            vb_m,
            hc_m,
            w_m,
            gc_m,
            is_m,
            wok,
            gs
          );
        }
      } else {
        return xa_air_r2u64_ex_uses(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          in_m,
          def_m,
          vb_m,
          hc_m,
          w_m,
          gc_m,
          is_m,
          wok,
          gs
        );
      }
    }
  }
}

/// Collects all `w-m` vars whose uses (or `l.val.bits` temps) appear in unverified operands.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_bad_ops(auto ops, auto w_m, auto vb_m, auto bad_m) {
  if (al_is_null(ops)) {
    return bad_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto ov = al_get(vb_m, vn);
      if (al_has(w_m, vn)) {
        return xa_air_r2u64_ex_bad_ops(al_tail(ops), w_m, vb_m, al_put(bad_m, vn, true));
      } else if ((!al_is_null(ov)) && al_has(w_m, ov)) {
        return xa_air_r2u64_ex_bad_ops(al_tail(ops), w_m, vb_m, al_put(bad_m, ov, true));
      } else {
        return xa_air_r2u64_ex_bad_ops(al_tail(ops), w_m, vb_m, bad_m);
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r2u64_ex_bad_ops(
        xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)),
        w_m,
        vb_m,
        bad_m
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r2u64_ex_bad_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), w_m, vb_m, bad_m);
    } else {
      return xa_air_r2u64_ex_bad_ops(al_tail(ops), w_m, vb_m, bad_m);
    }
  }
}

/// Validates instruction and terminator uses across all blocks for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_chk_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto cold_p, auto scmp_p, auto w_m, auto vb_m, auto wok, auto bad_m) {
  if (i >= n) {
    return bad_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto ok = al_or(
      al_and(one, [&]() -> AlVal { return (al_equal(op, "l.select") && al_has(w_m, d0)); }),
      [&]() -> AlVal {
        return al_or(
          al_and(
            one,
            [&]() -> AlVal {
              return (al_has(wok, d0) &&
                (al_equal(op, "l.val.bits") ||
                  al_equal(op, "l.or") ||
                  al_equal(op, "l.and") ||
                  al_equal(op, "l.sar") ||
                  al_equal(op, "l.lt") ||
                  al_equal(op, "l.le") ||
                  al_equal(op, "l.gt") ||
                  al_equal(op, "l.ge") ||
                  al_equal(op, "l.eq")));
            }
          ),
          [&]() -> AlVal {
            return al_and(
              al_equal(op, "call.rt"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(as),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto rn = al_str(xa_air_v_op_arg1(al_head(as)));
                          return al_or(
                            al_and(
                              cold_p,
                              [&]() -> AlVal {
                                return (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set"));
                              }
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                al_or(cold_p, [&]() -> AlVal { return scmp_p; }),
                                [&]() -> AlVal {
                                  return (!al_is_null(xa_air_r2u64_gen_cmp_op(rn)));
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
    return xa_air_r2u64_ex_chk_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      cold_p,
      scmp_p,
      w_m,
      vb_m,
      wok,
      al_if(al_truthy(ok), [&]() { return bad_m; }, [&]() { return xa_air_r2u64_ex_bad_ops(as, w_m, vb_m, bad_m); })
    );
  }
}

/// Validates terminator `blk-ref` args against `w-m` block params.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_chk_bref(auto targs, auto bps, auto w_m, auto vb_m, auto bad_m) {
  if (al_is_null(targs)) {
    return bad_m;
  } else {
    const auto a = al_head(targs);
    const auto pn = al_if(al_is_pair(bps), [&]() { return xa_air_v_param_name(al_head(bps)); }, [&]() { return nullptr; });
    const auto ok = ((!al_is_null(pn)) &&
      al_has(w_m, pn) &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_has(w_m, xa_air_v_op_arg1(a)));
    return xa_air_r2u64_ex_chk_bref(
      al_tail(targs),
      al_if(al_is_pair(bps), [&]() { return al_tail(bps); }, [&]() { return nullptr; }),
      w_m,
      vb_m,
      al_if(al_truthy(ok), [&]() { return bad_m; }, [&]() { return xa_air_r2u64_ex_bad_ops(al_list(a), w_m, vb_m, bad_m); })
    );
  }
}

/// Validates all terminator operands of one block for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_chk_term(auto ops, auto blkidx, std::vector<AlVal> blocks, auto w_m, auto vb_m, auto bad_m) {
  if (al_is_null(ops)) {
    return bad_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
      const auto bps = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(blocks, tid)); });
      return xa_air_r2u64_ex_chk_term(
        al_tail(ops),
        blkidx,
        blocks,
        w_m,
        vb_m,
        xa_air_r2u64_ex_chk_bref(xa_air_v_op_arg2(op), bps, w_m, vb_m, bad_m)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r2u64_ex_chk_term(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        blkidx,
        blocks,
        w_m,
        vb_m,
        bad_m
      );
    } else {
      return xa_air_r2u64_ex_chk_term(
        al_tail(ops),
        blkidx,
        blocks,
        w_m,
        vb_m,
        xa_air_r2u64_ex_bad_ops(al_list(op), w_m, vb_m, bad_m)
      );
    }
  }
}

/// Scans all blocks checking every use of `w-m` vars and their `l.val.bits` temps.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_chk_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto w_m, auto vb_m, auto wok, auto gs, auto bad_m) {
  if (b >= nb) {
    return bad_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto b1 = xa_air_r2u64_ex_chk_is(
      iv,
      int64_t{0},
      al_len(iv),
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
      al_has(gs, b),
      w_m,
      vb_m,
      wok,
      bad_m
    );
    const auto tm = xa_air_blk_term(blk);
    return xa_air_r2u64_ex_chk_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      w_m,
      vb_m,
      wok,
      gs,
      al_if(al_is_null(tm), [&]() { return b1; }, [&]() { return xa_air_r2u64_ex_chk_term(xa_air_term_args(tm), blkidx, blocks, w_m, vb_m, b1); })
    );
  }
}

/// Prunes `bad-m` and producer-invalidated members from `w-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_prune_ks(auto ks, auto bad_m, auto dm_m, auto def_m, auto in_m, auto valtbl, auto hc_m, auto w_m, auto acc, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(acc, chg);
  } else {
    const auto k = al_head(ks);
    const auto kind = al_get(w_m, k);
    const auto drop = [&]() -> AlVal {
      if (al_has(bad_m, k)) {
        return true;
      } else if (al_eq(kind, al_sym("sel"))) {
        const auto as = xa_air_inst_args(al_tail(al_get(def_m, k)));
        const auto a = al_nth(int64_t{1}, as);
        const auto b = al_nth(int64_t{2}, as);
        return (!(((al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
              al_has(w_m, xa_air_v_op_arg1(a)) &&
              (!(al_has(bad_m, xa_air_v_op_arg1(a))))) ||
            al_truthy(xa_air_r2u64_val_fix_p(a, valtbl, hc_m))) &&
          ((al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
              al_has(w_m, xa_air_v_op_arg1(b)) &&
              (!(al_has(bad_m, xa_air_v_op_arg1(b))))) ||
            al_truthy(xa_air_r2u64_val_fix_p(b, valtbl, hc_m)))));
      } else if (al_eq(kind, al_sym("dm"))) {
        const auto dm = al_get(dm_m, k);
        return (!(al_truthy(xa_air_r2u64_ex_edges_ok(
          al_get(in_m, al_nth(int64_t{3}, dm)),
          al_nth(int64_t{4}, dm),
          dm,
          w_m,
          valtbl,
          hc_m
        ))));
      } else if (al_eq(kind, al_sym("cr"))) {
        return nullptr;
      } else {
        return (!(al_truthy(xa_air_r2u64_ex_edges_ok(
          al_get(in_m, al_head(al_get(def_m, k))),
          al_tail(kind),
          nullptr,
          w_m,
          valtbl,
          hc_m
        ))));
      }
    }();
    return xa_air_r2u64_ex_prune_ks(
      al_tail(ks),
      bad_m,
      dm_m,
      def_m,
      in_m,
      valtbl,
      hc_m,
      w_m,
      al_if(al_truthy(drop), [&]() { return acc; }, [&]() { return al_put(acc, k, kind); }),
      al_or(chg, [&]() -> AlVal { return drop; })
    );
  }
}

/// Prunes candidate Exact-64-bit web `w-m` to a verified closed fixpoint.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_fixpoint(std::vector<AlVal> blocks, int64_t nb, auto blkidx, auto in_m, auto dm_m, auto def_m, auto vb_m, auto valtbl, auto hc_m, auto tq, auto w_m, int64_t rem) {
  if ((al_len(w_m) == int64_t{0}) || (rem <= int64_t{0})) {
    return al_list(AlMap{}, AlMap{}, AlMap{});
  } else {
    const auto ur = xa_air_r2u64_ex_uses(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      in_m,
      def_m,
      vb_m,
      hc_m,
      w_m,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{}
    );
    const auto bad0 = xa_air_r2u64_ex_chk_blks(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      w_m,
      vb_m,
      al_nth(int64_t{2}, ur),
      al_nth(int64_t{3}, ur),
      AlMap{}
    );
    const auto bad = xa_air_r2u64_gd_bad(
      al_map_keys(al_nth(int64_t{1}, ur)),
      al_nth(int64_t{1}, ur),
      def_m,
      vb_m,
      w_m,
      tq,
      int64_t{0},
      xa_air_r2u64_gd_bad(
        al_map_keys(al_nth(int64_t{0}, ur)),
        al_nth(int64_t{0}, ur),
        def_m,
        vb_m,
        w_m,
        tq,
        int64_t{1},
        bad0
      )
    );
    const auto pr = xa_air_r2u64_ex_prune_ks(
      al_map_keys(w_m),
      bad,
      dm_m,
      def_m,
      in_m,
      valtbl,
      hc_m,
      w_m,
      AlMap{},
      nullptr
    );
    if (!al_truthy(al_tail(pr))) {
      return al_list(w_m, al_nth(int64_t{0}, ur), al_nth(int64_t{1}, ur));
    } else {
      return xa_air_r2u64_ex_fixpoint(
        blocks,
        nb,
        blkidx,
        in_m,
        dm_m,
        def_m,
        vb_m,
        valtbl,
        hc_m,
        tq,
        al_head(pr),
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// Allocates fresh raw `i64` twin names for every `v` in `ks`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_alloc_raw(auto ks, auto valtbl, int64_t tid, auto rmap) {
  if (al_is_null(ks)) {
    return al_cons(rmap, tid);
  } else {
    const auto fr = xa_air_opt_fresh_var("_ex64_", tid, valtbl);
    return xa_air_r2u64_ex_alloc_raw(
      al_tail(ks),
      valtbl,
      al_tail(fr),
      al_put(rmap, al_head(ks), al_head(fr))
    );
  }
}

/// Resolves a `val` operand `opnd` to an exact raw `i64` operand via `rmap`/`hc-m` or `val.bits + sar 3`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_raw_op(auto opnd, auto rmap, auto hc_m, auto valtbl, int64_t tid, auto prep) {
  const auto vn = al_if(al_eq(xa_air_v_op_tag(opnd), al_sym("var")), [&]() { return xa_air_v_op_arg1(opnd); }, [&]() { return nullptr; });
  if ((!al_is_null(vn)) && al_has(rmap, vn)) {
    return al_list(al_list(al_sym("var"), al_get(rmap, vn)), prep, tid);
  } else if ((!al_is_null(vn)) && al_has(hc_m, vn)) {
    return al_list(al_list(al_sym("imm-i"), al_get(hc_m, vn)), prep, tid);
  } else {
    const auto f1 = xa_air_opt_fresh_var("_exb_", tid, valtbl);
    const auto f2 = xa_air_opt_fresh_var("_exr_", al_tail(f1), valtbl);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(al_head(f1), "i64")),
      "l.val.bits",
      al_list(opnd),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(al_head(f2), "i64")),
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(f1)), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_list(al_sym("var"), al_head(f2)),
      al_cons(i2, al_cons(i1, prep)),
      al_tail(f2)
    );
  }
}

/// Rewrites block params and terminator edge args for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_ps(auto ps, auto rmap, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    return xa_air_r2u64_ex_rw_ps(
      al_tail(ps),
      rmap,
      al_cons(al_if(al_has(rmap, pn), [&]() { return al_list(al_get(rmap, pn), "i64", nullptr); }, [&]() { return p; }), acc)
    );
  }
}

/// Rewrites edge arg list `targs` targeting `rmap` block params.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_eargs(auto targs, auto bps, auto rmap, auto hc_m, auto valtbl, int64_t tid, auto prep, auto acc) {
  if (al_is_null(targs)) {
    return al_list(al_reverse(acc), prep, tid);
  } else {
    const auto a = al_head(targs);
    const auto pn = al_if(al_is_pair(bps), [&]() { return xa_air_v_param_name(al_head(bps)); }, [&]() { return nullptr; });
    if ((!al_is_null(pn)) && al_has(rmap, pn)) {
      const auto rr = xa_air_r2u64_ex_raw_op(a, rmap, hc_m, valtbl, tid, prep);
      return xa_air_r2u64_ex_rw_eargs(
        al_tail(targs),
        al_tail(bps),
        rmap,
        hc_m,
        valtbl,
        al_nth(int64_t{2}, rr),
        al_nth(int64_t{1}, rr),
        al_cons(al_nth(int64_t{0}, rr), acc)
      );
    } else {
      return xa_air_r2u64_ex_rw_eargs(
        al_tail(targs),
        al_if(al_is_pair(bps), [&]() { return al_tail(bps); }, [&]() { return nullptr; }),
        rmap,
        hc_m,
        valtbl,
        tid,
        prep,
        al_cons(a, acc)
      );
    }
  }
}

/// Rewrites one `blk-ref` operand targeting `rmap` block params.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_bref(auto op, auto blkidx, std::vector<AlVal> blocks, auto rmap, auto hc_m, auto valtbl, int64_t tid, auto prep) {
  const auto tb = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
  const auto bps = al_if(al_is_null(tb), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(blocks, tb)); });
  const auto er = xa_air_r2u64_ex_rw_eargs(
    xa_air_v_op_arg2(op),
    bps,
    rmap,
    hc_m,
    valtbl,
    tid,
    prep,
    nullptr
  );
  return al_list(
    al_list(al_sym("blk-ref"), xa_air_v_op_arg1(op), al_nth(int64_t{0}, er)),
    al_nth(int64_t{1}, er),
    al_nth(int64_t{2}, er)
  );
}

/// Rewrites terminator operands targeting `rmap` block params.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_tops(auto ops, auto blkidx, std::vector<AlVal> blocks, auto rmap, auto hc_m, auto valtbl, int64_t tid, auto prep, auto acc) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), prep, tid);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto er = xa_air_r2u64_ex_rw_bref(op, blkidx, blocks, rmap, hc_m, valtbl, tid, prep);
      return xa_air_r2u64_ex_rw_tops(
        al_tail(ops),
        blkidx,
        blocks,
        rmap,
        hc_m,
        valtbl,
        al_nth(int64_t{2}, er),
        al_nth(int64_t{1}, er),
        al_cons(al_nth(int64_t{0}, er), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
      const auto er = xa_air_r2u64_ex_rw_bref(
        al_nth(int64_t{2}, op),
        blkidx,
        blocks,
        rmap,
        hc_m,
        valtbl,
        tid,
        prep
      );
      return xa_air_r2u64_ex_rw_tops(
        al_tail(ops),
        blkidx,
        blocks,
        rmap,
        hc_m,
        valtbl,
        al_nth(int64_t{2}, er),
        al_nth(int64_t{1}, er),
        al_cons(al_list(al_sym("sw-arm"), al_nth(int64_t{1}, op), al_nth(int64_t{0}, er)), acc)
      );
    } else {
      return xa_air_r2u64_ex_rw_tops(
        al_tail(ops),
        blkidx,
        blocks,
        rmap,
        hc_m,
        valtbl,
        tid,
        prep,
        al_cons(op, acc)
      );
    }
  }
}

/// Boxes any `rmap` arg in a cold `call.rt` arg list via `(call.rt rt_i64_to_val raw)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_box_args(auto as, auto rmap, auto valtbl, int64_t tid, auto prep, auto acc) {
  if (al_is_null(as)) {
    return al_list(al_reverse(acc), prep, tid);
  } else {
    const auto a = al_head(as);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(rmap, xa_air_v_op_arg1(a))) {
      const auto fr = xa_air_opt_fresh_var("_exbx_", tid, valtbl);
      const auto bi = xa_air_mk_inst(
        al_list(al_list(al_head(fr), "val")),
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), "rt_i64_to_val"),
          al_list(al_sym("var"), al_get(rmap, xa_air_v_op_arg1(a)))
        ),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2u64_ex_box_args(
        al_tail(as),
        rmap,
        valtbl,
        al_tail(fr),
        al_cons(bi, prep),
        al_cons(al_list(al_sym("var"), al_head(fr)), acc)
      );
    } else {
      return xa_air_r2u64_ex_box_args(al_tail(as), rmap, valtbl, tid, prep, al_cons(a, acc));
    }
  }
}

/// Rewrites one block's instructions for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto rmap, auto hc_m, auto valtbl, auto fold_eq, auto sar_sub, auto gc_or, auto gc_cmp, auto cold_v, int64_t tid, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), tid);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_truthy(one) && al_equal(op, "l.select") && al_has(rmap, d0)) {
      const auto r1 = xa_air_r2u64_ex_raw_op(al_nth(int64_t{1}, as), rmap, hc_m, valtbl, tid, acc);
      const auto r2 = xa_air_r2u64_ex_raw_op(
        al_nth(int64_t{2}, as),
        rmap,
        hc_m,
        valtbl,
        al_nth(int64_t{2}, r1),
        al_nth(int64_t{1}, r1)
      );
      const auto ni = xa_air_mk_inst(
        al_list(al_list(al_get(rmap, d0), "i64")),
        "l.select",
        al_list(al_nth(int64_t{0}, as), al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        al_nth(int64_t{2}, r2),
        al_cons(ni, al_nth(int64_t{1}, r2))
      );
    } else if (al_truthy(one) && al_has(fold_eq, d0)) {
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        tid,
        al_cons(xa_air_mk_inst(
          ds,
          "l.eq",
          al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), acc)
      );
    } else if (al_truthy(one) && (al_has(sar_sub, d0) || al_has(gc_or, d0))) {
      const auto tvar = al_if(al_has(sar_sub, d0), [&]() { return al_get(sar_sub, d0); }, [&]() { return al_get(gc_or, d0); });
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        tid,
        al_cons(xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("var"), tvar), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), acc)
      );
    } else if (al_truthy(one) && al_has(gc_cmp, d0)) {
      const auto ci = al_get(gc_cmp, d0);
      const auto a0 = al_nth(int64_t{1}, ci);
      const auto a1 = al_nth(int64_t{2}, ci);
      const auto r1 = [&]() -> AlVal {
        if (al_eq(al_head(a0), al_sym("raw"))) {
          return al_list(al_tail(a0), acc, tid);
        } else {
          const auto fr = xa_air_opt_fresh_var("_excr_", tid, valtbl);
          return al_list(
            al_list(al_sym("var"), al_head(fr)),
            al_cons(xa_air_mk_inst(
              al_list(al_list(al_head(fr), "i64")),
              "l.sar",
              al_list(al_tail(a0), al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ), acc),
            al_tail(fr)
          );
        }
      }();
      const auto r2 = [&]() -> AlVal {
        if (al_eq(al_head(a1), al_sym("raw"))) {
          return al_list(al_tail(a1), al_nth(int64_t{1}, r1), al_nth(int64_t{2}, r1));
        } else {
          const auto fr = xa_air_opt_fresh_var("_excr_", al_nth(int64_t{2}, r1), valtbl);
          return al_list(
            al_list(al_sym("var"), al_head(fr)),
            al_cons(xa_air_mk_inst(
              al_list(al_list(al_head(fr), "i64")),
              "l.sar",
              al_list(al_tail(a1), al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ), al_nth(int64_t{1}, r1)),
            al_tail(fr)
          );
        }
      }();
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        al_nth(int64_t{2}, r2),
        al_cons(xa_air_mk_inst(
          ds,
          al_nth(int64_t{0}, ci),
          al_list(al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), al_nth(int64_t{1}, r2))
      );
    } else if (al_truthy(one) && (!al_is_null(cold_v)) && al_equal(d0, al_head(cold_v))) {
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        tid,
        al_cons(xa_air_mk_inst(
          al_list(al_list(al_tail(cold_v), "i64")),
          "call.rt",
          al_list(al_list(al_sym("imm-sym"), "rt_val_to_raw_i64"), al_list(al_sym("var"), d0)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), al_cons(ins, acc))
      );
    } else if (al_equal(op, "call.rt")) {
      const auto br = xa_air_r2u64_ex_box_args(as, rmap, valtbl, tid, acc, nullptr);
      const auto ni = [&]() -> AlVal {
        if (al_eq(al_nth(int64_t{1}, br), acc)) {
          return ins;
        } else {
          return xa_air_mk_inst(
            ds,
            op,
            al_nth(int64_t{0}, br),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        }
      }();
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        al_nth(int64_t{2}, br),
        al_cons(ni, al_nth(int64_t{1}, br))
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(rmap, xa_air_v_op_arg1(al_head(as)))) {
      const auto f1 = xa_air_opt_fresh_var("_exnf_", tid, valtbl);
      const auto f2 = xa_air_opt_fresh_var("_exnc_", al_tail(f1), valtbl);
      const auto rv = al_list(al_sym("var"), al_get(rmap, xa_air_v_op_arg1(al_head(as))));
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_head(f1), "i64")),
        "l.add",
        al_list(rv, al_list(al_sym("imm-i"), int64_t{1152921504606846976LL})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        al_list(al_list(al_head(f2), "b1")),
        "l.ugt",
        al_list(
          al_list(al_sym("var"), al_head(f1)),
          al_list(al_sym("imm-i"), int64_t{2305843009213693951LL})
        ),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i3 = xa_air_mk_inst(
        ds,
        "l.zext",
        al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(f2))),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        al_tail(f2),
        al_cons(i3, al_cons(i2, al_cons(i1, acc)))
      );
    } else {
      return xa_air_r2u64_ex_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rmap,
        hc_m,
        valtbl,
        fold_eq,
        sar_sub,
        gc_or,
        gc_cmp,
        cold_v,
        tid,
        al_cons(ins, acc)
      );
    }
  }
}

/// Prepares generic-compare, `iset`, and diamond rewrite maps for Sub-Pass 2.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_prep_gc(auto ks, auto gc_m, auto rmap, auto valtbl, auto hc_m, auto fold_eq, auto gc_or, auto gc_cmp) {
  if (al_is_null(ks)) {
    return al_list(fold_eq, gc_or, gc_cmp);
  } else {
    const auto gc = al_get(gc_m, al_head(ks));
    const auto eqv = al_nth(int64_t{0}, gc);
    const auto orv = al_nth(int64_t{1}, gc);
    const auto wa = al_nth(int64_t{2}, gc);
    const auto wb = al_nth(int64_t{3}, gc);
    const auto va = al_nth(int64_t{4}, gc);
    const auto vb = al_nth(int64_t{5}, gc);
    const auto cdst = al_nth(int64_t{6}, gc);
    const auto cop = al_nth(int64_t{7}, gc);
    const auto sw = al_nth(int64_t{8}, gc);
    if (al_is_null(wb)) {
      const auto ra = al_cons(al_sym("raw"), al_list(al_sym("var"), al_get(rmap, va)));
      const auto rc = al_cons(al_sym("raw"), vb);
      return xa_air_r2u64_ex_prep_gc(
        al_tail(ks),
        gc_m,
        rmap,
        valtbl,
        hc_m,
        al_put(fold_eq, eqv, true),
        gc_or,
        al_put(gc_cmp, cdst, al_if(al_truthy(sw), [&]() { return al_list(cop, rc, ra); }, [&]() { return al_list(cop, ra, rc); }))
      );
    } else {
      const auto in0 = al_has(rmap, va);
      const auto in1 = al_has(rmap, vb);
      const auto f0 = al_or(
        in0,
        [&]() -> AlVal {
          return xa_air_r2u64_val_fix_p(al_list(al_sym("var"), va), valtbl, hc_m);
        }
      );
      const auto f1 = al_or(
        in1,
        [&]() -> AlVal {
          return xa_air_r2u64_val_fix_p(al_list(al_sym("var"), vb), valtbl, hc_m);
        }
      );
      const auto op0 = [&]() -> AlVal {
        if (al_truthy(in0)) {
          return al_cons(al_sym("raw"), al_list(al_sym("var"), al_get(rmap, va)));
        } else if (al_has(hc_m, va)) {
          return al_cons(al_sym("raw"), al_list(al_sym("imm-i"), al_get(hc_m, va)));
        } else {
          return al_cons(al_sym("sar"), al_list(al_sym("var"), wa));
        }
      }();
      const auto op1 = [&]() -> AlVal {
        if (al_truthy(in1)) {
          return al_cons(al_sym("raw"), al_list(al_sym("var"), al_get(rmap, vb)));
        } else if (al_has(hc_m, vb)) {
          return al_cons(al_sym("raw"), al_list(al_sym("imm-i"), al_get(hc_m, vb)));
        } else {
          return al_cons(al_sym("sar"), al_list(al_sym("var"), wb));
        }
      }();
      return xa_air_r2u64_ex_prep_gc(
        al_tail(ks),
        gc_m,
        rmap,
        valtbl,
        hc_m,
        al_if((al_truthy(f0) && al_truthy(f1)), [&]() { return al_put(fold_eq, eqv, true); }, [&]() { return fold_eq; }),
        [&]() -> AlVal {
          if (al_truthy(f0) && al_truthy(f1)) {
            return gc_or;
          } else if (al_truthy(in0)) {
            return al_put(gc_or, orv, wb);
          } else if (al_truthy(in1)) {
            return al_put(gc_or, orv, wa);
          } else {
            return gc_or;
          }
        }(),
        al_put(gc_cmp, cdst, al_list(cop, op0, op1))
      );
    }
  }
}

/// Populates `fold-eq` and `sar-sub` from verified `iset` entries.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_prep_iset(auto ks, auto is_m, auto vb_m, auto rmap, auto fold_eq, auto sar_sub) {
  if (al_is_null(ks)) {
    return al_cons(fold_eq, sar_sub);
  } else {
    const auto im = al_get(is_m, al_head(ks));
    const auto w = al_nth(int64_t{5}, im);
    return xa_air_r2u64_ex_prep_iset(
      al_tail(ks),
      is_m,
      vb_m,
      rmap,
      al_put(fold_eq, al_nth(int64_t{0}, im), true),
      al_put(sar_sub, al_nth(int64_t{1}, im), al_get(rmap, al_get(vb_m, w)))
    );
  }
}

/// Populates `ld-jmp` and `cold-unbox` maps for diamonds in `rmap`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_prep_dms(auto ks, auto dm_m, std::vector<AlVal> blocks, auto rmap, auto in_m, auto valtbl, int64_t tid, auto ld_jmp, auto cold_un) {
  if (al_is_null(ks)) {
    return al_list(ld_jmp, cold_un, tid);
  } else {
    const auto pnm = al_head(ks);
    if (!(al_has(rmap, pnm))) {
      return xa_air_r2u64_ex_prep_dms(
        al_tail(ks),
        dm_m,
        blocks,
        rmap,
        in_m,
        valtbl,
        tid,
        ld_jmp,
        cold_un
      );
    } else {
      const auto dm = al_get(dm_m, pnm);
      const auto b = al_nth(int64_t{0}, dm);
      const auto cb = al_nth(int64_t{2}, dm);
      const auto jb = al_nth(int64_t{3}, dm);
      const auto slot = al_nth(int64_t{4}, dm);
      const auto jnm = al_str(xa_air_blk_name(al_vec_ref(blocks, jb)));
      const auto lj1 = al_put(ld_jmp, b, al_list(
        jnm,
        xa_air_r2u64_set_slot(
          al_nth(int64_t{10}, dm),
          slot,
          al_list(al_sym("var"), al_nth(int64_t{5}, dm)),
          int64_t{0},
          nullptr
        ),
        al_nth(int64_t{5}, dm)
      ));
      const auto ces = al_get(in_m, cb);
      if (al_is_pair(ces) && al_is_pair(al_tail(ces))) {
        const auto fr = xa_air_opt_fresh_var("_exu_", tid, valtbl);
        return xa_air_r2u64_ex_prep_dms(
          al_tail(ks),
          dm_m,
          blocks,
          rmap,
          in_m,
          valtbl,
          al_tail(fr),
          lj1,
          al_put(cold_un, cb, al_list(
            al_nth(int64_t{9}, dm),
            al_head(fr),
            jnm,
            xa_air_r2u64_set_slot(
              al_nth(int64_t{11}, dm),
              slot,
              al_list(al_sym("var"), al_head(fr)),
              int64_t{0},
              nullptr
            )
          ))
        );
      } else {
        return xa_air_r2u64_ex_prep_dms(
          al_tail(ks),
          dm_m,
          blocks,
          rmap,
          in_m,
          valtbl,
          tid,
          lj1,
          cold_un
        );
      }
    }
  }
}

/// Populates `cold-un` entries for surviving single-cold-pred `rt_b_i64_vec_ref` join params in `cr-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_prep_crs(auto ks, auto cr_m, std::vector<AlVal> blocks, auto rmap, auto valtbl, int64_t tid, auto cold_un) {
  if (al_is_null(ks)) {
    return al_cons(cold_un, tid);
  } else {
    const auto pnm = al_head(ks);
    if (!(al_has(rmap, pnm))) {
      return xa_air_r2u64_ex_prep_crs(al_tail(ks), cr_m, blocks, rmap, valtbl, tid, cold_un);
    } else {
      const auto cr = al_get(cr_m, pnm);
      const auto fr = xa_air_opt_fresh_var("_exu_", tid, valtbl);
      const auto jnm = al_str(xa_air_blk_name(al_vec_ref(blocks, al_nth(int64_t{4}, cr))));
      return xa_air_r2u64_ex_prep_crs(
        al_tail(ks),
        cr_m,
        blocks,
        rmap,
        valtbl,
        al_tail(fr),
        al_put(cold_un, al_nth(int64_t{0}, cr), al_list(
          al_nth(int64_t{1}, cr),
          al_head(fr),
          jnm,
          xa_air_r2u64_set_slot(
            al_nth(int64_t{3}, cr),
            al_nth(int64_t{2}, cr),
            al_list(al_sym("var"), al_head(fr)),
            int64_t{0},
            nullptr
          )
        ))
      );
    }
  }
}

/// Rewrites all blocks for Sub-Pass 2 (`xa-air-r2u64-exact-unbox-fn`).
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto rmap, auto rmx, auto hc_m, auto valtbl, auto jf, auto sar_sub, auto gc_or, auto gc_cmp, auto ld_jmp, auto cold_un, int64_t tid, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nps = xa_air_r2u64_ex_rw_ps(xa_air_blk_params(blk), rmap, nullptr);
    const auto cu = al_get(cold_un, b);
    const auto lj = al_get(ld_jmp, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ir = xa_air_r2u64_ex_rw_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      rmap,
      hc_m,
      valtbl,
      AlMap{},
      sar_sub,
      gc_or,
      gc_cmp,
      al_if(al_is_null(cu), [&]() { return nullptr; }, [&]() { return al_cons(al_nth(int64_t{0}, cu), al_nth(int64_t{1}, cu)); }),
      tid,
      nullptr
    );
    const auto tm0 = [&]() -> AlVal {
      if (!al_is_null(lj)) {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{0}, lj), al_nth(int64_t{1}, lj))),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else if (!al_is_null(cu)) {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{2}, cu), al_nth(int64_t{3}, cu))),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else if (al_has(jf, b)) {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_get(jf, b), nullptr)),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    const auto tr = [&]() -> AlVal {
      if (al_is_null(tm0)) {
        return nullptr;
      } else {
        return xa_air_r2u64_ex_rw_tops(
          xa_air_term_args(tm0),
          blkidx,
          blocks,
          rmx,
          hc_m,
          valtbl,
          al_tail(ir),
          nullptr,
          nullptr
        );
      }
    }();
    const auto iv1 = [&]() -> AlVal {
      if (al_is_null(tr) || al_is_null(al_nth(int64_t{1}, tr))) {
        return al_head(ir);
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(al_head(ir), int64_t{0}, al_len(al_head(ir)), nullptr)),
            al_reverse(al_nth(int64_t{1}, tr))
          )
        );
      }
    }();
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm0)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm0),
          al_nth(int64_t{0}, tr),
          xa_air_term_src(tm0),
          xa_air_term_attrs(tm0)
        );
      }
    }();
    return xa_air_r2u64_ex_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      rmap,
      rmx,
      hc_m,
      valtbl,
      jf,
      sar_sub,
      gc_or,
      gc_cmp,
      ld_jmp,
      cold_un,
      al_if(al_is_null(tr), [&]() { return al_tail(ir); }, [&]() { return al_nth(int64_t{2}, tr); }),
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

/// Adds identity `rmap` entries for the already-raw slot args of `ld-jmp` (field 2) / `cold-un` (field 1) rewrites.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_raw_ids(auto ks, auto m, int64_t fi, auto rmap) {
  if (al_is_null(ks)) {
    return rmap;
  } else {
    const auto rn = al_nth(fi, al_get(m, al_head(ks)));
    return xa_air_r2u64_ex_raw_ids(al_tail(ks), m, fi, al_put(rmap, rn, rn));
  }
}

/// Seeds `w-m` with keys `ks` mapped to tag `tg`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_seed_dms(auto ks, auto tg, auto w_m) {
  if (al_is_null(ks)) {
    return w_m;
  } else {
    return xa_air_r2u64_ex_seed_dms(al_tail(ks), tg, al_put(w_m, al_head(ks), tg));
  }
}

/// Fixed-point growth loop for Exact-64-bit web `w-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ex_grow_fp(std::vector<AlVal> blocks, int64_t nb, auto in_m, auto inst_tgts, auto fact_m, auto valtbl, auto hc_m, auto w_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return w_m;
  } else {
    const auto r = xa_air_r2u64_ex_grow_blks(
      blocks,
      int64_t{0},
      nb,
      in_m,
      inst_tgts,
      fact_m,
      valtbl,
      hc_m,
      w_m,
      nullptr
    );
    if (!al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_air_r2u64_ex_grow_fp(
        blocks,
        nb,
        in_m,
        inst_tgts,
        fact_m,
        valtbl,
        hc_m,
        al_head(r),
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// Sub-pass 2: full-64-bit exact raw-i64 unboxing of `i64-vec-ref` -> `l.select`/phi -> `i64-vec-set` & generic `<`/`=`.
// local
[[nodiscard]] AlVal xa_air_r2u64_exact_unbox_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{4}) || (!al_truthy(xa_air_r2u64_can_rt_call_p(fn)))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto fact_m = xa_air_uiv_fact_refs(
      fn,
      blocks,
      int64_t{0},
      nb,
      xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
    );
    const auto in_m = xa_air_r2u64_in_edges(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto dm0 = xa_air_r2u64_find_dms(blocks, int64_t{0}, nb, blkidx, inst_tgts, fact_m, in_m, AlMap{});
    if (al_len(dm0) == int64_t{0}) {
      return fn;
    } else {
      const auto cr0 = xa_air_r2u64_ex_cold_refs(blocks, int64_t{0}, nb, in_m, inst_tgts, fact_m, dm0, AlMap{});
      const auto sc = xa_air_r2u64_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{});
      const auto def0 = al_nth(int64_t{0}, sc);
      const auto hc_m = al_nth(int64_t{1}, sc);
      const auto vb_m = al_nth(int64_t{2}, sc);
      const auto w0 = xa_air_r2u64_ex_seed_dms(
        al_map_keys(cr0),
        al_sym("cr"),
        xa_air_r2u64_ex_seed_dms(al_map_keys(dm0), al_sym("dm"), AlMap{})
      );
      const auto wg = xa_air_r2u64_ex_grow_fp(
        blocks,
        nb,
        in_m,
        inst_tgts,
        fact_m,
        valtbl,
        hc_m,
        w0,
        int64_t{8}
      );
      const auto fp = xa_air_r2u64_ex_fixpoint(
        blocks,
        nb,
        blkidx,
        in_m,
        dm0,
        def0,
        vb_m,
        valtbl,
        hc_m,
        xa_air_r2u64_tq_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}),
        wg,
        int64_t{8}
      );
      const auto wf = al_nth(int64_t{0}, fp);
      if (al_len(wf) == int64_t{0}) {
        return fn;
      } else {
        const auto rm_r = xa_air_r2u64_ex_alloc_raw(al_map_keys(wf), valtbl, int64_t{0}, AlMap{});
        const auto rmap = al_head(rm_r);
        const auto tid0 = al_tail(rm_r);
        const auto ir = xa_air_r2u64_ex_prep_iset(
          al_map_keys(al_nth(int64_t{2}, fp)),
          al_nth(int64_t{2}, fp),
          vb_m,
          rmap,
          AlMap{},
          AlMap{}
        );
        const auto gr = xa_air_r2u64_ex_prep_gc(
          al_map_keys(al_nth(int64_t{1}, fp)),
          al_nth(int64_t{1}, fp),
          rmap,
          valtbl,
          hc_m,
          al_head(ir),
          AlMap{},
          AlMap{}
        );
        const auto dr = xa_air_r2u64_ex_prep_dms(
          al_map_keys(dm0),
          dm0,
          blocks,
          rmap,
          in_m,
          valtbl,
          tid0,
          AlMap{},
          AlMap{}
        );
        const auto cu = xa_air_r2u64_ex_prep_crs(
          al_map_keys(cr0),
          cr0,
          blocks,
          rmap,
          valtbl,
          al_nth(int64_t{2}, dr),
          al_nth(int64_t{1}, dr)
        );
        const auto rmx = xa_air_r2u64_ex_raw_ids(
          al_map_keys(al_head(cu)),
          al_head(cu),
          int64_t{1},
          xa_air_r2u64_ex_raw_ids(
            al_map_keys(al_nth(int64_t{0}, dr)),
            al_nth(int64_t{0}, dr),
            int64_t{2},
            rmap
          )
        );
        const auto eqb = xa_air_r2u64_eqb(
          al_map_keys(al_nth(int64_t{1}, fp)),
          al_nth(int64_t{1}, fp),
          int64_t{0},
          blocks,
          blkidx,
          def0,
          vb_m,
          hc_m,
          AlMap{}
        );
        const auto gp = xa_air_r2u64_gplan(
          al_map_keys(al_nth(int64_t{1}, fp)),
          al_nth(int64_t{1}, fp),
          eqb,
          rmap,
          valtbl,
          hc_m,
          def0,
          xa_air_r2u64_ucnt_blks(blocks, int64_t{0}, nb, int64_t{0}, AlMap{}),
          xa_air_r2u64_gvc(
            al_map_keys(al_nth(int64_t{1}, fp)),
            al_nth(int64_t{1}, fp),
            eqb,
            AlMap{}
          ),
          xa_air_r2u64_eqb(
            al_map_keys(al_nth(int64_t{2}, fp)),
            al_nth(int64_t{2}, fp),
            int64_t{1},
            blocks,
            blkidx,
            def0,
            vb_m,
            hc_m,
            AlMap{}
          ),
          AlMap{}
        );
        const auto nblks = xa_air_r2u64_ex_rw_blks(
          blocks,
          int64_t{0},
          nb,
          blkidx,
          rmap,
          rmx,
          hc_m,
          valtbl,
          al_head(gp),
          al_tail(ir),
          al_tail(gp),
          al_nth(int64_t{2}, gr),
          al_nth(int64_t{0}, dr),
          al_head(cu),
          al_tail(cu),
          nullptr
        );
        return xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks)));
      }
    }
  }
}

/// True when edge `p -> b` dominates `b` (`idom[b] == p`, single arm of `p` enters `b`, all other preds are back-edges).
// local
[[nodiscard]] AlVal xa_air_r2u64_edge_dom_p(int64_t p, int64_t b, std::vector<AlVal> blocks, [[maybe_unused]] auto blkidx, auto in_m, auto idom, int64_t nb) {
  if (!(al_equal(al_get(idom, b), p))) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, p));
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto b1 = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))))));
    return al_and(
      b1,
      [&]() -> AlVal {
        return xa_air_r2u64_other_preds_dom(al_get(in_m, b), p, b, idom, nb);
      }
    );
  }
}

/// True when every incoming edge `(q . _)` with `q != p` is dominated by `b`.
// local
[[nodiscard]] AlVal xa_air_r2u64_other_preds_dom(auto es, int64_t p, int64_t b, auto idom, int64_t nb) {
  if (al_is_null(es)) {
    return true;
  } else if (al_head(al_head(es)) == p) {
    return xa_air_r2u64_other_preds_dom(al_tail(es), p, b, idom, nb);
  } else if (al_truthy(xa_air_r1_dom_p(b, al_head(al_head(es)), idom, nb))) {
    return xa_air_r2u64_other_preds_dom(al_tail(es), p, b, idom, nb);
  } else {
    return nullptr;
  }
}

/// True when `op` is one of the six signed/equality AIR-L integer comparisons.
// local
[[nodiscard]] AlVal xa_air_r2u64_scmp_p(auto op) {
  return (al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"));
}

/// Resolves an operand `opnd` to its proven `fit61` raw `i64` form via `raw-m` or multiple-of-8 `imm-i`.
// local
[[nodiscard]] AlVal xa_air_r2u64_res_raw(auto opnd, auto raw_m) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("var"))) {
    return al_get(raw_m, xa_air_v_op_arg1(opnd));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto c = xa_air_v_op_arg1(opnd);
    if (al_is_int(c) &&
      (!al_is_f64(c)) &&
      (al_mod(c, int64_t{8}) == int64_t{0}) &&
      al_truthy(xa_air_l_fixnum_fits(al_div(c, int64_t{8})))) {
      return al_list(al_sym("imm-i"), al_div(c, int64_t{8}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Builds a canonical key for `(l.select c ra rb)` GVN in `sel-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_sel_key(auto co, auto ra, auto rb) {
  const auto k0 = xa_air_r2ss_op_key(co);
  const auto k1 = xa_air_r2ss_op_key(ra);
  const auto k2 = xa_air_r2ss_op_key(rb);
  if (al_is_null(k0) || al_is_null(k1) || al_is_null(k2)) {
    return nullptr;
  } else {
    return al_cat(k0, al_cat("|", al_cat(k1, al_cat("|", k2))));
  }
}

/// Prescans one block's instructions for `fit61-m`, `has-cand`, `vb-u`, `def-m`, and hot non-eliminable uses `kt-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_pre_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto valtbl, auto hot_p, auto fit61_m, auto vb_m, auto s3_m, auto vb_u, auto def_m, auto kt_m, auto cand) {
  if (i >= n) {
    return al_list(fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto na = xa_list_len(as);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dm1 = al_if(al_truthy(one), [&]() { return al_put(def_m, d0, ins); }, [&]() { return def_m; });
    const auto kt1 = [&]() -> AlVal {
      if ((!al_truthy(hot_p)) ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.select") ||
        al_truthy(xa_air_r2u64_scmp_p(op)) ||
        (al_equal(op, "l.sar") &&
          (na == int64_t{2}) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3}))) ||
        (al_equal(op, "l.and") &&
          (na == int64_t{2}) &&
          (al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{7})) ||
            al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{7}))))) {
        return kt_m;
      } else {
        return xa_air_r2u64_mark_ops(as, kt_m);
      }
    }();
    const auto vm1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        return al_put(vb_m, d0, xa_air_v_op_arg1(al_head(as)));
      } else {
        return vb_m;
      }
    }();
    const auto s31 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "l.sar") &&
        (na == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
        al_has(vm1, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
        return al_put(s3_m, d0, al_get(vm1, xa_air_v_op_arg1(al_nth(int64_t{0}, as))));
      } else {
        return s3_m;
      }
    }();
    const auto vu1 = [&]() -> AlVal {
      if (((al_equal(op, "l.storex") && (na >= int64_t{5})) ||
          (al_equal(op, "l.store") && (na == int64_t{4}))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_truthy([&]() -> AlVal {
          const auto vo = al_nth(al_fx_sub(na, int64_t{1}), as);
          return (al_eq(xa_air_v_op_tag(vo), al_sym("var")) && al_has(s31, xa_air_v_op_arg1(vo)));
        }())) {
        return al_put(vb_u, al_get(s31, xa_air_v_op_arg1(al_nth(al_fx_sub(na, int64_t{1}), as))), true);
      } else {
        return vb_u;
      }
    }();
    const auto is_ext = al_and(
      one,
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"),
          [&]() -> AlVal {
            return al_and(
              (al_equal(op, "l.sext") || al_equal(op, "l.zext")),
              [&]() -> AlVal {
                return al_and(
                  (na == int64_t{2}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl));
                      return ((w >= int64_t{8}) && (w <= int64_t{32}));
                    }();
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto is_f61 = al_or(
      is_ext,
      [&]() -> AlVal {
        return al_and(
          one,
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_equal(op, "l.sar") &&
                    (na == int64_t{2}) &&
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
                    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
                    return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{3}) && (k <= int64_t{63}));
                  } else if (al_equal(op, "l.shr") &&
                    (na == int64_t{2}) &&
                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
                    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
                    return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{4}) && (k <= int64_t{63}));
                  } else if (al_equal(op, "l.and") && (na == int64_t{2})) {
                    const auto k = [&]() -> AlVal {
                      if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
                        return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
                      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i"))) {
                        return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
                      } else {
                        return nullptr;
                      }
                    }();
                    return (al_is_int(k) &&
                      (!al_is_f64(k)) &&
                      (k >= int64_t{0}) &&
                      (k <= int64_t{1152921504606846975LL}));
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
    const auto f1 = al_if(al_truthy(is_f61), [&]() { return al_put(fit61_m, d0, al_if(al_truthy(is_ext), [&]() { return al_sym("ext"); }, [&]() { return true; })); }, [&]() { return fit61_m; });
    const auto c1 = al_or(
      cand,
      [&]() -> AlVal {
        return al_or(
          (!al_is_null(xa_air_r2u64_match_mul8(ins))),
          [&]() -> AlVal {
            return al_and(
              one,
              [&]() -> AlVal {
                return (al_equal(op, "l.shl") &&
                  (na == int64_t{2}) &&
                  al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
                  al_eq(al_get(f1, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), al_sym("ext")));
              }
            );
          }
        );
      }
    );
    return xa_air_r2u64_f61_pre_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      hot_p,
      f1,
      vm1,
      s31,
      vu1,
      dm1,
      kt1,
      c1
    );
  }
}

/// Prescans all blocks for Sub-Pass 3 (`fit61-m`, `vb-u`, `def-m`, `mul8-e`, `fix-e`, `cand`, `has-lh`, `kt-m`).
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_prescan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto fit61_m, auto vb_m, auto s3_m, auto vb_u, auto def_m, auto kt_m, auto m8_e, auto fx_e, auto cand, auto has_lh) {
  if (b >= nb) {
    return al_list(fit61_m, vb_u, def_m, m8_e, fx_e, cand, has_lh, kt_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto ni = al_len(iv);
    const auto bat = xa_air_blk_attrs(blk);
    const auto hot_p = (!(al_truthy(xa_air_v_has_attr_p(bat, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(bat, "pwf-cold"))));
    const auto r = xa_air_r2u64_f61_pre_is(
      iv,
      int64_t{0},
      ni,
      valtbl,
      hot_p,
      fit61_m,
      vb_m,
      s3_m,
      vb_u,
      def_m,
      kt_m,
      cand
    );
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto br_ok = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")));
    const auto cv = al_if(al_truthy(br_ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, tas)); }, [&]() { return nullptr; });
    const auto tb = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto fb = al_if(al_truthy(br_ok), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    const auto m8 = [&]() -> AlVal {
      if (al_truthy(br_ok) &&
        (!al_is_null(fb)) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, tas)))) {
        return xa_air_r2u64_find_mul8(iv, int64_t{0}, ni, cv);
      } else {
        return nullptr;
      }
    }();
    const auto m8e1 = al_if((!al_is_null(m8)), [&]() { return al_put(m8_e, b, al_list(al_nth(int64_t{0}, m8), al_nth(int64_t{2}, m8), fb)); }, [&]() { return m8_e; });
    const auto fxe1 = [&]() -> AlVal {
      if (al_truthy(br_ok) && (!al_is_null(tb))) {
        const auto vs = xa_air_r2u64_match_fixchk(cv, al_nth(int64_t{4}, r));
        if (al_is_null(vs)) {
          return fx_e;
        } else {
          return al_put(fx_e, b, al_cons(tb, vs));
        }
      } else {
        return fx_e;
      }
    }();
    const auto hl1 = al_or(has_lh, [&]() -> AlVal { return xa_air_v_has_attr_p(bat, "loop-header"); });
    return xa_air_r2u64_f61_prescan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      valtbl,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r),
      m8e1,
      fxe1,
      al_nth(int64_t{6}, r),
      hl1
    );
  }
}

/// Matches `cv = (l.eq (l.and x 7) 0)` where `x` is `(l.val.bits v)` or `(l.or (l.val.bits v0) (l.val.bits v1))`.
/// Returns list of `(v . bits-var)` pairs proven fixnum when `cv` is true, else nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_match_fixchk(auto cv, auto def_m) {
  const auto di = al_get(def_m, cv);
  const auto andv = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_ins_bin(di, "l.eq", sexp(al_sym("imm-i"), int64_t{0})); });
  const auto ai = al_if(al_is_null(andv), [&]() { return nullptr; }, [&]() { return al_get(def_m, andv); });
  const auto src = al_if(al_is_null(ai), [&]() { return nullptr; }, [&]() { return xa_air_r2u64_ins_bin(ai, "l.and", sexp(al_sym("imm-i"), int64_t{7})); });
  const auto si = al_if(al_is_null(src), [&]() { return nullptr; }, [&]() { return al_get(def_m, src); });
  if (al_is_null(si)) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(si));
    const auto as = xa_air_inst_args(si);
    if (al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      return al_list(al_cons(xa_air_v_op_arg1(al_head(as)), src));
    } else if (al_equal(op, "l.or") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto b0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto b1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto i0 = al_get(def_m, b0);
      const auto i1 = al_get(def_m, b1);
      const auto v0 = [&]() -> AlVal {
        if (al_truthy(i0) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits") &&
          al_is_pair(xa_air_inst_args(i0)) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(i0))), al_sym("var"))) {
          return xa_air_v_op_arg1(al_head(xa_air_inst_args(i0)));
        } else {
          return nullptr;
        }
      }();
      const auto v1 = [&]() -> AlVal {
        if (al_truthy(i1) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.val.bits") &&
          al_is_pair(xa_air_inst_args(i1)) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(i1))), al_sym("var"))) {
          return xa_air_v_op_arg1(al_head(xa_air_inst_args(i1)));
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(v0) && al_truthy(v1)) {
        return al_list(al_cons(v0, b0), al_cons(v1, b1));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Seeds entry `fix-m`, entry `kv_raw` pre-untagging (prepended at blk 0 start), and entry `fix-edge` `kv_raw` (appended at blk 0 end).
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_entry_seeds(auto ps, auto vb_u, auto fx0, std::vector<AlVal> blocks, auto blkidx, auto in_m, auto idom, int64_t nb, auto valtbl, int64_t tid, auto raw0, auto fix0, auto kve, auto head0) {
  if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto isfix = al_and(
      al_equal(pty, "val"),
      [&]() -> AlVal {
        return xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix");
      }
    );
    if (al_truthy(isfix) && al_has(vb_u, pn)) {
      const auto f1 = xa_air_opt_fresh_var("_f61b_", tid, valtbl);
      const auto f2 = xa_air_opt_fresh_var("_f61r_", al_tail(f1), valtbl);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_head(f1), "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), pn)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        al_list(al_list(al_head(f2), "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(f1)), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2u64_f61_entry_seeds(
        al_tail(ps),
        vb_u,
        fx0,
        blocks,
        blkidx,
        in_m,
        idom,
        nb,
        valtbl,
        al_tail(f2),
        al_put(al_put(raw0, pn, al_list(al_sym("var"), al_head(f2))), al_head(f1), al_list(al_sym("var"), al_head(f2))),
        al_put(fix0, pn, true),
        kve,
        al_cons(i2, al_cons(i1, head0))
      );
    } else {
      return xa_air_r2u64_f61_entry_seeds(
        al_tail(ps),
        vb_u,
        fx0,
        blocks,
        blkidx,
        in_m,
        idom,
        nb,
        valtbl,
        tid,
        raw0,
        al_if(al_truthy(isfix), [&]() { return al_put(fix0, pn, true); }, [&]() { return fix0; }),
        kve,
        head0
      );
    }
  } else if ((!al_is_null(fx0)) &&
    al_truthy(xa_air_r2u64_edge_dom_p(int64_t{0}, al_head(fx0), blocks, blkidx, in_m, idom, nb))) {
    return xa_air_r2u64_f61_entry_fxe(
      al_tail(fx0),
      al_head(fx0),
      vb_u,
      valtbl,
      tid,
      raw0,
      fix0,
      kve,
      head0,
      nullptr
    );
  } else {
    return al_list(raw0, fix0, kve, head0, nullptr, tid);
  }
}

/// Emits `l.sar b 3` at end of entry block for each `(v . b)` checked fixnum on dominating edge `0 -> ok-b` with a `sar 3` use.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_entry_fxe(auto vps, int64_t ok_b, auto vb_u, auto valtbl, int64_t tid, auto raw0, auto fix0, auto kve, auto head0, auto tail0) {
  if (al_is_null(vps)) {
    return al_list(raw0, fix0, kve, head0, tail0, tid);
  } else {
    const auto vp = al_head(vps);
    const auto v = al_head(vp);
    const auto b = al_tail(vp);
    if (al_has(raw0, v) || (!(al_has(vb_u, v)))) {
      return xa_air_r2u64_f61_entry_fxe(
        al_tail(vps),
        ok_b,
        vb_u,
        valtbl,
        tid,
        raw0,
        fix0,
        kve,
        head0,
        tail0
      );
    } else {
      const auto fr = xa_air_opt_fresh_var("_f61k_", tid, valtbl);
      const auto ins = xa_air_mk_inst(
        al_list(al_list(al_head(fr), "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), b), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2u64_f61_entry_fxe(
        al_tail(vps),
        ok_b,
        vb_u,
        valtbl,
        al_tail(fr),
        raw0,
        fix0,
        al_put(kve, ok_b, al_cons(al_list(v, b, al_head(fr)), al_get(kve, ok_b))),
        head0,
        al_cons(ins, tail0)
      );
    }
  }
}

/// Applies `kv-edge` seeds for block `b` into `(raw0 . fix0)`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_apply_kve(auto ks, auto raw0, auto fix0) {
  if (al_is_null(ks)) {
    return al_cons(raw0, fix0);
  } else {
    const auto it = al_head(ks);
    return xa_air_r2u64_f61_apply_kve(
      al_tail(ks),
      al_put(al_put(raw0, al_nth(int64_t{0}, it), al_list(al_sym("var"), al_nth(int64_t{2}, it))), al_nth(int64_t{1}, it), al_list(al_sym("var"), al_nth(int64_t{2}, it))),
      al_put(fix0, al_nth(int64_t{0}, it), true)
    );
  }
}

/// Adds `(v . b)` fix-edge pairs into `fix0`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_add_fix(auto vps, auto fix0) {
  if (al_is_null(vps)) {
    return fix0;
  } else {
    return xa_air_r2u64_f61_add_fix(al_tail(vps), al_put(fix0, al_head(al_head(vps)), true));
  }
}

/// True when every syntactic predecessor in `es` is already in `ex-fix` (all preds visited before join `b`).
// local
[[nodiscard]] AlVal xa_air_r2u64_all_preds_vis(auto es, auto ex_fix) {
  if (al_is_null(es)) {
    return true;
  } else if (!(al_has(ex_fix, al_head(al_head(es))))) {
    return nullptr;
  } else {
    return xa_air_r2u64_all_preds_vis(al_tail(es), ex_fix);
  }
}

/// Checks whether join-block param `p` at `slot` can be unboxed across all incoming edges `es`.
/// Returns `(list edge-plan any-hot-raw)` where `edge-plan` is list of `(pred-bid . ('raw op) | ('cold-unbox val-op))`, or nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_join_plan(auto es, int64_t slot, auto pty, std::vector<AlVal> blocks, auto ex_raw, auto ex_fix, auto plan, auto hot_raw) {
  if (al_is_null(es)) {
    if (al_truthy(hot_raw)) {
      return al_reverse(plan);
    } else {
      return nullptr;
    }
  } else {
    const auto e = al_head(es);
    const auto pb = al_head(e);
    const auto a = al_nth(slot, al_tail(e));
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "pwf-cold");
      }
    );
    const auto ra = xa_air_r2u64_res_raw(a, al_get(ex_raw, pb));
    if (!al_is_null(ra)) {
      return xa_air_r2u64_f61_join_plan(
        al_tail(es),
        slot,
        pty,
        blocks,
        ex_raw,
        ex_fix,
        al_cons(al_cons(pb, al_cons(al_sym("raw"), ra)), plan),
        al_or(hot_raw, [&]() -> AlVal { return (!al_truthy(cold_p)); })
      );
    } else if (al_truthy(cold_p) &&
      al_equal(pty, "val") &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_has(al_get(ex_fix, pb), xa_air_v_op_arg1(a))) {
      return xa_air_r2u64_f61_join_plan(
        al_tail(es),
        slot,
        pty,
        blocks,
        ex_raw,
        ex_fix,
        al_cons(al_cons(pb, al_cons(al_sym("unbox"), a)), plan),
        hot_raw
      );
    } else {
      return nullptr;
    }
  }
}

/// Commits a join-block unbox plan: appends `p_raw` to `add-ps`, edge args to `edge-app`, and cold unbox ops to `prep-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_commit_plan(auto plan, int64_t b, auto valtbl, int64_t tid, auto eapp, auto prep_m) {
  if (al_is_null(plan)) {
    return al_list(eapp, prep_m, tid);
  } else {
    const auto it = al_head(plan);
    const auto pb = al_head(it);
    const auto ek = al_cat(al_str(pb), al_cat(">", al_str(b)));
    const auto spec = al_tail(it);
    if (al_eq(al_head(spec), al_sym("raw"))) {
      return xa_air_r2u64_f61_commit_plan(
        al_tail(plan),
        b,
        valtbl,
        tid,
        al_put(eapp, ek, al_cons(al_tail(spec), al_get(eapp, ek))),
        prep_m
      );
    } else {
      const auto f1 = xa_air_opt_fresh_var("_f61cb_", tid, valtbl);
      const auto f2 = xa_air_opt_fresh_var("_f61cr_", al_tail(f1), valtbl);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_head(f1), "i64")),
        "l.val.bits",
        al_list(al_tail(spec)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        al_list(al_list(al_head(f2), "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(f1)), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_r2u64_f61_commit_plan(
        al_tail(plan),
        b,
        valtbl,
        al_tail(f2),
        al_put(eapp, ek, al_cons(al_list(al_sym("var"), al_head(f2)), al_get(eapp, ek))),
        al_put(prep_m, pb, al_cons(i2, al_cons(i1, al_get(prep_m, pb))))
      );
    }
  }
}

/// Unboxes eligible join-block params of block `b`, updating `raw0`, `fix0`, `add-ps`, `eapp`, `prep-m`, `tid`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_join_ps(auto ps, int64_t slot, int64_t b, auto es, std::vector<AlVal> blocks, auto fact_m, auto ex_raw, auto ex_fix, auto valtbl, auto raw0, auto fix0, auto aps, auto eapp, auto prep_m, int64_t tid, auto chg) {
  if (al_is_null(ps)) {
    return al_list(raw0, fix0, aps, eapp, prep_m, tid, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto ok0 = ((al_equal(pty, "val") || al_equal(pty, "i64")) &&
      (!(al_has(fact_m, pn))) &&
      (!(al_has(raw0, pn))));
    const auto plan = al_if(al_truthy(ok0), [&]() { return xa_air_r2u64_f61_join_plan(es, slot, pty, blocks, ex_raw, ex_fix, nullptr, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(plan)) {
      return xa_air_r2u64_f61_join_ps(
        al_tail(ps),
        al_fx_add(slot, int64_t{1}),
        b,
        es,
        blocks,
        fact_m,
        ex_raw,
        ex_fix,
        valtbl,
        raw0,
        fix0,
        aps,
        eapp,
        prep_m,
        tid,
        chg
      );
    } else {
      const auto fr = xa_air_opt_fresh_var("_f61p_", tid, valtbl);
      const auto pr = al_head(fr);
      const auto cr = xa_air_r2u64_f61_commit_plan(plan, b, valtbl, al_tail(fr), eapp, prep_m);
      return xa_air_r2u64_f61_join_ps(
        al_tail(ps),
        al_fx_add(slot, int64_t{1}),
        b,
        es,
        blocks,
        fact_m,
        ex_raw,
        ex_fix,
        valtbl,
        al_put(raw0, pn, al_list(al_sym("var"), pr)),
        al_if(al_equal(pty, "val"), [&]() { return al_put(fix0, pn, true); }, [&]() { return fix0; }),
        al_put(aps, b, al_cons(al_list(pr, "i64", nullptr), al_get(aps, b))),
        al_nth(int64_t{0}, cr),
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        true
      );
    }
  }
}

/// Checks whether join param `psel` equals `(l.select pc pa pb)` on every incoming edge `es` (seeds `sel0` for `lb_21`).
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_edge_sel_eq(auto es, int64_t ssel, int64_t sc, int64_t sa, int64_t sb, auto def_m) {
  if (al_is_null(es)) {
    return true;
  } else {
    const auto ea = al_tail(al_head(es));
    const auto os = al_nth(ssel, ea);
    const auto oc = al_nth(sc, ea);
    const auto oa = al_nth(sa, ea);
    const auto ob = al_nth(sb, ea);
    const auto di = al_if(al_eq(xa_air_v_op_tag(os), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(os)); }, [&]() { return nullptr; });
    if ((!al_is_null(di)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.select") &&
      (xa_list_len(xa_air_inst_args(di)) == int64_t{3}) &&
      al_equal(al_nth(int64_t{0}, xa_air_inst_args(di)), oc) &&
      al_equal(al_nth(int64_t{1}, xa_air_inst_args(di)), oa) &&
      al_equal(al_nth(int64_t{2}, xa_air_inst_args(di)), ob)) {
      return xa_air_r2u64_f61_edge_sel_eq(al_tail(es), ssel, sc, sa, sb, def_m);
    } else {
      return nullptr;
    }
  }
}

/// Seeds `sel0` at join block `b` when a param `p_sel` is `(l.select p_c p_a p_b)` across every incoming edge.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_seed_jsel(auto ps, int64_t i, auto all_ps, auto es, auto def_m, auto raw0, auto sel0) {
  if (al_is_null(ps)) {
    return sel0;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto rs = al_get(raw0, pn);
    if (al_is_pair(rs) && al_eq(xa_air_v_op_tag(rs), al_sym("var"))) {
      const auto ea0 = al_tail(al_head(es));
      const auto os = al_nth(i, ea0);
      const auto di = al_if(al_eq(xa_air_v_op_tag(os), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(os)); }, [&]() { return nullptr; });
      if ((!al_is_null(di)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.select") &&
        (xa_list_len(xa_air_inst_args(di)) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(di))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(di))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(di))), al_sym("var"))) {
        const auto as = xa_air_inst_args(di);
        const auto sc = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(al_nth(int64_t{0}, as)), int64_t{0});
        const auto sa = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0});
        const auto sb = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{0});
        if ((sc >= int64_t{0}) &&
          (sa >= int64_t{0}) &&
          (sb >= int64_t{0}) &&
          al_truthy(xa_air_r2u64_f61_edge_sel_eq(al_tail(es), i, sc, sa, sb, def_m))) {
          const auto pc = xa_air_v_param_name(al_nth(sc, all_ps));
          const auto ra = al_get(raw0, xa_air_v_param_name(al_nth(sa, all_ps)));
          const auto rb = al_get(raw0, xa_air_v_param_name(al_nth(sb, all_ps)));
          const auto sk = al_if((al_truthy(ra) && al_truthy(rb)), [&]() { return xa_air_r2u64_sel_key(al_list(al_sym("var"), pc), ra, rb); }, [&]() { return nullptr; });
          return xa_air_r2u64_f61_seed_jsel(
            al_tail(ps),
            al_fx_add(i, int64_t{1}),
            all_ps,
            es,
            def_m,
            raw0,
            al_if(al_is_null(sk), [&]() { return sel0; }, [&]() { return al_put(sel0, sk, xa_air_v_op_arg1(rs)); })
          );
        } else {
          return xa_air_r2u64_f61_seed_jsel(
            al_tail(ps),
            al_fx_add(i, int64_t{1}),
            all_ps,
            es,
            def_m,
            raw0,
            sel0
          );
        }
      } else {
        return xa_air_r2u64_f61_seed_jsel(
          al_tail(ps),
          al_fx_add(i, int64_t{1}),
          all_ps,
          es,
          def_m,
          raw0,
          sel0
        );
      }
    } else {
      return xa_air_r2u64_f61_seed_jsel(
        al_tail(ps),
        al_fx_add(i, int64_t{1}),
        all_ps,
        es,
        def_m,
        raw0,
        sel0
      );
    }
  }
}

/// Rematerializes `val` operands in cold block `b` from their dominating `fit61` `raw-m` twins.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_cold_ops(auto ops, auto raw_m, auto loc_def, auto fact_m, auto valtbl, auto remat, int64_t tid, auto prep, auto acc, auto chg) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), remat, tid, prep, chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(op);
        return (al_has(raw_m, vn) &&
          (!(al_has(loc_def, vn))) &&
          (!(al_has(fact_m, vn))) &&
          al_equal(al_str(xa_air_v_op_type(op, valtbl)), "val"));
      }())) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto hit = al_get(remat, vn);
      if (!al_is_null(hit)) {
        return xa_air_r2u64_f61_cold_ops(
          al_tail(ops),
          raw_m,
          loc_def,
          fact_m,
          valtbl,
          remat,
          tid,
          prep,
          al_cons(al_list(al_sym("var"), hit), acc),
          true
        );
      } else {
        const auto r = al_get(raw_m, vn);
        if (al_eq(xa_air_v_op_tag(r), al_sym("imm-i"))) {
          const auto f1 = xa_air_opt_fresh_var("_f61c_", tid, valtbl);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(al_head(f1), "val")),
            "h.const",
            al_list(r),
            al_list("fix"),
            nullptr,
            nullptr
          );
          return xa_air_r2u64_f61_cold_ops(
            al_tail(ops),
            raw_m,
            loc_def,
            fact_m,
            valtbl,
            al_put(remat, vn, al_head(f1)),
            al_tail(f1),
            al_cons(i1, prep),
            al_cons(al_list(al_sym("var"), al_head(f1)), acc),
            true
          );
        } else {
          const auto f1 = xa_air_opt_fresh_var("_f61s_", tid, valtbl);
          const auto f2 = xa_air_opt_fresh_var("_f61v_", al_tail(f1), valtbl);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(al_head(f1), "i64")),
            "l.shl",
            al_list(r, al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          const auto i2 = xa_air_mk_inst(
            al_list(al_list(al_head(f2), "val")),
            "l.fix.word",
            al_list(al_list(al_sym("var"), al_head(f1))),
            nullptr,
            nullptr,
            al_list(al_list("tag0", true))
          );
          return xa_air_r2u64_f61_cold_ops(
            al_tail(ops),
            raw_m,
            loc_def,
            fact_m,
            valtbl,
            al_put(remat, vn, al_head(f2)),
            al_tail(f2),
            al_cons(i2, al_cons(i1, prep)),
            al_cons(al_list(al_sym("var"), al_head(f2)), acc),
            true
          );
        }
      }
    } else {
      return xa_air_r2u64_f61_cold_ops(
        al_tail(ops),
        raw_m,
        loc_def,
        fact_m,
        valtbl,
        remat,
        tid,
        prep,
        al_cons(op, acc),
        chg
      );
    }
  }
}

/// Scans a cold block: updates `fix-m`/`raw-m` for downstream joins and rematerializes `val` call args from `raw-m`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_cold_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto raw_m, auto fix_m, auto fit61_m, auto loc_def, auto fact_m, auto valtbl, auto remat, int64_t tid, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      raw_m,
      fix_m,
      remat,
      tid,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto ld1 = al_if(al_truthy(one), [&]() { return al_put(loc_def, d0, true); }, [&]() { return loc_def; });
    const auto is_fix = al_and(
      one,
      [&]() -> AlVal {
        return al_or(
          al_equal(op, "l.fix.word"),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_equal(op, "h.const"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(as),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")),
                        [&]() -> AlVal {
                          return xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(as)));
                        }
                      );
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return (al_equal(op, "l.select") &&
                  (xa_list_len(as) == int64_t{3}) &&
                  al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "val") &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
                  al_has(fix_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
                  al_has(fix_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as))));
              }
            );
          }
        );
      }
    );
    const auto fx1 = al_if(al_truthy(is_fix), [&]() { return al_put(fix_m, d0, true); }, [&]() { return fix_m; });
    const auto rm1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "l.fix.word") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
        al_has(raw_m, xa_air_v_op_arg1(al_head(as)))) {
        return al_put(raw_m, d0, al_get(raw_m, xa_air_v_op_arg1(al_head(as))));
      } else if (al_truthy(one) &&
        al_equal(op, "l.shl") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_has(fit61_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
        return al_put(raw_m, d0, al_nth(int64_t{0}, as));
      } else {
        return raw_m;
      }
    }();
    const auto do_remat = (al_equal(op, "call.rt") || al_equal(op, "call") || al_equal(op, "call.u"));
    if (!al_truthy(do_remat)) {
      return xa_air_r2u64_f61_cold_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rm1,
        fx1,
        fit61_m,
        ld1,
        fact_m,
        valtbl,
        remat,
        tid,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else {
      const auto cr = xa_air_r2u64_f61_cold_ops(
        as,
        raw_m,
        ld1,
        fact_m,
        valtbl,
        remat,
        tid,
        nullptr,
        nullptr,
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{4}, cr)))) {
        return xa_air_r2u64_f61_cold_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          rm1,
          fx1,
          fit61_m,
          ld1,
          fact_m,
          valtbl,
          remat,
          tid,
          al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
          chg
        );
      } else {
        const auto pfx = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(iv, int64_t{0}, i, nullptr); });
        const auto ni = xa_air_mk_inst(
          ds,
          xa_air_inst_op(ins),
          al_nth(int64_t{0}, cr),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_air_r2u64_f61_cold_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          rm1,
          fx1,
          fit61_m,
          ld1,
          fact_m,
          valtbl,
          al_nth(int64_t{1}, cr),
          al_nth(int64_t{2}, cr),
          al_cons(ni, xa_append_fast(al_nth(int64_t{3}, cr), pfx)),
          true
        );
      }
    }
  }
}

/// Rewrites one non-cold block's instructions for Sub-Pass 3 (`raw-m`, `fix-m`, `sel-m`, `subst`, `tid`).
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_hot_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto raw_m, auto fix_m, auto fit61_m, auto sel_m, auto subst, auto fact_m, auto valtbl, int64_t tid, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      raw_m,
      fix_m,
      sel_m,
      subst,
      tid,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(iv, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return ins0; }, [&]() { return xa_air_opt_subst_inst(ins0, subst); });
    const auto schg = (!(al_eq(ins, ins0)));
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto at = xa_air_inst_attrs(ins);
    const auto fs = xa_air_inst_facts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto sm0 = sel_m;
    const auto fx1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        (al_equal(op, "l.fix.word") ||
          (al_equal(op, "h.const") &&
            al_is_pair(as) &&
            al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(as))))) ||
          (al_equal(op, "l.select") &&
            al_equal(dty, "val") &&
            (xa_list_len(as) == int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
            al_has(fix_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
            al_has(fix_m, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))))) {
        return al_put(fix_m, d0, true);
      } else {
        return fix_m;
      }
    }();
    const auto pfx = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(iv, int64_t{0}, i, nullptr); });
    const auto keep = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(schg)) {
        return al_cons(ins, pfx);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(one) &&
      al_equal(op, "h.const") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
      al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(as))))) {
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(raw_m, d0, al_head(as)),
        fx1,
        fit61_m,
        sm0,
        subst,
        fact_m,
        valtbl,
        tid,
        keep,
        al_or(chg, [&]() -> AlVal { return schg; })
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(fit61_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(raw_m, d0, al_nth(int64_t{0}, as)),
        fx1,
        fit61_m,
        sm0,
        subst,
        fact_m,
        valtbl,
        tid,
        keep,
        al_or(chg, [&]() -> AlVal { return schg; })
      );
    } else if (al_truthy(one) &&
      (al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits") || al_equal(op, "l.copy")) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
      const auto sn = xa_air_v_op_arg1(al_head(as));
      const auto sr = al_get(raw_m, sn);
      const auto rm1 = al_if(al_is_null(sr), [&]() { return raw_m; }, [&]() { return al_put(raw_m, d0, sr); });
      const auto fx2 = al_if((al_equal(op, "l.val.bits") && al_has(fx1, sn)), [&]() { return al_put(fx1, d0, true); }, [&]() { return fx1; });
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        rm1,
        fx2,
        fit61_m,
        sm0,
        subst,
        fact_m,
        valtbl,
        tid,
        keep,
        al_or(chg, [&]() -> AlVal { return schg; })
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      al_is_null(fs) &&
      al_is_null(at) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      (!(al_has(fact_m, d0))) &&
      al_has(raw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) {
      const auto r = al_get(raw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if (al_is_int(k) && (!al_is_f64(k)) && (k == int64_t{3})) {
        return xa_air_r2u64_f61_hot_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          raw_m,
          fx1,
          fit61_m,
          sm0,
          al_put(subst, d0, r),
          fact_m,
          valtbl,
          tid,
          pfx,
          true
        );
      } else if (al_is_int(k) &&
        (!al_is_f64(k)) &&
        (k > int64_t{3}) &&
        (k <= int64_t{63}) &&
        al_eq(xa_air_v_op_tag(r), al_sym("var"))) {
        const auto ni = xa_air_mk_inst(
          ds,
          "l.sar",
          al_list(r, al_list(al_sym("imm-i"), al_fx_sub(k, int64_t{3}))),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r2u64_f61_hot_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          raw_m,
          fx1,
          fit61_m,
          sm0,
          subst,
          fact_m,
          valtbl,
          tid,
          al_cons(ni, pfx),
          true
        );
      } else {
        return xa_air_r2u64_f61_hot_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          raw_m,
          fx1,
          fit61_m,
          sm0,
          subst,
          fact_m,
          valtbl,
          tid,
          keep,
          al_or(chg, [&]() -> AlVal { return schg; })
        );
      }
    } else if (al_truthy(one) &&
      al_equal(op, "l.and") &&
      al_equal(dty, "i64") &&
      al_is_null(fs) &&
      al_is_null(at) &&
      (xa_list_len(as) == int64_t{2}) &&
      (!(al_has(fact_m, d0))) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{7})) &&
          (al_has(raw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) ||
            al_has(fx1, xa_air_v_op_arg1(al_nth(int64_t{0}, as))))) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(al_nth(int64_t{0}, as), sexp(al_sym("imm-i"), int64_t{7})) &&
          (al_has(raw_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) ||
            al_has(fx1, xa_air_v_op_arg1(al_nth(int64_t{1}, as))))))) {
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        raw_m,
        fx1,
        fit61_m,
        sm0,
        al_put(subst, d0, sexp(al_sym("imm-i"), int64_t{0})),
        fact_m,
        valtbl,
        tid,
        pfx,
        true
      );
    } else if (al_truthy(one) &&
      al_equal(dty, "b1") &&
      al_is_null(fs) &&
      al_truthy(xa_air_r2u64_scmp_p(op)) &&
      (xa_list_len(as) == int64_t{2}) &&
      (al_is_null(at) || al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(at))) &&
      (!(al_is_null(xa_air_r2u64_res_raw(al_nth(int64_t{0}, as), raw_m)))) &&
      (!(al_is_null(xa_air_r2u64_res_raw(al_nth(int64_t{1}, as), raw_m))))) {
      const auto ra = xa_air_r2u64_res_raw(al_nth(int64_t{0}, as), raw_m);
      const auto rb = xa_air_r2u64_res_raw(al_nth(int64_t{1}, as), raw_m);
      const auto ni = xa_air_mk_inst(ds, op, al_list(ra, rb), nullptr, xa_air_inst_src(ins), nullptr);
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        raw_m,
        fx1,
        fit61_m,
        sm0,
        subst,
        fact_m,
        valtbl,
        tid,
        al_cons(ni, pfx),
        true
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.select") &&
      al_equal(dty, "i64") &&
      al_is_null(fs) &&
      al_is_null(at) &&
      (xa_list_len(as) == int64_t{3}) &&
      (!(al_has(fact_m, d0))) &&
      al_truthy([&]() -> AlVal {
        const auto sk = xa_air_r2u64_sel_key(
          al_nth(int64_t{0}, as),
          al_nth(int64_t{1}, as),
          al_nth(int64_t{2}, as)
        );
        return ((!al_is_null(sk)) && al_has(sm0, sk));
      }())) {
      const auto ex = al_get(sm0, xa_air_r2u64_sel_key(
        al_nth(int64_t{0}, as),
        al_nth(int64_t{1}, as),
        al_nth(int64_t{2}, as)
      ));
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        raw_m,
        fx1,
        fit61_m,
        sm0,
        al_put(subst, d0, al_list(al_sym("var"), ex)),
        fact_m,
        valtbl,
        tid,
        pfx,
        true
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.select") &&
      (al_equal(dty, "val") || al_equal(dty, "i64")) &&
      al_is_null(fs) &&
      al_is_null(at) &&
      (xa_list_len(as) == int64_t{3}) &&
      (!(al_is_null(xa_air_r2u64_res_raw(al_nth(int64_t{1}, as), raw_m)))) &&
      (!(al_is_null(xa_air_r2u64_res_raw(al_nth(int64_t{2}, as), raw_m))))) {
      const auto co = al_nth(int64_t{0}, as);
      const auto ra = xa_air_r2u64_res_raw(al_nth(int64_t{1}, as), raw_m);
      const auto rb = xa_air_r2u64_res_raw(al_nth(int64_t{2}, as), raw_m);
      const auto sk = xa_air_r2u64_sel_key(co, ra, rb);
      const auto hit = al_if(al_is_null(sk), [&]() { return nullptr; }, [&]() { return al_get(sm0, sk); });
      if (!al_is_null(hit)) {
        return xa_air_r2u64_f61_hot_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(raw_m, d0, al_list(al_sym("var"), hit)),
          fx1,
          fit61_m,
          sm0,
          subst,
          fact_m,
          valtbl,
          tid,
          keep,
          al_or(chg, [&]() -> AlVal { return schg; })
        );
      } else {
        const auto fr = xa_air_opt_fresh_var("_f61s_", tid, valtbl);
        const auto sr = al_head(fr);
        const auto ni = xa_air_mk_inst(
          al_list(al_list(sr, "i64")),
          "l.select",
          al_list(co, ra, rb),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r2u64_f61_hot_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(raw_m, d0, al_list(al_sym("var"), sr)),
          fx1,
          al_put(fit61_m, sr, true),
          al_if(al_is_null(sk), [&]() { return sm0; }, [&]() { return al_put(sm0, sk, sr); }),
          subst,
          fact_m,
          valtbl,
          al_tail(fr),
          al_cons(ins, al_cons(ni, pfx)),
          true
        );
      }
    } else {
      return xa_air_r2u64_f61_hot_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        raw_m,
        fx1,
        fit61_m,
        sm0,
        subst,
        fact_m,
        valtbl,
        tid,
        keep,
        al_or(chg, [&]() -> AlVal { return schg; })
      );
    }
  }
}

/// True when every incoming edge in `es` comes from a distinct predecessor block id.
// local
[[nodiscard]] AlVal xa_air_r2u64_uniq_preds_p(auto es, auto seen) {
  if (al_is_null(es)) {
    return true;
  } else if (al_has(seen, al_head(al_head(es)))) {
    return nullptr;
  } else {
    return xa_air_r2u64_uniq_preds_p(al_tail(es), al_put(seen, al_head(al_head(es)), true));
  }
}

/// RPO walk for Sub-Pass 3 (`fit61` raw-`i64` unboxing across dominator tree, joins, selects, and cold remat).
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_rpo(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto in_m, auto idom, auto inst_tgts, auto fact_m, auto def_m, auto fit61_m, auto kt_m, auto m8_e, auto fx_e, auto kve, auto raw_e0, auto fix_e0, auto valtbl, auto ex_raw, auto ex_fix, auto ex_sel, auto aps, auto eapp, auto prep_m, auto edits, auto subst, int64_t tid, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(edits, aps, eapp, prep_m, subst, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto bat = xa_air_blk_attrs(blk);
    const auto nb = al_len(blocks);
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(bat, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(bat, "pwf-cold");
      }
    );
    const auto p = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return int64_t{-1};
      } else {
        const auto ip = al_get(idom, b);
        if (al_is_null(ip)) {
          return int64_t{-1};
        } else {
          return ip;
        }
      }
    }();
    const auto es = al_get(in_m, b);
    const auto r0 = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return raw_e0;
      } else if ((p >= int64_t{0}) && al_has(ex_raw, p)) {
        return al_get(ex_raw, p);
      } else {
        return AlMap{};
      }
    }();
    const auto f0 = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return fix_e0;
      } else if ((p >= int64_t{0}) && al_has(ex_fix, p)) {
        return al_get(ex_fix, p);
      } else {
        return AlMap{};
      }
    }();
    const auto s0 = [&]() -> AlVal {
      if ((b > int64_t{0}) &&
        (!al_truthy(cold_p)) &&
        (!(al_truthy(xa_air_v_has_attr_p(bat, "handler")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(bat, "loop-header")))) &&
        (p >= int64_t{0}) &&
        al_has(ex_sel, p)) {
        return al_get(ex_sel, p);
      } else {
        return AlMap{};
      }
    }();
    const auto ed = al_and(
      (p >= int64_t{0}),
      [&]() -> AlVal {
        return xa_air_r2u64_edge_dom_p(p, b, blocks, blkidx, in_m, idom, nb);
      }
    );
    const auto m8p = al_if(al_truthy(ed), [&]() { return al_get(m8_e, p); }, [&]() { return nullptr; });
    const auto r1 = [&]() -> AlVal {
      if ((!al_is_null(m8p)) &&
        (al_nth(int64_t{2}, m8p) == b) &&
        (!(al_has(kt_m, al_nth(int64_t{0}, m8p))))) {
        return al_put(r0, al_nth(int64_t{0}, m8p), al_list(al_sym("var"), al_nth(int64_t{1}, m8p)));
      } else {
        return r0;
      }
    }();
    const auto fxp = al_if(al_truthy(ed), [&]() { return al_get(fx_e, p); }, [&]() { return nullptr; });
    const auto f1 = al_if(((!al_is_null(fxp)) && (al_head(fxp) == b)), [&]() { return xa_air_r2u64_f61_add_fix(al_tail(fxp), f0); }, [&]() { return f0; });
    const auto kvp = al_if((al_truthy(ed) && (p == int64_t{0})), [&]() { return al_get(kve, b); }, [&]() { return nullptr; });
    const auto rk = al_if(al_is_null(kvp), [&]() { return al_cons(r1, f1); }, [&]() { return xa_air_r2u64_f61_apply_kve(kvp, r1, f1); });
    const auto r2 = al_head(rk);
    const auto f2 = al_tail(rk);
    const auto do_join = al_and(
      (b > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(cold_p)),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(bat, "handler")))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_v_has_attr_p(bat, "loop-header")))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(inst_tgts, bn))),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(es),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_tail(es)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_pair(xa_air_blk_params(blk)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_air_r2u64_uniq_preds_p(es, AlMap{}),
                                      [&]() -> AlVal {
                                        return xa_air_r2u64_all_preds_vis(es, ex_fix);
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
    const auto jr = [&]() -> AlVal {
      if (al_truthy(do_join)) {
        return xa_air_r2u64_f61_join_ps(
          xa_air_blk_params(blk),
          int64_t{0},
          b,
          es,
          blocks,
          fact_m,
          ex_raw,
          ex_fix,
          valtbl,
          r2,
          f2,
          aps,
          eapp,
          prep_m,
          tid,
          nullptr
        );
      } else {
        return al_list(r2, f2, aps, eapp, prep_m, tid, nullptr);
      }
    }();
    const auto r3 = al_nth(int64_t{0}, jr);
    const auto f3 = al_nth(int64_t{1}, jr);
    const auto aps1 = al_nth(int64_t{2}, jr);
    const auto eapp1 = al_nth(int64_t{3}, jr);
    const auto prep1 = al_nth(int64_t{4}, jr);
    const auto tid1 = al_nth(int64_t{5}, jr);
    const auto jchg = al_nth(int64_t{6}, jr);
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(do_join) && al_truthy(jchg)) {
        return xa_air_r2u64_f61_seed_jsel(
          xa_air_blk_params(blk),
          int64_t{0},
          xa_air_blk_params(blk),
          es,
          def_m,
          r3,
          s0
        );
      } else {
        return s0;
      }
    }();
    const auto iv = xa_air_blk_insts(blk);
    if (al_truthy(cold_p)) {
      const auto cr = xa_air_r2u64_f61_cold_is(
        iv,
        int64_t{0},
        al_len(iv),
        r3,
        f3,
        fit61_m,
        xa_air_r2u64_bp_defs(xa_air_blk_params(al_at_c<0>(blocks)), int64_t{0}, AlMap{}),
        fact_m,
        valtbl,
        AlMap{},
        tid1,
        nullptr,
        nullptr
      );
      const auto ed1 = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{5}, cr))) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, cr),
            xa_air_blk_term(blk),
            bat
          ));
        } else {
          return edits;
        }
      }();
      return xa_air_r2u64_f61_rpo(
        al_tail(rpo),
        blocks,
        blkidx,
        in_m,
        idom,
        inst_tgts,
        fact_m,
        def_m,
        fit61_m,
        kt_m,
        m8_e,
        fx_e,
        kve,
        raw_e0,
        fix_e0,
        valtbl,
        al_put(ex_raw, b, al_nth(int64_t{1}, cr)),
        al_put(ex_fix, b, al_nth(int64_t{2}, cr)),
        al_put(ex_sel, b, AlMap{}),
        aps1,
        eapp1,
        prep1,
        ed1,
        subst,
        al_nth(int64_t{4}, cr),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{5}, cr); })
      );
    } else {
      const auto hr = xa_air_r2u64_f61_hot_is(
        iv,
        int64_t{0},
        al_len(iv),
        r3,
        f3,
        fit61_m,
        s1,
        subst,
        fact_m,
        valtbl,
        tid1,
        nullptr,
        nullptr
      );
      const auto tm0 = xa_air_blk_term(blk);
      const auto tm1 = al_if((al_is_null(tm0) || (al_len(al_nth(int64_t{4}, hr)) == int64_t{0})), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, al_nth(int64_t{4}, hr)); });
      const auto bchg = al_or(al_nth(int64_t{6}, hr), [&]() -> AlVal { return (!(al_eq(tm1, tm0))); });
      const auto ed1 = [&]() -> AlVal {
        if (al_truthy(bchg)) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, hr),
            tm1,
            bat
          ));
        } else {
          return edits;
        }
      }();
      return xa_air_r2u64_f61_rpo(
        al_tail(rpo),
        blocks,
        blkidx,
        in_m,
        idom,
        inst_tgts,
        fact_m,
        def_m,
        fit61_m,
        kt_m,
        m8_e,
        fx_e,
        kve,
        raw_e0,
        fix_e0,
        valtbl,
        al_put(ex_raw, b, al_nth(int64_t{1}, hr)),
        al_put(ex_fix, b, al_nth(int64_t{2}, hr)),
        al_put(ex_sel, b, al_nth(int64_t{3}, hr)),
        aps1,
        eapp1,
        prep1,
        ed1,
        al_nth(int64_t{4}, hr),
        al_nth(int64_t{5}, hr),
        al_or(chg, [&]() -> AlVal { return al_or(jchg, [&]() -> AlVal { return bchg; }); })
      );
    }
  }
}

/// Appends extra edge args from `eapp` onto one `blk-ref` operand from block `b`.
// local
[[nodiscard]] AlVal xa_air_r2u64_app_bref(auto op, int64_t b, auto blkidx, auto eapp) {
  const auto tb = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
  const auto ex = al_if(al_is_null(tb), [&]() { return nullptr; }, [&]() { return al_get(eapp, al_cat(al_str(b), al_cat(">", al_str(tb)))); });
  if (al_is_null(ex)) {
    return op;
  } else {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(op),
      xa_append_fast(xa_air_v_op_arg2(op), al_reverse(ex))
    );
  }
}

/// Appends extra edge args from `eapp` onto `blk-ref`/`sw-arm` terminator operands of block `b`.
// local
[[nodiscard]] AlVal xa_air_r2u64_app_tops(auto ops, int64_t b, auto blkidx, auto eapp, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r2u64_app_tops(
        al_tail(ops),
        b,
        blkidx,
        eapp,
        al_cons(xa_air_r2u64_app_bref(op, b, blkidx, eapp), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
      return xa_air_r2u64_app_tops(
        al_tail(ops),
        b,
        blkidx,
        eapp,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, op),
          xa_air_r2u64_app_bref(al_nth(int64_t{2}, op), b, blkidx, eapp)
        ), acc)
      );
    } else {
      return xa_air_r2u64_app_tops(al_tail(ops), b, blkidx, eapp, al_cons(op, acc));
    }
  }
}

/// Inserts reversed `h0` immediately after any leading pinned ops (`h.refine`, etc.) of `l0`.
// local
[[nodiscard]] AlVal xa_air_r2u64_ins_after_pin(auto l0, auto h0, auto pin_acc) {
  if (al_is_pair(l0) && al_truthy(xa_air_r1_pinned_inst_p(al_head(l0)))) {
    return xa_air_r2u64_ins_after_pin(al_tail(l0), h0, al_cons(al_head(l0), pin_acc));
  } else {
    return xa_append_fast(al_reverse(pin_acc), xa_append_fast(al_reverse(h0), l0));
  }
}

/// Applies `edits`, `aps`, `head0` (blk 0 prepend after pinned prefix), `prep-m` (pre-term insts), and `eapp` to `blocks`.
// local
[[nodiscard]] AlVal xa_air_r2u64_f61_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto edits, auto aps, auto head0, auto prep_m, auto eapp, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b0 = al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto ap = al_get(aps, b);
    const auto nps = al_if(al_is_null(ap), [&]() { return xa_air_blk_params(b0); }, [&]() { return xa_append_fast(xa_air_blk_params(b0), al_reverse(ap)); });
    const auto h0 = al_if((b == int64_t{0}), [&]() { return head0; }, [&]() { return nullptr; });
    const auto pr = al_get(prep_m, b);
    const auto iv0 = xa_air_blk_insts(b0);
    const auto iv1 = [&]() -> AlVal {
      if (al_is_null(h0) && al_is_null(pr)) {
        return iv0;
      } else {
        const auto l0 = al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, al_len(iv0), nullptr));
        const auto l1 = al_if(al_is_null(h0), [&]() { return l0; }, [&]() { return xa_air_r2u64_ins_after_pin(l0, h0, nullptr); });
        return xa_air_list_to_vec(al_if(al_is_null(pr), [&]() { return l1; }, [&]() { return xa_append_fast(l1, al_reverse(pr)); }));
      }
    }();
    const auto tm0 = xa_air_blk_term(b0);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm0) || (al_len(eapp) == int64_t{0})) {
        return tm0;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm0),
          xa_air_r2u64_app_tops(xa_air_term_args(tm0), b, blkidx, eapp, nullptr),
          xa_air_term_src(tm0),
          xa_air_term_attrs(tm0)
        );
      }
    }();
    return xa_air_r2u64_f61_apply(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      edits,
      aps,
      head0,
      prep_m,
      eapp,
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(b0), nps, iv1, tm1, xa_air_blk_attrs(b0)), acc)
    );
  }
}

/// Sub-pass 3: dominator-scoped `fit61` raw-i64 unboxing of `l.mul.ovf x 8` & `i32`/`u8` compare, select, phi & store loops.
// local
[[nodiscard]] AlVal xa_air_r2u64_fit61_unbox_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (nb == int64_t{0}) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pre = xa_air_r2u64_f61_prescan(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{5}, pre)))) {
      return fn;
    } else {
      const auto pri = al_if((nb == int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      const auto in_m = xa_air_r2u64_in_edges(blocks, int64_t{0}, nb, blkidx, AlMap{});
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto fact_m = xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto has_m8 = (al_len(al_nth(int64_t{3}, pre)) > int64_t{0});
      const auto es = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{6}, pre)) && al_truthy(has_m8)) {
          return xa_air_r2u64_f61_entry_seeds(
            xa_air_blk_params(al_at_c<0>(blocks)),
            al_nth(int64_t{1}, pre),
            al_get(al_nth(int64_t{4}, pre), int64_t{0}),
            blocks,
            blkidx,
            in_m,
            idom,
            nb,
            valtbl,
            int64_t{0},
            AlMap{},
            AlMap{},
            AlMap{},
            nullptr
          );
        } else {
          return al_list(AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr, int64_t{0});
        }
      }();
      const auto prep0 = al_if(al_is_null(al_nth(int64_t{4}, es)), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, int64_t{0}, al_nth(int64_t{4}, es)); });
      const auto rr = xa_air_r2u64_f61_rpo(
        rpo,
        blocks,
        blkidx,
        in_m,
        idom,
        inst_tgts,
        fact_m,
        al_nth(int64_t{2}, pre),
        al_nth(int64_t{0}, pre),
        al_nth(int64_t{7}, pre),
        al_nth(int64_t{3}, pre),
        al_nth(int64_t{4}, pre),
        al_nth(int64_t{2}, es),
        al_nth(int64_t{0}, es),
        al_nth(int64_t{1}, es),
        valtbl,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        prep0,
        AlMap{},
        AlMap{},
        al_nth(int64_t{5}, es),
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{5}, rr)))) {
        return fn;
      } else {
        const auto sm = al_nth(int64_t{4}, rr);
        if ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm))))) {
          return fn;
        } else {
          const auto b0 = xa_air_r2u64_f61_apply(
            blocks,
            int64_t{0},
            nb,
            blkidx,
            al_nth(int64_t{0}, rr),
            al_nth(int64_t{1}, rr),
            al_nth(int64_t{3}, es),
            al_nth(int64_t{3}, rr),
            al_nth(int64_t{2}, rr),
            nullptr
          );
          const auto f0 = xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn(
              fn,
              al_if((al_len(sm) == int64_t{0}), [&]() { return b0; }, [&]() { return xa_air_opt_apply_subst_blks(b0, int64_t{0}, nb, sm, nullptr); })
            )
          );
          const auto f1 = al_if(al_truthy(has_m8), [&]() { return xa_air_opt_l_cfg_dce(xa_air_opt_l_sr(f0)); }, [&]() { return f0; });
          return xa_air_opt_l_cfg_dce(xa_air_opt_drop_dead_bp_fn(f1));
        }
      }
    }
  }
}

/// Returns source `i64` var when `vn` is defined by `(l.fix.word (var w))`, else nil.
// local
[[nodiscard]] AlVal xa_air_r2u64_fixw_src(auto def_m, auto vn) {
  const auto e = al_get(def_m, vn);
  if (al_is_pair(e) &&
    (!al_is_null(al_tail(e))) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(e))), "l.fix.word") &&
    al_is_pair(xa_air_inst_args(al_tail(e))) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(al_tail(e)))), al_sym("var"))) {
    return xa_air_v_op_arg1(al_head(xa_air_inst_args(al_tail(e))));
  } else {
    return nullptr;
  }
}

/// True when `iv[i..n)` holds a store of `stv` targeting the exact same `(vec, idx)` as the slow `i64_vec_set` call.
[[nodiscard]] AlVal xa_air_r2u64_store_match_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto stv, auto vec, auto idx, auto def_m, auto vb_m, auto hc_m) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto na = xa_list_len(as);
    if (al_equal(op, "l.store") &&
      (na == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), stv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vec) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i"))) {
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      return ((d >= int64_t{11}) &&
        (al_mod(al_fx_sub(d, int64_t{11}), int64_t{8}) == int64_t{0}) &&
        al_has(hc_m, idx) &&
        (al_get(hc_m, idx) == al_div(al_fx_sub(d, int64_t{11}), int64_t{8})));
    } else if (al_equal(op, "l.storex") &&
      (na == int64_t{6}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{5}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{5}, as)), stv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vec) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i"))) {
      const auto ixv = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, as));
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
      const auto w2 = xa_air_r2u64_fixw_src(def_m, idx);
      if ((sc == int64_t{1}) && (d == int64_t{11})) {
        return (al_equal(al_get(vb_m, ixv), idx) || al_equal(w2, ixv));
      } else if ((sc == int64_t{1}) &&
        (al_mod(al_fx_sub(d, int64_t{11}), int64_t{8}) == int64_t{0}) &&
        (!al_is_null(w2))) {
        const auto off = al_fx_sub(d, int64_t{11});
        const auto e = al_get(def_m, w2);
        const auto b2 = al_or(
          xa_air_r2u64_def_bin(def_m, w2, "l.add", al_list(al_sym("imm-i"), off)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_is_pair(e) &&
                (!al_is_null(al_tail(e))) &&
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_tail(e))), "l.sub") &&
                (xa_list_len(xa_air_inst_args(al_tail(e))) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(al_tail(e)))), al_sym("var")) &&
                al_equal(al_nth(int64_t{1}, xa_air_inst_args(al_tail(e))), al_list(al_sym("imm-i"), al_fx_sub(int64_t{0}, off)))) {
                return xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(al_tail(e))));
              } else {
                return nullptr;
              }
            }();
          }
        );
        return ((!al_is_null(b2)) &&
          (al_equal(b2, ixv) ||
            (al_has(vb_m, b2) && al_has(vb_m, ixv) && al_equal(al_get(vb_m, b2), al_get(vb_m, ixv)))));
      } else if ((sc == int64_t{8}) && (d == int64_t{11})) {
        return al_or(
          ((!al_is_null(w2)) &&
            al_equal(xa_air_r2u64_def_bin(def_m, w2, "l.shl", sexp(al_sym("imm-i"), int64_t{3})), ixv)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto s1 = xa_air_r2u64_def_bin(def_m, ixv, "l.sar", sexp(al_sym("imm-i"), int64_t{3}));
              return ((!al_is_null(s1)) && al_equal(al_get(vb_m, s1), idx));
            }();
          }
        );
      } else {
        return nullptr;
      }
    } else {
      return xa_air_r2u64_store_match_p(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        stv,
        vec,
        idx,
        def_m,
        vb_m,
        hc_m
      );
    }
  }
}

/// Public entry: general-purpose raw-i64 unboxing of `i64-vec-ref`/`i32-vec-ref`/`u8-vec-ref` compare, select, phi & store loops.
[[nodiscard]] AlVal xa_air_opt_r2_unbox_i64_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))) {
    return fn;
  } else {
    [[maybe_unused]] const auto _x_th_1 = fn;
    [[maybe_unused]] const auto _x_th_2 = xa_air_r2u64_trap_fold_fn(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_r2u64_exact_unbox_fn(_x_th_2);
    return xa_air_r2u64_fit61_unbox_fn(_x_th_3);
  }
}

