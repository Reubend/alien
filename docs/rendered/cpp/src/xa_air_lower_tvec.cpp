// [Alien pure view (cpp) | 270 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_chk(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_trap_p(auto ek, auto rtn, auto known, auto attrs, auto dst, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_trap(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_vidx_chk(auto ek, auto x_op, auto i_op, auto tblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_vidx_inb(auto ek, auto i_op, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_cidx_chk(auto const_k, auto x_op, auto tblk, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_emit_trap_blk(auto tblk, auto rtn, auto x_op, auto i_op, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_close_trap_call(auto rtn, auto x_op, auto i_op, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_tvec_ref_finish_tr(auto ek, auto er, auto dst, auto facts, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_join(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_wproof_named_terms(auto ts, auto ps, auto acc);
[[nodiscard]] AlVal xa_air_wproof_make_rt_p(auto cn);
[[nodiscard]] AlVal xa_air_wproof_sites_facts_fl(auto fi, auto ss, auto ins, auto nm, auto has_len, auto acc);
[[nodiscard]] AlVal xa_air_wproof_entry_sites(auto ss, auto em);
[[nodiscard]] AlVal xa_air_wproof_edges_to(auto ops, auto bname, auto acc);
[[nodiscard]] AlVal xa_air_wproof_args_id_p(auto eds, auto j, auto pn);
[[nodiscard]] AlVal xa_air_wproof_term_idxs(auto ts, auto acc);
[[nodiscard]] AlVal xa_air_wproof_idxs_fit_p(auto js, auto fn);
[[nodiscard]] AlVal xa_air_wproof_ninsts_loop(auto blocks, auto b, auto acc);
[[nodiscard]] AlVal xa_air_wproof_has_loop_p(auto blocks, auto b);
[[nodiscard]] AlVal xa_air_wproof_has_call_p(auto insts, auto i);
[[nodiscard]] AlVal xa_air_wproof_peer_ren(auto ts, auto cps, auto pos, auto acc);
[[nodiscard]] AlVal xa_air_wproof_term_idx_free_p(auto ts, auto i);
[[nodiscard]] AlVal xa_air_wproof_retarget_fn_opt(auto ss, auto tw, auto gefs, auto cps, auto subst, auto fi, auto fn, auto acc);
[[nodiscard]] AlVal xa_air_wproof_wits(auto efs, auto w12, auto acc);
[[nodiscard]] AlVal xa_air_wproof_subst_of(auto fn);
[[nodiscard]] AlVal xa_air_wproof_param_alias(auto blocks, auto b, auto nb, auto eds, auto subst);
[[nodiscard]] AlVal xa_air_wproof_alias_ps(auto ps, auto j, auto es, auto subst);
[[nodiscard]] AlVal xa_air_wproof_alias_root(auto es, auto j, auto pn, auto subst, auto acc);
[[nodiscard]] AlVal xa_air_wproof_map_targets(auto ks, auto m, auto acc);
[[nodiscard]] AlVal xa_air_wproof_live_bodies(auto ks, auto acc);
[[nodiscard]] AlVal xa_air_wproof_w3_cand_sites(auto ss, auto tw, auto gefs, auto cps, auto fi, auto em, auto nm);
[[nodiscard]] AlVal xa_air_wproof_twins_of(auto fns, auto tw, auto live, auto acc);
[[nodiscard]] AlVal xa_air_wproof_final_loop(auto fns, auto dk, auto acc);
[[nodiscard]] AlVal xa_air_wproof_facts_claim_p(auto fs);
[[nodiscard]] AlVal xa_air_wproof_cert_facts(auto efs, auto i, auto all, auto fs);
[[nodiscard]] AlVal xa_air_wproof_raw_claim_p(auto blks);
[[nodiscard]] AlVal xa_air_wproof_insts_claim_p(auto xs);
[[nodiscard]] AlVal xa_air_wproof_strip_raw_loop(auto blks, auto acc);
[[nodiscard]] AlVal xa_air_wproof_vec_with(auto v, auto i, auto x);
[[nodiscard]] AlVal xa_air_wproof_vec_with_loop(auto v, auto k, auto i, auto x, auto acc);
[[nodiscard]] AlVal xa_air_wproof_refs_blks(auto blocks, auto b, auto nb, auto tbl, auto bases);
[[nodiscard]] AlVal xa_air_wproof_refs_insts(auto insts, auto i, auto n, auto tbl, auto bases);
[[nodiscard]] AlVal xa_air_wproof_cert_callee_p(auto cn, auto tbl, auto bases);
[[nodiscard]] AlVal xa_air_wproof_retarget_fn(auto fn, auto sm);
[[nodiscard]] AlVal xa_air_wproof_rt_blks(auto blocks, auto b, auto nb, auto fname, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_wproof_rt_insts(auto insts, auto i, auto n, auto b, auto fname, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_wproof_rt_args(auto args, auto se);
[[nodiscard]] AlVal xa_air_wproof_clause(auto fname, auto key, auto args, auto se);
[[nodiscard]] AlVal xa_air_wproof_op_names(auto args, auto acc);
[[nodiscard]] AlVal xa_air_wproof_off_ub(auto d, auto k, auto bs, auto ml);
[[nodiscard]] AlVal xa_air_wproof_off_ub_one(auto d, auto k, auto ents, auto ml);
[[nodiscard]] AlMap xa_air_wproof_l_pdef_ps(auto ps, auto b, auto j, AlMap acc);
[[nodiscard]] AlMap xa_air_wproof_l_edges(auto blocks, auto b, auto nb, AlMap acc);
[[nodiscard]] AlMap xa_air_wproof_l_edge_ops(auto ops, auto b, AlMap acc);
[[nodiscard]] AlVal xa_air_wproof_l_tag0_edge_p(auto fi, auto p, auto b, auto v);
[[nodiscard]] AlVal xa_air_wproof_l_bits_of_p(auto fi, auto ops, auto vr);
[[nodiscard]] AlVal xa_air_wproof_l_def(auto fi, auto op);
[[nodiscard]] AlVal xa_air_wproof_imm_p(auto op, auto k);
[[nodiscard]] AlVal xa_air_wproof_l_subtag_edge_p(auto fi, auto p, auto b, auto x);
[[nodiscard]] AlVal xa_air_wproof_l_fix_eds_p(auto fi, auto eds, auto j);
[[nodiscard]] AlVal xa_air_wproof_l_fix_def_p(auto ins);
[[nodiscard]] AlVal xa_air_wproof_l_noovf_at(auto fi, auto flag, auto b, auto steps);
[[nodiscard]] AlVal xa_air_wproof_l_false_edge_p(auto fi, auto p, auto b, auto flag);
[[nodiscard]] AlVal xa_air_wproof_nf_scale_ts(auto ts, auto k, auto c0, auto acc);
[[nodiscard]] AlVal xa_air_wproof_l_ev(auto fi, auto op, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_l_eval_mul(auto fi, auto a, auto b, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_l_eval_param(auto fi, auto r, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_l_eval_eds(auto fi, auto eds, auto j, auto fuel, auto acc, auto first);
[[nodiscard]] AlVal xa_air_wproof_l_ieval(auto fi, auto op, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_l_ieval_add(auto fi, auto o, auto args0, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_l_ieval_mul(auto fi, auto args, auto fuel);
[[nodiscard]] AlVal xa_air_wproof_small_nf_p(auto e);
[[nodiscard]] AlVal xa_air_wproof_small_ts_p(auto ts, auto acc);
[[nodiscard]] AlVal xa_air_wproof_l_cond_rels(auto fi, auto c_op, auto truth);
[[nodiscard]] AlVal xa_air_wproof_l_join_rels(auto fi, auto r, auto truth);
[[nodiscard]] AlVal xa_air_wproof_l_join_eds(auto fi, auto eds, auto j, auto truth, auto acc, auto first);
[[nodiscard]] AlVal xa_air_wproof_l_cmp_rels(auto fi0, auto ins, auto truth);
[[nodiscard]] AlVal xa_air_wproof_l_diff_rel(auto ea, auto eb);
[[nodiscard]] AlVal xa_air_wproof_l_ctor_rel(auto fi, auto r);
[[nodiscard]] AlVal xa_air_wproof_calls_of(auto fn);
[[nodiscard]] AlVal xa_air_wproof_attr_tail(auto attrs, auto k);
[[nodiscard]] AlVal xa_air_wproof_names_set(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_wproof_l_has_blks(auto blocks, auto b, auto nb, auto ws);
[[nodiscard]] AlVal xa_air_wproof_l_has_insts(auto insts, auto i, auto n, auto ws);
[[nodiscard]] AlVal xa_air_wproof_u2_insts(auto insts, auto i, auto fname, auto ws, auto acc);
[[nodiscard]] AlVal xa_air_wproof_triples_insts(auto insts, auto i, auto acc);
[[nodiscard]] AlVal xa_air_wproof_verify_xmod(auto fns, auto tm, auto errs);
[[nodiscard]] AlVal xa_air_wproof_cert_left_p(auto ps);
[[nodiscard]] AlVal xa_air_wproof_cert_in_p(auto fs);
[[nodiscard]] AlVal xa_air_wproof_noesc_p(auto fi, auto b, auto insts, auto k, auto i);
[[nodiscard]] AlVal xa_air_wproof_esc_p(auto ops, auto b, auto subst);
[[nodiscard]] std::vector<AlVal> xa_air_wproof_succs_v(auto preds, int64_t b, int64_t nb, std::vector<AlVal> sm);
[[nodiscard]] AlVal xa_air_wproof_kf_p(auto fi, auto own, auto q, auto j, auto p, auto upto);
[[nodiscard]] AlVal xa_air_wproof_join_args(auto fi, auto r);
[[nodiscard]] AlVal xa_air_wproof_nth_args(auto eds, auto j, auto acc);
[[nodiscard]] AlVal xa_air_wproof_def_pos(auto fi, auto r);
[[nodiscard]] AlVal xa_air_wproof_dst_idx(auto insts, auto i, auto r);
[[nodiscard]] AlVal xa_air_wproof_dsts_have_p(auto ds, auto r);
[[nodiscard]] AlVal xa_air_wproof_ops_kf_p(auto fi, auto lvl, auto ops, auto b, auto i);
[[nodiscard]] AlVal xa_air_wproof_poss_kf_p(auto fi, auto own, auto as, auto b, auto i);
[[nodiscard]] AlVal xa_air_wproof_shape_p(auto cn);
[[nodiscard]] AlVal xa_air_wproof_any_shape_p(auto fs);
[[nodiscard]] AlVal xa_air_wproof_cooked(auto fs, auto acc);
[[nodiscard]] AlVal xa_air_wproof_obj_atoms(auto fi, auto r);
[[nodiscard]] AlVal xa_air_wproof_alloc_atoms(auto fi, auto r, auto xop);
[[nodiscard]] AlVal xa_air_wproof_store_atoms(auto fi, auto insts, auto i, auto n, auto x, auto acc);
[[nodiscard]] AlVal xa_air_wproof_drop_pfx(auto as, auto pfx, auto acc);
[[nodiscard]] AlVal xa_air_wproof_uses_p(auto args, auto x);
[[nodiscard]] AlVal xa_air_wproof_vec_count(auto as);
[[nodiscard]] AlVal xa_air_wproof_atom_tail(auto as, auto pfx);
[[nodiscard]] AlVal xa_air_wproof_atom_mem_p(auto a, auto as);
[[nodiscard]] AlVal xa_air_wproof_eq_atom(auto fi, auto probe, auto konst, auto r);
[[nodiscard]] AlVal xa_air_wproof_probe(auto fi, auto op, auto r);

/// Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8).
[[nodiscard]] AlVal xa_air_h2l_tvec_kind_str(auto ek) {
  if (al_eq(ek, al_sym("f64"))) {
    return "f64-vec";
  } else if (al_eq(ek, al_sym("f32"))) {
    return "f32-vec";
  } else if (al_eq(ek, al_sym("i64"))) {
    return "i64-vec";
  } else if (al_eq(ek, al_sym("i32"))) {
    return "i32-vec";
  } else if (al_eq(ek, al_sym("u8"))) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8).
[[nodiscard]] AlVal xa_air_h2l_tvec_subtag(auto ek) {
  if (al_eq(ek, al_sym("f64"))) {
    return int64_t{56};
  } else if (al_eq(ek, al_sym("f32"))) {
    return int64_t{88};
  } else if (al_eq(ek, al_sym("i64"))) {
    return int64_t{136};
  } else if (al_eq(ek, al_sym("i32"))) {
    return int64_t{184};
  } else if (al_eq(ek, al_sym("u8"))) {
    return int64_t{248};
  } else {
    return int64_t{0};
  }
}

/// Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8).
[[nodiscard]] AlVal xa_air_h2l_tvec_scale(auto ek) {
  if (al_eq(ek, al_sym("f64")) || al_eq(ek, al_sym("i64"))) {
    return int64_t{8};
  } else if (al_eq(ek, al_sym("f32")) || al_eq(ek, al_sym("i32"))) {
    return int64_t{4};
  } else {
    return int64_t{1};
  }
}

/// Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8).
[[nodiscard]] AlVal xa_air_h2l_tvec_ety(auto ek) {
  if (al_eq(ek, al_sym("f64"))) {
    return "f64";
  } else if (al_eq(ek, al_sym("f32"))) {
    return "f32";
  } else if (al_eq(ek, al_sym("i64"))) {
    return "i64";
  } else if (al_eq(ek, al_sym("i32"))) {
    return "i32";
  } else {
    return "i8";
  }
}

/// True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32).
[[nodiscard]] AlVal xa_air_h2l_tvec_float_p(auto ek) {
  return (al_eq(ek, al_sym("f64")) || al_eq(ek, al_sym("f32")));
}

/// Packed vector kind tag for certified affine FBIP setter routine name, else nil.
[[nodiscard]] AlVal xa_air_h2l_packed_set_kind(auto cname) {
  if (al_equal(cname, "rt_fbip_i64_vec_set")) {
    return al_sym("i64");
  } else if (al_equal(cname, "rt_fbip_f64_vec_set")) {
    return al_sym("f64");
  } else if (al_equal(cname, "rt_fbip_i32_vec_set")) {
    return al_sym("i32");
  } else if (al_equal(cname, "rt_fbip_f32_vec_set")) {
    return al_sym("f32");
  } else if (al_equal(cname, "rt_fbip_u8_vec_set")) {
    return al_sym("u8");
  } else {
    return nullptr;
  }
}

/// Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil.
[[nodiscard]] AlVal xa_air_h2l_tvec_len_kind(auto cname) {
  if (al_equal(cname, "rt_b_i64_vec_len")) {
    return "i64-vec";
  } else if (al_equal(cname, "rt_b_f64_vec_len")) {
    return "f64-vec";
  } else if (al_equal(cname, "rt_b_i32_vec_len")) {
    return "i32-vec";
  } else if (al_equal(cname, "rt_b_f32_vec_len")) {
    return "f32-vec";
  } else if (al_equal(cname, "rt_b_u8_vec_len")) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
/// typed vector reader or `at` on a vector of known typed-vector kind, else nil.
[[nodiscard]] AlVal xa_air_h2l_tvec_ref_kind(auto cname, auto args, auto orig_args, auto dsts, auto attrs, auto kmap, auto valtbl) {
  if (!((al_equal(cname, "rt_b_at") ||
      al_equal(cname, "rt_b_f64_vec_ref") ||
      al_equal(cname, "rt_b_i64_vec_ref") ||
      al_equal(cname, "rt_b_i32_vec_ref") ||
      al_equal(cname, "rt_b_f32_vec_ref") ||
      al_equal(cname, "rt_b_u8_vec_ref")) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    (!(al_is_null(al_nth(int64_t{0}, al_head(dsts))))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl), "val") &&
    al_equal(xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl), "val"))) {
    return nullptr;
  } else if (al_equal(cname, "rt_b_f64_vec_ref")) {
    return al_sym("f64");
  } else if (al_equal(cname, "rt_b_f32_vec_ref")) {
    return al_sym("f32");
  } else if (al_equal(cname, "rt_b_i64_vec_ref")) {
    return al_sym("i64");
  } else if (al_equal(cname, "rt_b_i32_vec_ref")) {
    return al_sym("i32");
  } else if (al_equal(cname, "rt_b_u8_vec_ref")) {
    return al_sym("u8");
  } else {
    const auto ak1h = xa_air_v_get_attr(attrs, "k1");
    const auto ak1 = al_if(al_is_null(ak1h), [&]() { return nullptr; }, [&]() { return al_tail(ak1h); });
    if (al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f64-vec"))) {
      return al_sym("f64");
    } else if (al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "f32-vec"))) {
      return al_sym("f32");
    } else if (al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "i64-vec"))) {
      return al_sym("i64");
    } else if (al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "i32-vec"))) {
      return al_sym("i32");
    } else if (al_truthy(xa_air_h2l_arg_kind_p(int64_t{1}, ak1, orig_args, args, kmap, "u8-vec"))) {
      return al_sym("u8");
    } else {
      return nullptr;
    }
  }
}

/// True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
/// lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
[[nodiscard]] AlVal xa_air_h2l_tvec_bits_idx_p(auto ek) {
  return (xa_air_h2l_tvec_scale(ek) == int64_t{8});
}

/// Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
/// `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_load_raw(auto ek, auto x_op, auto ui_op, auto const_k, auto st) {
  const auto ety = xa_air_h2l_tvec_ety(ek);
  const auto sc = xa_air_h2l_tvec_scale(ek);
  if (!al_is_null(const_k)) {
    return xa_air_h2l_emit_fresh(
      ety,
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), ety),
        x_op,
        al_list(al_sym("imm-i"), al_fx_add(int64_t{11}, al_fx_mul(sc, const_k)))
      ),
      st
    );
  } else {
    return xa_air_h2l_emit_fresh(
      ety,
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), ety),
        x_op,
        ui_op,
        al_list(
          al_sym("imm-i"),
          al_if((sc == int64_t{8}), [&]() { return int64_t{1}; }, [&]() { return sc; })
        ),
        al_list(al_sym("imm-i"), int64_t{11})
      ),
      st
    );
  }
}

/// Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
/// against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
/// `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
/// overflow branch.
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st) {
  if (al_truthy(inb) &&
    al_truthy(known) &&
    (!al_is_null(const_k)) &&
    ((!(al_eq(ek, al_sym("i64")))) || al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))))) {
    const auto er = xa_air_h2l_tvec_load_raw(ek, x_op, nullptr, const_k, st);
    if (al_eq(ek, al_sym("i64"))) {
      return xa_word_u64_put_map(dst, al_head(er), true, al_tail(er));
    } else if (al_eq(ek, al_sym("f64"))) {
      return al_tail(xa_air_h2l_box_f64_to(al_head(er), dst, facts, attrs, al_tail(er)));
    } else if (al_eq(ek, al_sym("f32"))) {
      const auto wr = xa_air_h2l_emit_fresh(
        "f64",
        "l.cvt.f64.f32",
        al_list(al_list(al_sym("var"), al_head(er))),
        al_tail(er)
      );
      return al_tail(xa_air_h2l_box_f64_to(al_head(wr), dst, facts, attrs, al_tail(wr)));
    } else {
      const auto extop = (al_eq(ek, al_sym("u8")) ? "l.zext" : "l.sext");
      const auto xr = xa_air_h2l_emit_fresh(
        "i64",
        extop,
        al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(er))),
        al_tail(er)
      );
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(xr)
      );
      return xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.fix.word",
        al_list(al_list(al_sym("var"), al_head(sr))),
        al_list(al_list("tag0", true)),
        al_tail(sr)
      );
    }
  } else {
    return xa_air_h2l_emit_tvec_ref_chk(
      ek,
      rtn,
      x_op,
      i_op,
      known,
      const_k,
      known_fix,
      inb,
      dst,
      facts,
      attrs,
      st
    );
  }
}

/// Finish the checked element read once the raw lane value `er` has been loaded.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_ref_finish(auto ek, auto rtn, auto x_op, auto i_op, auto er, auto sblk, auto jblk, auto src, auto dst, auto facts, auto attrs, auto st) {
  if (al_truthy(xa_air_h2l_tvec_float_p(ek))) {
    const auto fr = [&]() -> AlVal {
      if (al_eq(ek, al_sym("f32"))) {
        return xa_air_h2l_emit_fresh(
          "f64",
          "l.cvt.f64.f32",
          al_list(al_list(al_sym("var"), al_head(er))),
          st
        );
      } else {
        return al_cons(al_head(er), st);
      }
    }();
    const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(fr)), src), al_tail(fr));
    const auto st5 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st4);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), x_op, i_op),
      st5
    );
    const auto uvr = xa_air_h2l_emit_fresh(
      "f64",
      "call.rt",
      al_list(
        al_list(al_sym("imm-sym"), "rt_f64_unbox"),
        al_list(al_sym("var"), al_head(svr))
      ),
      al_tail(svr)
    );
    const auto st6 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(uvr)), src),
      al_tail(uvr)
    );
    const auto fvr = xa_air_h2l_fresh_val(st6);
    const auto st7 = xa_air_h2l_open_blk(
      jblk,
      al_list(al_list(al_head(fvr), "f64", nullptr)),
      nullptr,
      al_tail(fvr)
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(fvr), dst, facts, attrs, st7));
  } else if (al_eq(ek, al_sym("i32")) || al_eq(ek, al_sym("u8"))) {
    const auto extop = (al_eq(ek, al_sym("u8")) ? "l.zext" : "l.sext");
    const auto xr = xa_air_h2l_emit_fresh(
      "i64",
      extop,
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(er))),
      st
    );
    const auto sxr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(xr)
    );
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sxr))),
      al_list(al_list("tag0", true)),
      al_tail(sxr)
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st6 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st5);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), x_op, i_op),
      st6
    );
    const auto st7 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st7);
  } else {
    const auto sxv = xa_air_h2l_fresh_val(st);
    const auto ovv = xa_air_h2l_fresh_val(al_tail(sxv));
    const auto s1 = xa_air_h2l_emit(
      al_list(al_list(al_head(sxv), "i64"), al_list(al_head(ovv), "b1")),
      "l.mul.ovf",
      al_list(al_list(al_sym("var"), al_head(er)), al_list(al_sym("imm-i"), int64_t{8})),
      nullptr,
      al_tail(ovv)
    );
    const auto bro = xa_air_h2l_fresh_blk(s1);
    const auto st4 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(bro);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(ovv), sblk, nullptr, al_head(bro), nullptr, src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(bro), nullptr, nullptr, _x_th_2);
    }();
    const auto fwr = xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sxv))),
      al_list(al_list("tag0", true)),
      st4
    );
    const auto st5 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fwr)), src),
      al_tail(fwr)
    );
    const auto st6 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st5);
    const auto svr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rtn), x_op, i_op),
      st6
    );
    const auto st7 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
      al_tail(svr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st7);
  }
}

/// Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
/// `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_chk(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st) {
  if (al_truthy(xa_air_h2l_tvec_trap_p(ek, rtn, known, attrs, dst, st))) {
    return xa_air_h2l_emit_tvec_ref_trap(
      ek,
      rtn,
      x_op,
      i_op,
      known,
      const_k,
      known_fix,
      inb,
      dst,
      facts,
      attrs,
      st
    );
  } else {
    return xa_air_h2l_emit_tvec_ref_join(
      ek,
      rtn,
      x_op,
      i_op,
      known,
      const_k,
      known_fix,
      inb,
      dst,
      facts,
      attrs,
      st
    );
  }
}

/// True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
/// receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
/// `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_trap_p(auto ek, auto rtn, auto known, auto attrs, auto dst, auto st) {
  return al_and(
    al_or(
      (!(al_eq(ek, al_sym("i64")))),
      [&]() -> AlVal {
        return al_or(
          (!(al_is_null(xa_air_v_get_attr(attrs, "fxuse")))),
          [&]() -> AlVal {
            return xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st));
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_or(known, [&]() -> AlVal { return (!(al_equal(rtn, "rt_b_at"))); });
    }
  );
}

/// Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
/// error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
/// An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
/// comparison: the receiver and fixnum index checks stay.
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_trap(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brg = xa_air_h2l_fresh_blk(st);
  const auto gblk = al_head(brg);
  const auto bce = al_or(
    al_and(inb, [&]() -> AlVal { return (!al_is_null(const_k)); }),
    [&]() -> AlVal {
      return al_and(al_eq(inb, al_sym("var")), [&]() -> AlVal { return known_fix; });
    }
  );
  const auto brt = al_if(al_truthy(bce), [&]() { return al_cons(nullptr, al_tail(brg)); }, [&]() { return xa_air_h2l_ensure_type_trap_blk("bounds", src, al_tail(brg)); });
  const auto tblk = al_head(brt);
  const auto st1 = al_if(al_truthy(known), [&]() { return al_tail(brt); }, [&]() { return xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), gblk, src, al_tail(brt)); });
  const auto st2 = al_if(((!al_is_null(const_k)) || al_truthy(known_fix)), [&]() { return st1; }, [&]() { return xa_air_h2l_emit_fix_guard(i_op, tblk, src, st1); });
  const auto cr = [&]() -> AlVal {
    if (al_is_null(const_k) && al_eq(inb, al_sym("var"))) {
      return xa_air_h2l_tvec_vidx_inb(ek, i_op, src, st2);
    } else if (al_is_null(const_k)) {
      return xa_air_h2l_tvec_vidx_chk(ek, x_op, i_op, tblk, src, st2);
    } else if (!al_truthy(inb)) {
      return xa_air_h2l_tvec_cidx_chk(const_k, x_op, tblk, src, st2);
    } else if (al_truthy(known)) {
      return nullptr;
    } else {
      const auto brl = xa_air_h2l_fresh_blk(st2);
      return al_cons(al_head(brl), al_cons(nullptr, xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_head(brl), nullptr, src), al_tail(brl))));
    }
  }();
  const auto st3 = [&]() -> AlVal {
    if (al_is_null(cr)) {
      return st2;
    } else {
      const auto s0 = al_if(al_truthy(bce), [&]() { return al_tail(al_tail(cr)); }, [&]() { return xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, al_tail(al_tail(cr))); });
      const auto s1 = al_if(al_truthy(known), [&]() { return s0; }, [&]() { return xa_air_h2l_tvec_emit_trap_blk(gblk, rtn, x_op, i_op, src, s0); });
      return xa_air_h2l_open_blk(
        al_head(cr),
        al_if(al_is_null(al_nth(int64_t{1}, cr)), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_nth(int64_t{1}, cr), "i64", nullptr)); }),
        nullptr,
        s1
      );
    }
  }();
  const auto ui_op = al_if(((!al_is_null(cr)) && (!(al_is_null(al_nth(int64_t{1}, cr))))), [&]() { return al_list(al_sym("var"), al_nth(int64_t{1}, cr)); }, [&]() { return nullptr; });
  const auto er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3);
  return xa_air_h2l_tvec_ref_finish_tr(ek, er, dst, facts, attrs, al_tail(er));
}

/// Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
/// enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
/// passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_vidx_chk(auto ek, auto x_op, auto i_op, auto tblk, auto src, auto st) {
  const auto bits_p = xa_air_h2l_tvec_bits_idx_p(ek);
  const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st);
  const auto sr = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return wir;
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(wir)
      );
    }
  }();
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(sr)
  );
  const auto l8r = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(lr)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(lr)
      );
    } else {
      return lr;
    }
  }();
  const auto cr = xa_air_h2l_emit_fresh(
    "b1",
    "l.ult",
    al_list(al_list(al_sym("var"), al_head(sr)), al_list(al_sym("var"), al_head(l8r))),
    al_tail(l8r)
  );
  const auto brl = xa_air_h2l_fresh_blk(al_tail(cr));
  const auto brn = xa_air_h2l_fresh_blk(al_tail(brl));
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(brn);
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(
        al_head(cr),
        al_head(brl),
        al_list(al_head(sr)),
        al_head(brn),
        nullptr,
        src
      ),
      _x_th_1
    );
    return xa_air_h2l_open_blk(al_head(brn), nullptr, al_list("cold"), _x_th_2);
  }();
  const auto ur = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
        st1
      );
    } else {
      return al_cons(al_head(sr), st1);
    }
  }();
  const auto ar = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(ur)), al_list(al_sym("var"), al_head(lr))),
    al_tail(ur)
  );
  const auto c2r = xa_air_h2l_emit_fresh(
    "b1",
    "l.ult",
    al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("var"), al_head(lr))),
    al_tail(ar)
  );
  const auto pxr = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(ar)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(c2r)
      );
    } else {
      return al_cons(al_head(ar), al_tail(c2r));
    }
  }();
  const auto st2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(
      al_head(c2r),
      al_head(brl),
      al_list(al_head(pxr)),
      tblk,
      nullptr,
      src
    ),
    al_tail(pxr)
  );
  const auto pr = xa_air_h2l_fresh_val(st2);
  return al_cons(al_head(brl), al_cons(al_head(pr), al_tail(pr)));
}

/// Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
/// for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
/// `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_vidx_inb(auto ek, auto i_op, auto src, auto st) {
  const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st);
  const auto sr = [&]() -> AlVal {
    if (al_truthy(xa_air_h2l_tvec_bits_idx_p(ek))) {
      return wir;
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(wir)
      );
    }
  }();
  const auto brl = xa_air_h2l_fresh_blk(al_tail(sr));
  const auto st1 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(brl), al_list(al_head(sr)), src),
    al_tail(brl)
  );
  const auto pr = xa_air_h2l_fresh_val(st1);
  return al_cons(al_head(brl), al_cons(al_head(pr), al_tail(pr)));
}

/// Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
/// returns `(load-blk nil . st)`.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_cidx_chk(auto const_k, auto x_op, auto tblk, auto src, auto st) {
  const auto lr = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
    st
  );
  const auto cr = xa_air_h2l_emit_fresh(
    "b1",
    "l.ult",
    al_list(al_list(al_sym("imm-i"), const_k), al_list(al_sym("var"), al_head(lr))),
    al_tail(lr)
  );
  const auto brl = xa_air_h2l_fresh_blk(al_tail(cr));
  return al_cons(al_head(brl), al_cons(nullptr, xa_air_h2l_close_blk(
    xa_air_h2l_br_term(al_head(cr), al_head(brl), nullptr, tblk, nullptr, src),
    al_tail(brl)
  )));
}

/// Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_emit_trap_blk(auto tblk, auto rtn, auto x_op, auto i_op, auto src, auto st) {
  return xa_air_h2l_close_trap_call(
    rtn,
    x_op,
    i_op,
    src,
    xa_air_h2l_open_blk(tblk, nullptr, al_list("cold"), st)
  );
}

/// Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
/// returns), then `unreachable`. Shared by the typed-vector and string reads.
[[nodiscard]] AlVal xa_air_h2l_close_trap_call(auto rtn, auto x_op, auto i_op, auto src, auto st) {
  const auto cr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), rtn), x_op, i_op),
    st
  );
  return xa_air_h2l_close_blk(xa_air_mk_term("unreachable", nullptr, src, nullptr), al_tail(cr));
}

/// Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
/// fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
// local
[[nodiscard]] AlVal xa_air_h2l_tvec_ref_finish_tr(auto ek, auto er, auto dst, auto facts, auto attrs, auto st) {
  if (al_eq(ek, al_sym("f64"))) {
    return al_tail(xa_air_h2l_box_f64_to(al_head(er), dst, facts, attrs, st));
  } else if (al_eq(ek, al_sym("f32"))) {
    const auto wr = xa_air_h2l_emit_fresh(
      "f64",
      "l.cvt.f64.f32",
      al_list(al_list(al_sym("var"), al_head(er))),
      st
    );
    return al_tail(xa_air_h2l_box_f64_to(al_head(wr), dst, facts, attrs, al_tail(wr)));
  } else if (al_eq(ek, al_sym("i64")) && al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st)))) {
    return xa_word_u64_put_map(dst, al_head(er), true, st);
  } else if (al_eq(ek, al_sym("i64"))) {
    const auto src = xa_air_h2l_st_src(st);
    const auto brt = xa_air_h2l_ensure_type_trap_blk("int", src, st);
    const auto itblk = al_head(brt);
    const auto sxv = xa_air_h2l_fresh_val(al_tail(brt));
    const auto ovv = xa_air_h2l_fresh_val(al_tail(sxv));
    const auto s1 = xa_air_h2l_emit(
      al_list(al_list(al_head(sxv), "i64"), al_list(al_head(ovv), "b1")),
      "l.mul.ovf",
      al_list(al_list(al_sym("var"), al_head(er)), al_list(al_sym("imm-i"), int64_t{8})),
      nullptr,
      al_tail(ovv)
    );
    const auto bro = xa_air_h2l_fresh_blk(s1);
    const auto s2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ovv), itblk, nullptr, al_head(bro), nullptr, src),
      al_tail(bro)
    );
    const auto s3 = xa_air_h2l_finish_local_trap_blk("int", itblk, src, s2);
    const auto s4 = xa_air_h2l_open_blk(al_head(bro), nullptr, nullptr, s3);
    const auto s5 = xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sxv))),
      al_list(al_list("tag0", true)),
      s4
    );
    return xa_air_h2l_st_set_kinds(
      s5,
      xa_sb_put(dst, "fix", xa_air_h2l_st_kmap(s5)),
      xa_air_h2l_st_dkmap(s5)
    );
  } else {
    const auto xr = xa_air_h2l_emit_fresh(
      "i64",
      (al_eq(ek, al_sym("u8")) ? "l.zext" : "l.sext"),
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(er))),
      st
    );
    const auto sr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(xr)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sr))),
      al_list(al_list("tag0", true)),
      al_tail(sr)
    );
  }
}

/// Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
/// failing check calls `rtn` in one cold block that rejoins the fast path's result.
[[nodiscard]] AlVal xa_air_h2l_emit_tvec_ref_join(auto ek, auto rtn, auto x_op, auto i_op, auto known, auto const_k, auto known_fix, auto inb, auto dst, auto facts, auto attrs, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto brs = xa_air_h2l_fresh_blk(st);
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto st1 = al_if(al_truthy(known), [&]() { return al_tail(brj); }, [&]() { return xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), sblk, src, al_tail(brj)); });
  const auto st2 = al_if(((!al_is_null(const_k)) || al_truthy(known_fix)), [&]() { return st1; }, [&]() { return xa_air_h2l_emit_fix_guard(i_op, sblk, src, st1); });
  const auto bits_p = al_and(al_is_null(const_k), [&]() -> AlVal { return xa_air_h2l_tvec_bits_idx_p(ek); });
  const auto uir = [&]() -> AlVal {
    if (!al_is_null(const_k)) {
      return al_cons(al_list(al_sym("imm-i"), const_k), st2);
    } else {
      const auto wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(i_op), st2);
      const auto sr = [&]() -> AlVal {
        if (al_truthy(bits_p)) {
          return wir;
        } else {
          return xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            al_list(al_list(al_sym("var"), al_head(wir)), al_list(al_sym("imm-i"), int64_t{3})),
            al_tail(wir)
          );
        }
      }();
      return al_cons(al_list(al_sym("var"), al_head(sr)), al_tail(sr));
    }
  }();
  const auto ui_op = al_head(uir);
  const auto bce = al_or(
    al_and(inb, [&]() -> AlVal { return (!al_is_null(const_k)); }),
    [&]() -> AlVal {
      return al_eq(inb, al_sym("var"));
    }
  );
  const auto st3 = [&]() -> AlVal {
    if (al_truthy(bce)) {
      return al_tail(uir);
    } else {
      const auto lr0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        al_list(al_list(al_sym("imm-type"), "i64"), x_op, al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(uir)
      );
      const auto lr = [&]() -> AlVal {
        if (al_truthy(bits_p)) {
          return xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            al_list(al_list(al_sym("var"), al_head(lr0)), al_list(al_sym("imm-i"), int64_t{3})),
            al_tail(lr0)
          );
        } else {
          return lr0;
        }
      }();
      const auto bndr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        al_list(ui_op, al_list(al_sym("var"), al_head(lr))),
        al_tail(lr)
      );
      const auto brf = xa_air_h2l_fresh_blk(al_tail(bndr));
      [[maybe_unused]] const auto _x_th_1 = al_tail(brf);
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(bndr), al_head(brf), nullptr, sblk, nullptr, src),
        _x_th_1
      );
      return xa_air_h2l_open_blk(al_head(brf), nullptr, nullptr, _x_th_2);
    }
  }();
  const auto er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3);
  return xa_air_h2l_tvec_ref_finish(
    ek,
    rtn,
    x_op,
    i_op,
    er,
    sblk,
    jblk,
    src,
    dst,
    facts,
    attrs,
    al_tail(er)
  );
}

/// Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
/// `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
// local
[[nodiscard]] AlVal xa_air_h2l_emit_packed_set_store(auto ek, auto v, auto i_var, auto x, auto known_x, auto fail, auto src, auto st) {
  const auto ty = xa_air_h2l_tvec_ety(ek);
  const auto sc0 = xa_air_h2l_tvec_scale(ek);
  const auto sc = al_if((sc0 == int64_t{8}), [&]() { return int64_t{1}; }, [&]() { return sc0; });
  if (al_truthy(xa_air_h2l_tvec_float_p(ek))) {
    const auto fr = xa_air_h2l_unbox_f64_chk(x, known_x, fail, src, st);
    const auto lane = [&]() -> AlVal {
      if (al_eq(ek, al_sym("f32"))) {
        return xa_air_h2l_emit_fresh(
          "f32",
          "l.cvt.f32.f64",
          al_list(al_list(al_sym("var"), al_head(fr))),
          al_tail(fr)
        );
      } else {
        return fr;
      }
    }();
    return xa_air_h2l_emit_facts(
      nullptr,
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), ty),
        v,
        al_list(al_sym("var"), i_var),
        al_list(al_sym("imm-i"), sc),
        al_list(al_sym("imm-i"), int64_t{11}),
        al_list(al_sym("var"), al_head(lane))
      ),
      nullptr,
      nullptr,
      al_tail(lane)
    );
  } else if (al_eq(ek, al_sym("i64")) &&
    al_eq(xa_air_v_op_tag(x), al_sym("var")) &&
    al_truthy(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st))) &&
    (!(al_is_null(xa_word_u64_lookup_signed(x, st))))) {
    return xa_air_h2l_emit_facts(
      nullptr,
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), ty),
        v,
        al_list(al_sym("var"), i_var),
        al_list(al_sym("imm-i"), sc),
        al_list(al_sym("imm-i"), int64_t{11}),
        al_list(al_sym("var"), xa_word_u64_lookup_signed(x, st))
      ),
      nullptr,
      nullptr,
      st
    );
  } else {
    const auto s6 = al_if(al_truthy(known_x), [&]() { return st; }, [&]() { return xa_air_h2l_emit_fix_guard(x, fail, src, st); });
    const auto xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x), s6);
    const auto raw = xa_air_h2l_emit_fresh(
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(xw)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(xw)
    );
    const auto lane = [&]() -> AlVal {
      if (al_eq(ek, al_sym("u8"))) {
        const auto ok = xa_air_h2l_guard(
          "l.ule",
          al_list(al_list(al_sym("var"), al_head(raw)), al_list(al_sym("imm-i"), int64_t{255})),
          fail,
          src,
          al_tail(raw)
        );
        return xa_air_h2l_emit_fresh(
          "i8",
          "l.trunc",
          al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), al_head(raw))),
          ok
        );
      } else if (al_eq(ek, al_sym("i32"))) {
        [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_guard(
          "l.ge",
          al_list(
            al_list(al_sym("var"), al_head(raw)),
            al_list(al_sym("imm-i"), int64_t{-2147483648})
          ),
          fail,
          src,
          al_tail(raw)
        );
        [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_guard(
          "l.le",
          al_list(
            al_list(al_sym("var"), al_head(raw)),
            al_list(al_sym("imm-i"), int64_t{2147483647})
          ),
          fail,
          src,
          _x_th_1
        );
        return xa_air_h2l_emit_fresh(
          "i32",
          "l.trunc",
          al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), al_head(raw))),
          _x_th_2
        );
      } else {
        return raw;
      }
    }();
    return xa_air_h2l_emit_facts(
      nullptr,
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), ty),
        v,
        al_list(al_sym("var"), i_var),
        al_list(al_sym("imm-i"), sc),
        al_list(al_sym("imm-i"), int64_t{11}),
        al_list(al_sym("var"), al_head(lane))
      ),
      nullptr,
      nullptr,
      al_tail(lane)
    );
  }
}

/// Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
/// Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
/// current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
/// expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
/// lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
/// checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
/// and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
/// full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
[[nodiscard]] AlVal xa_air_h2l_emit_packed_set(auto ek, auto args, auto known_v, auto known_i, auto known_x, auto dst, auto st) {
  const auto v = al_nth(int64_t{1}, args);
  const auto idx = al_nth(int64_t{2}, args);
  const auto x = al_nth(int64_t{3}, args);
  const auto uv_x = al_if(al_truthy(xa_air_h2l_tvec_float_p(ek)), [&]() { return xa_air_h2l_lookup_unboxed_f64(x, st); }, [&]() { return nullptr; });
  const auto u64_x = [&]() -> AlVal {
    if (al_eq(ek, al_sym("i64")) &&
      al_eq(xa_air_v_op_tag(x), al_sym("var")) &&
      al_truthy(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st)))) {
      return xa_word_u64_lookup_signed(x, st);
    } else {
      return nullptr;
    }
  }();
  const auto bits_p = xa_air_h2l_tvec_bits_idx_p(ek);
  const auto src = xa_air_h2l_st_src(st);
  const auto slow = xa_air_h2l_fresh_blk(st);
  const auto fail = al_head(slow);
  const auto join = xa_air_h2l_fresh_blk(al_tail(slow));
  const auto sb = xa_air_h2l_emit_fresh(
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    al_tail(join)
  );
  const auto s0 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(sb)), al_list(al_sym("imm-i"), int64_t{2})),
    fail,
    src,
    al_tail(sb)
  );
  const auto s1 = al_if(al_truthy(known_v), [&]() { return s0; }, [&]() { return xa_air_h2l_emit_subtag_guard(v, xa_air_h2l_tvec_subtag(ek), fail, src, s0); });
  const auto vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(v), s1);
  const auto obj = xa_air_h2l_emit_fresh(
    "i64",
    "l.sub",
    al_list(al_list(al_sym("var"), al_head(vw)), al_list(al_sym("imm-i"), int64_t{5})),
    al_tail(vw)
  );
  const auto owner = xa_air_h2l_emit_fresh(
    "i64",
    "call.rt",
    al_list(
      al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"),
      al_list(al_sym("var"), al_head(obj))
    ),
    al_tail(obj)
  );
  const auto s3 = xa_air_h2l_guard(
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(owner)), al_list(al_sym("imm-i"), int64_t{0})),
    fail,
    src,
    al_tail(owner)
  );
  const auto s4 = al_if(al_truthy(known_i), [&]() { return s3; }, [&]() { return xa_air_h2l_emit_fix_guard(idx, fail, src, s3); });
  const auto iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(idx), s4);
  const auto i = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return iw;
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(al_list(al_sym("var"), al_head(iw)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(iw)
      );
    }
  }();
  const auto lenr0 = xa_air_h2l_emit_fresh(
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), v, al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(i)
  );
  const auto lenr = [&]() -> AlVal {
    if (al_truthy(bits_p)) {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(al_list(al_sym("var"), al_head(lenr0)), al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(lenr0)
      );
    } else {
      return lenr0;
    }
  }();
  const auto s5 = xa_air_h2l_guard(
    "l.ult",
    al_list(al_list(al_sym("var"), al_head(i)), al_list(al_sym("var"), al_head(lenr))),
    fail,
    src,
    al_tail(lenr)
  );
  const auto s7 = xa_air_h2l_emit_packed_set_store(
    ek,
    v,
    al_head(i),
    x,
    al_or(known_x, [&]() -> AlVal { return (!al_is_null(uv_x)); }),
    fail,
    src,
    s5
  );
  const auto s8 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(xa_air_v_op_arg1(v)), src),
    s7
  );
  const auto s9 = xa_air_h2l_open_blk(fail, nullptr, al_list("cold"), s8);
  const auto ret = [&]() -> AlVal {
    if (!al_is_null(uv_x)) {
      const auto bx = xa_air_h2l_box_f64_to(uv_x, nullptr, nullptr, nullptr, s9);
      return xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_nth(int64_t{0}, args), v, idx, al_list(al_sym("var"), al_head(bx))),
        al_tail(bx)
      );
    } else if (!al_is_null(u64_x)) {
      const auto bx = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_w1d_i64_to_val"), al_list(al_sym("var"), u64_x)),
        s9
      );
      return xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_nth(int64_t{0}, args), v, idx, al_list(al_sym("var"), al_head(bx))),
        al_tail(bx)
      );
    } else {
      return xa_air_h2l_emit_fresh("val", "call.rt", args, s9);
    }
  }();
  const auto s10 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(al_head(join), al_list(al_head(ret)), src),
    al_tail(ret)
  );
  return xa_air_h2l_open_blk(al_head(join), al_list(al_list(dst, "val", nullptr)), nullptr, s10);
}

/// Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name).
[[nodiscard]] AlVal xa_air_wproof_tbl_key() {
  return " wproof";
}

/// Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none.
[[nodiscard]] AlVal xa_air_wproof_tbl(auto dk) {
  if (al_is_null(dk)) {
    return nullptr;
  } else {
    return xa_sb_get_val(xa_air_wproof_tbl_key(), dk);
  }
}

/// Name of the guard-free twin of function `nm`.
[[nodiscard]] AlVal xa_air_wproof_twin_name(auto nm) {
  return al_cat("__air_u_", nm);
}

/// True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker.
[[nodiscard]] AlVal xa_air_wproof_worker_sym_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return (al_string_eq_at(s, int64_t{0}, "__air_u_") ||
        al_string_eq_at(s, int64_t{0}, "__air_lamu_"));
    }
  );
}

/// Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
/// unchecked f64 worker), else nil.
[[nodiscard]] AlVal xa_air_wproof_partner(auto s) {
  if (!al_is_str(s)) {
    return nullptr;
  } else if (al_string_eq_at(s, int64_t{0}, "__air_u_")) {
    return al_sub(s, int64_t{8}, al_len(s));
  } else if (al_string_eq_at(s, int64_t{0}, "__air_lamu_")) {
    return al_cat("__air_lam_", al_sub(s, int64_t{11}, al_len(s)));
  } else {
    return nullptr;
  }
}

/// True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept.
[[nodiscard]] AlVal xa_air_wproof_k_ok_p(auto n) {
  return xa_air_lin_ok_p(n);
}

/// True when `c` is a peer coefficient `1 <= C <= 2^16`.
[[nodiscard]] AlVal xa_air_wproof_c_ok_p(auto c) {
  return al_and(
    xa_air_lin_ok_p(c),
    [&]() -> AlVal {
      return ((c >= int64_t{1}) && (c <= int64_t{65536}));
    }
  );
}

/// Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
/// the passed smaller terms in reverse.
[[nodiscard]] AlVal xa_air_wproof_ins_term(auto k, auto c, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return xa_rev_prepend(acc, al_list(al_cons(k, c)));
  } else if (al_head(al_head(ts)) == k) {
    const auto nc = (c + al_tail(al_head(ts)));
    if (nc == int64_t{0}) {
      return xa_rev_prepend(acc, al_tail(ts));
    } else {
      return xa_rev_prepend(acc, al_cons(al_cons(k, nc), al_tail(ts)));
    }
  } else if (k < al_head(al_head(ts))) {
    return xa_rev_prepend(acc, al_cons(al_cons(k, c), ts));
  } else {
    return xa_air_wproof_ins_term(k, c, al_tail(ts), al_cons(al_head(ts), acc));
  }
}

/// Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
/// coefficient outside the Pillar C bound.
[[nodiscard]] AlVal xa_air_wproof_canon_loop(auto ts, auto ren, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto k0 = al_head(al_head(ts));
    const auto k = al_if(al_is_null(ren), [&]() { return k0; }, [&]() { return xa_sb_get_val(k0, ren); });
    const auto c = al_tail(al_head(ts));
    if ((!al_is_int(k)) || (!al_truthy(xa_air_lin_ok_p(c)))) {
      return al_sym("bad");
    } else {
      return xa_air_wproof_canon_loop(al_tail(ts), ren, xa_air_wproof_ins_term(k, c, acc, nullptr));
    }
  }
}

/// Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
/// `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
/// xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
[[nodiscard]] AlVal xa_air_wproof_lin_canon(auto e, auto ren) {
  if (al_is_null(e) || (!al_truthy(xa_air_lin_ok_p(al_head(e))))) {
    return nullptr;
  } else {
    const auto ts = xa_air_wproof_canon_loop(al_tail(e), ren, nullptr);
    if (al_eq(ts, al_sym("bad"))) {
      return nullptr;
    } else {
      return al_cons(al_head(e), ts);
    }
  }
}

/// Coefficient of `root` in the Pillar C term list `ts`, 0 when absent.
[[nodiscard]] AlVal xa_air_wproof_coef(auto root, auto ts) {
  if (al_is_null(ts)) {
    return int64_t{0};
  } else if (al_equal(al_head(al_head(ts)), root)) {
    return al_tail(al_head(ts));
  } else {
    return xa_air_wproof_coef(root, al_tail(ts));
  }
}

/// Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
/// position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
[[nodiscard]] AlVal xa_air_wproof_solve_terms(auto ts, auto r, auto sign, auto pos, auto i, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else if (al_equal(al_head(al_head(ts)), r)) {
    return xa_air_wproof_solve_terms(al_tail(ts), r, sign, pos, i, acc);
  } else {
    const auto j = xa_sb_get_val(al_head(al_head(ts)), pos);
    const auto c = (sign * al_tail(al_head(ts)));
    if ((!al_is_int(j)) || (j == i) || (!al_truthy(xa_air_wproof_c_ok_p(c)))) {
      return al_sym("bad");
    } else {
      return xa_air_wproof_solve_terms(
        al_tail(ts),
        r,
        sign,
        pos,
        i,
        xa_air_wproof_ins_term(j, c, acc, nullptr)
      );
    }
  }
}

/// Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
/// position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
/// `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
[[nodiscard]] AlVal xa_air_wproof_solve_at(auto d, auto r, auto i, auto pos) {
  const auto a = xa_air_wproof_coef(r, al_tail(d));
  if (!((a == int64_t{1}) || (a == int64_t{-1}))) {
    return nullptr;
  } else {
    const auto sign = ((a == int64_t{1}) ? int64_t{-1} : int64_t{1});
    const auto k = (sign * al_head(d));
    const auto cn = xa_air_wproof_solve_terms(al_tail(d), r, sign, pos, i, nullptr);
    if (al_eq(cn, al_sym("bad"))) {
      return nullptr;
    } else if (!al_truthy(xa_air_wproof_k_ok_p(k))) {
      return nullptr;
    } else if (al_is_null(cn) && (k < int64_t{0})) {
      return nullptr;
    } else if (xa_list_len(cn) > int64_t{4}) {
      return nullptr;
    } else {
      return al_cons(i, al_cons(k, cn));
    }
  }
}

/// Member test of a canonical `(I . canon)` fact in `fs`.
[[nodiscard]] AlVal xa_air_wproof_fact_mem_p(auto f, auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_head(fs), f)) {
    return true;
  } else {
    return xa_air_wproof_fact_mem_p(f, al_tail(fs));
  }
}

/// Facts of `a` that `b` also holds, in `a`'s order.
[[nodiscard]] AlVal xa_air_wproof_facts_and(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_fact_mem_p(al_head(a), b))) {
    return xa_air_wproof_facts_and(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_wproof_facts_and(al_tail(a), b, acc);
  }
}

/// True when every fact of `need` is in `have`.
[[nodiscard]] AlVal xa_air_wproof_facts_sub_p(auto need, auto have) {
  if (al_is_null(need)) {
    return true;
  } else if (al_truthy(xa_air_wproof_fact_mem_p(al_head(need), have))) {
    return xa_air_wproof_facts_sub_p(al_tail(need), have);
  } else {
    return nullptr;
  }
}

/// `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept).
[[nodiscard]] AlVal xa_air_wproof_facts_union(auto fs, auto xs) {
  if (al_is_null(xs) || (xa_list_len(fs) >= int64_t{16})) {
    return fs;
  } else if (al_truthy(xa_air_wproof_fact_mem_p(al_head(xs), fs))) {
    return xa_air_wproof_facts_union(fs, al_tail(xs));
  } else {
    return xa_air_wproof_facts_union(xa_append_fast(fs, al_list(al_head(xs))), al_tail(xs));
  }
}

/// Map from each argument root of `roots` (a list, position order) to its first position.
[[nodiscard]] AlVal xa_air_wproof_pos_map(auto roots, auto i, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else if (al_is_str(al_head(roots)) && (!(al_truthy(xa_sb_has_p(al_head(roots), acc))))) {
    return xa_air_wproof_pos_map(
      al_tail(roots),
      al_fx_add(i, int64_t{1}),
      xa_sb_put(al_head(roots), i, acc)
    );
  } else {
    return xa_air_wproof_pos_map(al_tail(roots), al_fx_add(i, int64_t{1}), acc);
  }
}

/// Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`.
[[nodiscard]] AlVal xa_air_wproof_solve_rel(auto d, auto rs, auto i, auto pos, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto f = al_if(al_is_str(al_head(rs)), [&]() { return xa_air_wproof_solve_at(d, al_head(rs), i, pos); }, [&]() { return nullptr; });
    return xa_air_wproof_solve_rel(
      d,
      al_tail(rs),
      al_fx_add(i, int64_t{1}),
      pos,
      al_if((al_is_null(f) || al_truthy(xa_air_wproof_fact_mem_p(f, acc))), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Facts every relation of `rels` gives the argument roots `roots` of one site.
[[nodiscard]] AlVal xa_air_wproof_solve_rels(auto rels, auto roots, auto pos, auto acc) {
  if (al_is_null(rels)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_solve_rels(
      al_tail(rels),
      roots,
      pos,
      xa_air_wproof_solve_rel(al_head(rels), roots, int64_t{0}, pos, acc)
    );
  }
}

/// True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly).
[[nodiscard]] AlVal xa_air_wproof_rel_eq_p(auto d1, auto d2) {
  if (al_is_null(d1) || al_is_null(d2)) {
    return nullptr;
  } else {
    const auto a = xa_air_lin_sub(d1, d2, int64_t{0});
    const auto b = xa_air_lin_sub(
      d1,
      xa_air_lin_sub(al_cons(int64_t{0}, nullptr), d2, int64_t{0}),
      int64_t{0}
    );
    return ((al_is_pair(a) && (al_head(a) == int64_t{0}) && al_is_null(al_tail(a))) ||
      (al_is_pair(b) && (al_head(b) == int64_t{0}) && al_is_null(al_tail(b))));
  }
}

/// Member test of relation `d` in `ds` (as the same equation).
[[nodiscard]] AlVal xa_air_wproof_rel_mem_p(auto d, auto ds) {
  if (al_is_null(ds)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_rel_eq_p(d, al_head(ds)))) {
    return true;
  } else {
    return xa_air_wproof_rel_mem_p(d, al_tail(ds));
  }
}

/// Relations of `a` that `b` also holds.
[[nodiscard]] AlVal xa_air_wproof_rels_and(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_rel_mem_p(al_head(a), b))) {
    return xa_air_wproof_rels_and(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_wproof_rels_and(al_tail(a), b, acc);
  }
}

/// `a` with each relation of `xs` it lacks appended, keeping at most 16 relations.
[[nodiscard]] AlVal xa_air_wproof_rels_union(auto a, auto xs) {
  if (al_is_null(xs) || (xa_list_len(a) >= int64_t{16})) {
    return a;
  } else if (al_is_null(al_head(xs)) ||
    al_is_null(al_tail(al_head(xs))) ||
    al_truthy(xa_air_wproof_rel_mem_p(al_head(xs), a))) {
    return xa_air_wproof_rels_union(a, al_tail(xs));
  } else {
    return xa_air_wproof_rels_union(xa_append_fast(a, al_list(al_head(xs))), al_tail(xs));
  }
}

/// Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
/// `("shape" S)` for a `shape` fact.
[[nodiscard]] AlVal xa_air_wproof_named_fact(auto cn, auto ps) {
  if (al_truthy(xa_air_wproof_shape_p(cn))) {
    return al_list("shape", al_nth(int64_t{1}, cn));
  } else {
    return al_cons("len-lin", al_cons(al_head(cn), xa_air_wproof_named_terms(al_tail(cn), ps, nullptr)));
  }
}

/// `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`.
[[nodiscard]] AlVal xa_air_wproof_named_terms(auto ts, auto ps, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_named_terms(
      al_tail(ts),
      ps,
      al_cons(al_list(al_tail(al_head(ts)), xa_air_v_param_name(al_nth(al_head(al_head(ts)), ps))), acc)
    );
  }
}

/// Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source).
[[nodiscard]] AlVal xa_air_wproof_subst_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto src = [&]() -> AlVal {
      if (al_equal(op, "h.refine") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_head(args));
      } else if (al_equal(op, "h.check") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_subst_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_str(src) && al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_sb_put(al_head(al_head(dsts)), src, acc); }, [&]() { return acc; })
    );
  }
}

/// Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification.
[[nodiscard]] AlVal xa_air_wproof_lenof_insts(auto insts, auto i, auto n, auto subst, auto valtbl, auto blocks, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto desc = xa_air_h2l_vs_desc(al_str(xa_air_inst_op(ins)), ins, subst, valtbl, blocks);
    const auto kt = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_tag_kt(al_head(desc)); });
    return xa_air_wproof_lenof_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      subst,
      valtbl,
      blocks,
      [&]() -> AlVal {
        if (al_is_null(kt)) {
          return acc;
        } else {
          return xa_sb_put(
            al_head(al_head(xa_air_inst_dsts(ins))),
            al_cons(al_nth(int64_t{1}, desc), kt),
            acc
          );
        }
      }()
    );
  }
}

/// `subst` over every block of `blocks` from index `b` (no length-read scan).
// local
[[nodiscard]] AlVal xa_air_wproof_scan_subst_blks(auto blocks, auto b, auto nb, auto subst) {
  if (b >= nb) {
    return subst;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_wproof_scan_subst_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_wproof_subst_insts(insts, int64_t{0}, al_len(insts), subst)
    );
  }
}

/// `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`.
// local
[[nodiscard]] AlVal xa_air_wproof_scan_lenof_blks(auto blocks, auto b, auto nb, auto valtbl, auto subst, auto lenof) {
  if (b >= nb) {
    return lenof;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_wproof_scan_lenof_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      subst,
      xa_air_wproof_lenof_insts(
        insts,
        int64_t{0},
        al_len(insts),
        subst,
        valtbl,
        blocks,
        lenof
      )
    );
  }
}

/// Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
/// substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
[[nodiscard]] AlVal xa_air_wproof_h_info(auto fn) {
  return xa_air_wproof_h_info_opts(fn, true, true);
}

/// Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil.
[[nodiscard]] AlVal xa_air_wproof_h_eval(auto fi, auto op) {
  return xa_air_lin_eval_stk(
    al_list(al_list(int64_t{1}, op, int64_t{0})),
    int64_t{0},
    nullptr,
    int64_t{0},
    al_at_c<3>(fi),
    al_at_c<2>(fi),
    al_at_c<1>(fi),
    al_at_c<4>(fi)
  );
}

/// True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields).
[[nodiscard]] AlVal xa_air_wproof_safe_rt_p(auto cn) {
  return al_or(
    al_equal(cn, "rt_b_len"),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_vs_tlen_rt_p(cn),
        [&]() -> AlVal {
          return al_or(
            al_equal(cn, "rt_b_add"),
            [&]() -> AlVal {
              return al_or(
                al_equal(cn, "rt_b_sub"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(cn, "rt_b_mul"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(cn, "rt_b_num_eq"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(cn, "rt_b_lt"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(cn, "rt_b_le"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(cn, "rt_b_gt"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(cn, "rt_b_ge"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(cn, "rt_b_at"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xa_air_h2l_vs_tref_rt_p(cn),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xa_air_wproof_make_rt_p(cn),
                                                    [&]() -> AlVal {
                                                      return (al_equal(cn, "rt_add2") ||
                                                        al_equal(cn, "rt_sub2") ||
                                                        al_equal(cn, "rt_mul2") ||
                                                        al_equal(cn, "rt_b_vec_ref") ||
                                                        al_equal(cn, "rt_b_f64_add") ||
                                                        al_equal(cn, "rt_b_f64_sub") ||
                                                        al_equal(cn, "rt_b_f64_mul") ||
                                                        al_equal(cn, "rt_b_f64_div") ||
                                                        al_equal(cn, "rt_acr_poll"));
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

/// True for a packed or plain vector constructor routine whose result has exactly its first argument's length.
[[nodiscard]] AlVal xa_air_wproof_make_rt_p(auto cn) {
  return (al_equal(cn, "rt_b_f64_vec_make") ||
    al_equal(cn, "rt_b_i64_vec_make") ||
    al_equal(cn, "rt_b_f32_vec_make") ||
    al_equal(cn, "rt_b_i32_vec_make") ||
    al_equal(cn, "rt_b_u8_vec_make"));
}

/// True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
/// runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
[[nodiscard]] AlVal xa_air_wproof_safe_inst_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto info = xa_air_op_info(op);
  if (al_equal(op, "call.rt")) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
          [&]() -> AlVal {
            return xa_air_wproof_safe_rt_p(al_str(xa_air_v_op_arg1(al_head(args))));
          }
        );
      }
    );
  } else if (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "h.mv.call")) {
    return nullptr;
  } else if (al_is_null(info)) {
    return nullptr;
  } else if (!(al_is_int(al_nth(int64_t{4}, info)))) {
    return nullptr;
  } else {
    return ((al_nth(int64_t{4}, info) & int64_t{2}) == int64_t{0});
  }
}

/// True when instructions `i..n-1` are all kill-free.
[[nodiscard]] AlVal xa_air_wproof_safe_insts_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_wproof_safe_inst_p(al_vec_ref(insts, i)))) {
    return xa_air_wproof_safe_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
/// exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
/// ordered comparisons give none).
[[nodiscard]] AlVal xa_air_wproof_h_cond_rels(auto fi, auto c_op, auto truth) {
  const auto ins = al_if((al_truthy(truth) && al_eq(xa_air_v_op_tag(c_op), al_sym("var"))), [&]() { return xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), al_at_c<2>(fi), al_at_c<1>(fi)); }, [&]() { return nullptr; });
  if (al_is_null(ins) ||
    (!(al_equal(al_str(xa_air_inst_op(ins)), "h.num.eq"))) ||
    (!(xa_list_len(xa_air_inst_args(ins)) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto ea = xa_air_wproof_h_eval(fi, al_nth(int64_t{0}, xa_air_inst_args(ins)));
    const auto eb = al_if(al_is_null(ea), [&]() { return nullptr; }, [&]() { return xa_air_wproof_h_eval(fi, al_nth(int64_t{1}, xa_air_inst_args(ins))); });
    const auto d = al_if(al_is_null(eb), [&]() { return nullptr; }, [&]() { return xa_air_lin_sub(ea, eb, int64_t{0}); });
    if (al_is_pair(d) && al_is_pair(al_tail(d))) {
      return al_list(d);
    } else {
      return nullptr;
    }
  }
}

/// Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
/// 't on the true target only, 'f on the false target only, else nil.
[[nodiscard]] AlVal xa_air_wproof_edge_truth(auto targs, auto bname) {
  if ((!(xa_list_len(targs) == int64_t{3})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))))) {
    return nullptr;
  } else {
    const auto tn = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
    const auto fname = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
    if (al_equal(tn, bname) && (!(al_equal(fname, bname)))) {
      return true;
    } else if (al_equal(fname, bname) && (!(al_equal(tn, bname)))) {
      return al_sym("f");
    } else {
      return nullptr;
    }
  }
}

/// Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
/// `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
/// length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
[[nodiscard]] AlVal xa_air_wproof_edge_rels(auto fi, auto p, auto x, auto lvl) {
  const auto blocks = al_at_c<1>(fi);
  const auto term = xa_air_blk_term(al_vec_ref(blocks, p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto tr = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(blocks, x))); }, [&]() { return nullptr; });
  const auto rs = [&]() -> AlVal {
    if (al_is_null(tr)) {
      return nullptr;
    } else if (al_truthy(lvl)) {
      return xa_air_wproof_l_cond_rels(fi, al_nth(int64_t{0}, targs), al_eq(tr, true));
    } else {
      return xa_air_wproof_h_cond_rels(fi, al_nth(int64_t{0}, targs), al_eq(tr, true));
    }
  }();
  if (al_is_pair(rs) &&
    al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, al_list(al_nth(int64_t{0}, targs)), p, int64_t{-1}))) {
    return rs;
  } else {
    return nullptr;
  }
}

/// Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
/// blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
/// predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
/// compared lengths may change before the branch).
[[nodiscard]] AlVal xa_air_wproof_preds_rels(auto fi, auto ps, auto x, auto ins, auto lvl, auto acc, auto first) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    if (!(al_has(ins, p))) {
      return al_sym("none");
    } else {
      const auto blk = al_vec_ref(al_at_c<1>(fi), p);
      const auto insts = xa_air_blk_insts(blk);
      const auto safe = xa_air_wproof_safe_insts_p(insts, int64_t{0}, al_len(insts));
      const auto out = al_if(al_truthy(safe), [&]() { return xa_air_wproof_rels_union(al_get(ins, p), xa_air_wproof_edge_rels(fi, p, x, lvl)); }, [&]() { return nullptr; });
      return xa_air_wproof_preds_rels(
        fi,
        al_tail(ps),
        x,
        ins,
        lvl,
        al_if(al_truthy(first), [&]() { return out; }, [&]() { return xa_air_wproof_rels_and(acc, out, nullptr); }),
        nullptr
      );
    }
  }
}

/// Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
/// the entry block and a block entered by an unwalked back edge start with none.
[[nodiscard]] AlVal xa_air_wproof_rels_walk(auto fi, auto rpo, auto lvl, auto ins) {
  if (al_is_null(rpo)) {
    return ins;
  } else {
    const auto x = al_head(rpo);
    const auto ps = al_get(al_at_c<5>(fi), x);
    const auto r = al_if(((x == int64_t{0}) || al_is_null(ps)), [&]() { return nullptr; }, [&]() { return xa_air_wproof_preds_rels(fi, ps, x, ins, lvl, nullptr, true); });
    return xa_air_wproof_rels_walk(
      fi,
      al_tail(rpo),
      lvl,
      al_put(ins, x, al_if(al_eq(r, al_sym("none")), [&]() { return nullptr; }, [&]() { return r; }))
    );
  }
}

/// W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
/// for a `k`-element `h.vec.new`; nil otherwise.
[[nodiscard]] AlVal xa_air_wproof_h_ctor_rel(auto fi, auto r) {
  const auto ins = xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi));
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_equal(op, "h.vec.new")) {
    return al_cons((int64_t{0} - xa_list_len(args)), al_list(al_cons(r, int64_t{1})));
  } else if (al_equal(op, "call.rt") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
    const auto en = xa_air_wproof_h_eval(fi, al_nth(int64_t{1}, args));
    if (al_is_null(en)) {
      return nullptr;
    } else {
      return xa_air_lin_sub(al_cons(int64_t{0}, al_list(al_cons(r, int64_t{1}))), en, int64_t{0});
    }
  } else {
    return nullptr;
  }
}

/// W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
/// instruction `i` of block `b` kill-free.
[[nodiscard]] AlVal xa_air_wproof_ctor_rels(auto fi, auto roots, auto lvl, auto b, auto i, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto d0 = [&]() -> AlVal {
      if (!al_is_str(al_head(roots))) {
        return nullptr;
      } else if (al_truthy(lvl)) {
        return xa_air_wproof_l_ctor_rel(fi, al_head(roots));
      } else {
        return xa_air_wproof_h_ctor_rel(fi, al_head(roots));
      }
    }();
    const auto d = [&]() -> AlVal {
      if (al_is_pair(d0) &&
        al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, al_list(al_list(al_sym("var"), al_head(roots))), b, i))) {
        return d0;
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_ctor_rels(
      fi,
      al_tail(roots),
      lvl,
      b,
      i,
      al_if(al_is_null(d), [&]() { return acc; }, [&]() { return xa_air_wproof_rels_union(acc, al_list(d)); })
    );
  }
}

/// Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil.
[[nodiscard]] AlVal xa_air_wproof_arg_roots(auto args, auto subst, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_arg_roots(
      al_tail(args),
      subst,
      al_cons(xa_air_h2l_vs_root(al_head(args), subst), acc)
    );
  }
}

/// W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
/// `need-shape-p` is nil (the callee has no struct shape needs).
// local
[[nodiscard]] AlVal xa_air_wproof_site_facts_opt(auto fi, auto b, auto i, auto args, auto ins, auto lvl, auto need_shape_p) {
  const auto insts = xa_air_blk_insts(al_vec_ref(al_at_c<1>(fi), b));
  const auto upto = al_if((i < int64_t{0}), [&]() { return al_len(insts); }, [&]() { return i; });
  const auto roots = xa_air_wproof_arg_roots(args, al_at_c<3>(fi), nullptr);
  const auto pos = xa_air_wproof_pos_map(roots, int64_t{0}, AlMap{});
  const auto r0 = al_if(al_truthy(xa_air_wproof_safe_insts_p(insts, int64_t{0}, upto)), [&]() { return al_get(ins, b); }, [&]() { return nullptr; });
  const auto rels = xa_air_wproof_ctor_rels(fi, roots, lvl, b, i, r0);
  const auto base = xa_air_wproof_solve_rels(rels, roots, pos, nullptr);
  if (al_truthy(need_shape_p)) {
    return xa_air_wproof_shape_raw(fi, roots, lvl, b, i, int64_t{0}, base);
  } else {
    return base;
  }
}

/// W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
/// -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
/// `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
[[nodiscard]] AlVal xa_air_wproof_site_facts(auto fi, auto b, auto i, auto args, auto ins, auto lvl) {
  return xa_air_wproof_site_facts_opt(fi, b, i, args, ins, lvl, true);
}

/// Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`).
// local
[[nodiscard]] AlVal xa_air_wproof_inst_sites_fl(auto insts, int64_t i, int64_t n, int64_t b, auto names, auto nm, auto acc, int64_t fl) {
  if (i >= n) {
    return al_cons(acc, fl);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto cn = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
    const auto hit = al_and(
      al_is_str(cn),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(cn, names),
          [&]() -> AlVal {
            return al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"));
          }
        );
      }
    );
    const auto f1 = [&]() -> AlVal {
      if (al_equal(op, "h.num.eq")) {
        return (fl | int64_t{1});
      } else if (al_equal(op, "h.vec.new") ||
        (al_equal(op, "call.rt") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
          al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_head(args))))))) {
        return (fl | int64_t{2});
      } else {
        return fl;
      }
    }();
    const auto f2 = al_if((al_truthy(hit) && ((f1 & int64_t{4}) == int64_t{0}) && (!(al_is_null(al_get(nm, cn))))), [&]() { return (f1 | int64_t{4}); }, [&]() { return f1; });
    return xa_air_wproof_inst_sites_fl(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      names,
      nm,
      al_if(al_truthy(hit), [&]() { return al_cons(std::vector<AlVal>{b, i, cn, al_tail(args)}, acc); }, [&]() { return acc; }),
      f2
    );
  }
}

/// Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`.
// local
[[nodiscard]] AlVal xa_air_wproof_blk_sites_fl(auto blocks, int64_t b, int64_t nb, auto names, auto nm, auto acc, int64_t fl) {
  if (b >= nb) {
    return al_cons(al_reverse(acc), fl);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_wproof_inst_sites_fl(insts, int64_t{0}, al_len(insts), b, names, nm, acc, fl);
    const auto a1 = al_head(r);
    const auto f1 = al_tail(r);
    const auto term = xa_air_blk_term(blk);
    const auto top = [&]() -> AlVal {
      if (al_is_null(term)) {
        return "";
      } else {
        const auto o = xa_air_term_op(term);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto cn = al_if((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return nullptr; });
    const auto hit = al_and(
      al_is_str(cn),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(cn, names),
          [&]() -> AlVal {
            return al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"));
          }
        );
      }
    );
    const auto f2 = al_if((al_truthy(hit) && ((f1 & int64_t{4}) == int64_t{0}) && (!(al_is_null(al_get(nm, cn))))), [&]() { return (f1 | int64_t{4}); }, [&]() { return f1; });
    return xa_air_wproof_blk_sites_fl(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      names,
      nm,
      al_if(al_truthy(hit), [&]() { return al_cons(std::vector<AlVal>{b, int64_t{-1}, cn, al_tail(targs)}, a1); }, [&]() { return a1; }),
      f2
    );
  }
}

/// Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee.
// local
[[nodiscard]] AlVal xa_air_wproof_nil_sites(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(ss);
    return xa_air_wproof_nil_sites(
      al_tail(ss),
      al_cons(std::vector<AlVal>{al_at_c<0>(s), al_at_c<1>(s), al_at_c<2>(s), al_at_c<3>(s), nullptr}, acc)
    );
  }
}

/// Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
/// facts its struct guards need (xa-air-wproof-shape-needs).
[[nodiscard]] AlVal xa_air_wproof_fn_sites(auto fn, auto names, auto nm) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto sr = xa_air_wproof_blk_sites_fl(
    blocks,
    int64_t{0},
    al_len(blocks),
    names,
    nm,
    nullptr,
    int64_t{0}
  );
  const auto ss = al_head(sr);
  const auto fl = al_tail(sr);
  if (al_is_null(ss)) {
    return nullptr;
  } else if (fl == int64_t{0}) {
    return xa_air_wproof_nil_sites(ss, nullptr);
  } else {
    const auto has_eq = (!((fl & int64_t{1}) == int64_t{0}));
    const auto has_len = (!((fl & int64_t{3}) == int64_t{0}));
    const auto has_sh = (!((fl & int64_t{4}) == int64_t{0}));
    const auto fi = xa_air_wproof_h_info_opts(fn, has_eq, has_sh);
    const auto ins = al_if(al_truthy(has_eq), [&]() { return xa_air_wproof_rels_walk(fi, al_at_c<6>(fi), nullptr, AlMap{}); }, [&]() { return AlMap{}; });
    return xa_air_wproof_sites_facts_fl(fi, ss, ins, nm, has_len, nullptr);
  }
}

/// Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
/// when the callee declares no struct shape needs in `nm`.
// local
[[nodiscard]] AlVal xa_air_wproof_sites_facts_fl(auto fi, auto ss, auto ins, auto nm, auto has_len, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(ss);
    const auto cneeds = al_get(nm, al_at_c<2>(s));
    const auto fs = [&]() -> AlVal {
      if (al_truthy(has_len)) {
        return xa_air_wproof_site_facts_opt(
          fi,
          al_at_c<0>(s),
          al_at_c<1>(s),
          al_at_c<3>(s),
          ins,
          nullptr,
          (!al_is_null(cneeds))
        );
      } else if (al_is_null(cneeds)) {
        return nullptr;
      } else {
        return xa_air_wproof_shape_raw(
          fi,
          xa_air_wproof_arg_roots(al_at_c<3>(s), al_at_c<3>(fi), nullptr),
          nullptr,
          al_at_c<0>(s),
          al_at_c<1>(s),
          int64_t{0},
          nullptr
        );
      }
    }();
    return xa_air_wproof_sites_facts_fl(
      fi,
      al_tail(ss),
      ins,
      nm,
      has_len,
      al_cons(std::vector<AlVal>{
        al_at_c<0>(s),
        al_at_c<1>(s),
        al_at_c<2>(s),
        al_at_c<3>(s),
        al_if(al_is_null(cneeds), [&]() { return fs; }, [&]() { return xa_air_wproof_facts_union(fs, xa_air_wproof_shape_up(cneeds, fs, nullptr)); }),
      }, acc)
    );
  }
}

/// Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
/// the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
[[nodiscard]] AlVal xa_air_wproof_entry_facts(auto sl, auto em) {
  if (al_is_null(sl)) {
    return em;
  } else {
    return xa_air_wproof_entry_facts(
      al_tail(sl),
      xa_air_wproof_entry_sites(al_tail(al_head(sl)), em)
    );
  }
}

/// Fold the sites `ss` of one caller into the candidate entry-fact map `em`.
[[nodiscard]] AlVal xa_air_wproof_entry_sites(auto ss, auto em) {
  if (al_is_null(ss)) {
    return em;
  } else {
    const auto s = al_head(ss);
    const auto f = al_at_c<2>(s);
    const auto fs = xa_air_wproof_cooked(al_at_c<4>(s), nullptr);
    const auto cur = al_get(em, f);
    return xa_air_wproof_entry_sites(
      al_tail(ss),
      [&]() -> AlVal {
        if (al_is_null(fs)) {
          return em;
        } else if (al_is_null(cur)) {
          return al_put(em, f, al_cons(al_sym("set"), fs));
        } else {
          return al_put(em, f, al_cons(al_sym("set"), xa_air_wproof_facts_and(al_tail(cur), fs, nullptr)));
        }
      }()
    );
  }
}

/// True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
/// block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
[[nodiscard]] AlVal xa_air_wproof_back_id_p(auto blocks, auto b, auto nb, auto bname, auto j, auto pn) {
  if (b >= nb) {
    return true;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto eds = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_wproof_edges_to(xa_air_term_args(term), bname, nullptr); });
    if (al_truthy(xa_air_wproof_args_id_p(eds, j, pn))) {
      return xa_air_wproof_back_id_p(blocks, al_fx_add(b, int64_t{1}), nb, bname, j, pn);
    } else {
      return nullptr;
    }
  }
}

/// Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`.
[[nodiscard]] AlVal xa_air_wproof_edges_to(auto ops, auto bname, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) && al_equal(al_nth(int64_t{1}, o), bname)) {
      return xa_air_wproof_edges_to(al_tail(ops), bname, al_cons(al_nth(int64_t{2}, o), acc));
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_wproof_edges_to(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), bname, acc);
    } else {
      return xa_air_wproof_edges_to(al_tail(ops), bname, acc);
    }
  }
}

/// True when argument `j` of every argument list of `eds` is the variable `pn`.
[[nodiscard]] AlVal xa_air_wproof_args_id_p(auto eds, auto j, auto pn) {
  if (al_is_null(eds)) {
    return true;
  } else if ((j < xa_list_len(al_head(eds))) &&
    al_eq(xa_air_v_op_tag(al_nth(j, al_head(eds))), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_nth(j, al_head(eds))), pn)) {
    return xa_air_wproof_args_id_p(al_tail(eds), j, pn);
  } else {
    return nullptr;
  }
}

/// True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
/// entry parameter that each back edge into block 0 passes unchanged.
[[nodiscard]] AlVal xa_air_wproof_fact_fits_p(auto f, auto fn) {
  return xa_air_wproof_idxs_fit_p(
    al_if(al_truthy(xa_air_wproof_shape_p(al_tail(f))), [&]() { return al_list(al_head(f)); }, [&]() { return al_cons(al_head(f), xa_air_wproof_term_idxs(al_tail(al_tail(f)), nullptr)); }),
    fn
  );
}

/// Indices of canonical terms `ts`.
[[nodiscard]] AlVal xa_air_wproof_term_idxs(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_term_idxs(al_tail(ts), al_cons(al_head(al_head(ts)), acc));
  }
}

/// True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep.
[[nodiscard]] AlVal xa_air_wproof_idxs_fit_p(auto js, auto fn) {
  if (al_is_null(js)) {
    return true;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto b0 = al_at_c<0>(blocks);
    const auto ps = xa_air_blk_params(b0);
    const auto j = al_head(js);
    const auto p = al_if((j < xa_list_len(ps)), [&]() { return al_nth(j, ps); }, [&]() { return nullptr; });
    return al_and(
      (!al_is_null(p)),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(ps) == xa_list_len(xa_air_fn_params(fn))),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_v_param_type(p)), "val"),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_v_param_name(p), xa_air_v_param_name(al_nth(j, xa_air_fn_params(fn)))),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_wproof_back_id_p(
                        blocks,
                        int64_t{0},
                        al_len(blocks),
                        xa_air_blk_name(b0),
                        j,
                        xa_air_v_param_name(p)
                      ),
                      [&]() -> AlVal {
                        return xa_air_wproof_idxs_fit_p(al_tail(js), fn);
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
}

/// Facts of `fs` that fit callee `fn`.
[[nodiscard]] AlVal xa_air_wproof_fit_facts(auto fs, auto fn, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_fact_fits_p(al_head(fs), fn))) {
    return xa_air_wproof_fit_facts(al_tail(fs), fn, al_cons(al_head(fs), acc));
  } else {
    return xa_air_wproof_fit_facts(al_tail(fs), fn, acc);
  }
}

/// Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
/// entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
[[nodiscard]] AlVal xa_air_wproof_mk_twin(auto fn, auto efs) {
  const auto attrs = xa_air_ipa_twin_attrs(xa_air_fn_attrs(fn));
  return xa_air_mk_fn(
    xa_air_wproof_twin_name(xa_air_fn_name(fn)),
    xa_air_fn_params(fn),
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    xa_air_fn_blocks(fn),
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    al_cons(al_list("wproof-body", al_list("twin", al_cons("entry", efs))), al_cons(al_list("ipa-owner", xa_air_ipa_origin_name(fn)), attrs))
  );
}

/// Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function.
[[nodiscard]] AlVal xa_air_wproof_twin_facts(auto fn) {
  const auto a = xa_air_v_get_attr(xa_air_fn_attrs(fn), "wproof-body");
  if (al_is_pair(a) &&
    al_is_pair(al_tail(a)) &&
    al_equal(al_head(al_tail(a)), "twin") &&
    al_is_pair(al_tail(al_tail(a)))) {
    return al_tail(al_nth(int64_t{1}, al_tail(a)));
  } else {
    return nullptr;
  }
}

/// Total instruction count of a lowered function (the twin trial metric).
[[nodiscard]] AlVal xa_air_wproof_ninsts(auto fn) {
  return xa_air_wproof_ninsts_loop(xa_air_fn_blocks(fn), int64_t{0}, int64_t{0});
}

/// Instruction count of blocks `b..`.
[[nodiscard]] AlVal xa_air_wproof_ninsts_loop(auto blocks, auto b, auto acc) {
  if (b >= al_len(blocks)) {
    return acc;
  } else {
    return xa_air_wproof_ninsts_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      al_fx_add(acc, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))
    );
  }
}

/// Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
/// nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
/// of a base or the base of a twin.
[[nodiscard]] AlVal xa_air_wproof_entry(auto role, auto fn, auto facts, auto sites, auto owner) {
  return std::vector<AlVal>{
    role,
    al_if((al_eq(role, al_sym("twin")) || al_is_pair(sites) || al_is_str(owner)), [&]() { return xa_air_print_fn(fn); }, [&]() { return nullptr; }),
    facts,
    sites,
    owner,
  };
}

/// True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
/// the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
[[nodiscard]] AlVal xa_air_wproof_trial_p(auto fn, auto efs, auto dk) {
  const auto tw = xa_air_wproof_mk_twin(fn, efs);
  const auto tbl = xa_sb_put(
    xa_air_fn_name(tw),
    xa_air_wproof_entry(al_sym("twin"), tw, efs, nullptr, xa_air_fn_name(fn)),
    xa_sb_put(
      xa_air_fn_name(fn),
      xa_air_wproof_entry(al_sym("seen"), fn, nullptr, nullptr, nullptr),
      AlMap{}
    )
  );
  const auto dk1 = xa_sb_put(xa_air_wproof_tbl_key(), tbl, dk);
  const auto sh = xa_air_wproof_any_shape_p(efs);
  const auto l0 = xa_air_h2l_fn_with_data(fn, dk1);
  const auto l1 = xa_air_h2l_fn_with_data(tw, dk1);
  if (al_truthy(sh)) {
    return (xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l1)) < xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l0)));
  } else {
    return (xa_air_wproof_ninsts(l1) < xa_air_wproof_ninsts(l0));
  }
}

/// True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
/// the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
/// single checked body).
[[nodiscard]] AlVal xa_air_wproof_loop_kernel_p(auto fn) {
  return al_and(
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"),
    [&]() -> AlVal {
      return xa_air_wproof_has_loop_p(xa_air_fn_blocks(fn), int64_t{0});
    }
  );
}

/// True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`.
[[nodiscard]] AlVal xa_air_wproof_has_loop_p(auto blocks, auto b) {
  if (b >= al_len(blocks)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else if (al_truthy(xa_air_wproof_has_call_p(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0}))) {
    return true;
  } else {
    return xa_air_wproof_has_loop_p(blocks, al_fx_add(b, int64_t{1}));
  }
}

/// True when an instruction of `insts` from index `i` is a direct `call`.
[[nodiscard]] AlVal xa_air_wproof_has_call_p(auto insts, auto i) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "call")) {
    return true;
  } else {
    return xa_air_wproof_has_call_p(insts, al_fx_add(i, int64_t{1}));
  }
}

/// Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
/// non-empty, whose twin name is free, and whose trial removes code.
[[nodiscard]] AlVal xa_air_wproof_pick_twins(auto ks, auto em, auto fm, auto dk, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto f = al_head(ks);
    const auto fn = al_get(fm, f);
    const auto efs = [&]() -> AlVal {
      if (al_is_null(fn) ||
        al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(f), fm)) ||
        (!al_truthy(xa_air_wproof_loop_kernel_p(fn)))) {
        return nullptr;
      } else {
        return xa_air_wproof_fit_facts(al_tail(al_get(em, f)), fn, nullptr);
      }
    }();
    return xa_air_wproof_pick_twins(
      al_tail(ks),
      em,
      fm,
      dk,
      al_if((al_is_pair(efs) && al_truthy(xa_air_wproof_trial_p(fn, efs, dk))), [&]() { return al_put(acc, f, efs); }, [&]() { return acc; })
    );
  }
}

/// W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
/// unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
/// receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
[[nodiscard]] AlVal xa_air_wproof_w3_facts(auto gefs, auto cps, auto roots, auto pos, auto acc) {
  if (al_is_null(gefs)) {
    return acc;
  } else {
    const auto gf = al_head(gefs);
    const auto pn = xa_air_v_param_name(al_nth(al_head(gf), cps));
    const auto i = al_if(al_is_str(pn), [&]() { return xa_sb_get_val(pn, pos); }, [&]() { return nullptr; });
    const auto sh = xa_air_wproof_shape_p(al_tail(gf));
    const auto ren = al_if((al_is_int(i) && (!al_truthy(sh))), [&]() { return xa_air_wproof_peer_ren(al_tail(al_tail(gf)), cps, pos, AlMap{}); }, [&]() { return nullptr; });
    const auto cn = al_if(al_is_null(ren), [&]() { return nullptr; }, [&]() { return xa_air_wproof_lin_canon(al_cons(al_head(al_tail(gf)), al_tail(al_tail(gf))), ren); });
    const auto f = [&]() -> AlVal {
      if (al_truthy(sh) && al_is_int(i)) {
        return al_cons(i, al_tail(gf));
      } else if (al_is_pair(cn) && al_truthy(xa_air_wproof_term_idx_free_p(al_tail(cn), i))) {
        return al_cons(i, cn);
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_w3_facts(
      al_tail(gefs),
      cps,
      roots,
      pos,
      al_if((al_is_null(f) || al_truthy(xa_air_wproof_fact_mem_p(f, acc))), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed.
[[nodiscard]] AlVal xa_air_wproof_peer_ren(auto ts, auto cps, auto pos, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto pn = xa_air_v_param_name(al_nth(al_head(al_head(ts)), cps));
    const auto j = al_if(al_is_str(pn), [&]() { return xa_sb_get_val(pn, pos); }, [&]() { return nullptr; });
    if (al_is_int(j)) {
      return xa_air_wproof_peer_ren(al_tail(ts), cps, pos, al_put(acc, al_head(al_head(ts)), j));
    } else {
      return nullptr;
    }
  }
}

/// True when no term of `ts` names position `i`.
[[nodiscard]] AlVal xa_air_wproof_term_idx_free_p(auto ts, auto i) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_head(al_head(ts)) == i) {
    return nullptr;
  } else {
    return xa_air_wproof_term_idx_free_p(al_tail(ts), i);
  }
}

/// Site key of block `b` and instruction index `i` (-1 for the terminator).
[[nodiscard]] AlVal xa_air_wproof_site_key(auto b, auto i) {
  return al_cat(al_str(b), al_cat(":", al_str(i)));
}

/// True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set.
// local
[[nodiscard]] AlVal xa_air_wproof_has_raw_shape_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_shape_p(al_tail(al_head(fs)))) &&
    al_equal(al_nth(int64_t{1}, al_tail(al_head(fs))), "*")) {
    return true;
  } else {
    return xa_air_wproof_has_raw_shape_p(al_tail(fs));
  }
}

/// True when any site in `ss` calls a callee present in twin map `tw`.
// local
[[nodiscard]] AlVal xa_air_wproof_sites_hit_tw_p(auto ss, auto tw) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_has(tw, al_at_c<2>(al_head(ss)))) {
    return true;
  } else {
    return xa_air_wproof_sites_hit_tw_p(al_tail(ss), tw);
  }
}

/// Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
/// (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
/// `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
/// twin, a `shape` entry fact by containment of its atoms.
[[nodiscard]] AlVal xa_air_wproof_retarget(auto ss, auto tw, auto gefs, auto cps, auto subst, auto fi, auto acc) {
  return xa_air_wproof_retarget_fn_opt(ss, tw, gefs, cps, subst, fi, nullptr, acc);
}

/// `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee.
// local
[[nodiscard]] AlVal xa_air_wproof_retarget_fn_opt(auto ss, auto tw, auto gefs, auto cps, auto subst, auto fi, auto fn, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    const auto efs = al_get(tw, al_at_c<2>(s));
    if (al_is_null(efs)) {
      return xa_air_wproof_retarget_fn_opt(al_tail(ss), tw, gefs, cps, subst, fi, fn, acc);
    } else {
      const auto roots = xa_air_wproof_arg_roots(al_at_c<3>(s), subst, nullptr);
      const auto w3 = [&]() -> AlVal {
        if (al_is_null(gefs) ||
          (!(al_truthy(xa_air_wproof_kf_p(fi, AlMap{}, int64_t{0}, int64_t{-1}, al_at_c<0>(s), al_at_c<1>(s)))))) {
          return nullptr;
        } else {
          return xa_air_wproof_w3_facts(
            gefs,
            cps,
            roots,
            xa_air_wproof_pos_map(roots, int64_t{0}, AlMap{}),
            nullptr
          );
        }
      }();
      const auto sfs0 = al_at_c<4>(s);
      const auto sfs = [&]() -> AlVal {
        if ((!al_is_null(fn)) &&
          al_truthy(xa_air_wproof_any_shape_p(efs)) &&
          (!al_truthy(xa_air_wproof_has_raw_shape_p(sfs0)))) {
          return xa_air_wproof_shape_raw(
            al_if(al_is_null(fi), [&]() { return xa_air_wproof_h_info(fn); }, [&]() { return fi; }),
            roots,
            nullptr,
            al_at_c<0>(s),
            al_at_c<1>(s),
            int64_t{0},
            sfs0
          );
        } else {
          return sfs0;
        }
      }();
      const auto sfs1 = al_if((al_is_null(gefs) && al_truthy(xa_air_wproof_any_shape_p(efs))), [&]() { return xa_air_wproof_facts_union(sfs, xa_air_wproof_shape_up(efs, sfs, nullptr)); }, [&]() { return sfs; });
      const auto have0 = xa_air_wproof_facts_union(sfs1, w3);
      const auto have = xa_air_wproof_facts_union(have0, xa_air_wproof_shape_up(efs, have0, nullptr));
      return xa_air_wproof_retarget_fn_opt(
        al_tail(ss),
        tw,
        gefs,
        cps,
        subst,
        fi,
        fn,
        al_if(al_truthy(xa_air_wproof_facts_sub_p(efs, have)), [&]() { return al_put(acc, xa_air_wproof_site_key(al_at_c<0>(s), al_at_c<1>(s)), al_list(xa_air_wproof_twin_name(al_at_c<2>(s)), xa_air_wproof_wits(efs, sfs1, nullptr))); }, [&]() { return acc; })
      );
    }
  }
}

/// Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`).
[[nodiscard]] AlVal xa_air_wproof_wits(auto efs, auto w12, auto acc) {
  if (al_is_null(efs)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_wits(
      al_tail(efs),
      w12,
      al_cons(al_list(
        al_head(al_head(efs)),
        (al_truthy(xa_air_wproof_fact_mem_p(al_head(efs), w12)) ? "w12" : "w3"),
        al_tail(al_head(efs))
      ), acc)
    );
  }
}

/// Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
/// no call targeting `tw`.
[[nodiscard]] AlVal xa_air_wproof_all_sites(auto sl, auto fm, auto tw, auto acc) {
  if (al_is_null(sl)) {
    return acc;
  } else {
    const auto f = al_head(al_head(sl));
    const auto ss = al_tail(al_head(sl));
    if (!(al_truthy(xa_air_wproof_sites_hit_tw_p(ss, tw)))) {
      return xa_air_wproof_all_sites(al_tail(sl), fm, tw, acc);
    } else {
      const auto fn = al_get(fm, f);
      const auto subst = xa_air_wproof_subst_of(fn);
      const auto gefs = al_get(tw, f);
      const auto bm = xa_air_wproof_retarget_fn_opt(ss, tw, nullptr, nullptr, subst, nullptr, fn, AlMap{});
      const auto a1 = al_if((al_len(bm) > int64_t{0}), [&]() { return al_put(acc, f, bm); }, [&]() { return acc; });
      return xa_air_wproof_all_sites(
        al_tail(sl),
        fm,
        tw,
        [&]() -> AlVal {
          if (al_is_null(gefs)) {
            return a1;
          } else {
            const auto tm = xa_air_wproof_retarget_fn_opt(
              ss,
              tw,
              gefs,
              xa_air_fn_params(fn),
              subst,
              xa_air_wproof_h_info(fn),
              fn,
              AlMap{}
            );
            if (al_len(tm) > int64_t{0}) {
              return al_put(a1, xa_air_wproof_twin_name(f), tm);
            } else {
              return a1;
            }
          }
        }()
      );
    }
  }
}

/// Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
/// (xa-air-wproof-param-alias).
[[nodiscard]] AlVal xa_air_wproof_subst_of(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto s0 = xa_air_wproof_scan_subst_blks(blocks, int64_t{0}, nb, AlMap{});
  return xa_air_wproof_param_alias(
    blocks,
    int64_t{1},
    nb,
    xa_air_wproof_l_edges(blocks, int64_t{0}, nb, {}),
    s0
  );
}

/// `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
/// root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
/// always holds that root's value (a `body_0` copy of an entry parameter, say).
[[nodiscard]] AlVal xa_air_wproof_param_alias(auto blocks, auto b, auto nb, auto eds, auto subst) {
  if (b >= nb) {
    return subst;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto es = xa_sb_get_val(xa_air_blk_name(blk), eds);
    return xa_air_wproof_param_alias(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      eds,
      al_if(al_is_null(es), [&]() { return subst; }, [&]() { return xa_air_wproof_alias_ps(xa_air_blk_params(blk), int64_t{0}, es, subst); })
    );
  }
}

/// Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root.
[[nodiscard]] AlVal xa_air_wproof_alias_ps(auto ps, auto j, auto es, auto subst) {
  if (al_is_null(ps)) {
    return subst;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto r = al_if(al_is_str(pn), [&]() { return xa_air_wproof_alias_root(es, j, pn, subst, nullptr); }, [&]() { return nullptr; });
    return xa_air_wproof_alias_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      es,
      al_if(al_is_str(r), [&]() { return xa_sb_put(pn, r, subst); }, [&]() { return subst; })
    );
  }
}

/// The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil.
[[nodiscard]] AlVal xa_air_wproof_alias_root(auto es, auto j, auto pn, auto subst, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto args = al_tail(al_head(es));
    const auto a = al_if((j < xa_list_len(args)), [&]() { return al_nth(j, args); }, [&]() { return nullptr; });
    const auto r = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, int64_t{0}); }, [&]() { return nullptr; });
    if (!al_is_str(r)) {
      return nullptr;
    } else if (al_equal(r, pn)) {
      return xa_air_wproof_alias_root(al_tail(es), j, pn, subst, acc);
    } else if (al_is_null(acc) || al_equal(r, acc)) {
      return xa_air_wproof_alias_root(al_tail(es), j, pn, subst, r);
    } else {
      return nullptr;
    }
  }
}

/// Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`.
[[nodiscard]] AlVal xa_air_wproof_targets(auto ks, auto sm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto m = al_get(sm, al_head(ks));
    return xa_air_wproof_targets(
      al_tail(ks),
      sm,
      al_if(al_is_null(m), [&]() { return acc; }, [&]() { return xa_air_wproof_map_targets(al_map_keys(m), m, acc); })
    );
  }
}

/// Twin targets of the retarget map `m` (keys `ks`), added to `acc`.
[[nodiscard]] AlVal xa_air_wproof_map_targets(auto ks, auto m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_wproof_map_targets(
      al_tail(ks),
      m,
      al_put(acc, al_head(al_get(m, al_head(ks))), true)
    );
  }
}

/// Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable.
[[nodiscard]] AlVal xa_air_wproof_live(auto base_ks, auto sm, auto live) {
  const auto nl = xa_air_wproof_targets(
    xa_air_wproof_live_bodies(al_map_keys(live), nullptr),
    sm,
    xa_air_wproof_targets(base_ks, sm, AlMap{})
  );
  if (al_len(nl) == al_len(live)) {
    return live;
  } else {
    return xa_air_wproof_live(base_ks, sm, nl);
  }
}

/// Twin names of `ks` as body keys.
[[nodiscard]] AlVal xa_air_wproof_live_bodies(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_wproof_live_bodies(al_tail(ks), al_cons(al_head(ks), acc));
  }
}

/// Output function list (the live twins after every original function) and certificate table over `fns`.
[[nodiscard]] AlVal xa_air_wproof_assemble(auto fns, auto tw, auto sm, auto live, auto accf, auto tbl) {
  if (al_is_null(fns)) {
    return al_cons(xa_append_fast(
      al_reverse(accf),
      xa_air_wproof_twins_of(al_reverse(accf), tw, live, nullptr)
    ), tbl);
  } else {
    const auto fn = al_head(fns);
    const auto f = xa_air_fn_name(fn);
    const auto tn = xa_air_wproof_twin_name(f);
    const auto has_tw = xa_sb_has_p(tn, live);
    const auto bs = al_get(sm, f);
    const auto role = ((al_truthy(has_tw) || ((!al_is_null(bs)) && (al_len(bs) > int64_t{0}))) ? al_sym("base") : al_sym("seen"));
    const auto t1 = xa_sb_put(
      f,
      xa_air_wproof_entry(
        role,
        fn,
        nullptr,
        al_if(((!al_is_null(bs)) && (al_len(bs) > int64_t{0})), [&]() { return bs; }, [&]() { return nullptr; }),
        al_if(al_truthy(has_tw), [&]() { return tn; }, [&]() { return nullptr; })
      ),
      tbl
    );
    if (!al_truthy(has_tw)) {
      return xa_air_wproof_assemble(al_tail(fns), tw, sm, live, al_cons(fn, accf), t1);
    } else {
      const auto twn = xa_air_wproof_mk_twin(fn, al_get(tw, f));
      const auto ts = al_get(sm, tn);
      return xa_air_wproof_assemble(
        al_tail(fns),
        tw,
        sm,
        live,
        al_cons(fn, accf),
        xa_sb_put(
          tn,
          xa_air_wproof_entry(
            al_sym("twin"),
            twn,
            al_get(tw, f),
            al_if(((!al_is_null(ts)) && (al_len(ts) > int64_t{0})), [&]() { return ts; }, [&]() { return nullptr; }),
            f
          ),
          t1
        )
      );
    }
  }
}

/// Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
/// in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
[[nodiscard]] AlVal xa_air_wproof_w3_cands(auto sl, auto fm, auto tw, auto em, auto nm) {
  if (al_is_null(sl)) {
    return em;
  } else {
    const auto g = al_head(al_head(sl));
    const auto gefs = al_get(tw, g);
    const auto fn = al_get(fm, g);
    return xa_air_wproof_w3_cands(
      al_tail(sl),
      fm,
      tw,
      [&]() -> AlVal {
        if (al_is_null(gefs)) {
          return em;
        } else {
          return xa_air_wproof_w3_cand_sites(
            al_tail(al_head(sl)),
            tw,
            gefs,
            xa_air_fn_params(fn),
            xa_air_wproof_h_info(fn),
            em,
            nm
          );
        }
      }(),
      nm
    );
  }
}

/// Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
/// candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
/// callee's needs (`nm`).
[[nodiscard]] AlVal xa_air_wproof_w3_cand_sites(auto ss, auto tw, auto gefs, auto cps, auto fi, auto em, auto nm) {
  if (al_is_null(ss)) {
    return em;
  } else {
    const auto s = al_head(ss);
    const auto f = al_at_c<2>(s);
    const auto roots = xa_air_wproof_arg_roots(al_at_c<3>(s), al_at_c<3>(fi), nullptr);
    const auto w3 = [&]() -> AlVal {
      if (al_truthy(xa_air_wproof_kf_p(fi, AlMap{}, int64_t{0}, int64_t{-1}, al_at_c<0>(s), al_at_c<1>(s)))) {
        return xa_air_wproof_w3_facts(
          gefs,
          cps,
          roots,
          xa_air_wproof_pos_map(roots, int64_t{0}, AlMap{}),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto h0 = xa_air_wproof_facts_union(al_at_c<4>(s), w3);
    const auto have = [&]() -> AlVal {
      if (al_is_null(al_get(tw, f))) {
        return xa_air_wproof_cooked(
          xa_air_wproof_facts_union(h0, xa_air_wproof_shape_up(al_get(nm, f), h0, nullptr)),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto cur = al_get(em, f);
    return xa_air_wproof_w3_cand_sites(
      al_tail(ss),
      tw,
      gefs,
      cps,
      fi,
      [&]() -> AlVal {
        if (al_is_null(have)) {
          return em;
        } else if (al_is_null(cur)) {
          return al_put(em, f, al_cons(al_sym("set"), have));
        } else {
          return al_put(em, f, al_cons(al_sym("set"), xa_air_wproof_facts_and(al_tail(cur), have, nullptr)));
        }
      }(),
      nm
    );
  }
}

/// Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
/// numbering and `-g` names of the original functions do not move).
[[nodiscard]] AlVal xa_air_wproof_twins_of(auto fns, auto tw, auto live, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(xa_air_fn_name(al_head(fns))), live))) {
    return xa_air_wproof_twins_of(
      al_tail(fns),
      tw,
      live,
      al_cons(xa_air_wproof_mk_twin(al_head(fns), al_get(tw, xa_air_fn_name(al_head(fns)))), acc)
    );
  } else {
    return xa_air_wproof_twins_of(al_tail(fns), tw, live, acc);
  }
}

/// Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
/// needs `nm`).
[[nodiscard]] AlVal xa_air_wproof_site_lists(auto fns, auto names, auto nm, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_site_lists(
      al_tail(fns),
      names,
      nm,
      al_cons(al_cons(xa_air_fn_name(al_head(fns)), xa_air_wproof_fn_sites(al_head(fns), names, nm)), acc)
    );
  }
}

/// Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text.
[[nodiscard]] AlVal xa_air_wproof_mark_final(auto fn) {
  if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))) {
    return fn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      al_cons("h-final", xa_air_fn_attrs(fn))
    );
  }
}

/// Optimize and finalize the functions of one task `(fns . data-kinds)` in order.
[[nodiscard]] AlVal xa_air_wproof_final_chunk(auto task) {
  return xa_air_wproof_final_loop(al_head(task), al_tail(task), nullptr);
}

/// Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order.
[[nodiscard]] AlVal xa_air_wproof_final_loop(auto fns, auto dk, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_final_loop(
      al_tail(fns),
      dk,
      al_cons(xa_air_wproof_mark_final(xa_air_opt_h_fn_dk(al_head(fns), dk)), acc)
    );
  }
}

/// W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
/// When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
// local
[[nodiscard]] AlVal xa_air_wproof_w3_rounds_inc(auto sl, auto sl_m, auto fm, auto dk, auto tw, auto k, auto nm) {
  const auto sl1 = xa_air_wproof_sl_add_twins(al_map_keys(tw), fm, nm, sl_m, sl);
  if (k <= int64_t{0}) {
    return al_cons(tw, sl1);
  } else {
    const auto sl_m1 = xa_air_wproof_sl_keys(sl1, AlMap{});
    const auto em = xa_air_wproof_w3_cands(sl1, fm, tw, AlMap{}, nm);
    const auto ntw = al_if((al_len(em) == int64_t{0}), [&]() { return tw; }, [&]() { return xa_air_wproof_pick_twins(al_map_keys(em), em, fm, dk, tw); });
    if (al_len(ntw) == al_len(tw)) {
      return al_cons(tw, sl1);
    } else {
      return xa_air_wproof_w3_rounds_inc(sl1, sl_m1, fm, dk, ntw, al_fx_sub(k, int64_t{1}), nm);
    }
  }
}

/// Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
/// candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
// local
[[nodiscard]] AlVal xa_air_wproof_certify_core(auto fns, auto data_kinds, auto keep_fin) {
  const auto fm0 = xa_air_wproof_fn_map_u(fns, AlMap{});
  const auto sfs_m = xa_air_wproof_struct_set(fns, AlMap{});
  const auto has_st = (al_len(sfs_m) > int64_t{0});
  const auto sp = xa_air_wproof_stage_a_split(fns, fm0, sfs_m, has_st, nullptr, nullptr, nullptr);
  const auto stg = al_nth(int64_t{0}, sp);
  const auto wcs = al_nth(int64_t{1}, sp);
  const auto sfs = al_nth(int64_t{2}, sp);
  if (al_is_null(wcs)) {
    return al_cons(fns, data_kinds);
  } else {
    const auto fin_m0 = xa_air_wproof_final_h_map(stg, data_kinds, AlMap{});
    const auto nm = al_if(al_is_null(sfs), [&]() { return AlMap{}; }, [&]() { return xa_air_wproof_needs_map(xa_air_wproof_lookup_fns(sfs, fin_m0, nullptr), AlMap{}); });
    const auto sl_w = xa_air_wproof_site_lists(
      xa_air_wproof_lookup_fns(wcs, fin_m0, nullptr),
      fm0,
      nm,
      nullptr
    );
    const auto em = xa_air_wproof_entry_facts(sl_w, AlMap{});
    if (al_len(em) == int64_t{0}) {
      return al_cons(al_if(al_truthy(keep_fin), [&]() { return xa_air_wproof_merge_final(fns, fin_m0, nullptr); }, [&]() { return fns; }), data_kinds);
    } else {
      const auto eks = xa_air_wproof_free_keys(al_map_keys(em), fm0, nullptr);
      const auto pc = xa_air_wproof_pick_cands(eks, fm0, fin_m0, nullptr);
      const auto fin_m1 = al_if(al_is_null(pc), [&]() { return fin_m0; }, [&]() { return xa_air_wproof_final_h_map(pc, data_kinds, fin_m0); });
      const auto tw0 = xa_air_wproof_pick_twins(eks, em, fin_m1, data_kinds, AlMap{});
      if (al_len(tw0) == int64_t{0}) {
        return al_cons(al_if(al_truthy(keep_fin), [&]() { return xa_air_wproof_merge_final(fns, fin_m1, nullptr); }, [&]() { return fns; }), data_kinds);
      } else {
        const auto rest = xa_air_wproof_unfinalized(fns, fin_m1, nullptr);
        const auto fin_m2 = al_if(al_is_null(rest), [&]() { return fin_m1; }, [&]() { return xa_air_wproof_final_h_map(rest, data_kinds, fin_m1); });
        const auto fns1 = xa_air_wproof_merge_final(fns, fin_m2, nullptr);
        const auto wr = xa_air_wproof_w3_rounds_inc(
          sl_w,
          xa_air_wproof_sl_keys(sl_w, AlMap{}),
          fin_m2,
          data_kinds,
          tw0,
          int64_t{4},
          nm
        );
        const auto tw = al_head(wr);
        const auto sl = xa_air_wproof_sl_add_extra_shape(fns1, fin_m2, nm, tw, sfs_m, al_tail(wr));
        const auto sm = xa_air_wproof_all_sites(sl, fin_m2, tw, AlMap{});
        const auto live = xa_air_wproof_live(al_map_keys(fin_m2), sm, AlMap{});
        if (al_len(live) == int64_t{0}) {
          return al_cons(al_if(al_truthy(keep_fin), [&]() { return fns1; }, [&]() { return fns; }), data_kinds);
        } else {
          const auto r = xa_air_wproof_assemble(fns1, tw, sm, live, nullptr, AlMap{});
          return al_cons(al_head(r), xa_sb_put(xa_air_wproof_tbl_key(), al_tail(r), data_kinds));
        }
      }
    }
  }
}

/// Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
/// with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
/// certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
[[nodiscard]] AlVal xa_air_wproof_certify_fns(auto fns, auto data_kinds) {
  return xa_air_wproof_certify_core(fns, data_kinds, nullptr);
}

/// Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
/// already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
[[nodiscard]] AlVal xa_air_wproof_certify_fns_opt(auto fns, auto data_kinds) {
  return xa_air_wproof_certify_core(fns, data_kinds, true);
}

/// True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper).
[[nodiscard]] AlVal xa_air_wproof_claim_p(auto f) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto h = al_str(al_head(f));
        return (al_equal(h, "len-lin") || al_equal(h, "shape") || al_equal(h, "cert"));
      }();
    }
  );
}

/// True when some parameter of `ps` carries a claim fact.
[[nodiscard]] AlVal xa_air_wproof_params_claim_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_facts_claim_p(xa_air_v_param_facts(al_head(ps))))) {
    return true;
  } else {
    return xa_air_wproof_params_claim_p(al_tail(ps));
  }
}

/// True when the fact list `fs` holds a claim fact.
[[nodiscard]] AlVal xa_air_wproof_facts_claim_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_claim_p(al_head(fs)))) {
    return true;
  } else {
    return xa_air_wproof_facts_claim_p(al_tail(fs));
  }
}

/// Fact list `fs` without claim facts.
[[nodiscard]] AlVal xa_air_wproof_strip_facts(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_claim_p(al_head(fs)))) {
    return xa_air_wproof_strip_facts(al_tail(fs), acc);
  } else {
    return xa_air_wproof_strip_facts(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
/// `("cert" FACT)` wrapper named through the parameter list `all`.
[[nodiscard]] AlVal xa_air_wproof_reparam(auto ps, auto i, auto efs, auto all, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto fs0 = xa_air_wproof_strip_facts(xa_air_v_param_facts(p), nullptr);
    const auto fs = xa_air_wproof_cert_facts(efs, i, all, fs0);
    return xa_air_wproof_reparam(
      al_tail(ps),
      al_fx_add(i, int64_t{1}),
      efs,
      all,
      al_cons(al_if(al_is_null(fs), [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p)); }, [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), fs); }), acc)
    );
  }
}

/// Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`.
[[nodiscard]] AlVal xa_air_wproof_cert_facts(auto efs, auto i, auto all, auto fs) {
  if (al_is_null(efs)) {
    return fs;
  } else if (al_head(al_head(efs)) == i) {
    return xa_air_wproof_cert_facts(
      al_tail(efs),
      i,
      all,
      xa_append_fast(
        fs,
        al_list(al_list("cert", xa_air_wproof_named_fact(al_tail(al_head(efs)), all)))
      )
    );
  } else {
    return xa_air_wproof_cert_facts(al_tail(efs), i, all, fs);
  }
}

/// Attribute list `attrs` without the internal `h-final` marker.
[[nodiscard]] AlVal xa_air_wproof_drop_final(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_equal(al_str(al_head(attrs)), "h-final")) {
    return xa_air_wproof_drop_final(al_tail(attrs), acc);
  } else {
    return xa_air_wproof_drop_final(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
/// without `h-final`; `fn` itself when nothing changes.
[[nodiscard]] AlVal xa_air_wproof_reshape(auto fn, auto efs) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto hf = xa_air_v_has_attr_p(attrs, "h-final");
  const auto blocks = xa_air_fn_blocks(fn);
  const auto b0 = al_if((al_len(blocks) > int64_t{0}), [&]() { return al_at_c<0>(blocks); }, [&]() { return nullptr; });
  const auto cp = al_or(
    al_is_pair(efs),
    [&]() -> AlVal {
      return al_or(
        xa_air_wproof_params_claim_p(xa_air_fn_params(fn)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(b0)),
            [&]() -> AlVal {
              return xa_air_wproof_params_claim_p(xa_air_blk_params(b0));
            }
          );
        }
      );
    }
  );
  if (!(al_truthy(hf) || al_truthy(cp))) {
    return fn;
  } else {
    const auto ps = xa_air_fn_params(fn);
    const auto nps = al_if(al_truthy(cp), [&]() { return xa_air_wproof_reparam(ps, int64_t{0}, efs, ps, nullptr); }, [&]() { return ps; });
    const auto nb0 = [&]() -> AlVal {
      if ((!al_truthy(cp)) || al_is_null(b0)) {
        return b0;
      } else {
        return xa_air_mk_blk(
          xa_air_blk_id(b0),
          xa_air_blk_name(b0),
          xa_air_wproof_reparam(xa_air_blk_params(b0), int64_t{0}, efs, ps, nullptr),
          xa_air_blk_insts(b0),
          xa_air_blk_term(b0),
          xa_air_blk_attrs(b0)
        );
      }
    }();
    const auto nblocks = al_if(al_eq(nb0, b0), [&]() { return blocks; }, [&]() { return xa_air_wproof_vec_with(blocks, int64_t{0}, nb0); });
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      nps,
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      nblocks,
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_wproof_drop_final(attrs, nullptr)
    );
  }
}

/// Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
/// when none carries one.
[[nodiscard]] AlVal xa_air_wproof_strip_ps(auto ps) {
  if (al_truthy(xa_air_wproof_params_claim_p(ps))) {
    return xa_air_wproof_reparam(ps, int64_t{0}, nullptr, ps, nullptr);
  } else {
    return ps;
  }
}

/// Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
/// their instructions' facts.
[[nodiscard]] AlVal xa_air_wproof_strip_raw(auto blks) {
  if (al_truthy(xa_air_wproof_raw_claim_p(blks))) {
    return xa_air_wproof_strip_raw_loop(blks, nullptr);
  } else {
    return blks;
  }
}

/// True when a raw block of `blks` has a parameter or an instruction with a claim fact.
[[nodiscard]] AlVal xa_air_wproof_raw_claim_p(auto blks) {
  if (al_is_null(blks)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_params_claim_p(al_nth(int64_t{1}, al_head(blks)))) ||
    al_truthy(xa_air_wproof_insts_claim_p(al_nth(int64_t{2}, al_head(blks))))) {
    return true;
  } else {
    return xa_air_wproof_raw_claim_p(al_tail(blks));
  }
}

/// True when an instruction of the list `xs` carries a claim fact.
[[nodiscard]] AlVal xa_air_wproof_insts_claim_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(al_head(xs))))) {
    return true;
  } else {
    return xa_air_wproof_insts_claim_p(al_tail(xs));
  }
}

/// Instruction list `xs` with claim facts removed from every instruction.
[[nodiscard]] AlVal xa_air_wproof_strip_insts(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    return xa_air_wproof_strip_insts(
      al_tail(xs),
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x)))) {
          return xa_air_mk_inst(
            xa_air_inst_dsts(x),
            xa_air_inst_op(x),
            xa_air_inst_args(x),
            xa_air_wproof_strip_facts(xa_air_inst_facts(x), nullptr),
            xa_air_inst_src(x),
            xa_air_inst_attrs(x)
          );
        } else {
          return x;
        }
      }(), acc)
    );
  }
}

/// Strip loop of xa-air-wproof-strip-raw.
[[nodiscard]] AlVal xa_air_wproof_strip_raw_loop(auto blks, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    return xa_air_wproof_strip_raw_loop(
      al_tail(blks),
      al_cons(al_list(
        al_nth(int64_t{0}, b),
        xa_air_wproof_strip_ps(al_nth(int64_t{1}, b)),
        al_if(al_truthy(xa_air_wproof_insts_claim_p(al_nth(int64_t{2}, b))), [&]() { return xa_air_wproof_strip_insts(al_nth(int64_t{2}, b), nullptr); }, [&]() { return al_nth(int64_t{2}, b); }),
        al_nth(int64_t{3}, b),
        al_nth(int64_t{4}, b)
      ), acc)
    );
  }
}

/// Copy of vector `v` with slot `i` replaced by `x`.
[[nodiscard]] AlVal xa_air_wproof_vec_with(auto v, auto i, auto x) {
  return xa_air_list_to_vec(xa_air_wproof_vec_with_loop(v, al_fx_sub(al_len(v), int64_t{1}), i, x, nullptr));
}

/// Slots `0..k` of `v` as a list, slot `i` replaced by `x`.
[[nodiscard]] AlVal xa_air_wproof_vec_with_loop(auto v, auto k, auto i, auto x, auto acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    return xa_air_wproof_vec_with_loop(
      v,
      al_fx_sub(k, int64_t{1}),
      i,
      x,
      al_cons(al_if((k == i), [&]() { return x; }, [&]() { return al_vec_ref(v, k); }), acc)
    );
  }
}

/// True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin.
[[nodiscard]] AlVal xa_air_wproof_refs_cert_p(auto fn, auto tbl, auto bases) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_wproof_refs_blks(blocks, int64_t{0}, al_len(blocks), tbl, bases);
}

/// Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`.
[[nodiscard]] AlVal xa_air_wproof_refs_blks(auto blocks, auto b, auto nb, auto tbl, auto bases) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto insts = xa_air_blk_insts(blk);
    return al_or(
      al_and(
        (!al_is_null(term)),
        [&]() -> AlVal {
          return xa_air_wproof_cert_callee_p(xa_air_v_callee_name(xa_air_term_args(term)), tbl, bases);
        }
      ),
      [&]() -> AlVal {
        return al_or(
          xa_air_wproof_refs_insts(insts, int64_t{0}, al_len(insts), tbl, bases),
          [&]() -> AlVal {
            return xa_air_wproof_refs_blks(blocks, al_fx_add(b, int64_t{1}), nb, tbl, bases);
          }
        );
      }
    );
  }
}

/// Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`.
[[nodiscard]] AlVal xa_air_wproof_refs_insts(auto insts, auto i, auto n, auto tbl, auto bases) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto o0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto o = al_if(al_is_str(o0), [&]() { return o0; }, [&]() { return al_str(o0); });
    if ((al_equal(o, "call") || al_equal(o, "call.u")) &&
      al_truthy(xa_air_wproof_cert_callee_p(
        xa_air_v_callee_name(al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); })),
        tbl,
        bases
      ))) {
      return true;
    } else {
      return xa_air_wproof_refs_insts(insts, al_fx_add(i, int64_t{1}), n, tbl, bases);
    }
  }
}

/// True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
/// function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
[[nodiscard]] AlVal xa_air_wproof_cert_callee_p(auto cn, auto tbl, auto bases) {
  if ((!al_is_str(cn)) ||
    (al_is_null(bases) &&
      (!((al_len(cn) >= int64_t{8}) &&
        (al_at_c<0>(cn) == int64_t{95}) &&
        al_string_eq_at(cn, int64_t{0}, "__air_u_"))))) {
    return nullptr;
  } else {
    const auto e = xa_sb_get_val(cn, tbl);
    return al_and(
      (!al_is_null(e)),
      [&]() -> AlVal {
        return al_or(
          al_eq(al_at_c<0>(e), al_sym("twin")),
          [&]() -> AlVal {
            return al_and(
              bases,
              [&]() -> AlVal {
                return (al_eq(al_at_c<0>(e), al_sym("base")) && al_is_str(al_at_c<4>(e)));
              }
            );
          }
        );
      }
    );
  }
}

/// First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
/// is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
/// function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
/// changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
/// guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
[[nodiscard]] AlVal xa_air_wproof_gate(auto fn, auto data_map) {
  const auto tbl = xa_air_wproof_tbl(data_map);
  if (al_is_null(tbl)) {
    return xa_air_wproof_reshape(fn, nullptr);
  } else {
    const auto nm = xa_air_fn_name(fn);
    const auto e = xa_sb_get_val(nm, tbl);
    if ((al_is_null(e) && al_truthy(xa_air_wproof_refs_cert_p(fn, tbl, true))) ||
      ((!al_is_null(e)) &&
        al_is_str(al_at_c<1>(e)) &&
        (!(al_equal(al_at_c<1>(e), xa_air_print_fn(fn))))) ||
      ((!al_is_null(e)) &&
        al_eq(al_at_c<0>(e), al_sym("seen")) &&
        al_truthy(xa_air_wproof_refs_cert_p(fn, tbl, nullptr)))) {
      throw std::runtime_error(al_str(al_cat("wproof: ", al_cat(nm, " changed after certification"))));
    } else if (al_is_null(e)) {
      return xa_air_wproof_reshape(fn, nullptr);
    } else {
      const auto tw_p = al_eq(al_at_c<0>(e), al_sym("twin"));
      const auto f0 = xa_air_wproof_reshape(
        fn,
        al_if(al_truthy(tw_p), [&]() { return al_at_c<2>(e); }, [&]() { return nullptr; })
      );
      const auto f1 = al_if(al_truthy(tw_p), [&]() { return xa_air_l_worker_drop_guards(f0); }, [&]() { return f0; });
      if (al_is_null(al_at_c<3>(e))) {
        return f1;
      } else {
        return xa_air_wproof_retarget_fn(f1, al_at_c<3>(e));
      }
    }
  }
}

/// `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
/// clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
/// naming those twins, so AIR-L revalidation knows which callees are workers.
[[nodiscard]] AlVal xa_air_wproof_retarget_fn(auto fn, auto sm) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_mk_fn(
    xa_air_fn_name(fn),
    xa_air_fn_params(fn),
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    xa_air_list_to_vec(
      xa_air_wproof_rt_blks(
        blocks,
        int64_t{0},
        al_len(blocks),
        xa_air_fn_name(fn),
        sm,
        nullptr
      )
    ),
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    al_cons(al_cons("wproof-calls", al_map_keys(xa_air_wproof_map_targets(al_map_keys(sm), sm, AlMap{}))), xa_air_fn_attrs(fn))
  );
}

/// Retargeted copies of blocks `b..nb-1`.
[[nodiscard]] AlVal xa_air_wproof_rt_blks(auto blocks, auto b, auto nb, auto fname, auto sm, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto te = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return al_get(sm, xa_air_wproof_site_key(b, int64_t{-1})); });
    const auto nterm = [&]() -> AlVal {
      if (al_is_null(te)) {
        return term;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(term),
          xa_air_wproof_rt_args(xa_air_term_args(term), te),
          xa_air_term_src(term),
          xa_append_fast(
            xa_air_term_attrs(term),
            al_list(
              xa_air_wproof_clause(
                fname,
                xa_air_wproof_site_key(b, int64_t{-1}),
                xa_air_term_args(term),
                te
              )
            )
          )
        );
      }
    }();
    return xa_air_wproof_rt_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fname,
      sm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(xa_air_wproof_rt_insts(insts, int64_t{0}, al_len(insts), b, fname, sm, nullptr)),
        nterm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Retargeted copies of instructions `i..n-1` of block `b`.
[[nodiscard]] AlVal xa_air_wproof_rt_insts(auto insts, auto i, auto n, auto b, auto fname, auto sm, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto k = xa_air_wproof_site_key(b, i);
    const auto se = al_get(sm, k);
    return xa_air_wproof_rt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      fname,
      sm,
      al_cons([&]() -> AlVal {
        if (al_is_null(se)) {
          return ins;
        } else {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_wproof_rt_args(xa_air_inst_args(ins), se),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_append_fast(
              xa_air_inst_attrs(ins),
              al_list(xa_air_wproof_clause(fname, k, xa_air_inst_args(ins), se))
            )
          );
        }
      }(), acc)
    );
  }
}

/// Call operands `args` with the callee replaced by the twin of site entry `se`.
[[nodiscard]] AlVal xa_air_wproof_rt_args(auto args, auto se) {
  return al_cons(al_list(xa_air_v_op_tag(al_head(args)), al_head(se)), al_tail(args));
}

/// The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site.
[[nodiscard]] AlVal xa_air_wproof_clause(auto fname, auto key, auto args, auto se) {
  return al_list(
    "wproof",
    al_list(
      al_cat(fname, al_cat("@", key)),
      al_cons("ops", xa_air_wproof_op_names(al_tail(args), nullptr)),
      al_cons("wit", al_nth(int64_t{1}, se))
    )
  );
}

/// SSA names of the `var` operands of `args` (nil for any other operand).
[[nodiscard]] AlVal xa_air_wproof_op_names(auto args, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_op_names(
      al_tail(args),
      al_cons(al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`.
[[nodiscard]] AlVal xa_air_wproof_seed_terms(auto xs, auto ts) {
  if (al_eq(ts, al_sym("bad"))) {
    return al_sym("bad");
  } else if (al_is_null(xs)) {
    return ts;
  } else if (!(al_is_pair(al_head(xs)) &&
    al_is_int(al_nth(int64_t{0}, al_head(xs))) &&
    al_is_str(al_nth(int64_t{1}, al_head(xs))))) {
    return al_sym("bad");
  } else {
    return xa_air_wproof_seed_terms(
      al_tail(xs),
      xa_air_lin_add_term(
        al_nth(int64_t{1}, al_head(xs)),
        (int64_t{0} - al_nth(int64_t{0}, al_head(xs))),
        ts,
        nullptr
      )
    );
  }
}

/// H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
/// exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
/// peer-free fact; anything else leaves `ml` unchanged.
[[nodiscard]] AlVal xa_air_wproof_seed_cert(auto pn, auto f, auto ml) {
  if (!(al_is_pair(f) &&
    al_equal(al_head(f), "len-lin") &&
    al_is_pair(al_tail(f)) &&
    al_is_int(al_nth(int64_t{1}, f)) &&
    al_is_str(pn))) {
    return ml;
  } else {
    const auto k = al_nth(int64_t{1}, f);
    const auto ts = xa_air_wproof_seed_terms(al_tail(al_tail(f)), al_list(al_cons(pn, int64_t{1})));
    const auto d1 = al_if(al_eq(ts, al_sym("bad")), [&]() { return nullptr; }, [&]() { return al_cons((int64_t{0} - k), ts); });
    const auto d2 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return xa_air_lin_sub(al_cons(int64_t{0}, nullptr), d1, int64_t{0}); });
    const auto ml1 = al_if(al_is_null(d2), [&]() { return ml; }, [&]() { return xa_air_lin_record_ge(d2, xa_air_lin_record_ge(d1, ml)); });
    if (al_is_null(al_tail(al_tail(f))) && (k >= int64_t{0}) && al_truthy(xa_air_lin_ok_p(k))) {
      return xa_air_h2l_vs_set_exact(pn, "gen", k, xa_air_h2l_vs_raise(pn, k, ml1));
    } else {
      return ml1;
    }
  }
}

/// Value paired with `k` in the association list `al`, else nil.
[[nodiscard]] AlVal xa_air_wproof_assoc(auto k, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(al)), k)) {
    return al_tail(al_head(al));
  } else {
    return xa_air_wproof_assoc(k, al_tail(al));
  }
}

/// Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off.
[[nodiscard]] AlVal xa_air_wproof_lin_put_off(auto p, auto q, auto c, auto ml) {
  if (al_is_null(p) ||
    al_is_null(q) ||
    al_equal(p, q) ||
    (!al_truthy(xa_air_lin_ok_p(c))) ||
    (c < int64_t{1})) {
    return ml;
  } else {
    const auto k = al_cat(" lin+:", q);
    const auto cur = xa_sb_get_val(k, ml);
    const auto old = xa_air_wproof_assoc(p, cur);
    if ((al_is_int(old) && (old >= c)) || (xa_list_len(cur) >= int64_t{16})) {
      return ml;
    } else {
      return xa_sb_put(k, al_cons(al_cons(p, c), cur), ml);
    }
  }
}

/// Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
/// every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
[[nodiscard]] AlVal xa_air_wproof_lin_add_off(auto op, auto ins, auto subst, auto valtbl, auto blocks, auto ml) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (!((al_equal(op, "h.fx.add") || al_equal(op, "h.add")) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)))) {
    return ml;
  } else {
    const auto kb = xa_air_h2l_bce_const(al_nth(int64_t{1}, args), valtbl, blocks);
    const auto k = al_if(al_is_null(kb), [&]() { return xa_air_h2l_bce_const(al_nth(int64_t{0}, args), valtbl, blocks); }, [&]() { return kb; });
    const auto x = al_if(al_is_null(kb), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{0}, args); });
    const auto xr = xa_air_h2l_vs_root(x, subst);
    const auto bs = al_if(al_is_null(xr), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat("B|", xr), ml); });
    if (al_is_null(k) ||
      (k < int64_t{1}) ||
      (k > int64_t{1024}) ||
      al_is_null(bs) ||
      al_is_null(xa_sb_get_val(al_cat("Z|", al_head(al_head(dsts))), ml))) {
      return ml;
    } else {
      return xa_air_wproof_off_ub(al_head(al_head(dsts)), k, bs, ml);
    }
  }
}

/// Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`.
[[nodiscard]] AlVal xa_air_wproof_off_ub(auto d, auto k, auto bs, auto ml) {
  if (al_is_null(bs)) {
    return ml;
  } else {
    return xa_air_wproof_off_ub(
      d,
      k,
      al_tail(bs),
      xa_air_wproof_off_ub_one(d, k, xa_sb_get_val(al_cat(" lin+:", al_head(bs)), ml), ml)
    );
  }
}

/// Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`.
[[nodiscard]] AlVal xa_air_wproof_off_ub_one(auto d, auto k, auto ents, auto ml) {
  if (al_is_null(ents)) {
    return ml;
  } else if (al_tail(al_head(ents)) >= k) {
    return xa_air_wproof_off_ub_one(
      d,
      k,
      al_tail(ents),
      xa_air_h2l_bce_add_ub(d, al_head(al_head(ents)), ml)
    );
  } else {
    return xa_air_wproof_off_ub_one(d, k, al_tail(ents), ml);
  }
}

/// Vector-family header subtags (plain vector and the packed families), whose count word sits at +3.
[[nodiscard]] AlVal xa_air_wproof_vec_subtag_p(auto k) {
  return (al_is_int(k) &&
    ((k == int64_t{104}) ||
      (k == int64_t{56}) ||
      (k == int64_t{88}) ||
      (k == int64_t{136}) ||
      (k == int64_t{184}) ||
      (k == int64_t{248})));
}

/// Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_l_pdefs(auto blocks, auto b, auto nb, AlMap acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_wproof_l_pdefs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_wproof_l_pdef_ps(xa_air_blk_params(al_vec_ref(blocks, b)), b, int64_t{0}, acc)
    );
  }
}

/// Definitions of the parameters `ps` (position `j` on) of block `b`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_l_pdef_ps(auto ps, auto b, auto j, AlMap acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_wproof_l_pdef_ps(
      al_tail(ps),
      b,
      al_fx_add(j, int64_t{1}),
      al_put(acc, xa_air_v_param_name(al_head(ps)), al_cons(b, j))
    );
  }
}

/// Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_l_edges(auto blocks, auto b, auto nb, AlMap acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_wproof_l_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return acc; }, [&]() { return xa_air_wproof_l_edge_ops(xa_air_term_args(term), b, acc); })
    );
  }
}

/// Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_l_edge_ops(auto ops, auto b, AlMap acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref"))) {
      const auto k = al_nth(int64_t{1}, o);
      return xa_air_wproof_l_edge_ops(
        al_tail(ops),
        b,
        al_put(acc, k, al_cons(al_cons(b, al_nth(int64_t{2}, o)), al_get(acc, k)))
      );
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_wproof_l_edge_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), b, acc);
    } else {
      return xa_air_wproof_l_edge_ops(al_tail(ops), b, acc);
    }
  }
}

/// AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map.
[[nodiscard]] AlVal xa_air_wproof_l_info(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn));
  const auto preds = al_nth(int64_t{0}, cr);
  const auto rpo = al_nth(int64_t{1}, cr);
  const auto sm = xa_air_wproof_succs_v(preds, int64_t{0}, nb, xa_air_mk_vec_fill(nb, nullptr));
  const auto dag_rnv = [&]() -> AlVal {
    if (nb <= xa_air_opt_dense_cap()) {
      const auto rnv = xa_air_opt_rpo_rank(rpo, nb);
      if (al_truthy(xa_air_wproof_dag_p(sm, rnv, int64_t{0}, nb))) {
        return rnv;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  return std::vector<AlVal>{
    fn,
    blocks,
    xa_air_fn_valtbl(fn),
    xa_air_wproof_subst_of(fn),
    al_cons(xa_air_wproof_l_pdefs(blocks, int64_t{0}, nb, {}), xa_air_wproof_l_edges(blocks, int64_t{0}, nb, {})),
    preds,
    rpo,
    al_nth(int64_t{2}, cr),
    int64_t{-1},
    AlMap{},
    sm,
    dag_rnv,
  };
}

/// Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`.
[[nodiscard]] AlVal xa_air_wproof_fi_at(auto fi, auto b) {
  return std::vector<AlVal>{
    al_at_c<0>(fi),
    al_at_c<1>(fi),
    al_at_c<2>(fi),
    al_at_c<3>(fi),
    al_at_c<4>(fi),
    al_at_c<5>(fi),
    al_at_c<6>(fi),
    al_at_c<7>(fi),
    b,
    al_at_c<9>(fi),
    al_if((al_len(fi) > int64_t{10}), [&]() { return al_at_c<10>(fi); }, [&]() { return nullptr; }),
    al_if((al_len(fi) > int64_t{11}), [&]() { return al_at_c<11>(fi); }, [&]() { return nullptr; }),
  };
}

/// Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`.
[[nodiscard]] AlVal xa_air_wproof_fi_ws(auto fi, auto ws) {
  return std::vector<AlVal>{
    al_at_c<0>(fi),
    al_at_c<1>(fi),
    al_at_c<2>(fi),
    al_at_c<3>(fi),
    al_at_c<4>(fi),
    al_at_c<5>(fi),
    al_at_c<6>(fi),
    al_at_c<7>(fi),
    al_at_c<8>(fi),
    ws,
    al_if((al_len(fi) > int64_t{10}), [&]() { return al_at_c<10>(fi); }, [&]() { return nullptr; }),
    al_if((al_len(fi) > int64_t{11}), [&]() { return al_at_c<11>(fi); }, [&]() { return nullptr; }),
  };
}

/// True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
/// through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
[[nodiscard]] AlVal xa_air_wproof_l_tag0_p(auto fi, auto v, auto b, auto steps) {
  if ((!al_is_int(b)) || (b < int64_t{0}) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ps = al_get(al_at_c<5>(fi), b);
    if (al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      al_truthy(xa_air_wproof_l_tag0_edge_p(fi, al_head(ps), b, v))) {
      return true;
    } else if (b == int64_t{0}) {
      return nullptr;
    } else {
      const auto d = al_get(al_at_c<7>(fi), b);
      if (al_is_null(d) || (d == b)) {
        return nullptr;
      } else {
        return xa_air_wproof_l_tag0_p(fi, v, d, al_fx_sub(steps, int64_t{1}));
      }
    }
  }
}

/// True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word.
[[nodiscard]] AlVal xa_air_wproof_l_tag0_edge_p(auto fi, auto p, auto b, auto v) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<1>(fi), p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto tr = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), b))); }, [&]() { return nullptr; });
  const auto c = al_if(al_eq(tr, true), [&]() { return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, targs)); }, [&]() { return nullptr; });
  const auto ca = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(c); });
  const auto a = [&]() -> AlVal {
    if ((!al_is_null(c)) &&
      al_equal(al_str(xa_air_inst_op(c)), "l.eq") &&
      (xa_list_len(ca) == int64_t{2}) &&
      al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, ca), int64_t{0}))) {
      return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, ca));
    } else {
      return nullptr;
    }
  }();
  const auto w = [&]() -> AlVal {
    if ((!al_is_null(a)) &&
      al_equal(al_str(xa_air_inst_op(a)), "l.and") &&
      al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, xa_air_inst_args(a)), int64_t{7}))) {
      return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, xa_air_inst_args(a)));
    } else {
      return nullptr;
    }
  }();
  const auto vr = xa_air_h2l_vs_root(v, al_at_c<3>(fi));
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(w)), "l.val.bits")) {
    return al_equal(xa_air_h2l_vs_root(al_head(xa_air_inst_args(w)), al_at_c<3>(fi)), vr);
  } else if (al_equal(al_str(xa_air_inst_op(w)), "l.or")) {
    return xa_air_wproof_l_bits_of_p(fi, xa_air_inst_args(w), vr);
  } else {
    return nullptr;
  }
}

/// True when one of the operands `ops` is the value word of root `vr`.
[[nodiscard]] AlVal xa_air_wproof_l_bits_of_p(auto fi, auto ops, auto vr) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = xa_air_wproof_l_def(fi, al_head(ops));
    return ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(d)), "l.val.bits") &&
      al_equal(xa_air_h2l_vs_root(al_head(xa_air_inst_args(d)), al_at_c<3>(fi)), vr));
  }())) {
    return true;
  } else {
    return xa_air_wproof_l_bits_of_p(fi, al_tail(ops), vr);
  }
}

/// Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates).
[[nodiscard]] AlVal xa_air_wproof_l_def(auto fi, auto op) {
  const auto r = xa_air_h2l_vs_root(op, al_at_c<3>(fi));
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi));
  }
}

/// Call target of `call.rt` instruction `ins`, else nil.
[[nodiscard]] AlVal xa_air_wproof_rt_name(auto ins) {
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if ((!al_is_null(ins)) &&
    al_equal(al_str(xa_air_inst_op(ins)), "call.rt") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
    return al_str(xa_air_v_op_arg1(al_head(args)));
  } else {
    return nullptr;
  }
}

/// True for an immediate operand `(i k)` with value `k`.
[[nodiscard]] AlVal xa_air_wproof_imm_p(auto op, auto k) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(op)) &&
    (xa_air_v_op_arg1(op) == k));
}

/// Index of the block that defines root `r` of an AIR-L value, else -1.
[[nodiscard]] AlVal xa_air_wproof_l_def_blk(auto fi, auto r) {
  const auto ve = xa_air_v_val_entry(r, al_at_c<2>(fi));
  const auto vb = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{3}, ve); }, [&]() { return nullptr; });
  if (al_is_int(vb)) {
    return vb;
  } else {
    return int64_t{-1};
  }
}

/// True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
/// is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
[[nodiscard]] AlVal xa_air_wproof_l_vec_p(auto fi, auto x, auto b, auto steps) {
  if ((b < int64_t{0}) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ps = al_get(al_at_c<5>(fi), b);
    const auto hit = al_and(
      al_is_pair(ps),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(ps)),
          [&]() -> AlVal {
            return xa_air_wproof_l_subtag_edge_p(fi, al_head(ps), b, x);
          }
        );
      }
    );
    if (al_truthy(hit)) {
      return true;
    } else if (b == int64_t{0}) {
      return nullptr;
    } else {
      const auto d = al_get(al_at_c<7>(fi), b);
      if (al_is_null(d) || (d == b)) {
        return nullptr;
      } else {
        return xa_air_wproof_l_vec_p(fi, x, d, al_fx_sub(steps, int64_t{1}));
      }
    }
  }
}

/// True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
/// closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
[[nodiscard]] AlVal xa_air_wproof_l_vec_kind_p(auto fi, auto x) {
  const auto fs = xa_air_v_val_facts(x, al_at_c<2>(fi));
  return al_or(
    xa_air_h2l_bce_mem_fact_p(al_list("kind", "vec"), fs),
    [&]() -> AlVal {
      return al_or(
        xa_air_h2l_bce_mem_fact_p(al_list("kind", "f64-vec"), fs),
        [&]() -> AlVal {
          return al_or(
            xa_air_h2l_bce_mem_fact_p(al_list("kind", "i64-vec"), fs),
            [&]() -> AlVal {
              return al_or(
                xa_air_h2l_bce_mem_fact_p(al_list("kind", "f32-vec"), fs),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_h2l_bce_mem_fact_p(al_list("kind", "i32-vec"), fs),
                    [&]() -> AlVal {
                      return xa_air_h2l_bce_mem_fact_p(al_list("kind", "u8-vec"), fs);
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

/// True when the edge `p -> b` is the true edge of a vector subtag test of `x`.
[[nodiscard]] AlVal xa_air_wproof_l_subtag_edge_p(auto fi, auto p, auto b, auto x) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<1>(fi), p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto tr = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), b))); }, [&]() { return nullptr; });
  const auto c = al_if(al_eq(tr, true), [&]() { return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, targs)); }, [&]() { return nullptr; });
  const auto ca = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(c); });
  const auto a = [&]() -> AlVal {
    if ((!al_is_null(c)) &&
      al_equal(al_str(xa_air_inst_op(c)), "l.eq") &&
      (xa_list_len(ca) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ca)), al_sym("imm-i")) &&
      al_truthy(xa_air_wproof_vec_subtag_p(xa_air_v_op_arg1(al_nth(int64_t{1}, ca))))) {
      return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, ca));
    } else {
      return nullptr;
    }
  }();
  const auto h = [&]() -> AlVal {
    if ((!al_is_null(a)) &&
      al_equal(al_str(xa_air_inst_op(a)), "l.and") &&
      al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, xa_air_inst_args(a)), int64_t{248}))) {
      return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, xa_air_inst_args(a)));
    } else {
      return nullptr;
    }
  }();
  return al_and(
    (!al_is_null(h)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_inst_op(h)), "l.load"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(h)) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_air_wproof_imm_p(al_nth(int64_t{2}, xa_air_inst_args(h)), int64_t{-5}),
                [&]() -> AlVal {
                  return al_equal(xa_air_h2l_vs_root(al_nth(int64_t{1}, xa_air_inst_args(h)), al_at_c<3>(fi)), x);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
/// `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
[[nodiscard]] AlVal xa_air_wproof_l_fix_p(auto fi, auto op) {
  const auto ins = xa_air_wproof_l_def(fi, op);
  const auto r = xa_air_h2l_vs_root(op, al_at_c<3>(fi));
  if (!al_is_null(ins)) {
    return xa_air_wproof_l_fix_def_p(ins);
  } else {
    const auto pd = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(r, al_head(al_at_c<4>(fi))); });
    const auto eds = [&]() -> AlVal {
      if (al_is_null(pd)) {
        return nullptr;
      } else {
        return xa_sb_get_val(
          xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), al_head(pd))),
          al_tail(al_at_c<4>(fi))
        );
      }
    }();
    return al_and(
      al_is_pair(eds),
      [&]() -> AlVal {
        return al_and(
          (!(al_head(pd) == int64_t{0})),
          [&]() -> AlVal {
            return xa_air_wproof_l_fix_eds_p(fi, eds, al_tail(pd));
          }
        );
      }
    );
  }
}

/// True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition.
[[nodiscard]] AlVal xa_air_wproof_l_fix_eds_p(auto fi, auto eds, auto j) {
  if (al_is_null(eds)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto args = al_tail(al_head(eds));
    return al_and(
      (j < xa_list_len(args)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto d = xa_air_wproof_l_def(fi, al_nth(j, args));
          return al_and((!al_is_null(d)), [&]() -> AlVal { return xa_air_wproof_l_fix_def_p(d); });
        }();
      }
    );
  }())) {
    return xa_air_wproof_l_fix_eds_p(fi, al_tail(eds), j);
  } else {
    return nullptr;
  }
}

/// True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p).
[[nodiscard]] AlVal xa_air_wproof_l_fix_def_p(auto ins) {
  const auto o = al_str(xa_air_inst_op(ins));
  const auto cn = xa_air_wproof_rt_name(ins);
  return al_or(
    al_equal(o, "l.fix.word"),
    [&]() -> AlVal {
      return al_or(
        (al_equal(o, "h.const") &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("imm-i"))),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_is_str(cn),
              [&]() -> AlVal {
                return al_or(al_equal(cn, "rt_b_len"), [&]() -> AlVal { return xa_air_h2l_vs_tlen_rt_p(cn); });
              }
            ),
            [&]() -> AlVal {
              return xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix");
            }
          );
        }
      );
    }
  );
}

/// True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
/// by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
[[nodiscard]] AlVal xa_air_wproof_l_noovf_p(auto fi, auto ovf, auto b) {
  const auto fl = al_nth(int64_t{1}, xa_air_inst_dsts(ovf));
  return al_and(
    al_is_pair(fl),
    [&]() -> AlVal {
      return xa_air_wproof_l_noovf_at(fi, al_head(fl), b, int64_t{64});
    }
  );
}

/// Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`.
[[nodiscard]] AlVal xa_air_wproof_l_noovf_at(auto fi, auto flag, auto b, auto steps) {
  if ((!al_is_int(b)) || (b < int64_t{0}) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ps = al_get(al_at_c<5>(fi), b);
    if (al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      al_truthy(xa_air_wproof_l_false_edge_p(fi, al_head(ps), b, flag))) {
      return true;
    } else if (b == int64_t{0}) {
      return nullptr;
    } else {
      const auto d = al_get(al_at_c<7>(fi), b);
      if (al_is_null(d) || (d == b)) {
        return nullptr;
      } else {
        return xa_air_wproof_l_noovf_at(fi, flag, d, al_fx_sub(steps, int64_t{1}));
      }
    }
  }
}

/// True when the edge `p -> b` is the false edge of a `br` on the variable `flag`.
[[nodiscard]] AlVal xa_air_wproof_l_false_edge_p(auto fi, auto p, auto b, auto flag) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<1>(fi), p));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  return ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    al_eq(xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), b))), al_sym("f")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, targs)), flag));
}

/// Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound.
[[nodiscard]] AlVal xa_air_wproof_nf_add(auto ea, auto eb, auto s) {
  if (al_is_null(ea) || al_is_null(eb)) {
    return nullptr;
  } else if (s == int64_t{1}) {
    return xa_air_lin_sub(
      ea,
      xa_air_lin_sub(al_cons(int64_t{0}, nullptr), eb, int64_t{0}),
      int64_t{0}
    );
  } else {
    return xa_air_lin_sub(ea, eb, int64_t{0});
  }
}

/// Normal form `k * e`, nil past the bound.
[[nodiscard]] AlVal xa_air_wproof_nf_scale(auto e, auto k, [[maybe_unused]] auto acc) {
  if (al_is_null(e)) {
    return nullptr;
  } else {
    return xa_air_wproof_nf_scale_ts(al_tail(e), k, (k * al_head(e)), nullptr);
  }
}

/// Scale loop of xa-air-wproof-nf-scale over terms `ts`.
[[nodiscard]] AlVal xa_air_wproof_nf_scale_ts(auto ts, auto k, auto c0, auto acc) {
  if (!al_truthy(xa_air_lin_ok_p(c0))) {
    return nullptr;
  } else if (al_is_null(ts)) {
    return al_cons(c0, al_reverse(acc));
  } else if (!(al_truthy(xa_air_lin_ok_p((k * al_tail(al_head(ts))))))) {
    return nullptr;
  } else {
    return xa_air_wproof_nf_scale_ts(
      al_tail(ts),
      k,
      c0,
      al_cons(al_cons(al_head(al_head(ts)), (k * al_tail(al_head(ts)))), acc)
    );
  }
}

/// Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
/// definition chain (joins evaluate every incoming argument and must agree).
[[nodiscard]] AlVal xa_air_wproof_l_eval(auto fi, auto op, auto fuel) {
  const auto r = xa_air_h2l_vs_root(op, al_at_c<3>(fi));
  const auto ins = al_if((al_is_null(r) || (fuel <= int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi)); });
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto cn = xa_air_wproof_rt_name(ins);
  if (al_is_null(r) || (fuel <= int64_t{0})) {
    return nullptr;
  } else if (al_is_null(ins)) {
    return xa_air_wproof_l_eval_param(fi, r, fuel);
  } else if (al_equal(o, "h.const") &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
    al_truthy(xa_air_lin_ok_p(xa_air_v_op_arg1(al_head(args))))) {
    return al_cons(xa_air_v_op_arg1(al_head(args)), nullptr);
  } else if (al_is_str(cn) &&
    (al_equal(cn, "rt_b_len") || al_truthy(xa_air_h2l_vs_tlen_rt_p(cn))) &&
    (xa_list_len(args) == int64_t{2})) {
    const auto x = xa_air_h2l_vs_root(al_nth(int64_t{1}, args), al_at_c<3>(fi));
    if (al_is_null(x)) {
      return nullptr;
    } else {
      return al_cons(int64_t{0}, al_list(al_cons(x, int64_t{1})));
    }
  } else if (al_is_str(cn) &&
    (xa_list_len(args) == int64_t{3}) &&
    (al_equal(cn, "rt_add2") || al_equal(cn, "rt_b_add"))) {
    return xa_air_wproof_nf_add(
      xa_air_wproof_l_ev(fi, al_nth(int64_t{1}, args), fuel),
      xa_air_wproof_l_ev(fi, al_nth(int64_t{2}, args), fuel),
      int64_t{1}
    );
  } else if (al_is_str(cn) &&
    (xa_list_len(args) == int64_t{3}) &&
    (al_equal(cn, "rt_sub2") || al_equal(cn, "rt_b_sub"))) {
    return xa_air_wproof_nf_add(
      xa_air_wproof_l_ev(fi, al_nth(int64_t{1}, args), fuel),
      xa_air_wproof_l_ev(fi, al_nth(int64_t{2}, args), fuel),
      int64_t{-1}
    );
  } else if (al_is_str(cn) &&
    (xa_list_len(args) == int64_t{3}) &&
    (al_equal(cn, "rt_mul2") || al_equal(cn, "rt_b_mul"))) {
    return xa_air_wproof_l_eval_mul(fi, al_nth(int64_t{1}, args), al_nth(int64_t{2}, args), fuel);
  } else if (al_equal(o, "h.refine") && al_is_pair(args)) {
    return xa_air_wproof_l_ev(fi, al_head(args), fuel);
  } else if (al_equal(o, "l.fix.word")) {
    const auto e = xa_air_wproof_l_ieval(
      xa_air_wproof_fi_at(fi, xa_air_wproof_l_def_blk(fi, r)),
      al_head(args),
      al_fx_sub(fuel, int64_t{1})
    );
    if (al_is_pair(e) && (al_head(e) == int64_t{8})) {
      return al_tail(e);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped).
[[nodiscard]] AlVal xa_air_wproof_l_ev(auto fi, auto op, auto fuel) {
  return xa_air_wproof_l_eval(fi, op, al_fx_sub(fuel, int64_t{1}));
}

/// Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent.
[[nodiscard]] AlVal xa_air_wproof_l_iev(auto fi, auto op, auto fuel) {
  return xa_air_wproof_l_ieval(fi, op, al_fx_sub(fuel, int64_t{1}));
}

/// Normal form of a multiplication by an integer constant (either operand order), or nil.
[[nodiscard]] AlVal xa_air_wproof_l_eval_mul(auto fi, auto a, auto b, auto fuel) {
  const auto ea = xa_air_wproof_l_eval(fi, a, al_fx_sub(fuel, int64_t{1}));
  const auto eb = xa_air_wproof_l_eval(fi, b, al_fx_sub(fuel, int64_t{1}));
  if (al_is_null(ea) || al_is_null(eb)) {
    return nullptr;
  } else if (al_is_null(al_tail(ea))) {
    return xa_air_wproof_nf_scale(eb, al_head(ea), nullptr);
  } else if (al_is_null(al_tail(eb))) {
    return xa_air_wproof_nf_scale(ea, al_head(eb), nullptr);
  } else {
    return nullptr;
  }
}

/// Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form.
[[nodiscard]] AlVal xa_air_wproof_l_eval_param(auto fi, auto r, auto fuel) {
  const auto pd = xa_sb_get_val(r, al_head(al_at_c<4>(fi)));
  const auto eds = [&]() -> AlVal {
    if (al_is_null(pd)) {
      return nullptr;
    } else {
      return xa_sb_get_val(
        xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), al_head(pd))),
        al_tail(al_at_c<4>(fi))
      );
    }
  }();
  if (al_is_null(eds) || (al_head(pd) == int64_t{0})) {
    return nullptr;
  } else {
    return xa_air_wproof_l_eval_eds(fi, eds, al_tail(pd), fuel, nullptr, true);
  }
}

/// Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate.
[[nodiscard]] AlVal xa_air_wproof_l_eval_eds(auto fi, auto eds, auto j, auto fuel, auto acc, auto first) {
  if (al_is_null(eds)) {
    return acc;
  } else {
    const auto args = al_tail(al_head(eds));
    const auto e = al_if((j < xa_list_len(args)), [&]() { return xa_air_wproof_l_eval(fi, al_nth(j, args), al_fx_sub(fuel, int64_t{1})); }, [&]() { return nullptr; });
    if (al_is_null(e)) {
      return nullptr;
    } else if (al_truthy(first) || al_equal(e, acc)) {
      return xa_air_wproof_l_eval_eds(fi, al_tail(eds), j, fuel, e, nullptr);
    } else if (al_truthy([&]() -> AlVal {
      const auto d = xa_air_lin_sub(e, acc, int64_t{0});
      return (al_is_pair(d) && (al_head(d) == int64_t{0}) && al_is_null(al_tail(d)));
    }())) {
      return xa_air_wproof_l_eval_eds(fi, al_tail(eds), j, fuel, acc, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
/// 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
/// block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
[[nodiscard]] AlVal xa_air_wproof_l_ieval(auto fi, auto op, auto fuel) {
  const auto ins = al_if((fuel <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_wproof_l_def(fi, op); });
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_is_null(ins)) {
    return nullptr;
  } else if ((al_equal(o, "l.add.ovf") || al_equal(o, "l.sub.ovf") || al_equal(o, "l.mul.ovf")) &&
    (!(al_truthy(xa_air_wproof_l_noovf_p(fi, ins, al_at_c<8>(fi)))))) {
    return nullptr;
  } else if (al_equal(o, "l.val.bits")) {
    if (al_truthy(xa_air_wproof_l_fix_p(fi, al_head(args))) ||
      al_truthy(xa_air_wproof_l_tag0_p(fi, al_head(args), al_at_c<8>(fi), int64_t{64}))) {
      const auto e = xa_air_wproof_l_eval(fi, al_head(args), al_fx_sub(fuel, int64_t{1}));
      if (al_is_null(e)) {
        return nullptr;
      } else {
        return al_cons(int64_t{8}, e);
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.load") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{2}, args), int64_t{3}))) {
    const auto x = xa_air_h2l_vs_root(al_nth(int64_t{1}, args), al_at_c<3>(fi));
    if ((!al_is_null(x)) &&
      (al_truthy(xa_air_wproof_l_vec_kind_p(fi, x)) ||
        al_truthy(xa_air_wproof_l_vec_p(
          fi,
          x,
          xa_air_wproof_l_def_blk(fi, al_head(al_head(xa_air_inst_dsts(ins)))),
          int64_t{64}
        )))) {
      return al_cons(int64_t{1}, al_cons(int64_t{0}, al_list(al_cons(x, int64_t{1}))));
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.shl") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, args), int64_t{3}))) {
    const auto e = xa_air_wproof_l_iev(fi, al_head(args), fuel);
    if (al_is_pair(e) &&
      (al_head(e) == int64_t{1}) &&
      al_truthy(xa_air_wproof_small_nf_p(al_tail(e)))) {
      return al_cons(int64_t{8}, al_tail(e));
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.sar") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, args), int64_t{3}))) {
    const auto e = xa_air_wproof_l_iev(fi, al_head(args), fuel);
    if (al_is_pair(e) && (al_head(e) == int64_t{8})) {
      return al_cons(int64_t{1}, al_tail(e));
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.add.ovf") || al_equal(o, "l.sub.ovf") || al_equal(o, "l.add")) {
    return xa_air_wproof_l_ieval_add(fi, o, args, fuel);
  } else if (al_equal(o, "l.mul.ovf")) {
    return xa_air_wproof_l_ieval_mul(fi, args, fuel);
  } else {
    return nullptr;
  }
}

/// `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
/// an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
[[nodiscard]] AlVal xa_air_wproof_l_ieval_add(auto fi, auto o, auto args0, auto fuel) {
  const auto args = [&]() -> AlVal {
    if ((!(al_equal(o, "l.sub.ovf"))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args0)), al_sym("imm-i"))) {
      return al_list(al_nth(int64_t{1}, args0), al_nth(int64_t{0}, args0));
    } else {
      return args0;
    }
  }();
  const auto ea = xa_air_wproof_l_ieval(fi, al_nth(int64_t{0}, args), al_fx_sub(fuel, int64_t{1}));
  const auto b = al_nth(int64_t{1}, args);
  const auto eb = [&]() -> AlVal {
    if (al_is_null(ea)) {
      return nullptr;
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
      const auto m = xa_air_v_op_arg1(b);
      if (al_is_int(m) &&
        (al_mod(m, al_head(ea)) == int64_t{0}) &&
        al_truthy(xa_air_lin_ok_p(al_fx_div(m, al_head(ea))))) {
        return al_cons(al_head(ea), al_cons(al_fx_div(m, al_head(ea)), nullptr));
      } else {
        return nullptr;
      }
    } else {
      return xa_air_wproof_l_ieval(fi, b, al_fx_sub(fuel, int64_t{1}));
    }
  }();
  const auto s = (al_equal(o, "l.sub.ovf") ? int64_t{-1} : int64_t{1});
  const auto sum = al_if((al_is_null(eb) || (!(al_head(ea) == al_head(eb)))), [&]() { return nullptr; }, [&]() { return xa_air_wproof_nf_add(al_tail(ea), al_tail(eb), s); });
  if (al_is_null(sum)) {
    return nullptr;
  } else if (al_equal(o, "l.add") && (!al_truthy(xa_air_wproof_small_nf_p(sum)))) {
    return nullptr;
  } else {
    return al_cons(al_head(ea), sum);
  }
}

/// `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
/// factor is a multiple of 8, else at scale 1.
[[nodiscard]] AlVal xa_air_wproof_l_ieval_mul(auto fi, auto args, auto fuel) {
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto imm_a = al_eq(xa_air_v_op_tag(a), al_sym("imm-i"));
  const auto m = [&]() -> AlVal {
    if (al_truthy(imm_a)) {
      return xa_air_v_op_arg1(a);
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
      return xa_air_v_op_arg1(b);
    } else {
      return nullptr;
    }
  }();
  const auto e = [&]() -> AlVal {
    if (al_is_int(m)) {
      return xa_air_wproof_l_iev(
        fi,
        al_if(al_truthy(imm_a), [&]() { return b; }, [&]() { return a; }),
        fuel
      );
    } else {
      return nullptr;
    }
  }();
  const auto f = al_if(al_is_null(e), [&]() { return int64_t{0}; }, [&]() { return (m * al_head(e)); });
  if (al_is_null(e) || (!al_truthy(xa_air_lin_ok_p(f)))) {
    return nullptr;
  } else if (al_mod(f, int64_t{8}) == int64_t{0}) {
    const auto x = xa_air_wproof_nf_scale(al_tail(e), al_fx_div(f, int64_t{8}), nullptr);
    if (al_is_null(x)) {
      return nullptr;
    } else {
      return al_cons(int64_t{8}, x);
    }
  } else {
    const auto x = xa_air_wproof_nf_scale(al_tail(e), f, nullptr);
    if (al_is_null(x)) {
      return nullptr;
    } else {
      return al_cons(int64_t{1}, x);
    }
  }
}

/// True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
/// magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
[[nodiscard]] AlVal xa_air_wproof_small_nf_p(auto e) {
  return al_and(
    (xa_list_len(al_tail(e)) <= int64_t{4}),
    [&]() -> AlVal {
      return al_and(
        xa_air_lin_ok_p(al_head(e)),
        [&]() -> AlVal {
          return (xa_air_wproof_small_ts_p(al_tail(e), int64_t{0}) <= int64_t{1024});
        }
      );
    }
  );
}

/// Sum of the coefficient magnitudes of `ts` (from `acc`).
[[nodiscard]] AlVal xa_air_wproof_small_ts_p(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_air_wproof_small_ts_p(
      al_tail(ts),
      (acc + al_if((al_tail(al_head(ts)) < int64_t{0}), [&]() { return (int64_t{0} - al_tail(al_head(ts))); }, [&]() { return al_tail(al_head(ts)); }))
    );
  }
}

/// Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`).
[[nodiscard]] AlVal xa_air_wproof_l_cond_rels(auto fi, auto c_op, auto truth) {
  const auto ins = xa_air_wproof_l_def(fi, c_op);
  const auto r = al_if(al_is_null(ins), [&]() { return xa_air_h2l_vs_root(c_op, al_at_c<3>(fi)); }, [&]() { return nullptr; });
  if (al_is_null(ins) && al_is_str(r)) {
    return xa_air_wproof_l_join_rels(fi, r, truth);
  } else {
    return xa_air_wproof_l_cmp_rels(fi, ins, truth);
  }
}

/// Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`.
[[nodiscard]] AlVal xa_air_wproof_l_join_rels(auto fi, auto r, auto truth) {
  const auto pd = xa_sb_get_val(r, al_head(al_at_c<4>(fi)));
  const auto eds = [&]() -> AlVal {
    if (al_is_null(pd)) {
      return nullptr;
    } else {
      return xa_sb_get_val(
        xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), al_head(pd))),
        al_tail(al_at_c<4>(fi))
      );
    }
  }();
  if (al_is_null(eds)) {
    return nullptr;
  } else {
    return xa_air_wproof_l_join_eds(fi, eds, al_tail(pd), truth, nullptr, true);
  }
}

/// Intersection over incoming edges `eds` of the relations their argument `j` establishes.
[[nodiscard]] AlVal xa_air_wproof_l_join_eds(auto fi, auto eds, auto j, auto truth, auto acc, auto first) {
  if (al_is_null(eds)) {
    return acc;
  } else {
    const auto args = al_tail(al_head(eds));
    const auto rs = al_if((j < xa_list_len(args)), [&]() { return xa_air_wproof_l_cmp_rels(fi, xa_air_wproof_l_def(fi, al_nth(j, args)), truth); }, [&]() { return nullptr; });
    if (al_is_null(rs)) {
      return nullptr;
    } else {
      return xa_air_wproof_l_join_eds(
        fi,
        al_tail(eds),
        j,
        truth,
        al_if(al_truthy(first), [&]() { return rs; }, [&]() { return xa_air_wproof_rels_and(acc, rs, nullptr); }),
        nullptr
      );
    }
  }
}

/// Relations of one AIR-L comparison instruction `ins` with value `truth`.
[[nodiscard]] AlVal xa_air_wproof_l_cmp_rels(auto fi0, auto ins, auto truth) {
  const auto fi = [&]() -> AlVal {
    if (al_is_null(ins)) {
      return fi0;
    } else {
      return xa_air_wproof_fi_at(
        fi0,
        xa_air_wproof_l_def_blk(fi0, al_head(al_head(xa_air_inst_dsts(ins))))
      );
    }
  }();
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto a = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
  const auto b = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_wproof_l_def(fi, al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
  if (!(xa_list_len(args) == int64_t{2})) {
    return nullptr;
  } else if (al_equal(o, "l.eq") &&
    al_truthy(truth) &&
    (!al_is_null(a)) &&
    (!al_is_null(b)) &&
    al_equal(al_str(xa_air_inst_op(a)), "l.val.bits") &&
    al_equal(al_str(xa_air_inst_op(b)), "l.val.bits")) {
    return xa_air_wproof_l_diff_rel(
      xa_air_wproof_l_eval(fi, al_head(xa_air_inst_args(a)), int64_t{32}),
      xa_air_wproof_l_eval(fi, al_head(xa_air_inst_args(b)), int64_t{32})
    );
  } else if (al_equal(o, "l.eq") && al_truthy(truth)) {
    const auto ea = xa_air_wproof_l_ieval(fi, al_nth(int64_t{0}, args), int64_t{32});
    const auto eb = xa_air_wproof_l_ieval(fi, al_nth(int64_t{1}, args), int64_t{32});
    if (al_is_pair(ea) && al_is_pair(eb) && (al_head(ea) == al_head(eb))) {
      return xa_air_wproof_l_diff_rel(al_tail(ea), al_tail(eb));
    } else {
      return nullptr;
    }
  } else if (((al_equal(o, "l.ne") && al_truthy(truth)) || (al_equal(o, "l.eq") && (!al_truthy(truth)))) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, args), int64_t{7})) &&
    (!al_is_null(a)) &&
    al_equal(al_str(xa_air_inst_op(a)), "l.val.bits")) {
    const auto q = xa_air_wproof_l_def(fi, al_head(xa_air_inst_args(a)));
    const auto qa = al_if(al_is_null(q), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(q); });
    if (al_equal(xa_air_wproof_rt_name(q), "rt_b_num_eq") && (xa_list_len(qa) == int64_t{3})) {
      return xa_air_wproof_l_diff_rel(
        xa_air_wproof_l_eval(fi, al_nth(int64_t{1}, qa), int64_t{32}),
        xa_air_wproof_l_eval(fi, al_nth(int64_t{2}, qa), int64_t{32})
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// `(list ea - eb)` when both forms exist and the difference has a length term, else nil.
[[nodiscard]] AlVal xa_air_wproof_l_diff_rel(auto ea, auto eb) {
  const auto d = al_if((al_is_null(ea) || al_is_null(eb)), [&]() { return nullptr; }, [&]() { return xa_air_lin_sub(ea, eb, int64_t{0}); });
  if (al_is_pair(d) && al_is_pair(al_tail(d))) {
    return al_list(d);
  } else {
    return nullptr;
  }
}

/// W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
/// lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
[[nodiscard]] AlVal xa_air_wproof_l_ctor_rel(auto fi, auto r) {
  const auto ins = xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi));
  const auto cn = xa_air_wproof_rt_name(ins);
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto k = al_if(((!al_is_null(ins)) && al_equal(al_str(xa_air_inst_op(ins)), "l.tag")), [&]() { return xa_air_wproof_vec_count(xa_air_wproof_obj_atoms(fi, r)); }, [&]() { return nullptr; });
  if (al_is_int(k)) {
    return al_cons((int64_t{0} - k), al_list(al_cons(r, int64_t{1})));
  } else if (al_is_str(cn) &&
    al_truthy(xa_air_wproof_make_rt_p(cn)) &&
    (xa_list_len(args) == int64_t{3})) {
    const auto en = xa_air_wproof_l_eval(fi, al_nth(int64_t{1}, args), int64_t{32});
    if (al_is_null(en)) {
      return nullptr;
    } else {
      return xa_air_lin_sub(al_cons(int64_t{0}, al_list(al_cons(r, int64_t{1}))), en, int64_t{0});
    }
  } else {
    return nullptr;
  }
}

/// `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil.
[[nodiscard]] AlVal xa_air_wproof_clause_of(auto attrs) {
  return xa_air_v_get_attr(attrs, "wproof");
}

/// Attribute list `attrs` without its `wproof` clause.
[[nodiscard]] AlVal xa_air_wproof_drop_clause(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), "wproof")) {
    return xa_air_wproof_drop_clause(al_tail(attrs), acc);
  } else {
    return xa_air_wproof_drop_clause(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims.
[[nodiscard]] AlVal xa_air_wproof_wit_facts(auto wits, auto acc) {
  if (al_is_null(wits)) {
    return al_reverse(acc);
  } else {
    const auto w = al_head(wits);
    if (al_is_pair(w) &&
      al_is_int(al_nth(int64_t{0}, w)) &&
      al_is_pair(al_tail(w)) &&
      al_is_pair(al_tail(al_tail(w))) &&
      al_is_pair(al_nth(int64_t{2}, w))) {
      return xa_air_wproof_wit_facts(
        al_tail(wits),
        al_cons(al_cons(al_nth(int64_t{0}, w), al_nth(int64_t{2}, w)), acc)
      );
    } else {
      return xa_air_wproof_wit_facts(al_tail(wits), al_cons(al_sym("bad"), acc));
    }
  }
}

/// True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
/// call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
/// through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
/// `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
[[nodiscard]] AlVal xa_air_wproof_l_site_ok_p(auto fi, auto b, auto i, auto args, auto cl, auto ins) {
  const auto wits = al_if((al_is_pair(cl) && al_is_pair(al_tail(cl)) && al_is_pair(al_nth(int64_t{2}, cl))), [&]() { return al_tail(al_nth(int64_t{2}, cl)); }, [&]() { return nullptr; });
  const auto need = xa_air_wproof_wit_facts(wits, nullptr);
  const auto fn = al_at_c<0>(fi);
  if (al_is_null(need) || al_truthy(xa_air_wproof_fact_mem_p(al_sym("bad"), need))) {
    return nullptr;
  } else {
    const auto w12 = xa_air_wproof_site_facts(fi, b, i, args, ins, true);
    const auto gefs = xa_air_wproof_fit_facts(xa_air_wproof_twin_facts(fn), fn, nullptr);
    const auto roots = al_if(al_is_null(gefs), [&]() { return nullptr; }, [&]() { return xa_air_wproof_arg_roots(args, al_at_c<3>(fi), nullptr); });
    const auto w3 = [&]() -> AlVal {
      if (al_is_null(gefs) ||
        (!(al_truthy(xa_air_wproof_kf_p(fi, AlMap{}, int64_t{0}, int64_t{-1}, b, i))))) {
        return nullptr;
      } else {
        return xa_air_wproof_w3_facts(
          gefs,
          xa_air_fn_params(fn),
          roots,
          xa_air_wproof_pos_map(roots, int64_t{0}, AlMap{}),
          nullptr
        );
      }
    }();
    const auto have = xa_air_wproof_facts_union(w12, w3);
    return xa_air_wproof_facts_sub_p(
      need,
      xa_air_wproof_facts_union(have, xa_air_wproof_shape_up(need, have, nullptr))
    );
  }
}

/// Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
/// re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
/// `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
[[nodiscard]] AlVal xa_air_wproof_l_site(auto fi, auto b, auto i, auto args, auto attrs, auto ins, auto strict) {
  const auto cn = xa_air_v_callee_name(args);
  const auto cl = xa_air_wproof_clause_of(attrs);
  const auto fname = xa_air_fn_name(al_at_c<0>(fi));
  const auto ok = al_and(
    al_is_pair(cl),
    [&]() -> AlVal {
      return xa_air_wproof_l_site_ok_p(fi, b, i, al_tail(args), al_tail(cl), ins);
    }
  );
  const auto pt = xa_air_wproof_partner(cn);
  if (al_truthy(ok)) {
    return std::vector<AlVal>{
      args,
      xa_append_fast(
        xa_air_wproof_drop_clause(attrs, nullptr),
        al_list(
          al_list(
            "wproof",
            al_list(
              al_head(al_tail(cl)),
              al_cons("ops", xa_air_wproof_op_names(al_tail(args), nullptr)),
              al_nth(int64_t{2}, al_tail(cl))
            )
          )
        )
      ),
      nullptr,
    };
  } else if (al_truthy(strict)) {
    return std::vector<AlVal>{
      args,
      attrs,
      al_cat("[AIR verify] ", al_cat(fname, al_cat(": call of worker ", al_cat(cn, " without a valid (wproof ...) witness (C-U1/C-U2)")))),
    };
  } else if (al_is_null(pt)) {
    throw std::runtime_error(al_str(al_cat("wproof: no same-rep demotion target for ", fname)));
  } else {
    return std::vector<AlVal>{
      al_cons(al_list(xa_air_v_op_tag(al_head(args)), pt), al_tail(args)),
      xa_air_wproof_drop_clause(attrs, nullptr),
      nullptr,
    };
  }
}

/// True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
/// function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
[[nodiscard]] AlVal xa_air_wproof_worker_call_p(auto op, auto args, auto ws) {
  return al_and(
    (al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "tailcall") ||
      al_equal(op, "tailcall.u")),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
            [&]() -> AlVal {
              return xa_sb_has_p(xa_air_v_callee_name(args), ws);
            }
          );
        }
      );
    }
  );
}

/// Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`.
[[nodiscard]] AlVal xa_air_wproof_fn_workers(auto fn, auto acc) {
  return xa_air_wproof_names_set(xa_air_wproof_calls_of(fn), acc);
}

/// Names of the `wproof-calls` attribute of `fn`.
[[nodiscard]] AlVal xa_air_wproof_calls_of(auto fn) {
  return xa_air_wproof_attr_tail(xa_air_fn_attrs(fn), "wproof-calls");
}

/// Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil.
[[nodiscard]] AlVal xa_air_wproof_attr_tail(auto attrs, auto k) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), k)) {
    return al_tail(al_head(attrs));
  } else {
    return xa_air_wproof_attr_tail(al_tail(attrs), k);
  }
}

/// Set `acc` with every string of `xs` added.
[[nodiscard]] AlVal xa_air_wproof_names_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_wproof_names_set(
      al_tail(xs),
      al_if(al_is_str(al_head(xs)), [&]() { return xa_sb_put(al_head(xs), true, acc); }, [&]() { return acc; })
    );
  }
}

/// True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause.
[[nodiscard]] AlVal xa_air_wproof_l_has_sites_p(auto fn, auto ws) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_wproof_l_has_blks(blocks, int64_t{0}, al_len(blocks), ws);
}

/// Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p.
[[nodiscard]] AlVal xa_air_wproof_l_has_blks(auto blocks, auto b, auto nb, auto ws) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto insts = xa_air_blk_insts(blk);
    return al_or(
      al_and(
        (!al_is_null(term)),
        [&]() -> AlVal {
          return al_or(
            xa_air_wproof_worker_call_p(al_str(xa_air_term_op(term)), xa_air_term_args(term), ws),
            [&]() -> AlVal {
              return al_is_pair(xa_air_wproof_clause_of(xa_air_term_attrs(term)));
            }
          );
        }
      ),
      [&]() -> AlVal {
        return al_or(
          xa_air_wproof_l_has_insts(insts, int64_t{0}, al_len(insts), ws),
          [&]() -> AlVal {
            return xa_air_wproof_l_has_blks(blocks, al_fx_add(b, int64_t{1}), nb, ws);
          }
        );
      }
    );
  }
}

/// Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p.
[[nodiscard]] AlVal xa_air_wproof_l_has_insts(auto insts, auto i, auto n, auto ws) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_vec_ref(insts, i);
    return al_or(
      xa_air_wproof_worker_call_p(al_str(xa_air_inst_op(ins)), xa_air_inst_args(ins), ws),
      [&]() -> AlVal {
        return al_is_pair(xa_air_wproof_clause_of(xa_air_inst_attrs(ins)));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_wproof_l_has_insts(insts, al_fx_add(i, int64_t{1}), n, ws);
  }
}

/// Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`.
[[nodiscard]] AlVal xa_air_wproof_l_insts(auto fi, auto insts, auto i, auto n, auto b, auto ins, auto strict, auto acc, auto errs) {
  if (i >= n) {
    return al_cons(al_reverse(acc), errs);
  } else {
    const auto x = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(x));
    const auto args = xa_air_inst_args(x);
    const auto site = al_or(
      xa_air_wproof_worker_call_p(op, args, al_at_c<9>(fi)),
      [&]() -> AlVal {
        return al_is_pair(xa_air_wproof_clause_of(xa_air_inst_attrs(x)));
      }
    );
    const auto r = al_if(al_truthy(site), [&]() { return xa_air_wproof_l_site(fi, b, i, args, xa_air_inst_attrs(x), ins, strict); }, [&]() { return nullptr; });
    return xa_air_wproof_l_insts(
      fi,
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      ins,
      strict,
      al_cons([&]() -> AlVal {
        if (al_is_null(r)) {
          return x;
        } else {
          return xa_air_mk_inst(
            xa_air_inst_dsts(x),
            xa_air_inst_op(x),
            al_at_c<0>(r),
            xa_air_inst_facts(x),
            xa_air_inst_src(x),
            al_at_c<1>(r)
          );
        }
      }(), acc),
      al_if(((!al_is_null(r)) && al_is_str(al_at_c<2>(r))), [&]() { return al_cons(al_at_c<2>(r), errs); }, [&]() { return errs; })
    );
  }
}

/// Checked copies of blocks `b..nb-1`: `(blocks . errs)`.
[[nodiscard]] AlVal xa_air_wproof_l_blks(auto fi, auto b, auto nb, auto ins, auto strict, auto acc, auto errs) {
  if (b >= nb) {
    return al_cons(al_reverse(acc), errs);
  } else {
    const auto blk = al_vec_ref(al_at_c<1>(fi), b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_wproof_l_insts(
      fi,
      insts,
      int64_t{0},
      al_len(insts),
      b,
      ins,
      strict,
      nullptr,
      errs
    );
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto tsite = al_and(
      (!al_is_null(term)),
      [&]() -> AlVal {
        return al_or(
          xa_air_wproof_worker_call_p(top, xa_air_term_args(term), al_at_c<9>(fi)),
          [&]() -> AlVal {
            return al_is_pair(xa_air_wproof_clause_of(xa_air_term_attrs(term)));
          }
        );
      }
    );
    const auto tr = [&]() -> AlVal {
      if (al_truthy(tsite)) {
        return xa_air_wproof_l_site(
          fi,
          b,
          int64_t{-1},
          xa_air_term_args(term),
          xa_air_term_attrs(term),
          ins,
          strict
        );
      } else {
        return nullptr;
      }
    }();
    const auto nterm = [&]() -> AlVal {
      if (al_is_null(tr)) {
        return term;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(term),
          al_at_c<0>(tr),
          xa_air_term_src(term),
          al_at_c<1>(tr)
        );
      }
    }();
    return xa_air_wproof_l_blks(
      fi,
      al_fx_add(b, int64_t{1}),
      nb,
      ins,
      strict,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(al_head(ir)),
        nterm,
        xa_air_blk_attrs(blk)
      ), acc),
      al_if(((!al_is_null(tr)) && al_is_str(al_at_c<2>(tr))), [&]() { return al_cons(al_at_c<2>(tr), al_tail(ir)); }, [&]() { return al_tail(ir); })
    );
  }
}

/// `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
/// or that carries a clause (demoting, or with `strict` reporting).
[[nodiscard]] AlVal xa_air_wproof_l_run(auto fn, auto strict, auto ws) {
  if (!(al_truthy(xa_air_wproof_l_has_sites_p(fn, ws)))) {
    return al_cons(fn, nullptr);
  } else {
    const auto fi = xa_air_wproof_fi_ws(xa_air_wproof_l_info(fn), ws);
    const auto ins = xa_air_wproof_rels_walk(fi, al_at_c<6>(fi), true, AlMap{});
    const auto r = xa_air_wproof_l_blks(
      fi,
      int64_t{0},
      al_len(al_at_c<1>(fi)),
      ins,
      strict,
      nullptr,
      nullptr
    );
    return al_cons(xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_list_to_vec(al_head(r)),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_fn_attrs(fn)
    ), al_tail(r));
  }
}

/// AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
/// demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
[[nodiscard]] AlVal xa_air_wproof_l_check(auto lfn) {
  return al_head(xa_air_wproof_l_run(lfn, nullptr, xa_air_wproof_fn_workers(lfn, AlMap{})));
}

/// Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`.
[[nodiscard]] AlVal xa_air_wproof_u2_ops(auto ops, auto fname, auto ws, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    return xa_air_wproof_u2_ops(
      al_tail(ops),
      fname,
      ws,
      [&]() -> AlVal {
        if (al_is_pair(o) &&
          (al_eq(al_head(o), al_sym("imm-sym")) || al_eq(al_head(o), al_sym("imm-str"))) &&
          al_truthy(xa_sb_has_p(al_str(al_nth(int64_t{1}, o)), ws))) {
          return al_cons(al_cat("[AIR verify] ", al_cat(fname, al_cat(": worker ", al_cat(al_str(al_nth(int64_t{1}, o)), " referenced outside a direct call (C-U2)")))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee.
[[nodiscard]] AlVal xa_air_wproof_u2_blks(auto blocks, auto b, auto nb, auto fname, auto ws, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto a1 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return acc;
      } else {
        return xa_air_wproof_u2_ops(
          al_if(al_truthy(xa_air_wproof_worker_call_p(al_str(xa_air_term_op(term)), xa_air_term_args(term), ws)), [&]() { return al_tail(xa_air_term_args(term)); }, [&]() { return xa_air_term_args(term); }),
          fname,
          ws,
          acc
        );
      }
    }();
    return xa_air_wproof_u2_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fname,
      ws,
      xa_air_wproof_u2_insts(xa_air_blk_insts(blk), int64_t{0}, fname, ws, a1)
    );
  }
}

/// C-U2 errors of instructions `i..`.
[[nodiscard]] AlVal xa_air_wproof_u2_insts(auto insts, auto i, auto fname, auto ws, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto x = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(x);
    return xa_air_wproof_u2_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      fname,
      ws,
      xa_air_wproof_u2_ops(
        al_if(al_truthy(xa_air_wproof_worker_call_p(al_str(xa_air_inst_op(x)), args, ws)), [&]() { return al_tail(args); }, [&]() { return args; }),
        fname,
        ws,
        acc
      )
    );
  }
}

/// Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
/// every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
/// clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
/// xa-air-wproof-fact-errs; errors are consed onto `errs`.
[[nodiscard]] AlVal xa_air_wproof_verify_fns(auto fns, auto tm, auto errs) {
  if (al_is_null(fns)) {
    return errs;
  } else {
    const auto fn = al_head(fns);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto fname = al_str(xa_air_fn_name(fn));
    const auto ws = xa_air_wproof_fn_workers(fn, tm);
    const auto e1 = al_if((al_is_vec(blocks) && al_truthy(xa_air_wproof_l_has_sites_p(fn, ws))), [&]() { return xa_append_fast(al_tail(xa_air_wproof_l_run(fn, true, ws)), errs); }, [&]() { return errs; });
    const auto e2 = al_if(al_is_vec(blocks), [&]() { return xa_air_wproof_u2_blks(blocks, int64_t{0}, al_len(blocks), fname, ws, e1); }, [&]() { return e1; });
    const auto e3 = al_if(al_truthy(xa_air_wproof_cert_left_p(xa_air_fn_params(fn))), [&]() { return al_cons(al_cat("[AIR verify] ", al_cat(fname, ": internal (cert ...) fact on a parameter (C-F2)")), e2); }, [&]() { return e2; });
    const auto e4 = al_if(al_is_vec(blocks), [&]() { return xa_air_wproof_fact_errs(fn, fname, e3); }, [&]() { return e3; });
    return xa_air_wproof_verify_fns(al_tail(fns), tm, e4);
  }
}

/// Map of every twin of `fns` (name -> its `wproof-body` entry facts).
[[nodiscard]] AlVal xa_air_wproof_twin_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto efs = xa_air_wproof_twin_facts(al_head(fns));
    return xa_air_wproof_twin_map(
      al_tail(fns),
      al_if(al_is_null(efs), [&]() { return acc; }, [&]() { return xa_sb_put(xa_air_fn_name(al_head(fns)), efs, acc); })
    );
  }
}

/// Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
/// whose clause facts differ from the entry list of the twin they enter (`tm`).
[[nodiscard]] AlVal xa_air_wproof_xchk(auto xs, auto tm, auto fname, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    const auto cl = xa_air_wproof_clause_of(al_nth(int64_t{2}, x));
    const auto cn = xa_air_v_callee_name(al_nth(int64_t{1}, x));
    const auto want = al_if(al_is_str(cn), [&]() { return xa_sb_get_val(cn, tm); }, [&]() { return nullptr; });
    const auto have = [&]() -> AlVal {
      if (al_is_pair(cl) &&
        al_is_pair(al_tail(cl)) &&
        al_is_pair(al_tail(al_tail(cl))) &&
        al_is_pair(al_nth(int64_t{2}, al_tail(cl)))) {
        return xa_air_wproof_wit_facts(al_tail(al_nth(int64_t{2}, al_tail(cl))), nullptr);
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_xchk(
      al_tail(xs),
      tm,
      fname,
      [&]() -> AlVal {
        if (al_is_pair(cl) &&
          al_is_pair(want) &&
          (!(al_truthy(xa_air_wproof_facts_sub_p(want, have)) &&
            al_truthy(xa_air_wproof_facts_sub_p(have, want))))) {
          return al_cons(al_cat("[AIR verify] ", al_cat(fname, al_cat(": wproof site of ", al_cat(cn, " does not match its twin entry facts")))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`.
[[nodiscard]] AlVal xa_air_wproof_triples(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto a1 = al_if(al_is_null(term), [&]() { return acc; }, [&]() { return al_cons(al_list(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term)), acc); });
    return xa_air_wproof_triples(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_wproof_triples_insts(xa_air_blk_insts(blk), int64_t{0}, a1)
    );
  }
}

/// Triples of instructions `i..`.
[[nodiscard]] AlVal xa_air_wproof_triples_insts(auto insts, auto i, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto x = al_vec_ref(insts, i);
    return xa_air_wproof_triples_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(xa_air_inst_op(x), xa_air_inst_args(x), xa_air_inst_attrs(x)), acc)
    );
  }
}

/// Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
/// twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
[[nodiscard]] AlVal xa_air_wproof_verify_mod(auto fns, auto errs) {
  const auto tm = xa_air_wproof_twin_map(fns, AlMap{});
  return xa_air_wproof_verify_xmod(fns, tm, xa_air_wproof_verify_fns(fns, tm, errs));
}

/// Cross-check loop of xa-air-wproof-verify-mod.
[[nodiscard]] AlVal xa_air_wproof_verify_xmod(auto fns, auto tm, auto errs) {
  if (al_is_null(fns) || (al_len(tm) == int64_t{0})) {
    return errs;
  } else {
    const auto blocks = xa_air_fn_blocks(al_head(fns));
    return xa_air_wproof_verify_xmod(
      al_tail(fns),
      tm,
      [&]() -> AlVal {
        if (al_is_vec(blocks)) {
          return xa_air_wproof_xchk(
            xa_air_wproof_triples(blocks, int64_t{0}, al_len(blocks), nullptr),
            tm,
            al_str(xa_air_fn_name(al_head(fns))),
            errs
          );
        } else {
          return errs;
        }
      }()
    );
  }
}

/// True when a parameter of `ps` carries an internal `cert` wrapper.
[[nodiscard]] AlVal xa_air_wproof_cert_left_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_cert_in_p(xa_air_v_param_facts(al_head(ps))))) {
    return true;
  } else {
    return xa_air_wproof_cert_left_p(al_tail(ps));
  }
}

/// True when the fact list `fs` holds a `cert` wrapper.
[[nodiscard]] AlVal xa_air_wproof_cert_in_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) && al_equal(al_str(al_head(al_head(fs))), "cert")) {
    return true;
  } else {
    return xa_air_wproof_cert_in_p(al_tail(fs));
  }
}

/// True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
/// instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
[[nodiscard]] AlVal xa_air_wproof_kf_inst_p(auto fi, auto own, auto insts, auto i) {
  const auto ins = al_vec_ref(insts, i);
  const auto args = xa_air_inst_args(ins);
  const auto b = [&]() -> AlVal {
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.store") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xa_air_h2l_vs_root(al_nth(int64_t{1}, args), al_at_c<3>(fi));
    } else {
      return nullptr;
    }
  }();
  const auto ve = al_if((al_is_null(b) || al_has(own, b)), [&]() { return nullptr; }, [&]() { return xa_air_v_val_entry(b, al_at_c<2>(fi)); });
  const auto d = al_if(al_is_pair(ve), [&]() { return xa_air_h2l_vs_def_inst(b, al_at_c<2>(fi), al_at_c<1>(fi)); }, [&]() { return nullptr; });
  const auto o = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(d)); });
  return al_or(
    xa_air_wproof_safe_inst_p(ins),
    [&]() -> AlVal {
      return al_and(
        (al_equal(o, "l.alloc") || al_equal(o, "l.alloc.fill")),
        [&]() -> AlVal {
          return al_and(
            xa_air_wproof_dsts_have_p(xa_air_inst_dsts(d), b),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_blk_insts(al_vec_ref(al_at_c<1>(fi), al_nth(int64_t{3}, ve))), insts),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{4}, ve) < i),
                    [&]() -> AlVal {
                      return xa_air_wproof_noesc_p(fi, b, insts, al_fx_add(al_nth(int64_t{4}, ve), int64_t{1}), i);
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

/// True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
/// value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
[[nodiscard]] AlVal xa_air_wproof_noesc_p(auto fi, auto b, auto insts, auto k, auto i) {
  const auto x = al_if((k > i), [&]() { return nullptr; }, [&]() { return al_vec_ref(insts, k); });
  const auto as = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(x); });
  const auto st = ((!al_is_null(x)) &&
    al_equal(al_str(xa_air_inst_op(x)), "l.store") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)));
  if (al_is_null(x)) {
    return true;
  } else if (al_truthy(xa_air_wproof_esc_p(
    al_if(al_truthy(st), [&]() { return al_cons(al_head(as), al_tail(al_tail(as))); }, [&]() { return as; }),
    b,
    al_at_c<3>(fi)
  ))) {
    return nullptr;
  } else {
    return xa_air_wproof_noesc_p(fi, b, insts, al_fx_add(k, int64_t{1}), i);
  }
}

/// True when an operand of `ops` (nested lists included) is a variable whose root is `b`.
[[nodiscard]] AlVal xa_air_wproof_esc_p(auto ops, auto b, auto subst) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_h2l_vs_root(al_head(ops), subst), b)) {
    return true;
  } else if (al_is_pair(al_head(ops)) && (!(al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var"))))) {
    return xa_air_wproof_esc_p(al_append(al_head(ops), al_tail(ops)), b, subst);
  } else {
    return xa_air_wproof_esc_p(al_tail(ops), b, subst);
  }
}

/// True when instructions `i..n-1` of `insts` are kill-free for the chain `own`.
[[nodiscard]] AlVal xa_air_wproof_kf_insts_p(auto fi, auto own, auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_wproof_kf_inst_p(fi, own, insts, i))) {
    return xa_air_wproof_kf_insts_p(fi, own, insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`.
// local
// !unique: sm: !vec, -> !vec
[[nodiscard]] std::vector<AlVal> xa_air_wproof_succ_add_v(auto ps, int64_t x, std::vector<AlVal> sm) {
  if (al_is_null(ps)) {
    return sm;
  } else {
    const auto p = al_head(ps);
    return xa_air_wproof_succ_add_v(
      al_tail(ps),
      x,
      al_vec_set(sm, p, al_cons(x, al_vec_ref(sm, p)))
    );
  }
}

/// Builds a dense successor vector (length `nb`) once from predecessor map `preds`.
// local
// !unique: sm: !vec, -> !vec
[[nodiscard]] std::vector<AlVal> xa_air_wproof_succs_v(auto preds, int64_t b, int64_t nb, std::vector<AlVal> sm) {
  if (b >= nb) {
    return sm;
  } else {
    return xa_air_wproof_succs_v(
      preds,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_wproof_succ_add_v(al_get(preds, b), b, sm)
    );
  }
}

/// Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once.
// local
// !unique: seen: !i64-vec
[[nodiscard]] AlVal xa_air_wproof_reach_v_push(auto ns, auto work, std::vector<AlVal> nbr, std::vector<int64_t> seen, auto acc) {
  if (al_is_pair(ns)) {
    const auto y = al_head(ns);
    if (al_vec_ref(seen, y) == int64_t{0}) {
      return xa_air_wproof_reach_v_push(
        al_tail(ns),
        al_cons(y, work),
        nbr,
        al_vec_set(seen, y, int64_t{1}),
        al_cons(y, acc)
      );
    } else {
      return xa_air_wproof_reach_v_push(al_tail(ns), work, nbr, seen, acc);
    }
  } else if (al_is_null(work)) {
    return al_cons(seen, acc);
  } else {
    return xa_air_wproof_reach_v_push(
      al_vec_ref(nbr, al_head(work)),
      al_tail(work),
      nbr,
      seen,
      acc
    );
  }
}

/// Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`.
// local
// !unique: seen: !i64-vec
[[nodiscard]] AlVal xa_air_wproof_reach_v(auto work, std::vector<AlVal> nbr, std::vector<int64_t> seen, auto acc) {
  return xa_air_wproof_reach_v_push(work, nullptr, nbr, seen, acc);
}

/// Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_wproof_reach_m_push(auto ns, auto work, auto nbr, std::vector<int64_t> seen) {
  if (al_is_pair(ns)) {
    const auto y = al_head(ns);
    if (al_vec_ref(seen, y) == int64_t{0}) {
      return xa_air_wproof_reach_m_push(
        al_tail(ns),
        al_cons(y, work),
        nbr,
        al_vec_set(seen, y, int64_t{1})
      );
    } else {
      return xa_air_wproof_reach_m_push(al_tail(ns), work, nbr, seen);
    }
  } else if (al_is_null(work)) {
    return seen;
  } else {
    return xa_air_wproof_reach_m_push(al_get(nbr, al_head(work)), al_tail(work), nbr, seen);
  }
}

/// Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_wproof_reach_m(auto work, auto nbr, std::vector<int64_t> seen) {
  return xa_air_wproof_reach_m_push(work, nullptr, nbr, seen);
}

/// True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole.
// local
[[nodiscard]] AlVal xa_air_wproof_mid_kf_v(auto fi, auto own, auto ks, std::vector<int64_t> bk) {
  if (al_is_null(ks)) {
    return true;
  } else if ((!(al_vec_ref(bk, al_head(ks)) == int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto is = xa_air_blk_insts(al_vec_ref(al_at_c<1>(fi), al_head(ks)));
      return (!(al_truthy(xa_air_wproof_kf_insts_p(fi, own, is, int64_t{0}, al_len(is)))));
    }())) {
    return nullptr;
  } else {
    return xa_air_wproof_mid_kf_v(fi, own, al_tail(ks), bk);
  }
}

/// True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
/// of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
/// no such path exists. Blocks on a path through a cycle are checked whole.
[[nodiscard]] AlVal xa_air_wproof_kf_p(auto fi, auto own, auto q, auto j, auto p, auto upto) {
  const auto blocks = al_at_c<1>(fi);
  const auto nb = al_len(blocks);
  const auto qis = xa_air_blk_insts(al_vec_ref(blocks, q));
  const auto pis = xa_air_blk_insts(al_vec_ref(blocks, p));
  const auto pn = al_if((upto < int64_t{0}), [&]() { return al_len(pis); }, [&]() { return upto; });
  const auto direct = ((q == p) && (j < pn));
  if (al_truthy(direct) &&
    (!(al_truthy(xa_air_wproof_kf_insts_p(fi, own, qis, al_fx_add(j, int64_t{1}), pn))))) {
    return nullptr;
  } else {
    const auto dr = al_if((al_len(fi) > int64_t{11}), [&]() { return al_at_c<11>(fi); }, [&]() { return nullptr; });
    if ((!al_is_null(dr)) &&
      (al_vec_ref(dr, q) >= int64_t{0}) &&
      (al_vec_ref(dr, q) >= al_vec_ref(dr, p))) {
      return direct;
    } else {
      const auto sm = al_if(((al_len(fi) > int64_t{10}) && al_is_vec(al_at_c<10>(fi))), [&]() { return al_at_c<10>(fi); }, [&]() { return xa_air_wproof_succs_v(al_at_c<5>(fi), int64_t{0}, nb, xa_air_mk_vec_fill(nb, nullptr)); });
      const auto qsuccs = al_vec_ref(sm, q);
      if (al_is_null(qsuccs)) {
        return direct;
      } else {
        const auto fwr = xa_air_wproof_reach_v(qsuccs, sm, al_i64_vec_make(nb, int64_t{0}), nullptr);
        const auto around = (!(al_vec_ref(al_head(fwr), p) == int64_t{0}));
        if (!al_truthy(around)) {
          return direct;
        } else {
          return al_and(
            xa_air_wproof_kf_insts_p(fi, own, qis, al_fx_add(j, int64_t{1}), al_len(qis)),
            [&]() -> AlVal {
              return al_and(
                xa_air_wproof_kf_insts_p(fi, own, pis, int64_t{0}, pn),
                [&]() -> AlVal {
                  return xa_air_wproof_mid_kf_v(
                    fi,
                    own,
                    al_tail(fwr),
                    xa_air_wproof_reach_m(
                      al_get(al_at_c<5>(fi), p),
                      al_at_c<5>(fi),
                      al_i64_vec_make(nb, int64_t{0})
                    )
                  );
                }
              );
            }
          );
        }
      }
    }
  }
}

/// `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
/// non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
/// seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
[[nodiscard]] AlVal xa_air_wproof_anchors(auto fi, auto lvl, auto ops, auto fuel, auto own, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(acc, own);
  } else if (fuel <= int64_t{0}) {
    return al_sym("bad");
  } else {
    const auto r = al_if(al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")), [&]() { return xa_air_h2l_vs_root(al_head(ops), al_at_c<3>(fi)); }, [&]() { return nullptr; });
    if (al_is_null(r) || al_has(own, r)) {
      return xa_air_wproof_anchors(fi, lvl, al_tail(ops), fuel, own, acc);
    } else {
      const auto ins = xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi));
      const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
      const auto pos = al_if((al_is_null(ins) || al_equal(o, "h.const")), [&]() { return nullptr; }, [&]() { return xa_air_wproof_def_pos(fi, r); });
      const auto tag_x = al_if(al_equal(o, "l.tag"), [&]() { return xa_air_h2l_vs_root(al_head(xa_air_inst_args(ins)), al_at_c<3>(fi)); }, [&]() { return nullptr; });
      const auto more = [&]() -> AlVal {
        if (al_is_str(tag_x)) {
          return nullptr;
        } else if (!al_is_null(ins)) {
          return xa_air_inst_args(ins);
        } else if (al_truthy(lvl)) {
          return xa_air_wproof_join_args(fi, r);
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(ins)) && (!(al_equal(o, "h.const"))) && al_is_null(pos)) {
        return al_sym("bad");
      } else {
        return xa_air_wproof_anchors(
          fi,
          lvl,
          xa_append_fast(more, al_tail(ops)),
          al_fx_sub(fuel, int64_t{1}),
          al_put(al_if(al_is_str(tag_x), [&]() { return al_put(own, tag_x, true); }, [&]() { return own; }), r, true),
          al_if(al_is_null(pos), [&]() { return acc; }, [&]() { return al_cons(pos, acc); })
        );
      }
    }
  }
}

/// Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter).
[[nodiscard]] AlVal xa_air_wproof_join_args(auto fi, auto r) {
  const auto pd = xa_sb_get_val(r, al_head(al_at_c<4>(fi)));
  const auto eds = [&]() -> AlVal {
    if (al_is_null(pd) || (al_head(pd) == int64_t{0})) {
      return nullptr;
    } else {
      return xa_sb_get_val(
        xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), al_head(pd))),
        al_tail(al_at_c<4>(fi))
      );
    }
  }();
  return xa_air_wproof_nth_args(eds, al_tail(pd), nullptr);
}

/// Argument `j` of each edge `(pred . args)` of `eds`.
[[nodiscard]] AlVal xa_air_wproof_nth_args(auto eds, auto j, auto acc) {
  if (al_is_null(eds)) {
    return acc;
  } else if (j < xa_list_len(al_tail(al_head(eds)))) {
    return xa_air_wproof_nth_args(al_tail(eds), j, al_cons(al_nth(j, al_tail(al_head(eds))), acc));
  } else {
    return xa_air_wproof_nth_args(al_tail(eds), j, acc);
  }
}

/// `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback).
[[nodiscard]] AlVal xa_air_wproof_def_pos(auto fi, auto r) {
  const auto ve = xa_air_v_val_entry(r, al_at_c<2>(fi));
  const auto blocks = al_at_c<1>(fi);
  const auto b = al_if((al_is_pair(ve) && al_is_int(al_nth(int64_t{3}, ve))), [&]() { return al_nth(int64_t{3}, ve); }, [&]() { return int64_t{-1}; });
  if ((b < int64_t{0}) || (b >= al_len(blocks))) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto vi = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{3}, al_if(al_is_pair(ve), [&]() { return al_tail(ve); }, [&]() { return nullptr; })); }, [&]() { return nullptr; });
    if (al_is_int(vi) &&
      (vi >= int64_t{0}) &&
      (vi < al_len(insts)) &&
      al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, vi)), r))) {
      return al_cons(b, vi);
    } else {
      const auto i = xa_air_wproof_dst_idx(insts, int64_t{0}, r);
      if (i < int64_t{0}) {
        return nullptr;
      } else {
        return al_cons(b, i);
      }
    }
  }
}

/// Index of the instruction of `insts` (from `i`) that defines `r`, else -1.
[[nodiscard]] AlVal xa_air_wproof_dst_idx(auto insts, auto i, auto r) {
  if (i >= al_len(insts)) {
    return int64_t{-1};
  } else if (al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, i)), r))) {
    return i;
  } else {
    return xa_air_wproof_dst_idx(insts, al_fx_add(i, int64_t{1}), r);
  }
}

/// True when the destination list `ds` names `r`.
[[nodiscard]] AlVal xa_air_wproof_dsts_have_p(auto ds, auto r) {
  if (al_is_null(ds)) {
    return nullptr;
  } else if (al_is_pair(al_head(ds)) && al_equal(al_head(al_head(ds)), r)) {
    return true;
  } else {
    return xa_air_wproof_dsts_have_p(al_tail(ds), r);
  }
}

/// True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
/// (-1: its terminator) along kill-free paths only.
[[nodiscard]] AlVal xa_air_wproof_ops_kf_p(auto fi, auto lvl, auto ops, auto b, auto i) {
  const auto a = xa_air_wproof_anchors(fi, lvl, ops, int64_t{64}, AlMap{}, nullptr);
  return al_and(
    (!(al_eq(a, al_sym("bad")))),
    [&]() -> AlVal {
      return xa_air_wproof_poss_kf_p(fi, al_tail(a), al_head(a), b, i);
    }
  );
}

/// True when each origin `(q . j)` of `as` reaches the target kill-free.
[[nodiscard]] AlVal xa_air_wproof_poss_kf_p(auto fi, auto own, auto as, auto b, auto i) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy(xa_air_wproof_kf_p(fi, own, al_head(al_head(as)), al_tail(al_head(as)), b, i))) {
    return xa_air_wproof_poss_kf_p(fi, own, al_tail(as), b, i);
  } else {
    return nullptr;
  }
}

/// True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`).
[[nodiscard]] AlVal xa_air_wproof_shape_p(auto cn) {
  return (al_is_pair(cn) && al_equal(al_head(cn), "shape"));
}

/// True when one fact `(I . canon)` of `fs` is a `shape` fact.
[[nodiscard]] AlVal xa_air_wproof_any_shape_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_shape_p(al_tail(al_head(fs))))) {
    return true;
  } else {
    return xa_air_wproof_any_shape_p(al_tail(fs));
  }
}

/// Facts of `fs` without the raw `("shape" "*" ...)` site atom sets.
[[nodiscard]] AlVal xa_air_wproof_cooked(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_shape_p(al_tail(al_head(fs)))) &&
    al_equal(al_nth(int64_t{1}, al_tail(al_head(fs))), "*")) {
    return xa_air_wproof_cooked(al_tail(fs), acc);
  } else {
    return xa_air_wproof_cooked(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// Atom `"w:O:K:V"` of the word at tagged offset `o`.
[[nodiscard]] AlVal xa_air_wproof_w_atom(auto o, auto k, auto v) {
  return al_cat("w:", al_cat(al_str(o), al_cat(":", al_cat(k, al_cat(":", v)))));
}

/// Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil.
[[nodiscard]] AlVal xa_air_wproof_sym_of(auto fi, auto op) {
  const auto d = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return xa_air_wproof_l_def(fi, op); }, [&]() { return nullptr; });
  const auto o = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(d)); });
  const auto a = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return al_head(xa_air_inst_args(d)); });
  if (al_equal(o, "h.const") && al_eq(xa_air_v_op_tag(a), al_sym("imm-sym"))) {
    return al_str(xa_air_v_op_arg1(a));
  } else if (al_equal(o, "l.val.bits")) {
    return xa_air_wproof_sym_of(fi, a);
  } else {
    return nullptr;
  }
}

/// Integer a constant operand names (an immediate or `h.const (i K)`), else nil.
[[nodiscard]] AlVal xa_air_wproof_int_of(auto fi, auto op) {
  const auto d = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return xa_air_wproof_l_def(fi, op); }, [&]() { return nullptr; });
  const auto a = al_if(((!al_is_null(d)) && al_equal(al_str(xa_air_inst_op(d)), "h.const")), [&]() { return al_head(xa_air_inst_args(d)); }, [&]() { return op; });
  if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) && al_is_int(xa_air_v_op_arg1(a))) {
    return xa_air_v_op_arg1(a);
  } else {
    return nullptr;
  }
}

/// Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
/// symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
/// before tagging; nil otherwise.
[[nodiscard]] AlVal xa_air_wproof_obj_atoms(auto fi, auto r) {
  const auto ins = xa_air_h2l_vs_def_inst(r, al_at_c<2>(fi), al_at_c<1>(fi));
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_equal(o, "h.vec.new")) {
    const auto s = al_if(al_is_pair(args), [&]() { return xa_air_wproof_sym_of(fi, al_head(args)); }, [&]() { return nullptr; });
    return al_cons("tag5", al_cons("sub:104", al_cons(xa_air_wproof_w_atom(int64_t{3}, "i", al_str(xa_list_len(args))), al_if(al_is_str(s), [&]() { return al_list(xa_air_wproof_w_atom(int64_t{11}, "s", s)); }, [&]() { return nullptr; }))));
  } else if (al_equal(o, "l.tag") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, args), int64_t{5}))) {
    return xa_air_wproof_alloc_atoms(fi, r, al_head(args));
  } else {
    return nullptr;
  }
}

/// Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
/// and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
[[nodiscard]] AlVal xa_air_wproof_alloc_atoms(auto fi, auto r, auto xop) {
  const auto x = al_if(al_eq(xa_air_v_op_tag(xop), al_sym("var")), [&]() { return xa_air_v_op_arg1(xop); }, [&]() { return nullptr; });
  const auto ap = al_if(al_is_null(x), [&]() { return nullptr; }, [&]() { return xa_air_wproof_def_pos(fi, x); });
  const auto tp = xa_air_wproof_def_pos(fi, r);
  const auto insts = al_if(al_is_null(ap), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(al_vec_ref(al_at_c<1>(fi), al_head(ap))); });
  const auto a = al_if(al_is_null(ap), [&]() { return nullptr; }, [&]() { return al_vec_ref(insts, al_tail(ap)); });
  const auto aa = al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(a); });
  if (al_is_null(a) ||
    al_is_null(tp) ||
    (!(al_head(ap) == al_head(tp))) ||
    (!(al_equal(al_str(xa_air_inst_op(a)), "l.alloc"))) ||
    (!(xa_list_len(aa) == int64_t{2})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aa)), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto h = xa_air_v_op_arg1(al_nth(int64_t{1}, aa));
    return xa_air_wproof_store_atoms(
      fi,
      insts,
      al_fx_add(al_tail(ap), int64_t{1}),
      al_tail(tp),
      x,
      al_list(
        "tag5",
        al_cat("sub:", al_str((h & int64_t{248}))),
        al_cat("hsz:", al_str(al_shr(h, int64_t{8})))
      )
    );
  }
}

/// Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
/// offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
[[nodiscard]] AlVal xa_air_wproof_store_atoms(auto fi, auto insts, auto i, auto n, auto x, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto st = (al_equal(al_str(xa_air_inst_op(ins)), "l.store") &&
      (xa_list_len(args) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), x));
    if (al_truthy(st) && al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i"))) {
      const auto o = al_fx_sub(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), int64_t{5});
      const auto kept = xa_air_wproof_drop_pfx(acc, al_cat("w:", al_cat(al_str(o), ":")), nullptr);
      const auto iv = xa_air_wproof_int_of(fi, al_nth(int64_t{3}, args));
      const auto sv = xa_air_wproof_sym_of(fi, al_nth(int64_t{3}, args));
      const auto at = [&]() -> AlVal {
        if (al_is_int(iv) && al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))) {
          return xa_air_wproof_w_atom(o, "i", al_str(iv));
        } else if (al_is_str(sv)) {
          return xa_air_wproof_w_atom(o, "s", sv);
        } else {
          return nullptr;
        }
      }();
      return xa_air_wproof_store_atoms(
        fi,
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        x,
        al_if(al_is_null(at), [&]() { return kept; }, [&]() { return al_cons(at, kept); })
      );
    } else if (al_truthy(xa_air_wproof_uses_p(args, x))) {
      return nullptr;
    } else {
      return xa_air_wproof_store_atoms(fi, insts, al_fx_add(i, int64_t{1}), n, x, acc);
    }
  }
}

/// Atoms of `as` that do not start with `pfx`.
[[nodiscard]] AlVal xa_air_wproof_drop_pfx(auto as, auto pfx, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else if (al_string_eq_at(al_head(as), int64_t{0}, pfx)) {
    return xa_air_wproof_drop_pfx(al_tail(as), pfx, acc);
  } else {
    return xa_air_wproof_drop_pfx(al_tail(as), pfx, al_cons(al_head(as), acc));
  }
}

/// True when an operand of `args` is the variable `x`.
[[nodiscard]] AlVal xa_air_wproof_uses_p(auto args, auto x) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), x)) {
    return true;
  } else {
    return xa_air_wproof_uses_p(al_tail(args), x);
  }
}

/// Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil.
[[nodiscard]] AlVal xa_air_wproof_vec_count(auto as) {
  const auto c = xa_air_wproof_atom_tail(as, "w:3:i:");
  const auto n = al_if((al_is_str(c) && al_truthy(xa_air_wproof_atom_mem_p("sub:104", as))), [&]() { return al_int(c); }, [&]() { return nullptr; });
  if (al_is_int(n) && (!al_is_f64(n)) && (n >= int64_t{0}) && al_truthy(xa_air_lin_ok_p(n))) {
    return n;
  } else {
    return nullptr;
  }
}

/// Tail after `pfx` of the first atom of `as` starting with it, else nil.
[[nodiscard]] AlVal xa_air_wproof_atom_tail(auto as, auto pfx) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_string_eq_at(al_head(as), int64_t{0}, pfx)) {
    return al_sub(al_head(as), al_len(pfx), al_len(al_head(as)));
  } else {
    return xa_air_wproof_atom_tail(al_tail(as), pfx);
  }
}

/// Member test of atom `a` in `as`.
[[nodiscard]] AlVal xa_air_wproof_atom_mem_p(auto a, auto as) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_equal(al_head(as), a)) {
    return true;
  } else {
    return xa_air_wproof_atom_mem_p(a, al_tail(as));
  }
}

/// True when every atom of `as` is in `bs`.
[[nodiscard]] AlVal xa_air_wproof_atoms_sub_p(auto as, auto bs) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy(xa_air_wproof_atom_mem_p(al_head(as), bs))) {
    return xa_air_wproof_atoms_sub_p(al_tail(as), bs);
  } else {
    return nullptr;
  }
}

/// `acc` with every atom of `as` it lacks appended.
[[nodiscard]] AlVal xa_air_wproof_atoms_union(auto acc, auto as) {
  if (al_is_null(as)) {
    return acc;
  } else if (al_truthy(xa_air_wproof_atom_mem_p(al_head(as), acc))) {
    return xa_air_wproof_atoms_union(acc, al_tail(as));
  } else {
    return xa_air_wproof_atoms_union(xa_append_fast(acc, al_list(al_head(as))), al_tail(as));
  }
}

/// Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
/// and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
/// raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
[[nodiscard]] AlVal xa_air_wproof_cond_atoms(auto fi, auto c_op, auto r, auto wit) {
  const auto ins = xa_air_wproof_l_def(fi, c_op);
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (!(xa_list_len(args) == int64_t{2})) {
    return nullptr;
  } else if (al_equal(o, "h.is")) {
    const auto k = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-kind")), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))); }, [&]() { return ""; });
    if (!(al_equal(xa_air_h2l_vs_root(al_nth(int64_t{1}, args), al_at_c<3>(fi)), r))) {
      return nullptr;
    } else if (al_equal(k, "vec")) {
      if (al_truthy(wit)) {
        return al_list("tag5");
      } else {
        return al_list("tag5", "sub:104");
      }
    } else if (al_equal(k, "raw-f64-struct")) {
      return al_list("tag5", "sub:120");
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.eq") || al_equal(o, "h.fx.eq") || al_equal(o, "h.eq")) {
    const auto a = xa_air_wproof_eq_atom(fi, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), r);
    if (al_is_str(a)) {
      return al_list(a);
    } else if (al_is_str(xa_air_wproof_eq_atom(fi, al_nth(int64_t{1}, args), al_nth(int64_t{0}, args), r))) {
      return al_list(xa_air_wproof_eq_atom(fi, al_nth(int64_t{1}, args), al_nth(int64_t{0}, args), r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil.
[[nodiscard]] AlVal xa_air_wproof_eq_atom(auto fi, auto probe, auto konst, auto r) {
  const auto pr = xa_air_wproof_probe(fi, probe, r);
  const auto k = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_wproof_int_of(fi, konst); });
  const auto sy = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_wproof_sym_of(fi, konst); });
  if (al_is_null(pr)) {
    return nullptr;
  } else if (al_equal(al_head(pr), "tag") && al_is_int(k) && (k == int64_t{5})) {
    return "tag5";
  } else if (al_equal(al_head(pr), "sub") && al_is_int(k)) {
    return al_cat("sub:", al_str(k));
  } else if (al_equal(al_head(pr), "hsz") && al_is_int(k)) {
    return al_cat("hsz:", al_str(k));
  } else if (al_equal(al_head(pr), "cnt8") && al_is_int(k) && ((k & int64_t{7}) == int64_t{0})) {
    return xa_air_wproof_w_atom(int64_t{3}, "i", al_str(al_shr(k, int64_t{3})));
  } else if (al_equal(al_head(pr), "cnt") && al_is_int(k)) {
    return xa_air_wproof_w_atom(int64_t{3}, "i", al_str(k));
  } else if (al_equal(al_head(pr), "w") && al_is_str(sy)) {
    return xa_air_wproof_w_atom(al_nth(int64_t{1}, pr), "s", sy);
  } else {
    return nullptr;
  }
}

/// Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`.
[[nodiscard]] AlVal xa_air_wproof_probe(auto fi, auto op, auto r) {
  const auto d = xa_air_wproof_l_def(fi, op);
  const auto o = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(d)); });
  const auto as = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(d); });
  const auto h = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_wproof_l_def(fi, al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
  const auto ho = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(h)); });
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_equal(o, "h.vec.len") && al_equal(xa_air_h2l_vs_root(al_head(as), al_at_c<3>(fi)), r)) {
    return al_list("cnt");
  } else if (al_equal(o, "h.vec.ref") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_equal(xa_air_h2l_vs_root(al_head(as), al_at_c<3>(fi)), r) &&
    al_equal(xa_air_wproof_int_of(fi, al_nth(int64_t{1}, as)), int64_t{0})) {
    return al_list("w", int64_t{11});
  } else if (al_equal(o, "l.load")) {
    if (al_truthy(xa_air_wproof_load_of_p(fi, d, r))) {
      return al_list("w", xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
    } else {
      return nullptr;
    }
  } else if (al_equal(o, "l.val.bits")) {
    const auto q = xa_air_wproof_l_def(fi, al_head(as));
    if ((!al_is_null(q)) && al_truthy(xa_air_wproof_load_of_p(fi, q, r))) {
      return al_list("w", xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_inst_args(q))));
    } else {
      return nullptr;
    }
  } else if (al_is_null(h)) {
    return nullptr;
  } else if (al_equal(o, "l.and") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, as), int64_t{7})) &&
    al_equal(ho, "l.val.bits") &&
    al_equal(xa_air_h2l_vs_root(al_head(xa_air_inst_args(h)), al_at_c<3>(fi)), r)) {
    return al_list("tag");
  } else if (!(al_equal(ho, "l.load") && al_truthy(xa_air_wproof_load_of_p(fi, h, r)))) {
    return nullptr;
  } else if (al_equal(o, "l.and") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, as), int64_t{248})) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{2}, xa_air_inst_args(h)), int64_t{-5}))) {
    return al_list("sub");
  } else if (al_equal(o, "l.shr") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, as), int64_t{8})) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{2}, xa_air_inst_args(h)), int64_t{-5}))) {
    return al_list("hsz");
  } else if (al_equal(o, "l.shl") &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{1}, as), int64_t{3})) &&
    al_truthy(xa_air_wproof_imm_p(al_nth(int64_t{2}, xa_air_inst_args(h)), int64_t{3}))) {
    return al_list("cnt8");
  } else {
    return nullptr;
  }
}

