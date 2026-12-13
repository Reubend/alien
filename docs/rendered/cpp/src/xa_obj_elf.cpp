// [Alien pure view (cpp) | 164 fns, 0 structs | 1 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] AlVal xa_obj_elf_singletons(auto xs, auto acc);

/// Construct a unified relocatable object bundle consumed by ELF64 and Mach-O emitters.
[[nodiscard]] AlVal xa_obj_mk_bundle(auto arch, auto os, auto obj_fmt, auto lib_p, auto lib_pfx, auto minos, auto sdk, auto text_bytes, auto data_bytes, auto bss_size, auto text_relocs, auto data_relocs, auto local_defs, auto global_defs, auto ext_syms) {
  return al_list(
    arch,
    os,
    obj_fmt,
    lib_p,
    lib_pfx,
    minos,
    sdk,
    text_bytes,
    data_bytes,
    bss_size,
    text_relocs,
    data_relocs,
    local_defs,
    global_defs,
    ext_syms
  );
}

/// Accessors for ObjBundle fields (arch..ext-syms).
[[nodiscard]] AlVal xa_obj_b_arch(auto b) {
  return al_nth(int64_t{0}, b);
}

/// Return the OS name string ("linux", "darwin", "ios", "ios-sim") of an ObjBundle.
[[nodiscard]] AlVal xa_obj_b_os(auto b) {
  return al_nth(int64_t{1}, b);
}

/// Return the object format string ("elf64" or "macho64") of an ObjBundle.
[[nodiscard]] AlVal xa_obj_b_fmt(auto b) {
  return al_nth(int64_t{2}, b);
}

/// Return non-nil when the ObjBundle targets library mode (--lib).
[[nodiscard]] AlVal xa_obj_b_lib_p(auto b) {
  return al_nth(int64_t{3}, b);
}

/// Return the --lib-prefix string for lifecycle symbol exports.
[[nodiscard]] AlVal xa_obj_b_lib_pfx(auto b) {
  return al_nth(int64_t{4}, b);
}

/// Return the packed Apple minos version (major<<16 | minor<<8 | patch) or 0.
[[nodiscard]] AlVal xa_obj_b_minos(auto b) {
  return al_nth(int64_t{5}, b);
}

/// Return the packed Apple sdk version (major<<16 | minor<<8 | patch) or 0.
[[nodiscard]] AlVal xa_obj_b_sdk(auto b) {
  return al_nth(int64_t{6}, b);
}

/// Return the raw .text byte list/vector of an ObjBundle.
[[nodiscard]] AlVal xa_obj_b_text(auto b) {
  return al_nth(int64_t{7}, b);
}

/// Return the raw .data byte list/vector of an ObjBundle.
[[nodiscard]] AlVal xa_obj_b_data(auto b) {
  return al_nth(int64_t{8}, b);
}

/// Return the .bss byte size of an ObjBundle.
[[nodiscard]] AlVal xa_obj_b_bss(auto b) {
  return al_nth(int64_t{9}, b);
}

/// Return the list of text-section relocation descriptors.
[[nodiscard]] AlVal xa_obj_b_trelocs(auto b) {
  return al_nth(int64_t{10}, b);
}

/// Return the list of data-section 64-bit pointer relocation descriptors.
[[nodiscard]] AlVal xa_obj_b_drelocs(auto b) {
  return al_nth(int64_t{11}, b);
}

/// Return the list of local symbol definitions (required for every internal reloc target).
[[nodiscard]] AlVal xa_obj_b_locals(auto b) {
  return al_nth(int64_t{12}, b);
}

/// Return the list of global exported symbol definitions (unprefixed logical C names).
[[nodiscard]] AlVal xa_obj_b_globals(auto b) {
  return al_nth(int64_t{13}, b);
}

/// Return the deduplicated list of external undefined C symbol names (unprefixed).
[[nodiscard]] AlVal xa_obj_b_exts(auto b) {
  return al_nth(int64_t{14}, b);
}

/// Construct one .text relocation record: (off kind sym-kind sym-name addend next-off).
[[nodiscard]] AlVal xa_obj_mk_treloc(auto off, auto kind, auto sym_kind, auto sym_name, auto addend, auto next_off) {
  return al_list(off, kind, sym_kind, sym_name, addend, next_off);
}

/// Return the byte offset inside .text of a text relocation record.
[[nodiscard]] AlVal xa_obj_tr_off(auto r) {
  return al_head(r);
}

/// Return the relocation kind symbol (x64-plt32, x64-pc32, a64-call26, a64-adrp, etc.).
[[nodiscard]] AlVal xa_obj_tr_kind(auto r) {
  return al_head(al_tail(r));
}

/// Return the target section/binding symbol (ext, text, data, bss).
[[nodiscard]] AlVal xa_obj_tr_skind(auto r) {
  return al_head(al_tail(al_tail(r)));
}

/// Return the logical target symbol name string.
[[nodiscard]] AlVal xa_obj_tr_sname(auto r) {
  return al_head(al_tail(al_tail(al_tail(r))));
}

/// Return the signed byte addend of a text relocation record.
[[nodiscard]] AlVal xa_obj_tr_addend(auto r) {
  return al_head(al_tail(al_tail(al_tail(al_tail(r)))));
}

/// Return the byte offset of the instruction immediately following this relocation.
[[nodiscard]] AlVal xa_obj_tr_nextoff(auto r) {
  return al_head(al_tail(al_tail(al_tail(al_tail(al_tail(r))))));
}

/// Construct one .data 64-bit pointer relocation record: (off sym-kind sym-name addend).
[[nodiscard]] AlVal xa_obj_mk_dreloc(auto off, auto sym_kind, auto sym_name, auto addend) {
  return al_list(off, sym_kind, sym_name, addend);
}

/// Return the byte offset inside .data of a data relocation record.
[[nodiscard]] AlVal xa_obj_dr_off(auto r) {
  return al_head(r);
}

/// Return the target section/binding symbol (ext, text, data, bss).
[[nodiscard]] AlVal xa_obj_dr_skind(auto r) {
  return al_head(al_tail(r));
}

/// Return the logical target symbol name string.
[[nodiscard]] AlVal xa_obj_dr_sname(auto r) {
  return al_head(al_tail(al_tail(r)));
}

/// Return the signed byte addend of a data relocation record.
[[nodiscard]] AlVal xa_obj_dr_addend(auto r) {
  return al_head(al_tail(al_tail(al_tail(r))));
}

/// Construct one symbol definition record: (name sec off size kind).
[[nodiscard]] AlVal xa_obj_mk_sym(auto name, auto sec, auto off, auto size, auto kind) {
  return al_list(name, sec, off, size, kind);
}

/// Return the symbol name string of a symbol definition record.
[[nodiscard]] AlVal xa_obj_sym_name(auto s) {
  return al_head(s);
}

/// Return the section symbol (text, data, bss) of a symbol definition record.
[[nodiscard]] AlVal xa_obj_sym_sec(auto s) {
  return al_head(al_tail(s));
}

/// Return the section-relative byte offset of a symbol definition record.
[[nodiscard]] AlVal xa_obj_sym_off(auto s) {
  return al_head(al_tail(al_tail(s)));
}

/// Return the byte size of a symbol definition record.
[[nodiscard]] AlVal xa_obj_sym_size(auto s) {
  return al_head(al_tail(al_tail(al_tail(s))));
}

/// Return the symbol kind (func or obj) of a symbol definition record.
[[nodiscard]] AlVal xa_obj_sym_kind(auto s) {
  return al_head(al_tail(al_tail(al_tail(al_tail(s)))));
}

/// Return the optional human-readable display name of a symbol definition record, falling back to its internal name.
[[nodiscard]] AlVal xa_obj_sym_display_name(auto s) {
  const auto t5 = al_tail(al_tail(al_tail(al_tail(al_tail(s)))));
  if (al_is_pair(t5)) {
    return al_head(t5);
  } else {
    return al_head(s);
  }
}

/// Map a relocation target label to its object-file symbol name: numeric AIR block labels (catch-return handlers,
/// jump-table arms) become local `.Lxa_blk_<n>` symbols, string labels keep their name.
[[nodiscard]] AlVal xa_obj_lbl_name(auto lbl) {
  if (al_is_str(lbl)) {
    return lbl;
  } else {
    return al_cat(".Lxa_blk_", al_str(lbl));
  }
}

/// Return the section offset recorded for lbl in a label map whose values are offsets or (offset . extra) pairs.
[[nodiscard]] AlVal xa_obj_lbl_off(auto m, auto lbl) {
  const auto info = al_get(m, lbl);
  if (al_is_pair(info)) {
    return al_head(info);
  } else {
    return info;
  }
}

/// Add one local def for numeric block label nm (text if text-m holds it, else data) unless seen already.
[[nodiscard]] AlVal xa_obj_num_lbl_def(auto nm, auto text_m, auto data_m, auto seen, auto defs) {
  if (al_has(seen, nm)) {
    return defs;
  } else if (al_has(text_m, nm)) {
    return al_cons(xa_obj_mk_sym(
      xa_obj_lbl_name(nm),
      al_sym("text"),
      xa_obj_lbl_off(text_m, nm),
      int64_t{0},
      al_sym("func")
    ), defs);
  } else if (al_has(data_m, nm)) {
    return al_cons(xa_obj_mk_sym(
      xa_obj_lbl_name(nm),
      al_sym("data"),
      xa_obj_lbl_off(data_m, nm),
      int64_t{0},
      al_sym("obj")
    ), defs);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj: relocation against undefined block label ", al_str(nm))));
  }
}

/// Rename numeric block-label targets of text relocations to `.Lxa_blk_<n>`, collecting one local def per label.
/// Returns (renamed-relocs new-defs seen).
[[nodiscard]] AlVal xa_obj_map_num_trelocs(auto rels, auto text_m, auto data_m, auto seen, auto defs, auto acc) {
  if (al_is_null(rels)) {
    return al_list(al_reverse(acc), defs, seen);
  } else {
    const auto r = al_head(rels);
    const auto nm = xa_obj_tr_sname(r);
    if (al_is_str(nm)) {
      return xa_obj_map_num_trelocs(al_tail(rels), text_m, data_m, seen, defs, al_cons(r, acc));
    } else {
      return xa_obj_map_num_trelocs(
        al_tail(rels),
        text_m,
        data_m,
        al_put(seen, nm, true),
        xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs),
        al_cons(xa_obj_mk_treloc(
          xa_obj_tr_off(r),
          xa_obj_tr_kind(r),
          xa_obj_tr_skind(r),
          xa_obj_lbl_name(nm),
          xa_obj_tr_addend(r),
          xa_obj_tr_nextoff(r)
        ), acc)
      );
    }
  }
}

/// Data-relocation twin of xa-obj-map-num-trelocs. Returns (renamed-relocs new-defs seen).
[[nodiscard]] AlVal xa_obj_map_num_drelocs(auto rels, auto text_m, auto data_m, auto seen, auto defs, auto acc) {
  if (al_is_null(rels)) {
    return al_list(al_reverse(acc), defs, seen);
  } else {
    const auto r = al_head(rels);
    const auto nm = xa_obj_dr_sname(r);
    if (al_is_str(nm)) {
      return xa_obj_map_num_drelocs(al_tail(rels), text_m, data_m, seen, defs, al_cons(r, acc));
    } else {
      return xa_obj_map_num_drelocs(
        al_tail(rels),
        text_m,
        data_m,
        al_put(seen, nm, true),
        xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs),
        al_cons(xa_obj_mk_dreloc(
          xa_obj_dr_off(r),
          xa_obj_dr_skind(r),
          xa_obj_lbl_name(nm),
          xa_obj_dr_addend(r)
        ), acc)
      );
    }
  }
}

/// Emit little-endian unsigned 16-bit integer bytes onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_u16(auto v, auto acc) {
  return al_cons((al_shr(v, int64_t{8}) & int64_t{255}), al_cons((v & int64_t{255}), acc));
}

/// Emit little-endian unsigned 32-bit integer bytes onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_u32(auto v, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons((v & int64_t{255}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons((al_shr(v, int64_t{8}) & int64_t{255}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons((al_shr(v, int64_t{16}) & int64_t{255}), _x_th_3);
  return al_cons((al_shr(v, int64_t{24}) & int64_t{255}), _x_th_4);
}

/// Emit little-endian 64-bit integer (signed or unsigned, including negative addends) onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_u64(auto v, auto acc) {
  if ((v >= int64_t{0}) && (v <= int64_t{1152921504606846975LL})) {
    const auto lo = (v & int64_t{4294967295LL});
    const auto hi = al_shr(v, int64_t{32});
    return xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc));
  } else {
    const auto u = al_if((v < int64_t{0}), [&]() { return (v + al_big_int("18446744073709551616")); }, [&]() { return v; });
    const auto lo = al_mod(u, int64_t{4294967296LL});
    const auto hi = al_mod(al_div((u - lo), int64_t{4294967296LL}), int64_t{4294967296LL});
    return xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc));
  }
}

/// Emit n zero bytes onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_zeros(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_obj_elf_push_zeros(al_fx_sub(n, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Push ASCII/raw bytes of string s onto reversed byte accumulator, optionally followed by a NUL terminator.
[[nodiscard]] AlVal xa_obj_elf_push_str_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_obj_elf_push_str_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_at(s, i), acc));
  }
}

/// Push string bytes with a trailing NUL byte onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_cstr(auto s, auto acc) {
  return al_cons(int64_t{0}, xa_obj_elf_push_str_loop(s, int64_t{0}, al_len(s), acc));
}

/// Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
[[nodiscard]] AlVal xa_obj_elf_close_blk(auto blk, auto done) {
  if (al_is_null(blk)) {
    return done;
  } else {
    return al_cons(al_bytes_concat(al_reverse(blk)), done);
  }
}

/// Join a reversed list of finished chunk strings into one flat string ("" when empty).
[[nodiscard]] AlVal xa_obj_elf_join_done(auto done) {
  if (al_is_null(done)) {
    return "";
  } else {
    return al_bytes_concat(al_reverse(done));
  }
}

/// Encode a 64-bit signed or unsigned integer as an 8-byte little-endian string.
[[nodiscard]] AlVal xa_obj_elf_u64_str(auto v) {
  if ((v >= int64_t{-1152921504606846976LL}) && (v <= int64_t{1152921504606846975LL})) {
    return al_bytes_u64(v);
  } else {
    const auto r = al_mod(v, al_big_int("18446744073709551616"));
    return al_bytes_u64(al_if((r < int64_t{0}), [&]() { return (r + al_big_int("18446744073709551616")); }, [&]() { return r; }));
  }
}

/// Stream a byte-integer list into a flat string in bounded 4 KiB blocks (avoids per-byte cons OOM on large objects).
[[nodiscard]] AlVal xa_obj_elf_blist_str_loop(auto bs, auto blk, auto nblk, auto done) {
  if (al_is_null(bs)) {
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done));
  } else if (nblk >= int64_t{1024}) {
    return xa_obj_elf_blist_str_loop(bs, nullptr, int64_t{0}, xa_obj_elf_close_blk(blk, done));
  } else if ((!al_is_null(al_tail(bs))) &&
    (!al_is_null(al_tail(al_tail(bs)))) &&
    (!al_is_null(al_tail(al_tail(al_tail(bs)))))) {
    const auto w = ((al_head(bs) & int64_t{255}) | (al_shl((al_head(al_tail(bs)) & int64_t{255}), int64_t{8}) | (al_shl((al_head(al_tail(al_tail(bs))) & int64_t{255}), int64_t{16}) | al_shl((al_head(al_tail(al_tail(al_tail(bs)))) & int64_t{255}), int64_t{24}))));
    return xa_obj_elf_blist_str_loop(
      al_tail(al_tail(al_tail(al_tail(bs)))),
      al_cons(al_bytes_u32(w), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  } else {
    return xa_obj_elf_blist_str_loop(
      al_tail(bs),
      al_cons(al_bytes_byte((al_head(bs) & int64_t{255})), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Stream a byte-integer vector directly into a flat string in bounded 4 KiB blocks without building a byte list.
[[nodiscard]] AlVal xa_obj_elf_vec_str_loop(auto v, auto i, auto n, auto blk, auto nblk, auto done) {
  if (i >= n) {
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done));
  } else if (nblk >= int64_t{1024}) {
    return xa_obj_elf_vec_str_loop(v, i, n, nullptr, int64_t{0}, xa_obj_elf_close_blk(blk, done));
  } else if (al_fx_add(i, int64_t{4}) <= n) {
    const auto w = ((al_vec_ref(v, i) & int64_t{255}) | (al_shl((al_vec_ref(v, al_fx_add(i, int64_t{1})) & int64_t{255}), int64_t{8}) | (al_shl((al_vec_ref(v, al_fx_add(i, int64_t{2})) & int64_t{255}), int64_t{16}) | al_shl((al_vec_ref(v, al_fx_add(i, int64_t{3})) & int64_t{255}), int64_t{24}))));
    return xa_obj_elf_vec_str_loop(
      v,
      al_fx_add(i, int64_t{4}),
      n,
      al_cons(al_bytes_u32(w), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  } else {
    return xa_obj_elf_vec_str_loop(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_bytes_byte((al_vec_ref(v, i) & int64_t{255})), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Normalize a section payload (nil, binary string, byte list, or byte vec) into one flat byte string.
[[nodiscard]] AlVal xa_obj_elf_payload_str(auto p) {
  if (al_is_null(p)) {
    return "";
  } else if (al_is_str(p)) {
    return p;
  } else if (al_is_pair(p)) {
    return xa_obj_elf_blist_str_loop(p, nullptr, int64_t{0}, nullptr);
  } else if (al_is_vec(p)) {
    return xa_obj_elf_vec_str_loop(p, int64_t{0}, al_len(p), nullptr, int64_t{0}, nullptr);
  } else {
    throw std::runtime_error(al_str("xa-obj-elf-emit: section payload must be byte list, string, or vec"));
  }
}

/// Repeat a 16-byte zero block `k` times onto reversed chunk list `acc` and join with a trailing `rem`-byte slice.
// local
[[nodiscard]] AlVal xa_obj_elf_zeros_rep(auto z16, auto k, auto rem, auto acc) {
  if (k <= int64_t{0}) {
    return al_bytes_concat(al_if((rem > int64_t{0}), [&]() { return al_cons(al_sub(z16, int64_t{0}, rem), acc); }, [&]() { return acc; }));
  } else {
    return xa_obj_elf_zeros_rep(z16, al_fx_sub(k, int64_t{1}), rem, al_cons(z16, acc));
  }
}

/// Return a flat string of n zero bytes (used for small ELF section alignment pads).
[[nodiscard]] AlVal xa_obj_elf_zeros_str(auto n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    const auto z16 = al_bytes_concat(al_list(al_bytes_u64(int64_t{0}), al_bytes_u64(int64_t{0})));
    if (n <= int64_t{16}) {
      return al_sub(z16, int64_t{0}, n);
    } else {
      return xa_obj_elf_zeros_rep(z16, al_shr(n, int64_t{4}), (n & int64_t{15}), nullptr);
    }
  }
}

/// Push a byte list in forward order onto reversed byte accumulator (retained for COFF/small-buffer callers).
[[nodiscard]] AlVal xa_obj_elf_push_bytes_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_elf_push_bytes_list(al_tail(xs), al_cons((al_head(xs) & int64_t{255}), acc));
  }
}

/// Normalize raw section payload (list of byte ints, binary string, or vec) into a reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_vec_loop(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_obj_elf_push_vec_loop(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons((al_vec_ref(v, i) & int64_t{255}), acc)
    );
  }
}

/// Return the byte length of a section payload (list, string, or vec).
[[nodiscard]] AlVal xa_obj_elf_payload_len(auto p) {
  if (al_is_null(p)) {
    return int64_t{0};
  } else if (al_is_pair(p)) {
    return xa_list_len(p);
  } else if (al_is_str(p)) {
    return al_len(p);
  } else if (al_is_vec(p)) {
    return al_len(p);
  } else {
    throw std::runtime_error(al_str("xa-obj-elf-emit: section payload must be byte list, string, or vec"));
  }
}

/// Append a section payload (list, string, or vec) onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_payload(auto p, auto acc) {
  if (al_is_null(p)) {
    return acc;
  } else if (al_is_pair(p)) {
    return xa_obj_elf_push_bytes_list(p, acc);
  } else if (al_is_str(p)) {
    return xa_obj_elf_push_str_loop(p, int64_t{0}, al_len(p), acc);
  } else if (al_is_vec(p)) {
    return xa_obj_elf_push_vec_loop(p, int64_t{0}, al_len(p), acc);
  } else {
    throw std::runtime_error(al_str("xa-obj-elf-emit: unsupported section payload"));
  }
}

/// Round n up to a multiple of align (power of two).
[[nodiscard]] AlVal xa_obj_elf_align(auto n, auto align) {
  const auto mask = al_fx_sub(align, int64_t{1});
  return (al_fx_add(n, mask) & al_fx_sub(int64_t{0}, align));
}

/// Map logical section symbol (text, data, bss) to its ELF64 section header index (1, 2, 3).
[[nodiscard]] AlVal xa_obj_elf_sec_shndx(auto sec) {
  if (al_eq(sec, al_sym("text")) || al_equal(sec, "text")) {
    return int64_t{1};
  } else if (al_eq(sec, al_sym("data")) || al_equal(sec, "data")) {
    return int64_t{2};
  } else if (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss")) {
    return int64_t{3};
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: invalid section ", al_str(sec))));
  }
}

/// Return byte size of section sec from (text-sz data-sz bss-sz).
[[nodiscard]] AlVal xa_obj_elf_sec_size(auto sec, auto text_sz, auto data_sz, auto bss_sz) {
  if (al_eq(sec, al_sym("text")) || al_equal(sec, "text")) {
    return text_sz;
  } else if (al_eq(sec, al_sym("data")) || al_equal(sec, "data")) {
    return data_sz;
  } else if (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss")) {
    return bss_sz;
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: invalid section ", al_str(sec))));
  }
}

/// Map symbol kind (func, obj, notype) to ELF64 STT_* constant.
[[nodiscard]] AlVal xa_obj_elf_sym_type(auto kind) {
  if (al_eq(kind, al_sym("func")) || al_equal(kind, "func")) {
    return int64_t{2};
  } else if (al_eq(kind, al_sym("obj")) || al_equal(kind, "obj")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Merge two ascending string lists using xa-str-cmp, dropping duplicates.
// local
[[nodiscard]] AlVal xa_obj_elf_merge_strs(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else {
    const auto c = xa_str_cmp(al_head(a), al_head(b));
    if (c < int64_t{0}) {
      return xa_obj_elf_merge_strs(al_tail(a), b, al_cons(al_head(a), acc));
    } else if (c > int64_t{0}) {
      return xa_obj_elf_merge_strs(a, al_tail(b), al_cons(al_head(b), acc));
    } else {
      return xa_obj_elf_merge_strs(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
    }
  }
}

/// One pairwise merge pass over a list of ascending string runs.
// local
[[nodiscard]] AlVal xa_obj_elf_merge_str_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_obj_elf_merge_str_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_obj_elf_merge_strs(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Bottom-up O(N log N) merge sort of a string run list down to one ascending duplicate-free run.
// local
[[nodiscard]] AlVal xa_obj_elf_sort_str_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_obj_elf_sort_str_runs(xa_obj_elf_merge_str_runs(runs, nullptr));
  }
}

/// Insert string into sorted unique list using xa-str-cmp.
[[nodiscard]] AlVal xa_obj_elf_insert_sorted(auto s, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(acc, al_list(s));
  } else if (al_equal(s, al_head(xs))) {
    return xa_rev_prepend(acc, xs);
  } else if (xa_str_cmp(s, al_head(xs)) < int64_t{0}) {
    return xa_rev_prepend(acc, al_cons(s, xs));
  } else {
    return xa_obj_elf_insert_sorted(s, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Deduplicate and sort external symbol name strings deterministically in O(N log N) time.
[[nodiscard]] AlVal xa_obj_elf_sort_unique_strs(auto xs, auto acc) {
  const auto s = xa_obj_elf_sort_str_runs(xa_obj_elf_singletons(xs, nullptr));
  if (al_is_null(acc)) {
    return s;
  } else {
    return xa_obj_elf_merge_strs(s, acc, nullptr);
  }
}

/// Build a lookup map of local-defs (name -> sym-rec) and validate section bounds.
[[nodiscard]] AlVal xa_obj_elf_index_locals(auto defs, auto text_sz, auto data_sz, auto bss_sz, auto m) {
  if (al_is_null(defs)) {
    return m;
  } else {
    const auto d = al_head(defs);
    const auto nm = xa_obj_sym_name(d);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    const auto sz = xa_obj_sym_size(d);
    const auto lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz);
    if ((off < int64_t{0}) || (off > lim) || (sz < int64_t{0}) || ((off + sz) > lim)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: local symbol out of section bounds: ", nm)));
    } else {
      return xa_obj_elf_index_locals(al_tail(defs), text_sz, data_sz, bss_sz, al_put(m, nm, d));
    }
  }
}

/// Validate global-defs for duplicates and section bounds, returning a set map of global names.
[[nodiscard]] AlVal xa_obj_elf_check_globals(auto defs, auto text_sz, auto data_sz, auto bss_sz, auto seen) {
  if (al_is_null(defs)) {
    return seen;
  } else {
    const auto d = al_head(defs);
    const auto nm = xa_obj_sym_name(d);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    const auto sz = xa_obj_sym_size(d);
    const auto lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz);
    if (al_has(seen, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: duplicate global symbol: ", nm)));
    } else if ((off < int64_t{0}) || (off > lim) || (sz < int64_t{0}) || ((off + sz) > lim)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: global symbol out of section bounds: ", nm)));
    } else {
      return xa_obj_elf_check_globals(
        al_tail(defs),
        text_sz,
        data_sz,
        bss_sz,
        al_put(seen, nm, true)
      );
    }
  }
}

/// Scan bytes [i..n) of string `s` to verify no embedded NUL byte appears in an object symbol name.
// local
[[nodiscard]] AlVal xa_obj_sym_no_nul_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_at(s, i) == int64_t{0}) {
    return nullptr;
  } else {
    return xa_obj_sym_no_nul_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return true when `nm` is a non-empty string free of embedded NUL bytes (valid for ELF/COFF/Mach-O string tables).
[[nodiscard]] AlVal xa_obj_sym_name_valid_p(auto nm) {
  return al_and(
    al_is_str(nm),
    [&]() -> AlVal {
      return al_and(
        (al_len(nm) > int64_t{0}),
        [&]() -> AlVal {
          return xa_obj_sym_no_nul_loop(nm, int64_t{0}, al_len(nm));
        }
      );
    }
  );
}

/// Verify no external symbol collides with a defined global symbol or carries an invalid name.
[[nodiscard]] AlVal xa_obj_elf_check_exts(auto exts, auto gseen) {
  if (al_is_null(exts)) {
    return true;
  } else if (al_is_null(xa_obj_sym_name_valid_p(al_head(exts)))) {
    throw std::runtime_error(al_str("xa-obj-elf-emit: external symbol name must be non-empty and contain no NUL bytes"));
  } else if (al_has(gseen, al_head(exts))) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: external symbol collides with global definition: ", al_head(exts))));
  } else {
    return xa_obj_elf_check_exts(al_tail(exts), gseen);
  }
}

/// Intern a symbol name into the .strtab builder state (off-map . (next-off . rev-bytes)).
[[nodiscard]] AlVal xa_obj_elf_strtab_add(auto s, auto st) {
  const auto om = al_head(st);
  const auto hit = al_get(om, s);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto rest = al_tail(st);
    const auto off = al_head(rest);
    const auto rbytes = al_tail(rest);
    const auto nbytes = xa_obj_elf_push_cstr(s, rbytes);
    const auto noff = al_fx_add(off, al_fx_add(al_len(s), int64_t{1}));
    return al_cons(off, al_cons(al_put(om, s, off), al_cons(noff, nbytes)));
  }
}

/// Intern a symbol name into the chunked .strtab state (off-map next-off blk nblk done).
[[nodiscard]] AlVal xa_obj_elf_strtab_add_blk(auto s, auto st) {
  const auto om = al_nth(int64_t{0}, st);
  const auto hit = al_get(om, s);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto off = al_nth(int64_t{1}, st);
    const auto blk0 = al_nth(int64_t{2}, st);
    const auto n0 = al_nth(int64_t{3}, st);
    const auto done0 = al_nth(int64_t{4}, st);
    const auto flush = (n0 >= int64_t{1024});
    const auto blk = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk0; });
    const auto n = al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return n0; });
    const auto done = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk0, done0); }, [&]() { return done0; });
    const auto blk1 = al_cons(al_bytes_byte(int64_t{0}), al_cons(s, blk));
    const auto noff = al_fx_add(off, al_fx_add(al_len(s), int64_t{1}));
    return al_cons(off, al_list(al_put(om, s, off), noff, blk1, al_fx_add(n, int64_t{2}), done));
  }
}

/// Finalize a chunked .strtab builder state into one flat byte string.
[[nodiscard]] AlVal xa_obj_elf_strtab_finish(auto st) {
  return xa_obj_elf_join_done(xa_obj_elf_close_blk(al_nth(int64_t{2}, st), al_nth(int64_t{4}, st)));
}

/// Finalize a bounded-block chunk writer state (blk nblk done) into one flat byte string.
[[nodiscard]] AlVal xa_obj_elf_blk_finish(auto st) {
  return xa_obj_elf_join_done(xa_obj_elf_close_blk(al_nth(int64_t{0}, st), al_nth(int64_t{2}, st)));
}

/// Encode one 24-byte Elf64_Sym entry onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_sym(auto st_name, auto st_info, auto st_other, auto st_shndx, auto st_value, auto st_size, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u32(st_name, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons((st_info & int64_t{255}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons((st_other & int64_t{255}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_u16(st_shndx, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_u64(st_value, _x_th_5);
  return xa_obj_elf_push_u64(st_size, _x_th_6);
}

/// Append one 24-byte Elf64_Sym entry onto a bounded-block chunk writer state (blk nblk done).
[[nodiscard]] AlVal xa_obj_elf_symblk_push(auto st_name, auto st_info, auto st_other, auto st_shndx, auto st_value, auto st_size, auto sym_st) {
  const auto blk0 = al_nth(int64_t{0}, sym_st);
  const auto n0 = al_nth(int64_t{1}, sym_st);
  const auto done0 = al_nth(int64_t{2}, sym_st);
  const auto flush = (n0 >= int64_t{512});
  const auto blk = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk0; });
  const auto n = al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return n0; });
  const auto done = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk0, done0); }, [&]() { return done0; });
  const auto w1 = ((st_info & int64_t{255}) | (al_shl((st_other & int64_t{255}), int64_t{8}) | al_shl((st_shndx & int64_t{65535}), int64_t{16})));
  const auto blk1 = al_cons(xa_obj_elf_u64_str(st_size), al_cons(xa_obj_elf_u64_str(st_value), al_cons(al_bytes_u32(w1), al_cons(al_bytes_u32((st_name & int64_t{4294967295LL})), blk))));
  return al_list(blk1, al_fx_add(n, int64_t{1}), done);
}

/// Append local or global defined symbols to chunked .symtab and .strtab, returning (sym-st . str-st).
[[nodiscard]] AlVal xa_obj_elf_emit_def_syms_blk(auto defs, auto bind, auto sym_st, auto str_st) {
  if (al_is_null(defs)) {
    return al_cons(sym_st, str_st);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_if((bind == int64_t{0}), [&]() { return xa_obj_sym_display_name(d); }, [&]() { return xa_obj_sym_name(d); });
    const auto shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d));
    const auto off = xa_obj_sym_off(d);
    const auto sz = xa_obj_sym_size(d);
    const auto stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d));
    const auto info = (al_shl(bind, int64_t{4}) | stt);
    const auto sr = xa_obj_elf_strtab_add_blk(nm, str_st);
    const auto nsym = xa_obj_elf_symblk_push(al_head(sr), info, int64_t{0}, shndx, off, sz, sym_st);
    return xa_obj_elf_emit_def_syms_blk(al_tail(defs), bind, nsym, al_tail(sr));
  }
}

/// Append undefined external symbols to chunked .symtab and .strtab, recording name -> symtab index.
[[nodiscard]] AlVal xa_obj_elf_emit_ext_syms_blk(auto exts, auto idx, auto ext_idx_m, auto sym_st, auto str_st) {
  if (al_is_null(exts)) {
    return al_list(ext_idx_m, sym_st, str_st);
  } else {
    const auto nm = al_head(exts);
    const auto sr = xa_obj_elf_strtab_add_blk(nm, str_st);
    const auto nsym = xa_obj_elf_symblk_push(
      al_head(sr),
      int64_t{16},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      sym_st
    );
    return xa_obj_elf_emit_ext_syms_blk(
      al_tail(exts),
      al_fx_add(idx, int64_t{1}),
      al_put(ext_idx_m, nm, idx),
      nsym,
      al_tail(sr)
    );
  }
}

/// Append local or global defined symbols to .symtab and .strtab, returning (rev-sym-bytes . strtab-st).
[[nodiscard]] AlVal xa_obj_elf_emit_def_syms(auto defs, auto bind, auto sym_acc, auto str_st) {
  if (al_is_null(defs)) {
    return al_cons(sym_acc, str_st);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_if((bind == int64_t{0}), [&]() { return xa_obj_sym_display_name(d); }, [&]() { return xa_obj_sym_name(d); });
    const auto shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d));
    const auto off = xa_obj_sym_off(d);
    const auto sz = xa_obj_sym_size(d);
    const auto stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d));
    const auto info = (al_shl(bind, int64_t{4}) | stt);
    const auto sr = xa_obj_elf_strtab_add(nm, str_st);
    const auto nsym = xa_obj_elf_push_sym(al_head(sr), info, int64_t{0}, shndx, off, sz, sym_acc);
    return xa_obj_elf_emit_def_syms(al_tail(defs), bind, nsym, al_tail(sr));
  }
}

/// Append undefined external symbols to .symtab and .strtab, recording name -> symtab index.
[[nodiscard]] AlVal xa_obj_elf_emit_ext_syms(auto exts, auto idx, auto ext_idx_m, auto sym_acc, auto str_st) {
  if (al_is_null(exts)) {
    return al_list(ext_idx_m, sym_acc, str_st);
  } else {
    const auto nm = al_head(exts);
    const auto sr = xa_obj_elf_strtab_add(nm, str_st);
    const auto nsym = xa_obj_elf_push_sym(
      al_head(sr),
      int64_t{16},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      sym_acc
    );
    return xa_obj_elf_emit_ext_syms(
      al_tail(exts),
      al_fx_add(idx, int64_t{1}),
      al_put(ext_idx_m, nm, idx),
      nsym,
      al_tail(sr)
    );
  }
}

/// Encode one 24-byte Elf64_Rela entry onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_rela(auto r_off, auto sym_idx, auto r_type, auto r_addend, auto acc) {
  const auto r_info = ((sym_idx * int64_t{4294967296LL}) + r_type);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u64(r_off, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u64(r_info, _x_th_2);
  return xa_obj_elf_push_u64(r_addend, _x_th_3);
}

/// Append one 24-byte Elf64_Rela entry onto a bounded-block chunk writer state (blk nblk done).
[[nodiscard]] AlVal xa_obj_elf_relablk_push(auto r_off, auto sym_idx, auto r_type, auto r_addend, auto rela_st) {
  const auto blk0 = al_nth(int64_t{0}, rela_st);
  const auto n0 = al_nth(int64_t{1}, rela_st);
  const auto done0 = al_nth(int64_t{2}, rela_st);
  const auto flush = (n0 >= int64_t{512});
  const auto blk = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk0; });
  const auto n = al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return n0; });
  const auto done = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk0, done0); }, [&]() { return done0; });
  const auto blk1 = al_cons(xa_obj_elf_u64_str(r_addend), al_cons(al_bytes_u32((sym_idx & int64_t{4294967295LL})), al_cons(al_bytes_u32((r_type & int64_t{4294967295LL})), al_cons(xa_obj_elf_u64_str(r_off), blk))));
  return al_list(blk1, al_fx_add(n, int64_t{1}), done);
}

/// Fail-closed check that addend fits within small PIC signed 32-bit range (±2 GiB).
[[nodiscard]] AlVal xa_obj_elf_chk_pic_addend(auto a, auto ctx) {
  if ((a < int64_t{-2147483648}) || (a > int64_t{2147483647})) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: small-PIC addend overflow in ", al_cat(ctx, al_cat(": ", al_str(a))))));
  } else {
    return a;
  }
}

/// Resolve an internal relocation target symbol against local-defs, verifying existence and section match.
[[nodiscard]] AlVal xa_obj_elf_resolve_local(auto skind, auto sname, auto local_m) {
  const auto ldef = al_get(local_m, sname);
  if (al_is_null(ldef)) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unresolved internal reloc symbol: ", sname)));
  } else {
    const auto lsec = xa_obj_sym_sec(ldef);
    if (!(xa_obj_elf_sec_shndx(lsec) == xa_obj_elf_sec_shndx(skind))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: section mismatch for symbol ", al_cat(sname, al_cat(": expected ", al_cat(al_str(skind), al_cat(", got ", al_str(lsec))))))));
    } else {
      return al_cons(xa_obj_elf_sec_shndx(skind), xa_obj_sym_off(ldef));
    }
  }
}

/// Resolve an external relocation symbol against the undefined symbol index map.
[[nodiscard]] AlVal xa_obj_elf_resolve_ext(auto sname, auto ext_idx_m) {
  const auto idx = al_get(ext_idx_m, sname);
  if (al_is_null(idx)) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unresolved external symbol: ", sname)));
  } else {
    return idx;
  }
}

/// Validate and resolve one x86-64 .text relocation record into (off sym-idx r-type r-addend).
[[nodiscard]] AlVal xa_obj_elf_decode_x64_treloc(auto r, auto text_sz, auto local_m, auto ext_idx_m) {
  const auto off = xa_obj_tr_off(r);
  const auto kind = xa_obj_tr_kind(r);
  const auto skind = xa_obj_tr_skind(r);
  const auto sname = xa_obj_tr_sname(r);
  const auto addend = xa_obj_tr_addend(r);
  const auto nextoff = xa_obj_tr_nextoff(r);
  const auto delta = al_if((nextoff > off), [&]() { return al_fx_sub(nextoff, off); }, [&]() { return int64_t{4}; });
  if ((off < int64_t{0}) || ((off + int64_t{4}) > text_sz)) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: ", al_str(off))));
  } else if (al_eq(kind, al_sym("x64-plt32")) || al_equal(kind, "x64-plt32")) {
    if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
      const auto sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
      const auto ra = al_fx_sub(addend, delta);
      (void)(xa_obj_elf_chk_pic_addend(ra, sname));
      return al_list(off, sidx, int64_t{4}, ra);
    } else {
      const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
      const auto ra = al_fx_sub((al_tail(lr) + addend), delta);
      (void)(xa_obj_elf_chk_pic_addend(ra, sname));
      return al_list(off, al_head(lr), int64_t{4}, ra);
    }
  } else if (al_eq(kind, al_sym("x64-pc32")) || al_equal(kind, "x64-pc32")) {
    if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
      const auto sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
      const auto ra = al_fx_sub(addend, delta);
      (void)(xa_obj_elf_chk_pic_addend(ra, sname));
      return al_list(off, sidx, int64_t{2}, ra);
    } else {
      const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
      const auto ra = al_fx_sub((al_tail(lr) + addend), delta);
      (void)(xa_obj_elf_chk_pic_addend(ra, sname));
      return al_list(off, al_head(lr), int64_t{2}, ra);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unsupported x86-64 text reloc kind: ", al_str(kind))));
  }
}

/// Encode one x86-64 .text relocation record onto reversed .rela.text byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_emit_x64_treloc(auto r, auto text_sz, auto local_m, auto ext_idx_m, auto acc) {
  const auto d = xa_obj_elf_decode_x64_treloc(r, text_sz, local_m, ext_idx_m);
  return xa_obj_elf_push_rela(
    al_nth(int64_t{0}, d),
    al_nth(int64_t{1}, d),
    al_nth(int64_t{2}, d),
    al_nth(int64_t{3}, d),
    acc
  );
}

/// Validate and resolve one AArch64 .text relocation record into (off sym-idx r-type r-addend).
[[nodiscard]] AlVal xa_obj_elf_decode_a64_treloc(auto r, auto text_sz, auto local_m, auto ext_idx_m) {
  const auto off = xa_obj_tr_off(r);
  const auto kind = xa_obj_tr_kind(r);
  const auto skind = xa_obj_tr_skind(r);
  const auto sname = xa_obj_tr_sname(r);
  const auto addend = xa_obj_tr_addend(r);
  if ((off < int64_t{0}) ||
    ((off + int64_t{4}) > text_sz) ||
    (!((off & int64_t{3}) == int64_t{0}))) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: ", al_str(off))));
  } else if (al_eq(kind, al_sym("a64-call26")) ||
    al_equal(kind, "a64-call26") ||
    al_eq(kind, al_sym("a64-jump26")) ||
    al_equal(kind, "a64-jump26")) {
    const auto rtype = ((al_eq(kind, al_sym("a64-call26")) || al_equal(kind, "a64-call26")) ? int64_t{283} : int64_t{282});
    if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
      const auto sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
      (void)(xa_obj_elf_chk_pic_addend(addend, sname));
      return al_list(off, sidx, rtype, addend);
    } else {
      const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
      const auto ra = (al_tail(lr) + addend);
      (void)(xa_obj_elf_chk_pic_addend(ra, sname));
      return al_list(off, al_head(lr), rtype, ra);
    }
  } else if (al_eq(kind, al_sym("a64-adrp")) ||
    al_equal(kind, "a64-adrp") ||
    al_eq(kind, al_sym("a64-add-lo12")) ||
    al_equal(kind, "a64-add-lo12") ||
    al_eq(kind, al_sym("a64-ldst64-lo12")) ||
    al_equal(kind, "a64-ldst64-lo12") ||
    al_eq(kind, al_sym("a64-ldst32-lo12")) ||
    al_equal(kind, "a64-ldst32-lo12") ||
    al_eq(kind, al_sym("a64-ldst16-lo12")) ||
    al_equal(kind, "a64-ldst16-lo12") ||
    al_eq(kind, al_sym("a64-ldst8-lo12")) ||
    al_equal(kind, "a64-ldst8-lo12")) {
    const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
    const auto sidx = al_head(lr);
    const auto ra = (al_tail(lr) + addend);
    const auto rtype = [&]() -> AlVal {
      if (al_eq(kind, al_sym("a64-adrp")) || al_equal(kind, "a64-adrp")) {
        return int64_t{275};
      } else if (al_eq(kind, al_sym("a64-add-lo12")) || al_equal(kind, "a64-add-lo12")) {
        return int64_t{277};
      } else if (al_eq(kind, al_sym("a64-ldst64-lo12")) || al_equal(kind, "a64-ldst64-lo12")) {
        if (!((ra & int64_t{7}) == int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: ", sname)));
        } else {
          return int64_t{286};
        }
      } else if (al_eq(kind, al_sym("a64-ldst32-lo12")) || al_equal(kind, "a64-ldst32-lo12")) {
        if (!((ra & int64_t{3}) == int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: ", sname)));
        } else {
          return int64_t{285};
        }
      } else if (al_eq(kind, al_sym("a64-ldst16-lo12")) || al_equal(kind, "a64-ldst16-lo12")) {
        if (!((ra & int64_t{1}) == int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: ", sname)));
        } else {
          return int64_t{284};
        }
      } else {
        return int64_t{278};
      }
    }();
    (void)(xa_obj_elf_chk_pic_addend(ra, sname));
    return al_list(off, sidx, rtype, ra);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unsupported AArch64 text reloc kind: ", al_str(kind))));
  }
}

/// Encode one AArch64 .text relocation record onto reversed .rela.text byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_emit_a64_treloc(auto r, auto text_sz, auto local_m, auto ext_idx_m, auto acc) {
  const auto d = xa_obj_elf_decode_a64_treloc(r, text_sz, local_m, ext_idx_m);
  return xa_obj_elf_push_rela(
    al_nth(int64_t{0}, d),
    al_nth(int64_t{1}, d),
    al_nth(int64_t{2}, d),
    al_nth(int64_t{3}, d),
    acc
  );
}

/// Encode all .text relocations into reversed .rela.text byte list.
[[nodiscard]] AlVal xa_obj_elf_emit_trelocs(auto trelocs, auto is_x64, auto text_sz, auto local_m, auto ext_idx_m, auto acc) {
  if (al_is_null(trelocs)) {
    return acc;
  } else {
    const auto nacc = al_if(al_truthy(is_x64), [&]() { return xa_obj_elf_emit_x64_treloc(al_head(trelocs), text_sz, local_m, ext_idx_m, acc); }, [&]() { return xa_obj_elf_emit_a64_treloc(al_head(trelocs), text_sz, local_m, ext_idx_m, acc); });
    return xa_obj_elf_emit_trelocs(al_tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nacc);
  }
}

/// Stream all .text relocations into a flat .rela.text byte string in bounded 512-entry blocks.
[[nodiscard]] AlVal xa_obj_elf_emit_trelocs_str(auto trelocs, auto is_x64, auto text_sz, auto local_m, auto ext_idx_m, auto rela_st) {
  if (al_is_null(trelocs)) {
    return xa_obj_elf_blk_finish(rela_st);
  } else {
    const auto d = al_if(al_truthy(is_x64), [&]() { return xa_obj_elf_decode_x64_treloc(al_head(trelocs), text_sz, local_m, ext_idx_m); }, [&]() { return xa_obj_elf_decode_a64_treloc(al_head(trelocs), text_sz, local_m, ext_idx_m); });
    const auto nst = xa_obj_elf_relablk_push(
      al_nth(int64_t{0}, d),
      al_nth(int64_t{1}, d),
      al_nth(int64_t{2}, d),
      al_nth(int64_t{3}, d),
      rela_st
    );
    return xa_obj_elf_emit_trelocs_str(al_tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nst);
  }
}

/// Encode all .data 64-bit pointer relocations into reversed .rela.data byte list.
[[nodiscard]] AlVal xa_obj_elf_emit_drelocs(auto drelocs, auto rtype, auto data_sz, auto local_m, auto ext_idx_m, auto acc) {
  if (al_is_null(drelocs)) {
    return acc;
  } else {
    const auto r = al_head(drelocs);
    const auto off = xa_obj_dr_off(r);
    const auto skind = xa_obj_dr_skind(r);
    const auto sname = xa_obj_dr_sname(r);
    const auto addend = xa_obj_dr_addend(r);
    if ((off < int64_t{0}) || ((off + int64_t{8}) > data_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: data reloc offset out of bounds: ", al_str(off))));
    } else {
      const auto nacc = [&]() -> AlVal {
        if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
          return xa_obj_elf_push_rela(off, xa_obj_elf_resolve_ext(sname, ext_idx_m), rtype, addend, acc);
        } else {
          const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
          return xa_obj_elf_push_rela(off, al_head(lr), rtype, (al_tail(lr) + addend), acc);
        }
      }();
      return xa_obj_elf_emit_drelocs(al_tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nacc);
    }
  }
}

/// Stream all .data 64-bit pointer relocations into a flat .rela.data byte string in bounded 512-entry blocks.
[[nodiscard]] AlVal xa_obj_elf_emit_drelocs_str(auto drelocs, auto rtype, auto data_sz, auto local_m, auto ext_idx_m, auto rela_st) {
  if (al_is_null(drelocs)) {
    return xa_obj_elf_blk_finish(rela_st);
  } else {
    const auto r = al_head(drelocs);
    const auto off = xa_obj_dr_off(r);
    const auto skind = xa_obj_dr_skind(r);
    const auto sname = xa_obj_dr_sname(r);
    const auto addend = xa_obj_dr_addend(r);
    if ((off < int64_t{0}) || ((off + int64_t{8}) > data_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: data reloc offset out of bounds: ", al_str(off))));
    } else {
      const auto nst = [&]() -> AlVal {
        if (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext")) {
          return xa_obj_elf_relablk_push(
            off,
            xa_obj_elf_resolve_ext(sname, ext_idx_m),
            rtype,
            addend,
            rela_st
          );
        } else {
          const auto lr = xa_obj_elf_resolve_local(skind, sname, local_m);
          return xa_obj_elf_relablk_push(off, al_head(lr), rtype, (al_tail(lr) + addend), rela_st);
        }
      }();
      return xa_obj_elf_emit_drelocs_str(al_tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nst);
    }
  }
}

/// Encode the 64-byte Elf64_Ehdr for ET_REL onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_ehdr(auto e_machine, auto shoff, auto shnum, auto shstrndx, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(int64_t{127}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(int64_t{69}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(int64_t{76}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(int64_t{70}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(int64_t{2}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(int64_t{1}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(int64_t{1}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(int64_t{0}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_obj_elf_push_zeros(int64_t{8}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_obj_elf_push_u16(int64_t{1}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_obj_elf_push_u16(e_machine, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_obj_elf_push_u32(int64_t{1}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_obj_elf_push_u64(int64_t{0}, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_obj_elf_push_u64(int64_t{0}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_obj_elf_push_u64(shoff, _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_obj_elf_push_u32(int64_t{0}, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_obj_elf_push_u16(int64_t{64}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_obj_elf_push_u16(int64_t{0}, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_obj_elf_push_u16(int64_t{0}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_obj_elf_push_u16(int64_t{64}, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_obj_elf_push_u16(shnum, _x_th_21);
  return xa_obj_elf_push_u16(shstrndx, _x_th_22);
}

/// Encode one 64-byte Elf64_Shdr entry onto reversed byte accumulator.
[[nodiscard]] AlVal xa_obj_elf_push_shdr(auto sh_name, auto sh_type, auto sh_flags, auto sh_addr, auto sh_off, auto sh_size, auto sh_link, auto sh_info, auto sh_align, auto sh_entsz, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_u32(sh_name, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_u32(sh_type, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_u64(sh_flags, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_u64(sh_addr, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_u64(sh_off, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_elf_push_u64(sh_size, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_elf_push_u32(sh_link, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_obj_elf_push_u32(sh_info, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_obj_elf_push_u64(sh_align, _x_th_9);
  return xa_obj_elf_push_u64(sh_entsz, _x_th_10);
}

/// Return true if symbol name nm is a private assembler label (.L*) that should be omitted from .symtab
/// (keeping .Lxa_blk_* catch-return block symbols visible).
[[nodiscard]] AlVal xa_obj_elf_private_lbl_p(auto nm) {
  return ((al_len(nm) >= int64_t{2}) &&
    (al_at_c<0>(nm) == int64_t{46}) &&
    (al_at_c<1>(nm) == int64_t{76}) &&
    (!((al_len(nm) >= int64_t{9}) && al_equal(al_sub(nm, int64_t{0}, int64_t{9}), ".Lxa_blk_"))));
}

/// Filter out local-defs whose internal names are already exported in global-defs, plus private .L* labels,
/// so .symtab has no duplicate LOCAL+GLOBAL entries or trampoline label bloat.
[[nodiscard]] AlVal xa_obj_elf_filter_locals(auto defs, auto gseen, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto nm = xa_obj_sym_name(d);
    return xa_obj_elf_filter_locals(
      al_tail(defs),
      gseen,
      al_if((al_has(gseen, nm) || al_truthy(xa_obj_elf_private_lbl_p(nm))), [&]() { return acc; }, [&]() { return al_cons(d, acc); })
    );
  }
}

/// True for a `func` symbol in .text that names a code entry (not a `.L*` block or private label).
[[nodiscard]] AlVal xa_obj_elf_entry_func_p(auto d) {
  const auto nm = xa_obj_sym_name(d);
  return ((xa_obj_elf_sym_type(xa_obj_sym_kind(d)) == int64_t{2}) &&
    (xa_obj_elf_sec_shndx(xa_obj_sym_sec(d)) == int64_t{1}) &&
    al_is_str(nm) &&
    (!((al_len(nm) >= int64_t{1}) && (al_at_c<0>(nm) == int64_t{46}))));
}

/// Offsets of the code-entry `func` symbols of `defs`, prepended to `acc`.
[[nodiscard]] AlVal xa_obj_elf_func_offs(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else if (al_truthy(xa_obj_elf_entry_func_p(al_head(defs)))) {
    return xa_obj_elf_func_offs(al_tail(defs), al_cons(xa_obj_sym_off(al_head(defs)), acc));
  } else {
    return xa_obj_elf_func_offs(al_tail(defs), acc);
  }
}

/// Merge two ascending integer lists, dropping duplicates.
[[nodiscard]] AlVal xa_obj_elf_merge_ints(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(a) < al_head(b)) {
    return xa_obj_elf_merge_ints(al_tail(a), b, al_cons(al_head(a), acc));
  } else if (al_head(a) > al_head(b)) {
    return xa_obj_elf_merge_ints(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_obj_elf_merge_ints(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
  }
}

/// One pairwise merge pass over a list of ascending runs.
[[nodiscard]] AlVal xa_obj_elf_merge_runs(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_obj_elf_merge_runs(
      al_tail(al_tail(runs)),
      al_cons(xa_obj_elf_merge_ints(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Bottom-up merge sort of a run list down to one ascending run.
[[nodiscard]] AlVal xa_obj_elf_sort_runs(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_obj_elf_sort_runs(xa_obj_elf_merge_runs(runs, nullptr));
  }
}

/// Ascending, duplicate-free copy of the integer list `xs` (singleton runs merged bottom-up).
[[nodiscard]] AlVal xa_obj_elf_sort_ints(auto xs) {
  return xa_obj_elf_sort_runs(xa_obj_elf_singletons(xs, nullptr));
}

/// The singleton runs `((x) ...)` of list `xs`.
[[nodiscard]] AlVal xa_obj_elf_singletons(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_obj_elf_singletons(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Map each offset of ascending list `starts` to the next one, the last to `end`.
[[nodiscard]] AlVal xa_obj_elf_next_map(auto starts, auto end, auto m) {
  if (al_is_null(starts)) {
    return m;
  } else if (al_is_null(al_tail(starts))) {
    return al_put(m, al_head(starts), end);
  } else {
    return xa_obj_elf_next_map(
      al_tail(starts),
      end,
      al_put(m, al_head(starts), al_head(al_tail(starts)))
    );
  }
}

/// `defs` with every zero-size code-entry `func` symbol sized up to the next code entry (or the end of .text), the
/// extent its DWARF `DW_AT_high_pc` covers; when `explicit-m` names a symbol, its exact non-padded size wins.
[[nodiscard]] AlVal xa_obj_elf_size_funcs_ex(auto defs, auto nxt, auto explicit_m, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto nm = xa_obj_sym_name(d);
    const auto ex = al_if(((!al_is_null(explicit_m)) && al_has(explicit_m, nm)), [&]() { return al_get(explicit_m, nm); }, [&]() { return nullptr; });
    const auto nx = [&]() -> AlVal {
      if (al_is_null(ex) &&
        al_equal(xa_obj_sym_size(d), int64_t{0}) &&
        al_truthy(xa_obj_elf_entry_func_p(d))) {
        return al_get(nxt, xa_obj_sym_off(d));
      } else {
        return nullptr;
      }
    }();
    const auto nsz = [&]() -> AlVal {
      if (al_is_int(ex)) {
        return ex;
      } else if (al_is_int(nx) && (nx > xa_obj_sym_off(d))) {
        return (nx - xa_obj_sym_off(d));
      } else {
        return nullptr;
      }
    }();
    return xa_obj_elf_size_funcs_ex(
      al_tail(defs),
      nxt,
      explicit_m,
      al_cons([&]() -> AlVal {
        if (al_is_int(nsz)) {
          return xa_append_fast(
            al_list(
              al_nth(int64_t{0}, d),
              al_nth(int64_t{1}, d),
              al_nth(int64_t{2}, d),
              nsz,
              al_nth(int64_t{4}, d)
            ),
            al_tail(al_tail(al_tail(al_tail(al_tail(d)))))
          );
        } else {
          return d;
        }
      }(), acc)
    );
  }
}

/// Backwards-compatible wrapper sizing zero-size code-entry `func` symbols without an explicit size override map.
[[nodiscard]] AlVal xa_obj_elf_size_funcs(auto defs, auto nxt, auto acc) {
  return xa_obj_elf_size_funcs_ex(defs, nxt, nullptr, acc);
}

/// True when a symbol/reloc section tag denotes `.bss`.
// local
[[nodiscard]] AlVal xa_obj_bss_sec_p(auto sec) {
  return (al_eq(sec, al_sym("bss")) || al_equal(sec, "bss"));
}

/// True when `nm` is one of the standalone 16-byte-aligned runtime or static-quote `.bss` buffers moved by `xa-rt-bss-split`.
// local
[[nodiscard]] AlVal xa_obj_rt_bss_prunable_p(auto nm) {
  return (al_is_str(nm) &&
    (al_equal(nm, "rt_actor_buckets") ||
      al_equal(nm, "rt_pool_l0_inline_job") ||
      al_equal(nm, "rt_pool_l1_inline_job") ||
      al_equal(nm, "rt_peer_buckets") ||
      al_equal(nm, "rt_conn_pend") ||
      al_equal(nm, "rt_hs_slots") ||
      al_equal(nm, "rt_unix_fd_tab") ||
      al_equal(nm, "rt_shm_tab") ||
      al_equal(nm, "rt_proc_tab") ||
      al_equal(nm, "rt_mmap_tab") ||
      al_equal(nm, "rt_uring_tab") ||
      al_equal(nm, "rt_pal_futex_table") ||
      al_equal(nm, "rt_lib_init_errbuf") ||
      al_equal(nm, "rt_lib_pool_thr") ||
      al_equal(nm, "xa_qs_cells")));
}

/// Mark every target symbol referenced by `.text` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
// local
[[nodiscard]] AlVal xa_obj_bss_treloc_refs(auto trelocs, auto m) {
  if (al_is_null(trelocs)) {
    return m;
  } else {
    const auto nm = xa_obj_tr_sname(al_head(trelocs));
    return xa_obj_bss_treloc_refs(
      al_tail(trelocs),
      al_if(al_is_str(nm), [&]() { return al_put(m, nm, true); }, [&]() { return m; })
    );
  }
}

/// Mark every target symbol referenced by `.data` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
// local
[[nodiscard]] AlVal xa_obj_bss_dreloc_refs(auto drelocs, auto m) {
  if (al_is_null(drelocs)) {
    return m;
  } else {
    const auto nm = xa_obj_dr_sname(al_head(drelocs));
    return xa_obj_bss_dreloc_refs(
      al_tail(drelocs),
      al_if(al_is_str(nm), [&]() { return al_put(m, nm, true); }, [&]() { return m; })
    );
  }
}

/// True when any global symbol definition resides in `.bss`.
// local
[[nodiscard]] AlVal xa_obj_has_bss_global_p(auto gdefs) {
  if (al_is_null(gdefs)) {
    return nullptr;
  } else if (al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(al_head(gdefs))))) {
    return true;
  } else {
    return xa_obj_has_bss_global_p(al_tail(gdefs));
  }
}

/// Drop the first `n` elements of list `xs`.
// local
[[nodiscard]] AlVal xa_obj_bss_drop(auto xs, auto n) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_obj_bss_drop(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Partition local-defs into `(non-bss base-sym bss-syms)`, or `nil` if any non-base `.bss` symbol is not prunable.
// local
[[nodiscard]] AlVal xa_obj_split_bss_locals(auto locals, auto non_bss, auto base_sym, auto bss_syms) {
  if (al_is_null(locals)) {
    return al_list(al_reverse(non_bss), base_sym, bss_syms);
  } else {
    const auto s = al_head(locals);
    if (!al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(s)))) {
      return xa_obj_split_bss_locals(al_tail(locals), al_cons(s, non_bss), base_sym, bss_syms);
    } else {
      const auto nm = xa_obj_sym_name(s);
      if (al_equal(nm, "xa_bss_base") &&
        (xa_obj_sym_off(s) == int64_t{0}) &&
        (xa_obj_sym_size(s) == int64_t{0})) {
        return xa_obj_split_bss_locals(al_tail(locals), non_bss, s, bss_syms);
      } else if (al_truthy(xa_obj_rt_bss_prunable_p(nm))) {
        return xa_obj_split_bss_locals(al_tail(locals), non_bss, base_sym, al_cons(s, bss_syms));
      } else {
        return nullptr;
      }
    }
  }
}

/// Tail-recursively insert `.bss` symbol `sym` into offset-ascending list `sorted`.
// local
[[nodiscard]] AlVal xa_obj_bss_insert(auto sym, auto sorted, auto rev_pfx) {
  if (al_is_null(sorted) || (xa_obj_sym_off(sym) <= xa_obj_sym_off(al_head(sorted)))) {
    return xa_rev_prepend(rev_pfx, al_cons(sym, sorted));
  } else {
    return xa_obj_bss_insert(sym, al_tail(sorted), al_cons(al_head(sorted), rev_pfx));
  }
}

/// Sort prunable `.bss` symbols in ascending section-offset order.
// local
[[nodiscard]] AlVal xa_obj_bss_sort(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_obj_bss_sort(al_tail(syms), xa_obj_bss_insert(al_head(syms), acc, nullptr));
  }
}

/// Compact contiguous 16-byte-aligned runtime `.bss` symbols, dropping unreferenced tables; returns `(new-bss-sz . kept)` or `nil`.
// local
[[nodiscard]] AlVal xa_obj_compact_bss_syms(auto sorted, auto bss_sz, auto ref_m, auto prev_end, auto new_off, auto acc) {
  if (al_is_null(sorted)) {
    if (prev_end == bss_sz) {
      return al_cons(new_off, al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto s = al_head(sorted);
    const auto off = xa_obj_sym_off(s);
    const auto next_off = al_if(al_is_pair(al_tail(sorted)), [&]() { return xa_obj_sym_off(al_head(al_tail(sorted))); }, [&]() { return bss_sz; });
    const auto span = al_fx_sub(next_off, off);
    const auto orig_sz = xa_obj_sym_size(s);
    if ((!(off == prev_end)) ||
      (span <= int64_t{0}) ||
      (!((span & int64_t{15}) == int64_t{0})) ||
      (orig_sz < int64_t{0}) ||
      (orig_sz > span)) {
      return nullptr;
    } else if (al_has(ref_m, xa_obj_sym_name(s))) {
      const auto s1 = xa_append_fast(
        al_list(
          al_nth(int64_t{0}, s),
          al_nth(int64_t{1}, s),
          new_off,
          orig_sz,
          al_nth(int64_t{4}, s)
        ),
        xa_obj_bss_drop(s, int64_t{5})
      );
      return xa_obj_compact_bss_syms(
        al_tail(sorted),
        bss_sz,
        ref_m,
        next_off,
        al_fx_add(new_off, span),
        al_cons(s1, acc)
      );
    } else {
      return xa_obj_compact_bss_syms(al_tail(sorted), bss_sz, ref_m, next_off, new_off, acc);
    }
  }
}

/// Prune unreferenced standalone runtime `.bss` buffers from a `--lib` ObjBundle before ELF64, Mach-O, or PE/COFF
/// emission (other objects keep the full runtime `.bss`). Fails closed (returning `bundle` unchanged) if `xa_bss_base`
/// is referenced, any global lies in `.bss`, or any non-runtime `.bss` layout is present.
[[nodiscard]] AlVal xa_obj_prune_bss_bundle(auto bundle) {
  const auto bss_sz = xa_obj_b_bss(bundle);
  const auto trelocs = xa_obj_b_trelocs(bundle);
  const auto drelocs = xa_obj_b_drelocs(bundle);
  const auto local_defs = xa_obj_b_locals(bundle);
  const auto global_defs = xa_obj_b_globals(bundle);
  if ((!al_truthy(xa_obj_b_lib_p(bundle))) ||
    (!al_is_int(bss_sz)) ||
    (bss_sz <= int64_t{0}) ||
    al_truthy(xa_obj_has_bss_global_p(global_defs))) {
    return bundle;
  } else {
    const auto ref_m = xa_obj_bss_dreloc_refs(drelocs, xa_obj_bss_treloc_refs(trelocs, AlMap{}));
    if (al_has(ref_m, "xa_bss_base")) {
      return bundle;
    } else {
      const auto sp = xa_obj_split_bss_locals(local_defs, nullptr, nullptr, nullptr);
      if (al_is_null(sp) || al_is_null(al_nth(int64_t{2}, sp))) {
        return bundle;
      } else {
        const auto res = xa_obj_compact_bss_syms(
          xa_obj_bss_sort(al_nth(int64_t{2}, sp), nullptr),
          bss_sz,
          ref_m,
          int64_t{0},
          int64_t{0},
          nullptr
        );
        if (al_is_null(res) || (al_head(res) == bss_sz)) {
          return bundle;
        } else {
          const auto base_sym = al_nth(int64_t{1}, sp);
          const auto bss_defs = al_if(al_is_null(base_sym), [&]() { return al_tail(res); }, [&]() { return al_cons(base_sym, al_tail(res)); });
          const auto new_locals = xa_append_fast(al_nth(int64_t{0}, sp), bss_defs);
          const auto tail = xa_obj_bss_drop(bundle, int64_t{15});
          return xa_append_fast(
            xa_obj_mk_bundle(
              xa_obj_b_arch(bundle),
              xa_obj_b_os(bundle),
              xa_obj_b_fmt(bundle),
              xa_obj_b_lib_p(bundle),
              xa_obj_b_lib_pfx(bundle),
              xa_obj_b_minos(bundle),
              xa_obj_b_sdk(bundle),
              xa_obj_b_text(bundle),
              xa_obj_b_data(bundle),
              al_head(res),
              trelocs,
              drelocs,
              new_locals,
              global_defs,
              xa_obj_b_exts(bundle)
            ),
            tail
          );
        }
      }
    }
  }
}

/// Build `.shstrtab` bytes and section-name offset table for executable section `text-sec-name` (default `".text"`).
// local
[[nodiscard]] AlVal xa_obj_elf_build_shstr(auto text_sec_name, auto leaf_p) {
  const auto rt_name = al_cat(".rela", text_sec_name);
  const auto o_text = int64_t{1};
  const auto o_data = al_fx_add(o_text, al_fx_add(al_len(text_sec_name), int64_t{1}));
  const auto o_bss = al_fx_add(o_data, int64_t{6});
  const auto o_rt = al_fx_add(o_bss, int64_t{5});
  const auto o_rd = al_fx_add(o_rt, al_fx_add(al_len(rt_name), int64_t{1}));
  const auto o_sym = al_fx_add(o_rd, int64_t{11});
  const auto o_str = al_fx_add(o_sym, int64_t{8});
  const auto o_shstr = al_fx_add(o_str, int64_t{8});
  const auto o_gnu = al_fx_add(o_shstr, int64_t{10});
  const auto shstr_rev = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_cstr(text_sec_name, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_cstr(".data", _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_cstr(".bss", _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_cstr(rt_name, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_cstr(".rela.data", _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_elf_push_cstr(".symtab", _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_elf_push_cstr(".strtab", _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_elf_push_cstr(".shstrtab", _x_th_8);
    return xa_obj_elf_push_cstr(".note.GNU-stack", _x_th_9);
  }();
  const auto o_leaf = al_fx_add(o_gnu, int64_t{16});
  const auto shstr_str = xa_obj_elf_blist_str_loop(
    al_reverse(al_if(al_truthy(leaf_p), [&]() { return xa_obj_elf_push_cstr(".note.alien.leaf", shstr_rev); }, [&]() { return shstr_rev; })),
    nullptr,
    int64_t{0},
    nullptr
  );
  return al_list(
    shstr_str,
    o_text,
    o_data,
    o_bss,
    o_rt,
    o_rd,
    o_sym,
    o_str,
    o_shstr,
    o_gnu,
    o_leaf
  );
}

/// Extract optional tail metadata slot `(text-sec-name text-align explicit-sizes-map)` from `bundle`, defaulting to `(".text" 32 nil)`.
// local
[[nodiscard]] AlVal xa_obj_elf_tail_meta(auto bundle) {
  const auto tail = xa_obj_bss_drop(bundle, int64_t{15});
  const auto m = al_if((al_is_pair(tail) && al_is_pair(al_head(tail))), [&]() { return al_head(tail); }, [&]() { return nullptr; });
  const auto sec = [&]() -> AlVal {
    if (al_is_pair(m) &&
      al_is_str(al_nth(int64_t{0}, m)) &&
      (al_len(al_nth(int64_t{0}, m)) > int64_t{0})) {
      return al_nth(int64_t{0}, m);
    } else {
      return ".text";
    }
  }();
  const auto al = [&]() -> AlVal {
    if (al_is_pair(m) &&
      al_is_pair(al_tail(m)) &&
      al_is_int(al_nth(int64_t{1}, m)) &&
      (al_nth(int64_t{1}, m) > int64_t{0})) {
      return al_nth(int64_t{1}, m);
    } else {
      return int64_t{32};
    }
  }();
  const auto szm = al_if((al_is_pair(m) && al_is_pair(al_tail(m)) && al_is_pair(al_tail(al_tail(m)))), [&]() { return al_nth(int64_t{2}, m); }, [&]() { return nullptr; });
  return al_list(sec, al, szm);
}

/// Map ELF64 section index (1, 2, 3) back to its logical section name for mismatch diagnostics.
// local
[[nodiscard]] AlVal xa_obj_elf_shndx_name(auto shndx) {
  if (shndx == int64_t{1}) {
    return "text";
  } else if (shndx == int64_t{2}) {
    return "data";
  } else {
    return "bss";
  }
}

/// Single-pass local symbol indexer: validates bounds, stores `name -> (shndx . off)` in `m`, and collects code-entry func offsets.
// local
[[nodiscard]] AlVal xa_obj_elf_index_locals_fast(auto defs, auto text_sz, auto data_sz, auto bss_sz, auto m, auto foffs) {
  if (al_is_null(defs)) {
    return al_cons(m, foffs);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_head(d);
    const auto r1 = al_tail(d);
    const auto sec = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto off = al_head(r2);
    const auto r3 = al_tail(r2);
    const auto sz = al_head(r3);
    const auto kind = al_head(al_tail(r3));
    const auto shndx = xa_obj_elf_sec_shndx(sec);
    const auto lim = [&]() -> AlVal {
      if (shndx == int64_t{1}) {
        return text_sz;
      } else if (shndx == int64_t{2}) {
        return data_sz;
      } else {
        return bss_sz;
      }
    }();
    if (al_is_null(xa_obj_sym_name_valid_p(nm))) {
      throw std::runtime_error(al_str("xa-obj-elf-emit: local symbol name must be non-empty and contain no NUL bytes"));
    } else if ((off < int64_t{0}) || (off > lim) || (sz < int64_t{0}) || ((off + sz) > lim)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: local symbol out of section bounds: ", nm)));
    } else {
      const auto foffs1 = [&]() -> AlVal {
        if ((shndx == int64_t{1}) &&
          (xa_obj_elf_sym_type(kind) == int64_t{2}) &&
          (!((al_len(nm) >= int64_t{1}) && (al_at_c<0>(nm) == int64_t{46})))) {
          return al_cons(off, foffs);
        } else {
          return foffs;
        }
      }();
      return xa_obj_elf_index_locals_fast(
        al_tail(defs),
        text_sz,
        data_sz,
        bss_sz,
        al_put(m, nm, al_cons(shndx, off)),
        foffs1
      );
    }
  }
}

/// Single-pass global symbol validator: checks duplicates/bounds and collects code-entry func offsets into `foffs`.
// local
[[nodiscard]] AlVal xa_obj_elf_check_globals_fast(auto defs, auto text_sz, auto data_sz, auto bss_sz, auto seen, auto foffs) {
  if (al_is_null(defs)) {
    return al_cons(seen, foffs);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_head(d);
    const auto r1 = al_tail(d);
    const auto sec = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto off = al_head(r2);
    const auto r3 = al_tail(r2);
    const auto sz = al_head(r3);
    const auto kind = al_head(al_tail(r3));
    const auto shndx = xa_obj_elf_sec_shndx(sec);
    const auto lim = [&]() -> AlVal {
      if (shndx == int64_t{1}) {
        return text_sz;
      } else if (shndx == int64_t{2}) {
        return data_sz;
      } else {
        return bss_sz;
      }
    }();
    if (al_is_null(xa_obj_sym_name_valid_p(nm))) {
      throw std::runtime_error(al_str("xa-obj-elf-emit: global symbol name must be non-empty and contain no NUL bytes"));
    } else if (al_has(seen, nm)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: duplicate global symbol: ", nm)));
    } else if ((off < int64_t{0}) || (off > lim) || (sz < int64_t{0}) || ((off + sz) > lim)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: global symbol out of section bounds: ", nm)));
    } else {
      const auto foffs1 = [&]() -> AlVal {
        if ((shndx == int64_t{1}) &&
          (xa_obj_elf_sym_type(kind) == int64_t{2}) &&
          (!((al_len(nm) >= int64_t{1}) && (al_at_c<0>(nm) == int64_t{46})))) {
          return al_cons(off, foffs);
        } else {
          return foffs;
        }
      }();
      return xa_obj_elf_check_globals_fast(
        al_tail(defs),
        text_sz,
        data_sz,
        bss_sz,
        al_put(seen, nm, true),
        foffs1
      );
    }
  }
}

/// Fused single-pass defined-symbol emitter: optionally filters locals, sizes zero-size entry funcs (honoring explicit-sz-m),
/// interns names into `.strtab`, and packs 24-byte `Elf64_Sym` chunks without intermediate list or state-tuple allocations.
// local
[[nodiscard]] AlVal xa_obj_elf_emit_syms_fast(auto defs, auto bind, auto gseen, auto nxt, auto explicit_sz_m, auto filter_p, auto om, auto str_off, auto sblk, auto sn, auto sdone, auto yblk, auto yn, auto ydone, auto cnt, auto nul) {
  if (al_is_null(defs)) {
    return al_list(cnt, om, str_off, sblk, sn, sdone, yblk, yn, ydone);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_head(d);
    if (al_truthy(filter_p) && (al_has(gseen, nm) || al_truthy(xa_obj_elf_private_lbl_p(nm)))) {
      return xa_obj_elf_emit_syms_fast(
        al_tail(defs),
        bind,
        gseen,
        nxt,
        explicit_sz_m,
        filter_p,
        om,
        str_off,
        sblk,
        sn,
        sdone,
        yblk,
        yn,
        ydone,
        cnt,
        nul
      );
    } else {
      const auto r1 = al_tail(d);
      const auto shndx = xa_obj_elf_sec_shndx(al_head(r1));
      const auto r2 = al_tail(r1);
      const auto off = al_head(r2);
      const auto r3 = al_tail(r2);
      const auto sz0 = al_head(r3);
      const auto r4 = al_tail(r3);
      const auto stt = xa_obj_elf_sym_type(al_head(r4));
      const auto dnm = al_if(((bind == int64_t{0}) && al_is_pair(al_tail(r4))), [&]() { return al_head(al_tail(r4)); }, [&]() { return nm; });
      const auto ex = al_if(((!al_is_null(explicit_sz_m)) && al_has(explicit_sz_m, nm)), [&]() { return al_get(explicit_sz_m, nm); }, [&]() { return nullptr; });
      const auto nx = [&]() -> AlVal {
        if (al_is_null(ex) &&
          al_equal(sz0, int64_t{0}) &&
          (stt == int64_t{2}) &&
          (shndx == int64_t{1}) &&
          al_is_str(nm) &&
          (!((al_len(nm) >= int64_t{1}) && (al_at_c<0>(nm) == int64_t{46})))) {
          return al_get(nxt, off);
        } else {
          return nullptr;
        }
      }();
      const auto sz = [&]() -> AlVal {
        if (al_is_int(ex)) {
          return ex;
        } else if (al_is_int(nx) && (nx > off)) {
          return (nx - off);
        } else {
          return sz0;
        }
      }();
      const auto hit = al_get(om, dnm);
      const auto st_name = al_if(al_is_null(hit), [&]() { return str_off; }, [&]() { return hit; });
      const auto om1 = al_if(al_is_null(hit), [&]() { return al_put(om, dnm, str_off); }, [&]() { return om; });
      const auto str_off1 = al_if(al_is_null(hit), [&]() { return al_fx_add(str_off, al_fx_add(al_len(dnm), int64_t{1})); }, [&]() { return str_off; });
      const auto sflush = (al_is_null(hit) && (sn >= int64_t{1024}));
      const auto sdone1 = al_if(al_truthy(sflush), [&]() { return xa_obj_elf_close_blk(sblk, sdone); }, [&]() { return sdone; });
      const auto sblk0 = al_if(al_truthy(sflush), [&]() { return nullptr; }, [&]() { return sblk; });
      const auto sblk1 = al_if(al_is_null(hit), [&]() { return al_cons(nul, al_cons(dnm, sblk0)); }, [&]() { return sblk; });
      const auto sn1 = al_if(al_is_null(hit), [&]() { return al_fx_add(al_if(al_truthy(sflush), [&]() { return int64_t{0}; }, [&]() { return sn; }), int64_t{2}); }, [&]() { return sn; });
      const auto yflush = (yn >= int64_t{512});
      const auto ydone1 = al_if(al_truthy(yflush), [&]() { return xa_obj_elf_close_blk(yblk, ydone); }, [&]() { return ydone; });
      const auto yblk0 = al_if(al_truthy(yflush), [&]() { return nullptr; }, [&]() { return yblk; });
      const auto w1 = ((al_shl(bind, int64_t{4}) | stt) | al_shl(shndx, int64_t{16}));
      const auto yblk1 = al_cons(al_bytes_u64(sz), al_cons(al_bytes_u64(off), al_cons(al_bytes_u32(w1), al_cons(al_bytes_u32(st_name), yblk0))));
      return xa_obj_elf_emit_syms_fast(
        al_tail(defs),
        bind,
        gseen,
        nxt,
        explicit_sz_m,
        filter_p,
        om1,
        str_off1,
        sblk1,
        sn1,
        sdone1,
        yblk1,
        al_fx_add(al_if(al_truthy(yflush), [&]() { return int64_t{0}; }, [&]() { return yn; }), int64_t{1}),
        ydone1,
        al_fx_add(cnt, int64_t{1}),
        nul
      );
    }
  }
}

/// Fused single-pass external undefined symbol emitter: indexes `ext-idx-m`, interns names, and packs `Elf64_Sym` chunks.
// local
[[nodiscard]] AlVal xa_obj_elf_emit_exts_fast(auto exts, auto idx, auto ext_idx_m, auto om, auto str_off, auto sblk, auto sn, auto sdone, auto yblk, auto yn, auto ydone, auto nul) {
  if (al_is_null(exts)) {
    return al_list(
      ext_idx_m,
      xa_obj_elf_join_done(xa_obj_elf_close_blk(yblk, ydone)),
      xa_obj_elf_join_done(xa_obj_elf_close_blk(sblk, sdone)),
      str_off
    );
  } else {
    const auto nm = al_head(exts);
    const auto hit = al_get(om, nm);
    const auto st_name = al_if(al_is_null(hit), [&]() { return str_off; }, [&]() { return hit; });
    const auto om1 = al_if(al_is_null(hit), [&]() { return al_put(om, nm, str_off); }, [&]() { return om; });
    const auto str_off1 = al_if(al_is_null(hit), [&]() { return al_fx_add(str_off, al_fx_add(al_len(nm), int64_t{1})); }, [&]() { return str_off; });
    const auto sflush = (al_is_null(hit) && (sn >= int64_t{1024}));
    const auto sdone1 = al_if(al_truthy(sflush), [&]() { return xa_obj_elf_close_blk(sblk, sdone); }, [&]() { return sdone; });
    const auto sblk0 = al_if(al_truthy(sflush), [&]() { return nullptr; }, [&]() { return sblk; });
    const auto sblk1 = al_if(al_is_null(hit), [&]() { return al_cons(nul, al_cons(nm, sblk0)); }, [&]() { return sblk; });
    const auto sn1 = al_if(al_is_null(hit), [&]() { return al_fx_add(al_if(al_truthy(sflush), [&]() { return int64_t{0}; }, [&]() { return sn; }), int64_t{2}); }, [&]() { return sn; });
    const auto yflush = (yn >= int64_t{512});
    const auto ydone1 = al_if(al_truthy(yflush), [&]() { return xa_obj_elf_close_blk(yblk, ydone); }, [&]() { return ydone; });
    const auto yblk0 = al_if(al_truthy(yflush), [&]() { return nullptr; }, [&]() { return yblk; });
    const auto z8 = al_bytes_u64(int64_t{0});
    const auto yblk1 = al_cons(z8, al_cons(z8, al_cons(al_bytes_u32(int64_t{16}), al_cons(al_bytes_u32(st_name), yblk0))));
    return xa_obj_elf_emit_exts_fast(
      al_tail(exts),
      al_fx_add(idx, int64_t{1}),
      al_put(ext_idx_m, nm, idx),
      om1,
      str_off1,
      sblk1,
      sn1,
      sdone1,
      yblk1,
      al_fx_add(al_if(al_truthy(yflush), [&]() { return int64_t{0}; }, [&]() { return yn; }), int64_t{1}),
      ydone1,
      nul
    );
  }
}

/// Resolve an internal relocation against the compact `name -> (shndx . off)` map with exact section validation.
// local
[[nodiscard]] AlVal xa_obj_elf_resolve_local_fast(auto skind, auto sname, auto local_m) {
  const auto lr = al_get(local_m, sname);
  if (al_is_null(lr)) {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unresolved internal reloc symbol: ", sname)));
  } else {
    const auto want = xa_obj_elf_sec_shndx(skind);
    if (!(al_head(lr) == want)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: section mismatch for symbol ", al_cat(sname, al_cat(": expected ", al_cat(al_str(skind), al_cat(", got ", xa_obj_elf_shndx_name(al_head(lr)))))))));
    } else {
      return lr;
    }
  }
}

/// Fused zero-tuple x86-64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
// local
[[nodiscard]] AlVal xa_obj_elf_emit_x64_trelocs_fast(auto trelocs, auto text_sz, auto local_m, auto ext_idx_m, auto blk, auto nblk, auto done) {
  if (al_is_null(trelocs)) {
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done));
  } else {
    const auto r = al_head(trelocs);
    const auto off = al_head(r);
    const auto r1 = al_tail(r);
    const auto kind = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto skind = al_head(r2);
    const auto r3 = al_tail(r2);
    const auto sname = al_head(r3);
    const auto r4 = al_tail(r3);
    const auto addend = al_head(r4);
    const auto nextoff = al_head(al_tail(r4));
    const auto delta = al_if((nextoff > off), [&]() { return al_fx_sub(nextoff, off); }, [&]() { return int64_t{4}; });
    if ((off < int64_t{0}) || ((off + int64_t{4}) > text_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: ", al_str(off))));
    } else {
      const auto rtype = [&]() -> AlVal {
        if (al_eq(kind, al_sym("x64-plt32")) || al_equal(kind, "x64-plt32")) {
          return int64_t{4};
        } else if (al_eq(kind, al_sym("x64-pc32")) || al_equal(kind, "x64-pc32")) {
          return int64_t{2};
        } else {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unsupported x86-64 text reloc kind: ", al_str(kind))));
        }
      }();
      const auto is_ext = (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext"));
      const auto lr = al_if(al_truthy(is_ext), [&]() { return nullptr; }, [&]() { return xa_obj_elf_resolve_local_fast(skind, sname, local_m); });
      const auto sidx = al_if(al_truthy(is_ext), [&]() { return xa_obj_elf_resolve_ext(sname, ext_idx_m); }, [&]() { return al_head(lr); });
      const auto ra = al_if(al_truthy(is_ext), [&]() { return (addend - delta); }, [&]() { return ((al_tail(lr) + addend) - delta); });
      [[maybe_unused]] const auto _chk = xa_obj_elf_chk_pic_addend(ra, sname);
      const auto flush = (nblk >= int64_t{512});
      const auto done1 = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk, done); }, [&]() { return done; });
      const auto blk0 = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk; });
      const auto blk1 = al_cons(al_bytes_u64(ra), al_cons(al_bytes_u32(sidx), al_cons(al_bytes_u32(rtype), al_cons(al_bytes_u64(off), blk0))));
      return xa_obj_elf_emit_x64_trelocs_fast(
        al_tail(trelocs),
        text_sz,
        local_m,
        ext_idx_m,
        blk1,
        al_fx_add(al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return nblk; }), int64_t{1}),
        done1
      );
    }
  }
}

/// Map an AArch64 relocation kind to `(rtype . allow-ext-p)`, failing closed on unsupported kinds.
// local
[[nodiscard]] AlVal xa_obj_elf_a64_kind_info(auto kind) {
  if (al_eq(kind, al_sym("a64-call26")) || al_equal(kind, "a64-call26")) {
    return al_cons(int64_t{283}, true);
  } else if (al_eq(kind, al_sym("a64-jump26")) || al_equal(kind, "a64-jump26")) {
    return al_cons(int64_t{282}, true);
  } else if (al_eq(kind, al_sym("a64-adrp")) || al_equal(kind, "a64-adrp")) {
    return al_cons(int64_t{275}, nullptr);
  } else if (al_eq(kind, al_sym("a64-add-lo12")) || al_equal(kind, "a64-add-lo12")) {
    return al_cons(int64_t{277}, nullptr);
  } else if (al_eq(kind, al_sym("a64-ldst64-lo12")) || al_equal(kind, "a64-ldst64-lo12")) {
    return al_cons(int64_t{286}, nullptr);
  } else if (al_eq(kind, al_sym("a64-ldst32-lo12")) || al_equal(kind, "a64-ldst32-lo12")) {
    return al_cons(int64_t{285}, nullptr);
  } else if (al_eq(kind, al_sym("a64-ldst16-lo12")) || al_equal(kind, "a64-ldst16-lo12")) {
    return al_cons(int64_t{284}, nullptr);
  } else if (al_eq(kind, al_sym("a64-ldst8-lo12")) || al_equal(kind, "a64-ldst8-lo12")) {
    return al_cons(int64_t{278}, nullptr);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unsupported AArch64 text reloc kind: ", al_str(kind))));
  }
}

/// Fused zero-tuple AArch64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
// local
[[nodiscard]] AlVal xa_obj_elf_emit_a64_trelocs_fast(auto trelocs, auto text_sz, auto local_m, auto ext_idx_m, auto blk, auto nblk, auto done) {
  if (al_is_null(trelocs)) {
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done));
  } else {
    const auto r = al_head(trelocs);
    const auto off = al_head(r);
    const auto r1 = al_tail(r);
    const auto kind = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto skind = al_head(r2);
    const auto r3 = al_tail(r2);
    const auto sname = al_head(r3);
    const auto addend = al_head(al_tail(r3));
    if ((off < int64_t{0}) ||
      ((off + int64_t{4}) > text_sz) ||
      (!((off & int64_t{3}) == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: ", al_str(off))));
    } else {
      const auto ki = xa_obj_elf_a64_kind_info(kind);
      const auto rtype = al_head(ki);
      const auto is_ext = al_and(
        al_tail(ki),
        [&]() -> AlVal {
          return (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext"));
        }
      );
      const auto lr = al_if(al_truthy(is_ext), [&]() { return nullptr; }, [&]() { return xa_obj_elf_resolve_local_fast(skind, sname, local_m); });
      const auto sidx = al_if(al_truthy(is_ext), [&]() { return xa_obj_elf_resolve_ext(sname, ext_idx_m); }, [&]() { return al_head(lr); });
      const auto ra = al_if(al_truthy(is_ext), [&]() { return addend; }, [&]() { return (al_tail(lr) + addend); });
      [[maybe_unused]] const auto _align = [&]() -> AlVal {
        if ((rtype == int64_t{286}) && (!((ra & int64_t{7}) == int64_t{0}))) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: ", sname)));
        } else if ((rtype == int64_t{285}) && (!((ra & int64_t{3}) == int64_t{0}))) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: ", sname)));
        } else if ((rtype == int64_t{284}) && (!((ra & int64_t{1}) == int64_t{0}))) {
          throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: ", sname)));
        } else {
          return nullptr;
        }
      }();
      [[maybe_unused]] const auto _chk = xa_obj_elf_chk_pic_addend(ra, sname);
      const auto flush = (nblk >= int64_t{512});
      const auto done1 = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk, done); }, [&]() { return done; });
      const auto blk0 = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk; });
      const auto blk1 = al_cons(al_bytes_u64(ra), al_cons(al_bytes_u32(sidx), al_cons(al_bytes_u32(rtype), al_cons(al_bytes_u64(off), blk0))));
      return xa_obj_elf_emit_a64_trelocs_fast(
        al_tail(trelocs),
        text_sz,
        local_m,
        ext_idx_m,
        blk1,
        al_fx_add(al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return nblk; }), int64_t{1}),
        done1
      );
    }
  }
}

/// Fused zero-tuple `.rela.data` emitter writing directly to bounded 512-entry blocks.
// local
[[nodiscard]] AlVal xa_obj_elf_emit_drelocs_fast(auto drelocs, auto rtype_s, auto data_sz, auto local_m, auto ext_idx_m, auto blk, auto nblk, auto done) {
  if (al_is_null(drelocs)) {
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done));
  } else {
    const auto r = al_head(drelocs);
    const auto off = al_head(r);
    const auto r1 = al_tail(r);
    const auto skind = al_head(r1);
    const auto r2 = al_tail(r1);
    const auto sname = al_head(r2);
    const auto addend = al_head(al_tail(r2));
    if ((off < int64_t{0}) || ((off + int64_t{8}) > data_sz)) {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: data reloc offset out of bounds: ", al_str(off))));
    } else {
      const auto is_ext = (al_eq(skind, al_sym("ext")) || al_equal(skind, "ext"));
      const auto lr = al_if(al_truthy(is_ext), [&]() { return nullptr; }, [&]() { return xa_obj_elf_resolve_local_fast(skind, sname, local_m); });
      const auto sidx = al_if(al_truthy(is_ext), [&]() { return xa_obj_elf_resolve_ext(sname, ext_idx_m); }, [&]() { return al_head(lr); });
      const auto ra = al_if(al_truthy(is_ext), [&]() { return addend; }, [&]() { return (al_tail(lr) + addend); });
      const auto flush = (nblk >= int64_t{512});
      const auto done1 = al_if(al_truthy(flush), [&]() { return xa_obj_elf_close_blk(blk, done); }, [&]() { return done; });
      const auto blk0 = al_if(al_truthy(flush), [&]() { return nullptr; }, [&]() { return blk; });
      const auto blk1 = al_cons(xa_obj_elf_u64_str(ra), al_cons(al_bytes_u32(sidx), al_cons(rtype_s, al_cons(al_bytes_u64(off), blk0))));
      return xa_obj_elf_emit_drelocs_fast(
        al_tail(drelocs),
        rtype_s,
        data_sz,
        local_m,
        ext_idx_m,
        blk1,
        al_fx_add(al_if(al_truthy(flush), [&]() { return int64_t{0}; }, [&]() { return nblk; }), int64_t{1}),
        done1
      );
    }
  }
}

/// Emit a standard ELF64 relocatable object (ET_REL) as one flat byte string from an ObjBundle (x86-64 or AArch64).
/// Sections, relocations, symbols, and strings stream into bounded string blocks to avoid per-byte cons OOM on large objects.
[[nodiscard]] AlVal xa_obj_elf_emit(auto bundle0) {
  const auto bundle = xa_obj_prune_bss_bundle(bundle0);
  const auto tmeta = xa_obj_elf_tail_meta(bundle);
  const auto text_sec_name = al_nth(int64_t{0}, tmeta);
  const auto text_align = al_nth(int64_t{1}, tmeta);
  const auto explicit_sz_m = al_nth(int64_t{2}, tmeta);
  const auto arch = xa_obj_b_arch(bundle);
  const auto text_p = xa_obj_b_text(bundle);
  const auto data_p = xa_obj_b_data(bundle);
  const auto bss_sz = xa_obj_b_bss(bundle);
  const auto trelocs = xa_obj_b_trelocs(bundle);
  const auto drelocs = xa_obj_b_drelocs(bundle);
  const auto local_defs = xa_obj_b_locals(bundle);
  const auto global_defs = xa_obj_b_globals(bundle);
  const auto raw_exts = xa_obj_b_exts(bundle);
  const auto is_x64 = al_equal(arch, "x86-64");
  const auto is_a64 = al_equal(arch, "aarch64");
  const auto e_machine = [&]() -> AlVal {
    if (al_truthy(is_x64)) {
      return int64_t{62};
    } else if (al_truthy(is_a64)) {
      return int64_t{183};
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: unsupported arch ", al_str(arch))));
    }
  }();
  const auto text_str = xa_obj_elf_payload_str(text_p);
  const auto data_str = xa_obj_elf_payload_str(data_p);
  const auto text_sz = al_len(text_str);
  const auto data_sz = al_len(data_str);
  (void)([&]() -> AlVal {
    if ((bss_sz < int64_t{0}) ||
      (text_sz > int64_t{2147483647}) ||
      (data_sz > int64_t{2147483647}) ||
      (bss_sz > int64_t{2147483647})) {
      throw std::runtime_error(al_str("xa-obj-elf-emit: section size exceeds small-PIC 2 GiB limit"));
    } else {
      return true;
    }
  }());
  const auto ext_syms = xa_obj_elf_sort_unique_strs(raw_exts, nullptr);
  const auto gpair = xa_obj_elf_check_globals_fast(global_defs, text_sz, data_sz, bss_sz, AlMap{}, nullptr);
  const auto gseen = al_head(gpair);
  const auto lpair = xa_obj_elf_index_locals_fast(
    local_defs,
    text_sz,
    data_sz,
    bss_sz,
    AlMap{},
    al_tail(gpair)
  );
  const auto local_m = al_head(lpair);
  (void)(xa_obj_elf_check_exts(ext_syms, gseen));
  const auto nxt = xa_obj_elf_next_map(xa_obj_elf_sort_ints(al_tail(lpair)), text_sz, AlMap{});
  const auto nul = al_bytes_byte(int64_t{0});
  const auto z8 = al_bytes_u64(int64_t{0});
  const auto z4 = al_bytes_u32(int64_t{0});
  const auto sym0_blk = al_list(
    z8,
    z8,
    al_bytes_u32(int64_t{196611}),
    z4,
    z8,
    z8,
    al_bytes_u32(int64_t{131075}),
    z4,
    z8,
    z8,
    al_bytes_u32(int64_t{65539}),
    z4,
    z8,
    z8,
    z4,
    z4
  );
  const auto loc_r = xa_obj_elf_emit_syms_fast(
    local_defs,
    int64_t{0},
    gseen,
    nxt,
    explicit_sz_m,
    true,
    AlMap{},
    int64_t{1},
    al_list(nul),
    int64_t{1},
    nullptr,
    sym0_blk,
    int64_t{4},
    nullptr,
    int64_t{0},
    nul
  );
  const auto first_global = al_fx_add(int64_t{4}, al_head(loc_r));
  const auto glob_r = xa_obj_elf_emit_syms_fast(
    global_defs,
    int64_t{1},
    gseen,
    nxt,
    explicit_sz_m,
    nullptr,
    al_nth(int64_t{1}, loc_r),
    al_nth(int64_t{2}, loc_r),
    al_nth(int64_t{3}, loc_r),
    al_nth(int64_t{4}, loc_r),
    al_nth(int64_t{5}, loc_r),
    al_nth(int64_t{6}, loc_r),
    al_nth(int64_t{7}, loc_r),
    al_nth(int64_t{8}, loc_r),
    int64_t{0},
    nul
  );
  const auto ext_start = al_fx_add(first_global, al_head(glob_r));
  const auto ext_r = xa_obj_elf_emit_exts_fast(
    ext_syms,
    ext_start,
    AlMap{},
    al_nth(int64_t{1}, glob_r),
    al_nth(int64_t{2}, glob_r),
    al_nth(int64_t{3}, glob_r),
    al_nth(int64_t{4}, glob_r),
    al_nth(int64_t{5}, glob_r),
    al_nth(int64_t{6}, glob_r),
    al_nth(int64_t{7}, glob_r),
    al_nth(int64_t{8}, glob_r),
    nul
  );
  const auto ext_idx_m = al_head(ext_r);
  const auto sym_str = al_head(al_tail(ext_r));
  const auto str_str = al_head(al_tail(al_tail(ext_r)));
  const auto str_sz = al_head(al_tail(al_tail(al_tail(ext_r))));
  const auto sym_sz = al_len(sym_str);
  const auto rt_str = [&]() -> AlVal {
    if (al_truthy(is_x64)) {
      return xa_obj_elf_emit_x64_trelocs_fast(
        trelocs,
        text_sz,
        local_m,
        ext_idx_m,
        nullptr,
        int64_t{0},
        nullptr
      );
    } else {
      return xa_obj_elf_emit_a64_trelocs_fast(
        trelocs,
        text_sz,
        local_m,
        ext_idx_m,
        nullptr,
        int64_t{0},
        nullptr
      );
    }
  }();
  const auto rd_str = xa_obj_elf_emit_drelocs_fast(
    drelocs,
    al_bytes_u32((al_truthy(is_x64) ? int64_t{1} : int64_t{257})),
    data_sz,
    local_m,
    ext_idx_m,
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto rt_sz = al_len(rt_str);
  const auto rd_sz = al_len(rd_str);
  const auto leaf_note = [&]() -> AlVal {
    const auto m = xa_obj_b_leaf_meta(bundle);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      return xa_obj_leaf_elf_note(m);
    }
  }();
  const auto shs = xa_obj_elf_build_shstr(text_sec_name, (!al_is_null(leaf_note)));
  const auto shstr_str = al_nth(int64_t{0}, shs);
  const auto shstr_sz = al_len(shstr_str);
  [[maybe_unused]] const auto _uchk = [&]() -> AlVal {
    if ((first_global > int64_t{4294967295LL}) ||
      (ext_start > int64_t{4294967295LL}) ||
      (str_sz > int64_t{4294967295LL})) {
      throw std::runtime_error(al_str("xa-obj-elf-emit: symbol/string table exceeds 32-bit ELF limit"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _achk = [&]() -> AlVal {
    if (al_is_int(text_align) &&
      (text_align > int64_t{0}) &&
      ((text_align & al_fx_sub(text_align, int64_t{1})) == int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-elf-emit: text section alignment must be a positive power of two: ", al_str(text_align))));
    }
  }();
  const auto text_off = xa_obj_elf_align(int64_t{64}, text_align);
  const auto pad_ehdr = al_fx_sub(text_off, int64_t{64});
  const auto data_off = xa_obj_elf_align(al_fx_add(text_off, text_sz), int64_t{16});
  const auto pad_text = al_fx_sub(data_off, al_fx_add(text_off, text_sz));
  const auto after_data = al_fx_add(data_off, data_sz);
  const auto bss_off = xa_obj_elf_align(after_data, int64_t{16});
  const auto rt_off = xa_obj_elf_align(after_data, int64_t{8});
  const auto pad_rt = al_fx_sub(rt_off, after_data);
  const auto rd_off = al_fx_add(rt_off, rt_sz);
  const auto sym_off = al_fx_add(rd_off, rd_sz);
  const auto str_off = al_fx_add(sym_off, sym_sz);
  const auto shstr_off = al_fx_add(str_off, str_sz);
  const auto gnustack_off = al_fx_add(shstr_off, shstr_sz);
  const auto leaf_off = xa_obj_elf_align(gnustack_off, int64_t{4});
  const auto leaf_end = al_if(al_is_null(leaf_note), [&]() { return gnustack_off; }, [&]() { return al_fx_add(leaf_off, al_len(leaf_note)); });
  const auto shdr_off = xa_obj_elf_align(leaf_end, int64_t{8});
  const auto pad_shdr = al_fx_sub(shdr_off, leaf_end);
  const auto ehdr_str = xa_obj_elf_blist_str_loop(
    al_reverse(xa_obj_elf_push_ehdr(
      e_machine,
      shdr_off,
      (al_is_null(leaf_note) ? int64_t{10} : int64_t{11}),
      int64_t{8},
      nullptr
    )),
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto shdr_rev = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_elf_push_shdr(
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_obj_elf_push_shdr(
      al_nth(int64_t{1}, shs),
      int64_t{1},
      int64_t{6},
      int64_t{0},
      text_off,
      text_sz,
      int64_t{0},
      int64_t{0},
      text_align,
      int64_t{0},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_obj_elf_push_shdr(
      al_nth(int64_t{2}, shs),
      int64_t{1},
      int64_t{3},
      int64_t{0},
      data_off,
      data_sz,
      int64_t{0},
      int64_t{0},
      int64_t{16},
      int64_t{0},
      _x_th_3
    );
    [[maybe_unused]] const auto _x_th_5 = xa_obj_elf_push_shdr(
      al_nth(int64_t{3}, shs),
      int64_t{8},
      int64_t{3},
      int64_t{0},
      bss_off,
      bss_sz,
      int64_t{0},
      int64_t{0},
      int64_t{16},
      int64_t{0},
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = xa_obj_elf_push_shdr(
      al_nth(int64_t{4}, shs),
      int64_t{4},
      int64_t{64},
      int64_t{0},
      rt_off,
      rt_sz,
      int64_t{6},
      int64_t{1},
      int64_t{8},
      int64_t{24},
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = xa_obj_elf_push_shdr(
      al_nth(int64_t{5}, shs),
      int64_t{4},
      int64_t{64},
      int64_t{0},
      rd_off,
      rd_sz,
      int64_t{6},
      int64_t{2},
      int64_t{8},
      int64_t{24},
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = xa_obj_elf_push_shdr(
      al_nth(int64_t{6}, shs),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      sym_off,
      sym_sz,
      int64_t{7},
      first_global,
      int64_t{8},
      int64_t{24},
      _x_th_7
    );
    [[maybe_unused]] const auto _x_th_9 = xa_obj_elf_push_shdr(
      al_nth(int64_t{7}, shs),
      int64_t{3},
      int64_t{0},
      int64_t{0},
      str_off,
      str_sz,
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      _x_th_8
    );
    [[maybe_unused]] const auto _x_th_10 = xa_obj_elf_push_shdr(
      al_nth(int64_t{8}, shs),
      int64_t{3},
      int64_t{0},
      int64_t{0},
      shstr_off,
      shstr_sz,
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      _x_th_9
    );
    [[maybe_unused]] const auto _x_th_11 = xa_obj_elf_push_shdr(
      al_nth(int64_t{9}, shs),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      gnustack_off,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      _x_th_10
    );
    return xa_be_leaf_elf_note_shdr(leaf_note, al_nth(int64_t{10}, shs), leaf_off, _x_th_11);
  }();
  const auto shdr_str = xa_obj_elf_blist_str_loop(al_reverse(shdr_rev), nullptr, int64_t{0}, nullptr);
  return al_bytes_concat(al_list(
    ehdr_str,
    xa_obj_elf_zeros_str(pad_ehdr),
    text_str,
    xa_obj_elf_zeros_str(pad_text),
    data_str,
    xa_obj_elf_zeros_str(pad_rt),
    rt_str,
    rd_str,
    sym_str,
    str_str,
    shstr_str,
    al_if(al_is_null(leaf_note), [&]() { return ""; }, [&]() { return xa_obj_elf_zeros_str(al_fx_sub(leaf_off, gnustack_off)); }),
    al_if(al_is_null(leaf_note), [&]() { return ""; }, [&]() { return leaf_note; }),
    xa_obj_elf_zeros_str(pad_shdr),
    shdr_str
  ));
}

/// Convert a list of byte integers (0..255) into a list of 1-byte strings for bytes-concat.
[[nodiscard]] AlVal xa_obj_bytes_to_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_obj_bytes_to_strs(al_tail(xs), al_cons(al_bytes_byte(al_head(xs)), acc));
  }
}

/// Write a raw object binary string (or byte list, streamed in bounded 4 KiB blocks) directly to disk at path.
// effects: !fs-rw
[[nodiscard]] AlVal xa_obj_write_file(auto path, auto byte_list) {
  const auto bin = al_if(al_is_str(byte_list), [&]() { return byte_list; }, [&]() { return xa_obj_elf_blist_str_loop(byte_list, nullptr, int64_t{0}, nullptr); });
  return al_write_file(path, bin);
}

/// Report whether GPR `r` is a SysV callee-saved register allowed in a framed prologue save list (excluding rbp/rsp).
// local
[[nodiscard]] AlVal xa_ffi_cstr_csave_reg_p(auto r) {
  return al_and(
    al_is_int(r),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(
        r,
        sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15})
      );
    }
  );
}

/// Report whether GPR `r` is volatile or saved by the function's own prologue.
// local
[[nodiscard]] AlVal xa_ffi_cstr_reg_ok_p(auto r, auto allowed) {
  return al_and(
    al_is_int(r),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_leaf_reg_ok_p(r),
        [&]() -> AlVal {
          return xa_be_x64_leaf_in_p(r, allowed);
        }
      );
    }
  );
}

/// Parse optional counted/NHR frame prologue right after entry label & stripped stack guard.
/// Returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_parse_pro_push(auto xs, auto slot_off, auto saved, auto pro) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{18}) &&
    al_truthy(xa_ffi_cstr_csave_reg_p(al_nth(int64_t{1}, al_head(xs))))) {
    return xa_ffi_cstr_parse_pro_push(
      al_tail(xs),
      al_fx_sub(slot_off, int64_t{8}),
      al_cons(al_cons(al_nth(int64_t{1}, al_head(xs)), slot_off), saved),
      al_cons(al_head(xs), pro)
    );
  } else if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{20}) &&
    al_is_int(al_nth(int64_t{1}, al_head(xs)))) {
    return xa_ffi_cstr_parse_pro_push(
      al_tail(xs),
      al_fx_sub(slot_off, int64_t{8}),
      saved,
      al_cons(al_head(xs), pro)
    );
  } else {
    return al_list(xs, saved, pro);
  }
}

/// Parse optional `sub rsp, imm` and raw callee-saved saves `mov [rbp + neg], reg` at end of prologue.
// local
[[nodiscard]] AlVal xa_ffi_cstr_parse_pro_raw(auto xs, auto saved, auto pro) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{3}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{5}) &&
    al_is_int(al_nth(int64_t{2}, al_head(xs))) &&
    (al_nth(int64_t{2}, al_head(xs)) < int64_t{0}) &&
    al_truthy(xa_ffi_cstr_csave_reg_p(al_nth(int64_t{3}, al_head(xs))))) {
    return xa_ffi_cstr_parse_pro_raw(
      al_tail(xs),
      al_cons(al_cons(al_nth(int64_t{3}, al_head(xs)), al_nth(int64_t{2}, al_head(xs))), saved),
      al_cons(al_head(xs), pro)
    );
  } else if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{142}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{5}) &&
    al_is_int(al_nth(int64_t{2}, al_head(xs))) &&
    (al_nth(int64_t{2}, al_head(xs)) < int64_t{0})) {
    return xa_ffi_cstr_parse_pro_raw(al_tail(xs), saved, al_cons(al_head(xs), pro));
  } else {
    return al_list(xs, saved, pro);
  }
}

/// Parse optional standard Alien frame prologue from `xs`; returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_parse_prologue(auto xs) {
  if (!(al_is_pair(xs) && al_equal(al_head(xs), al_list(int64_t{18}, int64_t{5})))) {
    return al_list(nullptr, nullptr, nullptr, xs);
  } else if (!(al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_nth(int64_t{2}, xs)) &&
    al_equal(al_head(al_nth(int64_t{2}, xs)), int64_t{20}))) {
    return al_sym("fail");
  } else {
    const auto p0 = al_list(al_nth(int64_t{2}, xs), al_nth(int64_t{1}, xs), al_nth(int64_t{0}, xs));
    const auto p1 = xa_ffi_cstr_parse_pro_push(al_tail(al_tail(al_tail(xs))), int64_t{-16}, nullptr, p0);
    const auto r1 = al_nth(int64_t{0}, p1);
    const auto has_sub = (al_is_pair(r1) &&
      al_is_pair(al_head(r1)) &&
      al_equal(al_head(al_head(r1)), int64_t{12}) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), int64_t{4}) &&
      al_is_int(al_nth(int64_t{2}, al_head(r1))) &&
      (al_nth(int64_t{2}, al_head(r1)) > int64_t{0}) &&
      (al_nth(int64_t{2}, al_head(r1)) <= int64_t{2048}));
    const auto r2 = al_if(al_truthy(has_sub), [&]() { return al_tail(r1); }, [&]() { return r1; });
    const auto pro2 = al_if(al_truthy(has_sub), [&]() { return al_cons(al_head(r1), al_nth(int64_t{2}, p1)); }, [&]() { return al_nth(int64_t{2}, p1); });
    const auto p2 = xa_ffi_cstr_parse_pro_raw(r2, al_nth(int64_t{1}, p1), pro2);
    return al_list(
      true,
      al_reverse(al_nth(int64_t{1}, p2)),
      al_reverse(al_nth(int64_t{2}, p2)),
      al_nth(int64_t{0}, p2)
    );
  }
}

/// Extract just the register numbers from `saved-pairs` `((reg . off) ...)`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_saved_regs(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    return xa_ffi_cstr_saved_regs(al_tail(pairs), al_cons(al_head(al_head(pairs)), acc));
  }
}

/// Check whether a non-entry MIR block unconditionally executes a cold bailout `call`/`jmp` before any other exit.
// local
[[nodiscard]] AlVal xa_ffi_cstr_mir_bail_blk_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_stack_chk_p(xs))) {
    return xa_ffi_cstr_mir_bail_blk_p(al_tail(al_tail(al_tail(xs))));
  } else if (!al_is_pair(al_head(xs))) {
    return nullptr;
  } else {
    const auto op = al_head(al_head(xs));
    if (al_equal(op, int64_t{9}) || al_equal(op, int64_t{7})) {
      return xa_ffi_cstr_rt_bail_p(al_nth(int64_t{1}, al_head(xs)));
    } else if (al_equal(op, int64_t{5}) ||
      al_equal(op, int64_t{6}) ||
      al_equal(op, int64_t{8}) ||
      al_equal(op, int64_t{21})) {
      return nullptr;
    } else {
      return xa_ffi_cstr_mir_bail_blk_p(al_tail(xs));
    }
  }
}

/// Map MIR call/tail-jump target `tgt` to either a whitelisted `rt_lib_cstr_*` helper or a cloned user label in `cl-map`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_map_callee(auto tgt, auto cl_map) {
  const auto rt = xa_ffi_cstr_rt_map(tgt);
  if (!al_is_null(rt)) {
    return rt;
  } else {
    return al_get(cl_map, tgt);
  }
}

/// Report whether flags in `live` are dead starting at `xs` (supporting frame/string loads and calls).
// local
[[nodiscard]] AlVal xa_ffi_cstr_flags_dead_p(auto xs, auto live, auto tails, auto seen) {
  if (al_is_null(live)) {
    return true;
  } else if (al_is_null(xs) || (!al_is_pair(al_head(xs)))) {
    return nullptr;
  } else if (al_equal(al_head(al_head(xs)), int64_t{21}) || al_equal(al_head(al_head(xs)), int64_t{9})) {
    return true;
  } else if (al_equal(al_head(al_head(xs)), int64_t{0})) {
    if (al_has(seen, al_nth(int64_t{1}, al_head(xs)))) {
      return nullptr;
    } else {
      return xa_ffi_cstr_flags_dead_p(
        al_tail(xs),
        live,
        tails,
        al_put(seen, al_nth(int64_t{1}, al_head(xs)), true)
      );
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{7}, int64_t{8})))) {
    const auto tg = al_nth(int64_t{1}, al_head(xs));
    if (al_has(seen, tg)) {
      return nullptr;
    } else if (al_has(tails, tg)) {
      return xa_ffi_cstr_flags_dead_p(al_get(tails, tg), live, tails, al_put(seen, tg, true));
    } else {
      return true;
    }
  } else if (al_truthy(xa_be_x64_leaf_flags_use_p(al_head(xs)))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    al_head(al_head(xs)),
    sexp(
      int64_t{2},
      int64_t{3},
      int64_t{15},
      int64_t{18},
      int64_t{19},
      int64_t{20},
      int64_t{38},
      int64_t{40},
      int64_t{142}
    )
  ))) {
    return xa_ffi_cstr_flags_dead_p(al_tail(xs), live, tails, seen);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    al_head(al_head(xs)),
    sexp(
      int64_t{1},
      int64_t{4},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{16},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{37},
      int64_t{51},
      int64_t{191},
      int64_t{56},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{79},
      int64_t{80},
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{92},
      int64_t{94},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{189},
      int64_t{195},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{139},
      int64_t{141},
      int64_t{145},
      int64_t{148},
      int64_t{163},
      int64_t{262}
    )
  ))) {
    return xa_ffi_cstr_flags_dead_p(
      al_tail(xs),
      xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(al_head(xs)), nullptr),
      tails,
      seen
    );
  } else {
    return nullptr;
  }
}

/// Report whether MIR instruction `ins` may read GPR `r` (supporting memory loads/stores, calls, and frame ops).
// local
[[nodiscard]] AlVal xa_ffi_cstr_reads_reg_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{0},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{15},
      int64_t{16},
      int64_t{19},
      int64_t{20},
      int64_t{21},
      int64_t{51},
      int64_t{80},
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{94},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{191},
      int64_t{195},
      int64_t{262}
    )
  ))) {
    return nullptr;
  } else if (al_equal(op, int64_t{9})) {
    return xa_be_x64_leaf_reg_ok_p(r);
  } else if (al_equal(op, int64_t{2}) || al_equal(op, int64_t{38})) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else if (al_equal(op, int64_t{3})) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(al_nth(int64_t{3}, ins), r));
  } else if (al_equal(op, int64_t{142}) || al_equal(op, int64_t{18})) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else if (al_equal(op, int64_t{40})) {
    return (al_equal(al_nth(int64_t{2}, ins), r) || al_equal(al_nth(int64_t{3}, ins), r));
  } else {
    return xa_be_x64_leaf_reads_reg_p(ins, r);
  }
}

/// Report whether MIR instruction `ins` may write GPR `r`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_writes_reg_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{0},
      int64_t{3},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{10},
      int64_t{13},
      int64_t{18},
      int64_t{20},
      int64_t{21},
      int64_t{22},
      int64_t{28},
      int64_t{51},
      int64_t{79},
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{92},
      int64_t{94},
      int64_t{142},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{191},
      int64_t{195},
      int64_t{262}
    )
  ))) {
    return nullptr;
  } else if (al_equal(op, int64_t{9})) {
    return xa_be_x64_leaf_reg_ok_p(r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{76}, int64_t{140}, int64_t{145})))) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{11},
      int64_t{12},
      int64_t{14},
      int64_t{15},
      int64_t{16},
      int64_t{19},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{29},
      int64_t{30},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{37},
      int64_t{38},
      int64_t{40},
      int64_t{56},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{80},
      int64_t{137},
      int64_t{138},
      int64_t{139},
      int64_t{141},
      int64_t{148},
      int64_t{163},
      int64_t{183},
      int64_t{189},
      int64_t{207}
    )
  ))) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else {
    return true;
  }
}

/// Report whether MIR instruction `ins` unconditionally overwrites GPR `r` without reading `r`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_defs_reg_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if (al_equal(op, int64_t{9})) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p(r),
      [&]() -> AlVal {
        return ((!(al_equal(r, int64_t{7}))) &&
          (!(al_equal(r, int64_t{6}))) &&
          (!(al_equal(r, int64_t{2}))) &&
          (!(al_equal(r, int64_t{1}))) &&
          (!(al_equal(r, int64_t{8}))) &&
          (!(al_equal(r, int64_t{9}))));
      }
    );
  } else if (al_equal(op, int64_t{15}) || al_equal(op, int64_t{70})) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else if (al_equal(op, int64_t{2}) || al_equal(op, int64_t{38})) {
    return (al_equal(al_nth(int64_t{1}, ins), r) && (!(al_equal(al_nth(int64_t{2}, ins), r))));
  } else if (al_equal(op, int64_t{40})) {
    return (al_equal(al_nth(int64_t{1}, ins), r) &&
      (!(al_equal(al_nth(int64_t{2}, ins), r))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), r))));
  } else {
    return xa_be_x64_leaf_pure_def_p(ins, r);
  }
}

/// Worklist check proving GPR `r` is dead on every path in `wl` (fails closed at end-of-stream).
// local
[[nodiscard]] AlVal xa_ffi_cstr_reg_dead_wl(auto wl, auto r, auto tails, auto seen) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto xs = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_is_null(xs) || (!al_is_pair(al_head(xs)))) {
      return nullptr;
    } else if ((al_equal(r, int64_t{0}) || al_equal(r, int64_t{10}) || al_equal(r, int64_t{11})) &&
      al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs))) {
      return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
    } else if (al_equal(al_head(al_head(xs)), int64_t{21})) {
      if (al_equal(r, int64_t{0})) {
        return nullptr;
      } else {
        return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
      }
    } else if (al_equal(al_head(al_head(xs)), int64_t{9})) {
      if (al_equal(r, int64_t{10}) || al_equal(r, int64_t{11}) || al_equal(r, int64_t{0})) {
        return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
      } else {
        return nullptr;
      }
    } else if (al_equal(al_head(al_head(xs)), int64_t{0})) {
      const auto l = al_nth(int64_t{1}, al_head(xs));
      if (al_has(seen, l)) {
        return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
      } else {
        return xa_ffi_cstr_reg_dead_wl(al_cons(al_tail(xs), rest), r, tails, al_put(seen, l, true));
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{7}, int64_t{8})))) {
      const auto tg = al_nth(int64_t{1}, al_head(xs));
      if (al_has(seen, tg)) {
        return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
      } else if (al_has(tails, tg)) {
        return xa_ffi_cstr_reg_dead_wl(
          al_cons(al_get(tails, tg), rest),
          r,
          tails,
          al_put(seen, tg, true)
        );
      } else if (al_equal(r, int64_t{0}) || al_equal(r, int64_t{10}) || al_equal(r, int64_t{11})) {
        return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{5}, int64_t{6})))) {
      const auto tg = al_nth(int64_t{2}, al_head(xs));
      const auto wl1 = al_cons(al_tail(xs), rest);
      if (al_has(seen, tg)) {
        return xa_ffi_cstr_reg_dead_wl(wl1, r, tails, seen);
      } else if (al_has(tails, tg)) {
        return xa_ffi_cstr_reg_dead_wl(
          al_cons(al_get(tails, tg), wl1),
          r,
          tails,
          al_put(seen, tg, true)
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_ffi_cstr_reads_reg_p(al_head(xs), r))) {
      return nullptr;
    } else if (al_truthy(xa_ffi_cstr_defs_reg_p(al_head(xs), r))) {
      return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen);
    } else {
      return xa_ffi_cstr_reg_dead_wl(al_cons(al_tail(xs), rest), r, tails, seen);
    }
  }
}

/// Prune redundant tag-2 checks (`lea tmp, [reg - 2]; test tmp, 7; jne trap`) at entry for proven `c-str` arg regs.
// local
[[nodiscard]] AlVal xa_ffi_cstr_strip_tag2(auto xs, auto cregs, auto tails, auto acc) {
  if (al_is_null(cregs) || al_is_null(xs) || (!al_is_pair(al_head(xs)))) {
    return xa_rev_prepend(acc, xs);
  } else if (al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_nth(int64_t{1}, xs)) &&
    al_is_pair(al_nth(int64_t{2}, xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{14}) &&
    al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{2}, al_head(xs)), cregs)) &&
    al_equal(al_nth(int64_t{3}, al_head(xs)), int64_t{-2}) &&
    al_equal(al_head(al_nth(int64_t{1}, xs)), int64_t{13}) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, xs)), al_nth(int64_t{1}, al_head(xs))) &&
    al_equal(al_nth(int64_t{2}, al_nth(int64_t{1}, xs)), int64_t{7}) &&
    al_truthy(xa_be_x64_leaf_in_p(al_head(al_nth(int64_t{2}, xs)), sexp(int64_t{5}, int64_t{6}))) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, xs)), "ne")) {
    const auto tmp = al_nth(int64_t{1}, al_head(xs));
    const auto rest = al_tail(al_tail(al_tail(xs)));
    if ((!(al_truthy(xa_be_x64_leaf_in_p(tmp, cregs)))) &&
      al_truthy(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, AlMap{})) &&
      al_truthy(xa_ffi_cstr_reg_dead_wl(al_list(rest), tmp, tails, AlMap{}))) {
      return xa_ffi_cstr_strip_tag2(rest, cregs, tails, acc);
    } else {
      return xa_rev_prepend(acc, xs);
    }
  } else if (al_equal(al_head(al_head(xs)), int64_t{1})) {
    const auto dst = al_nth(int64_t{1}, al_head(xs));
    const auto src = al_nth(int64_t{2}, al_head(xs));
    const auto cr1 = xa_be_x64_leaf_drop_reg(dst, cregs, nullptr);
    const auto cr2 = al_if(al_truthy(xa_be_x64_leaf_in_p(src, cregs)), [&]() { return al_cons(dst, cr1); }, [&]() { return cr1; });
    return xa_ffi_cstr_strip_tag2(al_tail(xs), cr2, tails, al_cons(al_head(xs), acc));
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Check whether a single reachable non-bailout block permits dropping an empty `rbp` frame (no rbp spills, tail calls only).
// local
[[nodiscard]] AlVal xa_ffi_cstr_ef_insts_ok_p(auto xs, auto cl_map) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{9}) &&
      (!(al_is_null(xa_ffi_cstr_map_callee(al_nth(int64_t{1}, ins), cl_map)))) &&
      al_is_pair(rest) &&
      al_equal(al_head(rest), al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(rest)) &&
      al_equal(al_nth(int64_t{1}, rest), al_list(int64_t{19}, int64_t{5})) &&
      al_is_pair(al_tail(al_tail(rest))) &&
      al_equal(al_nth(int64_t{2}, rest), al_list(int64_t{21}))) {
      return true;
    } else if (al_equal(op, int64_t{9})) {
      return nullptr;
    } else if (al_equal(ins, al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(rest) &&
      al_equal(al_head(rest), al_list(int64_t{19}, int64_t{5}))) {
      return true;
    } else if ((al_equal(op, int64_t{2}) && al_equal(al_nth(int64_t{2}, ins), int64_t{5})) ||
      ((al_equal(op, int64_t{3}) || al_equal(op, int64_t{142})) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{5}))) {
      return nullptr;
    } else {
      return xa_ffi_cstr_ef_insts_ok_p(rest, cl_map);
    }
  }
}

/// Check whether all reachable non-bailout blocks of a zero-callee-save framed function allow empty-frame elimination.
// local
[[nodiscard]] AlVal xa_ffi_cstr_empty_frame_ok_p(auto blks, auto seen, auto bail_bm, auto cl_map) {
  if (al_is_null(blks)) {
    return true;
  } else if (al_is_null(al_get(seen, al_head(al_head(blks)))) ||
    al_truthy(al_get(bail_bm, al_head(al_head(blks))))) {
    return xa_ffi_cstr_empty_frame_ok_p(al_tail(blks), seen, bail_bm, cl_map);
  } else if (al_truthy(xa_ffi_cstr_ef_insts_ok_p(al_tail(al_head(blks)), cl_map))) {
    return xa_ffi_cstr_empty_frame_ok_p(al_tail(blks), seen, bail_bm, cl_map);
  } else {
    return nullptr;
  }
}

/// Split entry instructions into `(pre . post)` where `pre` ends at the last straight-line `(2 dst r 6)` before any branch/38/40/write-r.
// local
[[nodiscard]] AlVal xa_ffi_cstr_hoist_split(auto xs, auto r, auto cur, auto last_pre, auto last_post) {
  if (al_is_null(xs)) {
    return al_cons(last_pre, last_post);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if ((!al_is_int(op)) ||
      al_truthy(xa_be_x64_leaf_in_p(
        op,
        sexp(
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{9},
          int64_t{21},
          int64_t{38},
          int64_t{40}
        )
      )) ||
      al_truthy(xa_ffi_cstr_writes_reg_p(ins, r))) {
      return al_cons(last_pre, last_post);
    } else if (al_equal(op, int64_t{2}) &&
      al_equal(al_nth(int64_t{2}, ins), r) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{6})) {
      const auto cur1 = al_cons(ins, cur);
      return xa_ffi_cstr_hoist_split(al_tail(xs), r, cur1, al_reverse(cur1), al_tail(xs));
    } else {
      return xa_ffi_cstr_hoist_split(al_tail(xs), r, al_cons(ins, cur), last_pre, last_post);
    }
  }
}

/// Check whether instructions `xs` use `r` strictly as `base` of `38`/`40` (`disp >= 14`, never written, no calls/ext-tails).
/// Returns `(cons ok-p saw-byte-ld-p)`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_hoist_tail_ok(auto xs, auto r, auto lm, auto saw) {
  if (al_is_null(xs)) {
    return al_cons(true, saw);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{9})) {
      return al_cons(nullptr, nullptr);
    } else if ((al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) &&
      (!(al_has(lm, al_nth(int64_t{1}, ins))))) {
      return al_cons(nullptr, nullptr);
    } else if (al_truthy(xa_ffi_cstr_writes_reg_p(ins, r))) {
      return al_cons(nullptr, nullptr);
    } else if (al_equal(op, int64_t{38}) && al_equal(al_nth(int64_t{2}, ins), r)) {
      if (al_is_int(al_nth(int64_t{3}, ins)) && (al_nth(int64_t{3}, ins) >= int64_t{14})) {
        return xa_ffi_cstr_hoist_tail_ok(al_tail(xs), r, lm, true);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_equal(op, int64_t{40}) && al_equal(al_nth(int64_t{2}, ins), r)) {
      const auto disp = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))), [&]() { return al_nth(int64_t{4}, ins); }, [&]() { return int64_t{0}; });
      if ((!(al_equal(al_nth(int64_t{3}, ins), r))) && al_is_int(disp) && (disp >= int64_t{14})) {
        return xa_ffi_cstr_hoist_tail_ok(al_tail(xs), r, lm, true);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_truthy(xa_ffi_cstr_reads_reg_p(ins, r))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_ffi_cstr_hoist_tail_ok(al_tail(xs), r, lm, saw);
    }
  }
}

/// Verify `r` satisfies loop-invariant `c_ptr` hoisting across `post` and every other reachable non-bailout block.
// local
[[nodiscard]] AlVal xa_ffi_cstr_hoist_blks_ok(auto blks, auto seen, auto bail_bm, auto entry, auto r, auto lm, auto saw) {
  if (al_is_null(blks)) {
    return saw;
  } else if (al_truthy([&]() -> AlVal {
    const auto lbl = al_head(al_head(blks));
    return al_or(
      al_equal(lbl, entry),
      [&]() -> AlVal {
        return al_or(al_is_null(al_get(seen, lbl)), [&]() -> AlVal { return al_get(bail_bm, lbl); });
      }
    );
  }())) {
    return xa_ffi_cstr_hoist_blks_ok(al_tail(blks), seen, bail_bm, entry, r, lm, saw);
  } else {
    const auto hr = xa_ffi_cstr_hoist_tail_ok(al_tail(al_head(blks)), r, lm, saw);
    if (!al_truthy(al_head(hr))) {
      return nullptr;
    } else {
      return xa_ffi_cstr_hoist_blks_ok(al_tail(blks), seen, bail_bm, entry, r, lm, al_tail(hr));
    }
  }
}

/// Find the first arg GPR in `regs` eligible for `mov r, [r + 14]` entry hoisting; returns `(r pre post)` or nil.
// local
[[nodiscard]] AlVal xa_ffi_cstr_find_hoist(auto regs, auto entry_xs, auto blks, auto seen, auto bail_bm, auto entry, auto lm) {
  if (al_is_null(regs)) {
    return nullptr;
  } else {
    const auto r = al_head(regs);
    const auto sp = xa_ffi_cstr_hoist_split(entry_xs, r, nullptr, nullptr, entry_xs);
    const auto pr = xa_ffi_cstr_hoist_tail_ok(al_tail(sp), r, lm, nullptr);
    if (al_truthy(al_head(pr)) &&
      al_truthy(xa_ffi_cstr_hoist_blks_ok(blks, seen, bail_bm, entry, r, lm, al_tail(pr)))) {
      return al_list(r, al_head(sp), al_tail(sp));
    } else {
      return xa_ffi_cstr_find_hoist(al_tail(regs), entry_xs, blks, seen, bail_bm, entry, lm);
    }
  }
}

/// Check one register-only scalar ALU/compare/shift/cmov/setcc instruction against `allowed` GPRs.
// local
[[nodiscard]] AlVal xa_ffi_cstr_alu_ok_p(auto ins, auto allowed) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_int(op)) {
    return nullptr;
  } else if ((op == int64_t{51}) || (op == int64_t{191})) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{14},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{37},
      int64_t{56},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{189},
      int64_t{139},
      int64_t{163}
    )
  ))) {
    return al_and(
      xa_ffi_cstr_reg_ok_p(al_nth(int64_t{1}, ins), allowed),
      [&]() -> AlVal {
        return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{2}, ins), allowed);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{4},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{141}
    )
  ))) {
    return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{1}, ins), allowed);
  } else if (op == int64_t{148}) {
    return al_and(
      xa_ffi_cstr_reg_ok_p(al_nth(int64_t{1}, ins), allowed),
      [&]() -> AlVal {
        return al_and(
          xa_ffi_cstr_reg_ok_p(al_nth(int64_t{2}, ins), allowed),
          [&]() -> AlVal {
            return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{3}, ins), allowed);
          }
        );
      }
    );
  } else if (op == int64_t{76}) {
    return al_and(
      xa_ffi_cstr_reg_ok_p(al_nth(int64_t{2}, ins), allowed),
      [&]() -> AlVal {
        return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{3}, ins), allowed);
      }
    );
  } else if (op == int64_t{140}) {
    return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{2}, ins), allowed);
  } else if (op == int64_t{145}) {
    return al_and(
      xa_be_x64_leaf_in_p(al_nth(int64_t{1}, ins), sexp(int64_t{8}, int64_t{16}, int64_t{32})),
      [&]() -> AlVal {
        return al_and(
          xa_ffi_cstr_reg_ok_p(al_nth(int64_t{2}, ins), allowed),
          [&]() -> AlVal {
            return xa_ffi_cstr_reg_ok_p(al_nth(int64_t{3}, ins), allowed);
          }
        );
      }
    );
  } else if (op == int64_t{16}) {
    return al_and(
      xa_ffi_cstr_reg_ok_p(al_nth(int64_t{1}, ins), allowed),
      [&]() -> AlVal {
        return al_equal(al_nth(int64_t{2}, ins), "rt_val_t");
      }
    );
  } else if (op == int64_t{15}) {
    return al_and(
      xa_ffi_cstr_reg_ok_p(al_nth(int64_t{1}, ins), allowed),
      [&]() -> AlVal {
        return al_and(
          al_is_str(al_nth(int64_t{2}, ins)),
          [&]() -> AlVal {
            return al_or(
              ((al_len(al_nth(int64_t{2}, ins)) >= int64_t{5}) &&
                al_string_eq_at(al_nth(int64_t{2}, ins), int64_t{0}, "xstr_")),
              [&]() -> AlVal {
                return ((al_len(al_nth(int64_t{2}, ins)) >= int64_t{7}) &&
                  al_string_eq_at(al_nth(int64_t{2}, ins), int64_t{0}, "xbx_db_"));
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

/// Scan one non-bailout MIR block for reachable successor labels; external tail-jumps and cold bail tails are allowed.
// local
[[nodiscard]] AlVal xa_ffi_cstr_mir_succs(auto xs, auto lm, auto cl_map, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, true);
  } else if (al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs))) {
    return al_cons(acc, nullptr);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{21})) {
      return al_cons(acc, nullptr);
    } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
      const auto tg = al_nth(int64_t{1}, ins);
      if (al_has(lm, tg)) {
        return al_cons(al_cons(tg, acc), nullptr);
      } else if (!(al_is_null(xa_ffi_cstr_map_callee(tg, cl_map)))) {
        return al_cons(acc, nullptr);
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
      if (al_has(lm, al_nth(int64_t{2}, ins))) {
        return xa_ffi_cstr_mir_succs(al_tail(xs), lm, cl_map, al_cons(al_nth(int64_t{2}, ins), acc));
      } else {
        return al_sym("fail");
      }
    } else {
      return xa_ffi_cstr_mir_succs(al_tail(xs), lm, cl_map, acc);
    }
  }
}

/// Reachability walk over MIR blocks, treating bailout blocks as terminal leaves.
// local
[[nodiscard]] AlVal xa_ffi_cstr_mir_reach(auto wl, auto bm, auto nxt, auto lm, auto cl_map, auto bail_bm, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_truthy(al_get(seen, al_head(wl)))) {
    return xa_ffi_cstr_mir_reach(al_tail(wl), bm, nxt, lm, cl_map, bail_bm, seen);
  } else if (al_truthy(al_get(bail_bm, al_head(wl)))) {
    return xa_ffi_cstr_mir_reach(
      al_tail(wl),
      bm,
      nxt,
      lm,
      cl_map,
      bail_bm,
      al_put(seen, al_head(wl), true)
    );
  } else {
    const auto sr = xa_ffi_cstr_mir_succs(al_get(bm, al_head(wl)), lm, cl_map, nullptr);
    if (al_eq(sr, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_truthy(al_tail(sr)) && (!(al_has(nxt, al_head(wl))))) {
      return al_sym("fail");
    } else {
      return xa_ffi_cstr_mir_reach(
        xa_rev_prepend(
          al_head(sr),
          al_if(al_truthy(al_tail(sr)), [&]() { return al_cons(al_get(nxt, al_head(wl)), al_tail(wl)); }, [&]() { return al_tail(wl); })
        ),
        bm,
        nxt,
        lm,
        cl_map,
        bail_bm,
        al_put(seen, al_head(wl), true)
      );
    }
  }
}

/// Mark every non-entry MIR block that unconditionally calls/jumps to a bailout routine.
// local
[[nodiscard]] AlVal xa_ffi_cstr_mark_bail_blks(auto blks, auto entry, auto bm) {
  if (al_is_null(blks)) {
    return bm;
  } else {
    const auto b = al_head(blks);
    const auto lbl = al_head(b);
    return xa_ffi_cstr_mark_bail_blks(
      al_tail(blks),
      entry,
      al_if(((!(al_equal(lbl, entry))) && al_truthy(xa_ffi_cstr_mir_bail_blk_p(al_tail(b)))), [&]() { return al_put(bm, lbl, true); }, [&]() { return bm; })
    );
  }
}

/// Emit rewritten byte load (`movzx-rm8` when `idx` is nil, `movzx-rx8` when `idx` is a GPR) onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_byte_ld(auto dst, auto base, auto idx, auto disp, auto only_bor, auto hreg, auto pfx, auto cnt, auto rest, auto tails, auto acc) {
  const auto nd = al_fx_sub(disp, int64_t{14});
  if (al_is_int(hreg) && al_equal(base, hreg)) {
    const auto ld = [&]() -> AlVal {
      if (al_is_null(idx)) {
        return al_list(int64_t{38}, dst, base, nd);
      } else if (nd == int64_t{0}) {
        return al_list(int64_t{40}, dst, base, idx);
      } else {
        return al_list(int64_t{40}, dst, base, idx, nd);
      }
    }();
    return al_cons(cnt, al_cons(ld, acc));
  } else {
    const auto ld = [&]() -> AlVal {
      if (al_is_null(idx)) {
        return al_list(int64_t{38}, dst, int64_t{11}, nd);
      } else if (nd == int64_t{0}) {
        return al_list(int64_t{40}, dst, int64_t{11}, idx);
      } else {
        return al_list(int64_t{40}, dst, int64_t{11}, idx, nd);
      }
    }();
    const auto r11_ok = al_or(
      al_equal(dst, int64_t{11}),
      [&]() -> AlVal {
        return xa_ffi_cstr_reg_dead_wl(al_list(rest), int64_t{11}, tails, AlMap{});
      }
    );
    if (!al_truthy(r11_ok)) {
      return al_sym("fail");
    } else if (al_truthy(only_bor)) {
      return al_cons(al_fx_add(cnt, int64_t{1}), al_cons(ld, al_cons(al_list(int64_t{2}, int64_t{11}, base, int64_t{14}), acc)));
    } else if (!(al_truthy(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, AlMap{})))) {
      return al_sym("fail");
    } else {
      const auto l_dn = al_cat(pfx, al_cat("bd_", al_str(cnt)));
      return al_cons(al_fx_add(cnt, int64_t{1}), xa_rev_prepend(
        al_list(
          al_list(int64_t{2}, int64_t{11}, base, int64_t{-2}),
          al_list(int64_t{28}, int64_t{11}, int64_t{11}),
          al_list(int64_t{2}, int64_t{11}, base, int64_t{14}),
          al_list(int64_t{5}, "s", l_dn),
          al_list(int64_t{14}, int64_t{11}, base, int64_t{14}),
          al_list(int64_t{0}, l_dn),
          ld
        ),
        acc
      ));
    }
  }
}

/// Emit one reachable non-bailout MIR block's verified/rewritten instructions onto reversed `acc`.
/// `cfg` is `(lm cl-map allowed framed-p drop-frame only-bor hreg l-bail pfx tails nxt)`. Returns `(acc cnt ub)` or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_insts(auto xs, auto fall, auto cfg, auto cnt, auto ub, auto dead, auto acc) {
  if (al_is_null(xs)) {
    return al_list(acc, cnt, ub);
  } else {
    const auto lm = al_nth(int64_t{0}, cfg);
    const auto cl_map = al_nth(int64_t{1}, cfg);
    const auto allowed = al_nth(int64_t{2}, cfg);
    const auto framed_p = al_nth(int64_t{3}, cfg);
    const auto drop_fr = al_nth(int64_t{4}, cfg);
    const auto only_bor = al_nth(int64_t{5}, cfg);
    const auto hreg = al_nth(int64_t{6}, cfg);
    const auto l_bail = al_nth(int64_t{7}, cfg);
    const auto pfx = al_nth(int64_t{8}, cfg);
    const auto tails = al_nth(int64_t{9}, cfg);
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_truthy(dead)) {
      return xa_ffi_cstr_emit_insts(
        rest,
        fall,
        cfg,
        cnt,
        ub,
        true,
        al_if((al_equal(ins, al_list(int64_t{51})) || al_equal(ins, al_list(int64_t{191}))), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs))) {
      return al_list(al_cons(al_list(int64_t{7}, l_bail), acc), cnt, true);
    } else if (al_truthy(drop_fr) &&
      al_equal(op, int64_t{9}) &&
      al_is_pair(rest) &&
      al_equal(al_head(rest), al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(rest)) &&
      al_equal(al_nth(int64_t{1}, rest), al_list(int64_t{19}, int64_t{5})) &&
      al_is_pair(al_tail(al_tail(rest))) &&
      al_equal(al_nth(int64_t{2}, rest), al_list(int64_t{21}))) {
      const auto mp = xa_ffi_cstr_map_callee(al_nth(int64_t{1}, ins), cl_map);
      if (al_is_null(mp)) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_emit_insts(
          al_tail(al_tail(al_tail(rest))),
          fall,
          cfg,
          cnt,
          ub,
          true,
          al_cons(al_list(int64_t{7}, mp), acc)
        );
      }
    } else if (al_truthy(framed_p) &&
      al_equal(ins, al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(rest) &&
      al_equal(al_head(rest), al_list(int64_t{19}, int64_t{5})) &&
      al_is_pair(al_tail(rest))) {
      const auto ex = al_nth(int64_t{1}, rest);
      const auto eop = al_if(al_is_pair(ex), [&]() { return al_head(ex); }, [&]() { return nullptr; });
      const auto acc1 = al_if(al_truthy(drop_fr), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{19}, int64_t{5}), al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{5}), acc)); });
      if (al_equal(eop, int64_t{21})) {
        return xa_ffi_cstr_emit_insts(
          al_tail(al_tail(rest)),
          fall,
          cfg,
          cnt,
          ub,
          true,
          al_cons(ex, acc1)
        );
      } else if (al_equal(eop, int64_t{7})) {
        const auto mp = xa_ffi_cstr_map_callee(al_nth(int64_t{1}, ex), cl_map);
        if (al_is_null(mp)) {
          return al_sym("fail");
        } else {
          return xa_ffi_cstr_emit_insts(
            al_tail(al_tail(rest)),
            fall,
            cfg,
            cnt,
            ub,
            true,
            al_cons(al_list(int64_t{7}, mp), acc1)
          );
        }
      } else {
        return al_sym("fail");
      }
    } else if ((!al_truthy(framed_p)) && al_equal(op, int64_t{21})) {
      return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, true, al_cons(ins, acc));
    } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
      const auto tg = al_nth(int64_t{1}, ins);
      if (al_has(lm, tg)) {
        return xa_ffi_cstr_emit_insts(
          rest,
          fall,
          cfg,
          cnt,
          ub,
          true,
          al_cons(al_list(int64_t{7}, al_get(lm, tg)), acc)
        );
      } else if ((!al_truthy(framed_p)) && (!(al_is_null(xa_ffi_cstr_map_callee(tg, cl_map))))) {
        return xa_ffi_cstr_emit_insts(
          rest,
          fall,
          cfg,
          cnt,
          ub,
          true,
          al_cons(al_list(int64_t{7}, xa_ffi_cstr_map_callee(tg, cl_map)), acc)
        );
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
      if (al_is_str(al_nth(int64_t{1}, ins)) && al_has(lm, al_nth(int64_t{2}, ins))) {
        return xa_ffi_cstr_emit_insts(
          rest,
          fall,
          cfg,
          cnt,
          ub,
          nullptr,
          al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_get(lm, al_nth(int64_t{2}, ins))), acc)
        );
      } else {
        return al_sym("fail");
      }
    } else if (al_truthy(framed_p) && (!al_truthy(drop_fr)) && al_equal(op, int64_t{9})) {
      const auto mp = xa_ffi_cstr_map_callee(al_nth(int64_t{1}, ins), cl_map);
      if (al_is_null(mp)) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_emit_insts(
          rest,
          fall,
          cfg,
          cnt,
          true,
          nullptr,
          al_cons(al_list(int64_t{5}, "e", l_bail), al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{15}), al_cons(al_list(int64_t{9}, mp), acc)))
        );
      }
    } else if (al_equal(op, int64_t{2})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto disp = al_nth(int64_t{3}, ins);
      if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) &&
        al_is_int(disp) &&
        ((al_truthy(framed_p) &&
            (!al_truthy(drop_fr)) &&
            al_equal(b, int64_t{5}) &&
            (disp < int64_t{0})) ||
          (al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) &&
            (al_equal(disp, int64_t{6}) ||
              (al_equal(d, b) && al_equal(b, hreg) && al_equal(disp, int64_t{14})))))) {
        return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, nullptr, al_cons(ins, acc));
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{3})) {
      if (al_truthy(framed_p) &&
        (!al_truthy(drop_fr)) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        (al_nth(int64_t{2}, ins) < int64_t{0}) &&
        al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(int64_t{3}, ins), allowed))) {
        return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, nullptr, al_cons(ins, acc));
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{142})) {
      if (al_truthy(framed_p) &&
        (!al_truthy(drop_fr)) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        (al_nth(int64_t{2}, ins) < int64_t{0}) &&
        al_is_int(al_nth(int64_t{3}, ins))) {
        return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, nullptr, al_cons(ins, acc));
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{38})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto disp = al_nth(int64_t{3}, ins);
      if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) &&
        al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) &&
        (!(al_equal(b, int64_t{11}))) &&
        al_is_int(disp) &&
        (disp >= int64_t{14})) {
        const auto br = xa_ffi_cstr_emit_byte_ld(
          d,
          b,
          nullptr,
          disp,
          only_bor,
          hreg,
          pfx,
          cnt,
          xa_append_fast(rest, fall),
          tails,
          acc
        );
        if (al_eq(br, al_sym("fail"))) {
          return al_sym("fail");
        } else {
          return xa_ffi_cstr_emit_insts(rest, fall, cfg, al_head(br), ub, nullptr, al_tail(br));
        }
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{40})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto ix = al_nth(int64_t{3}, ins);
      const auto disp = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))), [&]() { return al_nth(int64_t{4}, ins); }, [&]() { return int64_t{0}; });
      if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) &&
        al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) &&
        al_truthy(xa_ffi_cstr_reg_ok_p(ix, allowed)) &&
        (!(al_equal(b, int64_t{11}))) &&
        (!(al_equal(ix, int64_t{11}))) &&
        al_is_int(disp) &&
        (disp >= int64_t{14})) {
        const auto br = xa_ffi_cstr_emit_byte_ld(
          d,
          b,
          ix,
          disp,
          only_bor,
          hreg,
          pfx,
          cnt,
          xa_append_fast(rest, fall),
          tails,
          acc
        );
        if (al_eq(br, al_sym("fail"))) {
          return al_sym("fail");
        } else {
          return xa_ffi_cstr_emit_insts(rest, fall, cfg, al_head(br), ub, nullptr, al_tail(br));
        }
      } else {
        return al_sym("fail");
      }
    } else if (al_truthy(xa_ffi_cstr_alu_ok_p(ins, allowed))) {
      return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, nullptr, al_cons(ins, acc));
    } else {
      return al_sym("fail");
    }
  }
}

/// Emit all reachable blocks of one cloned MIR function onto reversed `acc`, replacing bailout blocks with `jmp l-bail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_emit_blks(auto blks, auto seen, auto bail_bm, auto cfg, auto pro_ir, auto entry, auto cnt, auto ub, auto acc) {
  if (al_is_null(blks)) {
    return al_list(acc, ub);
  } else if (al_is_null(al_get(seen, al_head(al_head(blks))))) {
    return xa_ffi_cstr_emit_blks(al_tail(blks), seen, bail_bm, cfg, pro_ir, entry, cnt, ub, acc);
  } else {
    const auto b = al_head(blks);
    const auto lbl = al_head(b);
    const auto lm = al_nth(int64_t{0}, cfg);
    const auto l_bail = al_nth(int64_t{7}, cfg);
    const auto tails = al_nth(int64_t{9}, cfg);
    const auto nxt = al_nth(int64_t{10}, cfg);
    const auto fall = al_if(al_has(nxt, lbl), [&]() { return al_cons(al_list(int64_t{0}, al_get(nxt, lbl)), al_get(tails, al_get(nxt, lbl))); }, [&]() { return nullptr; });
    const auto acc0 = al_cons(al_list(int64_t{0}, al_get(lm, lbl)), acc);
    const auto acc1 = al_if(al_equal(lbl, entry), [&]() { return xa_rev_prepend(pro_ir, acc0); }, [&]() { return acc0; });
    if (al_truthy(al_get(bail_bm, lbl))) {
      return xa_ffi_cstr_emit_blks(
        al_tail(blks),
        seen,
        bail_bm,
        cfg,
        pro_ir,
        entry,
        cnt,
        true,
        al_cons(al_list(int64_t{7}, l_bail), acc1)
      );
    } else {
      const auto r = xa_ffi_cstr_emit_insts(al_tail(b), fall, cfg, cnt, ub, nullptr, acc1);
      if (al_eq(r, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_emit_blks(
          al_tail(blks),
          seen,
          bail_bm,
          cfg,
          pro_ir,
          entry,
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_nth(int64_t{0}, r)
        );
      }
    }
  }
}

/// Append callee-saved restores `(mov r, [rbp + off])` onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_restore_csaves(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    return xa_ffi_cstr_restore_csaves(
      al_tail(pairs),
      al_cons(al_list(int64_t{2}, al_head(al_head(pairs)), int64_t{5}, al_tail(al_head(pairs))), acc)
    );
  }
}

/// Verify and clone one x86-64 MIR function for the zero-copy `c-str` leaf closure; returns IR list or nil.
[[nodiscard]] AlVal xa_ffi_cstr_clone_one(auto hlbl, auto u_ir, auto cl_map, auto only_bor, auto cregs, auto l_cl, auto pfx) {
  const auto ir = xa_norm_insts(u_ir);
  const auto body0 = al_if((al_is_pair(ir) && al_equal(al_head(ir), al_list(int64_t{0}, hlbl))), [&]() { return xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_tail(ir), nullptr), nullptr); }, [&]() { return al_sym("fail"); });
  const auto lm = al_if(al_eq(body0, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_x64_leaf_label_map(body0, hlbl, pfx, AlMap{}, AlMap{}); });
  const auto sd = al_and(
    (!(al_eq(lm, al_sym("fail")))),
    [&]() -> AlVal {
      return xa_be_x64_leaf_stack_chk_p(body0);
    }
  );
  const auto body1 = [&]() -> AlVal {
    if (al_eq(lm, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_truthy(sd)) {
      return al_tail(al_tail(al_tail(body0)));
    } else {
      return body0;
    }
  }();
  const auto tails0 = al_if(al_eq(body1, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_label_tails(body1, AlMap{}); });
  const auto sg_ok = al_or(
    (!al_truthy(sd)),
    [&]() -> AlVal {
      return al_and(
        xa_ffi_cstr_flags_dead_p(body1, xa_be_x64_leaf_all_flags(), tails0, AlMap{}),
        [&]() -> AlVal {
          return xa_ffi_cstr_reg_dead_wl(al_list(body1), int64_t{11}, tails0, AlMap{});
        }
      );
    }
  );
  const auto pro = [&]() -> AlVal {
    if (al_eq(body1, al_sym("fail")) ||
      (!al_truthy(sg_ok)) ||
      al_truthy(xa_be_x64_leaf_refs_p(body1, hlbl))) {
      return al_sym("fail");
    } else {
      return xa_ffi_cstr_parse_prologue(body1);
    }
  }();
  if (al_eq(pro, al_sym("fail"))) {
    return nullptr;
  } else {
    const auto framed_p = al_nth(int64_t{0}, pro);
    const auto saved = al_nth(int64_t{1}, pro);
    const auto pro_ir0 = al_nth(int64_t{2}, pro);
    const auto rest0 = al_nth(int64_t{3}, pro);
    const auto tails1 = xa_be_x64_leaf_label_tails(rest0, AlMap{});
    const auto rest = al_if(al_is_null(cregs), [&]() { return rest0; }, [&]() { return xa_ffi_cstr_strip_tag2(rest0, cregs, tails1, nullptr); });
    const auto allowed = xa_ffi_cstr_saved_regs(saved, nullptr);
    const auto blks0 = xa_be_x64_leaf_split(rest, hlbl, nullptr, nullptr);
    const auto bm0 = xa_be_x64_leaf_blk_map(blks0, AlMap{});
    const auto nxt0 = xa_be_x64_leaf_next_map(blks0, AlMap{});
    const auto bail_bm = xa_ffi_cstr_mark_bail_blks(blks0, hlbl, AlMap{});
    const auto seen = xa_ffi_cstr_mir_reach(al_list(hlbl), bm0, nxt0, lm, cl_map, bail_bm, AlMap{});
    const auto drop_fr = al_and(
      framed_p,
      [&]() -> AlVal {
        return al_and(
          al_is_null(saved),
          [&]() -> AlVal {
            return al_and(
              (!(al_eq(seen, al_sym("fail")))),
              [&]() -> AlVal {
                return xa_ffi_cstr_empty_frame_ok_p(blks0, seen, bail_bm, cl_map);
              }
            );
          }
        );
      }
    );
    const auto pro_ir = al_if(al_truthy(drop_fr), [&]() { return nullptr; }, [&]() { return pro_ir0; });
    const auto hoist = [&]() -> AlVal {
      if (al_truthy(only_bor) && (!(al_eq(seen, al_sym("fail"))))) {
        return xa_ffi_cstr_find_hoist(
          sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}),
          al_tail(al_head(blks0)),
          blks0,
          seen,
          bail_bm,
          hlbl,
          lm
        );
      } else {
        return nullptr;
      }
    }();
    const auto hreg = al_if(al_is_null(hoist), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, hoist); });
    const auto blks = [&]() -> AlVal {
      if (al_is_null(hoist)) {
        return blks0;
      } else {
        return al_cons(al_cons(hlbl, xa_append_fast(
          al_nth(int64_t{1}, hoist),
          al_cons(al_list(int64_t{2}, hreg, hreg, int64_t{14}), al_nth(int64_t{2}, hoist))
        )), al_tail(blks0));
      }
    }();
    const auto l_bail = al_cat(pfx, "bail");
    const auto tails = xa_be_x64_leaf_label_tails(rest, AlMap{});
    const auto cfg = al_list(
      al_put(lm, hlbl, l_cl),
      cl_map,
      allowed,
      framed_p,
      drop_fr,
      only_bor,
      hreg,
      l_bail,
      pfx,
      tails,
      nxt0
    );
    const auto er = [&]() -> AlVal {
      if (al_eq(seen, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_emit_blks(
          blks,
          seen,
          bail_bm,
          cfg,
          pro_ir,
          hlbl,
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    if (al_eq(er, al_sym("fail"))) {
      return nullptr;
    } else {
      const auto racc0 = al_nth(int64_t{0}, er);
      const auto ub = al_nth(int64_t{1}, er);
      const auto racc = [&]() -> AlVal {
        if (!al_truthy(ub)) {
          return racc0;
        } else {
          const auto b0 = al_cons(al_list(int64_t{4}, int64_t{0}, int64_t{15}), al_cons(al_list(int64_t{0}, l_bail), racc0));
          if (al_truthy(framed_p) && (!al_truthy(drop_fr))) {
            return al_cons(al_list(int64_t{21}), al_cons(al_list(int64_t{19}, int64_t{5}), al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{5}), xa_ffi_cstr_restore_csaves(saved, b0))));
          } else {
            return al_cons(al_list(int64_t{21}), b0);
          }
        }
      }();
      if (al_truthy(xa_be_x64_leaf_ends_p(racc))) {
        return al_reverse(racc);
      } else {
        return nullptr;
      }
    }
  }
}

