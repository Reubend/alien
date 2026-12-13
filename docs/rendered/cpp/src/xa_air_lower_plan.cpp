// [Alien pure view (cpp) | 160 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_air_l_eval_cond_at(auto test, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_eval_cond_body(auto body, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto outer_env, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_cond_let_ok_p(auto seq_p, auto args, auto st);
[[nodiscard]] AlVal xa_air_l_cond_let_binds_ok_p(auto bs, auto sq);
[[nodiscard]] AlVal xa_air_l_eval_cond_let(auto seq_p, auto args, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st);
[[nodiscard]] AlVal xa_air_l_emit_call1_attrs(auto fname, auto vargs, auto rg0, auto attrs, auto st);
[[nodiscard]] AlVal xa_air_l_sacc_note(auto v, auto rg0, auto st);
[[nodiscard]] AlVal xa_air_l_emit_sacc_inline(auto fname, auto sacc, auto obj, auto st);
[[nodiscard]] AlVal xa_air_l_unwrap_tag_sym(auto tag_q);
[[nodiscard]] AlVal xa_air_l_emit_raw_f64_struct(auto tag_q, auto vnames, auto st);
[[nodiscard]] AlVal xa_air_l_emit_raw_i64_struct(auto tag_q, auto vnames, auto st);
[[nodiscard]] AlVal xa_air_l_emit_raw_known_f64_ref(auto obj_v, auto ci, auto st);
[[nodiscard]] AlVal xa_air_l_emit_raw_known_i64_ref(auto obj_v, auto ci, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_step(auto e, auto sh, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_sym_sh(auto e, auto sh, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_form_step(auto hn, auto args, auto sh, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_bi_step(auto bn, auto args, auto argc, auto sh, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_cond_arms(auto cls, auto sh, auto env, auto st, auto acc);
[[nodiscard]] AlVal xa_air_l_uniq_catch_all_p(auto tst, auto sh, auto env, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_case_arms(auto cls, auto sh, auto acc);
[[nodiscard]] AlVal xa_air_l_uniq_let_arm(auto args, auto sh, auto st);
[[nodiscard]] AlVal xa_air_l_uniq_mvlet_arm(auto args, auto sh);
[[nodiscard]] AlVal xa_air_l_uniq_plain_shadow(auto vars, auto sh);
[[nodiscard]] AlVal xa_air_l_uniq_let_shadow(auto bnds, auto sh, auto sq);
[[nodiscard]] AlVal xa_air_l_uniq_init_kind(auto rhs);
[[nodiscard]] AlVal xa_air_l_uniq_last(auto xs);
[[nodiscard]] AlVal xa_air_l_emit_raw_checked_ref(auto sub, auto obj_v, auto ci, auto st);
[[nodiscard]] AlVal xa_air_l_symcase_emit_phf(auto nm, auto ln, auto subj, auto sym_spec, auto ab_map, auto miss_b, auto st);
[[nodiscard]] AlVal xa_air_l_emit_ffi_sb_gate(auto st);
[[nodiscard]] AlVal xa_air_l_emit_sb2_br(auto b_tier1, auto st);

/// Finalize a lowered expression value for the current tail/multi-value context and invoke the
/// continuation machine.
[[nodiscard]] AlVal xa_air_l_return(auto vres, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto fr = xa_air_l_finish_val(vres, in_tail, want_mv, st);
  return xa_air_l_cont(al_head(fr), kstk, al_tail(fr));
}

/// Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results.
[[nodiscard]] AlVal xa_air_l_jump_result(auto jblk, auto vals, auto vres, auto want_mv, auto st) {
  const auto jump = xa_air_l_jump_term(jblk, vals, st);
  if (want_mv <= int64_t{1}) {
    return jump;
  } else {
    return xa_air_mk_term(
      "jump",
      xa_air_term_args(jump),
      nullptr,
      al_list(al_list("catch-result-count", xa_air_l_result_count(vres)))
    );
  }
}

/// Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
/// its merged value(s).
[[nodiscard]] AlVal xa_air_l_open_join_return(auto jblk, auto want_mv, auto in_tail, auto rem, auto st) {
  const auto vr = xa_air_l_fresh_vals_loop("mr_", want_mv, st, nullptr);
  const auto pnames = al_head(vr);
  const auto jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, nullptr), nullptr);
  const auto st1 = xa_air_l_open_blk_mut(jblk, jparams, nullptr, al_tail(vr));
  return xa_air_l_return(
    al_if((want_mv == int64_t{1}), [&]() { return al_list(al_sym("ok"), al_head(pnames)); }, [&]() { return al_list(al_sym("mv"), pnames, nullptr, al_list("join", jblk)); }),
    in_tail,
    want_mv,
    rem,
    st1
  );
}

/// Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
/// `nil` or truncating.
[[nodiscard]] AlVal xa_air_l_res_to_vars(auto vres, auto want_n, auto st) {
  const auto vs = al_if(al_eq(al_head(vres), al_sym("ok")), [&]() { return al_list(al_nth(int64_t{1}, vres)); }, [&]() { return al_nth(int64_t{1}, vres); });
  const auto n = xa_list_len(vs);
  if (n == want_n) {
    return al_cons(vs, st);
  } else if (n < want_n) {
    return xa_air_l_pad_vals_loop(vs, want_n, st, nullptr);
  } else {
    return al_cons(xa_air_l_take_n(vs, want_n, nullptr), st);
  }
}

/// Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
/// (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
/// this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
[[nodiscard]] AlVal xa_air_l_pure_clo_ok_p(auto st) {
  return ((!al_is_null(xa_air_l_st_pureclop(st))) &&
    ((xa_air_l_st_fncaps(st) & int64_t{256}) == int64_t{0}));
}

/// Return `((pure t))` when closure calls are statically known pure, otherwise `nil`.
[[nodiscard]] AlVal xa_air_l_clo_call_attrs(auto st) {
  if (al_truthy(xa_air_l_pure_clo_ok_p(st))) {
    return al_list(al_list("pure", true));
  } else {
    return nullptr;
  }
}

/// Recognize a `case` catch-all clause key (`t` or `else`).
[[nodiscard]] AlVal xa_air_l_is_case_default_p(auto hd) {
  return (al_eq(hd, true) || (al_is_sym(hd) && al_equal(al_str(hd), "else")));
}

/// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`).
[[nodiscard]] AlVal xa_air_l_is_cond_default_p(auto tst, auto env, auto fn_sigs) {
  return al_or(
    al_and(al_eq(tst, true), [&]() -> AlVal { return xa_air_l_kw_free_p("t", env, fn_sigs); }),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_sym(tst),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(tst), "else"),
              [&]() -> AlVal {
                return xa_air_l_kw_free_p("else", env, fn_sigs);
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(tst),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(tst), "otherwise"),
                [&]() -> AlVal {
                  return xa_air_l_kw_free_p("otherwise", env, fn_sigs);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
/// result values out of each arena.
[[nodiscard]] AlVal xa_air_l_unwind_arenas_loop(auto n, auto vars, auto st) {
  if (n <= int64_t{0}) {
    return al_cons(vars, st);
  } else if (al_is_null(vars)) {
    const auto nr = xa_air_l_emit_nil(st);
    const auto er = xa_air_l_emit1(
      "ev",
      "val",
      "h.arena.exit",
      al_list(al_list(al_sym("var"), al_head(nr))),
      al_tail(nr)
    );
    return xa_air_l_unwind_arenas_loop(al_fx_sub(n, int64_t{1}), nullptr, al_tail(er));
  } else {
    const auto er = xa_air_l_emit_mv(
      "ev",
      xa_list_len(vars),
      "h.arena.exit",
      xa_air_l_map_vars(vars, nullptr),
      nullptr,
      st
    );
    return xa_air_l_unwind_arenas_loop(al_fx_sub(n, int64_t{1}), al_head(er), al_tail(er));
  }
}

/// Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
/// context to the last form.
[[nodiscard]] AlVal xa_air_l_eval_seq(auto exprs, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  if (al_is_null(exprs)) {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(nr)), in_tail, want_mv, kstk, al_tail(nr));
  } else if (al_is_null(al_tail(exprs))) {
    return xa_air_l_eval(al_head(exprs), env, in_tail, want_mv, kstk, st);
  } else {
    return xa_air_l_eval(
      al_head(exprs),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(al_sym("seq"), al_tail(exprs), env, in_tail, want_mv), kstk),
      st
    );
  }
}

/// Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
/// `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
[[nodiscard]] AlVal xa_air_l_cond_fixnum_and_sym(auto args) {
  if (!(xa_list_len(args) == int64_t{4})) {
    return nullptr;
  } else {
    const auto c0 = al_nth(int64_t{0}, args);
    if (!(al_is_pair(c0) &&
      al_truthy(xa_air_proper_list_p(c0)) &&
      (xa_list_len(c0) == int64_t{2}) &&
      al_truthy(xa_air_l_sym_eq(al_head(c0), "__xa_b_numberp")) &&
      al_is_sym(al_nth(int64_t{1}, c0)) &&
      (!(al_is_null(al_nth(int64_t{1}, c0)))) &&
      (!(al_eq(al_nth(int64_t{1}, c0), true))))) {
      return nullptr;
    } else {
      const auto vs = al_nth(int64_t{1}, c0);
      const auto c_nf = al_nth(int64_t{1}, args);
      const auto c_lo = al_nth(int64_t{2}, args);
      const auto c_hi = al_nth(int64_t{3}, args);
      if (al_is_pair(c_nf) &&
        al_truthy(xa_air_proper_list_p(c_nf)) &&
        (xa_list_len(c_nf) == int64_t{2}) &&
        al_truthy(xa_air_l_sym_eq(al_head(c_nf), "__xa_b_not")) &&
        al_truthy([&]() -> AlVal {
          const auto nf1 = al_nth(int64_t{1}, c_nf);
          return al_and(
            al_is_pair(nf1),
            [&]() -> AlVal {
              return al_and(
                xa_air_proper_list_p(nf1),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(nf1) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_l_sym_eq(al_head(nf1), "__xa_b_f64p"),
                        [&]() -> AlVal {
                          return al_eq(al_nth(int64_t{1}, nf1), vs);
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }()) &&
        al_is_pair(c_lo) &&
        al_truthy(xa_air_proper_list_p(c_lo)) &&
        (xa_list_len(c_lo) == int64_t{3}) &&
        al_truthy(xa_air_l_sym_eq(al_head(c_lo), "__xa_b_>=")) &&
        al_eq(al_nth(int64_t{1}, c_lo), vs) &&
        al_equal(al_nth(int64_t{2}, c_lo), int64_t{-1152921504606846976LL}) &&
        al_is_pair(c_hi) &&
        al_truthy(xa_air_proper_list_p(c_hi)) &&
        (xa_list_len(c_hi) == int64_t{3}) &&
        al_truthy(xa_air_l_sym_eq(al_head(c_hi), "__xa_b_<=")) &&
        al_eq(al_nth(int64_t{1}, c_hi), vs) &&
        al_equal(al_nth(int64_t{2}, c_hi), int64_t{1152921504606846975LL})) {
        return vs;
      } else {
        return nullptr;
      }
    }
  }
}

/// Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil.
[[nodiscard]] AlVal xa_air_l_cond_ref_sym(auto allow, auto e, auto env) {
  if (al_truthy(allow) && al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true)))) {
    const auto sn = al_str(e);
    const auto vh = xa_sb_get_val(sn, env);
    if (al_is_str(vh)) {
      return sn;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil.
[[nodiscard]] AlVal xa_air_l_known_opt_kind(auto e, auto env, auto st) {
  const auto fb = xa_air_l_st_fbip(st);
  if ((!al_is_pair(fb)) ||
    (!al_is_pair(al_tail(fb))) ||
    (!al_is_pair(al_tail(al_tail(fb)))) ||
    (!al_is_sym(e)) ||
    al_is_null(e) ||
    al_eq(e, true)) {
    return nullptr;
  } else {
    const auto km = al_nth(int64_t{2}, fb);
    const auto vh = xa_sb_get_val(al_str(e), env);
    const auto hit = al_if((al_is_str(vh) && (!al_is_null(km))), [&]() { return xa_sb_get_val(vh, km); }, [&]() { return nullptr; });
    if (al_is_pair(hit) && al_eq(al_head(hit), al_sym("opt"))) {
      return al_tail(hit);
    } else {
      return nullptr;
    }
  }
}

/// Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line.
[[nodiscard]] AlVal xa_air_l_eval_cond(auto test, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st) {
  if (al_is_null(xa_air_l_st_dbg(st))) {
    return xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st);
  } else {
    return xa_dws_l_eval_cond(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st);
  }
}

/// Lower a boolean condition directly into control-flow branches
/// (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
[[nodiscard]] AlVal xa_air_l_eval_cond_at(auto test, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st) {
  if (!(al_is_pair(test) && al_truthy(xa_air_proper_list_p(test)) && al_is_sym(al_head(test)))) {
    const auto okind = al_if(al_truthy(allow_t), [&]() { return xa_air_l_known_opt_kind(test, env, st); }, [&]() { return nullptr; });
    const auto rsym = al_if(al_is_null(okind), [&]() { return nullptr; }, [&]() { return xa_air_l_cond_ref_sym(allow_t, test, env); });
    return xa_air_l_eval(
      test,
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(al_sym("cond-val"), true_blk, false_blk, env, rsym, okind), kstk),
      st
    );
  } else {
    const auto hn0 = al_str(al_head(test));
    const auto is_alias = xa_bi_alias_p(hn0);
    const auto hn = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(hn0); }, [&]() { return hn0; });
    const auto args = al_tail(test);
    const auto fn_sigs = xa_air_l_st_fnsigs(st);
    if ((!al_truthy(is_alias)) && al_equal(hn, "and")) {
      const auto fx_sym = xa_air_l_cond_fixnum_and_sym(args);
      if (!al_is_null(fx_sym)) {
        const auto ref_sym = xa_air_l_cond_ref_sym(allow_t, fx_sym, env);
        return xa_air_l_eval(
          fx_sym,
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("cond-is"), "fix", ref_sym, true_blk, false_blk, env), kstk),
          st
        );
      } else if (al_is_null(args)) {
        const auto st1 = xa_air_l_close_blk(xa_air_l_jump_term(true_blk, nullptr, st), st);
        return xa_air_l_cont(al_list(al_sym("cond-done"), nullptr, true, nullptr, env, env), kstk, st1);
      } else if (al_is_null(al_tail(args))) {
        return xa_air_l_eval_cond(al_head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st);
      } else {
        const auto br = xa_air_l_fresh_blk("and_", st);
        const auto nxt = al_head(br);
        const auto st1 = al_tail(br);
        return xa_air_l_eval_cond(
          al_head(args),
          env,
          nxt,
          false_blk,
          true,
          nullptr,
          al_cons(al_list(
            al_sym("cond-and-next"),
            nxt,
            al_tail(args),
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f
          ), kstk),
          st1
        );
      }
    } else if ((!al_truthy(is_alias)) && al_equal(hn, "or")) {
      if (al_is_null(args)) {
        const auto st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, nullptr, st), st);
        return xa_air_l_cont(al_list(al_sym("cond-done"), nullptr, nullptr, true, env, env), kstk, st1);
      } else if (al_is_null(al_tail(args))) {
        return xa_air_l_eval_cond(al_head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st);
      } else {
        const auto br = xa_air_l_fresh_blk("or_", st);
        const auto nxt = al_head(br);
        const auto st1 = al_tail(br);
        return xa_air_l_eval_cond(
          al_head(args),
          env,
          true_blk,
          nxt,
          nullptr,
          true,
          al_cons(al_list(
            al_sym("cond-or-next"),
            nxt,
            al_tail(args),
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f
          ), kstk),
          st1
        );
      }
    } else if ((!al_truthy(is_alias)) && al_equal(hn, "progn")) {
      return xa_air_l_eval_cond_body(
        args,
        env,
        true_blk,
        false_blk,
        allow_t,
        allow_f,
        nullptr,
        kstk,
        st
      );
    } else if ((!al_truthy(is_alias)) &&
      (al_equal(hn, "let") || al_equal(hn, "let*")) &&
      al_truthy(xa_air_l_cond_let_ok_p(al_equal(hn, "let*"), args, st))) {
      return xa_air_l_eval_cond_let(
        al_equal(hn, "let*"),
        args,
        env,
        true_blk,
        false_blk,
        allow_t,
        allow_f,
        kstk,
        st
      );
    } else if ((!al_truthy(is_alias)) &&
      al_equal(hn, "__xa_plain_vec_p") &&
      (xa_list_len(args) == int64_t{1})) {
      const auto a0 = al_head(args);
      const auto ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env);
      return xa_air_l_eval(
        a0,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-plain-vec-p"), ref_sym, true_blk, false_blk, env), kstk),
        st
      );
    } else if ((!al_truthy(is_alias)) &&
      (al_equal(hn, "__xa_raw_f64_struct_p") || al_equal(hn, "__xa_raw_i64_struct_p")) &&
      (xa_list_len(args) == int64_t{3}) &&
      al_truthy([&]() -> AlVal {
        const auto nf = al_nth(int64_t{1}, args);
        const auto tag_sym = xa_air_l_unwrap_tag_sym(al_nth(int64_t{2}, args));
        return al_and(
          al_is_int(nf),
          [&]() -> AlVal {
            return al_and(
              (!al_is_f64(nf)),
              [&]() -> AlVal {
                return al_and(
                  (nf >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_l_fixnum_fits((nf + int64_t{1})),
                      [&]() -> AlVal {
                        return al_is_sym(tag_sym);
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto sub = (al_equal(hn, "__xa_raw_f64_struct_p") ? int64_t{120} : int64_t{152});
      const auto a0 = al_head(args);
      const auto nf = al_nth(int64_t{1}, args);
      const auto tag_sym = xa_air_l_unwrap_tag_sym(al_nth(int64_t{2}, args));
      const auto ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env);
      return xa_air_l_eval(
        a0,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(
          al_sym("cond-raw-struct-p"),
          sub,
          nf,
          tag_sym,
          ref_sym,
          true_blk,
          false_blk,
          env
        ), kstk),
        st
      );
    } else if ((!al_truthy(is_alias)) && (!(al_truthy(xa_air_l_kw_free_p(hn, env, fn_sigs))))) {
      return xa_air_l_eval(
        test,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-val"), true_blk, false_blk, env, nullptr, nullptr), kstk),
        st
      );
    } else if (al_equal(hn, "not") && (xa_list_len(args) == int64_t{1})) {
      return xa_air_l_eval_cond(
        al_head(args),
        env,
        false_blk,
        true_blk,
        allow_f,
        allow_t,
        al_cons(al_list(al_sym("cond-swap")), kstk),
        st
      );
    } else if (al_equal(hn, "null") && (xa_list_len(args) == int64_t{1})) {
      const auto a0 = al_head(args);
      const auto okind = al_if(al_truthy(allow_f), [&]() { return xa_air_l_known_opt_kind(a0, env, st); }, [&]() { return nullptr; });
      const auto rsym = al_if(al_is_null(okind), [&]() { return nullptr; }, [&]() { return xa_air_l_cond_ref_sym(allow_f, a0, env); });
      return xa_air_l_eval(
        a0,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-null"), true_blk, false_blk, env, rsym, okind), kstk),
        st
      );
    } else if ((!al_is_null(xa_air_l_cmp_op(hn))) && (xa_list_len(args) == int64_t{2})) {
      const auto cop = xa_air_l_cmp_op(hn);
      return xa_air_l_eval(
        al_head(args),
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-cmp-l"), cop, al_nth(int64_t{1}, args), env, true_blk, false_blk), kstk),
        st
      );
    } else if ((!al_is_null(xa_air_l_pred_kind(hn))) && (xa_list_len(args) == int64_t{1})) {
      const auto pk = xa_air_l_pred_kind(hn);
      const auto a0 = al_head(args);
      const auto ref_sym = al_if((!(al_equal(pk, "number"))), [&]() { return xa_air_l_cond_ref_sym(allow_t, a0, env); }, [&]() { return nullptr; });
      return xa_air_l_eval(
        a0,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-is"), pk, ref_sym, true_blk, false_blk, env), kstk),
        st
      );
    } else {
      return xa_air_l_eval(
        test,
        env,
        nullptr,
        int64_t{1},
        al_cons(al_list(al_sym("cond-val"), true_blk, false_blk, env, nullptr, nullptr), kstk),
        st
      );
    }
  }
}

/// Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
/// `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
/// the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
[[nodiscard]] AlVal xa_air_l_eval_cond_body(auto body, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto outer_env, auto kstk, auto st) {
  if (al_is_null(body)) {
    const auto st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, nullptr, st), st);
    const auto oe = al_if(al_is_null(outer_env), [&]() { return env; }, [&]() { return outer_env; });
    return xa_air_l_cont(al_list(al_sym("cond-done"), nullptr, nullptr, true, oe, oe), kstk, st1);
  } else if (al_is_null(al_tail(body))) {
    return xa_air_l_eval_cond(
      al_head(body),
      env,
      true_blk,
      false_blk,
      allow_t,
      allow_f,
      al_if(al_is_null(outer_env), [&]() { return kstk; }, [&]() { return al_cons(al_list(al_sym("cond-env-exit"), outer_env), kstk); }),
      st
    );
  } else {
    return xa_air_l_eval(
      al_head(body),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(
        al_sym("cond-seq"),
        al_tail(body),
        env,
        true_blk,
        false_blk,
        allow_t,
        allow_f,
        outer_env
      ), kstk),
      st
    );
  }
}

/// True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
/// binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
[[nodiscard]] AlVal xa_air_l_cond_let_ok_p(auto seq_p, auto args, auto st) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        xa_air_proper_list_p(al_head(args)),
        [&]() -> AlVal {
          return al_and(
            xa_air_l_cond_let_binds_ok_p(al_head(args), xa_air_l_st_setqnames(st)),
            [&]() -> AlVal {
              return al_or(
                seq_p,
                [&]() -> AlVal {
                  return (!(al_truthy(xa_air_err_p(xa_air_l_check_let_binds(al_head(args), AlMap{})))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when every binding parses and none of the bound names is in the setq name set `sq`.
[[nodiscard]] AlVal xa_air_l_cond_let_binds_ok_p(auto bs, auto sq) {
  if (al_is_null(bs)) {
    return true;
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(bs));
    return al_and(
      (!al_is_null(bn)),
      [&]() -> AlVal {
        return al_and(
          (al_is_null(sq) || al_is_null(xa_sb_has_p(al_head(bn), sq))),
          [&]() -> AlVal {
            return xa_air_l_cond_let_binds_ok_p(al_tail(bs), sq);
          }
        );
      }
    );
  }
}

/// Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
/// runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
[[nodiscard]] AlVal xa_air_l_eval_cond_let(auto seq_p, auto args, auto env, auto true_blk, auto false_blk, auto allow_t, auto allow_f, auto kstk, auto st) {
  const auto bs = al_head(args);
  const auto body = al_tail(args);
  if (al_is_null(bs)) {
    return xa_air_l_eval_cond_body(
      body,
      env,
      true_blk,
      false_blk,
      allow_t,
      allow_f,
      nullptr,
      kstk,
      st
    );
  } else {
    const auto b0 = xa_air_l_let_bind_name(al_head(bs));
    return xa_air_l_eval(
      al_nth(int64_t{1}, b0),
      env,
      nullptr,
      int64_t{1},
      al_cons([&]() -> AlVal {
        if (al_truthy(seq_p)) {
          return al_list(
            al_sym("cond-letstar-rhs"),
            al_head(b0),
            al_tail(bs),
            body,
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f,
            env
          );
        } else {
          return al_list(
            al_sym("cond-let-rhs"),
            al_head(b0),
            al_tail(bs),
            nullptr,
            body,
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f
          );
        }
      }(), kstk),
      st
    );
  }
}

/// Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys.
[[nodiscard]] AlVal xa_air_l_eval_case_keys(auto keys, auto subj, auto hit_blk, auto next_blk, auto env, auto kstk, auto st) {
  if (al_is_null(keys)) {
    const auto st1 = xa_air_l_close_blk(xa_air_l_jump_term(next_blk, nullptr, st), st);
    return xa_air_l_cont(al_list(al_sym("case-keys-done")), kstk, st1);
  } else {
    const auto k = al_head(keys);
    const auto rem = al_tail(keys);
    const auto kr = [&]() -> AlVal {
      if (al_is_null(k)) {
        return xa_air_l_emit1("c", "b1", "h.null?", al_list(al_list(al_sym("var"), subj)), st);
      } else if (al_eq(k, true)) {
        const auto r0 = xa_air_l_emit_t(st);
        const auto r1 = xa_air_l_emit1(
          "c",
          "b1",
          "h.eq",
          al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
          al_tail(r0)
        );
        return r1;
      } else if (al_is_int(k) && al_truthy(xa_air_l_fixnum_fits(k))) {
        const auto r0 = xa_air_l_emit_int(k, st);
        const auto r1 = xa_air_l_emit1(
          "c",
          "b1",
          "h.eq",
          al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
          al_tail(r0)
        );
        return r1;
      } else if (al_is_sym(k)) {
        const auto r0 = xa_air_l_emit_sym(al_str(k), st);
        const auto r1 = xa_air_l_emit1(
          "c",
          "b1",
          "h.eq",
          al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
          al_tail(r0)
        );
        return r1;
      } else {
        const auto r0 = xa_air_l_quote_eval(k, st);
        const auto r1 = xa_air_l_emit1(
          "c",
          "b1",
          "h.equal",
          al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
          al_tail(r0)
        );
        return r1;
      }
    }();
    const auto cvar = al_head(kr);
    const auto st1 = al_tail(kr);
    if (al_is_null(rem)) {
      const auto st2 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, next_blk, st1), st1);
      return xa_air_l_cont(al_list(al_sym("case-keys-done")), kstk, st2);
    } else {
      const auto br = xa_air_l_fresh_blk("ck_", st1);
      const auto nk = al_head(br);
      [[maybe_unused]] const auto _x_th_1 = br;
      [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, nk, al_tail(br)), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk_mut(nk, nullptr, nullptr, _x_th_3);
      return xa_air_l_eval_case_keys(rem, subj, hit_blk, next_blk, env, kstk, _x_th_4);
    }
  }
}

/// Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms.
[[nodiscard]] AlVal xa_air_l_step_case_clause(auto cls, auto subj, auto env, auto in_tail, auto want_mv, auto jblk, auto jcnt, auto kstk, auto st) {
  if (al_is_null(cls)) {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(nr)),
      in_tail,
      want_mv,
      al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
      al_tail(nr)
    );
  } else {
    const auto cl = al_head(cls);
    const auto rem = al_tail(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed case clause"), kstk, st);
    } else {
      const auto hd = al_head(cl);
      const auto body = al_tail(cl);
      if (al_truthy(xa_air_l_is_case_default_p(hd))) {
        return xa_air_l_eval_seq(
          body,
          env,
          in_tail,
          want_mv,
          al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
          st
        );
      } else if (al_is_pair(hd) && (!al_truthy(xa_air_proper_list_p(hd)))) {
        return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed case key list"), kstk, st);
      } else {
        const auto keys = [&]() -> AlVal {
          if (al_is_null(hd)) {
            return nullptr;
          } else if (al_is_pair(hd)) {
            return hd;
          } else {
            return al_list(hd);
          }
        }();
        if (al_is_null(keys)) {
          return xa_air_l_step_case_clause(rem, subj, env, in_tail, want_mv, jblk, jcnt, kstk, st);
        } else {
          const auto brh = xa_air_l_fresh_blk("chit_", st);
          const auto hit_b = al_head(brh);
          const auto brn = xa_air_l_fresh_blk("cnxt_", al_tail(brh));
          const auto nxt_b = al_head(brn);
          const auto st1 = al_tail(brn);
          return xa_air_l_eval_case_keys(
            keys,
            subj,
            hit_b,
            nxt_b,
            env,
            al_cons(al_list(
              al_sym("case-after-keys"),
              hit_b,
              nxt_b,
              body,
              rem,
              subj,
              env,
              in_tail,
              want_mv,
              jblk,
              jcnt
            ), kstk),
            st1
          );
        }
      }
    }
  }
}

/// Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
/// and guarded test/body arms.
[[nodiscard]] AlVal xa_air_l_step_cond_clause(auto cls, auto env, auto in_tail, auto want_mv, auto jblk, auto jcnt, auto kstk, auto st) {
  if (al_is_null(cls)) {
    const auto nr = xa_air_l_emit_nil(st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(nr)),
      in_tail,
      want_mv,
      al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
      al_tail(nr)
    );
  } else {
    const auto cl = al_head(cls);
    const auto rem = al_tail(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_cont(al_list(al_sym("err"), "air-lower: malformed cond clause"), kstk, st);
    } else {
      const auto tst = al_head(cl);
      const auto body = al_tail(cl);
      if (al_truthy(xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st)))) {
        if (al_is_null(body)) {
          const auto tr = xa_air_l_emit_t(st);
          return xa_air_l_return(
            al_list(al_sym("ok"), al_head(tr)),
            in_tail,
            want_mv,
            al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
            al_tail(tr)
          );
        } else {
          return xa_air_l_eval_seq(
            body,
            env,
            in_tail,
            want_mv,
            al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
            st
          );
        }
      } else if ((!al_is_null(body)) && (al_is_int(tst) || al_is_str(tst))) {
        return xa_air_l_eval_seq(
          body,
          env,
          in_tail,
          want_mv,
          al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
          st
        );
      } else if (al_is_null(body)) {
        return xa_air_l_eval(
          tst,
          env,
          nullptr,
          int64_t{1},
          al_cons(al_list(al_sym("cond-1test"), rem, env, in_tail, want_mv, jblk, jcnt), kstk),
          st
        );
      } else {
        const auto brt = xa_air_l_fresh_blk("cth_", st);
        const auto thn_b = al_head(brt);
        const auto bre = xa_air_l_fresh_blk("cel_", al_tail(brt));
        const auto els_b = al_head(bre);
        const auto st1 = al_tail(bre);
        return xa_air_l_eval_cond(
          tst,
          env,
          thn_b,
          els_b,
          true,
          true,
          al_cons(al_list(
            al_sym("cond-after-test"),
            thn_b,
            els_b,
            body,
            rem,
            env,
            in_tail,
            want_mv,
            jblk,
            jcnt
          ), kstk),
          st1
        );
      }
    }
  }
}

/// Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L.
[[nodiscard]] AlVal xa_air_l_ffi_inline_p(auto rt_name) {
  return (al_equal(rt_name, "rt_ffi_ptr_add") ||
    al_equal(rt_name, "rt_ffi_read_i64") ||
    al_equal(rt_name, "rt_ffi_read_i64_fx") ||
    al_equal(rt_name, "rt_ffi_write_i64") ||
    al_equal(rt_name, "rt_ffi_read_i32") ||
    al_equal(rt_name, "rt_ffi_read_u32") ||
    al_equal(rt_name, "rt_ffi_write_i32") ||
    al_equal(rt_name, "rt_ffi_read_u8") ||
    al_equal(rt_name, "rt_ffi_write_u8") ||
    al_equal(rt_name, "rt_ffi_read_u32_be") ||
    al_equal(rt_name, "rt_ffi_write_u32_be") ||
    al_equal(rt_name, "rt_ffi_read_u64_be") ||
    al_equal(rt_name, "rt_ffi_write_u64_be"));
}

/// Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
/// cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
[[nodiscard]] AlVal xa_air_l_emit_ffi_addr_ptr(auto gr) {
  const auto addr = xa_air_l_emit1(
    "ffa",
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(gr)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(gr)
  );
  return xa_air_l_emit1_attrs(
    "ffp",
    "ptr",
    "l.i64.to.ptr",
    al_list(al_list(al_sym("var"), al_head(addr))),
    al_list(al_list("cap", "ffi")),
    al_tail(addr)
  );
}

/// Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
/// (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
// local
[[nodiscard]] AlVal xa_air_l_emit_ffi_base_off(auto wp, auto wo, auto st) {
  const auto base = xa_air_l_emit1(
    "ffb",
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), wp), al_list(al_sym("imm-i"), int64_t{3})),
    st
  );
  const auto ptr = xa_air_l_emit1_attrs(
    "ffp",
    "ptr",
    "l.i64.to.ptr",
    al_list(al_list(al_sym("var"), al_head(base))),
    al_list(al_list("cap", "ffi")),
    al_tail(base)
  );
  const auto off = xa_air_l_emit1(
    "ffo",
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), wo), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(ptr)
  );
  return al_list(al_head(ptr), al_head(off), al_tail(off));
}

/// Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
/// `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
[[nodiscard]] AlVal xa_air_l_emit_ffi_addr_guard(auto pv, auto offv, auto allow_zero_sum_p, auto b_cold, auto st) {
  const auto wpr = xa_air_l_emit1("fpw", "i64", "l.val.bits", al_list(al_list(al_sym("var"), pv)), st);
  const auto wp = al_head(wpr);
  const auto ptg = xa_air_l_emit1(
    "fpt",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), wp), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wpr)
  );
  const auto pfix = xa_air_l_emit1(
    "fpf",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(ptg)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(ptg)
  );
  const auto bp1 = xa_air_l_fresh_blk("ffp_", al_tail(pfix));
  const auto st1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(pfix)),
        al_list(al_sym("blk-ref"), al_head(bp1), nullptr),
        al_list(al_sym("blk-ref"), b_cold, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bp1)
  );
  const auto st1o = xa_air_l_open_blk(al_head(bp1), nullptr, nullptr, st1);
  const auto ppos = xa_air_l_emit1(
    "fpp",
    "b1",
    "l.gt",
    al_list(al_list(al_sym("var"), wp), al_list(al_sym("imm-i"), int64_t{0})),
    st1o
  );
  const auto bp2 = xa_air_l_fresh_blk("ffo_", al_tail(ppos));
  const auto st2 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(ppos)),
        al_list(al_sym("blk-ref"), al_head(bp2), nullptr),
        al_list(al_sym("blk-ref"), b_cold, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bp2)
  );
  const auto st2o = xa_air_l_open_blk(al_head(bp2), nullptr, nullptr, st2);
  const auto wor = xa_air_l_emit1("fow", "i64", "l.val.bits", al_list(al_list(al_sym("var"), offv)), st2o);
  const auto wo = al_head(wor);
  const auto otg = xa_air_l_emit1(
    "fot",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), wo), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wor)
  );
  const auto ofix = xa_air_l_emit1(
    "fof",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(otg)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(otg)
  );
  const auto bp3 = xa_air_l_fresh_blk("ffs_", al_tail(ofix));
  const auto st3 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(ofix)),
        al_list(al_sym("blk-ref"), al_head(bp3), nullptr),
        al_list(al_sym("blk-ref"), b_cold, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bp3)
  );
  const auto st3o = xa_air_l_open_blk(al_head(bp3), nullptr, nullptr, st3);
  const auto sumr = xa_air_l_emit1(
    "fsu",
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), wp), al_list(al_sym("var"), wo)),
    st3o
  );
  const auto sum = al_head(sumr);
  const auto sok = xa_air_l_emit1(
    "fsk",
    "b1",
    (al_truthy(allow_zero_sum_p) ? "l.ge" : "l.gt"),
    al_list(al_list(al_sym("var"), sum), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(sumr)
  );
  const auto bfast = xa_air_l_fresh_blk("fff_", al_tail(sok));
  const auto st4 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(sok)),
        al_list(al_sym("blk-ref"), al_head(bfast), nullptr),
        al_list(al_sym("blk-ref"), b_cold, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bfast)
  );
  return al_list(sum, wp, wo, xa_air_l_open_blk(al_head(bfast), nullptr, nullptr, st4));
}

/// Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
/// `b-cold` on failure and returning `(wv . st)` in the open fast block.
[[nodiscard]] AlVal xa_air_l_emit_ffi_val_guard(auto vv, auto u8_p, auto b_cold, auto st) {
  const auto wvr = xa_air_l_emit1("fvw", "i64", "l.val.bits", al_list(al_list(al_sym("var"), vv)), st);
  const auto wv = al_head(wvr);
  const auto vtg = xa_air_l_emit1(
    "fvt",
    "i64",
    "l.and",
    al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
    al_tail(wvr)
  );
  const auto vfix = xa_air_l_emit1(
    "fvf",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(vtg)), al_list(al_sym("imm-i"), int64_t{0})),
    al_tail(vtg)
  );
  const auto bv1 = xa_air_l_fresh_blk("ffv_", al_tail(vfix));
  const auto st1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(vfix)),
        al_list(al_sym("blk-ref"), al_head(bv1), nullptr),
        al_list(al_sym("blk-ref"), b_cold, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bv1)
  );
  const auto st1o = xa_air_l_open_blk(al_head(bv1), nullptr, nullptr, st1);
  if (al_is_null(u8_p)) {
    return al_cons(wv, st1o);
  } else {
    const auto vok = xa_air_l_emit1(
      "fvu",
      "b1",
      "l.ule",
      al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{2040})),
      st1o
    );
    const auto bv2 = xa_air_l_fresh_blk("ffb_", al_tail(vok));
    const auto st2 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(vok)),
          al_list(al_sym("blk-ref"), al_head(bv2), nullptr),
          al_list(al_sym("blk-ref"), b_cold, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bv2)
    );
    return al_cons(wv, xa_air_l_open_blk(al_head(bv2), nullptr, nullptr, st2));
  }
}

/// Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result.
[[nodiscard]] AlVal xa_air_l_emit_ffi_cold_join(auto rt_name, auto vnames, auto b_cold, auto b_join, auto st) {
  const auto stc = xa_air_l_open_blk(b_cold, nullptr, al_list("cold"), st);
  const auto cargs = al_cons(al_list(al_sym("imm-sym"), rt_name), xa_air_l_map_vars(vnames, nullptr));
  const auto cr = xa_air_l_emit1_attrs(
    "ffc",
    "val",
    "call.rt",
    cargs,
    al_list(al_list("cap", "ffi")),
    stc
  );
  const auto st1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(cr))))),
      nullptr,
      nullptr
    ),
    al_tail(cr)
  );
  const auto resr = xa_air_l_fresh_val("ffr_", st1);
  return al_cons(al_head(resr), xa_air_l_open_blk(
    b_join,
    al_list(al_list(al_head(resr), "val", nullptr)),
    nullptr,
    al_tail(resr)
  ));
}

/// Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L.
// local
[[nodiscard]] AlVal xa_air_l_emit_ffi_i32(auto rt_name, auto pv, auto offv, auto vnames, auto b_cold, auto b_join, auto st0) {
  if (al_equal(rt_name, "rt_ffi_write_i32") || al_equal(rt_name, "rt_ffi_write_u32_be")) {
    const auto be_p = al_equal(rt_name, "rt_ffi_write_u32_be");
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto vr = xa_air_l_emit_ffi_val_guard(
      al_nth(int64_t{2}, vnames),
      nullptr,
      b_cold,
      al_nth(int64_t{3}, gr)
    );
    const auto iv = xa_air_l_emit1(
      "ffi",
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(vr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(vr)
    );
    const auto ok = [&]() -> AlVal {
      if (al_truthy(be_p)) {
        return xa_air_l_emit1(
          "ffq",
          "b1",
          "l.ule",
          al_list(
            al_list(al_sym("var"), al_head(iv)),
            al_list(al_sym("imm-i"), int64_t{4294967295LL})
          ),
          al_tail(iv)
        );
      } else {
        const auto adj = xa_air_l_emit1(
          "ffa",
          "i64",
          "l.add",
          al_list(
            al_list(al_sym("var"), al_head(iv)),
            al_list(al_sym("imm-i"), int64_t{2147483648LL})
          ),
          al_tail(iv)
        );
        return xa_air_l_emit1(
          "ffq",
          "b1",
          "l.ule",
          al_list(
            al_list(al_sym("var"), al_head(adj)),
            al_list(al_sym("imm-i"), int64_t{6442450943LL})
          ),
          al_tail(adj)
        );
      }
    }();
    const auto bok = xa_air_l_fresh_blk("ffok_", al_tail(ok));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(ok)),
          al_list(al_sym("blk-ref"), al_head(bok), nullptr),
          al_list(al_sym("blk-ref"), b_cold, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bok)
    );
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      xa_air_l_open_blk(al_head(bok), nullptr, nullptr, st1)
    );
    const auto wv0 = xa_air_l_emit1(
      "ffw",
      "i32",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), al_head(iv))),
      al_nth(int64_t{2}, bo)
    );
    const auto wv = [&]() -> AlVal {
      if (al_truthy(be_p)) {
        return xa_air_l_emit1(
          "ffbs",
          "i32",
          "l.bswap",
          al_list(al_list(al_sym("var"), al_head(wv0))),
          al_tail(wv0)
        );
      } else {
        return wv0;
      }
    }();
    const auto sts = xa_air_l_emit_0(
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), "i32"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_list(al_sym("var"), al_head(wv))
      ),
      al_tail(wv)
    );
    const auto nr = xa_air_l_emit_nil(sts);
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(nr))))),
        nullptr,
        nullptr
      ),
      al_tail(nr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else {
    const auto be_p = al_equal(rt_name, "rt_ffi_read_u32_be");
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      al_nth(int64_t{3}, gr)
    );
    const auto wr0 = xa_air_l_emit1(
      "ffw",
      "i32",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i32"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      al_nth(int64_t{2}, bo)
    );
    const auto wr = [&]() -> AlVal {
      if (al_truthy(be_p)) {
        return xa_air_l_emit1(
          "ffbs",
          "i32",
          "l.bswap",
          al_list(al_list(al_sym("var"), al_head(wr0))),
          al_tail(wr0)
        );
      } else {
        return wr0;
      }
    }();
    const auto exop = (al_equal(rt_name, "rt_ffi_read_i32") ? "l.sext" : "l.zext");
    const auto xr = xa_air_l_emit1(
      "ffz",
      "i64",
      exop,
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(wr))),
      al_tail(wr)
    );
    const auto sh = xa_air_l_emit1(
      "ffh",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(xr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(xr)
    );
    const auto fwr = xa_air_l_emit1_attrs(
      "ffx",
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sh))),
      al_list(al_list("tag0", true)),
      al_tail(sh)
    );
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(fwr))))),
        nullptr,
        nullptr
      ),
      al_tail(fwr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  }
}

/// Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`.
// local
[[nodiscard]] AlVal xa_air_l_emit_ffi_u64_be(auto rt_name, auto pv, auto offv, auto vnames, auto b_cold, auto b_join, auto st0) {
  if (al_equal(rt_name, "rt_ffi_write_u64_be")) {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto vr = xa_air_l_emit_ffi_val_guard(
      al_nth(int64_t{2}, vnames),
      nullptr,
      b_cold,
      al_nth(int64_t{3}, gr)
    );
    const auto ok = xa_air_l_emit1(
      "ffq",
      "b1",
      "l.ge",
      al_list(al_list(al_sym("var"), al_head(vr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(vr)
    );
    const auto bok = xa_air_l_fresh_blk("ffok_", al_tail(ok));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(ok)),
          al_list(al_sym("blk-ref"), al_head(bok), nullptr),
          al_list(al_sym("blk-ref"), b_cold, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bok)
    );
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      xa_air_l_open_blk(al_head(bok), nullptr, nullptr, st1)
    );
    const auto iv = xa_air_l_emit1(
      "ffi",
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(vr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_nth(int64_t{2}, bo)
    );
    const auto sw = xa_air_l_emit1(
      "ffbs",
      "i64",
      "l.bswap",
      al_list(al_list(al_sym("var"), al_head(iv))),
      al_tail(iv)
    );
    const auto sts = xa_air_l_emit_0(
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_list(al_sym("var"), al_head(sw))
      ),
      al_tail(sw)
    );
    const auto nr = xa_air_l_emit_nil(sts);
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(nr))))),
        nullptr,
        nullptr
      ),
      al_tail(nr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      al_nth(int64_t{3}, gr)
    );
    const auto raw0 = xa_air_l_emit1(
      "ffv",
      "i64",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      al_nth(int64_t{2}, bo)
    );
    const auto raw = xa_air_l_emit1(
      "ffbs",
      "i64",
      "l.bswap",
      al_list(al_list(al_sym("var"), al_head(raw0))),
      al_tail(raw0)
    );
    const auto fits = xa_air_l_emit1(
      "ffq",
      "b1",
      "l.ult",
      al_list(
        al_list(al_sym("var"), al_head(raw)),
        al_list(al_sym("imm-i"), int64_t{1152921504606846976LL})
      ),
      al_tail(raw)
    );
    const auto bok = xa_air_l_fresh_blk("ffok_", al_tail(fits));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(fits)),
          al_list(al_sym("blk-ref"), al_head(bok), nullptr),
          al_list(al_sym("blk-ref"), b_cold, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bok)
    );
    const auto sh = xa_air_l_emit1(
      "ffh",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(raw)), al_list(al_sym("imm-i"), int64_t{3})),
      xa_air_l_open_blk(al_head(bok), nullptr, nullptr, st1)
    );
    const auto fwr = xa_air_l_emit1_attrs(
      "ffx",
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sh))),
      al_list(al_list("tag0", true)),
      al_tail(sh)
    );
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(fwr))))),
        nullptr,
        nullptr
      ),
      al_tail(fwr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  }
}

/// Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
/// using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
[[nodiscard]] AlVal xa_air_l_emit_ffi_scalar(auto rt_name, auto vnames, auto st) {
  const auto bc = xa_air_l_fresh_blk("ffcl_", st);
  const auto bj = xa_air_l_fresh_blk("ffjn_", al_tail(bc));
  const auto b_cold = al_head(bc);
  const auto b_join = al_head(bj);
  const auto st0 = al_if(al_equal(rt_name, "rt_ffi_ptr_add"), [&]() { return al_tail(bj); }, [&]() { return xa_air_l_emit_sb2_br(b_cold, al_tail(bj)); });
  const auto pv = al_nth(int64_t{0}, vnames);
  const auto offv = al_nth(int64_t{1}, vnames);
  if (al_equal(rt_name, "rt_ffi_read_i32") ||
    al_equal(rt_name, "rt_ffi_read_u32") ||
    al_equal(rt_name, "rt_ffi_write_i32") ||
    al_equal(rt_name, "rt_ffi_read_u32_be") ||
    al_equal(rt_name, "rt_ffi_write_u32_be")) {
    return xa_air_l_emit_ffi_i32(rt_name, pv, offv, vnames, b_cold, b_join, st0);
  } else if (al_equal(rt_name, "rt_ffi_read_u64_be") || al_equal(rt_name, "rt_ffi_write_u64_be")) {
    return xa_air_l_emit_ffi_u64_be(rt_name, pv, offv, vnames, b_cold, b_join, st0);
  } else if (al_equal(rt_name, "rt_ffi_ptr_add")) {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, true, b_cold, st0);
    const auto fwr = xa_air_l_emit1_attrs(
      "ffx",
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(gr))),
      al_list(al_list("tag0", true)),
      al_nth(int64_t{3}, gr)
    );
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(fwr))))),
        nullptr,
        nullptr
      ),
      al_tail(fwr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else if (al_equal(rt_name, "rt_ffi_read_i64") || al_equal(rt_name, "rt_ffi_read_i64_fx")) {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      al_nth(int64_t{3}, gr)
    );
    const auto raw = xa_air_l_emit1(
      "ffv",
      "i64",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      al_nth(int64_t{2}, bo)
    );
    const auto sh = xa_air_l_emit1(
      "ffh",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(raw)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(raw)
    );
    const auto chk = xa_air_l_emit1(
      "ffk",
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(sh)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(sh)
    );
    const auto fits = xa_air_l_emit1(
      "ffq",
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(chk)), al_list(al_sym("var"), al_head(raw))),
      al_tail(chk)
    );
    const auto bok = xa_air_l_fresh_blk("ffok_", al_tail(fits));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(fits)),
          al_list(al_sym("blk-ref"), al_head(bok), nullptr),
          al_list(al_sym("blk-ref"), b_cold, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bok)
    );
    const auto fwr = xa_air_l_emit1_attrs(
      "ffx",
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sh))),
      al_list(al_list("tag0", true)),
      xa_air_l_open_blk(al_head(bok), nullptr, nullptr, st1)
    );
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(fwr))))),
        nullptr,
        nullptr
      ),
      al_tail(fwr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else if (al_equal(rt_name, "rt_ffi_write_i64")) {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto vr = xa_air_l_emit_ffi_val_guard(
      al_nth(int64_t{2}, vnames),
      nullptr,
      b_cold,
      al_nth(int64_t{3}, gr)
    );
    const auto bo = xa_air_l_emit_ffi_base_off(al_nth(int64_t{1}, gr), al_nth(int64_t{2}, gr), al_tail(vr));
    const auto iv = xa_air_l_emit1(
      "ffi",
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), al_head(vr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_nth(int64_t{2}, bo)
    );
    const auto sts = xa_air_l_emit_0(
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_list(al_sym("var"), al_head(iv))
      ),
      al_tail(iv)
    );
    const auto nr = xa_air_l_emit_nil(sts);
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(nr))))),
        nullptr,
        nullptr
      ),
      al_tail(nr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else if (al_equal(rt_name, "rt_ffi_read_u8")) {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto bo = xa_air_l_emit_ffi_base_off(
      al_nth(int64_t{1}, gr),
      al_nth(int64_t{2}, gr),
      al_nth(int64_t{3}, gr)
    );
    const auto br = xa_air_l_emit1(
      "ffb",
      "i8",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      al_nth(int64_t{2}, bo)
    );
    const auto zr = xa_air_l_emit1(
      "ffz",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(br))),
      al_tail(br)
    );
    const auto sh = xa_air_l_emit1(
      "ffh",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(zr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(zr)
    );
    const auto fwr = xa_air_l_emit1_attrs(
      "ffx",
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(sh))),
      al_list(al_list("tag0", true)),
      al_tail(sh)
    );
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(fwr))))),
        nullptr,
        nullptr
      ),
      al_tail(fwr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  } else {
    const auto gr = xa_air_l_emit_ffi_addr_guard(pv, offv, nullptr, b_cold, st0);
    const auto vr = xa_air_l_emit_ffi_val_guard(
      al_nth(int64_t{2}, vnames),
      true,
      b_cold,
      al_nth(int64_t{3}, gr)
    );
    const auto bo = xa_air_l_emit_ffi_base_off(al_nth(int64_t{1}, gr), al_nth(int64_t{2}, gr), al_tail(vr));
    const auto iv = xa_air_l_emit1(
      "ffi",
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), al_head(vr)), al_list(al_sym("imm-i"), int64_t{3})),
      al_nth(int64_t{2}, bo)
    );
    const auto bv = xa_air_l_emit1(
      "ffb",
      "i8",
      "l.trunc",
      al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), al_head(iv))),
      al_tail(iv)
    );
    const auto sts = xa_air_l_emit_0(
      "l.storex",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), al_nth(int64_t{0}, bo)),
        al_list(al_sym("var"), al_nth(int64_t{1}, bo)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_list(al_sym("var"), al_head(bv))
      ),
      al_tail(bv)
    );
    const auto nr = xa_air_l_emit_nil(sts);
    const auto stf = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), b_join, al_list(al_list(al_sym("var"), al_head(nr))))),
        nullptr,
        nullptr
      ),
      al_tail(nr)
    );
    return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf);
  }
}

/// Finish basic primitives or pass all produced values to the continuation.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_simple(auto tag, auto data, auto vnames, auto kstk, auto st) {
  if (al_eq(tag, al_sym("values"))) {
    const auto in_tail = al_nth(int64_t{0}, data);
    const auto want_mv = al_nth(int64_t{1}, data);
    return xa_air_l_return(al_list(al_sym("mv"), vnames), in_tail, want_mv, kstk, st);
  } else if (al_eq(tag, al_sym("prim-h"))) {
    const auto op = al_nth(int64_t{0}, data);
    const auto r = xa_air_l_emit1("v", "val", op, xa_air_l_map_vars(vnames, nullptr), st);
    const auto st1 = al_if(al_equal(op, "h.vec.new"), [&]() { return xa_vlin_sv_put_vs(al_head(r), int64_t{104}, xa_list_len(vnames), al_tail(r)); }, [&]() { return al_tail(r); });
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      al_nth(int64_t{1}, data),
      al_nth(int64_t{2}, data),
      kstk,
      st1
    );
  } else if (al_eq(tag, al_sym("prim-pair2"))) {
    const auto r1 = xa_air_l_emit1(
      "v",
      "val",
      al_nth(int64_t{0}, data),
      al_list(al_list(al_sym("var"), al_head(vnames))),
      st
    );
    const auto r2 = xa_air_l_emit1(
      "v",
      "val",
      al_nth(int64_t{1}, data),
      al_list(al_list(al_sym("var"), al_head(r1))),
      al_tail(r1)
    );
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r2)),
      al_nth(int64_t{2}, data),
      al_nth(int64_t{3}, data),
      kstk,
      al_tail(r2)
    );
  } else if (al_eq(tag, al_sym("prim-null"))) {
    const auto rc = xa_air_l_emit1(
      "c",
      "b1",
      "h.null?",
      al_list(al_list(al_sym("var"), al_head(vnames))),
      st
    );
    const auto rb = xa_air_l_b1_to_val(al_head(rc), al_tail(rc));
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(rb)),
      al_nth(int64_t{0}, data),
      al_nth(int64_t{1}, data),
      kstk,
      al_tail(rb)
    );
  } else if (al_eq(tag, al_sym("prim-is"))) {
    const auto rc = xa_air_l_emit1(
      "c",
      "b1",
      "h.is",
      al_list(
        al_list(al_sym("imm-kind"), al_nth(int64_t{0}, data)),
        al_list(al_sym("var"), al_head(vnames))
      ),
      st
    );
    const auto rb = xa_air_l_b1_to_val(al_head(rc), al_tail(rc));
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(rb)),
      al_nth(int64_t{1}, data),
      al_nth(int64_t{2}, data),
      kstk,
      al_tail(rb)
    );
  } else if (al_eq(tag, al_sym("val-cmp"))) {
    const auto rc = xa_air_l_emit1(
      "c",
      "b1",
      al_nth(int64_t{0}, data),
      xa_air_l_map_vars(vnames, nullptr),
      st
    );
    const auto rb = xa_air_l_b1_to_val(al_head(rc), al_tail(rc));
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(rb)),
      al_nth(int64_t{1}, data),
      al_nth(int64_t{2}, data),
      kstk,
      al_tail(rb)
    );
  } else {
    return nullptr;
  }
}

/// Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_arith(auto tag, auto data, auto vnames, auto kstk, auto st) {
  if (al_eq(tag, al_sym("prim-add"))) {
    if (al_is_null(vnames)) {
      const auto r = xa_air_l_emit_int(int64_t{0}, st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else if (al_is_null(al_tail(vnames))) {
      const auto rz = xa_air_l_emit_int(int64_t{0}, st);
      const auto r = xa_air_l_emit1(
        "v",
        "val",
        "h.add",
        al_list(al_list(al_sym("var"), al_head(vnames)), al_list(al_sym("var"), al_head(rz))),
        al_tail(rz)
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_fold_arith("h.add", vnames, st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    }
  } else if (al_eq(tag, al_sym("prim-sub"))) {
    if (al_is_null(al_tail(vnames))) {
      const auto rz = xa_air_l_emit_int(int64_t{0}, st);
      const auto r = xa_air_l_emit1(
        "v",
        "val",
        "h.sub",
        al_list(al_list(al_sym("var"), al_head(rz)), al_list(al_sym("var"), al_head(vnames))),
        al_tail(rz)
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_fold_arith("h.sub", vnames, st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    }
  } else if (al_eq(tag, al_sym("prim-mul"))) {
    if (al_is_null(vnames)) {
      const auto r = xa_air_l_emit_int(int64_t{1}, st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else if (al_is_null(al_tail(vnames))) {
      const auto ro = xa_air_l_emit_int(int64_t{1}, st);
      const auto r = xa_air_l_emit1(
        "v",
        "val",
        "h.mul",
        al_list(al_list(al_sym("var"), al_head(vnames)), al_list(al_sym("var"), al_head(ro))),
        al_tail(ro)
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_fold_arith("h.mul", vnames, st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    }
  } else if (al_eq(tag, al_sym("prim-div"))) {
    const auto r = xa_air_l_fold_binop_loop("h.div", al_head(vnames), al_tail(vnames), st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      al_nth(int64_t{0}, data),
      al_nth(int64_t{1}, data),
      kstk,
      al_tail(r)
    );
  } else if (al_eq(tag, al_sym("prim-fxsub"))) {
    if (al_is_null(al_tail(vnames))) {
      const auto rz = xa_air_l_emit_int(int64_t{0}, st);
      const auto r = xa_air_l_emit1(
        "v",
        "val",
        "h.fx.sub",
        al_list(al_list(al_sym("var"), al_head(rz)), al_list(al_sym("var"), al_head(vnames))),
        al_tail(rz)
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_emit1("v", "val", "h.fx.sub", xa_air_l_map_vars(vnames, nullptr), st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    }
  } else {
    return nullptr;
  }
}

/// Collection primitive completion for finished call arguments, building lists, strings, and maps.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_coll(auto tag, auto data, auto vnames, auto kstk, auto st) {
  if (al_eq(tag, al_sym("prim-list"))) {
    if (al_is_null(vnames)) {
      const auto rn = xa_air_l_emit_nil(st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(rn)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(rn)
      );
    } else {
      const auto rn = xa_air_l_emit_nil(st);
      const auto rl = xa_air_l_build_list_loop(al_reverse(vnames), al_head(rn), al_tail(rn));
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(rl)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(rl)
      );
    }
  } else if (al_eq(tag, al_sym("prim-cat"))) {
    if (al_is_null(vnames)) {
      const auto r = xa_air_l_emit_str_const("", st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    } else if (al_is_null(al_tail(vnames))) {
      const auto re = xa_air_l_emit_str_const("", st);
      const auto rc = xa_air_l_emit1(
        "s",
        "val",
        "h.str.cat",
        al_list(al_list(al_sym("var"), al_head(vnames)), al_list(al_sym("var"), al_head(re))),
        al_tail(re)
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(rc)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(rc)
      );
    } else {
      const auto r = xa_air_l_emit1("v", "val", "h.str.cat", xa_air_l_map_vars(vnames, nullptr), st);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{0}, data),
        al_nth(int64_t{1}, data),
        kstk,
        al_tail(r)
      );
    }
  } else if (al_eq(tag, al_sym("prim-map"))) {
    const auto rm = xa_air_l_emit1(
      "m",
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_b_make_map")),
      st
    );
    const auto rp = xa_air_l_build_map_loop(vnames, al_head(rm), al_tail(rm));
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(rp)),
      al_nth(int64_t{0}, data),
      al_nth(int64_t{1}, data),
      kstk,
      al_tail(rp)
    );
  } else {
    return nullptr;
  }
}

/// Foreign and external call completion for finished call arguments, including error traps.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_ffi_ext(auto tag, auto data, auto vnames, auto kstk, auto st) {
  if (al_eq(tag, al_sym("prim-ffi-null-ptr"))) {
    const auto r = xa_air_l_emit_int(int64_t{0}, st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      al_nth(int64_t{0}, data),
      al_nth(int64_t{1}, data),
      kstk,
      al_tail(r)
    );
  } else if (al_eq(tag, al_sym("prim-ffi-ptr-null-p"))) {
    const auto rz = xa_air_l_emit_int(int64_t{0}, st);
    const auto rc = xa_air_l_emit1(
      "c",
      "b1",
      "h.eq",
      al_list(al_list(al_sym("var"), al_head(vnames)), al_list(al_sym("var"), al_head(rz))),
      al_tail(rz)
    );
    const auto rb = xa_air_l_b1_to_val(al_head(rc), al_tail(rc));
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(rb)),
      al_nth(int64_t{0}, data),
      al_nth(int64_t{1}, data),
      kstk,
      al_tail(rb)
    );
  } else if (al_eq(tag, al_sym("call-ext"))) {
    const auto csym = al_nth(int64_t{0}, data);
    const auto params = al_nth(int64_t{1}, data);
    const auto rty = al_nth(int64_t{2}, data);
    const auto in_tail = al_nth(int64_t{3}, data);
    const auto want_mv = al_nth(int64_t{4}, data);
    const auto st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, int64_t{512}));
    const auto mr = xa_air_l_ext_marshal_args(vnames, params, nullptr, int64_t{0}, st0);
    const auto raw_ops = al_nth(int64_t{0}, mr);
    const auto cstr_cnt = al_nth(int64_t{1}, mr);
    const auto st1 = al_nth(int64_t{2}, mr);
    const auto cargs = al_cons(al_list(al_sym("imm-sym"), csym), al_cons(al_list(al_sym("imm-i"), int64_t{0}), raw_ops));
    const auto attrs = al_list(al_list("cap", "ffi"));
    const auto cr = xa_air_l_ext_emit_call(rty, cargs, attrs, st1);
    const auto raw_ret = al_head(cr);
    const auto st2 = xa_air_l_ext_emit_cleanups(cstr_cnt, al_tail(cr));
    const auto ur = xa_air_l_ext_unmarshal_ret(rty, raw_ret, st2);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(ur)), in_tail, want_mv, kstk, al_tail(ur));
  } else if (al_eq(tag, al_sym("prim-error"))) {
    if (al_is_null(vnames)) {
      const auto rm = xa_air_l_emit_str_const("error", st);
      const auto st1 = xa_air_l_close_blk(
        xa_air_mk_term(
          "trap",
          al_list(al_list(al_sym("imm-sym"), "user"), al_list(al_sym("var"), al_head(rm))),
          nullptr,
          nullptr
        ),
        al_tail(rm)
      );
      return xa_air_l_cont(al_list(al_sym("term")), kstk, st1);
    } else {
      const auto st1 = xa_air_l_close_blk(
        xa_air_mk_term(
          "trap",
          al_cons(al_list(al_sym("imm-sym"), "user"), xa_air_l_map_vars(vnames, nullptr)),
          nullptr,
          nullptr
        ),
        st
      );
      return xa_air_l_cont(al_list(al_sym("term")), kstk, st1);
    }
  } else {
    return nullptr;
  }
}

/// Raw struct and element reference completion for finished call arguments, using checked or known offsets.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_raw(auto tag, auto data, auto vnames, auto kstk, auto st) {
  if (al_eq(tag, al_sym("raw-f64-struct"))) {
    const auto r = xa_air_l_emit_raw_f64_struct(al_nth(int64_t{0}, data), vnames, st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      al_nth(int64_t{1}, data),
      al_nth(int64_t{2}, data),
      kstk,
      al_tail(r)
    );
  } else if (al_eq(tag, al_sym("raw-i64-struct"))) {
    const auto r = xa_air_l_emit_raw_i64_struct(al_nth(int64_t{0}, data), vnames, st);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      al_nth(int64_t{1}, data),
      al_nth(int64_t{2}, data),
      kstk,
      al_tail(r)
    );
  } else if (al_eq(tag, al_sym("raw-f64-ref"))) {
    const auto ci = al_nth(int64_t{0}, data);
    if (al_is_int(ci)) {
      const auto r = al_if(al_truthy(al_nth(int64_t{3}, data)), [&]() { return xa_air_l_emit_raw_known_f64_ref(al_nth(int64_t{0}, vnames), ci, st); }, [&]() { return xa_air_l_emit_raw_checked_ref(int64_t{120}, al_nth(int64_t{0}, vnames), ci, st); });
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{1}, data),
        al_nth(int64_t{2}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_emit1(
        "rr",
        "val",
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), "rt_b_vec_ref"), xa_air_l_map_vars(vnames, nullptr)),
        st
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{1}, data),
        al_nth(int64_t{2}, data),
        kstk,
        al_tail(r)
      );
    }
  } else if (al_eq(tag, al_sym("raw-i64-ref"))) {
    const auto ci = al_nth(int64_t{0}, data);
    if (al_is_int(ci)) {
      const auto r = al_if(al_truthy(al_nth(int64_t{3}, data)), [&]() { return xa_air_l_emit_raw_known_i64_ref(al_nth(int64_t{0}, vnames), ci, st); }, [&]() { return xa_air_l_emit_raw_checked_ref(int64_t{152}, al_nth(int64_t{0}, vnames), ci, st); });
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{1}, data),
        al_nth(int64_t{2}, data),
        kstk,
        al_tail(r)
      );
    } else {
      const auto r = xa_air_l_emit1(
        "rr",
        "val",
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), "rt_b_vec_ref"), xa_air_l_map_vars(vnames, nullptr)),
        st
      );
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(r)),
        al_nth(int64_t{1}, data),
        al_nth(int64_t{2}, data),
        kstk,
        al_tail(r)
      );
    }
  } else {
    return nullptr;
  }
}

/// True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`.
// local
[[nodiscard]] AlVal xa_air_l_ext_bytes_nogc_rt_p(auto rt_name) {
  return (al_equal(rt_name, "rt_ext_bytes_len") ||
    al_equal(rt_name, "rt_ext_bytes_u8_at") ||
    al_equal(rt_name, "rt_ext_bytes_u16_at") ||
    al_equal(rt_name, "rt_ext_bytes_u32_at") ||
    al_equal(rt_name, "rt_ext_bytes_eq") ||
    al_equal(rt_name, "rt_ext_bytes_eq_str_at") ||
    al_equal(rt_name, "rt_ext_bytes_cmp_str_range") ||
    al_equal(rt_name, "rt_ext_bytes_crc32c") ||
    al_equal(rt_name, "rt_mut_bytes_len") ||
    al_equal(rt_name, "rt_mut_bytes_u8_at") ||
    al_equal(rt_name, "rt_mut_bytes_u16_at") ||
    al_equal(rt_name, "rt_mut_bytes_u32_at") ||
    al_equal(rt_name, "rt_mut_bytes_set_u8") ||
    al_equal(rt_name, "rt_mut_bytes_set_u16") ||
    al_equal(rt_name, "rt_mut_bytes_set_u32") ||
    al_equal(rt_name, "rt_mut_bytes_set_i64") ||
    al_equal(rt_name, "rt_mut_bytes_fill") ||
    al_equal(rt_name, "rt_mut_bytes_copy_from") ||
    al_equal(rt_name, "rt_mut_bytes_swizzle4") ||
    al_equal(rt_name, "rt_mut_bytes_color_conv") ||
    al_equal(rt_name, "rt_mut_bytes_png_unfilter") ||
    al_equal(rt_name, "rt_mut_bytes_yuv420_to_rgba"));
}

/// Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_call_rt(auto data, auto vnames, auto kstk, auto st) {
  const auto rt_name = al_nth(int64_t{0}, data);
  const auto cap = al_nth(int64_t{1}, data);
  const auto in_tail = al_nth(int64_t{2}, data);
  const auto want_mv = al_nth(int64_t{3}, data);
  const auto xattrs0 = xa_air_l_nth_or_nil(data, int64_t{4});
  const auto xattrs = al_if(al_truthy(xa_air_l_ext_bytes_nogc_rt_p(rt_name)), [&]() { return al_cons(al_list("nogc", true), xattrs0); }, [&]() { return xattrs0; });
  const auto attrs = al_if(al_is_null(cap), [&]() { return xattrs; }, [&]() { return al_cons(al_list("cap", cap), xattrs); });
  const auto st1 = al_if(al_is_null(cap), [&]() { return st; }, [&]() { return xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)); });
  const auto mv_rt_p = (al_equal(rt_name, "rt_b_apply") ||
    al_equal(rt_name, "rt_b_funcall") ||
    al_equal(rt_name, "rt_ffi_f64_dot_norm_ptr"));
  const auto rcnt = xa_air_l_st_retcnt(st1);
  const auto eff_mv0 = al_if((al_truthy(in_tail) && (xa_air_l_retcnt_capacity(rcnt) > want_mv)), [&]() { return xa_air_l_retcnt_capacity(rcnt); }, [&]() { return want_mv; });
  const auto eff_mv = al_if((al_equal(rt_name, "rt_ffi_f64_dot_norm_ptr") && (eff_mv0 < int64_t{2})), [&]() { return int64_t{2}; }, [&]() { return eff_mv0; });
  const auto call_args = al_cons(al_list(al_sym("imm-sym"), rt_name), xa_air_l_map_vars(vnames, nullptr));
  const auto tg = xa_air_l_tail_retguard_kind(st1);
  const auto tg_ok = (al_is_null(tg) || al_is_str(tg));
  if (al_equal(rt_name, "rt_ffi_ext_bytes_wrap") &&
    al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1)))) {
    return xa_air_l_cont(
      al_list(al_sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"),
      kstk,
      st1
    );
  } else if (al_equal(rt_name, "rt_b_funcall") &&
    al_is_pair(vnames) &&
    (xa_list_len(al_tail(vnames)) > int64_t{1030})) {
    return xa_air_l_cont(al_list(al_sym("err"), "Too many call arguments (max 1030)"), kstk, st1);
  } else if (al_equal(rt_name, "rt_b_funcall") &&
    al_is_pair(vnames) &&
    al_truthy(in_tail) &&
    al_truthy(tg_ok) &&
    (xa_air_l_st_adepth(st1) == int64_t{0}) &&
    al_is_null(xa_air_l_st_cstack(st1))) {
    const auto a0 = al_if(al_is_null(cap), [&]() { return al_list(al_list("pure", true)); }, [&]() { return nullptr; });
    const auto a1 = al_if(al_is_str(tg), [&]() { return al_cons(al_list("ret-guard", tg), a0); }, [&]() { return a0; });
    const auto st2 = xa_air_l_close_blk(
      xa_air_mk_term("tailcall.clo", xa_air_l_map_vars(vnames, nullptr), nullptr, a1),
      st1
    );
    return xa_air_l_cont(al_list(al_sym("term")), kstk, st2);
  } else if (al_truthy(mv_rt_p) &&
    al_truthy(in_tail) &&
    al_truthy(tg_ok) &&
    (xa_air_l_st_adepth(st1) == int64_t{0}) &&
    al_is_null(xa_air_l_st_cstack(st1))) {
    const auto a1 = al_if(al_is_str(tg), [&]() { return al_cons(al_list("ret-guard", tg), attrs); }, [&]() { return attrs; });
    const auto st2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.rt", call_args, nullptr, a1), st1);
    return xa_air_l_cont(al_list(al_sym("term")), kstk, st2);
  } else if (al_truthy(mv_rt_p) && (eff_mv > int64_t{8})) {
    return xa_air_l_cont(
      al_list(al_sym("err"), "air-lower: call.rt exceeds max 8 return values"),
      kstk,
      st1
    );
  } else if (al_truthy(mv_rt_p) && (eff_mv > int64_t{1})) {
    const auto r = xa_air_l_emit_mv("r", eff_mv, "call.rt", call_args, attrs, st1);
    return xa_air_l_return(
      al_list(al_sym("mv"), al_head(r), nullptr, "call"),
      in_tail,
      want_mv,
      kstk,
      al_tail(r)
    );
  } else if (al_truthy(xa_air_l_ffi_inline_p(rt_name)) &&
    (!(al_equal(rt_name, "rt_ffi_ptr_add") &&
      al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1)))))) {
    const auto r = xa_air_l_emit_ffi_scalar(rt_name, vnames, st1);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else {
    const auto svr = xa_vlin_sv_try_call_rt(rt_name, vnames, st1);
    if (!al_is_null(svr)) {
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(svr)),
        in_tail,
        want_mv,
        kstk,
        al_tail(svr)
      );
    } else {
      const auto r = xa_air_l_emit1_attrs("r", "val", "call.rt", call_args, attrs, st1);
      const auto st2 = xa_vlin_sv_note_rt_res(rt_name, vnames, al_head(r), al_tail(r));
      return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, st2);
    }
  }
}

/// Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_call_fn(auto data, auto vnames, auto kstk, auto st) {
  const auto fname = al_nth(int64_t{0}, data);
  const auto retcnt = al_nth(int64_t{1}, data);
  const auto fcaps = al_nth(int64_t{2}, data);
  const auto in_tail = al_nth(int64_t{3}, data);
  const auto want_mv = al_nth(int64_t{4}, data);
  const auto callee_rg = al_nth(int64_t{5}, data);
  const auto rcc = al_nth(int64_t{7}, data);
  const auto st00 = xa_air_l_st_add_cap(st, fcaps);
  const auto eff_tail = al_and(
    in_tail,
    [&]() -> AlVal {
      return ((xa_air_l_st_adepth(st00) == int64_t{0}) && al_is_null(xa_air_l_st_cstack(st00)));
    }
  );
  const auto has_rg = (!(al_truthy(xa_air_l_ret_guards_covered_p(xa_air_l_st_retguards(st00), callee_rg))));
  const auto self_tgt = xa_air_l_st_selftgt(st00);
  const auto self_p = al_and(
    eff_tail,
    [&]() -> AlVal {
      return (al_equal(fname, xa_air_l_st_fn(st00)) && (xa_list_len(vnames) == xa_air_l_st_arity(st00)));
    }
  );
  const auto cvr = al_if((al_is_null(rcc) || al_truthy(self_p)), [&]() { return al_cons(xa_air_l_map_vars(vnames, nullptr), st00); }, [&]() { return xa_air_l_rcc_conv_args(vnames, al_head(rcc), st00, nullptr); });
  const auto vargs = al_head(cvr);
  const auto st0 = al_tail(cvr);
  const auto callee_rty = al_if(al_is_null(rcc), [&]() { return "val"; }, [&]() { return al_tail(rcc); });
  const auto rty_ok = al_equal(callee_rty, xa_air_l_rcc_cur_rty(st0));
  const auto tg = xa_air_l_tail_retguard_kind(st0);
  const auto bm = xa_bor_utbl_bmask(
    xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st0)),
    xa_air_l_nth_or_nil(xa_air_l_st_fbip(st0), int64_t{5})
  );
  const auto battrs = al_if((bm > int64_t{0}), [&]() { return al_list(al_list("bmask", bm)); }, [&]() { return nullptr; });
  if (xa_list_len(vnames) > int64_t{1030}) {
    return xa_air_l_cont(al_list(al_sym("err"), "Too many call arguments (max 1030)"), kstk, st0);
  } else if (retcnt > int64_t{8}) {
    return xa_air_l_cont(
      al_list(
        al_sym("err"),
        al_cat("air-lower: call exceeds max 8 return values calling ", fname)
      ),
      kstk,
      st0
    );
  } else if (al_truthy(self_p)) {
    const auto pguards = xa_air_l_st_pguards(st0);
    const auto pgr = al_if(al_is_null(pguards), [&]() { return al_cons(vnames, st0); }, [&]() { return xa_air_l_apply_pguards_loop(vnames, pguards, st0, nullptr); });
    const auto sr = al_if(al_is_null(rcc), [&]() { return al_cons(xa_air_l_map_vars(al_head(pgr), nullptr), al_tail(pgr)); }, [&]() { return xa_air_l_rcc_conv_args(al_head(pgr), al_head(rcc), al_tail(pgr), nullptr); });
    const auto cvargs = al_head(sr);
    return xa_air_l_cont(
      al_list(al_sym("term")),
      kstk,
      xa_air_l_s1_self_jump(vnames, cvargs, self_tgt, al_tail(sr))
    );
  } else if (al_is_pair(xa_air_l_nth_or_nil(data, int64_t{8})) &&
    (retcnt == int64_t{1}) &&
    al_is_null(rcc) &&
    (xa_list_len(vnames) == int64_t{1})) {
    const auto r = xa_air_l_emit_sacc_inline(
      fname,
      xa_air_l_nth_or_nil(data, int64_t{8}),
      al_head(vnames),
      st0
    );
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if ((retcnt == int64_t{1}) &&
    al_is_null(rcc) &&
    (xa_list_len(vnames) == int64_t{3}) &&
    al_truthy(xa_air_l_std_getor_call_p(fname, xa_air_l_st_fnsigs(st0)))) {
    const auto r = xa_air_l_emit1_attrs(
      "r",
      "val",
      "call",
      al_cons(al_list(al_sym("imm-sym"), fname), vargs),
      al_list(al_list("std-getor", true)),
      st0
    );
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  } else if (al_truthy(eff_tail) &&
    (!al_truthy(has_rg)) &&
    al_truthy(rty_ok) &&
    ((retcnt == xa_air_l_st_retcnt(st0)) ||
      ((retcnt >= int64_t{0}) &&
        ((xa_air_l_st_retcnt(st0) < int64_t{0}) || (retcnt <= xa_air_l_st_retcnt(st0)))))) {
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "tailcall",
        al_cons(al_list(al_sym("imm-sym"), fname), vargs),
        nullptr,
        nullptr
      ),
      st0
    );
    return xa_air_l_cont(al_list(al_sym("term")), kstk, st1);
  } else if (al_truthy(eff_tail) && al_is_str(tg) && al_truthy(rty_ok)) {
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "tailcall",
        al_cons(al_list(al_sym("imm-sym"), fname), vargs),
        nullptr,
        al_list(al_list("ret-guard", tg))
      ),
      st0
    );
    return xa_air_l_cont(al_list(al_sym("term")), kstk, st1);
  } else if (retcnt == int64_t{0}) {
    const auto st1 = [&]() -> AlVal {
      if (al_list_empty(battrs)) {
        return xa_air_l_emit_0("call", al_cons(al_list(al_sym("imm-sym"), fname), vargs), st0);
      } else {
        return xa_air_l_emit_inst(
          xa_air_mk_inst(
            nullptr,
            "call",
            al_cons(al_list(al_sym("imm-sym"), fname), vargs),
            nullptr,
            nullptr,
            battrs
          ),
          st0
        );
      }
    }();
    return xa_air_l_return(al_list(al_sym("mv"), nullptr), in_tail, want_mv, kstk, st1);
  } else if ((retcnt == int64_t{1}) && al_equal(callee_rty, "f64")) {
    const auto r = xa_air_l_emit1_attrs(
      "rf",
      "f64",
      "call",
      al_cons(al_list(al_sym("imm-sym"), fname), vargs),
      battrs,
      st0
    );
    const auto b = xa_air_l_emit1_facts(
      "r",
      "val",
      "h.f64.box",
      al_list(al_list(al_sym("var"), al_head(r))),
      al_list(al_list("kind", "f64")),
      al_tail(r)
    );
    return xa_air_l_return(al_list(al_sym("ok"), al_head(b)), in_tail, want_mv, kstk, al_tail(b));
  } else if (retcnt == int64_t{1}) {
    const auto rg0 = al_if((al_is_pair(callee_rg) && al_is_null(al_tail(callee_rg))), [&]() { return al_head(callee_rg); }, [&]() { return nullptr; });
    const auto r = xa_air_l_emit_call1_attrs(fname, vargs, rg0, battrs, st0);
    return xa_air_l_return(
      al_list(al_sym("ok"), al_head(r)),
      in_tail,
      want_mv,
      kstk,
      xa_vlin_sv_note_retguard(
        al_head(r),
        rg0,
        xa_air_l_sacc_note(al_head(r), rg0, al_tail(r))
      )
    );
  } else {
    const auto r = xa_air_l_emit_mv(
      "r",
      xa_air_l_retcnt_capacity(retcnt),
      "call",
      al_cons(al_list(al_sym("imm-sym"), fname), vargs),
      al_if((al_truthy(al_nth(int64_t{6}, data)) && (retcnt >= int64_t{2})), [&]() { return al_cons(al_list("mv-exact", true), battrs); }, [&]() { return battrs; }),
      st0
    );
    return xa_air_l_return(
      al_list(
        al_sym("mv"),
        al_head(r),
        nullptr,
        al_if((retcnt < int64_t{0}), [&]() { return "call"; }, [&]() { return nullptr; })
      ),
      in_tail,
      want_mv,
      kstk,
      al_tail(r)
    );
  }
}

/// Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil.
[[nodiscard]] AlVal xa_air_l_retguard_fact(auto rg0) {
  if (al_is_str(rg0)) {
    if (al_equal(rg0, "fix")) {
      return "fix";
    } else if (al_truthy(xa_air_l_gk_int_p(rg0))) {
      return nullptr;
    } else if (!al_is_null(xa_air_kind_info(rg0))) {
      return al_list("kind", rg0);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(rg0)) {
    if (al_eq(al_head(rg0), al_sym("tup")) ||
      al_eq(al_head(rg0), al_sym("struct")) ||
      al_eq(al_head(rg0), al_sym("adt")) ||
      al_eq(al_head(rg0), al_sym("pvec"))) {
      return al_list("kind", "vec");
    } else if (al_eq(al_head(rg0), al_sym("tvec"))) {
      return al_list("kind", al_nth(int64_t{1}, rg0));
    } else if (al_truthy(xa_air_l_gk_rec_p(rg0))) {
      return al_list("kind", "map");
    } else if (al_eq(al_head(rg0), al_sym("raw-f64-struct"))) {
      return al_list("kind", "raw-f64-struct");
    } else if (al_eq(al_head(rg0), al_sym("raw-i64-struct"))) {
      return al_list("kind", "raw-i64-struct");
    } else if (al_truthy(xa_air_l_gk_symlit_p(rg0)) ||
      (al_truthy(xa_air_l_gk_or_p(rg0)) && al_truthy(xa_air_l_cw_all_symlit_p(al_tail(rg0))))) {
      return al_list("kind", "symbol");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`.
[[nodiscard]] AlVal xa_air_l_emit_call1_attrs(auto fname, auto vargs, auto rg0, auto attrs, auto st) {
  const auto rfact = xa_air_l_retguard_fact(rg0);
  const auto cargs = al_cons(al_list(al_sym("imm-sym"), fname), vargs);
  if (al_is_null(attrs)) {
    if (al_is_null(rfact)) {
      return xa_air_l_emit1("r", "val", "call", cargs, st);
    } else {
      return xa_air_l_emit1_facts("r", "val", "call", cargs, al_list(rfact), st);
    }
  } else if (al_is_null(rfact)) {
    return xa_air_l_emit1_attrs("r", "val", "call", cargs, attrs, st);
  } else {
    const auto vr = xa_air_l_fresh_val_loop("r", xa_air_l_st_vid(st), xa_air_l_st_used(st));
    const auto vn = al_head(vr);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, "val")),
      "call",
      cargs,
      al_list(rfact),
      nullptr,
      attrs
    );
    return al_cons(vn, xa_air_l_st_set_vid_inst(st, al_tail(vr), ins));
  }
}

/// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves.
[[nodiscard]] AlVal xa_air_l_emit_call1(auto fname, auto vargs, auto rg0, auto st) {
  return xa_air_l_emit_call1_attrs(fname, vargs, rg0, nullptr, st);
}

/// Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`.
[[nodiscard]] AlVal xa_air_l_sacc_key(auto v) {
  return al_cat(v, " st");
}

/// Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
/// accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
[[nodiscard]] AlVal xa_air_l_sacc_note(auto v, auto rg0, auto st) {
  if (al_is_str(v) && al_is_pair(rg0) && al_eq(al_head(rg0), al_sym("struct"))) {
    const auto km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
    return xa_air_l_st_set_fbip_at(
      st,
      int64_t{2},
      xa_sb_put(
        xa_air_l_sacc_key(v),
        al_cons(al_nth(int64_t{1}, rg0), al_nth(int64_t{2}, rg0)),
        al_if(al_is_null(km), [&]() { return AlMap{}; }, [&]() { return km; })
      )
    );
  } else {
    return st;
  }
}

/// True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function.
[[nodiscard]] AlVal xa_air_l_sacc_proven_p(auto v, auto nf, auto tag, auto st) {
  const auto km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
  const auto hit = al_if((al_is_null(km) || (!al_is_str(v))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(xa_air_l_sacc_key(v), km); });
  return (al_is_pair(hit) && al_equal(al_head(hit), nf) && al_equal(al_tail(hit), tag));
}

/// Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
/// proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
[[nodiscard]] AlVal xa_air_l_sacc_refine_field(auto v, auto rg0, auto st) {
  const auto f = xa_air_l_retguard_fact(rg0);
  if (al_is_null(f)) {
    return al_cons(v, st);
  } else {
    return xa_air_l_emit1(
      "sarf",
      "val",
      "h.refine",
      al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-fact"), f)),
      st
    );
  }
}

/// Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
/// leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
[[nodiscard]] AlVal xa_air_l_sacc_load(auto obj, auto k, auto st) {
  const auto bf = xa_air_l_fresh_blk("safl_", st);
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(bf);
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_head(bf), nullptr)),
        nullptr,
        nullptr
      ),
      _x_th_1
    );
    return xa_air_l_open_blk(al_head(bf), nullptr, nullptr, _x_th_2);
  }();
  const auto rr = xa_air_l_emit1(
    "sar",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), obj),
      al_list(al_sym("imm-fact"), al_list("kind", "vec"))
    ),
    st1
  );
  return xa_air_l_emit1(
    "saf",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(rr)),
      al_list(al_sym("imm-i"), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, k)))
    ),
    al_tail(rr)
  );
}

/// Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
/// own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
[[nodiscard]] AlVal xa_air_l_emit_sacc_proven(auto k, auto rg0, auto obj, auto st) {
  const auto fr = xa_air_l_sacc_load(obj, k, st);
  const auto gr = al_if(al_is_null(rg0), [&]() { return fr; }, [&]() { return xa_air_l_emit_one_retguard_nonopt(al_head(fr), rg0, al_tail(fr)); });
  return al_cons(al_head(gr), xa_air_l_sacc_note(al_head(gr), rg0, al_tail(gr)));
}

/// Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
/// return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
/// Returns `(result . st)`.
[[nodiscard]] AlVal xa_air_l_emit_sacc_checked(auto fname, auto k, auto nf, auto tag, auto rg0, auto obj, auto st) {
  const auto bfld = xa_air_l_fresh_blk("sash_", st);
  const auto bok = xa_air_l_fresh_blk("saok_", al_tail(bfld));
  const auto bslow = xa_air_l_fresh_blk("sasl_", al_tail(bok));
  const auto bj = xa_air_l_fresh_blk("saj_", al_tail(bslow));
  const auto sr = xa_air_l_emit_struct_retguard(
    obj,
    al_list(al_sym("struct"), nf, tag),
    al_head(bfld),
    al_head(bslow),
    al_tail(bj)
  );
  const auto fr = xa_air_l_sacc_load(
    al_head(sr),
    k,
    xa_air_l_open_blk(al_head(bfld), nullptr, nullptr, al_tail(sr))
  );
  const auto gr = al_if(al_is_null(rg0), [&]() { return xa_air_l_emit_guard_jump(al_head(fr), al_head(bok), al_tail(fr)); }, [&]() { return xa_air_l_emit_guard_test_br(al_head(fr), rg0, al_head(bok), al_head(bslow), al_tail(fr)); });
  const auto vr = xa_air_l_sacc_refine_field(
    al_head(fr),
    rg0,
    xa_air_l_open_blk(al_head(bok), nullptr, nullptr, al_tail(gr))
  );
  const auto st1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(vr))))),
      nullptr,
      nullptr
    ),
    al_tail(vr)
  );
  const auto cr = xa_air_l_emit_call1(
    fname,
    al_list(al_list(al_sym("var"), obj)),
    rg0,
    xa_air_l_open_blk(al_head(bslow), nullptr, al_list("cold"), st1)
  );
  const auto st2 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(cr))))),
      nullptr,
      nullptr
    ),
    al_tail(cr)
  );
  const auto resr = xa_air_l_fresh_val("sav_", st2);
  const auto st3 = xa_air_l_open_blk(
    al_head(bj),
    al_list(al_list(al_head(resr), "val", nullptr)),
    nullptr,
    al_tail(resr)
  );
  return al_cons(al_head(resr), xa_air_l_sacc_note(al_head(resr), rg0, st3));
}

/// Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
/// skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
[[nodiscard]] AlVal xa_air_l_emit_sacc_inline(auto fname, auto sacc, auto obj, auto st) {
  const auto k = al_nth(int64_t{0}, sacc);
  const auto nf = al_nth(int64_t{1}, sacc);
  const auto tag = al_nth(int64_t{2}, sacc);
  const auto rgs = al_nth(int64_t{3}, sacc);
  const auto rg0 = al_if(al_is_pair(rgs), [&]() { return al_head(rgs); }, [&]() { return nullptr; });
  if (al_truthy(xa_air_l_sacc_proven_p(obj, nf, tag, st))) {
    return xa_air_l_emit_sacc_proven(k, rg0, obj, st);
  } else {
    return xa_air_l_emit_sacc_checked(fname, k, nf, tag, rg0, obj, st);
  }
}

/// Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission.
// local
[[nodiscard]] AlVal xa_air_l_finish_args_call_clo(auto data, auto vnames, auto kstk, auto st) {
  const auto in_tail = al_nth(int64_t{0}, data);
  const auto want_mv = al_nth(int64_t{1}, data);
  const auto pure_ok = xa_air_l_pure_clo_ok_p(st);
  const auto st0 = al_if(al_truthy(pure_ok), [&]() { return st; }, [&]() { return xa_air_l_st_add_cap(st, int64_t{256}); });
  const auto eff_tail = al_and(
    in_tail,
    [&]() -> AlVal {
      return ((xa_air_l_st_adepth(st0) == int64_t{0}) && al_is_null(xa_air_l_st_cstack(st0)));
    }
  );
  const auto tg = xa_air_l_tail_retguard_kind(st0);
  const auto vargs = xa_air_l_map_vars(vnames, nullptr);
  const auto cattrs = xa_air_l_clo_call_attrs(st0);
  if (al_is_pair(vnames) && (xa_list_len(al_tail(vnames)) > int64_t{1030})) {
    return xa_air_l_cont(al_list(al_sym("err"), "Too many call arguments (max 1030)"), kstk, st0);
  } else if (want_mv > int64_t{8}) {
    return xa_air_l_cont(
      al_list(al_sym("err"), "air-lower: h.mv.call exceeds max 8 return values"),
      kstk,
      st0
    );
  } else if (al_truthy(eff_tail) && (al_is_null(tg) || al_is_str(tg))) {
    const auto tattrs = al_if(al_is_str(tg), [&]() { return al_cons(al_list("ret-guard", tg), cattrs); }, [&]() { return cattrs; });
    const auto st1 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", vargs, nullptr, tattrs), st0);
    return xa_air_l_cont(al_list(al_sym("term")), kstk, st1);
  } else if (want_mv > int64_t{1}) {
    const auto r = xa_air_l_emit_mv("r", want_mv, "h.mv.call", vargs, cattrs, st0);
    return xa_air_l_return(
      al_list(al_sym("mv"), al_head(r), nullptr, "call"),
      in_tail,
      want_mv,
      kstk,
      al_tail(r)
    );
  } else {
    const auto r = xa_air_l_emit1_attrs("r", "val", "call.clo", vargs, cattrs, st0);
    return xa_air_l_return(al_list(al_sym("ok"), al_head(r)), in_tail, want_mv, kstk, al_tail(r));
  }
}

/// Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
/// call, or closure call after all arguments are evaluated.
[[nodiscard]] AlVal xa_air_l_finish_args(auto tag, auto data, auto vnames, [[maybe_unused]] auto env, auto kstk, auto st) {
  if (al_eq(tag, al_sym("values")) ||
    al_eq(tag, al_sym("prim-h")) ||
    al_eq(tag, al_sym("prim-pair2")) ||
    al_eq(tag, al_sym("prim-null")) ||
    al_eq(tag, al_sym("prim-is")) ||
    al_eq(tag, al_sym("val-cmp"))) {
    return xa_air_l_finish_args_simple(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("prim-add")) ||
    al_eq(tag, al_sym("prim-sub")) ||
    al_eq(tag, al_sym("prim-mul")) ||
    al_eq(tag, al_sym("prim-div")) ||
    al_eq(tag, al_sym("prim-fxsub"))) {
    return xa_air_l_finish_args_arith(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("prim-list")) ||
    al_eq(tag, al_sym("prim-cat")) ||
    al_eq(tag, al_sym("prim-map"))) {
    return xa_air_l_finish_args_coll(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("prim-call-rt"))) {
    return xa_air_l_finish_args_call_rt(data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("prim-ffi-null-ptr")) ||
    al_eq(tag, al_sym("prim-ffi-ptr-null-p")) ||
    al_eq(tag, al_sym("call-ext")) ||
    al_eq(tag, al_sym("prim-error"))) {
    return xa_air_l_finish_args_ffi_ext(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("raw-f64-struct")) ||
    al_eq(tag, al_sym("raw-i64-struct")) ||
    al_eq(tag, al_sym("raw-f64-ref")) ||
    al_eq(tag, al_sym("raw-i64-ref"))) {
    return xa_air_l_finish_args_raw(tag, data, vnames, kstk, st);
  } else if (al_eq(tag, al_sym("call-fn"))) {
    return xa_air_l_finish_args_call_fn(data, vnames, kstk, st);
  } else {
    return xa_air_l_finish_args_call_clo(data, vnames, kstk, st);
  }
}

/// Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
/// trailing values (used by `->>`).
[[nodiscard]] AlVal xa_air_l_eval_args_last(auto exprs, auto last_vs, auto env, auto tag, auto data, auto kstk, auto st) {
  if (al_is_null(exprs)) {
    return xa_air_l_finish_args(tag, data, last_vs, env, kstk, st);
  } else {
    return xa_air_l_eval(
      al_head(exprs),
      env,
      nullptr,
      int64_t{1},
      al_cons(al_list(al_sym("args-next"), al_tail(exprs), env, nullptr, tag, data, last_vs), kstk),
      st
    );
  }
}

/// Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`.
[[nodiscard]] AlVal xa_air_l_eval_args(auto exprs, auto env, auto tag, auto data, auto kstk, auto st) {
  return xa_air_l_eval_args_last(exprs, nullptr, env, tag, data, kstk, st);
}

/// Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
/// function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
[[nodiscard]] AlVal xa_air_l_direct_callee_sym_p(auto s, auto env, auto fn_sigs) {
  if ((!al_is_sym(s)) || al_eq(s, true)) {
    return nullptr;
  } else {
    const auto raw = al_str(s);
    const auto is_alias = xa_bi_alias_p(raw);
    const auto nm = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(raw); }, [&]() { return raw; });
    if (al_truthy(is_alias)) {
      return al_and(
        xa_air_l_builtin_sym_p(nm),
        [&]() -> AlVal {
          return al_is_null(xa_fncap_ho_kind(nm));
        }
      );
    } else if (al_truthy(xa_sb_has_p(nm, env))) {
      return nullptr;
    } else if (al_truthy(xa_sb_has_p(nm, fn_sigs))) {
      return true;
    } else if (al_truthy(xa_air_l_builtin_sym_p(nm))) {
      return al_is_null(xa_fncap_ho_kind(nm));
    } else {
      return nullptr;
    }
  }
}

/// Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
/// `lambda` whose capabilities are checked directly on its `h.clo.new`.
[[nodiscard]] AlVal xa_air_l_direct_callee_p(auto s, auto env, auto fn_sigs) {
  return al_or(
    xa_air_l_direct_callee_sym_p(s, env, fn_sigs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(s),
        [&]() -> AlVal {
          return al_and(
            xa_air_proper_list_p(s),
            [&]() -> AlVal {
              return al_and(
                xa_air_l_sym_eq(al_head(s), "lambda"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(s)),
                    [&]() -> AlVal {
                      return xa_air_l_kw_free_p("lambda", env, fn_sigs);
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

/// Format a compile-time call arity mismatch error.
[[nodiscard]] AlVal xa_air_l_arity_err(auto name, auto lo, auto hi, auto argc) {
  return xa_air_err(
    al_cat("Arity mismatch: ", al_cat(name, al_cat(" expects ", al_cat([&]() -> AlVal {
      if (lo == hi) {
        return al_cat(al_str(lo), ((lo == int64_t{1}) ? " argument" : " arguments"));
      } else if (hi < int64_t{0}) {
        return al_cat("at least ", al_cat(al_str(lo), ((lo == int64_t{1}) ? " argument" : " arguments")));
      } else {
        return al_cat(al_str(lo), al_cat(" to ", al_cat(al_str(hi), " arguments")));
      }
    }(), al_cat(", got ", al_str(argc))))))
  );
}

/// Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call.
[[nodiscard]] AlVal xa_air_l_plan_builtin_opts(auto fn_name, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto pure_clo_ok) {
  if (al_equal(fn_name, "not") || al_equal(fn_name, "null")) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{1}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-null"), al_list(in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_pred_kind(fn_name))) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{1}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-is"), al_list(xa_air_l_pred_kind(fn_name), in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_cmp_op(fn_name))) {
    if (!(argc == int64_t{2})) {
      return xa_air_l_arity_err(fn_name, int64_t{2}, int64_t{2}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("val-cmp"), al_list(xa_air_l_cmp_op(fn_name), in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "+")) {
    return xa_air_ok(al_list(al_sym("prim-add"), al_list(in_tail, want_mv)));
  } else if (al_equal(fn_name, "-")) {
    if (argc == int64_t{0}) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{-1}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-sub"), al_list(in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "*")) {
    return xa_air_ok(al_list(al_sym("prim-mul"), al_list(in_tail, want_mv)));
  } else if (al_equal(fn_name, "/")) {
    if (!(argc == int64_t{2})) {
      return xa_air_l_arity_err(fn_name, int64_t{2}, int64_t{2}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-div"), al_list(in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "fx-")) {
    if ((argc < int64_t{1}) || (argc > int64_t{2})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{2}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-fxsub"), al_list(in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_unary_h_op(fn_name))) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{1}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-h"), al_list(xa_air_l_unary_h_op(fn_name), in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_compound_pair_ops(fn_name))) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{1}, argc);
    } else {
      const auto ops = xa_air_l_compound_pair_ops(fn_name);
      return xa_air_ok(al_list(al_sym("prim-pair2"), al_list(al_head(ops), al_tail(ops), in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_binary_h_op(fn_name))) {
    if (!(argc == int64_t{2})) {
      return xa_air_l_arity_err(fn_name, int64_t{2}, int64_t{2}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-h"), al_list(xa_air_l_binary_h_op(fn_name), in_tail, want_mv)));
    }
  } else if (!al_is_null(xa_air_l_ternary_h_op(fn_name))) {
    if (!(argc == int64_t{3})) {
      return xa_air_l_arity_err(fn_name, int64_t{3}, int64_t{3}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-h"), al_list(xa_air_l_ternary_h_op(fn_name), in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "list")) {
    return xa_air_ok(al_list(al_sym("prim-list"), al_list(in_tail, want_mv)));
  } else if (al_equal(fn_name, "vec")) {
    return xa_air_ok(al_list(al_sym("prim-h"), al_list("h.vec.new", in_tail, want_mv)));
  } else if (al_equal(fn_name, "cat") || al_equal(fn_name, "string-append")) {
    return xa_air_ok(al_list(al_sym("prim-cat"), al_list(in_tail, want_mv)));
  } else if (al_equal(fn_name, "map")) {
    if (!(al_mod(argc, int64_t{2}) == int64_t{0})) {
      return xa_air_err("air-lower: map literal requires even number of args");
    } else {
      return xa_air_ok(al_list(al_sym("prim-map"), al_list(in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "ffi-null-ptr")) {
    if (!(argc == int64_t{0})) {
      return xa_air_l_arity_err(fn_name, int64_t{0}, int64_t{0}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-ffi-null-ptr"), al_list(in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "ffi-ptr-null?")) {
    if (!(argc == int64_t{1})) {
      return xa_air_l_arity_err(fn_name, int64_t{1}, int64_t{1}, argc);
    } else {
      return xa_air_ok(al_list(al_sym("prim-ffi-ptr-null-p"), al_list(in_tail, want_mv)));
    }
  } else if (al_equal(fn_name, "error") || al_equal(fn_name, "__xa_contract_fail")) {
    return xa_air_ok(al_list(al_sym("prim-error"), nullptr));
  } else if (!al_is_null(xa_air_l_rt_builtin(fn_name))) {
    const auto bi = xa_air_l_rt_builtin(fn_name);
    const auto mn = al_nth(int64_t{0}, bi);
    const auto mx = al_nth(int64_t{1}, bi);
    const auto rtn = al_nth(int64_t{2}, bi);
    const auto cap0 = al_if(al_truthy(xa_op_stdio_fd_call_p(fn_name, args)), [&]() { return "io"; }, [&]() { return al_nth(int64_t{3}, bi); });
    const auto cap = [&]() -> AlVal {
      if (al_equal(cap0, "dyn") &&
        (al_truthy(pure_clo_ok) ||
          (al_is_pair(args) && al_truthy(xa_air_l_direct_callee_p(al_head(args), env, fn_sigs))))) {
        return nullptr;
      } else {
        return cap0;
      }
    }();
    if ((argc < mn) || ((mx >= int64_t{0}) && (argc > mx))) {
      return xa_air_l_arity_err(fn_name, mn, mx, argc);
    } else if (al_equal(rtn, "rt_b_funcall") && (al_fx_sub(argc, int64_t{1}) > int64_t{1030})) {
      return xa_air_err("Too many call arguments (max 1030)");
    } else {
      return xa_air_ok(al_list(al_sym("prim-call-rt"), al_list(rtn, cap, in_tail, want_mv)));
    }
  } else {
    if (al_is_null(xa_builtin_info(fn_name))) {
      return xa_air_err(al_cat("Unbound variable: ", fn_name));
    } else {
      return xa_air_err(al_cat("air-lower: unknown function ", fn_name));
    }
  }
}

/// Plan a builtin call with `pure-clo-ok` disabled.
[[nodiscard]] AlVal xa_air_l_plan_builtin(auto fn_name, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv) {
  return xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, nullptr);
}

/// Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
/// user functions, then builtins.
[[nodiscard]] AlVal xa_air_l_plan_call_opts(auto fn_name, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv, auto pure_clo_ok) {
  if ((al_len(fn_name) > int64_t{0}) &&
    (al_at_c<0>(fn_name) == int64_t{95}) &&
    al_truthy(xa_bi_alias_p(fn_name))) {
    return xa_air_l_plan_builtin_opts(
      xa_bi_name(fn_name),
      argc,
      args,
      env,
      fn_sigs,
      in_tail,
      want_mv,
      pure_clo_ok
    );
  } else if (al_truthy(xa_sb_has_p(fn_name, env))) {
    if (argc > int64_t{1030}) {
      return xa_air_err("Too many call arguments (max 1030)");
    } else {
      return xa_air_ok(al_list(al_sym("call-clo-sym"), al_list(in_tail, want_mv)));
    }
  } else {
    const auto sig = xa_sb_get_val(fn_name, fn_sigs);
    if (al_is_pair(sig)) {
      const auto arity = al_head(sig);
      const auto t1 = al_tail(sig);
      const auto retcnt = al_head(t1);
      const auto t2 = al_tail(t1);
      const auto fcaps = al_head(t2);
      const auto t3 = al_tail(t2);
      const auto t4 = al_if(al_is_pair(t3), [&]() { return al_tail(t3); }, [&]() { return nullptr; });
      const auto t5 = al_if(al_is_pair(t4), [&]() { return al_tail(t4); }, [&]() { return nullptr; });
      const auto t6 = al_if(al_is_pair(t5), [&]() { return al_tail(t5); }, [&]() { return nullptr; });
      if (!(argc == arity)) {
        return xa_air_l_arity_err(fn_name, arity, arity, argc);
      } else if (al_is_pair(t6) && al_eq(al_head(t6), al_sym("extern-c"))) {
        const auto t7 = al_tail(t6);
        const auto t8 = al_tail(t7);
        return xa_air_ok(
          al_list(
            al_sym("call-ext"),
            al_list(al_head(t7), al_head(t8), al_head(al_tail(t8)), in_tail, want_mv)
          )
        );
      } else if (argc > int64_t{1030}) {
        return xa_air_err("Too many call arguments (max 1030)");
      } else {
        const auto wn = al_if((al_is_pair(t6) && al_eq(al_head(t6), al_sym("dual")) && al_is_pair(al_tail(t6))), [&]() { return al_head(al_tail(t6)); }, [&]() { return nullptr; });
        const auto s3 = al_if(al_is_null(wn), [&]() { return t3; }, [&]() { return al_tail(al_tail(al_tail(xa_sb_get_val(wn, fn_sigs)))); });
        const auto s4 = al_tail(s3);
        const auto s5 = al_tail(s4);
        const auto s6 = al_if(al_is_pair(s5), [&]() { return al_tail(s5); }, [&]() { return nullptr; });
        return xa_air_ok(
          al_list(
            al_sym("call-fn"),
            al_list(
              al_if(al_is_null(wn), [&]() { return fn_name; }, [&]() { return wn; }),
              retcnt,
              fcaps,
              in_tail,
              want_mv,
              al_head(s3),
              al_head(s4),
              al_if(al_is_pair(s5), [&]() { return al_head(s5); }, [&]() { return nullptr; }),
              al_if((al_is_pair(s6) && al_eq(al_head(s6), al_sym("sacc")) && al_is_pair(al_tail(s6))), [&]() { return al_head(al_tail(s6)); }, [&]() { return nullptr; })
            )
          )
        );
      }
    } else if (al_equal(fn_name, "t") || al_equal(fn_name, "nil")) {
      if (argc > int64_t{1030}) {
        return xa_air_err("Too many call arguments (max 1030)");
      } else {
        return xa_air_ok(al_list(al_sym("call-clo-sym"), al_list(in_tail, want_mv)));
      }
    } else {
      return xa_air_l_plan_builtin_opts(
        fn_name,
        argc,
        args,
        env,
        fn_sigs,
        in_tail,
        want_mv,
        pure_clo_ok
      );
    }
  }
}

/// Plan a symbol call with `pure-clo-ok` disabled.
[[nodiscard]] AlVal xa_air_l_plan_call(auto fn_name, auto argc, auto args, auto env, auto fn_sigs, auto in_tail, auto want_mv) {
  return xa_air_l_plan_call_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, nullptr);
}

/// Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
/// final argument.
[[nodiscard]] AlVal xa_air_l_eval_thread_step(auto step, auto last_v, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto hd = al_if(al_is_sym(step), [&]() { return step; }, [&]() { return al_head(step); });
  const auto explicit_args = al_if(al_is_sym(step), [&]() { return nullptr; }, [&]() { return al_tail(step); });
  const auto argc = al_fx_add(xa_list_len(explicit_args), int64_t{1});
  if (!al_is_sym(hd)) {
    return xa_air_l_eval_args_last(
      al_cons(hd, explicit_args),
      al_list(last_v),
      env,
      al_sym("call-clo"),
      al_list(in_tail, want_mv),
      kstk,
      st
    );
  } else {
    const auto fn_name = al_str(hd);
    const auto pr = xa_air_l_plan_call_opts(
      fn_name,
      argc,
      explicit_args,
      env,
      xa_air_l_st_fnsigs(st),
      in_tail,
      want_mv,
      xa_air_l_pure_clo_ok_p(st)
    );
    if (al_truthy(xa_air_err_p(pr))) {
      return xa_air_l_cont(al_list(al_sym("err"), al_tail(pr)), kstk, st);
    } else {
      const auto plan = al_tail(pr);
      const auto tag = al_nth(int64_t{0}, plan);
      const auto data = al_nth(int64_t{1}, plan);
      if (al_eq(tag, al_sym("call-clo-sym"))) {
        return xa_air_l_eval_args_last(
          al_cons(hd, explicit_args),
          al_list(last_v),
          env,
          al_sym("call-clo"),
          data,
          kstk,
          st
        );
      } else {
        return xa_air_l_eval_args_last(explicit_args, al_list(last_v), env, tag, data, kstk, st);
      }
    }
  }
}

/// Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
/// tag/context.
[[nodiscard]] AlVal xa_air_l_push_list_items(auto xs, auto item_tag, auto extra, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_l_push_list_items(
      al_tail(xs),
      item_tag,
      extra,
      al_cons(al_if(al_is_null(item_tag), [&]() { return al_head(xs); }, [&]() { return al_list(al_head(xs), extra); }), acc)
    );
  }
}

/// Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper.
// local
[[nodiscard]] AlVal xa_air_l_push_setq_proper(auto xs, auto orig, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (!al_is_pair(xs)) {
    return orig;
  } else {
    const auto e = al_head(xs);
    return xa_air_l_push_setq_proper(
      al_tail(xs),
      orig,
      al_if(al_is_pair(e), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
    );
  }
}

/// Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist.
[[nodiscard]] AlVal xa_air_l_push_cond_scan(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xa_air_l_push_cond_scan(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_air_l_push_setq_proper(cl, acc, acc); }, [&]() { return acc; })
    );
  }
}

/// Queue all `case` clause body forms onto the `__xa_setq` scanner worklist.
[[nodiscard]] AlVal xa_air_l_push_case_scan(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xa_air_l_push_case_scan(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_air_l_push_setq_proper(al_tail(cl), acc, acc); }, [&]() { return acc; })
    );
  }
}

/// Find `__xa_setq` targets without descending into quoted data or nested lambdas.
[[nodiscard]] AlVal xa_air_l_scan_setq_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xa_air_l_scan_setq_loop(rem, acc);
    } else if (!al_is_sym(al_head(e))) {
      return xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(e, rem, rem), acc);
    } else {
      const auto hn = al_head(e);
      const auto args = al_tail(e);
      if (al_eq(hn, al_sym("quote")) ||
        al_eq(hn, al_sym("lambda")) ||
        al_eq(hn, al_sym("__xa_vec_lit"))) {
        return xa_air_l_scan_setq_loop(rem, acc);
      } else if (al_eq(hn, al_sym("__xa_setq"))) {
        if (!al_truthy(xa_air_proper_list_p(args))) {
          return xa_air_l_scan_setq_loop(rem, acc);
        } else {
          const auto nm = al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return al_str(al_head(args)); }, [&]() { return nullptr; });
          const auto nacc = al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return xa_sb_put(nm, true, acc); });
          const auto rhs = al_nth(int64_t{1}, args);
          return xa_air_l_scan_setq_loop(
            al_if(al_is_pair(rhs), [&]() { return al_cons(rhs, rem); }, [&]() { return rem; }),
            nacc
          );
        }
      } else if (al_eq(hn, al_sym("case"))) {
        if (!al_truthy(xa_air_proper_list_p(args))) {
          return xa_air_l_scan_setq_loop(rem, acc);
        } else {
          const auto tail = xa_air_l_push_case_scan(al_tail(args), rem);
          return xa_air_l_scan_setq_loop(
            al_if(al_is_pair(al_head(args)), [&]() { return al_cons(al_head(args), tail); }, [&]() { return tail; }),
            acc
          );
        }
      } else if (al_eq(hn, al_sym("cond"))) {
        if (!al_truthy(xa_air_proper_list_p(args))) {
          return xa_air_l_scan_setq_loop(rem, acc);
        } else {
          return xa_air_l_scan_setq_loop(xa_air_l_push_cond_scan(args, rem), acc);
        }
      } else {
        return xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(args, rem, rem), acc);
      }
    }
  }
}

/// Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets.
[[nodiscard]] AlVal xa_air_l_scan_setq_names(auto body) {
  return xa_air_l_scan_setq_loop(body, nullptr);
}

/// Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set.
[[nodiscard]] AlVal xa_air_l_push_bound_all(auto xs, auto bnd, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_l_push_bound_all(al_tail(xs), bnd, al_cons(al_list(al_head(xs), bnd), acc));
  }
}

/// Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
/// binding set.
[[nodiscard]] AlVal xa_air_l_push_let_bnd(auto bs, auto seq_p, auto bnd, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(bnd, acc);
  } else {
    const auto bn = xa_air_l_let_bind_name(al_head(bs));
    if (al_is_null(bn)) {
      return xa_air_l_push_let_bnd(al_tail(bs), seq_p, bnd, acc);
    } else {
      const auto s1 = al_cons(al_list(al_nth(int64_t{1}, bn), bnd), acc);
      const auto nb = al_if(al_truthy(seq_p), [&]() { return xa_sb_put(al_head(bn), true, bnd); }, [&]() { return bnd; });
      return xa_air_l_push_let_bnd(al_tail(bs), seq_p, nb, s1);
    }
  }
}

/// Queue `cond` clause test and body forms paired with the current lexical bound-name set.
[[nodiscard]] AlVal xa_air_l_push_cond_bnd(auto cls, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_push_cond_bnd(al_tail(cls), bnd, acc);
    } else {
      return xa_air_l_push_cond_bnd(
        al_tail(cls),
        bnd,
        xa_air_l_push_bound_all(al_tail(cl), bnd, al_cons(al_list(al_head(cl), bnd), acc))
      );
    }
  }
}

/// Queue `case` clause body forms paired with the current lexical bound-name set.
[[nodiscard]] AlVal xa_air_l_push_case_bnd(auto cls, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_l_push_case_bnd(al_tail(cls), bnd, acc);
    } else {
      return xa_air_l_push_case_bnd(
        al_tail(cls),
        bnd,
        xa_air_l_push_bound_all(al_tail(cl), bnd, acc)
      );
    }
  }
}

/// Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`.
[[nodiscard]] AlVal xa_air_l_collect_mkeys_loop(auto stk, auto env, auto seen, auto acc_rev) {
  if (al_is_null(stk)) {
    return al_reverse(acc_rev);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_nth(int64_t{0}, it);
    const auto bnd = al_nth(int64_t{1}, it);
    if (!(al_is_pair(e) && al_truthy(xa_air_proper_list_p(e)))) {
      return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev);
    } else if (!al_is_sym(al_head(e))) {
      return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(e, bnd, rem), env, seen, acc_rev);
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit")) {
        return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev);
      } else if (al_equal(hn, "__xa_setq")) {
        const auto nm = al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return al_str(al_head(args)); }, [&]() { return nullptr; });
        const auto vh = al_if(((!al_is_null(nm)) && al_is_null(xa_sb_has_p(nm, bnd))), [&]() { return xa_sb_get_val(nm, env); }, [&]() { return nullptr; });
        const auto mkey = al_if((al_is_pair(vh) && al_eq(al_head(vh), al_sym("mut"))), [&]() { return al_nth(int64_t{1}, vh); }, [&]() { return nullptr; });
        const auto add_p = ((!al_is_null(mkey)) && al_is_null(xa_sb_has_p(mkey, seen)));
        const auto nseen = al_if(al_truthy(add_p), [&]() { return xa_sb_put(mkey, true, seen); }, [&]() { return seen; });
        const auto nacc = al_if(al_truthy(add_p), [&]() { return al_cons(mkey, acc_rev); }, [&]() { return acc_rev; });
        const auto nstk = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), bnd), rem); }, [&]() { return rem; });
        return xa_air_l_collect_mkeys_loop(nstk, env, nseen, nacc);
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev);
        } else {
          const auto seq_p = al_equal(hn, "let*");
          const auto pr = xa_air_l_push_let_bnd(al_head(args), seq_p, bnd, rem);
          const auto nbnd = al_if(al_truthy(seq_p), [&]() { return al_head(pr); }, [&]() { return xa_air_l_bind_let_names(al_head(args), bnd); });
          return xa_air_l_collect_mkeys_loop(
            xa_air_l_push_bound_all(al_tail(args), nbnd, al_tail(pr)),
            env,
            seen,
            acc_rev
          );
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev);
        } else {
          const auto nbnd = xa_air_l_bind_sym_names(al_head(args), bnd);
          const auto s1 = al_cons(al_list(al_nth(int64_t{1}, args), bnd), rem);
          return xa_air_l_collect_mkeys_loop(
            xa_air_l_push_bound_all(al_tail(al_tail(args)), nbnd, s1),
            env,
            seen,
            acc_rev
          );
        }
      } else if (al_equal(hn, "case")) {
        const auto nstk = al_if(al_is_pair(args), [&]() { return al_cons(al_list(al_head(args), bnd), xa_air_l_push_case_bnd(al_tail(args), bnd, rem)); }, [&]() { return rem; });
        return xa_air_l_collect_mkeys_loop(nstk, env, seen, acc_rev);
      } else if (al_equal(hn, "cond")) {
        return xa_air_l_collect_mkeys_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, seen, acc_rev);
      } else {
        return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(args, bnd, rem), env, seen, acc_rev);
      }
    }
  }
}

/// Deduplicate and append mutable-variable keys while preserving first-seen order.
[[nodiscard]] AlVal xa_air_l_union_mkeys_loop(auto xs, auto seen, auto acc_rev) {
  if (al_is_null(xs)) {
    return al_reverse(acc_rev);
  } else {
    const auto k = al_head(xs);
    if (al_truthy(xa_sb_has_p(k, seen))) {
      return xa_air_l_union_mkeys_loop(al_tail(xs), seen, acc_rev);
    } else {
      return xa_air_l_union_mkeys_loop(al_tail(xs), xa_sb_put(k, true, seen), al_cons(k, acc_rev));
    }
  }
}

/// Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions.
[[nodiscard]] AlVal xa_air_l_collect_setq_mkeys(auto exprs, auto env, auto outer_mkeys) {
  const auto init_stk = xa_air_l_push_bound_all(exprs, AlMap{}, nullptr);
  const auto found = xa_air_l_collect_mkeys_loop(init_stk, env, AlMap{}, nullptr);
  return xa_air_l_union_mkeys_loop(
    found,
    AlMap{},
    al_reverse(xa_air_l_union_mkeys_loop(outer_mkeys, AlMap{}, nullptr))
  );
}

/// Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
/// free-variable analysis.
[[nodiscard]] AlVal xa_air_l_push_thread_bnd(auto steps, auto bnd, auto acc) {
  if (al_is_null(steps)) {
    return acc;
  } else {
    const auto s = al_head(steps);
    const auto s1 = [&]() -> AlVal {
      if (al_is_sym(s)) {
        return al_cons(al_list(s, bnd), acc);
      } else if (al_is_pair(s) && al_truthy(xa_air_proper_list_p(s))) {
        return xa_air_l_push_bound_all(s, bnd, acc);
      } else {
        return acc;
      }
    }();
    return xa_air_l_push_thread_bnd(al_tail(steps), bnd, s1);
  }
}

/// Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body.
[[nodiscard]] AlVal xa_air_l_free_vars_loop(auto stk, auto env, auto st, auto seen, auto acc_rev) {
  if (al_is_null(stk)) {
    return al_reverse(acc_rev);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_nth(int64_t{0}, it);
    const auto bnd = al_nth(int64_t{1}, it);
    if (al_is_sym(e)) {
      const auto nm = al_str(e);
      if ((!al_truthy(xa_bi_alias_p(nm))) &&
        al_is_null(xa_sb_has_p(nm, bnd)) &&
        al_is_null(xa_sb_has_p(nm, seen))) {
        const auto ev = xa_sb_get_val(nm, env);
        if (!al_is_null(ev)) {
          const auto ssa = xa_air_l_lookup_var(ev, st);
          return xa_air_l_free_vars_loop(
            rem,
            env,
            st,
            xa_sb_put(nm, true, seen),
            al_cons(al_cons(nm, ssa), acc_rev)
          );
        } else {
          return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
        }
      } else {
        return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
      }
    } else if (!(al_is_pair(e) && al_truthy(xa_air_proper_list_p(e)))) {
      return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
    } else if (!al_is_sym(al_head(e))) {
      return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev);
    } else {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
      } else if (al_equal(hn, "lambda")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
        } else {
          const auto pr = xa_air_l_parse_params_full(al_head(args));
          if (al_truthy(xa_air_err_p(pr))) {
            return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
          } else {
            const auto rns = al_nth(int64_t{2}, al_tail(pr));
            const auto nbnd = xa_air_l_seed_param_names_set(rns, bnd);
            return xa_air_l_free_vars_loop(
              xa_air_l_push_bound_all(al_tail(args), nbnd, rem),
              env,
              st,
              seen,
              acc_rev
            );
          }
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_null(args) || (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
        } else {
          const auto seq_p = al_equal(hn, "let*");
          const auto pr = xa_air_l_push_let_bnd(al_head(args), seq_p, bnd, rem);
          const auto nbnd = al_if(al_truthy(seq_p), [&]() { return al_head(pr); }, [&]() { return xa_air_l_bind_let_names(al_head(args), bnd); });
          return xa_air_l_free_vars_loop(
            xa_air_l_push_bound_all(al_tail(args), nbnd, al_tail(pr)),
            env,
            st,
            seen,
            acc_rev
          );
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(args) ||
          al_is_null(al_tail(args)) ||
          (!al_truthy(xa_air_proper_list_p(al_head(args))))) {
          return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
        } else {
          const auto nbnd = xa_air_l_bind_sym_names(al_head(args), bnd);
          const auto s1 = al_cons(al_list(al_nth(int64_t{1}, args), bnd), rem);
          return xa_air_l_free_vars_loop(
            xa_air_l_push_bound_all(al_tail(al_tail(args)), nbnd, s1),
            env,
            st,
            seen,
            acc_rev
          );
        }
      } else if (al_equal(hn, "case")) {
        const auto nstk = al_if(al_is_pair(args), [&]() { return al_cons(al_list(al_head(args), bnd), xa_air_l_push_case_bnd(al_tail(args), bnd, rem)); }, [&]() { return rem; });
        return xa_air_l_free_vars_loop(nstk, env, st, seen, acc_rev);
      } else if (al_equal(hn, "cond")) {
        return xa_air_l_free_vars_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, st, seen, acc_rev);
      } else if (al_equal(hn, "->>")) {
        if (al_is_null(args)) {
          return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev);
        } else {
          return xa_air_l_free_vars_loop(
            al_cons(al_list(al_head(args), bnd), xa_air_l_push_thread_bnd(al_tail(args), bnd, rem)),
            env,
            st,
            seen,
            acc_rev
          );
        }
      } else if (al_truthy(xa_air_l_special_form_p(hn)) || al_truthy(xa_bi_alias_p(hn))) {
        return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(args, bnd, rem), env, st, seen, acc_rev);
      } else {
        return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev);
      }
    }
  }
}

/// Seed a function or lambda entry environment from parameters, allocating mutable slots for any
/// parameter mutated by `__xa_setq`.
[[nodiscard]] AlVal xa_air_l_seed_param_env_mut(auto params, auto raw_pnames, auto env, auto used, auto st) {
  if (al_is_null(params)) {
    return al_list(env, used, st);
  } else {
    const auto ssa_nm = al_nth(int64_t{0}, al_head(params));
    const auto raw_nm = al_if(al_is_pair(raw_pnames), [&]() { return al_head(raw_pnames); }, [&]() { return ssa_nm; });
    const auto br = xa_air_l_bind_lex(raw_nm, ssa_nm, env, st);
    return xa_air_l_seed_param_env_mut(
      al_tail(params),
      al_if(al_is_pair(raw_pnames), [&]() { return al_tail(raw_pnames); }, [&]() { return nullptr; }),
      al_head(br),
      xa_sb_put(ssa_nm, true, used),
      al_tail(br)
    );
  }
}

/// Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
/// where needed.
[[nodiscard]] AlVal xa_air_l_bind_body_params_mut(auto raw_pnames, auto bnames, auto env, auto bparams_acc, auto st) {
  if (al_is_null(raw_pnames)) {
    return al_list(env, al_reverse(bparams_acc), st);
  } else {
    const auto raw_nm = al_head(raw_pnames);
    const auto bnm = al_head(bnames);
    const auto br = xa_air_l_bind_lex(raw_nm, bnm, env, st);
    return xa_air_l_bind_body_params_mut(
      al_tail(raw_pnames),
      al_tail(bnames),
      al_head(br),
      al_cons(al_list(bnm, "val", nullptr), bparams_acc),
      al_tail(br)
    );
  }
}

/// Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
/// variables into the lambda entry environment.
[[nodiscard]] AlVal xa_air_l_emit_lam_caps_loop(auto caps, auto self_clo, auto idx, auto env, auto st) {
  if (al_is_null(caps)) {
    return al_cons(env, st);
  } else {
    const auto orig_nm = al_head(al_head(caps));
    const auto off = al_fx_add(int64_t{36}, al_fx_mul(int64_t{8}, idx));
    const auto lr = xa_air_l_emit1(
      "cap",
      "val",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        al_list(al_sym("var"), self_clo),
        al_list(al_sym("imm-i"), off)
      ),
      st
    );
    const auto br = xa_air_l_bind_lex(orig_nm, al_head(lr), env, al_tail(lr));
    return xa_air_l_emit_lam_caps_loop(
      al_tail(caps),
      self_clo,
      al_fx_add(idx, int64_t{1}),
      al_head(br),
      al_tail(br)
    );
  }
}

/// Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures.
[[nodiscard]] AlVal xa_air_l_fresh_lam_name(auto root_fn, auto lam_id, auto fn_sigs) {
  const auto cand = xa_cat4("__air_lam_", root_fn, "_", al_str(lam_id));
  if (al_is_null(xa_sb_has_p(cand, fn_sigs))) {
    return al_cons(cand, al_fx_add(lam_id, int64_t{1}));
  } else {
    return xa_air_l_fresh_lam_name(root_fn, al_fx_add(lam_id, int64_t{1}), fn_sigs);
  }
}

/// Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`.
[[nodiscard]] AlVal xa_air_l_cap_vars_loop(auto caps, auto acc) {
  if (al_is_null(caps)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_cap_vars_loop(
      al_tail(caps),
      al_cons(al_list(al_sym("var"), al_tail(al_head(caps))), acc)
    );
  }
}

/// Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
/// returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
[[nodiscard]] AlVal xa_air_l_extract_lam_ret(auto body0) {
  if (al_is_pair(body0) && al_is_pair(al_tail(body0))) {
    const auto hd = al_head(body0);
    if (al_is_pair(hd) &&
      al_truthy(xa_air_proper_list_p(hd)) &&
      (xa_list_len(hd) == int64_t{2}) &&
      al_truthy(xa_air_l_sym_eq(al_head(hd), "__xa_lam_ret")) &&
      al_is_str(al_nth(int64_t{1}, hd))) {
      return al_cons(al_nth(int64_t{1}, hd), al_tail(body0));
    } else {
      return al_cons(nullptr, body0);
    }
  } else {
    return al_cons(nullptr, body0);
  }
}

/// Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
/// state, and emit `h.clo.new` with its captures.
[[nodiscard]] AlVal xa_air_l_lower_lambda(auto pforms, auto body0, auto env, auto st) {
  if (!al_truthy(xa_air_proper_list_p(pforms))) {
    return al_cons(xa_air_err("air-lower: lambda params must be proper list"), st);
  } else {
    const auto pr = xa_air_l_parse_params_full(pforms);
    if (al_truthy(xa_air_err_p(pr))) {
      return al_cons(pr, st);
    } else {
      const auto pinfo = al_tail(pr);
      const auto params = al_nth(int64_t{0}, pinfo);
      const auto pguards = al_nth(int64_t{1}, pinfo);
      const auto raw_pnames = al_nth(int64_t{2}, pinfo);
      const auto lret = xa_air_l_extract_lam_ret(body0);
      const auto lam_ret_gk = al_head(lret);
      const auto body = xa_air_l_strip_contracts(al_tail(lret));
      if (xa_list_len(params) > int64_t{1030}) {
        return al_cons(xa_air_err("air-lower: Too many function parameters (max 1030)"), st);
      } else if (al_is_null(body)) {
        return al_cons(xa_air_err("air-lower: empty lambda body"), st);
      } else {
        const auto bnd0 = xa_air_l_seed_param_names_set(raw_pnames, AlMap{});
        const auto caps = xa_air_l_free_vars_loop(
          xa_air_l_push_bound_all(body, bnd0, nullptr),
          env,
          st,
          AlMap{},
          nullptr
        );
        const auto fn_sigs0 = xa_air_l_st_fnsigs(st);
        const auto root0 = [&]() -> AlVal {
          const auto rf = xa_air_l_st_rootfn(st);
          if (al_is_str(rf) && (al_len(rf) > int64_t{0})) {
            return rf;
          } else {
            const auto cf = xa_air_l_st_fn(st);
            if (al_is_str(cf)) {
              return cf;
            } else {
              return "fn";
            }
          }
        }();
        const auto lnr = xa_air_l_fresh_lam_name(root0, xa_air_l_st_lamid(st), fn_sigs0);
        const auto lam_name = al_head(lnr);
        const auto nlam_id = al_tail(lnr);
        const auto retcnt = [&]() -> AlVal {
          if (!al_is_null(lam_ret_gk)) {
            return int64_t{1};
          } else {
            return xa_air_l_infer_fn_retcnt(
              body,
              xa_append_fast(raw_pnames, caps),
              al_cons(fn_sigs0, true)
            );
          }
        }();
        const auto rguards = [&]() -> AlVal {
          if (al_is_null(lam_ret_gk) || al_equal(lam_ret_gk, "any")) {
            return nullptr;
          } else {
            const auto gk = xa_air_l_guard_kind_sym(lam_ret_gk);
            if (al_is_null(gk)) {
              return nullptr;
            } else {
              return al_list(gk);
            }
          }
        }();
        if (retcnt > int64_t{8}) {
          return al_cons(xa_air_err("values: more than 8 return values not supported"), st);
        } else {
          const auto has_pguards = xa_air_l_has_nonnil_p(pguards);
          const auto self_tgt = (al_truthy(has_pguards) ? "body_0" : "entry");
          const auto sq = xa_air_l_scan_setq_names(body);
          const auto eu = xa_air_l_seed_param_env(params, AlMap{}, AlMap{});
          const auto used0 = al_tail(eu);
          const auto st_lam1 = xa_air_l_st_inherit_uret(
            st,
            xa_air_l_st_mk_lam(
              st,
              lam_name,
              xa_list_len(params),
              retcnt,
              fn_sigs0,
              rguards,
              self_tgt,
              al_if(al_truthy(has_pguards), [&]() { return pguards; }, [&]() { return nullptr; }),
              nlam_id,
              sq,
              root0,
              used0
            )
          );
          const auto st_ent0 = xa_air_l_open_blk("entry", params, nullptr, st_lam1);
          const auto cap_res = [&]() -> AlVal {
            if (al_is_null(caps)) {
              return al_cons(AlMap{}, st_ent0);
            } else {
              const auto scr = xa_air_l_emit1("sclo", "val", "l.clo.self", nullptr, st_ent0);
              return xa_air_l_emit_lam_caps_loop(caps, al_head(scr), int64_t{0}, AlMap{}, al_tail(scr));
            }
          }();
          const auto env1 = al_head(cap_res);
          const auto st_ent1 = al_tail(cap_res);
          const auto prep = [&]() -> AlVal {
            if (!al_truthy(has_pguards)) {
              const auto se = xa_air_l_seed_param_env_mut(params, raw_pnames, env1, used0, st_ent1);
              return al_cons(al_nth(int64_t{0}, se), al_nth(int64_t{2}, se));
            } else {
              const auto gr = xa_air_l_emit_param_guards_loop(params, pguards, st_ent1, nullptr);
              const auto gvars = al_head(gr);
              const auto st1 = xa_air_l_close_blk(xa_air_l_jump_term("body_0", gvars, al_tail(gr)), al_tail(gr));
              const auto bvr = xa_air_l_fresh_vals_loop("bp_", xa_list_len(params), st1, nullptr);
              const auto bpnames = al_head(bvr);
              const auto bp_specs = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(bpnames, nullptr), nullptr);
              const auto st2 = xa_air_l_open_blk_mut("body_0", bp_specs, nullptr, al_tail(bvr));
              const auto bb = xa_air_l_bind_body_params_mut(raw_pnames, bpnames, env1, nullptr, st2);
              return al_cons(al_nth(int64_t{0}, bb), al_nth(int64_t{2}, bb));
            }
          }();
          const auto res = xa_air_l_eval_seq(
            body,
            al_head(prep),
            true,
            xa_air_l_retcnt_capacity(retcnt),
            nullptr,
            al_tail(prep)
          );
          const auto vres = al_head(res);
          const auto st_end = al_tail(res);
          if (al_eq(al_head(vres), al_sym("err"))) {
            return al_cons(xa_air_err(al_nth(int64_t{1}, vres)), st);
          } else {
            const auto raw_blks = al_reverse(xa_air_l_st_fblks(st_end));
            const auto bi = xa_air_l_build_blks_loop(
              raw_blks,
              int64_t{0},
              xa_air_l_st_loophdr(st_end),
              self_tgt,
              nullptr,
              AlMap{},
              nullptr,
              int64_t{0},
              AlMap{}
            );
            const auto rets = xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), nullptr);
            const auto lam_caps = xa_air_l_st_rcaps(st_end);
            const auto lam_fn = xa_air_mk_fn(
              lam_name,
              params,
              rets,
              int64_t{0},
              lam_caps,
              xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
              al_nth(int64_t{1}, bi),
              al_nth(int64_t{2}, bi),
              al_nth(int64_t{3}, bi),
              al_if((retcnt < int64_t{0}), [&]() { return al_list("var-results"); }, [&]() { return nullptr; })
            );
            const auto fn_sigs1 = xa_sb_put(
              lam_name,
              al_list(xa_list_len(params), retcnt, lam_caps, rguards),
              xa_air_l_st_fnsigs(st_end)
            );
            const auto nlifted = al_cons(lam_fn, xa_air_l_st_lifted(st_end));
            const auto st_back = xa_air_l_st_restore_lam(st, st_end, fn_sigs1, nlifted);
            const auto cattrs = xa_air_l_caps_attrs(lam_caps);
            const auto st_cap = xa_air_l_st_add_cap(st_back, lam_caps);
            const auto clo_args = al_cons(al_list(al_sym("imm-sym"), lam_name), xa_air_l_cap_vars_loop(caps, nullptr));
            const auto cr = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", clo_args, cattrs, st_cap);
            return al_cons(xa_air_ok(al_head(cr)), al_tail(cr));
          }
        }
      }
    }
  }
}

/// Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
/// dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
/// whose box H->L lowering then elides.
[[nodiscard]] AlVal xa_air_l_unbox_f64_loop(auto vnames, auto st, auto acc) {
  if (al_is_null(vnames)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto v = al_head(vnames);
    const auto cr = xa_air_l_emit1(
      "fc",
      "val",
      "h.check",
      al_list(al_list(al_sym("imm-kind"), "f64"), al_list(al_sym("var"), v)),
      st
    );
    const auto ur = xa_air_l_emit1(
      "fu",
      "f64",
      "h.f64.unbox",
      al_list(al_list(al_sym("var"), al_head(cr))),
      al_tail(cr)
    );
    return xa_air_l_unbox_f64_loop(al_tail(vnames), al_tail(ur), al_cons(al_head(ur), acc));
  }
}

/// Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
/// allocated raw struct.
[[nodiscard]] AlVal xa_air_l_store_raw_fields(auto mty, auto p, auto uvars, auto idx, auto st) {
  if (al_is_null(uvars)) {
    return st;
  } else {
    const auto st1 = xa_air_l_emit_0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), mty),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), al_fx_add(int64_t{16}, al_fx_mul(idx, int64_t{8}))),
        al_list(al_sym("var"), al_head(uvars))
      ),
      st
    );
    return xa_air_l_store_raw_fields(mty, p, al_tail(uvars), al_fx_add(idx, int64_t{1}), st1);
  }
}

/// Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present.
[[nodiscard]] AlVal xa_air_l_unwrap_tag_sym(auto tag_q) {
  if (al_is_pair(tag_q) &&
    al_truthy(xa_air_proper_list_p(tag_q)) &&
    al_truthy(xa_air_l_sym_eq(al_head(tag_q), "quote")) &&
    al_is_pair(al_tail(tag_q))) {
    return al_nth(int64_t{1}, tag_q);
  } else {
    return tag_q;
  }
}

/// Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
/// fields, and tag as pointer 5.
[[nodiscard]] AlVal xa_air_l_emit_raw_f64_struct(auto tag_q, auto vnames, auto st) {
  const auto ur = xa_air_l_unbox_f64_loop(vnames, st, nullptr);
  const auto uvars = al_head(ur);
  const auto st1 = al_tail(ur);
  const auto tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1);
  const auto tag_v = al_head(tr);
  const auto st2 = al_tail(tr);
  const auto k = xa_list_len(uvars);
  const auto totb = al_fx_add(int64_t{16}, al_fx_mul(k, int64_t{8}));
  const auto hdr = al_fx_add(al_fx_mul(totb, int64_t{256}), int64_t{120});
  const auto pr = xa_air_l_emit1(
    "rs",
    "ptr",
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), totb), al_list(al_sym("imm-i"), hdr)),
    st2
  );
  const auto p = al_head(pr);
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_emit_0(
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("var"), tag_v)
    ),
    al_tail(pr)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_store_raw_fields("f64", p, uvars, int64_t{0}, _x_th_1);
  return xa_air_l_emit1(
    "rfs",
    "val",
    "l.tag",
    al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
    _x_th_2
  );
}

/// Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
/// raw-i64-struct fields.
[[nodiscard]] AlVal xa_air_l_unbox_i64_loop(auto vnames, auto st, auto acc) {
  if (al_is_null(vnames)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto v = al_head(vnames);
    const auto wr = xa_air_l_emit1("iw", "i64", "l.val.bits", al_list(al_list(al_sym("var"), v)), st);
    const auto w = al_head(wr);
    const auto tgr = xa_air_l_emit1(
      "itg",
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(wr)
    );
    const auto isf = xa_air_l_emit1(
      "ifx",
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(tgr)
    );
    const auto bf = xa_air_l_fresh_blk("rif_", al_tail(isf));
    const auto bs = xa_air_l_fresh_blk("ris_", al_tail(bf));
    const auto bd = xa_air_l_fresh_blk("rid_", al_tail(bs));
    const auto bt = xa_air_l_fresh_blk("rit_", al_tail(bd));
    const auto bb = xa_air_l_fresh_blk("rib_", al_tail(bt));
    const auto st1 = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(isf)),
          al_list(al_sym("blk-ref"), al_head(bf), nullptr),
          al_list(al_sym("blk-ref"), al_head(bs), nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(bb)
    );
    const auto st2 = xa_air_l_open_blk(al_head(bf), nullptr, nullptr, st1);
    const auto rfr = xa_air_l_emit1(
      "irf",
      "i64",
      "l.sar",
      al_list(al_list(al_sym("var"), w), al_list(al_sym("imm-i"), int64_t{3})),
      st2
    );
    const auto st3 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_head(bd), al_list(al_list(al_sym("var"), al_head(rfr))))),
        nullptr,
        nullptr
      ),
      al_tail(rfr)
    );
    const auto st4 = xa_air_l_open_blk(al_head(bs), nullptr, al_list("cold"), st3);
    const auto is6 = xa_air_l_emit1(
      "ib6",
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{6})),
      st4
    );
    const auto st4a = xa_air_l_close_blk(
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_head(is6)),
          al_list(al_sym("blk-ref"), al_head(bb), nullptr),
          al_list(al_sym("blk-ref"), al_head(bt), nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_tail(is6)
    );
    const auto st4b = xa_air_l_open_blk(al_head(bt), nullptr, al_list("cold"), st4a);
    const auto st4c = xa_air_l_close_blk(
      xa_air_mk_term(
        "trap",
        al_list(al_list(al_sym("imm-sym"), "i64"), al_list(al_sym("var"), v)),
        nullptr,
        nullptr
      ),
      st4b
    );
    const auto st4d = xa_air_l_open_blk(al_head(bb), nullptr, al_list("cold"), st4c);
    const auto rsr = xa_air_l_emit1(
      "irs",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_val_to_raw_i64"), al_list(al_sym("var"), v)),
      st4d
    );
    const auto st5 = xa_air_l_close_blk(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), al_head(bd), al_list(al_list(al_sym("var"), al_head(rsr))))),
        nullptr,
        nullptr
      ),
      al_tail(rsr)
    );
    const auto rvr = xa_air_l_fresh_val("iru_", st5);
    const auto st6 = xa_air_l_open_blk(
      al_head(bd),
      al_list(al_list(al_head(rvr), "i64", nullptr)),
      nullptr,
      al_tail(rvr)
    );
    return xa_air_l_unbox_i64_loop(al_tail(vnames), st6, al_cons(al_head(rvr), acc));
  }
}

/// Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
/// fields, and tag as pointer 5.
[[nodiscard]] AlVal xa_air_l_emit_raw_i64_struct(auto tag_q, auto vnames, auto st) {
  const auto ur = xa_air_l_unbox_i64_loop(vnames, st, nullptr);
  const auto rvars = al_head(ur);
  const auto st1 = al_tail(ur);
  const auto tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1);
  const auto tag_v = al_head(tr);
  const auto st2 = al_tail(tr);
  const auto k = xa_list_len(rvars);
  const auto totb = al_fx_add(int64_t{16}, al_fx_mul(k, int64_t{8}));
  const auto hdr = al_fx_add(al_fx_mul(totb, int64_t{256}), int64_t{152});
  const auto pr = xa_air_l_emit1(
    "rs",
    "ptr",
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), totb), al_list(al_sym("imm-i"), hdr)),
    st2
  );
  const auto p = al_head(pr);
  [[maybe_unused]] const auto _x_th_1 = xa_air_l_emit_0(
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("var"), tag_v)
    ),
    al_tail(pr)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_store_raw_fields("i64", p, rvars, int64_t{0}, _x_th_1);
  return xa_air_l_emit1(
    "ris",
    "val",
    "l.tag",
    al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
    _x_th_2
  );
}

/// Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
/// `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
[[nodiscard]] AlVal xa_air_l_emit_raw_known_f64_ref(auto obj_v, auto ci, auto st) {
  const auto fvr = xa_air_l_emit1(
    "rfv",
    "f64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "f64"),
      al_list(al_sym("var"), obj_v),
      al_list(
        al_sym("imm-i"),
        al_fx_add(int64_t{11}, al_fx_mul(al_fx_sub(ci, int64_t{1}), int64_t{8}))
      )
    ),
    st
  );
  return xa_air_l_emit1(
    "rfb",
    "val",
    "h.f64.box",
    al_list(al_list(al_sym("var"), al_head(fvr))),
    al_tail(fvr)
  );
}

/// Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
/// fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
[[nodiscard]] AlVal xa_air_l_emit_raw_known_i64_ref(auto obj_v, auto ci, auto st) {
  const auto rvr = xa_air_l_emit1(
    "rrv",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), obj_v),
      al_list(
        al_sym("imm-i"),
        al_fx_add(int64_t{11}, al_fx_mul(al_fx_sub(ci, int64_t{1}), int64_t{8}))
      )
    ),
    st
  );
  const auto rv = al_head(rvr);
  const auto shr = xa_air_l_fresh_val("rsh_", al_tail(rvr));
  const auto ovfr = xa_air_l_fresh_val("rov_", al_tail(shr));
  const auto st1 = xa_air_l_emit_inst(
    xa_air_mk_inst(
      al_list(al_list(al_head(shr), "i64"), al_list(al_head(ovfr), "b1")),
      "l.mul.ovf",
      al_list(al_list(al_sym("var"), rv), al_list(al_sym("imm-i"), int64_t{8})),
      nullptr,
      nullptr,
      nullptr
    ),
    al_tail(ovfr)
  );
  const auto bo = xa_air_l_fresh_blk("rso_", st1);
  const auto bv = xa_air_l_fresh_blk("rsv_", al_tail(bo));
  const auto bj = xa_air_l_fresh_blk("rsj_", al_tail(bv));
  const auto st2 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(ovfr)),
        al_list(al_sym("blk-ref"), al_head(bv), nullptr),
        al_list(al_sym("blk-ref"), al_head(bo), nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bj)
  );
  const auto fwr = xa_air_l_emit1(
    "rfx",
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), al_head(shr))),
    xa_air_l_open_blk(al_head(bo), nullptr, nullptr, st2)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(fwr))))),
      nullptr,
      nullptr
    ),
    al_tail(fwr)
  );
  const auto bvr = xa_air_l_emit1(
    "rbg",
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_i64_to_val"), al_list(al_sym("var"), rv)),
    xa_air_l_open_blk(al_head(bv), nullptr, al_list("cold"), st3)
  );
  const auto st4 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(bvr))))),
      nullptr,
      nullptr
    ),
    al_tail(bvr)
  );
  const auto resr = xa_air_l_fresh_val("rr_", st4);
  return al_cons(al_head(resr), xa_air_l_open_blk(
    al_head(bj),
    al_list(al_list(al_head(resr), "val", nullptr)),
    nullptr,
    al_tail(resr)
  ));
}

/// Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
/// guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
[[nodiscard]] AlVal xa_air_l_known_raw_struct_nf(auto sub, auto e, auto env, auto st) {
  const auto fb = xa_air_l_st_fbip(st);
  if ((!al_is_pair(fb)) ||
    (!al_is_pair(al_tail(fb))) ||
    (!al_is_pair(al_tail(al_tail(fb)))) ||
    (!al_is_sym(e))) {
    return nullptr;
  } else {
    const auto km = al_nth(int64_t{2}, fb);
    const auto vh = xa_sb_get_val(al_str(e), env);
    const auto hit = al_if((al_is_str(vh) && (!al_is_null(km))), [&]() { return xa_sb_get_val(vh, km); }, [&]() { return nullptr; });
    if (al_is_pair(hit) && al_equal(al_head(hit), sub)) {
      return al_tail(hit);
    } else {
      return nullptr;
    }
  }
}

/// Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
/// parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
/// `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
[[nodiscard]] AlVal xa_air_l_known_struct_map(auto kst, auto env, auto acc) {
  if (al_is_null(kst)) {
    return acc;
  } else {
    const auto it = al_head(kst);
    const auto vh = xa_sb_get_val(al_nth(int64_t{0}, it), env);
    const auto tag = al_nth(int64_t{1}, it);
    return xa_air_l_known_struct_map(
      al_tail(kst),
      env,
      [&]() -> AlVal {
        if (al_eq(tag, al_sym("notc"))) {
          return xa_sb_put(" ?notc", true, acc);
        } else if (!al_is_str(vh)) {
          return acc;
        } else if (al_eq(tag, al_sym("st"))) {
          return xa_sb_put(xa_air_l_sacc_key(vh), al_nth(int64_t{2}, it), acc);
        } else if (al_eq(tag, al_sym("vs"))) {
          return xa_sb_put(xa_vlin_sv_vs_key(vh), al_nth(int64_t{2}, it), acc);
        } else if (al_is_int(tag) || al_eq(tag, al_sym("opt"))) {
          return xa_sb_put(vh, al_cons(tag, al_nth(int64_t{2}, it)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
/// depth 0 (the `__u:<param>` seeds).
[[nodiscard]] AlVal xa_air_l_uniq_param_map(auto kst, auto env, auto acc) {
  if (al_is_null(kst)) {
    return acc;
  } else {
    const auto vh = xa_sb_get_val(al_nth(int64_t{0}, al_head(kst)), env);
    return xa_air_l_uniq_param_map(
      al_tail(kst),
      env,
      [&]() -> AlVal {
        if (al_is_str(vh) && al_eq(al_nth(int64_t{1}, al_head(kst)), al_sym("uniq"))) {
          return xa_sb_put(
            xa_air_l_uniq_key(al_nth(int64_t{0}, al_head(kst)), vh),
            al_cons(al_nth(int64_t{2}, al_head(kst)), int64_t{0}),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
/// `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
/// with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
[[nodiscard]] AlVal xa_air_l_uniq_walk(auto stk, auto acc, auto env, auto st) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto step = xa_air_l_uniq_step(al_head(al_head(stk)), al_tail(al_head(stk)), env, st);
    if (al_is_null(step)) {
      return nullptr;
    } else if (al_eq(step, al_sym("div"))) {
      return xa_air_l_uniq_walk(al_tail(stk), acc, env, st);
    } else if (al_is_str(step)) {
      if (al_is_null(acc) || al_equal(acc, step)) {
        return xa_air_l_uniq_walk(al_tail(stk), step, env, st);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_l_uniq_walk(xa_append_fast(step, al_tail(stk)), acc, env, st);
    }
  }
}

/// One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
/// `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
[[nodiscard]] AlVal xa_air_l_uniq_step(auto e, auto sh, auto env, auto st) {
  if (al_is_sym(e)) {
    return xa_air_l_uniq_sym_sh(e, sh, env, st);
  } else if (!(al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_truthy(xa_air_proper_list_p(e)))) {
    return nullptr;
  } else {
    return xa_air_l_uniq_form_step(al_str(al_head(e)), al_tail(e), sh, env, st);
  }
}

/// Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
/// binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
[[nodiscard]] AlVal xa_air_l_uniq_sym_sh(auto e, auto sh, auto env, auto st) {
  const auto nm = al_if((al_is_null(e) || al_eq(e, true)), [&]() { return ""; }, [&]() { return al_str(e); });
  if ((!(al_equal(nm, ""))) && al_truthy(xa_sb_has_p(nm, sh))) {
    const auto k = xa_sb_get_val(nm, sh);
    if (al_equal(k, "")) {
      return nullptr;
    } else {
      return k;
    }
  } else {
    return xa_air_l_uniq_sym_base(e, env, st);
  }
}

/// Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
/// nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
/// whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
/// kind and a module function head its `!T` return kind, else the builtin step.
[[nodiscard]] AlVal xa_air_l_uniq_form_step(auto hn, auto args, auto sh, auto env, auto st) {
  const auto argc = xa_list_len(args);
  if (al_equal(hn, "if")) {
    if (argc == int64_t{3}) {
      return al_list(al_cons(al_nth(int64_t{1}, args), sh), al_cons(al_nth(int64_t{2}, args), sh));
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "cond")) {
    return xa_air_l_uniq_cond_arms(args, sh, env, st, nullptr);
  } else if (al_equal(hn, "case")) {
    if (argc >= int64_t{2}) {
      return xa_air_l_uniq_case_arms(al_tail(args), sh, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "progn")) {
    if (argc >= int64_t{1}) {
      return al_list(al_cons(xa_air_l_uniq_last(args), sh));
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    return xa_air_l_uniq_let_arm(args, sh, st);
  } else if (al_equal(hn, "mv-let")) {
    return xa_air_l_uniq_mvlet_arm(args, sh);
  } else if (al_equal(hn, "__xa_uniq")) {
    if ((argc >= int64_t{2}) &&
      (!((argc >= int64_t{3}) && al_eq(al_nth(int64_t{2}, args), al_sym("cc-borrow"))))) {
      return al_list(al_cons(al_nth(int64_t{1}, args), sh));
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "return-val")) {
    return al_sym("div");
  } else if ((!al_truthy(xa_bi_alias_p(hn))) &&
    (al_truthy(xa_sb_has_p(hn, sh)) || al_truthy(xa_sb_has_p(hn, env)))) {
    return nullptr;
  } else if ((!al_truthy(xa_bi_alias_p(hn))) && al_truthy(xa_sb_has_p(hn, xa_air_l_st_fnsigs(st)))) {
    return xa_air_l_uniq_call_base(hn, st);
  } else {
    return xa_air_l_uniq_bi_step(xa_bi_name(hn), args, argc, sh, env, st);
  }
}

/// Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
/// `__xa_b_error` alias, the `match` fallthrough), or nil.
[[nodiscard]] AlVal xa_air_l_uniq_bi_step(auto bn, auto args, auto argc, auto sh, auto env, auto st) {
  const auto fp = xa_air_l_uniq_fresh_base(bn, argc);
  const auto ui = al_if(al_is_null(fp), [&]() { return xa_air_l_uniq_upd_idx(bn, argc); }, [&]() { return int64_t{-1}; });
  if (!al_is_null(fp)) {
    return fp;
  } else if (ui >= int64_t{0}) {
    return al_list(al_cons(al_nth(ui, args), sh));
  } else if (al_equal(bn, "error") || al_equal(bn, "__xa_contract_fail")) {
    return al_sym("div");
  } else if (al_truthy(xa_air_l_apply_vec_p(bn, args, env, st)) &&
    (!(al_truthy(xa_sb_has_p(al_str(al_head(args)), sh))))) {
    return "vec";
  } else {
    return nullptr;
  }
}

/// Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
/// `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
[[nodiscard]] AlVal xa_air_l_uniq_cond_arms(auto cls, auto sh, auto env, auto st, auto acc) {
  if (!(al_is_pair(cls) &&
    al_is_pair(al_head(cls)) &&
    al_truthy(xa_air_proper_list_p(al_head(cls))) &&
    al_is_pair(al_tail(al_head(cls))))) {
    return nullptr;
  } else if (al_is_pair(al_tail(cls))) {
    return xa_air_l_uniq_cond_arms(
      al_tail(cls),
      sh,
      env,
      st,
      al_cons(al_cons(xa_air_l_uniq_last(al_tail(al_head(cls))), sh), acc)
    );
  } else if (al_truthy(xa_air_l_uniq_catch_all_p(al_head(al_head(cls)), sh, env, st))) {
    return al_cons(al_cons(xa_air_l_uniq_last(al_tail(al_head(cls))), sh), acc);
  } else {
    return nullptr;
  }
}

/// True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
/// with no walked `let` binder shadowing the keyword.
[[nodiscard]] AlVal xa_air_l_uniq_catch_all_p(auto tst, auto sh, auto env, auto st) {
  return al_and(
    al_is_sym(tst),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tst)),
        [&]() -> AlVal {
          return al_and(
            xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st)),
            [&]() -> AlVal {
              return (!(al_truthy(xa_sb_has_p(al_str(tst), sh))));
            }
          );
        }
      );
    }
  );
}

/// Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil.
[[nodiscard]] AlVal xa_air_l_uniq_case_arms(auto cls, auto sh, auto acc) {
  if (!(al_is_pair(cls) &&
    al_is_pair(al_head(cls)) &&
    al_truthy(xa_air_proper_list_p(al_head(cls))) &&
    al_is_pair(al_tail(al_head(cls))))) {
    return nullptr;
  } else if (al_is_pair(al_tail(cls))) {
    return xa_air_l_uniq_case_arms(
      al_tail(cls),
      sh,
      al_cons(al_cons(xa_air_l_uniq_last(al_tail(al_head(cls))), sh), acc)
    );
  } else if (al_truthy(xa_air_l_is_case_default_p(al_head(al_head(cls))))) {
    return al_cons(al_cons(xa_air_l_uniq_last(al_tail(al_head(cls))), sh), acc);
  } else {
    return nullptr;
  }
}

/// Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form.
[[nodiscard]] AlVal xa_air_l_uniq_let_arm(auto args, auto sh, auto st) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_truthy(xa_air_proper_list_p(al_head(args)))) {
    const auto sh2 = xa_air_l_uniq_let_shadow(al_head(args), sh, xa_air_l_st_setqnames(st));
    if (al_eq(sh2, al_sym("bad"))) {
      return nullptr;
    } else {
      return al_list(al_cons(xa_air_l_uniq_last(al_tail(args)), sh2));
    }
  } else {
    return nullptr;
  }
}

/// Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
/// binds them shared), else nil for a malformed form or an empty body.
[[nodiscard]] AlVal xa_air_l_uniq_mvlet_arm(auto args, auto sh) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_truthy(xa_air_proper_list_p(al_head(args)))) {
    const auto sh2 = xa_air_l_uniq_plain_shadow(al_head(args), sh);
    if (al_eq(sh2, al_sym("bad"))) {
      return nullptr;
    } else {
      return al_list(al_cons(xa_air_l_uniq_last(al_tail(al_tail(args))), sh2));
    }
  } else {
    return nullptr;
  }
}

/// Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder.
[[nodiscard]] AlVal xa_air_l_uniq_plain_shadow(auto vars, auto sh) {
  if (al_is_null(vars)) {
    return sh;
  } else if ((!al_is_sym(al_head(vars))) || al_is_null(al_head(vars))) {
    return al_sym("bad");
  } else {
    return xa_air_l_uniq_plain_shadow(al_tail(vars), xa_sb_put(al_str(al_head(vars)), "", sh));
  }
}

/// Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
/// `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
/// none (""); `'bad` for a malformed binding.
[[nodiscard]] AlVal xa_air_l_uniq_let_shadow(auto bnds, auto sh, auto sq) {
  if (al_is_null(bnds)) {
    return sh;
  } else {
    const auto b0 = xa_air_l_let_bind_name(al_head(bnds));
    if (al_is_null(b0)) {
      return al_sym("bad");
    } else {
      return xa_air_l_uniq_let_shadow(
        al_tail(bnds),
        xa_sb_put(
          al_head(b0),
          al_if(al_truthy(xa_sb_has_p(al_head(b0), sq)), [&]() { return ""; }, [&]() { return xa_air_l_uniq_init_kind(al_nth(int64_t{1}, b0)); }),
          sh
        ),
        sq
      );
    }
  }
}

/// Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
/// a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
[[nodiscard]] AlVal xa_air_l_uniq_init_kind(auto rhs) {
  if (al_is_pair(rhs) &&
    al_is_sym(al_head(rhs)) &&
    (!al_is_null(al_head(rhs))) &&
    al_equal(al_str(al_head(rhs)), "__xa_uniq") &&
    al_is_pair(al_tail(rhs)) &&
    al_is_pair(al_tail(al_tail(rhs))) &&
    al_is_str(al_nth(int64_t{1}, rhs)) &&
    (!(al_truthy(xa_cc_borrow_read_p(al_nth(int64_t{2}, rhs)))))) {
    return al_nth(int64_t{1}, rhs);
  } else {
    return "";
  }
}

/// Last element of a non-empty proper list.
[[nodiscard]] AlVal xa_air_l_uniq_last(auto xs) {
  if (al_is_pair(al_tail(xs))) {
    return xa_air_l_uniq_last(al_tail(xs));
  } else {
    return al_head(xs);
  }
}

/// Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
/// after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
/// fall back to `rt_b_vec_ref`.
[[nodiscard]] AlVal xa_air_l_emit_raw_checked_ref(auto sub, auto obj_v, auto ci, auto st) {
  const auto reqb = al_fx_add(int64_t{16}, al_fx_mul(ci, int64_t{8}));
  const auto off = al_fx_add(int64_t{11}, al_fx_mul(al_fx_sub(ci, int64_t{1}), int64_t{8}));
  const auto kstr = ((sub == int64_t{120}) ? "raw-f64-struct" : "raw-i64-struct");
  const auto kr = xa_air_l_emit1(
    "rsk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), kstr), al_list(al_sym("var"), obj_v)),
    st
  );
  const auto bl = xa_air_l_fresh_blk("rsl_", al_tail(kr));
  const auto bf = xa_air_l_fresh_blk("rsf_", al_tail(bl));
  const auto bs = xa_air_l_fresh_blk("rss_", al_tail(bf));
  const auto bj = xa_air_l_fresh_blk("rsj_", al_tail(bs));
  const auto st1 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(kr)),
        al_list(al_sym("blk-ref"), al_head(bl), nullptr),
        al_list(al_sym("blk-ref"), al_head(bs), nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(bj)
  );
  const auto st2 = xa_air_l_open_blk(al_head(bl), nullptr, nullptr, st1);
  const auto vrv = xa_air_l_emit1(
    "rsr",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), obj_v),
      al_list(al_sym("imm-fact"), al_list("kind", kstr))
    ),
    st2
  );
  const auto rv = al_head(vrv);
  const auto hdrr = xa_air_l_emit1(
    "rhdr",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), rv),
      al_list(al_sym("imm-i"), int64_t{-5})
    ),
    al_tail(vrv)
  );
  const auto szr = xa_air_l_emit1(
    "rsz",
    "i64",
    "l.shr",
    al_list(al_list(al_sym("var"), al_head(hdrr)), al_list(al_sym("imm-i"), int64_t{8})),
    al_tail(hdrr)
  );
  const auto szok = xa_air_l_emit1(
    "rlen",
    "b1",
    "l.uge",
    al_list(al_list(al_sym("var"), al_head(szr)), al_list(al_sym("imm-i"), reqb)),
    al_tail(szr)
  );
  const auto st3 = xa_air_l_close_blk(
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), al_head(szok)),
        al_list(al_sym("blk-ref"), al_head(bf), nullptr),
        al_list(al_sym("blk-ref"), al_head(bs), nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_tail(szok)
  );
  const auto st4 = xa_air_l_open_blk(al_head(bf), nullptr, nullptr, st3);
  const auto st5 = [&]() -> AlVal {
    if (sub == int64_t{120}) {
      const auto fvr = xa_air_l_emit1(
        "rfv",
        "f64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), rv),
          al_list(al_sym("imm-i"), off)
        ),
        st4
      );
      const auto bpr = xa_air_l_emit1(
        "fbp",
        "ptr",
        "l.alloc",
        al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312})),
        al_tail(fvr)
      );
      const auto st4a = xa_air_l_emit_0(
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "f64"),
          al_list(al_sym("var"), al_head(bpr)),
          al_list(al_sym("imm-i"), int64_t{8}),
          al_list(al_sym("var"), al_head(fvr))
        ),
        al_tail(bpr)
      );
      const auto bxr = xa_air_l_emit1(
        "fbx",
        "val",
        "l.tag",
        al_list(al_list(al_sym("var"), al_head(bpr)), al_list(al_sym("imm-i"), int64_t{5})),
        st4a
      );
      return xa_air_l_close_blk(
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(bxr))))),
          nullptr,
          nullptr
        ),
        al_tail(bxr)
      );
    } else {
      const auto rvr = xa_air_l_emit1(
        "rrv",
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), rv),
          al_list(al_sym("imm-i"), off)
        ),
        st4
      );
      const auto iv = al_head(rvr);
      const auto shr = xa_air_l_fresh_val("rsh_", al_tail(rvr));
      const auto ovfr = xa_air_l_fresh_val("rov_", al_tail(shr));
      const auto st4a = xa_air_l_emit_inst(
        xa_air_mk_inst(
          al_list(al_list(al_head(shr), "i64"), al_list(al_head(ovfr), "b1")),
          "l.mul.ovf",
          al_list(al_list(al_sym("var"), iv), al_list(al_sym("imm-i"), int64_t{8})),
          nullptr,
          nullptr,
          nullptr
        ),
        al_tail(ovfr)
      );
      const auto bo = xa_air_l_fresh_blk("rso_", st4a);
      const auto bv = xa_air_l_fresh_blk("rsv_", al_tail(bo));
      const auto st4b = xa_air_l_close_blk(
        xa_air_mk_term(
          "br",
          al_list(
            al_list(al_sym("var"), al_head(ovfr)),
            al_list(al_sym("blk-ref"), al_head(bv), nullptr),
            al_list(al_sym("blk-ref"), al_head(bo), nullptr)
          ),
          nullptr,
          nullptr
        ),
        al_tail(bv)
      );
      const auto st4c = xa_air_l_open_blk(al_head(bo), nullptr, nullptr, st4b);
      const auto fwr = xa_air_l_emit1(
        "rfx",
        "val",
        "l.fix.word",
        al_list(al_list(al_sym("var"), al_head(shr))),
        st4c
      );
      const auto st4d = xa_air_l_close_blk(
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(fwr))))),
          nullptr,
          nullptr
        ),
        al_tail(fwr)
      );
      const auto st4e = xa_air_l_open_blk(al_head(bv), nullptr, al_list("cold"), st4d);
      const auto bvr = xa_air_l_emit1(
        "rbg",
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_i64_to_val"), al_list(al_sym("var"), iv)),
        st4e
      );
      return xa_air_l_close_blk(
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(bvr))))),
          nullptr,
          nullptr
        ),
        al_tail(bvr)
      );
    }
  }();
  const auto st6 = xa_air_l_open_blk(al_head(bs), nullptr, al_list("cold"), st5);
  const auto cir = xa_air_l_emit_int(ci, st6);
  const auto svr = xa_air_l_emit1(
    "rsv",
    "val",
    "call.rt",
    al_list(
      al_list(al_sym("imm-sym"), "rt_b_vec_ref"),
      al_list(al_sym("var"), obj_v),
      al_list(al_sym("var"), al_head(cir))
    ),
    al_tail(cir)
  );
  const auto st7 = xa_air_l_close_blk(
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), al_head(bj), al_list(al_list(al_sym("var"), al_head(svr))))),
      nullptr,
      nullptr
    ),
    al_tail(svr)
  );
  const auto resr = xa_air_l_fresh_val("rr_", st7);
  const auto st8 = xa_air_l_open_blk(
    al_head(bj),
    al_list(al_list(al_head(resr), "val", nullptr)),
    nullptr,
    al_tail(resr)
  );
  return al_cons(al_head(resr), st8);
}

/// Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128).
[[nodiscard]] AlVal xa_air_l_symcase_ascii_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_at(s, i) >= int64_t{128}) {
    return nullptr;
  } else {
    return xa_air_l_symcase_ascii_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped).
[[nodiscard]] AlVal xa_air_l_symcase_byte_at(auto s, auto sel) {
  if (sel >= int64_t{0}) {
    return al_at(s, sel);
  } else if (sel == int64_t{-1}) {
    return al_at(s, al_fx_sub(al_len(s), int64_t{1}));
  } else if (sel <= int64_t{-100}) {
    const auto k = al_fx_sub(int64_t{-100}, sel);
    const auto lst = al_fx_sub(al_len(s), int64_t{1});
    return al_at(s, al_if((k < lst), [&]() { return k; }, [&]() { return lst; }));
  } else {
    return al_at(s, al_shr(al_len(s), int64_t{1}));
  }
}

/// Pack symbol length and up to two sampled bytes into a compact hash pre-key.
[[nodiscard]] AlVal xa_air_l_symcase_key(auto s, auto sel1, auto sel2) {
  const auto n = al_len(s);
  const auto b1 = al_if(al_is_null(sel1), [&]() { return int64_t{0}; }, [&]() { return xa_air_l_symcase_byte_at(s, sel1); });
  const auto b2 = al_if(al_is_null(sel2), [&]() { return int64_t{0}; }, [&]() { return xa_air_l_symcase_byte_at(s, sel2); });
  return al_fx_add(al_shl(n, int64_t{16}), al_fx_add(al_shl(b1, int64_t{8}), b2));
}

/// Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys.
[[nodiscard]] AlVal xa_air_l_symcase_key3(auto s, auto sel1, auto sel2, auto sel3) {
  const auto n = al_len(s);
  const auto b1 = xa_air_l_symcase_byte_at(s, sel1);
  const auto b2 = xa_air_l_symcase_byte_at(s, sel2);
  const auto b3 = xa_air_l_symcase_byte_at(s, sel3);
  return (((al_shl(n, int64_t{18}) ^ al_shl(b1, int64_t{11})) ^ al_shl(b2, int64_t{5})) ^ b3);
}

/// Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint).
[[nodiscard]] AlVal xa_air_l_symcase_cands_loop(auto cur, auto lim, auto acc) {
  if (cur >= lim) {
    return al_reverse(al_cons(int64_t{-2}, al_cons(int64_t{-1}, acc)));
  } else {
    return xa_air_l_symcase_cands_loop(al_fx_add(cur, int64_t{1}), lim, al_cons(cur, acc));
  }
}

/// Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names.
[[nodiscard]] AlVal xa_air_l_symcase_clamp_cands_loop(auto cur, auto lim, auto acc) {
  if (cur >= lim) {
    return al_reverse(acc);
  } else {
    return xa_air_l_symcase_clamp_cands_loop(
      al_fx_add(cur, int64_t{1}),
      lim,
      al_cons(al_fx_sub(int64_t{-100}, cur), acc)
    );
  }
}

/// Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search.
[[nodiscard]] AlVal xa_air_l_symcase_take(auto xs, auto n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_air_l_symcase_take(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry.
[[nodiscard]] AlVal xa_air_l_symcase_pair_keys(auto syms, auto sel1, auto sel2, auto seen, auto acc) {
  if (al_is_null(syms)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(syms);
    const auto k = xa_air_l_symcase_key(al_head(it), sel1, sel2);
    if (al_truthy(xa_sb_has_p(k, seen))) {
      return nullptr;
    } else {
      return xa_air_l_symcase_pair_keys(
        al_tail(syms),
        sel1,
        sel2,
        xa_sb_put(k, true, seen),
        al_cons(al_cons(k, it), acc)
      );
    }
  }
}

/// Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry.
[[nodiscard]] AlVal xa_air_l_symcase_pair_keys3(auto syms, auto sel1, auto sel2, auto sel3, auto seen, auto acc) {
  if (al_is_null(syms)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(syms);
    const auto k = xa_air_l_symcase_key3(al_head(it), sel1, sel2, sel3);
    if (al_truthy(xa_sb_has_p(k, seen))) {
      return nullptr;
    } else {
      return xa_air_l_symcase_pair_keys3(
        al_tail(syms),
        sel1,
        sel2,
        sel3,
        xa_sb_put(k, true, seen),
        al_cons(al_cons(k, it), acc)
      );
    }
  }
}

/// Search pairs of byte-offset selectors for a collision-free symbol pre-key.
[[nodiscard]] AlVal xa_air_l_symcase_find_sels2(auto syms, auto c1, auto rem2, auto allc) {
  if (al_is_null(c1)) {
    return nullptr;
  } else if (al_is_null(rem2)) {
    const auto nx = al_tail(c1);
    if (al_is_null(nx) || al_is_null(al_tail(nx))) {
      return nullptr;
    } else {
      return xa_air_l_symcase_find_sels2(syms, nx, al_tail(nx), allc);
    }
  } else {
    const auto res = xa_air_l_symcase_pair_keys(syms, al_head(c1), al_head(rem2), nullptr, nullptr);
    if (!al_is_null(res)) {
      return al_list(al_head(c1), al_head(rem2), res);
    } else {
      return xa_air_l_symcase_find_sels2(syms, c1, al_tail(rem2), allc);
    }
  }
}

/// Try single byte-offset selectors first before falling back to 2-byte selector pairs.
[[nodiscard]] AlVal xa_air_l_symcase_find_sels1(auto syms, auto cands, auto allc) {
  if (al_is_null(cands)) {
    return xa_air_l_symcase_find_sels2(
      syms,
      allc,
      al_if(al_is_pair(allc), [&]() { return al_tail(allc); }, [&]() { return nullptr; }),
      allc
    );
  } else {
    const auto res = xa_air_l_symcase_pair_keys(syms, al_head(cands), nullptr, nullptr, nullptr);
    if (!al_is_null(res)) {
      return al_list(al_head(cands), nullptr, res);
    } else {
      return xa_air_l_symcase_find_sels1(syms, al_tail(cands), allc);
    }
  }
}

/// Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key.
[[nodiscard]] AlVal xa_air_l_symcase_find_sels3(auto syms, auto c1, auto c2, auto c3) {
  if (al_is_null(c1)) {
    return nullptr;
  } else if (al_is_null(c2) || al_is_null(al_tail(c2))) {
    if (al_is_null(al_tail(c1))) {
      return nullptr;
    } else {
      const auto n2 = al_tail(al_tail(c1));
      return xa_air_l_symcase_find_sels3(
        syms,
        al_tail(c1),
        n2,
        al_if(al_is_pair(n2), [&]() { return al_tail(n2); }, [&]() { return nullptr; })
      );
    }
  } else if (al_is_null(c3)) {
    return xa_air_l_symcase_find_sels3(syms, c1, al_tail(c2), al_tail(al_tail(c2)));
  } else {
    const auto r = xa_air_l_symcase_pair_keys3(
      syms,
      al_head(c1),
      al_head(c2),
      al_head(c3),
      nullptr,
      nullptr
    );
    if (!al_is_null(r)) {
      return al_list(al_head(c1), al_head(c2), al_head(c3), r);
    } else {
      return xa_air_l_symcase_find_sels3(syms, c1, c2, al_tail(c3));
    }
  }
}

/// Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols.
[[nodiscard]] AlVal xa_air_l_symcase_find_sels(auto syms, auto minlen, auto maxlen) {
  const auto res0 = xa_air_l_symcase_pair_keys(syms, nullptr, nullptr, nullptr, nullptr);
  if (!al_is_null(res0)) {
    return al_list(nullptr, nullptr, nullptr, res0);
  } else {
    const auto lim = al_if((minlen < int64_t{16}), [&]() { return minlen; }, [&]() { return int64_t{16}; });
    const auto clim = al_if((maxlen < int64_t{16}), [&]() { return maxlen; }, [&]() { return int64_t{16}; });
    const auto cands = xa_append_fast(
      xa_air_l_symcase_cands_loop(int64_t{0}, lim, nullptr),
      xa_air_l_symcase_clamp_cands_loop(lim, clim, nullptr)
    );
    const auto r12 = xa_air_l_symcase_find_sels1(syms, cands, cands);
    if (!al_is_null(r12)) {
      return al_list(al_head(r12), al_nth(int64_t{1}, r12), nullptr, al_nth(int64_t{2}, r12));
    } else {
      const auto r3 = xa_air_l_symcase_pair_keys3(
        syms,
        int64_t{0},
        int64_t{-2},
        int64_t{-1},
        nullptr,
        nullptr
      );
      if (!al_is_null(r3)) {
        return al_list(int64_t{0}, int64_t{-2}, int64_t{-1}, r3);
      } else {
        const auto tc = xa_air_l_symcase_take(cands, int64_t{12}, nullptr);
        return xa_air_l_symcase_find_sels3(
          syms,
          tc,
          al_if(al_is_pair(tc), [&]() { return al_tail(tc); }, [&]() { return nullptr; }),
          al_if((al_is_pair(tc) && al_is_pair(al_tail(tc))), [&]() { return al_tail(al_tail(tc)); }, [&]() { return nullptr; })
        );
      }
    }
  }
}

/// Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing.
[[nodiscard]] AlVal xa_air_l_symcase_next_pow2(auto n, auto p) {
  if (p >= n) {
    return p;
  } else {
    return xa_air_l_symcase_next_pow2(n, al_fx_mul(p, int64_t{2}));
  }
}

/// Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot.
[[nodiscard]] AlVal xa_air_l_symcase_try_slots(auto klist, auto mask, auto mult, auto sh, auto smap) {
  if (al_is_null(klist)) {
    return smap;
  } else {
    const auto it = al_head(klist);
    const auto key = al_head(it);
    const auto slot = (al_shr(al_fx_mul(key, mult), sh) & mask);
    if (al_truthy(xa_sb_has_p(slot, smap))) {
      return nullptr;
    } else {
      return xa_air_l_symcase_try_slots(
        al_tail(klist),
        mask,
        mult,
        sh,
        xa_sb_put(slot, al_tail(it), smap)
      );
    }
  }
}

/// Search candidate right-shift amounts for a collision-free multiplicative perfect hash.
[[nodiscard]] AlVal xa_air_l_symcase_try_shifts(auto klist, auto mask, auto mult, auto shifts) {
  if (al_is_null(shifts)) {
    return nullptr;
  } else {
    const auto sh = al_head(shifts);
    const auto hit = xa_air_l_symcase_try_slots(klist, mask, mult, sh, nullptr);
    if (!al_is_null(hit)) {
      return al_cons(sh, hit);
    } else {
      return xa_air_l_symcase_try_shifts(klist, mask, mult, al_tail(shifts));
    }
  }
}

/// Search candidate hash multipliers for a collision-free slot mapping.
[[nodiscard]] AlVal xa_air_l_symcase_try_mults(auto klist, auto mask, auto mults, auto shifts) {
  if (al_is_null(mults)) {
    return nullptr;
  } else {
    const auto mult = al_head(mults);
    const auto hit = xa_air_l_symcase_try_shifts(klist, mask, mult, shifts);
    if (!al_is_null(hit)) {
      return al_cons(mult, hit);
    } else {
      return xa_air_l_symcase_try_mults(klist, mask, al_tail(mults), shifts);
    }
  }
}

/// Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash.
[[nodiscard]] AlVal xa_air_l_symcase_try_ms(auto klist, auto ms, auto mults, auto shifts) {
  if (al_is_null(ms)) {
    return nullptr;
  } else {
    const auto m = al_head(ms);
    const auto hit = xa_air_l_symcase_try_mults(klist, al_fx_sub(m, int64_t{1}), mults, shifts);
    if (!al_is_null(hit)) {
      return al_list(m, al_head(hit), al_head(al_tail(hit)), al_tail(al_tail(hit)));
    } else {
      return xa_air_l_symcase_try_ms(klist, al_tail(ms), mults, shifts);
    }
  }
}

/// Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil.
[[nodiscard]] AlVal xa_air_l_symcase_solve(auto syms, auto cnt, auto minlen, auto maxlen) {
  const auto sels = xa_air_l_symcase_find_sels(syms, minlen, maxlen);
  if (al_is_null(sels)) {
    return nullptr;
  } else {
    const auto sel1 = al_head(sels);
    const auto sel2 = al_nth(int64_t{1}, sels);
    const auto sel3 = al_nth(int64_t{2}, sels);
    const auto klist = al_nth(int64_t{3}, sels);
    const auto m0 = xa_air_l_symcase_next_pow2(cnt, int64_t{4});
    const auto m1 = al_if((al_fx_mul(m0, int64_t{2}) < int64_t{256}), [&]() { return al_fx_mul(m0, int64_t{2}); }, [&]() { return int64_t{256}; });
    const auto m2 = al_if((al_fx_mul(m0, int64_t{4}) < int64_t{256}), [&]() { return al_fx_mul(m0, int64_t{4}); }, [&]() { return int64_t{256}; });
    const auto ms = [&]() -> AlVal {
      if (m0 > int64_t{256}) {
        return nullptr;
      } else if (m0 == int64_t{256}) {
        return al_list(int64_t{256});
      } else if (m1 == m2) {
        return al_list(m0, m1);
      } else {
        return al_list(m0, m1, m2);
      }
    }();
    const auto s1 = al_list(
      int64_t{16},
      int64_t{8},
      int64_t{0},
      int64_t{12},
      int64_t{4},
      int64_t{20},
      int64_t{24},
      int64_t{28},
      int64_t{22},
      int64_t{18},
      int64_t{14},
      int64_t{10},
      int64_t{6},
      int64_t{2},
      int64_t{26},
      int64_t{30},
      int64_t{32},
      int64_t{34},
      int64_t{36}
    );
    const auto h1 = xa_air_l_symcase_try_ms(
      klist,
      ms,
      al_list(int64_t{1}),
      al_list(
        int64_t{0},
        int64_t{8},
        int64_t{16},
        int64_t{1},
        int64_t{2},
        int64_t{4},
        int64_t{12},
        int64_t{20}
      )
    );
    const auto sol = [&]() -> AlVal {
      if (!al_is_null(h1)) {
        return h1;
      } else {
        return xa_air_l_symcase_try_ms(
          klist,
          ms,
          al_list(
            int64_t{1103515245},
            int64_t{1664525},
            int64_t{2147483629},
            int64_t{1597334677},
            int64_t{2050157723},
            int64_t{1839767929},
            int64_t{134775813},
            int64_t{2000000033},
            int64_t{1013904223},
            int64_t{48271}
          ),
          s1
        );
      }
    }();
    if (al_is_null(sol)) {
      return nullptr;
    } else {
      return al_list(
        sel1,
        sel2,
        al_head(sol),
        al_nth(int64_t{1}, sol),
        al_nth(int64_t{2}, sol),
        al_nth(int64_t{3}, sol),
        sel3
      );
    }
  }
}

/// Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search.
[[nodiscard]] AlVal xa_air_l_symcase_prefix_slots(auto syms, auto mask, auto slots) {
  if (al_is_null(syms)) {
    return slots;
  } else {
    const auto it = al_head(syms);
    const auto s = al_head(it);
    const auto k = (al_fx_add(al_at_c<0>(s), al_shl(al_len(s), int64_t{2})) & mask);
    const auto bucket = xa_sb_get_val(k, slots);
    if (al_is_pair(bucket) && al_is_pair(al_tail(bucket)) && al_is_pair(al_tail(al_tail(bucket)))) {
      return nullptr;
    } else {
      return xa_air_l_symcase_prefix_slots(
        al_tail(syms),
        mask,
        xa_sb_put(k, al_cons(al_tail(it), bucket), slots)
      );
    }
  }
}

/// Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names.
[[nodiscard]] AlVal xa_air_l_symcase_prefix(auto syms, auto cnt) {
  if ((cnt >= int64_t{12}) && (cnt <= int64_t{64})) {
    const auto n = xa_air_l_symcase_next_pow2(al_fx_mul(cnt, int64_t{2}), int64_t{32});
    const auto slots = xa_air_l_symcase_prefix_slots(syms, al_fx_sub(n, int64_t{1}), AlMap{});
    if (al_is_null(slots)) {
      return nullptr;
    } else {
      return al_list(al_sym("prefix"), n, slots);
    }
  } else {
    return nullptr;
  }
}

/// Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match.
[[nodiscard]] AlVal xa_air_l_case_scan_keys(auto keys, auto arm_idx, auto pst, auto kept_p) {
  if (al_is_null(keys)) {
    return al_cons(kept_p, pst);
  } else {
    const auto k = al_head(keys);
    const auto rem = al_tail(keys);
    const auto seen_sym = al_nth(int64_t{0}, pst);
    const auto seen_fx = al_nth(int64_t{1}, pst);
    const auto seen_nil = al_nth(int64_t{2}, pst);
    const auto t_arm = al_nth(int64_t{3}, pst);
    const auto pi = al_nth(int64_t{4}, pst);
    const auto nonphf = al_nth(int64_t{5}, pst);
    const auto fi = al_nth(int64_t{6}, pst);
    const auto all_rev = al_nth(int64_t{7}, pst);
    if (al_is_null(k)) {
      if (al_truthy(seen_nil)) {
        return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p);
      } else {
        return xa_air_l_case_scan_keys(
          rem,
          arm_idx,
          al_list(
            seen_sym,
            seen_fx,
            true,
            t_arm,
            pi,
            nonphf,
            fi,
            al_cons(al_list(nullptr, nullptr, arm_idx), all_rev)
          ),
          true
        );
      }
    } else if (al_eq(k, true) || (al_is_sym(k) && al_equal(al_string_downcase(al_str(k)), "t"))) {
      if (!al_is_null(t_arm)) {
        return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p);
      } else {
        return xa_air_l_case_scan_keys(
          rem,
          arm_idx,
          al_list(
            seen_sym,
            seen_fx,
            seen_nil,
            arm_idx,
            pi,
            nonphf,
            fi,
            al_cons(al_list(true, true, arm_idx), all_rev)
          ),
          true
        );
      }
    } else if (al_is_sym(k)) {
      const auto orig = al_str(k);
      const auto low = al_string_downcase(orig);
      if (al_truthy(xa_sb_has_p(low, seen_sym))) {
        return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p);
      } else {
        const auto nsym = xa_sb_put(low, true, seen_sym);
        const auto slen = al_len(low);
        if ((slen >= int64_t{1}) &&
          (slen < int64_t{256}) &&
          al_truthy(xa_air_l_symcase_ascii_p(low, int64_t{0}, slen))) {
          const auto pc = al_nth(int64_t{1}, pi);
          const auto nmin = [&]() -> AlVal {
            if (pc == int64_t{0}) {
              return slen;
            } else if (slen < al_nth(int64_t{2}, pi)) {
              return slen;
            } else {
              return al_nth(int64_t{2}, pi);
            }
          }();
          const auto nmax = [&]() -> AlVal {
            if (pc == int64_t{0}) {
              return slen;
            } else if (slen > al_nth(int64_t{3}, pi)) {
              return slen;
            } else {
              return al_nth(int64_t{3}, pi);
            }
          }();
          const auto npi = al_list(
            al_cons(al_list(low, orig, arm_idx), al_nth(int64_t{0}, pi)),
            al_fx_add(pc, int64_t{1}),
            nmin,
            nmax
          );
          return xa_air_l_case_scan_keys(
            rem,
            arm_idx,
            al_list(
              nsym,
              seen_fx,
              seen_nil,
              t_arm,
              npi,
              nonphf,
              fi,
              al_cons(al_list(al_sym("phf-sym"), orig, arm_idx), all_rev)
            ),
            true
          );
        } else {
          return xa_air_l_case_scan_keys(
            rem,
            arm_idx,
            al_list(
              nsym,
              seen_fx,
              seen_nil,
              t_arm,
              pi,
              al_cons(al_list(orig, arm_idx), nonphf),
              fi,
              al_cons(al_list(al_sym("nonphf-sym"), orig, arm_idx), all_rev)
            ),
            true
          );
        }
      }
    } else if (al_is_int(k) && (!al_is_f64(k)) && al_truthy(xa_air_l_fixnum_fits(k))) {
      if (al_truthy(xa_sb_has_p(k, seen_fx))) {
        return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p);
      } else {
        const auto nfx = xa_sb_put(k, true, seen_fx);
        const auto fc = al_nth(int64_t{1}, fi);
        const auto nmin = [&]() -> AlVal {
          if (fc == int64_t{0}) {
            return k;
          } else if (k < al_nth(int64_t{2}, fi)) {
            return k;
          } else {
            return al_nth(int64_t{2}, fi);
          }
        }();
        const auto nmax = [&]() -> AlVal {
          if (fc == int64_t{0}) {
            return k;
          } else if (k > al_nth(int64_t{3}, fi)) {
            return k;
          } else {
            return al_nth(int64_t{3}, fi);
          }
        }();
        const auto nfi = al_list(
          al_cons(al_cons(k, arm_idx), al_nth(int64_t{0}, fi)),
          al_fx_add(fc, int64_t{1}),
          nmin,
          nmax
        );
        return xa_air_l_case_scan_keys(
          rem,
          arm_idx,
          al_list(
            seen_sym,
            nfx,
            seen_nil,
            t_arm,
            pi,
            nonphf,
            nfi,
            al_cons(al_list(al_sym("fix"), k, arm_idx), all_rev)
          ),
          true
        );
      }
    } else {
      return xa_air_l_case_scan_keys(
        rem,
        arm_idx,
        al_list(
          seen_sym,
          seen_fx,
          seen_nil,
          t_arm,
          pi,
          nonphf,
          fi,
          al_cons(al_list(al_sym("other"), k, arm_idx), all_rev)
        ),
        true
      );
    }
  }
}

/// Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax.
[[nodiscard]] AlVal xa_air_l_case_scan_clauses(auto cls, auto pst, auto arms_rev, auto next_arm) {
  if (al_is_null(cls)) {
    return al_list(pst, al_reverse(arms_rev), nullptr);
  } else {
    const auto cl = al_head(cls);
    const auto rem = al_tail(cls);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return nullptr;
    } else {
      const auto hd = al_head(cl);
      const auto body = al_tail(cl);
      if (al_truthy(xa_air_l_is_case_default_p(hd))) {
        return al_list(pst, al_reverse(arms_rev), body);
      } else if (al_is_pair(hd) && (!al_truthy(xa_air_proper_list_p(hd)))) {
        return nullptr;
      } else {
        const auto keys = [&]() -> AlVal {
          if (al_is_null(hd)) {
            return nullptr;
          } else if (al_is_pair(hd)) {
            return hd;
          } else {
            return al_list(hd);
          }
        }();
        if (al_is_null(keys)) {
          return xa_air_l_case_scan_clauses(rem, pst, arms_rev, next_arm);
        } else {
          const auto kr = xa_air_l_case_scan_keys(keys, next_arm, pst, nullptr);
          if (al_truthy(al_head(kr))) {
            return xa_air_l_case_scan_clauses(
              rem,
              al_tail(kr),
              al_cons(al_cons(next_arm, body), arms_rev),
              al_fx_add(next_arm, int64_t{1})
            );
          } else {
            return xa_air_l_case_scan_clauses(rem, al_tail(kr), arms_rev, next_arm);
          }
        }
      }
    }
  }
}

/// Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch.
[[nodiscard]] AlVal xa_air_l_case_filter_rem(auto items, auto use_sym, auto use_fx, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto kd = al_nth(int64_t{0}, it);
    const auto rem = al_tail(items);
    if (al_eq(kd, al_sym("phf-sym")) || al_eq(kd, al_sym("nonphf-sym"))) {
      if (al_truthy(use_sym)) {
        return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc);
      } else {
        return xa_air_l_case_filter_rem(
          rem,
          use_sym,
          use_fx,
          al_cons(al_list(al_sym("sym"), al_nth(int64_t{1}, it), al_nth(int64_t{2}, it)), acc)
        );
      }
    } else if (al_eq(kd, true)) {
      if (al_truthy(use_sym)) {
        return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc);
      } else {
        return xa_air_l_case_filter_rem(rem, use_sym, use_fx, al_cons(it, acc));
      }
    } else if (al_eq(kd, al_sym("fix"))) {
      if (al_truthy(use_fx)) {
        return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc);
      } else {
        return xa_air_l_case_filter_rem(rem, use_sym, use_fx, al_cons(it, acc));
      }
    } else {
      return xa_air_l_case_filter_rem(rem, use_sym, use_fx, al_cons(it, acc));
    }
  }
}

/// Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain.
[[nodiscard]] AlVal xa_air_l_case_plan(auto cls) {
  const auto init_pst = al_list(
    AlMap{},
    AlMap{},
    nullptr,
    nullptr,
    al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0}),
    nullptr,
    al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0}),
    nullptr
  );
  const auto sc = xa_air_l_case_scan_clauses(cls, init_pst, nullptr, int64_t{0});
  if (al_is_null(sc)) {
    return nullptr;
  } else {
    const auto pst = al_nth(int64_t{0}, sc);
    const auto arms = al_nth(int64_t{1}, sc);
    const auto def_body = al_nth(int64_t{2}, sc);
    const auto t_arm = al_nth(int64_t{3}, pst);
    const auto pi = al_nth(int64_t{4}, pst);
    const auto phf_syms = al_reverse(al_nth(int64_t{0}, pi));
    const auto phf_cnt = al_nth(int64_t{1}, pi);
    const auto phf_min = al_nth(int64_t{2}, pi);
    const auto phf_max = al_nth(int64_t{3}, pi);
    const auto nonphf = al_reverse(al_nth(int64_t{5}, pst));
    const auto fi = al_nth(int64_t{6}, pst);
    const auto fx_items = al_reverse(al_nth(int64_t{0}, fi));
    const auto fx_cnt = al_nth(int64_t{1}, fi);
    const auto fx_min = al_nth(int64_t{2}, fi);
    const auto fx_max = al_nth(int64_t{3}, fi);
    const auto all_items = al_reverse(al_nth(int64_t{7}, pst));
    const auto prefix = xa_air_l_symcase_prefix(phf_syms, phf_cnt);
    const auto sol = [&]() -> AlVal {
      if (al_truthy(prefix)) {
        return prefix;
      } else if ((phf_cnt >= int64_t{4}) && (phf_cnt <= int64_t{256})) {
        return xa_air_l_symcase_solve(phf_syms, phf_cnt, phf_min, phf_max);
      } else {
        return nullptr;
      }
    }();
    const auto use_sym = (!al_is_null(sol));
    const auto use_fx = (fx_cnt >= int64_t{4});
    if ((!al_truthy(use_sym)) && (!al_truthy(use_fx))) {
      return nullptr;
    } else {
      const auto sym_spec = al_if(al_truthy(use_sym), [&]() { return al_list(sol, phf_min, phf_max, t_arm, nonphf); }, [&]() { return nullptr; });
      const auto fx_spec = al_if(al_truthy(use_fx), [&]() { return al_list(fx_items, fx_cnt, fx_min, fx_max); }, [&]() { return nullptr; });
      const auto rem_items = xa_air_l_case_filter_rem(all_items, use_sym, use_fx, nullptr);
      return al_list(arms, def_body, sym_spec, fx_spec, rem_items);
    }
  }
}

/// Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`.
[[nodiscard]] AlVal xa_air_l_case_alloc_arms(auto arms, auto ab_map, auto ab_acc, auto st) {
  if (al_is_null(arms)) {
    return al_list(ab_map, al_reverse(ab_acc), st);
  } else {
    const auto a = al_head(arms);
    const auto br = xa_air_l_fresh_blk("csa_", st);
    const auto ab = al_head(br);
    return xa_air_l_case_alloc_arms(
      al_tail(arms),
      xa_sb_put(al_head(a), ab, ab_map),
      al_cons(al_cons(ab, al_tail(a)), ab_acc),
      al_tail(br)
    );
  }
}

/// Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`).
[[nodiscard]] AlVal xa_air_l_symcase_emit_byte(auto nm, auto ln, auto lm1_opt, auto sel, auto st) {
  if (sel >= int64_t{0}) {
    const auto rb = xa_air_l_emit1(
      "csb",
      "i8",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), nm),
        al_list(al_sym("imm-i"), al_fx_add(int64_t{14}, sel))
      ),
      st
    );
    return xa_air_l_emit1(
      "csbz",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(rb))),
      al_tail(rb)
    );
  } else if (sel == int64_t{-1}) {
    const auto ri = [&]() -> AlVal {
      if (al_is_null(lm1_opt)) {
        return xa_air_l_emit1(
          "csi",
          "i64",
          "l.sub",
          al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{1})),
          st
        );
      } else {
        return al_cons(lm1_opt, st);
      }
    }();
    const auto rb = xa_air_l_emit1(
      "csb",
      "i8",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), nm),
        al_list(al_sym("var"), al_head(ri)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{14})
      ),
      al_tail(ri)
    );
    return xa_air_l_emit1(
      "csbz",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(rb))),
      al_tail(rb)
    );
  } else if (sel <= int64_t{-100}) {
    const auto k = al_fx_sub(int64_t{-100}, sel);
    const auto rl = [&]() -> AlVal {
      if (al_is_null(lm1_opt)) {
        return xa_air_l_emit1(
          "csl",
          "i64",
          "l.sub",
          al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{1})),
          st
        );
      } else {
        return al_cons(lm1_opt, st);
      }
    }();
    const auto rc = xa_air_l_emit1(
      "csc",
      "b1",
      "l.ult",
      al_list(al_list(al_sym("var"), al_head(rl)), al_list(al_sym("imm-i"), k)),
      al_tail(rl)
    );
    const auto ri = xa_air_l_emit1(
      "csi",
      "i64",
      "l.select",
      al_list(
        al_list(al_sym("var"), al_head(rc)),
        al_list(al_sym("var"), al_head(rl)),
        al_list(al_sym("imm-i"), k)
      ),
      al_tail(rc)
    );
    const auto rb = xa_air_l_emit1(
      "csb",
      "i8",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), nm),
        al_list(al_sym("var"), al_head(ri)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{14})
      ),
      al_tail(ri)
    );
    return xa_air_l_emit1(
      "csbz",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(rb))),
      al_tail(rb)
    );
  } else {
    const auto ri = xa_air_l_emit1(
      "csi",
      "i64",
      "l.shr",
      al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{1})),
      st
    );
    const auto rb = xa_air_l_emit1(
      "csb",
      "i8",
      "l.loadx",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), nm),
        al_list(al_sym("var"), al_head(ri)),
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), int64_t{14})
      ),
      al_tail(ri)
    );
    return xa_air_l_emit1(
      "csbz",
      "i64",
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(rb))),
      al_tail(rb)
    );
  }
}

/// Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`.
[[nodiscard]] AlVal xa_air_l_symcase_emit_key(auto nm, auto ln, auto lm1_opt, auto sel1, auto sel2, auto sel3, auto st) {
  if (!al_is_null(sel3)) {
    const auto k0 = xa_air_l_emit1(
      "csk",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{18})),
      st
    );
    const auto b1 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, al_tail(k0));
    const auto s1 = xa_air_l_emit1(
      "css",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(b1)), al_list(al_sym("imm-i"), int64_t{11})),
      al_tail(b1)
    );
    const auto k1 = xa_air_l_emit1(
      "csk",
      "i64",
      "l.xor",
      al_list(al_list(al_sym("var"), al_head(k0)), al_list(al_sym("var"), al_head(s1))),
      al_tail(s1)
    );
    const auto b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, al_tail(k1));
    const auto s2 = xa_air_l_emit1(
      "css",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(b2)), al_list(al_sym("imm-i"), int64_t{5})),
      al_tail(b2)
    );
    const auto k2 = xa_air_l_emit1(
      "csk",
      "i64",
      "l.xor",
      al_list(al_list(al_sym("var"), al_head(k1)), al_list(al_sym("var"), al_head(s2))),
      al_tail(s2)
    );
    const auto b3 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel3, al_tail(k2));
    return xa_air_l_emit1(
      "csk",
      "i64",
      "l.xor",
      al_list(al_list(al_sym("var"), al_head(k2)), al_list(al_sym("var"), al_head(b3))),
      al_tail(b3)
    );
  } else {
    const auto k0 = xa_air_l_emit1(
      "csk",
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{16})),
      st
    );
    const auto k1 = [&]() -> AlVal {
      if (al_is_null(sel1)) {
        return k0;
      } else {
        const auto b1 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, al_tail(k0));
        const auto s1 = xa_air_l_emit1(
          "css",
          "i64",
          "l.shl",
          al_list(al_list(al_sym("var"), al_head(b1)), al_list(al_sym("imm-i"), int64_t{8})),
          al_tail(b1)
        );
        return xa_air_l_emit1(
          "csk",
          "i64",
          "l.or",
          al_list(al_list(al_sym("var"), al_head(k0)), al_list(al_sym("var"), al_head(s1))),
          al_tail(s1)
        );
      }
    }();
    if (al_is_null(sel2)) {
      return k1;
    } else {
      const auto b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, al_tail(k1));
      return xa_air_l_emit1(
        "csk",
        "i64",
        "l.or",
        al_list(al_list(al_sym("var"), al_head(k1)), al_list(al_sym("var"), al_head(b2))),
        al_tail(b2)
      );
    }
  }
}

/// Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot.
[[nodiscard]] AlVal xa_air_l_symcase_build_slots(auto idx, auto lim, auto smap, auto ab_map, auto miss_b, auto margs, auto sw_acc, auto sb_acc, auto st) {
  if (idx >= lim) {
    return al_list(al_reverse(sw_acc), al_reverse(sb_acc), st);
  } else {
    const auto hit = xa_sb_get_val(idx, smap);
    if (al_is_null(hit)) {
      return xa_air_l_symcase_build_slots(
        al_fx_add(idx, int64_t{1}),
        lim,
        smap,
        ab_map,
        miss_b,
        margs,
        al_cons(al_list(al_sym("sw-arm"), idx, al_list(al_sym("blk-ref"), miss_b, margs)), sw_acc),
        sb_acc,
        st
      );
    } else {
      const auto br = xa_air_l_fresh_blk("css_", st);
      const auto sb = al_head(br);
      const auto ab = xa_sb_get_val(al_nth(int64_t{2}, hit), ab_map);
      return xa_air_l_symcase_build_slots(
        al_fx_add(idx, int64_t{1}),
        lim,
        smap,
        ab_map,
        miss_b,
        margs,
        al_cons(al_list(al_sym("sw-arm"), idx, al_list(al_sym("blk-ref"), sb, margs)), sw_acc),
        al_cons(al_list(sb, al_nth(int64_t{1}, hit), ab), sb_acc),
        al_tail(br)
      );
    }
  }
}

/// Emit exact `h.eq` symbol verification blocks for every occupied PHF slot.
[[nodiscard]] AlVal xa_air_l_symcase_emit_slot_blks(auto sblks, auto subj, auto miss_b, auto st) {
  if (al_is_null(sblks)) {
    return st;
  } else {
    const auto it = al_head(sblks);
    const auto sb = al_nth(int64_t{0}, it);
    const auto orig = al_nth(int64_t{1}, it);
    const auto ab = al_nth(int64_t{2}, it);
    const auto st1 = xa_air_l_open_blk_mut(sb, nullptr, nullptr, st);
    const auto sr = xa_air_l_emit_sym(orig, st1);
    const auto er = xa_air_l_emit1(
      "cse",
      "b1",
      "h.eq",
      al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(sr))),
      al_tail(sr)
    );
    const auto st2 = xa_air_l_close_blk(xa_air_l_br_term(al_head(er), ab, miss_b, al_tail(er)), al_tail(er));
    return xa_air_l_symcase_emit_slot_blks(al_tail(sblks), subj, miss_b, st2);
  }
}

/// Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII).
[[nodiscard]] AlVal xa_air_l_symcase_emit_nonphf(auto items, auto subj, auto ab_map, auto def_b, auto st) {
  const auto it = al_head(items);
  const auto rem = al_tail(items);
  const auto ab = xa_sb_get_val(al_nth(int64_t{1}, it), ab_map);
  const auto sr = xa_air_l_emit_sym(al_nth(int64_t{0}, it), st);
  const auto er = xa_air_l_emit1(
    "csne",
    "b1",
    "h.eq",
    al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(sr))),
    al_tail(sr)
  );
  if (al_is_null(rem)) {
    return xa_air_l_close_blk(xa_air_l_br_term(al_head(er), ab, def_b, al_tail(er)), al_tail(er));
  } else {
    const auto br = xa_air_l_fresh_blk("csnt_", al_tail(er));
    const auto nb = al_head(br);
    [[maybe_unused]] const auto _x_th_1 = br;
    [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(xa_air_l_br_term(al_head(er), ab, nb, al_tail(br)), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk_mut(nb, nullptr, nullptr, _x_th_3);
    return xa_air_l_symcase_emit_nonphf(rem, subj, ab_map, def_b, _x_th_4);
  }
}

/// Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback.
[[nodiscard]] AlVal xa_air_l_symcase_prefix_arms(auto idx, auto n, auto slots, auto miss_b, auto margs, auto arms, auto checks, auto st) {
  if (idx >= n) {
    return al_list(al_reverse(arms), checks, st);
  } else {
    const auto bucket = xa_sb_get_val(idx, slots);
    const auto b = al_if(al_is_null(bucket), [&]() { return al_cons(miss_b, st); }, [&]() { return xa_air_l_fresh_blk("csp_", st); });
    return xa_air_l_symcase_prefix_arms(
      al_fx_add(idx, int64_t{1}),
      n,
      slots,
      miss_b,
      margs,
      al_cons(al_list(al_sym("sw-arm"), idx, al_list(al_sym("blk-ref"), al_head(b), margs)), arms),
      al_if(al_is_null(bucket), [&]() { return checks; }, [&]() { return al_cons(al_cons(al_head(b), bucket), checks); }),
      al_tail(b)
    );
  }
}

/// Compare the interned symbol, not just the hash, so an unlisted name can never select a case body.
[[nodiscard]] AlVal xa_air_l_symcase_prefix_checks(auto checks, auto subj, auto ab_map, auto miss_b, auto st) {
  if (al_is_null(checks)) {
    return st;
  } else {
    const auto entry = al_head(checks);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_air_l_open_blk_mut(al_head(entry), nullptr, nullptr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_symcase_emit_nonphf(al_reverse(al_tail(entry)), subj, ab_map, miss_b, _x_th_2);
    return xa_air_l_symcase_prefix_checks(al_tail(checks), subj, ab_map, miss_b, _x_th_3);
  }
}

/// Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero.
[[nodiscard]] AlVal xa_air_l_symcase_emit_prefix(auto nm, auto ln, auto subj, auto sol, auto ab_map, auto miss_b, auto st) {
  const auto n = al_nth(int64_t{1}, sol);
  const auto br = xa_air_l_symcase_emit_byte(nm, ln, nullptr, int64_t{0}, st);
  const auto lr = xa_air_l_emit1(
    "cspl",
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(br)
  );
  const auto kr = xa_air_l_emit1(
    "cspk",
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(br)), al_list(al_sym("var"), al_head(lr))),
    al_tail(lr)
  );
  const auto sr = xa_air_l_emit1(
    "csps",
    "i64",
    "l.and",
    al_list(
      al_list(al_sym("var"), al_head(kr)),
      al_list(al_sym("imm-i"), al_fx_sub(n, int64_t{1}))
    ),
    al_tail(kr)
  );
  const auto margs = xa_air_l_mut_blk_args(al_tail(sr));
  const auto ar = xa_air_l_symcase_prefix_arms(
    int64_t{0},
    n,
    al_nth(int64_t{2}, sol),
    miss_b,
    margs,
    nullptr,
    nullptr,
    al_tail(sr)
  );
  const auto sw = xa_air_mk_term(
    "switch",
    al_cons(al_list(al_sym("var"), al_head(sr)), xa_append_fast(
      al_nth(int64_t{0}, ar),
      al_list(al_list(al_sym("blk-ref"), miss_b, margs))
    )),
    nullptr,
    nullptr
  );
  const auto st1 = xa_air_l_close_blk(sw, al_nth(int64_t{2}, ar));
  return xa_air_l_symcase_prefix_checks(al_nth(int64_t{1}, ar), subj, ab_map, miss_b, st1);
}

/// Emit the O(1) symbol dispatch subgraph and check its candidate names by identity.
[[nodiscard]] AlVal xa_air_l_symcase_emit(auto sym_b, auto subj, auto sym_spec, auto ab_map, auto def_b, auto st) {
  const auto sol = al_nth(int64_t{0}, sym_spec);
  const auto t_arm = al_nth(int64_t{3}, sym_spec);
  const auto nonphf = al_nth(int64_t{4}, sym_spec);
  const auto mr = al_if(al_is_null(nonphf), [&]() { return al_cons(def_b, st); }, [&]() { return xa_air_l_fresh_blk("csnp_", st); });
  const auto miss_b = al_head(mr);
  const auto st0 = xa_air_l_open_blk_mut(sym_b, nullptr, nullptr, al_tail(mr));
  const auto st1 = [&]() -> AlVal {
    if (al_is_null(t_arm)) {
      return st0;
    } else {
      const auto tab = xa_sb_get_val(t_arm, ab_map);
      const auto tv = xa_air_l_emit_t(st0);
      const auto te = xa_air_l_emit1(
        "cst",
        "b1",
        "h.eq",
        al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(tv))),
        al_tail(tv)
      );
      const auto bp = xa_air_l_fresh_blk("csph_", al_tail(te));
      [[maybe_unused]] const auto _x_th_1 = bp;
      [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(te), tab, al_head(bp), al_tail(bp)),
        _x_th_2
      );
      return xa_air_l_open_blk_mut(al_head(bp), nullptr, nullptr, _x_th_3);
    }
  }();
  const auto subjr = xa_air_l_emit1(
    "cssr",
    "val",
    "h.refine",
    al_list(
      al_list(al_sym("var"), subj),
      al_list(al_sym("imm-fact"), al_list("kind", "symbol"))
    ),
    st1
  );
  const auto nmr = xa_air_l_emit1(
    "csnm",
    "val",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "val"),
      al_list(al_sym("var"), al_head(subjr)),
      al_list(al_sym("imm-i"), int64_t{5})
    ),
    al_tail(subjr)
  );
  const auto nm = al_head(nmr);
  const auto lnr = xa_air_l_emit1(
    "csln",
    "i64",
    "l.load",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), nm),
      al_list(al_sym("imm-i"), int64_t{6})
    ),
    al_tail(nmr)
  );
  const auto ln = al_head(lnr);
  const auto st2 = al_if(al_eq(al_head(sol), al_sym("prefix")), [&]() { return xa_air_l_symcase_emit_prefix(nm, ln, subj, sol, ab_map, miss_b, al_tail(lnr)); }, [&]() { return xa_air_l_symcase_emit_phf(nm, ln, subj, sym_spec, ab_map, miss_b, al_tail(lnr)); });
  if (al_is_null(nonphf)) {
    return st2;
  } else {
    return xa_air_l_symcase_emit_nonphf(
      nonphf,
      subj,
      ab_map,
      def_b,
      xa_air_l_open_blk_mut(miss_b, nullptr, nullptr, st2)
    );
  }
}

/// Emit the multiplicative PHF when the bounded prefix buckets are unsuitable.
[[nodiscard]] AlVal xa_air_l_symcase_emit_phf(auto nm, auto ln, auto subj, auto sym_spec, auto ab_map, auto miss_b, auto st) {
  const auto sol = al_nth(int64_t{0}, sym_spec);
  const auto minlen = al_nth(int64_t{1}, sym_spec);
  const auto maxlen = al_nth(int64_t{2}, sym_spec);
  const auto sel1 = al_nth(int64_t{0}, sol);
  const auto sel2 = al_nth(int64_t{1}, sol);
  const auto msz = al_nth(int64_t{2}, sol);
  const auto mult = al_nth(int64_t{3}, sol);
  const auto sh = al_nth(int64_t{4}, sol);
  const auto smap = al_nth(int64_t{5}, sol);
  const auto sel3 = al_nth(int64_t{6}, sol);
  const auto lres = [&]() -> AlVal {
    if (minlen == maxlen) {
      const auto r = xa_air_l_emit1(
        "cslk",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), minlen)),
        st
      );
      return al_list(nullptr, al_head(r), al_tail(r));
    } else {
      const auto dr = xa_air_l_emit1(
        "csld",
        "i64",
        "l.sub",
        al_list(al_list(al_sym("var"), ln), al_list(al_sym("imm-i"), minlen)),
        st
      );
      const auto r = xa_air_l_emit1(
        "cslk",
        "b1",
        "l.ule",
        al_list(
          al_list(al_sym("var"), al_head(dr)),
          al_list(al_sym("imm-i"), al_fx_sub(maxlen, minlen))
        ),
        al_tail(dr)
      );
      return al_list(
        al_if((minlen == int64_t{1}), [&]() { return al_head(dr); }, [&]() { return nullptr; }),
        al_head(r),
        al_tail(r)
      );
    }
  }();
  const auto lm1_opt = al_nth(int64_t{0}, lres);
  const auto lok_v = al_nth(int64_t{1}, lres);
  const auto bh = xa_air_l_fresh_blk("csh_", al_nth(int64_t{2}, lres));
  const auto st2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = bh;
    [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(xa_air_l_br_term(lok_v, al_head(bh), miss_b, al_tail(bh)), _x_th_2);
    return xa_air_l_open_blk_mut(al_head(bh), nullptr, nullptr, _x_th_3);
  }();
  const auto sr = [&]() -> AlVal {
    if (al_is_null(sel1) &&
      al_is_null(sel2) &&
      al_is_null(sel3) &&
      (mult == int64_t{1}) &&
      (sh == int64_t{16})) {
      return al_cons(ln, st2);
    } else {
      const auto kr = xa_air_l_symcase_emit_key(nm, ln, lm1_opt, sel1, sel2, sel3, st2);
      const auto pr = [&]() -> AlVal {
        if (mult == int64_t{1}) {
          return kr;
        } else {
          return xa_air_l_emit1(
            "csm",
            "i64",
            "l.mul",
            al_list(al_list(al_sym("var"), al_head(kr)), al_list(al_sym("imm-i"), mult)),
            al_tail(kr)
          );
        }
      }();
      if (sh == int64_t{0}) {
        return pr;
      } else {
        return xa_air_l_emit1(
          "csh",
          "i64",
          "l.shr",
          al_list(al_list(al_sym("var"), al_head(pr)), al_list(al_sym("imm-i"), sh)),
          al_tail(pr)
        );
      }
    }
  }();
  const auto slr = xa_air_l_emit1(
    "cssl",
    "i64",
    "l.and",
    al_list(
      al_list(al_sym("var"), al_head(sr)),
      al_list(al_sym("imm-i"), al_fx_sub(msz, int64_t{1}))
    ),
    al_tail(sr)
  );
  const auto margs = xa_air_l_mut_blk_args(al_tail(slr));
  const auto slb = xa_air_l_symcase_build_slots(
    int64_t{0},
    msz,
    smap,
    ab_map,
    miss_b,
    margs,
    nullptr,
    nullptr,
    al_tail(slr)
  );
  const auto sw_arms = al_nth(int64_t{0}, slb);
  const auto sblks = al_nth(int64_t{1}, slb);
  const auto sw_term = xa_air_mk_term(
    "switch",
    al_cons(al_list(al_sym("var"), al_head(slr)), xa_append_fast(sw_arms, al_list(al_list(al_sym("blk-ref"), miss_b, margs)))),
    nullptr,
    nullptr
  );
  const auto st3 = xa_air_l_close_blk(sw_term, al_nth(int64_t{2}, slb));
  return xa_air_l_symcase_emit_slot_blks(sblks, subj, miss_b, st3);
}

/// Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort.
[[nodiscard]] AlVal xa_air_l_case_fx_runs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_l_case_fx_runs(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key.
[[nodiscard]] AlVal xa_air_l_case_fx_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(a)) < al_head(al_head(b))) {
    return xa_air_l_case_fx_merge(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_l_case_fx_merge(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Perform one pairwise merge pass over a list of sorted fixnum-key runs.
[[nodiscard]] AlVal xa_air_l_case_fx_merge_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_air_l_case_fx_merge_pass(
      al_tail(al_tail(runs)),
      al_cons(xa_air_l_case_fx_merge(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort.
[[nodiscard]] AlVal xa_air_l_case_fx_sort_loop(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_merge_pass(runs, nullptr));
  }
}

/// Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block.
[[nodiscard]] AlVal xa_air_l_case_fx_mk_arms(auto items, auto ab_map, auto margs, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto ab = xa_sb_get_val(al_tail(it), ab_map);
    return xa_air_l_case_fx_mk_arms(
      al_tail(items),
      ab_map,
      margs,
      al_cons(al_list(al_sym("sw-arm"), al_head(it), al_list(al_sym("blk-ref"), ab, margs)), acc)
    );
  }
}

/// Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist.
[[nodiscard]] AlVal xa_air_l_case_fx_emit_bst(auto work, auto arr, auto kv, auto ab_map, auto def_b, auto st) {
  if (al_is_null(work)) {
    return st;
  } else {
    const auto item = al_head(work);
    const auto rem = al_tail(work);
    const auto blk = al_nth(int64_t{0}, item);
    const auto lo = al_nth(int64_t{1}, item);
    const auto hi = al_nth(int64_t{2}, item);
    const auto open_p = al_nth(int64_t{3}, item);
    const auto n = al_fx_sub(hi, lo);
    const auto st0 = al_if(al_truthy(open_p), [&]() { return st; }, [&]() { return xa_air_l_open_blk_mut(blk, nullptr, nullptr, st); });
    if (n == int64_t{1}) {
      const auto e0 = al_vec_ref(arr, lo);
      const auto ab0 = xa_sb_get_val(al_tail(e0), ab_map);
      const auto cr = xa_air_l_emit1(
        "csbe",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), kv), al_list(al_sym("imm-i"), al_head(e0))),
        st0
      );
      const auto st1 = xa_air_l_close_blk(xa_air_l_br_term(al_head(cr), ab0, def_b, al_tail(cr)), al_tail(cr));
      return xa_air_l_case_fx_emit_bst(rem, arr, kv, ab_map, def_b, st1);
    } else if (n == int64_t{2}) {
      const auto e0 = al_vec_ref(arr, lo);
      const auto ab0 = xa_sb_get_val(al_tail(e0), ab_map);
      const auto br1 = xa_air_l_fresh_blk("csb_", st0);
      const auto cr = xa_air_l_emit1(
        "csbe",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), kv), al_list(al_sym("imm-i"), al_head(e0))),
        al_tail(br1)
      );
      const auto st1 = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(cr), ab0, al_head(br1), al_tail(cr)),
        al_tail(cr)
      );
      return xa_air_l_case_fx_emit_bst(
        al_cons(al_list(al_head(br1), al_fx_add(lo, int64_t{1}), hi, nullptr), rem),
        arr,
        kv,
        ab_map,
        def_b,
        st1
      );
    } else {
      const auto mid = al_fx_add(lo, al_shr(n, int64_t{1}));
      const auto piv = al_head(al_vec_ref(arr, mid));
      const auto brl = xa_air_l_fresh_blk("csbl_", st0);
      const auto brr = xa_air_l_fresh_blk("csbr_", al_tail(brl));
      const auto cr = xa_air_l_emit1(
        "csbl",
        "b1",
        "l.lt",
        al_list(al_list(al_sym("var"), kv), al_list(al_sym("imm-i"), piv)),
        al_tail(brr)
      );
      const auto st1 = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(cr), al_head(brl), al_head(brr), al_tail(cr)),
        al_tail(cr)
      );
      return xa_air_l_case_fx_emit_bst(
        al_cons(al_list(al_head(brl), lo, mid, nullptr), al_cons(al_list(al_head(brr), mid, hi, nullptr), rem)),
        arr,
        kv,
        ab_map,
        def_b,
        st1
      );
    }
  }
}

/// Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST.
[[nodiscard]] AlVal xa_air_l_case_fx_emit(auto int_b, auto subj, auto bits_opt, auto fx_spec, auto ab_map, auto def_b, auto st) {
  const auto fx_items = al_nth(int64_t{0}, fx_spec);
  const auto fx_cnt = al_nth(int64_t{1}, fx_spec);
  const auto fx_min = al_nth(int64_t{2}, fx_spec);
  const auto fx_max = al_nth(int64_t{3}, fx_spec);
  const auto span = ((fx_max - fx_min) + int64_t{1});
  const auto dense_p = ((span > int64_t{0}) &&
    (span <= int64_t{256}) &&
    (span <= (al_fx_mul(int64_t{2}, fx_cnt) + int64_t{8})));
  const auto st0 = xa_air_l_open_blk_mut(int_b, nullptr, nullptr, st);
  const auto wr = al_if(al_is_null(bits_opt), [&]() { return xa_air_l_emit1("sww", "i64", "l.val.bits", al_list(al_list(al_sym("var"), subj)), st0); }, [&]() { return al_cons(bits_opt, st0); });
  const auto kr = xa_air_l_emit1(
    "swk",
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(wr)
  );
  if (al_truthy(dense_p) || (fx_cnt < int64_t{8})) {
    const auto margs = xa_air_l_mut_blk_args(al_tail(kr));
    const auto sw_arms = xa_air_l_case_fx_mk_arms(fx_items, ab_map, margs, nullptr);
    const auto sw_term = xa_air_mk_term(
      "switch",
      al_cons(al_list(al_sym("var"), al_head(kr)), xa_append_fast(sw_arms, al_list(al_list(al_sym("blk-ref"), def_b, margs)))),
      nullptr,
      nullptr
    );
    return xa_air_l_close_blk(sw_term, al_tail(kr));
  } else {
    const auto sorted = xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_runs(fx_items, nullptr));
    const auto arr = xa_air_list_to_vec(sorted);
    return xa_air_l_case_fx_emit_bst(
      al_list(al_list(int_b, int64_t{0}, fx_cnt, true)),
      arr,
      al_head(kr),
      ab_map,
      def_b,
      al_tail(kr)
    );
  }
}

/// Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item.
[[nodiscard]] AlVal xa_air_l_case_emit_rem_test(auto it, auto subj, auto st) {
  const auto kd = al_nth(int64_t{0}, it);
  const auto k = al_nth(int64_t{1}, it);
  if (al_eq(kd, nullptr)) {
    return xa_air_l_emit1("c", "b1", "h.null?", al_list(al_list(al_sym("var"), subj)), st);
  } else if (al_eq(kd, true)) {
    const auto r0 = xa_air_l_emit_t(st);
    return xa_air_l_emit1(
      "c",
      "b1",
      "h.eq",
      al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
      al_tail(r0)
    );
  } else if (al_eq(kd, al_sym("sym"))) {
    const auto r0 = xa_air_l_emit_sym(k, st);
    return xa_air_l_emit1(
      "c",
      "b1",
      "h.eq",
      al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
      al_tail(r0)
    );
  } else if (al_eq(kd, al_sym("fix"))) {
    const auto r0 = xa_air_l_emit_int(k, st);
    return xa_air_l_emit1(
      "c",
      "b1",
      "h.eq",
      al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
      al_tail(r0)
    );
  } else {
    const auto r0 = xa_air_l_quote_eval(k, st);
    return xa_air_l_emit1(
      "c",
      "b1",
      "h.equal",
      al_list(al_list(al_sym("var"), subj), al_list(al_sym("var"), al_head(r0))),
      al_tail(r0)
    );
  }
}

/// Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`.
[[nodiscard]] AlVal xa_air_l_case_emit_rem_chain(auto items, auto subj, auto ab_map, auto def_b, auto st) {
  const auto it = al_head(items);
  const auto rem = al_tail(items);
  const auto ab = xa_sb_get_val(al_nth(int64_t{2}, it), ab_map);
  const auto cr = xa_air_l_case_emit_rem_test(it, subj, st);
  if (al_is_null(rem)) {
    return xa_air_l_close_blk(xa_air_l_br_term(al_head(cr), ab, def_b, al_tail(cr)), al_tail(cr));
  } else {
    const auto br = xa_air_l_fresh_blk("csr_", al_tail(cr));
    const auto nb = al_head(br);
    [[maybe_unused]] const auto _x_th_1 = br;
    [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_l_close_blk(xa_air_l_br_term(al_head(cr), ab, nb, al_tail(br)), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_l_open_blk_mut(nb, nullptr, nullptr, _x_th_3);
    return xa_air_l_case_emit_rem_chain(rem, subj, ab_map, def_b, _x_th_4);
  }
}

/// Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted.
[[nodiscard]] AlVal xa_air_l_step_sw_arm(auto arm_blks, auto def_b, auto def_body, auto env, auto in_tail, auto want_mv, auto jblk, auto jcnt, auto kstk, auto st) {
  if (al_is_null(arm_blks)) {
    const auto st1 = xa_air_l_open_blk_mut(def_b, nullptr, nullptr, st);
    if (al_is_null(def_body)) {
      const auto nr = xa_air_l_emit_nil(st1);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(nr)),
        in_tail,
        want_mv,
        al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
        al_tail(nr)
      );
    } else {
      return xa_air_l_eval_seq(
        def_body,
        env,
        in_tail,
        want_mv,
        al_cons(al_list(al_sym("cond-def-end"), in_tail, want_mv, jblk, jcnt), kstk),
        st1
      );
    }
  } else {
    const auto arm = al_head(arm_blks);
    const auto ab = al_head(arm);
    const auto body = al_tail(arm);
    const auto rem = al_tail(arm_blks);
    const auto st1 = xa_air_l_open_blk_mut(ab, nullptr, nullptr, st);
    if (al_is_null(body)) {
      const auto nr = xa_air_l_emit_nil(st1);
      return xa_air_l_return(
        al_list(al_sym("ok"), al_head(nr)),
        in_tail,
        want_mv,
        al_cons(al_list(
          al_sym("switch-after-arm"),
          rem,
          def_b,
          def_body,
          env,
          in_tail,
          want_mv,
          jblk,
          jcnt
        ), kstk),
        al_tail(nr)
      );
    } else {
      return xa_air_l_eval_seq(
        body,
        env,
        in_tail,
        want_mv,
        al_cons(al_list(
          al_sym("switch-after-arm"),
          rem,
          def_b,
          def_body,
          env,
          in_tail,
          want_mv,
          jblk,
          jcnt
        ), kstk),
        st1
      );
    }
  }
}

/// Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
/// The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
/// of leaving the symbol name loads in a dead block that the AIR verifier rejects.
[[nodiscard]] AlVal xa_air_l_emit_case_plan(auto subj, auto plan, auto env, auto in_tail, auto want_mv, auto kstk, auto st) {
  const auto arms = al_nth(int64_t{0}, plan);
  const auto def_body = al_nth(int64_t{1}, plan);
  const auto sym_spec = al_nth(int64_t{2}, plan);
  const auto fx_spec = al_nth(int64_t{3}, plan);
  const auto rem_items = al_nth(int64_t{4}, plan);
  const auto has_sym = (!al_is_null(sym_spec));
  const auto has_fx = (!al_is_null(fx_spec));
  const auto has_rem = (!al_is_null(rem_items));
  const auto ar = xa_air_l_case_alloc_arms(arms, AlMap{}, nullptr, st);
  const auto ab_map = al_nth(int64_t{0}, ar);
  const auto arm_blks = al_nth(int64_t{1}, ar);
  const auto brd = xa_air_l_fresh_blk("csd_", al_nth(int64_t{2}, ar));
  const auto def_b = al_head(brd);
  const auto brj = xa_air_l_fresh_blk("csj_", al_tail(brd));
  const auto jblk = al_head(brj);
  const auto brn = al_if(al_truthy(has_rem), [&]() { return xa_air_l_fresh_blk("csn_", al_tail(brj)); }, [&]() { return al_cons(def_b, al_tail(brj)); });
  const auto next_b = al_head(brn);
  const auto brs = al_if(al_truthy(has_sym), [&]() { return xa_air_l_fresh_blk("cssy_", al_tail(brn)); }, [&]() { return al_cons(nullptr, al_tail(brn)); });
  const auto sym_b = al_head(brs);
  const auto bri = al_if(al_truthy(has_fx), [&]() { return xa_air_l_fresh_blk("csi_", al_tail(brs)); }, [&]() { return al_cons(nullptr, al_tail(brs)); });
  const auto int_b = al_head(bri);
  const auto st1 = al_tail(bri);
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(has_sym) && al_truthy(has_fx)) {
      const auto brc = xa_air_l_fresh_blk("csci_", st1);
      const auto chk_b = al_head(brc);
      const auto wr = xa_air_l_emit1(
        "csw",
        "i64",
        "l.val.bits",
        al_list(al_list(al_sym("var"), subj)),
        al_tail(brc)
      );
      const auto tgr = xa_air_l_emit1(
        "cstg",
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(wr)), al_list(al_sym("imm-i"), int64_t{7})),
        al_tail(wr)
      );
      const auto iss = xa_air_l_emit1(
        "cssm",
        "b1",
        "h.is",
        al_list(al_list(al_sym("imm-kind"), "symbol"), al_list(al_sym("var"), subj)),
        al_tail(tgr)
      );
      const auto sa = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(iss), sym_b, chk_b, al_tail(iss)),
        al_tail(iss)
      );
      const auto sb = xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa);
      const auto sc = xa_air_l_open_blk_mut(chk_b, nullptr, nullptr, sb);
      const auto isf = xa_air_l_emit1(
        "csfx",
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tgr)), al_list(al_sym("imm-i"), int64_t{0})),
        sc
      );
      const auto sd = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(isf), int_b, next_b, al_tail(isf)),
        al_tail(isf)
      );
      return xa_air_l_case_fx_emit(int_b, subj, al_head(wr), fx_spec, ab_map, def_b, sd);
    } else if (al_truthy(has_sym)) {
      const auto iss = xa_air_l_emit1(
        "cssm",
        "b1",
        "h.is",
        al_list(al_list(al_sym("imm-kind"), "symbol"), al_list(al_sym("var"), subj)),
        st1
      );
      const auto sa = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(iss), sym_b, next_b, al_tail(iss)),
        al_tail(iss)
      );
      return xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa);
    } else {
      const auto isf = xa_air_l_emit1(
        "csfx",
        "b1",
        "h.is",
        al_list(al_list(al_sym("imm-kind"), "fix"), al_list(al_sym("var"), subj)),
        st1
      );
      const auto sa = xa_air_l_close_blk(
        xa_air_l_br_term(al_head(isf), int_b, next_b, al_tail(isf)),
        al_tail(isf)
      );
      return xa_air_l_case_fx_emit(int_b, subj, nullptr, fx_spec, ab_map, def_b, sa);
    }
  }();
  const auto st3 = [&]() -> AlVal {
    if (al_truthy(has_rem)) {
      return xa_air_l_case_emit_rem_chain(
        rem_items,
        subj,
        ab_map,
        def_b,
        xa_air_l_open_blk_mut(next_b, nullptr, nullptr, st2)
      );
    } else {
      return st2;
    }
  }();
  return xa_air_l_step_sw_arm(
    arm_blks,
    def_b,
    def_body,
    env,
    in_tail,
    want_mv,
    jblk,
    int64_t{0},
    kstk,
    st3
  );
}

/// Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
/// no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
[[nodiscard]] AlVal xa_air_l_emit_sb2_test(auto st) {
  const auto sr = xa_air_l_emit1(
    "sbm",
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    st
  );
  return xa_air_l_emit1(
    "sbc",
    "b1",
    "l.eq",
    al_list(al_list(al_sym("var"), al_head(sr)), al_list(al_sym("imm-i"), int64_t{2})),
    al_tail(sr)
  );
}

/// Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
/// traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
/// returns the state positioned in the passing block.
[[nodiscard]] AlVal xa_air_l_emit_ffi_sb_gate(auto st) {
  const auto cr = xa_air_l_emit_sb2_test(st);
  const auto bt = xa_air_l_fresh_blk("sbt_", al_tail(cr));
  const auto bo = xa_air_l_fresh_blk("sbo_", al_tail(bt));
  [[maybe_unused]] const auto _x_th_1 = al_tail(bo);
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_close_blk(
    xa_air_l_emit_br_plain(al_head(cr), al_head(bt), al_head(bo)),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_air_l_open_blk(al_head(bt), nullptr, al_list("cold"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_air_l_close_blk(
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "cap")), nullptr, nullptr),
    _x_th_3
  );
  return xa_air_l_open_blk(al_head(bo), nullptr, nullptr, _x_th_4);
}

/// Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
/// raises "Capability violation"); returns the state positioned in a fresh fall-through block.
[[nodiscard]] AlVal xa_air_l_emit_sb2_br(auto b_tier1, auto st) {
  const auto cr = xa_air_l_emit_sb2_test(st);
  const auto bo = xa_air_l_fresh_blk("sbo_", al_tail(cr));
  [[maybe_unused]] const auto _x_th_1 = al_tail(bo);
  [[maybe_unused]] const auto _x_th_2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_head(cr), b_tier1, al_head(bo)), _x_th_1);
  return xa_air_l_open_blk(al_head(bo), nullptr, nullptr, _x_th_2);
}

