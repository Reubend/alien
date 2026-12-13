// [Alien pure view (cpp) | 214 fns, 0 structs | 5 effectful]
// effects: sys-exec=2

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_be_wasm_scfg_loop_bfs_ps(auto ps, auto wl, auto rpreds, auto body);
[[nodiscard]] AlVal xa_be_wasm_scfg_preds_from_succs(auto i, auto nr, auto succs, auto preds);
[[nodiscard]] AlVal xa_be_wasm_lh_add_params(auto ps, auto defs);
[[nodiscard]] AlVal xa_be_wasm_lh_term_in_loop_p(auto tm, auto lh, auto le, auto bidx);
[[nodiscard]] AlVal xa_be_wasm_lh_tgts_in_p(auto ts, auto lh, auto le, auto bidx);
[[nodiscard]] AlVal xa_be_wasm_lh_keep_inv(auto hps, auto args, auto inv_map);
[[nodiscard]] AlVal xa_be_wasm_lh_tgt_args(auto ts, auto hlbl, auto acc);
[[nodiscard]] AlVal xa_be_wasm_lh_find_latch(auto blks, auto bi, auto le, auto hlbl);
[[nodiscard]] AlVal xa_be_wasm_lh_subst_edges(auto inc, auto lps, auto largs, auto acc);
[[nodiscard]] AlVal xa_be_wasm_lh_zip_pm(auto ps, auto xs, auto m);
[[nodiscard]] AlVal xa_be_wasm_lh_subst_args(auto args, auto pm, auto acc);
[[nodiscard]] AlVal xa_be_wasm_lh_collect_insts(auto insts, auto ii, auto n, auto bi, auto is_body, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto cands);
[[nodiscard]] AlVal xa_be_wasm_lhoist_emit_list(auto hlst, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_chk_limit_fx(auto nb, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_q_need_all(auto quos, auto mx);
[[nodiscard]] AlVal xa_be_wasm_qs_qid_map(auto sq, auto m);
[[nodiscard]] AlVal xa_be_wasm_peep_split_if(auto xs, auto d, auto has_else, auto a_rev, auto cur);
[[nodiscard]] AlVal xa_be_wasm_peep_opt(auto body, auto np);
[[nodiscard]] AlVal xa_be_wasm_strip_weights(auto witems, auto acc);

/// Append unique elements of `xs` onto `acc` (preserving order of first appearance).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_uniq(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (!(al_is_null(al_get(seen, al_head(xs))))) {
    return xa_be_wasm_scfg_uniq(al_tail(xs), seen, acc);
  } else {
    return xa_be_wasm_scfg_uniq(
      al_tail(xs),
      al_put(seen, al_head(xs), true),
      al_cons(al_head(xs), acc)
    );
  }
}

/// Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_succs(auto blks, auto i, auto nb, auto bidx, auto m) {
  if (i >= nb) {
    return m;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto s0 = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(tm), bidx, nullptr); });
    return xa_be_wasm_scfg_succs(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      bidx,
      al_put(m, i, xa_be_wasm_scfg_uniq(s0, AlMap{}, nullptr))
    );
  }
}

/// Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_dfs_kids(auto u, auto kids, auto vis, auto on_stk, auto push_rev, auto back) {
  if (al_is_null(kids)) {
    return al_cons(push_rev, back);
  } else {
    const auto v = al_head(kids);
    if (!(al_is_null(al_get(on_stk, v)))) {
      return xa_be_wasm_scfg_dfs_kids(
        u,
        al_tail(kids),
        vis,
        on_stk,
        push_rev,
        al_cons(al_cons(u, v), back)
      );
    } else if (al_is_null(al_get(vis, v))) {
      return xa_be_wasm_scfg_dfs_kids(
        u,
        al_tail(kids),
        vis,
        on_stk,
        al_cons(al_cons(al_sym("enter"), v), push_rev),
        back
      );
    } else {
      return xa_be_wasm_scfg_dfs_kids(u, al_tail(kids), vis, on_stk, push_rev, back);
    }
  }
}

/// Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_push_rev(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return ys;
  } else {
    return xa_be_wasm_scfg_push_rev(al_tail(xs), al_cons(al_head(xs), ys));
  }
}

/// Iterative DFS from block 0 producing `(list rpo vis back-edges)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_dfs(auto stk, auto succs, auto vis, auto on_stk, auto rpo, auto back) {
  if (al_is_null(stk)) {
    return al_list(rpo, vis, back);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    const auto u = al_tail(top);
    if (al_eq(tag, al_sym("exit"))) {
      return xa_be_wasm_scfg_dfs(rem, succs, vis, al_put(on_stk, u, nullptr), al_cons(u, rpo), back);
    } else if (!(al_is_null(al_get(vis, u)))) {
      return xa_be_wasm_scfg_dfs(rem, succs, vis, on_stk, rpo, back);
    } else {
      const auto vis1 = al_put(vis, u, true);
      const auto on1 = al_put(on_stk, u, true);
      const auto kr = xa_be_wasm_scfg_dfs_kids(u, al_get(succs, u), vis1, on1, nullptr, back);
      const auto stk1 = xa_be_wasm_scfg_push_rev(
        al_reverse(al_head(kr)),
        al_cons(al_cons(al_sym("exit"), u), rem)
      );
      return xa_be_wasm_scfg_dfs(stk1, succs, vis1, on1, rpo, al_tail(kr));
    }
  }
}

/// Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_rpo_pos(auto rpo, auto i, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    return xa_be_wasm_scfg_rpo_pos(
      al_tail(rpo),
      al_fx_add(i, int64_t{1}),
      al_put(m, al_head(rpo), i)
    );
  }
}

/// Remap a single successor list from original block indices to RPO indices.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_map_idxs(auto xs, auto rpos, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ri = al_get(rpos, al_head(xs));
    return xa_be_wasm_scfg_map_idxs(
      al_tail(xs),
      rpos,
      al_if(al_is_null(ri), [&]() { return acc; }, [&]() { return al_cons(ri, acc); })
    );
  }
}

/// Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_add_preds(auto u, auto vs, auto rpreds) {
  if (al_is_null(vs)) {
    return rpreds;
  } else {
    const auto v = al_head(vs);
    const auto cur = al_get(rpreds, v);
    return xa_be_wasm_scfg_add_preds(
      u,
      al_tail(vs),
      al_put(rpreds, v, al_cons(u, al_if(al_is_null(cur), [&]() { return nullptr; }, [&]() { return cur; })))
    );
  }
}

/// Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_rgraph(auto rpo, auto ri, auto rpos, auto succs, auto rsuccs, auto rpreds) {
  if (al_is_null(rpo)) {
    return al_cons(rsuccs, rpreds);
  } else {
    const auto vs = xa_be_wasm_scfg_map_idxs(al_get(succs, al_head(rpo)), rpos, nullptr);
    return xa_be_wasm_scfg_rgraph(
      al_tail(rpo),
      al_fx_add(ri, int64_t{1}),
      rpos,
      succs,
      al_put(rsuccs, ri, vs),
      xa_be_wasm_scfg_add_preds(ri, vs, rpreds)
    );
  }
}

/// Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_dom_inter(auto a, auto b, auto idom) {
  if (a == b) {
    return a;
  } else if (a > b) {
    return xa_be_wasm_scfg_dom_inter(al_get(idom, a), b, idom);
  } else {
    return xa_be_wasm_scfg_dom_inter(a, al_get(idom, b), idom);
  }
}

/// Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_idom_node(auto ps, auto idom, auto cur) {
  if (al_is_null(ps)) {
    return cur;
  } else {
    const auto p = al_head(ps);
    if (al_is_null(al_get(idom, p))) {
      return xa_be_wasm_scfg_idom_node(al_tail(ps), idom, cur);
    } else if (al_is_null(cur)) {
      return xa_be_wasm_scfg_idom_node(al_tail(ps), idom, p);
    } else {
      return xa_be_wasm_scfg_idom_node(al_tail(ps), idom, xa_be_wasm_scfg_dom_inter(p, cur, idom));
    }
  }
}

/// One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_idom_sweep(auto i, auto nr, auto rpreds, auto idom, auto changed) {
  if (i >= nr) {
    return al_cons(idom, changed);
  } else {
    const auto ni = xa_be_wasm_scfg_idom_node(al_get(rpreds, i), idom, nullptr);
    const auto old = al_get(idom, i);
    const auto ch = ((!al_is_null(ni)) && (!(al_equal(ni, old))));
    return xa_be_wasm_scfg_idom_sweep(
      al_fx_add(i, int64_t{1}),
      nr,
      rpreds,
      al_if(al_truthy(ch), [&]() { return al_put(idom, i, ni); }, [&]() { return idom; }),
      al_or(changed, [&]() -> AlVal { return ch; })
    );
  }
}

/// Iterate dominator sweeps until fixed point.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_idom_fix(auto nr, auto rpreds, auto idom) {
  const auto r = xa_be_wasm_scfg_idom_sweep(int64_t{1}, nr, rpreds, idom, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_be_wasm_scfg_idom_fix(nr, rpreds, al_head(r));
  } else {
    return al_head(r);
  }
}

/// True when RPO node `a` dominates RPO node `b` in dominator tree `idom`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_dom_p(auto a, auto b, auto idom) {
  if (a == b) {
    return true;
  } else if ((b < a) || (b == int64_t{0})) {
    return nullptr;
  } else {
    return xa_be_wasm_scfg_dom_p(a, al_get(idom, b), idom);
  }
}

/// Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_red_p(auto back, auto rpos, auto idom) {
  if (al_is_null(back)) {
    return true;
  } else if (al_truthy(xa_be_wasm_scfg_dom_p(
    al_get(rpos, al_tail(al_head(back))),
    al_get(rpos, al_head(al_head(back))),
    idom
  ))) {
    return xa_be_wasm_scfg_red_p(al_tail(back), rpos, idom);
  } else {
    return nullptr;
  }
}

/// Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_split_u(auto u, auto vs, auto idom, auto dacc, auto indeg, auto nbacks) {
  if (al_is_null(vs)) {
    return al_list(al_reverse(dacc), indeg, nbacks);
  } else {
    const auto v = al_head(vs);
    if (al_truthy(xa_be_wasm_scfg_dom_p(v, u, idom))) {
      return xa_be_wasm_scfg_split_u(
        u,
        al_tail(vs),
        idom,
        dacc,
        indeg,
        al_cons(al_cons(u, v), nbacks)
      );
    } else {
      const auto c = al_get(indeg, v);
      return xa_be_wasm_scfg_split_u(
        u,
        al_tail(vs),
        idom,
        al_cons(v, dacc),
        al_put(indeg, v, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
        nbacks
      );
    }
  }
}

/// Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_split_edges(auto i, auto nr, auto rsuccs, auto idom, auto dsuccs, auto indeg, auto nbacks) {
  if (i >= nr) {
    return al_list(dsuccs, indeg, nbacks);
  } else {
    const auto r = xa_be_wasm_scfg_split_u(i, al_get(rsuccs, i), idom, nullptr, indeg, nbacks);
    return xa_be_wasm_scfg_split_edges(
      al_fx_add(i, int64_t{1}),
      nr,
      rsuccs,
      idom,
      al_put(dsuccs, i, al_nth(int64_t{0}, r)),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_loop_bfs(auto wl, auto rpreds, auto body) {
  if (al_is_null(wl)) {
    return body;
  } else {
    const auto ps = al_get(rpreds, al_head(wl));
    return xa_be_wasm_scfg_loop_bfs_ps(ps, al_tail(wl), rpreds, body);
  }
}

/// Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_loop_bfs_ps(auto ps, auto wl, auto rpreds, auto body) {
  if (al_is_null(ps)) {
    return xa_be_wasm_scfg_loop_bfs(wl, rpreds, body);
  } else {
    const auto p = al_head(ps);
    if (al_is_null(al_get(body, p))) {
      return xa_be_wasm_scfg_loop_bfs_ps(al_tail(ps), al_cons(p, wl), rpreds, al_put(body, p, true));
    } else {
      return xa_be_wasm_scfg_loop_bfs_ps(al_tail(ps), wl, rpreds, body);
    }
  }
}

/// Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_build_loops(auto nbacks, auto rpreds, auto loops) {
  if (al_is_null(nbacks)) {
    return loops;
  } else {
    const auto u = al_head(al_head(nbacks));
    const auto h = al_tail(al_head(nbacks));
    const auto cur = [&]() -> AlVal {
      const auto b = al_get(loops, h);
      if (al_is_null(b)) {
        return al_put(AlMap{}, h, true);
      } else {
        return b;
      }
    }();
    const auto b1 = al_if(al_is_null(al_get(cur, u)), [&]() { return xa_be_wasm_scfg_loop_bfs(al_list(u), rpreds, al_put(cur, u, true)); }, [&]() { return cur; });
    return xa_be_wasm_scfg_build_loops(al_tail(nbacks), rpreds, al_put(loops, h, b1));
  }
}

/// Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_parent_of(auto x, auto hs, auto loops, auto best, auto best_sz) {
  if (al_is_null(hs)) {
    return best;
  } else {
    const auto h = al_head(hs);
    const auto b = al_get(loops, h);
    const auto sz = al_len(b);
    if ((!(h == x)) && (!(al_is_null(al_get(b, x)))) && (sz < best_sz)) {
      return xa_be_wasm_scfg_parent_of(x, al_tail(hs), loops, h, sz);
    } else {
      return xa_be_wasm_scfg_parent_of(x, al_tail(hs), loops, best, best_sz);
    }
  }
}

/// Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_parents(auto i, auto nr, auto hs, auto loops, auto m) {
  if (i >= nr) {
    return m;
  } else {
    return xa_be_wasm_scfg_parents(
      al_fx_add(i, int64_t{1}),
      nr,
      hs,
      loops,
      al_put(m, i, xa_be_wasm_scfg_parent_of(i, hs, loops, int64_t{-1}, int64_t{1000000000}))
    );
  }
}

/// Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_pick_best(auto rq, auto cold, auto dsuccs, auto best) {
  if (al_is_null(rq)) {
    return best;
  } else {
    const auto x = al_head(rq);
    const auto xc = ((!(al_is_null(al_get(cold, x)))) && al_is_null(al_get(dsuccs, x)));
    const auto bc = (al_is_null(best) ? true : ((!(al_is_null(al_get(cold, best)))) && al_is_null(al_get(dsuccs, best))));
    const auto better = al_or(
      al_is_null(best),
      [&]() -> AlVal {
        return al_or(
          al_and((!al_truthy(xc)), [&]() -> AlVal { return bc; }),
          [&]() -> AlVal {
            return (al_eq(xc, bc) && (x < best));
          }
        );
      }
    );
    return xa_be_wasm_scfg_pick_best(
      al_tail(rq),
      cold,
      dsuccs,
      al_if(al_truthy(better), [&]() { return x; }, [&]() { return best; })
    );
  }
}

/// Remove element `target` from list `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_del(auto xs, auto target, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_head(xs) == target) {
    return xa_be_wasm_scfg_push_rev(acc, al_tail(xs));
  } else {
    return xa_be_wasm_scfg_del(al_tail(xs), target, al_cons(al_head(xs), acc));
  }
}

/// Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_release(auto vs, auto indeg, auto ready, auto parents) {
  if (al_is_null(vs)) {
    return al_cons(indeg, ready);
  } else {
    const auto v = al_head(vs);
    const auto d = al_fx_sub(al_get(indeg, v), int64_t{1});
    const auto ind1 = al_put(indeg, v, d);
    if (d == int64_t{0}) {
      const auto sc = al_get(parents, v);
      const auto rq = al_get(ready, sc);
      return xa_be_wasm_scfg_release(
        al_tail(vs),
        ind1,
        al_put(ready, sc, al_cons(v, al_if(al_is_null(rq), [&]() { return nullptr; }, [&]() { return rq; }))),
        parents
      );
    } else {
      return xa_be_wasm_scfg_release(al_tail(vs), ind1, ready, parents);
    }
  }
}

/// Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_kahn(auto active, auto ready, auto indeg, auto dsuccs, auto loops, auto parents, auto cold, auto pos, auto emitted, auto lstart, auto lend) {
  if (al_is_null(active)) {
    return al_list(al_reverse(emitted), lstart, lend);
  } else {
    const auto sc = al_head(active);
    const auto rq = al_get(ready, sc);
    if (al_is_null(rq)) {
      return xa_be_wasm_scfg_kahn(
        al_tail(active),
        ready,
        indeg,
        dsuccs,
        loops,
        parents,
        cold,
        pos,
        emitted,
        lstart,
        al_if((sc >= int64_t{0}), [&]() { return al_put(lend, sc, al_fx_sub(pos, int64_t{1})); }, [&]() { return lend; })
      );
    } else {
      const auto u = xa_be_wasm_scfg_pick_best(rq, cold, dsuccs, nullptr);
      const auto rdy0 = al_put(ready, sc, xa_be_wasm_scfg_del(rq, u, nullptr));
      const auto rel = xa_be_wasm_scfg_release(al_get(dsuccs, u), indeg, rdy0, parents);
      const auto is_hdr = (!(al_is_null(al_get(loops, u))));
      return xa_be_wasm_scfg_kahn(
        al_if(al_truthy(is_hdr), [&]() { return al_cons(u, active); }, [&]() { return active; }),
        al_tail(rel),
        al_head(rel),
        dsuccs,
        loops,
        parents,
        cold,
        al_fx_add(pos, int64_t{1}),
        al_cons(u, emitted),
        al_if(al_truthy(is_hdr), [&]() { return al_put(lstart, u, pos); }, [&]() { return lstart; }),
        lend
      );
    }
  }
}

/// Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_cold_map(auto rpo, auto ri, auto blks, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    const auto b = xa_air_v_blk_at(blks, al_head(rpo));
    return xa_be_wasm_scfg_cold_map(
      al_tail(rpo),
      al_fx_add(ri, int64_t{1}),
      blks,
      al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")), [&]() { return al_put(m, ri, true); }, [&]() { return m; })
    );
  }
}

/// Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_reorder_blks(auto ord, auto rpo_vec, auto blks, auto acc) {
  if (al_is_null(ord)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_wasm_scfg_reorder_blks(
      al_tail(ord),
      rpo_vec,
      blks,
      al_cons(xa_air_v_blk_at(blks, al_vec_ref(rpo_vec, al_head(ord))), acc)
    );
  }
}

/// Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_remap_loops(auto hs, auto lstart, auto lend, auto m) {
  if (al_is_null(hs)) {
    return m;
  } else {
    const auto h = al_head(hs);
    const auto s = al_get(lstart, h);
    const auto e = al_get(lend, h);
    return xa_be_wasm_scfg_remap_loops(
      al_tail(hs),
      lstart,
      lend,
      al_if((al_is_null(s) || al_is_null(e)), [&]() { return m; }, [&]() { return al_put(m, s, e); })
    );
  }
}

/// Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_cert_vs(auto u, auto vs, auto lend) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_head(vs) > u) {
    return xa_be_wasm_scfg_cert_vs(u, al_tail(vs), lend);
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_get(lend, al_head(vs));
    return ((!al_is_null(e)) && (u <= e));
  }())) {
    return xa_be_wasm_scfg_cert_vs(u, al_tail(vs), lend);
  } else {
    return nullptr;
  }
}

/// Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_cert_edges(auto i, auto nr, auto succs1, auto lend) {
  if (i >= nr) {
    return true;
  } else if (al_truthy(xa_be_wasm_scfg_cert_vs(i, al_get(succs1, i), lend))) {
    return xa_be_wasm_scfg_cert_edges(al_fx_add(i, int64_t{1}), nr, succs1, lend);
  } else {
    return nullptr;
  }
}

/// Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_cert_pair(auto h1, auto e1, auto hs, auto lend) {
  if (al_is_null(hs)) {
    return true;
  } else {
    const auto h2 = al_head(hs);
    const auto e2 = al_get(lend, h2);
    const auto ok = [&]() -> AlVal {
      if (h1 == h2) {
        return true;
      } else if (h1 < h2) {
        return ((e1 < h2) || (e2 <= e1));
      } else {
        return ((e2 < h1) || (e1 <= e2));
      }
    }();
    if (al_truthy(ok)) {
      return xa_be_wasm_scfg_cert_pair(h1, e1, al_tail(hs), lend);
    } else {
      return nullptr;
    }
  }
}

/// Certify all loop intervals in `hs` are properly nested.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_cert_loops(auto hs, auto all_hs, auto lend) {
  if (al_is_null(hs)) {
    return true;
  } else if (al_truthy(xa_be_wasm_scfg_cert_pair(al_head(hs), al_get(lend, al_head(hs)), all_hs, lend))) {
    return xa_be_wasm_scfg_cert_loops(al_tail(hs), all_hs, lend);
  } else {
    return nullptr;
  }
}

/// Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_mark_vs(auto vs, auto min_j, auto skip_j, auto m) {
  if (al_is_null(vs)) {
    return m;
  } else {
    const auto v = al_head(vs);
    return xa_be_wasm_scfg_mark_vs(
      al_tail(vs),
      min_j,
      skip_j,
      al_if(((v >= min_j) && (!(al_equal(v, skip_j)))), [&]() { return al_put(m, v, true); }, [&]() { return m; })
    );
  }
}

/// Collect all forward label targets across blocks `i..nr-1` of `blks1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_need_lbls(auto blks1, auto succs1, auto inlif, auto i, auto nr, auto m) {
  if (i >= nr) {
    return m;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks1, i));
    const auto min_j = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "switch")), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return al_fx_add(i, int64_t{2}); });
    const auto il = al_get(inlif, i);
    const auto is2 = ((!al_is_null(il)) && al_is_pair(al_tail(al_tail(al_tail(al_tail(il))))));
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(is2)) {
        return m;
      } else {
        return xa_be_wasm_scfg_mark_vs(
          al_get(succs1, i),
          min_j,
          al_if(al_is_null(il), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, il); }),
          m
        );
      }
    }();
    return xa_be_wasm_scfg_need_lbls(
      blks1,
      succs1,
      inlif,
      al_if(al_truthy(is2), [&]() { return al_fx_add(i, int64_t{3}); }, [&]() { return al_fx_add(i, int64_t{1}); }),
      nr,
      m1
    );
  }
}

/// Build a set of block indices that are the closing end of any loop in `lend`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_end_set(auto hs, auto lend, auto m) {
  if (al_is_null(hs)) {
    return m;
  } else {
    return xa_be_wasm_scfg_end_set(al_tail(hs), lend, al_put(m, al_get(lend, al_head(hs)), true));
  }
}

/// True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_inlif_tm_ok_p(auto tm, auto bidx1, auto mid, auto join) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "trap") || al_equal(op, "ret") || al_equal(op, "unreachable")) {
      return true;
    } else if (al_equal(op, "jump")) {
      return (al_get(bidx1, xa_air_v_op_arg1(al_head(args))) == join);
    } else if (al_equal(op, "br")) {
      const auto bt = al_nth(int64_t{1}, args);
      const auto bf = al_nth(int64_t{2}, args);
      const auto ti = al_get(bidx1, xa_air_v_op_arg1(bt));
      const auto fi = al_get(bidx1, xa_air_v_op_arg1(bf));
      return (((ti == join) && (!(fi == join)) && (!(fi == mid)) && al_is_null(xa_air_v_op_arg2(bf))) ||
        ((fi == join) && (!(ti == join)) && (!(ti == mid)) && al_is_null(xa_air_v_op_arg2(bt))));
    } else {
      return nullptr;
    }
  }
}

/// Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_inlif_scan(auto blks1, auto bidx1, auto preds1, auto lend, auto ends, auto i, auto nr, auto inlif, auto skip) {
  if (al_fx_add(i, int64_t{2}) >= nr) {
    return al_cons(inlif, skip);
  } else if (!(al_is_null(al_get(skip, i)))) {
    return xa_be_wasm_scfg_inlif_scan(
      blks1,
      bidx1,
      preds1,
      lend,
      ends,
      al_fx_add(i, int64_t{1}),
      nr,
      inlif,
      skip
    );
  } else {
    const auto bi = i;
    const auto mid = al_fx_add(i, int64_t{1});
    const auto join = al_fx_add(i, int64_t{2});
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi));
    const auto ok0 = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "br"),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_get(preds1, mid), al_list(bi)),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_air_blk_params(xa_air_v_blk_at(blks1, mid))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(al_get(lend, mid)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(al_get(lend, join)),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(al_get(ends, bi)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_null(al_get(ends, mid)),
                                  [&]() -> AlVal {
                                    return xa_be_wasm_scfg_inlif_tm_ok_p(
                                      xa_air_blk_term(xa_air_v_blk_at(blks1, mid)),
                                      bidx1,
                                      mid,
                                      join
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
    if (!al_truthy(ok0)) {
      const auto il2 = xa_be_wasm_scfg_inlif2_try(blks1, bidx1, preds1, lend, ends, bi, nr);
      if (!al_is_null(il2)) {
        return xa_be_wasm_scfg_inlif_scan(
          blks1,
          bidx1,
          preds1,
          lend,
          ends,
          al_fx_add(i, int64_t{3}),
          nr,
          al_put(inlif, bi, il2),
          al_put(al_put(skip, al_fx_add(bi, int64_t{1}), true), al_fx_add(bi, int64_t{2}), true)
        );
      } else {
        return xa_be_wasm_scfg_inlif_scan(
          blks1,
          bidx1,
          preds1,
          lend,
          ends,
          al_fx_add(i, int64_t{1}),
          nr,
          inlif,
          skip
        );
      }
    } else {
      const auto args = xa_air_term_args(tm);
      const auto bt = al_nth(int64_t{1}, args);
      const auto bf = al_nth(int64_t{2}, args);
      const auto ti = al_get(bidx1, xa_air_v_op_arg1(bt));
      const auto fi = al_get(bidx1, xa_air_v_op_arg1(bf));
      const auto case1 = ((ti == join) && (fi == mid) && al_is_null(xa_air_v_op_arg2(bf)));
      const auto case2 = ((fi == join) && (ti == mid) && al_is_null(xa_air_v_op_arg2(bt)));
      if (al_truthy(case1) || al_truthy(case2)) {
        const auto ej = al_if(al_truthy(case1), [&]() { return bt; }, [&]() { return bf; });
        const auto inv_p = case1;
        return xa_be_wasm_scfg_inlif_scan(
          blks1,
          bidx1,
          preds1,
          lend,
          ends,
          al_fx_add(i, int64_t{2}),
          nr,
          al_put(inlif, bi, al_list(mid, join, ej, inv_p)),
          al_put(skip, mid, true)
        );
      } else {
        return xa_be_wasm_scfg_inlif_scan(
          blks1,
          bidx1,
          preds1,
          lend,
          ends,
          al_fx_add(i, int64_t{1}),
          nr,
          inlif,
          skip
        );
      }
    }
  }
}

/// Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_inlif_plan(auto blks1, auto bidx1, auto succs1, auto lend, auto nr) {
  const auto preds1 = xa_be_wasm_scfg_preds_from_succs(int64_t{0}, nr, succs1, AlMap{});
  const auto ends = xa_be_wasm_scfg_end_set(al_map_keys(lend), lend, AlMap{});
  return xa_be_wasm_scfg_inlif_scan(
    blks1,
    bidx1,
    preds1,
    lend,
    ends,
    int64_t{0},
    nr,
    AlMap{},
    AlMap{}
  );
}

/// Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_preds_from_succs(auto i, auto nr, auto succs, auto preds) {
  if (i >= nr) {
    return preds;
  } else {
    return xa_be_wasm_scfg_preds_from_succs(
      al_fx_add(i, int64_t{1}),
      nr,
      succs,
      xa_be_wasm_scfg_add_preds(i, al_get(succs, i), preds)
    );
  }
}

/// Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_mid_term(auto tm, auto mid, auto join, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_term_op(tm));
  const auto args = xa_air_term_args(tm);
  if (al_equal(op, "jump")) {
    return xa_be_wasm_edge_copy(al_head(args), join, fx, mc, acc);
  } else if (al_equal(op, "br")) {
    const auto c0 = al_nth(int64_t{0}, args);
    const auto bt = al_nth(int64_t{1}, args);
    const auto bf = al_nth(int64_t{2}, args);
    const auto ti = xa_be_wasm_edge_idx(bt, fx);
    const auto other = al_if((ti == join), [&]() { return bf; }, [&]() { return bt; });
    const auto jedge = al_if((ti == join), [&]() { return bt; }, [&]() { return bf; });
    const auto r0 = xa_be_wasm_push_br_cond(c0, (ti == join), fx, mc, acc);
    const auto a1 = xa_be_wasm_brif(other, mid, int64_t{1}, fx, al_head(r0));
    return xa_be_wasm_edge_copy(jedge, join, fx, al_tail(r0), a1);
  } else {
    return xa_be_wasm_lower_term(tm, mid, fx, mc, acc);
  }
}

/// Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`).
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_inlif(auto blks, auto bi, auto il, auto fx, auto mc, auto acc) {
  if (al_is_pair(al_tail(al_tail(al_tail(al_tail(il)))))) {
    return xa_be_wasm_scfg_emit_inlif2(blks, bi, il, fx, mc, acc);
  } else {
    const auto mid = al_nth(int64_t{0}, il);
    const auto join = al_nth(int64_t{1}, il);
    const auto ej = al_nth(int64_t{2}, il);
    const auto inv_p = al_nth(int64_t{3}, il);
    const auto b0 = xa_air_v_blk_at(blks, bi);
    const auto i0 = xa_air_blk_insts(b0);
    const auto r0 = xa_be_wasm_emit_insts(i0, int64_t{0}, xa_air_v_ninsts(i0), bi, fx, mc, acc);
    const auto bm = xa_air_v_blk_at(blks, mid);
    const auto c0 = al_nth(int64_t{0}, xa_air_term_args(xa_air_blk_term(b0)));
    const auto sel = xa_be_wasm_scfg_try_select(bm, join, ej, c0, inv_p, fx, al_tail(r0), al_head(r0));
    if (!al_is_null(sel)) {
      return sel;
    } else {
      const auto r1 = xa_be_wasm_edge_copy(ej, join, fx, al_tail(r0), al_head(r0));
      const auto r2 = xa_be_wasm_push_br_cond(c0, inv_p, fx, al_tail(r1), al_head(r1));
      const auto im = xa_air_blk_insts(bm);
      const auto r3 = xa_be_wasm_emit_insts(
        im,
        int64_t{0},
        xa_air_v_ninsts(im),
        mid,
        al_put(fx, "cur-bi", mid),
        al_tail(r2),
        xa_obj_wasm_if(int64_t{64}, al_head(r2))
      );
      const auto r4 = xa_be_wasm_scfg_emit_mid_term(
        xa_air_blk_term(bm),
        mid,
        join,
        al_put(fx, "cur-bi", mid),
        al_tail(r3),
        al_head(r3)
      );
      return al_cons(xa_obj_wasm_end(al_head(r4)), al_tail(r4));
    }
  }
}

/// Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_owner(auto t0, auto hs, auto lend, auto best) {
  if (al_is_null(hs)) {
    return best;
  } else {
    const auto h = al_head(hs);
    const auto e = al_get(lend, h);
    return xa_be_wasm_scfg_owner(
      t0,
      al_tail(hs),
      lend,
      al_if(((h < t0) && (t0 <= e) && (h > best)), [&]() { return h; }, [&]() { return best; })
    );
  }
}

/// Insert integer `x` into descending-sorted list `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_ins_desc(auto x, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_be_wasm_scfg_push_rev(acc, al_list(x));
  } else if (x > al_head(xs)) {
    return xa_be_wasm_scfg_push_rev(acc, al_cons(x, xs));
  } else {
    return xa_be_wasm_scfg_ins_desc(x, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost).
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_scope_tgts(auto ts, auto hs, auto lend, auto m) {
  if (al_is_null(ts)) {
    return m;
  } else {
    const auto t0 = al_head(ts);
    const auto ow = xa_be_wasm_scfg_owner(t0, hs, lend, int64_t{-1});
    const auto cur = [&]() -> AlVal {
      const auto c = al_get(m, ow);
      if (al_is_null(c)) {
        return nullptr;
      } else {
        return c;
      }
    }();
    return xa_be_wasm_scfg_scope_tgts(
      al_tail(ts),
      hs,
      lend,
      al_put(m, ow, xa_be_wasm_scfg_ins_desc(t0, cur, nullptr))
    );
  }
}

/// Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_in_loop_range(auto i, auto e, auto blks1, auto m) {
  if (i > e) {
    return m;
  } else {
    const auto b = xa_air_v_blk_at(blks1, i);
    return xa_be_wasm_scfg_in_loop_range(
      al_fx_add(i, int64_t{1}),
      e,
      blks1,
      al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")), [&]() { return m; }, [&]() { return al_put(m, i, true); })
    );
  }
}

/// Build set of non-cold loop blocks across all loop headers `hs`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_in_loops(auto hs, auto lend, auto blks1, auto m) {
  if (al_is_null(hs)) {
    return m;
  } else {
    return xa_be_wasm_scfg_in_loops(
      al_tail(hs),
      lend,
      blks1,
      xa_be_wasm_scfg_in_loop_range(al_head(hs), al_get(lend, al_head(hs)), blks1, m)
    );
  }
}

/// Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`.
[[nodiscard]] AlVal xa_be_wasm_scfg_plan(auto blks, auto nb, auto has_hnd) {
  if (al_truthy(has_hnd) || (nb <= int64_t{0})) {
    return nullptr;
  } else {
    const auto bidx0 = xa_be_wasm_bidx_loop(blks, int64_t{0}, nb, AlMap{});
    const auto succs0 = xa_be_wasm_scfg_succs(blks, int64_t{0}, nb, bidx0, AlMap{});
    const auto dr = xa_be_wasm_scfg_dfs(
      al_list(al_cons(al_sym("enter"), int64_t{0})),
      succs0,
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto rpo = al_nth(int64_t{0}, dr);
    const auto nr = xa_list_len(rpo);
    const auto rpos = xa_be_wasm_scfg_rpo_pos(rpo, int64_t{0}, AlMap{});
    const auto rg = xa_be_wasm_scfg_rgraph(rpo, int64_t{0}, rpos, succs0, AlMap{}, AlMap{});
    const auto idom = xa_be_wasm_scfg_idom_fix(nr, al_tail(rg), al_put(AlMap{}, int64_t{0}, int64_t{0}));
    if (!(al_truthy(xa_be_wasm_scfg_red_p(al_nth(int64_t{2}, dr), rpos, idom)))) {
      return nullptr;
    } else {
      const auto sp = xa_be_wasm_scfg_split_edges(
        int64_t{0},
        nr,
        al_head(rg),
        idom,
        AlMap{},
        AlMap{},
        nullptr
      );
      const auto loops = xa_be_wasm_scfg_build_loops(al_nth(int64_t{2}, sp), al_tail(rg), AlMap{});
      const auto hs = al_map_keys(loops);
      const auto parents = xa_be_wasm_scfg_parents(int64_t{0}, nr, hs, loops, AlMap{});
      const auto cold = xa_be_wasm_scfg_cold_map(rpo, int64_t{0}, blks, AlMap{});
      const auto kr = xa_be_wasm_scfg_kahn(
        al_list(int64_t{-1}),
        al_put(AlMap{}, int64_t{-1}, al_list(int64_t{0})),
        al_nth(int64_t{1}, sp),
        al_nth(int64_t{0}, sp),
        loops,
        parents,
        cold,
        int64_t{0},
        nullptr,
        AlMap{},
        AlMap{}
      );
      const auto ord = al_nth(int64_t{0}, kr);
      if (!((xa_list_len(ord) == nr) && al_is_pair(ord) && (al_head(ord) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto blks1 = xa_be_wasm_scfg_reorder_blks(ord, xa_air_list_to_vec(rpo), blks, nullptr);
        const auto lend = xa_be_wasm_scfg_remap_loops(hs, al_nth(int64_t{1}, kr), al_nth(int64_t{2}, kr), AlMap{});
        const auto bidx1 = xa_be_wasm_bidx_loop(blks1, int64_t{0}, nr, AlMap{});
        const auto succs1 = xa_be_wasm_scfg_succs(blks1, int64_t{0}, nr, bidx1, AlMap{});
        const auto lhs = al_map_keys(lend);
        if (al_truthy(xa_be_wasm_scfg_cert_edges(int64_t{0}, nr, succs1, lend)) &&
          al_truthy(xa_be_wasm_scfg_cert_loops(lhs, lhs, lend))) {
          const auto ilp = xa_be_wasm_scfg_inlif_plan(blks1, bidx1, succs1, lend, nr);
          const auto nlbl = xa_be_wasm_scfg_need_lbls(blks1, succs1, al_head(ilp), int64_t{0}, nr, AlMap{});
          const auto stgts = xa_be_wasm_scfg_scope_tgts(al_map_keys(nlbl), lhs, lend, AlMap{});
          const auto ilb = xa_be_wasm_scfg_in_loops(lhs, lend, blks1, AlMap{});
          return al_list(blks1, lend, nlbl, stgts, ilb, al_head(ilp), al_tail(ilp));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`.
[[nodiscard]] AlVal xa_be_wasm_scfg_depth(auto kind, auto target, auto d, auto lstack) {
  if (al_is_null(lstack)) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: missing structured label ", al_str(target))));
  } else if (al_eq(al_head(al_head(lstack)), kind) && (al_tail(al_head(lstack)) == target)) {
    return d;
  } else {
    return xa_be_wasm_scfg_depth(kind, target, al_fx_add(d, int64_t{1}), al_tail(lstack));
  }
}

/// Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`.
[[nodiscard]] AlVal xa_be_wasm_scfg_open_blks(auto ts, auto lstack, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(lstack, acc);
  } else {
    return xa_be_wasm_scfg_open_blks(
      al_tail(ts),
      al_cons(al_cons(al_sym("blk"), al_head(ts)), lstack),
      xa_obj_wasm_block(int64_t{64}, acc)
    );
  }
}

/// Close any loops on top of `lstack` whose `lend` equals `bi`.
[[nodiscard]] AlVal xa_be_wasm_scfg_close_loops(auto bi, auto lend, auto lstack, auto acc) {
  if (al_is_pair(lstack) &&
    al_eq(al_head(al_head(lstack)), al_sym("loop")) &&
    (al_get(lend, al_tail(al_head(lstack))) == bi)) {
    return xa_be_wasm_scfg_close_loops(bi, lend, al_tail(lstack), xa_obj_wasm_end(acc));
  } else {
    return al_cons(lstack, acc);
  }
}

/// Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_vlh(auto blks, auto bi, auto ve, auto ls1, auto a1, auto fx, auto mc) {
  const auto gr = xa_be_wasm_vlh_emit_guard(al_tail(ve), fx, mc, a1);
  const auto ls_if = al_cons(al_cons(al_sym("if"), int64_t{-1}), ls1);
  const auto ls_lp = al_cons(al_cons(al_sym("loop"), bi), ls_if);
  const auto a_if = xa_obj_wasm_loop(int64_t{64}, xa_obj_wasm_if(int64_t{64}, al_head(gr)));
  const auto fskip = xa_be_wasm_vlh_merge_skip(
    al_map_keys(al_head(ve)),
    al_head(ve),
    al_get(fx, "mchk-skip")
  );
  const auto fx_f = al_put(al_put(fx, "mchk-skip", fskip), "lstack", ls_lp);
  const auto rf0 = xa_be_wasm_emit_blk(
    xa_air_v_blk_at(blks, bi),
    bi,
    al_put(fx_f, "cur-bi", bi),
    al_tail(gr),
    a_if
  );
  const auto rf1 = xa_be_wasm_emit_blk(
    xa_air_v_blk_at(blks, al_fx_add(bi, int64_t{1})),
    al_fx_add(bi, int64_t{1}),
    al_put(fx_f, "cur-bi", al_fx_add(bi, int64_t{1})),
    al_tail(rf0),
    al_head(rf0)
  );
  const auto a_el = xa_obj_wasm_loop(int64_t{64}, xa_obj_wasm_else(xa_obj_wasm_end(al_head(rf1))));
  const auto fx_s = al_put(fx, "lstack", ls_lp);
  const auto rs0 = xa_be_wasm_emit_blk(
    xa_air_v_blk_at(blks, bi),
    bi,
    al_put(fx_s, "cur-bi", bi),
    al_tail(rf1),
    a_el
  );
  const auto rs1 = xa_be_wasm_emit_blk(
    xa_air_v_blk_at(blks, al_fx_add(bi, int64_t{1})),
    al_fx_add(bi, int64_t{1}),
    al_put(fx_s, "cur-bi", al_fx_add(bi, int64_t{1})),
    al_tail(rs0),
    al_head(rs0)
  );
  return al_cons(xa_obj_wasm_end(xa_obj_wasm_end(al_head(rs1))), al_tail(rs1));
}

/// Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_blks(auto blks, auto bi, auto nb, auto lend, auto nlbl, auto stgts, auto inlif, auto iskip, auto lstack, auto fx, auto mc, auto acc) {
  if (bi >= nb) {
    if (al_is_null(lstack)) {
      return al_cons(acc, mc);
    } else {
      throw std::runtime_error(al_str("xa-be-wasm: unclosed structured CFG labels at end of function"));
    }
  } else if (!(al_is_null(al_get(iskip, bi)))) {
    return xa_be_wasm_scfg_emit_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      lend,
      nlbl,
      stgts,
      inlif,
      iskip,
      lstack,
      fx,
      mc,
      acc
    );
  } else {
    const auto close_b = (al_is_pair(lstack) &&
      al_eq(al_head(al_head(lstack)), al_sym("blk")) &&
      (al_tail(al_head(lstack)) == bi));
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if ((!(al_is_null(al_get(nlbl, bi)))) && (!al_truthy(close_b))) {
        throw std::runtime_error(al_str("xa-be-wasm: misaligned structured block label"));
      } else {
        return true;
      }
    }();
    const auto ls1 = al_if(al_truthy(close_b), [&]() { return al_tail(lstack); }, [&]() { return lstack; });
    const auto a1 = al_if(al_truthy(close_b), [&]() { return xa_obj_wasm_end(acc); }, [&]() { return acc; });
    const auto is_lp = (!(al_is_null(al_get(lend, bi))));
    const auto sp = al_if(al_truthy(is_lp), [&]() { return al_get(fx, "mchk-span"); }, [&]() { return nullptr; });
    const auto gh = [&]() -> AlVal {
      if (al_truthy(is_lp) && (!al_is_null(sp)) && (!(al_truthy(xa_be_wasm_o(mc, "compact"))))) {
        const auto gm = al_get(sp, "ghoist");
        if (al_is_null(gm)) {
          return nullptr;
        } else {
          return al_get(gm, bi);
        }
      } else {
        return nullptr;
      }
    }();
    const auto hlst = [&]() -> AlVal {
      if (al_truthy(is_lp) && (!al_is_null(sp))) {
        const auto lh = al_get(sp, "lhoist");
        if (al_is_null(lh)) {
          return nullptr;
        } else {
          return al_get(lh, bi);
        }
      } else {
        return nullptr;
      }
    }();
    const auto ve = [&]() -> AlVal {
      if (al_truthy(is_lp) &&
        al_is_null(gh) &&
        al_is_null(hlst) &&
        (!(al_truthy(xa_be_wasm_o(mc, "compact")))) &&
        (!al_is_null(sp)) &&
        al_is_null(al_get(inlif, bi)) &&
        al_is_null(al_get(inlif, al_fx_add(bi, int64_t{1}))) &&
        al_is_null(al_get(nlbl, al_fx_add(bi, int64_t{1})))) {
        const auto vlh = al_get(sp, "vlh");
        if (al_is_null(vlh)) {
          return nullptr;
        } else {
          return al_get(vlh, bi);
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(gh)) {
      const auto le = al_get(lend, bi);
      const auto gr = xa_be_wasm_scfg_emit_guarded_loop(
        blks,
        bi,
        le,
        lend,
        nlbl,
        stgts,
        inlif,
        iskip,
        gh,
        ls1,
        fx,
        mc,
        a1
      );
      return xa_be_wasm_scfg_emit_blks(
        blks,
        al_fx_add(le, int64_t{1}),
        nb,
        lend,
        nlbl,
        stgts,
        inlif,
        iskip,
        al_nth(int64_t{0}, gr),
        fx,
        al_nth(int64_t{2}, gr),
        al_nth(int64_t{1}, gr)
      );
    } else if (!al_is_null(ve)) {
      const auto vr = xa_be_wasm_scfg_emit_vlh(blks, bi, ve, ls1, a1, fx, mc);
      const auto vcl = xa_be_wasm_scfg_close_loops(al_fx_add(bi, int64_t{1}), lend, ls1, al_head(vr));
      return xa_be_wasm_scfg_emit_blks(
        blks,
        al_fx_add(bi, int64_t{2}),
        nb,
        lend,
        nlbl,
        stgts,
        inlif,
        iskip,
        al_head(vcl),
        fx,
        al_tail(vr),
        al_tail(vcl)
      );
    } else {
      const auto hr = al_if(al_is_null(hlst), [&]() { return al_cons(a1, mc); }, [&]() { return xa_be_wasm_lhoist_emit_list(hlst, fx, mc, a1); });
      const auto ls2 = al_if(al_truthy(is_lp), [&]() { return al_cons(al_cons(al_sym("loop"), bi), ls1); }, [&]() { return ls1; });
      const auto a2 = al_if(al_truthy(is_lp), [&]() { return xa_obj_wasm_loop(int64_t{64}, al_head(hr)); }, [&]() { return al_head(hr); });
      const auto opn = al_if(al_truthy(is_lp), [&]() { return xa_be_wasm_scfg_open_blks(al_get(stgts, bi), ls2, a2); }, [&]() { return al_cons(ls2, a2); });
      const auto fx1 = al_put(al_put(fx, "lstack", al_head(opn)), "cur-bi", bi);
      const auto il = al_get(inlif, bi);
      const auto r = al_if(al_is_null(il), [&]() { return xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, fx1, al_tail(hr), al_tail(opn)); }, [&]() { return xa_be_wasm_scfg_emit_inlif(blks, bi, il, fx1, al_tail(hr), al_tail(opn)); });
      const auto cl = xa_be_wasm_scfg_close_loops(bi, lend, al_head(opn), al_head(r));
      return xa_be_wasm_scfg_emit_blks(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        lend,
        nlbl,
        stgts,
        inlif,
        iskip,
        al_head(cl),
        fx,
        al_tail(r),
        al_tail(cl)
      );
    }
  }
}

/// Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`).
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_body(auto fn, auto fx, auto mc) {
  const auto scfg = al_get(fx, "scfg");
  const auto blks = al_nth(int64_t{0}, scfg);
  const auto lend = al_nth(int64_t{1}, scfg);
  const auto nlbl = al_nth(int64_t{2}, scfg);
  const auto stgts = al_nth(int64_t{3}, scfg);
  const auto inlif = al_nth(int64_t{5}, scfg);
  const auto iskip = al_nth(int64_t{6}, scfg);
  const auto a0 = xa_be_wasm_init_slot_params(
    fn,
    fx,
    xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn), mc, nullptr))
  );
  const auto a0b = [&]() -> AlVal {
    if (al_truthy(al_get(fx, "use-tlim8"))) {
      return xa_obj_wasm_local_set(
        al_get(fx, "tlim8"),
        xa_obj_wasm_global_get(xa_be_wasm_g_lim(int64_t{8}), a0)
      );
    } else {
      return a0;
    }
  }();
  const auto opn = xa_be_wasm_scfg_open_blks(al_get(stgts, int64_t{-1}), nullptr, a0b);
  const auto r = xa_be_wasm_scfg_emit_blks(
    blks,
    int64_t{0},
    al_get(fx, "nb"),
    lend,
    nlbl,
    stgts,
    inlif,
    iskip,
    al_head(opn),
    fx,
    mc,
    al_tail(opn)
  );
  return al_cons(xa_obj_wasm_unreachable(al_head(r)), al_tail(r));
}

/// AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_fixture() {
  return sexp(
    al_sym("air-module"),
    al_sym("wasmscfg"),
    sexp(
      al_sym("func"),
      al_sym("nested2"),
      sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("div")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
        sexp(
          al_sym("jump"),
          sexp(al_sym("outer"), sexp(al_sym("i"), int64_t{0}), sexp(al_sym("i"), int64_t{0}))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("outer"),
        sexp(sexp(al_sym("i"), al_sym("i64")), sexp(al_sym("acc"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("co"), al_sym("b1")),
          sexp(al_sym("l.lt"), al_sym("i"), al_sym("n"))
        ),
        sexp(
          al_sym("br"),
          al_sym("co"),
          sexp(al_sym("inner"), sexp(al_sym("i"), int64_t{0}), al_sym("acc")),
          sexp(al_sym("done"), al_sym("acc"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("inner"),
        sexp(sexp(al_sym("j"), al_sym("i64")), sexp(al_sym("s"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("ci"), al_sym("b1")),
          sexp(al_sym("l.lt"), al_sym("j"), al_sym("m"))
        ),
        sexp(al_sym("br"), al_sym("ci"), al_sym("step"), al_sym("next"))
      ),
      sexp(
        al_sym("block"),
        al_sym("step"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("p"), al_sym("i64")),
          sexp(al_sym("l.mul"), al_sym("i"), al_sym("j"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("s1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("s"), al_sym("p"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("j1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("j"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("jump"), sexp(al_sym("inner"), al_sym("j1"), al_sym("s1")))
      ),
      sexp(
        al_sym("block"),
        al_sym("next"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("i1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("i"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("jump"), sexp(al_sym("outer"), al_sym("i1"), al_sym("s")))
      ),
      sexp(
        al_sym("block"),
        al_sym("done"),
        sexp(sexp(al_sym("r"), al_sym("i64"))),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("irred"),
      sexp(sexp(al_sym("c"), al_sym("b1")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("div")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("c"), al_sym("b1")), sexp(al_sym("n"), al_sym("i64"))),
        sexp(
          al_sym("br"),
          al_sym("c"),
          sexp(al_sym("ba"), al_sym("n"), sexp(al_sym("i"), int64_t{1})),
          sexp(al_sym("bb"), al_sym("n"), sexp(al_sym("i"), int64_t{2}))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("ba"),
        sexp(sexp(al_sym("ka"), al_sym("i64")), sexp(al_sym("sa"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("da"), al_sym("b1")),
          sexp(al_sym("l.le"), al_sym("ka"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ka1"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("ka"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("sa1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("sa"), sexp(al_sym("i"), int64_t{10}))
        ),
        sexp(
          al_sym("br"),
          al_sym("da"),
          sexp(al_sym("exit"), al_sym("sa")),
          sexp(al_sym("bb"), al_sym("ka1"), al_sym("sa1"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("bb"),
        sexp(sexp(al_sym("kb"), al_sym("i64")), sexp(al_sym("sb"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("db"), al_sym("b1")),
          sexp(al_sym("l.le"), al_sym("kb"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("kb1"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("kb"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("sb1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("sb"), sexp(al_sym("i"), int64_t{3}))
        ),
        sexp(
          al_sym("br"),
          al_sym("db"),
          sexp(al_sym("exit"), al_sym("sb")),
          sexp(al_sym("ba"), al_sym("kb1"), al_sym("sb1"))
        )
      ),
      sexp(
        al_sym("block"),
        al_sym("exit"),
        sexp(sexp(al_sym("r"), al_sym("i64"))),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("phi_swap"),
      sexp(
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("div")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("a"), al_sym("i64")),
          sexp(al_sym("b"), al_sym("i64"))
        ),
        sexp(al_sym("jump"), sexp(al_sym("hdr"), al_sym("n"), al_sym("a"), al_sym("b")))
      ),
      sexp(
        al_sym("block"),
        al_sym("hdr"),
        sexp(
          sexp(al_sym("k"), al_sym("i64")),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(al_sym("y"), al_sym("i64"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("z"), al_sym("b1")),
          sexp(al_sym("l.le"), al_sym("k"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(al_sym("br"), al_sym("z"), al_sym("done"), al_sym("step"))
      ),
      sexp(
        al_sym("block"),
        al_sym("step"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("k1"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("k"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ny"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("x"), al_sym("y"))
        ),
        sexp(al_sym("jump"), sexp(al_sym("hdr"), al_sym("k1"), al_sym("y"), al_sym("ny")))
      ),
      sexp(al_sym("block"), al_sym("done"), nullptr, sexp(al_sym("ret"), al_sym("x")))
    )
  );
}

/// Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_fixture_fn(auto fn, auto type_i, auto expect_scfg) {
  const auto mc = al_put(AlMap{}, "nogc", AlMap{});
  const auto fx = xa_be_wasm_mk_fx(fn, nullptr, nullptr, nullptr, mc);
  const auto has_scfg = (!(al_is_null(al_get(fx, "scfg"))));
  const auto has_disp = (!(al_is_null(al_get(fx, "dispatch-depths"))));
  (void)([&]() -> AlVal {
    if (al_eq(has_scfg, expect_scfg) && al_eq(has_disp, (!al_truthy(expect_scfg)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("scfg fixture mode mismatch for ", al_str(xa_air_fn_name(fn)))));
    }
  }());
  const auto r = xa_be_wasm_emit_body(fn, fx, mc);
  const auto pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), nullptr);
  const auto pp = xa_obj_wasm_pp_body(
    al_reverse(al_head(r)),
    xa_list_len(pv),
    al_reverse(al_get(fx, "ltypes")),
    al_list(int64_t{126}),
    int64_t{0}
  );
  return al_list(
    type_i,
    al_nth(int64_t{2}, pp),
    xa_obj_wasm_pp_fix(al_nth(int64_t{0}, pp), AlMap{}, al_nth(int64_t{3}, pp), nullptr)
  );
}

/// Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`.
// effects: (!io !fs)
[[nodiscard]] AlVal xa_be_wasm_scfg_selftest_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  const auto parsed = xa_air_parse_mod(xa_be_wasm_scfg_fixture());
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto chk = xa_air_verify_mod_opts(m, true);
  const auto fs = [&]() -> AlVal {
    if (al_truthy(al_head(chk))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, chk), "")));
    }
  }();
  const auto bytes = xa_obj_wasm_emit(
    al_list(
      al_cons(al_sym("types"), al_list(
        al_list(al_list(int64_t{126}, int64_t{126}), al_list(int64_t{126})),
        al_list(al_list(int64_t{127}, int64_t{126}), al_list(int64_t{126})),
        al_list(al_list(int64_t{126}, int64_t{126}, int64_t{126}), al_list(int64_t{126}))
      )),
      al_cons(al_sym("funcs"), al_list(
        xa_be_wasm_scfg_fixture_fn(al_nth(int64_t{0}, fs), int64_t{0}, true),
        xa_be_wasm_scfg_fixture_fn(al_nth(int64_t{1}, fs), int64_t{1}, nullptr),
        xa_be_wasm_scfg_fixture_fn(al_nth(int64_t{2}, fs), int64_t{2}, true)
      )),
      al_cons(al_sym("memory"), al_list(int64_t{1}, int64_t{1})),
      al_cons(al_sym("globals"), xa_be_wasm_globals(int64_t{61440}, int64_t{0}, int64_t{0}, AlMap{})),
      al_cons(al_sym("exports"), al_list(
        al_list("nested2", int64_t{0}, int64_t{0}),
        al_list("irred", int64_t{0}, int64_t{1}),
        al_list("phi_swap", int64_t{0}, int64_t{2}),
        al_list("memory", int64_t{2}, int64_t{0})
      ))
    )
  );
  (void)(xa_obj_write_file(al_head(av), bytes));
  return int64_t{0};
}

/// True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted).
[[nodiscard]] AlVal xa_be_wasm_may_grow_p(auto ins, auto ng) {
  const auto op = al_str(xa_air_inst_op(ins));
  if (al_truthy(xa_be_wasm_safepoint_p(ins, ng))) {
    return true;
  } else if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
    (!(al_is_null(al_get(ng, xa_air_v_callee_name(xa_air_inst_args(ins))))))) {
    return nullptr;
  } else if (al_equal(op, "call.ext.raw") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo")) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const auto nm = xa_air_v_callee_name(xa_air_inst_args(ins));
    return (!(al_equal(nm, "rt_w1d_vec_writable") ||
      al_equal(nm, "rt_w1d_in_nursery") ||
      al_equal(nm, "rt_w1d_hash_seed")));
  } else {
    return nullptr;
  }
}

/// Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated).
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_xkey(auto bnm, auto inm, auto sc) {
  return al_cat(al_str(bnm), al_cat(al_bytes_byte(int64_t{0}), al_cat(al_str(inm), al_cat(al_bytes_byte(int64_t{0}), al_str(sc)))));
}

/// Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_aff_inst(auto ins, auto aff) {
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_is_null(dsts) ||
    al_is_pair(al_tail(dsts)) ||
    (!al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_head(dsts)))))) {
    return aff;
  } else {
    const auto dn = al_str(xa_air_v_dst_name(al_head(dsts)));
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.val.from.i64") ||
      al_equal(op, "l.mov") ||
      (al_equal(op, "l.fix.word") &&
        al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")))) {
      if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        const auto vn = al_str(xa_air_v_op_arg1(al_head(args)));
        const auto p = al_get(aff, vn);
        return al_put(aff, dn, al_if(al_is_null(p), [&]() { return al_cons(vn, int64_t{0}); }, [&]() { return p; }));
      } else {
        return aff;
      }
    } else if (al_equal(op, "l.add") || al_equal(op, "l.sub")) {
      if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
        return aff;
      } else {
        const auto a0 = al_nth(int64_t{0}, args);
        const auto a1 = al_nth(int64_t{1}, args);
        const auto t0 = xa_air_v_op_tag(a0);
        const auto t1 = xa_air_v_op_tag(a1);
        const auto sub_p = al_equal(op, "l.sub");
        const auto vop = [&]() -> AlVal {
          if (al_eq(t0, al_sym("var")) && al_eq(t1, al_sym("imm-i"))) {
            return a0;
          } else if ((!al_truthy(sub_p)) && al_eq(t0, al_sym("imm-i")) && al_eq(t1, al_sym("var"))) {
            return a1;
          } else {
            return nullptr;
          }
        }();
        const auto c0 = [&]() -> AlVal {
          if (al_eq(t0, al_sym("var")) && al_eq(t1, al_sym("imm-i"))) {
            return xa_air_v_op_arg1(a1);
          } else if ((!al_truthy(sub_p)) && al_eq(t0, al_sym("imm-i")) && al_eq(t1, al_sym("var"))) {
            return xa_air_v_op_arg1(a0);
          } else {
            return int64_t{0};
          }
        }();
        const auto c = al_if(al_truthy(sub_p), [&]() { return (int64_t{0} - c0); }, [&]() { return c0; });
        if ((!al_is_null(vop)) && (c >= int64_t{-4096}) && (c <= int64_t{4096})) {
          const auto vn = al_str(xa_air_v_op_arg1(vop));
          const auto p = al_get(aff, vn);
          const auto rn = al_if(al_is_null(p), [&]() { return vn; }, [&]() { return al_head(p); });
          const auto d = (al_if(al_is_null(p), [&]() { return int64_t{0}; }, [&]() { return al_tail(p); }) + c);
          if ((d >= int64_t{-4096}) && (d <= int64_t{4096})) {
            return al_put(aff, dn, al_cons(rn, d));
          } else {
            return aff;
          }
        } else {
          return aff;
        }
      }
    } else {
      return aff;
    }
  }
}

/// Collect SSA affine index map across instructions `ii..n-1` of a block.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_aff_insts(auto insts, auto ii, auto n, auto aff) {
  if (ii >= n) {
    return aff;
  } else {
    return xa_be_wasm_mchk_aff_insts(
      insts,
      al_fx_add(ii, int64_t{1}),
      n,
      xa_be_wasm_mchk_aff_inst(xa_air_v_inst_at(insts, ii), aff)
    );
  }
}

/// Collect SSA affine index map across blocks `bi..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_aff_blks(auto blks, auto bi, auto nb, auto aff) {
  if (bi >= nb) {
    return aff;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_mchk_aff_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      xa_be_wasm_mchk_aff_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), aff)
    );
  }
}

/// Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_norm_idx(auto inm0, auto sc, auto k0, auto aff) {
  const auto ap = [&]() -> AlVal {
    if ((!al_is_null(aff)) &&
      ((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8}))) {
      return al_get(aff, inm0);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ap)) {
    return al_cons(inm0, k0);
  } else {
    return al_cons(al_head(ap), (k0 + (al_tail(ap) * sc)));
  }
}

/// Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_access(auto ins, auto valtbl, auto aff) {
  const auto op = al_str(xa_air_inst_op(ins));
  if (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc")) {
    const auto args = xa_air_inst_args(ins);
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto bop = al_nth(int64_t{0}, rest);
    const auto off = al_if(al_is_pair(al_tail(rest)), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
    const auto d = al_head(xa_air_inst_dsts(ins));
    const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
    if (al_eq(xa_air_v_op_tag(bop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(off) >= int64_t{-2147483648}) &&
      (xa_air_v_op_arg1(off) <= int64_t{2147483647})) {
      const auto k = xa_air_v_op_arg1(off);
      return al_list(al_str(xa_air_v_op_arg1(bop)), k, xa_be_wasm_mem_width(mty), true, k);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.store") || al_equal(op, "l.store.rel") || al_equal(op, "l.store.sc")) {
    const auto args = xa_air_inst_args(ins);
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto bop = al_nth(int64_t{0}, rest);
    const auto off = al_nth(int64_t{1}, rest);
    const auto vop = al_nth(int64_t{2}, rest);
    const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)); }, [&]() { return ty; });
    if (al_eq(xa_air_v_op_tag(bop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(off) >= int64_t{-2147483648}) &&
      (xa_air_v_op_arg1(off) <= int64_t{2147483647})) {
      const auto k = xa_air_v_op_arg1(off);
      return al_list(al_str(xa_air_v_op_arg1(bop)), k, xa_be_wasm_mem_width(mty), nullptr, k);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.loadx")) {
    const auto args = xa_air_inst_args(ins);
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto bop = al_nth(int64_t{0}, rest);
    const auto iop = al_nth(int64_t{1}, rest);
    const auto sop = al_nth(int64_t{2}, rest);
    const auto off = al_if((xa_list_len(rest) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
    const auto d = al_head(xa_air_inst_dsts(ins));
    const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
    if (al_eq(xa_air_v_op_tag(bop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(iop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(sop), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
      const auto sc = xa_air_v_op_arg1(sop);
      const auto k0 = xa_air_v_op_arg1(off);
      const auto nm = xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(iop)), sc, k0, aff);
      const auto k = al_tail(nm);
      if ((k >= int64_t{-2147483648}) && (k <= int64_t{2147483647})) {
        return al_list(
          xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), al_head(nm), sc),
          k,
          xa_be_wasm_mem_width(mty),
          true,
          k0
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.storex")) {
    const auto args = xa_air_inst_args(ins);
    const auto ty = xa_be_wasm_imm_type(args);
    const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto n = xa_list_len(rest);
    const auto bop = al_nth(int64_t{0}, rest);
    const auto iop = al_nth(int64_t{1}, rest);
    const auto sop = al_nth(int64_t{2}, rest);
    const auto off = al_if((n >= int64_t{5}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
    const auto vop = al_nth(al_fx_sub(n, int64_t{1}), rest);
    const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)); }, [&]() { return ty; });
    if (al_eq(xa_air_v_op_tag(bop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(iop), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(sop), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
      const auto sc = xa_air_v_op_arg1(sop);
      const auto k0 = xa_air_v_op_arg1(off);
      const auto nm = xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(iop)), sc, k0, aff);
      const auto k = al_tail(nm);
      if ((k >= int64_t{-2147483648}) && (k <= int64_t{2147483647})) {
        return al_list(
          xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), al_head(nm), sc),
          k,
          xa_be_wasm_mem_width(mty),
          nullptr,
          k0
        );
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

/// True when offset map `om` (`off -> width`) covers `[k, k + w)`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_covered_p(auto ks, auto om, auto k, auto w) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto k0 = al_head(ks);
    const auto w0 = al_get(om, k0);
    if ((k0 <= k) && ((k + w) <= (k0 + w0))) {
      return true;
    } else {
      return xa_be_wasm_mchk_covered_p(al_tail(ks), om, k, w);
    }
  }
}

/// Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_add(auto cm, auto bnm, auto k, auto w) {
  const auto om = [&]() -> AlVal {
    const auto v = al_get(cm, bnm);
    if (al_is_null(v)) {
      return AlMap{};
    } else {
      return v;
    }
  }();
  const auto old = al_get(om, k);
  return al_put(cm, bnm, al_put(om, k, al_if((al_is_null(old) || (w > old)), [&]() { return w; }, [&]() { return old; })));
}

/// Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`).
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_inter_om(auto ks, auto om1, auto om2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto w1 = al_get(om1, k);
    const auto w2 = al_get(om2, k);
    return xa_be_wasm_mchk_inter_om(
      al_tail(ks),
      om1,
      om2,
      al_if(al_is_null(w2), [&]() { return acc; }, [&]() { return al_put(acc, k, al_if((w1 < w2), [&]() { return w1; }, [&]() { return w2; })); })
    );
  }
}

/// Intersect two base-check maps `cm1` and `cm2`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_inter(auto ks, auto cm1, auto cm2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto b = al_head(ks);
    const auto om2 = al_get(cm2, b);
    if (al_is_null(om2)) {
      return xa_be_wasm_mchk_inter(al_tail(ks), cm1, cm2, acc);
    } else {
      const auto om = xa_be_wasm_mchk_inter_om(al_map_keys(al_get(cm1, b)), al_get(cm1, b), om2, AlMap{});
      return xa_be_wasm_mchk_inter(
        al_tail(ks),
        cm1,
        cm2,
        al_if((al_len(om) > int64_t{0}), [&]() { return al_put(acc, b, om); }, [&]() { return acc; })
      );
    }
  }
}

/// Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_meet(auto ps, auto bi, auto outs, auto found, auto cur) {
  if (al_is_null(ps)) {
    if (al_truthy(found)) {
      return cur;
    } else {
      return AlMap{};
    }
  } else {
    const auto p = al_head(ps);
    if (p >= bi) {
      return AlMap{};
    } else {
      const auto om = al_get(outs, p);
      if (al_is_null(om)) {
        return AlMap{};
      } else {
        return xa_be_wasm_mchk_meet(
          al_tail(ps),
          bi,
          outs,
          true,
          al_if((!al_truthy(found)), [&]() { return om; }, [&]() { return xa_be_wasm_mchk_inter(al_map_keys(cur), cur, om, AlMap{}); })
        );
      }
    }
  }
}

/// True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_pure_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  return xa_be_wasm_str_case(
    op,
    ("h.const"("h.refine", "l.mov", "l.val.bits", "l.fix.word", "l.tag", "l.untag", "l.addr", "l.ptr.add", "l.i64.to.ptr", "l.ptr.to.i64", "l.add", "l.sub", "l.mul", "l.and", "l.or", "l.xor", "l.shl", "l.shr", "l.sar", "l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge", "l.select", "l.zext", "l.sext", "l.trunc", "l.bitcast", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.bswap", "l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fcmp", "l.fmin", "l.fmax", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.i64.f64", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32", "l.tc.load", "l.cpu.has"))(true),
    else_(nullptr)
  );
}

/// Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_span_ahead(auto insts, auto j, auto n, auto bnm, auto lo, auto hi, auto cnt, auto valtbl, auto aff) {
  if (j >= n) {
    if ((cnt >= int64_t{2}) && ((hi - lo) <= int64_t{4096})) {
      return al_cons(lo, (hi - lo));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = xa_air_v_inst_at(insts, j);
    const auto acc = xa_be_wasm_mchk_access(ins, valtbl, aff);
    if ((!al_is_null(acc)) &&
      al_truthy(al_nth(int64_t{3}, acc)) &&
      al_equal(al_nth(int64_t{0}, acc), bnm)) {
      const auto k = al_nth(int64_t{1}, acc);
      const auto e = (k + al_nth(int64_t{2}, acc));
      const auto nlo = al_if((k < lo), [&]() { return k; }, [&]() { return lo; });
      const auto nhi = al_if((e > hi), [&]() { return e; }, [&]() { return hi; });
      if ((nhi - nlo) <= int64_t{4096}) {
        return xa_be_wasm_mchk_span_ahead(
          insts,
          al_fx_add(j, int64_t{1}),
          n,
          bnm,
          nlo,
          nhi,
          al_fx_add(cnt, int64_t{1}),
          valtbl,
          aff
        );
      } else if (cnt >= int64_t{2}) {
        return al_cons(lo, (hi - lo));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_wasm_mchk_pure_p(ins))) {
      return xa_be_wasm_mchk_span_ahead(
        insts,
        al_fx_add(j, int64_t{1}),
        n,
        bnm,
        lo,
        hi,
        cnt,
        valtbl,
        aff
      );
    } else {
      if ((cnt >= int64_t{2}) && ((hi - lo) <= int64_t{4096})) {
        return al_cons(lo, (hi - lo));
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`).
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_insts(auto insts, auto ii, auto n, auto bi, auto cur, auto skip, auto spans, auto ng, auto valtbl, auto aff) {
  if (ii >= n) {
    return al_list(cur, skip, spans);
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    if (al_truthy(xa_be_wasm_safepoint_p(ins, ng))) {
      return xa_be_wasm_mchk_insts(
        insts,
        al_fx_add(ii, int64_t{1}),
        n,
        bi,
        xa_be_wasm_mchk_alloc_seed(ins),
        skip,
        spans,
        ng,
        valtbl,
        aff
      );
    } else {
      const auto acc = xa_be_wasm_mchk_access(ins, valtbl, aff);
      if (al_is_null(acc)) {
        return xa_be_wasm_mchk_insts(
          insts,
          al_fx_add(ii, int64_t{1}),
          n,
          bi,
          cur,
          skip,
          spans,
          ng,
          valtbl,
          aff
        );
      } else {
        const auto bnm = al_nth(int64_t{0}, acc);
        const auto k = al_nth(int64_t{1}, acc);
        const auto w = al_nth(int64_t{2}, acc);
        const auto is_ld = al_nth(int64_t{3}, acc);
        const auto k0 = al_nth(int64_t{4}, acc);
        const auto om = al_get(cur, bnm);
        const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
        if (!(al_is_null(al_get(skip, key)))) {
          return xa_be_wasm_mchk_insts(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            xa_be_wasm_mchk_add(cur, bnm, k, w),
            skip,
            spans,
            ng,
            valtbl,
            aff
          );
        } else if ((!al_is_null(om)) && al_truthy(xa_be_wasm_mchk_covered_p(al_map_keys(om), om, k, w))) {
          return xa_be_wasm_mchk_insts(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            cur,
            al_put(skip, key, true),
            spans,
            ng,
            valtbl,
            aff
          );
        } else {
          const auto sp = [&]() -> AlVal {
            if (al_truthy(is_ld)) {
              return xa_be_wasm_mchk_span_ahead(
                insts,
                al_fx_add(ii, int64_t{1}),
                n,
                bnm,
                k,
                (k + w),
                int64_t{1},
                valtbl,
                aff
              );
            } else {
              return nullptr;
            }
          }();
          if ((!al_is_null(sp)) && (al_tail(sp) > w)) {
            const auto kmin = (k0 + (al_head(sp) - k));
            return xa_be_wasm_mchk_insts(
              insts,
              al_fx_add(ii, int64_t{1}),
              n,
              bi,
              xa_be_wasm_mchk_add(cur, bnm, al_head(sp), al_tail(sp)),
              skip,
              al_put(spans, key, al_cons(kmin, al_tail(sp))),
              ng,
              valtbl,
              aff
            );
          } else {
            return xa_be_wasm_mchk_insts(
              insts,
              al_fx_add(ii, int64_t{1}),
              n,
              bi,
              xa_be_wasm_mchk_add(cur, bnm, k, w),
              skip,
              spans,
              ng,
              valtbl,
              aff
            );
          }
        }
      }
    }
  }
}

/// Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_mchk_blks(auto blks, auto bi, auto nb, auto preds, auto lend, auto outs, auto skip, auto spans, auto ng, auto valtbl, auto aff) {
  if (bi >= nb) {
    return al_cons(skip, spans);
  } else {
    const auto in_m = al_if(((bi == int64_t{0}) || (!(al_is_null(al_get(lend, bi))))), [&]() { return AlMap{}; }, [&]() { return xa_be_wasm_mchk_meet(al_get(preds, bi), bi, outs, nullptr, AlMap{}); });
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto r = xa_be_wasm_mchk_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bi,
      in_m,
      skip,
      spans,
      ng,
      valtbl,
      aff
    );
    return xa_be_wasm_mchk_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      preds,
      lend,
      al_put(outs, bi, al_nth(int64_t{0}, r)),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      ng,
      valtbl,
      aff
    );
  }
}

/// Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_scan_insts(auto insts, auto ii, auto n, auto ng, auto defs, auto has_st, auto has_trap) {
  if (ii >= n) {
    return al_list(true, defs, has_st, has_trap);
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_truthy(xa_be_wasm_safepoint_p(ins, ng)) || al_truthy(xa_be_wasm_may_grow_p(ins, ng))) {
      return al_list(nullptr, defs, has_st, has_trap);
    } else {
      const auto call_p = (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"));
      const auto st2 = al_or(
        has_st,
        [&]() -> AlVal {
          return al_or(
            call_p,
            [&]() -> AlVal {
              return (al_equal(op, "l.store") ||
                al_equal(op, "l.store.rel") ||
                al_equal(op, "l.store.sc") ||
                al_equal(op, "l.store.vol") ||
                al_equal(op, "l.storex") ||
                al_equal(op, "v.store") ||
                al_equal(op, "l.tc.store") ||
                al_equal(op, "l.memcpy") ||
                al_equal(op, "l.memset") ||
                al_equal(op, "l.cas") ||
                al_equal(op, "l.xchg") ||
                al_equal(op, "l.xadd") ||
                al_equal(op, "l.hp.set") ||
                al_equal(op, "l.hl.set"));
            }
          );
        }
      );
      const auto tr2 = al_or(
        has_trap,
        [&]() -> AlVal {
          return al_or(
            call_p,
            [&]() -> AlVal {
              return (al_equal(op, "l.sdiv") ||
                al_equal(op, "l.srem") ||
                al_equal(op, "l.udiv") ||
                al_equal(op, "l.urem"));
            }
          );
        }
      );
      const auto defs2 = xa_be_wasm_lh_add_params(xa_air_inst_dsts(ins), defs);
      return xa_be_wasm_lh_scan_insts(insts, al_fx_add(ii, int64_t{1}), n, ng, defs2, st2, tr2);
    }
  }
}

/// True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`).
// local
[[nodiscard]] AlVal xa_be_wasm_lh_term_safe_p(auto tm) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    return (al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "ret") ||
      al_equal(op, "tailcall") ||
      al_equal(op, "trap") ||
      al_equal(op, "unreachable"));
  }
}

/// Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_scan_blks(auto blks, auto bi, auto lh, auto le, auto bidx, auto ng, auto defs, auto has_st, auto has_early, auto has_trap, auto ninsts) {
  if (bi > le) {
    return al_list(true, defs, has_st, has_early, has_trap, ninsts);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto defs0 = al_if((bi == lh), [&]() { return defs; }, [&]() { return xa_be_wasm_lh_add_params(xa_air_blk_params(b), defs); });
    const auto ir = xa_be_wasm_lh_scan_insts(insts, int64_t{0}, ni, ng, defs0, has_st, has_trap);
    if (!(al_truthy(al_nth(int64_t{0}, ir)))) {
      return al_list(nullptr, defs, has_st, has_early, has_trap, ninsts);
    } else {
      const auto tm = xa_air_blk_term(b);
      const auto safe_tm = al_or((bi == lh), [&]() -> AlVal { return xa_be_wasm_lh_term_safe_p(tm); });
      if (!al_truthy(safe_tm)) {
        return al_list(nullptr, defs, has_st, has_early, has_trap, ninsts);
      } else {
        const auto early2 = al_or(
          has_early,
          [&]() -> AlVal {
            return ((!(bi == lh)) && (!(al_truthy(xa_be_wasm_lh_term_in_loop_p(tm, lh, le, bidx)))));
          }
        );
        return xa_be_wasm_lh_scan_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          lh,
          le,
          bidx,
          ng,
          al_nth(int64_t{1}, ir),
          al_nth(int64_t{2}, ir),
          early2,
          al_nth(int64_t{3}, ir),
          al_fx_add(ninsts, ni)
        );
      }
    }
  }
}

/// Add destination/parameter names `ps` to defined-in-loop map `defs`.
[[nodiscard]] AlVal xa_be_wasm_lh_add_params(auto ps, auto defs) {
  if (al_is_null(ps)) {
    return defs;
  } else {
    return xa_be_wasm_lh_add_params(
      al_tail(ps),
      al_put(defs, al_str(xa_air_v_dst_name(al_head(ps))), true)
    );
  }
}

/// Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_term_tgts(auto tm) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "jump")) {
      return al_list(al_nth(int64_t{0}, args));
    } else if (al_equal(op, "br")) {
      return al_list(al_nth(int64_t{1}, args), al_nth(int64_t{2}, args));
    } else {
      return nullptr;
    }
  }
}

/// True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit).
// local
[[nodiscard]] AlVal xa_be_wasm_lh_term_in_loop_p(auto tm, auto lh, auto le, auto bidx) {
  const auto ts = xa_be_wasm_lh_term_tgts(tm);
  if (al_is_null(ts)) {
    return nullptr;
  } else {
    return xa_be_wasm_lh_tgts_in_p(ts, lh, le, bidx);
  }
}

/// True when every target label in `ts` resolves to a block index in `[lh, le]`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_tgts_in_p(auto ts, auto lh, auto le, auto bidx) {
  if (al_is_null(ts)) {
    return true;
  } else {
    const auto ti = al_get(bidx, al_str(xa_air_v_op_arg1(al_head(ts))));
    if ((!al_is_null(ti)) && (ti >= lh) && (ti <= le)) {
      return xa_be_wasm_lh_tgts_in_p(al_tail(ts), lh, le, bidx);
    } else {
      return nullptr;
    }
  }
}

/// Find index of block parameter named `nm` in `ps`, or -1.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_param_idx(auto ps, auto nm, auto i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(al_str(xa_air_v_dst_name(al_head(ps))), nm)) {
    return i;
  } else {
    return xa_be_wasm_lh_param_idx(al_tail(ps), nm, al_fx_add(i, int64_t{1}));
  }
}

/// Find instruction defining `nm` in `insts`, or `nil`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_find_def(auto insts, auto ii, auto n, auto nm) {
  if (ii >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_equal(al_str(xa_air_v_dst_name(al_head(ds))), nm)) {
      return ins;
    } else {
      return xa_be_wasm_lh_find_def(insts, al_fx_add(ii, int64_t{1}), n, nm);
    }
  }
}

/// True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`).
// local
[[nodiscard]] AlVal xa_be_wasm_lh_step_ok_p(auto st) {
  return ((st == int64_t{1}) || (st == int64_t{8}) || (st == int64_t{16}) || (st == int64_t{32}));
}

/// Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`).
// local
[[nodiscard]] AlVal xa_be_wasm_lh_sar3_inst(auto ins, auto aff, auto sar3) {
  if (!(al_equal(al_str(xa_air_inst_op(ins)), "l.sar"))) {
    return sar3;
  } else {
    const auto ds = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if (!(al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_head(ds)))) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)))) {
      return sar3;
    } else {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(a1) == int64_t{3}))) {
        return sar3;
      } else {
        const auto dn = al_str(xa_air_v_dst_name(al_head(ds)));
        const auto vn = al_str(xa_air_v_op_arg1(a0));
        const auto p = al_get(aff, vn);
        if (al_is_null(p)) {
          return al_put(sar3, dn, al_cons(vn, int64_t{0}));
        } else if ((al_div(al_tail(p), int64_t{8}) * int64_t{8}) == al_tail(p)) {
          return al_put(sar3, dn, al_cons(al_head(p), al_div(al_tail(p), int64_t{8})));
        } else {
          return sar3;
        }
      }
    }
  }
}

/// Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_sar3_insts(auto insts, auto ii, auto n, auto aff, auto sar3) {
  if (ii >= n) {
    return sar3;
  } else {
    return xa_be_wasm_lh_sar3_insts(
      insts,
      al_fx_add(ii, int64_t{1}),
      n,
      aff,
      xa_be_wasm_lh_sar3_inst(xa_air_v_inst_at(insts, ii), aff, sar3)
    );
  }
}

/// Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_sar3_blks(auto blks, auto bi, auto nb, auto aff, auto sar3) {
  if (bi >= nb) {
    return sar3;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_lh_sar3_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      aff,
      xa_be_wasm_lh_sar3_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), aff, sar3)
    );
  }
}

/// Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`).
[[nodiscard]] AlVal xa_be_wasm_lh_sar3_zero(auto ks, auto sar3, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(sar3, k);
    return xa_be_wasm_lh_sar3_zero(
      al_tail(ks),
      sar3,
      al_if((al_is_pair(v) && (al_tail(v) == int64_t{0})), [&]() { return al_put(acc, k, v); }, [&]() { return acc; })
    );
  }
}

/// Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
/// (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_chk_edge(auto args, auto iv_pi, auto iv_nm, auto hps, auto aff, auto inv_map, auto want_step) {
  if (iv_pi >= xa_list_len(args)) {
    return nullptr;
  } else {
    const auto a = al_nth(iv_pi, args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return nullptr;
    } else {
      const auto ap = al_get(aff, al_str(xa_air_v_op_arg1(a)));
      if ((!al_is_null(ap)) &&
        al_equal(al_head(ap), iv_nm) &&
        al_truthy(xa_be_wasm_lh_step_ok_p(al_tail(ap))) &&
        ((want_step == int64_t{0}) || (al_tail(ap) == want_step))) {
        return al_cons(al_tail(ap), xa_be_wasm_lh_keep_inv(hps, args, inv_map));
      } else {
        return nullptr;
      }
    }
  }
}

/// Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_keep_inv(auto hps, auto args, auto inv_map) {
  if (al_is_null(hps) || al_is_null(args)) {
    return inv_map;
  } else {
    const auto pn = al_str(xa_air_v_dst_name(al_head(hps)));
    const auto a = al_head(args);
    const auto same = (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(al_str(xa_air_v_op_arg1(a)), pn));
    return xa_be_wasm_lh_keep_inv(
      al_tail(hps),
      al_tail(args),
      al_if(al_truthy(same), [&]() { return inv_map; }, [&]() { return al_put(inv_map, pn, nullptr); })
    );
  }
}

/// Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop).
// local
[[nodiscard]] AlVal xa_be_wasm_lh_back_args(auto blks, auto bi, auto le, auto hlbl, auto acc) {
  if (bi > le) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    return xa_be_wasm_lh_back_args(
      blks,
      al_fx_add(bi, int64_t{1}),
      le,
      hlbl,
      xa_be_wasm_lh_tgt_args(xa_be_wasm_lh_term_tgts(tm), hlbl, acc)
    );
  }
}

/// Append arg lists of targets matching `hlbl`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_tgt_args(auto ts, auto hlbl, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto t0 = al_head(ts);
    return xa_be_wasm_lh_tgt_args(
      al_tail(ts),
      hlbl,
      al_if(al_equal(al_str(xa_air_v_op_arg1(t0)), hlbl), [&]() { return al_cons(xa_air_v_op_arg2(t0), acc); }, [&]() { return acc; })
    );
  }
}

/// Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_resolve_latch(auto blks, auto lh, auto le, auto hlbl, [[maybe_unused]] auto bidx) {
  const auto direct = xa_be_wasm_lh_back_args(blks, lh, le, hlbl, nullptr);
  if (!(al_is_pair(direct) && al_is_null(al_tail(direct)))) {
    return direct;
  } else {
    const auto latch = xa_be_wasm_lh_find_latch(blks, lh, le, hlbl);
    if (al_is_null(latch)) {
      return direct;
    } else {
      const auto lb = xa_air_v_blk_at(blks, latch);
      const auto lps = xa_air_blk_params(lb);
      const auto largs = al_head(direct);
      const auto inc = xa_be_wasm_lh_back_args(blks, lh, le, al_str(xa_air_blk_name(lb)), nullptr);
      if (al_is_null(inc)) {
        return direct;
      } else {
        return xa_be_wasm_lh_subst_edges(inc, lps, largs, nullptr);
      }
    }
  }
}

/// Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_find_latch(auto blks, auto bi, auto le, auto hlbl) {
  if (bi > le) {
    return nullptr;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    if ((xa_air_v_ninsts(xa_air_blk_insts(b)) == int64_t{0}) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "jump") &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(tm)))), hlbl)) {
      return bi;
    } else {
      return xa_be_wasm_lh_find_latch(blks, al_fx_add(bi, int64_t{1}), le, hlbl);
    }
  }
}

/// Substitute latch params `lps` with each incoming edge's args in `largs`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_subst_edges(auto inc, auto lps, auto largs, auto acc) {
  if (al_is_null(inc)) {
    return acc;
  } else {
    const auto pm = xa_be_wasm_lh_zip_pm(lps, al_head(inc), AlMap{});
    return xa_be_wasm_lh_subst_edges(
      al_tail(inc),
      lps,
      largs,
      al_cons(xa_be_wasm_lh_subst_args(largs, pm, nullptr), acc)
    );
  }
}

/// Zip latch param names to incoming arg operands.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_zip_pm(auto ps, auto xs, auto m) {
  if (al_is_null(ps) || al_is_null(xs)) {
    return m;
  } else {
    return xa_be_wasm_lh_zip_pm(
      al_tail(ps),
      al_tail(xs),
      al_put(m, al_str(xa_air_v_dst_name(al_head(ps))), al_head(xs))
    );
  }
}

/// Substitute latch param vars in `args` through `pm`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_subst_args(auto args, auto pm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto rep = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return al_get(pm, al_str(xa_air_v_op_arg1(a))); }, [&]() { return nullptr; });
    return xa_be_wasm_lh_subst_args(
      al_tail(args),
      pm,
      al_cons(al_if(al_is_null(rep), [&]() { return a; }, [&]() { return rep; }), acc)
    );
  }
}

/// Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_chk_edges(auto edges, auto iv_pi, auto iv_nm, auto hps, auto aff, auto inv_map, auto want_step) {
  if (al_is_null(edges)) {
    if (want_step == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(want_step, inv_map);
    }
  } else {
    const auto r = xa_be_wasm_lh_chk_edge(al_head(edges), iv_pi, iv_nm, hps, aff, inv_map, want_step);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_wasm_lh_chk_edges(al_tail(edges), iv_pi, iv_nm, hps, aff, al_tail(r), al_head(r));
    }
  }
}

/// True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`).
[[nodiscard]] AlVal xa_be_wasm_lh_inv_p(auto nm, auto defs, auto hpm, auto inv_map) {
  if (!(al_is_null(al_get(hpm, nm)))) {
    return (!(al_is_null(al_get(inv_map, nm))));
  } else {
    return al_is_null(al_get(defs, nm));
  }
}

/// Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`).
[[nodiscard]] AlVal xa_be_wasm_lh_match_idx(auto inm, auto sc, auto off_val, auto iv_nm, auto aff, auto sar3) {
  const auto nm = xa_be_wasm_mchk_norm_idx(inm, sc, off_val, aff);
  if (al_equal(al_head(nm), iv_nm)) {
    return al_cons(int64_t{0}, al_tail(nm));
  } else {
    const auto ap0 = al_get(aff, inm);
    const auto u = al_if(al_is_null(ap0), [&]() { return inm; }, [&]() { return al_head(ap0); });
    const auto du = al_if(al_is_null(ap0), [&]() { return int64_t{0}; }, [&]() { return al_tail(ap0); });
    const auto sp = al_get(sar3, u);
    if ((!al_is_null(sp)) && al_equal(al_head(sp), iv_nm)) {
      return al_cons(int64_t{3}, (off_val + ((al_tail(sp) + du) * sc)));
    } else {
      return nullptr;
    }
  }
}

/// Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses.
[[nodiscard]] AlVal xa_be_wasm_lh_collect_chain(auto blks, auto cur, auto lh, auto le, auto bidx, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto cands) {
  const auto b = xa_air_v_blk_at(blks, cur);
  const auto insts = xa_air_blk_insts(b);
  const auto c2 = xa_be_wasm_lh_collect_insts(
    insts,
    int64_t{0},
    xa_air_v_ninsts(insts),
    cur,
    true,
    iv_nm,
    defs,
    hpm,
    inv_map,
    valtbl,
    aff,
    sar3,
    vp_pos,
    cands
  );
  const auto tm = xa_air_blk_term(b);
  if ((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")) {
    const auto nxt = al_get(bidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(tm)))));
    if ((!al_is_null(nxt)) && (nxt > cur) && (nxt <= le)) {
      return xa_be_wasm_lh_collect_chain(
        blks,
        nxt,
        lh,
        le,
        bidx,
        iv_nm,
        defs,
        hpm,
        inv_map,
        valtbl,
        aff,
        sar3,
        vp_pos,
        c2
      );
    } else {
      return c2;
    }
  } else {
    return c2;
  }
}

/// Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses.
[[nodiscard]] AlVal xa_be_wasm_lh_collect_insts(auto insts, auto ii, auto n, auto bi, auto is_body, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto cands) {
  if (ii >= n) {
    return cands;
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "v.load") || al_equal(op, "v.store")) {
      const auto vc = xa_be_wasm_lh_match_vpair(
        insts,
        ii,
        n,
        bi,
        is_body,
        iv_nm,
        defs,
        hpm,
        inv_map,
        valtbl,
        aff,
        sar3,
        vp_pos,
        cands
      );
      if (!al_is_null(vc)) {
        return xa_be_wasm_lh_collect_insts(
          insts,
          al_fx_add(ii, int64_t{2}),
          n,
          bi,
          is_body,
          iv_nm,
          defs,
          hpm,
          inv_map,
          valtbl,
          aff,
          sar3,
          vp_pos,
          vc
        );
      } else {
        const auto vc1 = xa_be_wasm_lh_match_v128(
          ins,
          ii,
          bi,
          is_body,
          iv_nm,
          defs,
          hpm,
          inv_map,
          valtbl,
          aff,
          sar3,
          cands
        );
        return xa_be_wasm_lh_collect_insts(
          insts,
          al_fx_add(ii, int64_t{1}),
          n,
          bi,
          is_body,
          iv_nm,
          defs,
          hpm,
          inv_map,
          valtbl,
          aff,
          sar3,
          vp_pos,
          al_if(al_is_null(vc1), [&]() { return cands; }, [&]() { return vc1; })
        );
      }
    } else if (!(al_equal(op, "l.loadx") || al_equal(op, "l.storex"))) {
      return xa_be_wasm_lh_collect_insts(
        insts,
        al_fx_add(ii, int64_t{1}),
        n,
        bi,
        is_body,
        iv_nm,
        defs,
        hpm,
        inv_map,
        valtbl,
        aff,
        sar3,
        vp_pos,
        cands
      );
    } else {
      const auto args = xa_air_inst_args(ins);
      const auto ty = xa_be_wasm_imm_type(args);
      const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
      const auto bop = al_nth(int64_t{0}, rest);
      const auto iop = al_nth(int64_t{1}, rest);
      const auto sop = al_nth(int64_t{2}, rest);
      const auto rn = xa_list_len(rest);
      const auto off = [&]() -> AlVal {
        if (al_equal(op, "l.loadx") && (rn >= int64_t{4})) {
          return al_nth(int64_t{3}, rest);
        } else if (al_equal(op, "l.storex") && (rn >= int64_t{5})) {
          return al_nth(int64_t{3}, rest);
        } else {
          return al_list(al_sym("imm-i"), int64_t{0});
        }
      }();
      const auto mty = [&]() -> AlVal {
        if (al_is_null(ty)) {
          if (al_equal(op, "l.loadx")) {
            return xa_be_wasm_tyname(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins))));
          } else {
            return xa_be_wasm_tyname(xa_air_v_op_type(al_nth(al_fx_sub(rn, int64_t{1}), rest), valtbl));
          }
        } else {
          return ty;
        }
      }();
      if (!(al_eq(xa_air_v_op_tag(bop), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(iop), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(sop), al_sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(off), al_sym("imm-i")))) {
        return xa_be_wasm_lh_collect_insts(
          insts,
          al_fx_add(ii, int64_t{1}),
          n,
          bi,
          is_body,
          iv_nm,
          defs,
          hpm,
          inv_map,
          valtbl,
          aff,
          sar3,
          vp_pos,
          cands
        );
      } else {
        const auto bsym = xa_air_v_op_arg1(bop);
        const auto bnm = al_str(bsym);
        const auto sc = xa_air_v_op_arg1(sop);
        const auto mt = [&]() -> AlVal {
          if ((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8})) {
            return xa_be_wasm_lh_match_idx(
              al_str(xa_air_v_op_arg1(iop)),
              sc,
              xa_air_v_op_arg1(off),
              iv_nm,
              aff,
              sar3
            );
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(mt)) && al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))) {
          const auto sh = al_head(mt);
          const auto k = al_tail(mt);
          const auto e = (k + xa_be_wasm_mem_width(mty));
          const auto ck = al_cat(bnm, al_cat(al_bytes_byte(int64_t{0}), al_cat(al_str(sc), al_cat(":", al_str(sh)))));
          const auto prev = al_get(cands, ck);
          const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
          const auto ent = [&]() -> AlVal {
            if (al_is_null(prev)) {
              return al_list(bsym, sc, sh, k, e, al_list(key), is_body, nullptr);
            } else {
              return al_list(
                bsym,
                sc,
                sh,
                al_if((k < al_nth(int64_t{3}, prev)), [&]() { return k; }, [&]() { return al_nth(int64_t{3}, prev); }),
                al_if((e > al_nth(int64_t{4}, prev)), [&]() { return e; }, [&]() { return al_nth(int64_t{4}, prev); }),
                al_cons(key, al_nth(int64_t{5}, prev)),
                al_or(al_nth(int64_t{6}, prev), [&]() -> AlVal { return is_body; }),
                al_nth(int64_t{7}, prev)
              );
            }
          }();
          return xa_be_wasm_lh_collect_insts(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            is_body,
            iv_nm,
            defs,
            hpm,
            inv_map,
            valtbl,
            aff,
            sar3,
            vp_pos,
            al_put(cands, ck, ent)
          );
        } else {
          return xa_be_wasm_lh_collect_insts(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            is_body,
            iv_nm,
            defs,
            hpm,
            inv_map,
            valtbl,
            aff,
            sar3,
            vp_pos,
            cands
          );
        }
      }
    }
  }
}

/// Mark all instruction keys in `ks` in `skip`.
[[nodiscard]] AlVal xa_be_wasm_lh_mark_skip(auto ks, auto skip) {
  if (al_is_null(ks)) {
    return skip;
  } else {
    return xa_be_wasm_lh_mark_skip(al_tail(ks), al_put(skip, al_head(ks), true));
  }
}

/// Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_one_loop(auto blks, auto lh, auto le, auto all_hs, auto bidx, auto ng, auto valtbl, auto aff, auto sar3, auto vp_pos, auto skip, auto vp_skip, auto lhoist, auto ghoist) {
  const auto hb = xa_air_v_blk_at(blks, lh);
  const auto tm = xa_air_blk_term(hb);
  const auto unch = al_list(skip, vp_skip, lhoist, ghoist);
  if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return unch;
  } else {
    const auto targs = xa_air_term_args(tm);
    const auto ti0 = al_get(bidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, targs))));
    const auto ti1 = al_get(bidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, targs))));
    const auto exit0 = ((!al_is_null(ti0)) && ((ti0 < lh) || (ti0 > le)));
    const auto exit1 = ((!al_is_null(ti1)) && ((ti1 < lh) || (ti1 > le)));
    const auto in0 = ((!al_is_null(ti0)) && (ti0 > lh) && (ti0 <= le));
    const auto in1 = ((!al_is_null(ti1)) && (ti1 > lh) && (ti1 <= le));
    const auto exit_true = al_and(exit0, [&]() -> AlVal { return in1; });
    const auto body_true = al_and(exit1, [&]() -> AlVal { return in0; });
    const auto body_bi = [&]() -> AlVal {
      if (al_truthy(exit_true)) {
        return ti1;
      } else if (al_truthy(body_true)) {
        return ti0;
      } else {
        return int64_t{-1};
      }
    }();
    if (body_bi < int64_t{0}) {
      return unch;
    } else {
      const auto hinsts = xa_air_blk_insts(hb);
      const auto ca = al_head(xa_air_term_args(tm));
      const auto cins = [&]() -> AlVal {
        if ((!al_is_null(ca)) && al_eq(xa_air_v_op_tag(ca), al_sym("var"))) {
          return xa_be_wasm_lh_find_def(
            hinsts,
            int64_t{0},
            xa_air_v_ninsts(hinsts),
            al_str(xa_air_v_op_arg1(ca))
          );
        } else {
          return nullptr;
        }
      }();
      const auto cop = al_if(al_is_null(cins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cins)); });
      const auto lt_p = al_or(
        al_and(exit_true, [&]() -> AlVal { return al_equal(cop, "l.ge"); }),
        [&]() -> AlVal {
          return al_and(body_true, [&]() -> AlVal { return al_equal(cop, "l.lt"); });
        }
      );
      const auto le_p = al_or(
        al_and(exit_true, [&]() -> AlVal { return al_equal(cop, "l.gt"); }),
        [&]() -> AlVal {
          return al_and(body_true, [&]() -> AlVal { return al_equal(cop, "l.le"); });
        }
      );
      if (!(al_truthy(lt_p) || al_truthy(le_p))) {
        return unch;
      } else {
        const auto cargs = xa_air_inst_args(cins);
        const auto lhs = al_nth(int64_t{0}, cargs);
        const auto lim_op = al_nth(int64_t{1}, cargs);
        const auto iv_ap = al_if(al_eq(xa_air_v_op_tag(lhs), al_sym("var")), [&]() { return xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(lhs)), int64_t{1}, int64_t{0}, aff); }, [&]() { return nullptr; });
        const auto hps = xa_air_blk_params(hb);
        const auto iv_nm = al_if(((!al_is_null(iv_ap)) && (al_tail(iv_ap) == int64_t{0})), [&]() { return al_head(iv_ap); }, [&]() { return nullptr; });
        const auto iv_pi = al_if(al_is_null(iv_nm), [&]() { return int64_t{-1}; }, [&]() { return xa_be_wasm_lh_param_idx(hps, iv_nm, int64_t{0}); });
        if ((iv_pi < int64_t{0}) ||
          (!(al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_nth(iv_pi, hps))))))) {
          return unch;
        } else {
          const auto sc = xa_be_wasm_lh_scan_blks(
            blks,
            lh,
            lh,
            le,
            bidx,
            ng,
            AlMap{},
            nullptr,
            nullptr,
            nullptr,
            int64_t{0}
          );
          const auto is_wfh = xa_air_v_has_attr_p(xa_air_blk_attrs(hb), "lv-wfh");
          if (!(al_truthy(al_nth(int64_t{0}, sc)))) {
            return unch;
          } else {
            const auto defs = al_nth(int64_t{1}, sc);
            const auto hpm = xa_be_wasm_lh_add_params(hps, AlMap{});
            const auto edges = xa_be_wasm_lh_resolve_latch(blks, lh, le, al_str(xa_air_blk_name(hb)), bidx);
            const auto er = al_if(al_is_null(edges), [&]() { return nullptr; }, [&]() { return xa_be_wasm_lh_chk_edges(edges, iv_pi, iv_nm, hps, aff, hpm, int64_t{0}); });
            const auto step = al_if(al_is_null(er), [&]() { return int64_t{0}; }, [&]() { return al_head(er); });
            const auto inv_map = al_if(al_is_null(er), [&]() { return nullptr; }, [&]() { return al_tail(er); });
            const auto lim_norm = [&]() -> AlVal {
              if ((!al_is_null(inv_map)) && al_eq(xa_air_v_op_tag(lim_op), al_sym("var"))) {
                const auto lnm = al_str(xa_air_v_op_arg1(lim_op));
                const auto lap = al_get(aff, lnm);
                if ((!al_is_null(lap)) &&
                  (al_tail(lap) == int64_t{0}) &&
                  al_truthy(xa_be_wasm_lh_inv_p(al_head(lap), defs, hpm, inv_map))) {
                  const auto nm = al_head(lap);
                  if (!(al_is_null(al_get(valtbl, nm)))) {
                    return al_list(al_sym("var"), nm);
                  } else if (!(al_is_null(al_get(valtbl, al_sym(nm))))) {
                    return al_list(al_sym("var"), al_sym(nm));
                  } else {
                    return lim_op;
                  }
                } else {
                  return lim_op;
                }
              } else {
                return lim_op;
              }
            }();
            const auto lim_ok = al_and(
              (!al_is_null(inv_map)),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    al_eq(xa_air_v_op_tag(lim_norm), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return al_and(
                        (al_truthy(le_p) ? (xa_air_v_op_arg1(lim_norm) >= int64_t{-34359738368LL}) : (xa_air_v_op_arg1(lim_norm) > int64_t{-34359738368LL})),
                        [&]() -> AlVal {
                          return (xa_air_v_op_arg1(lim_norm) <= int64_t{34359738368LL});
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(lim_norm), al_sym("var")),
                      [&]() -> AlVal {
                        return al_and(
                          xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(lim_norm, valtbl)),
                          [&]() -> AlVal {
                            return xa_be_wasm_lh_inv_p(al_str(xa_air_v_op_arg1(lim_norm)), defs, hpm, inv_map);
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
            if (!al_truthy(lim_ok)) {
              return unch;
            } else {
              const auto iv_sym = xa_air_v_dst_name(al_nth(iv_pi, hps));
              const auto trap_ok = al_and(
                (!(al_truthy(al_nth(int64_t{3}, sc)))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(al_nth(int64_t{4}, sc)))),
                    [&]() -> AlVal {
                      return al_or(is_wfh, [&]() -> AlVal { return (!(al_truthy(al_nth(int64_t{2}, sc)))); });
                    }
                  );
                }
              );
              return xa_be_wasm_lh_plan_loop(
                blks,
                lh,
                le,
                body_bi,
                bidx,
                all_hs,
                iv_sym,
                iv_nm,
                lim_norm,
                step,
                le_p,
                trap_ok,
                al_nth(int64_t{5}, sc),
                defs,
                hpm,
                inv_map,
                valtbl,
                aff,
                sar3,
                vp_pos,
                skip,
                vp_skip,
                lhoist,
                ghoist
              );
            }
          }
        }
      }
    }
  }
}

/// Run loop-invariant indexed bounds-check hoisting across all loops in `lend`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_all_loops(auto hs, auto all_hs, auto blks, auto lend, auto bidx, auto ng, auto valtbl, auto aff, auto sar3, auto vp_pos, auto skip, auto vp_skip, auto lhoist, auto ghoist) {
  if (al_is_null(hs)) {
    return al_list(skip, vp_skip, lhoist, ghoist);
  } else {
    const auto lh = al_head(hs);
    const auto r = xa_be_wasm_lh_one_loop(
      blks,
      lh,
      al_get(lend, lh),
      all_hs,
      bidx,
      ng,
      valtbl,
      aff,
      sar3,
      vp_pos,
      skip,
      vp_skip,
      lhoist,
      ghoist
    );
    return xa_be_wasm_lh_all_loops(
      al_tail(hs),
      all_hs,
      blks,
      lend,
      bidx,
      ng,
      valtbl,
      aff,
      sar3,
      vp_pos,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Map block name strings to block indices `0..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_lh_bidx(auto blks, auto bi, auto nb, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    return xa_be_wasm_lh_bidx(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_put(m, al_str(xa_air_blk_name(xa_air_v_blk_at(blks, bi))), bi)
    );
  }
}

/// Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`.
[[nodiscard]] AlVal xa_be_wasm_lhoist_scale(auto sc, auto sh, auto acc) {
  const auto a0 = al_if((sh == int64_t{3}), [&]() { return xa_obj_wasm_op(int64_t{135}, xa_obj_wasm_i64_const(int64_t{3}, acc)); }, [&]() { return acc; });
  if (sc == int64_t{1}) {
    return a0;
  } else if (sc == int64_t{2}) {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{1}, a0));
  } else if (sc == int64_t{4}) {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{2}, a0));
  } else {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, a0));
  }
}

/// Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`).
[[nodiscard]] AlVal xa_be_wasm_lhoist_push_ivmax(auto iv_op, auto lim_op, auto step, auto le_p, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto a0 = al_if(al_truthy(le_p), [&]() { return al_head(r0); }, [&]() { return xa_obj_wasm_op(int64_t{125}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r0))); });
  if (step == int64_t{1}) {
    return al_cons(a0, al_tail(r0));
  } else {
    const auto r1 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r0), a0);
    const auto a1 = al_if(al_truthy(le_p), [&]() { return al_head(r1); }, [&]() { return xa_obj_wasm_op(int64_t{125}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r1))); });
    const auto r2 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r1), a1);
    const auto a2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r2);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{125}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((step - int64_t{1}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{131}, _x_th_3);
      return xa_obj_wasm_op(int64_t{125}, _x_th_4);
    }();
    return al_cons(a2, al_tail(r2));
  }
}

/// Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`.
// local
[[nodiscard]] AlVal xa_be_wasm_lhoist_emit_one(auto ent, auto fx, auto mc, auto acc) {
  const auto base_op = al_list(al_sym("var"), al_nth(int64_t{0}, ent));
  const auto iv_op = al_list(al_sym("var"), al_nth(int64_t{1}, ent));
  const auto lim_op = al_nth(int64_t{2}, ent);
  const auto sc = al_nth(int64_t{3}, ent);
  const auto sh = al_nth(int64_t{4}, ent);
  const auto step = al_nth(int64_t{5}, ent);
  const auto lo = al_nth(int64_t{6}, ent);
  const auto hi = al_nth(int64_t{7}, ent);
  const auto le_p = al_nth(int64_t{8}, ent);
  const auto span = (hi - lo);
  const auto tb = al_get(fx, "tb");
  const auto r0 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto a1 = xa_obj_wasm_if(
    int64_t{64},
    xa_obj_wasm_op((al_truthy(le_p) ? int64_t{87} : int64_t{83}), al_head(r1))
  );
  const auto rmx = xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, al_tail(r1), a1);
  const auto amx = xa_obj_wasm_local_tee(tb, al_head(rmx));
  const auto r2 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(rmx), amx);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r2);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{125}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{34359738368LL}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{86}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_oob_br(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_local_get(tb, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_i64_const((int64_t{9223372036854775807LL} - step), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_op(int64_t{85}, _x_th_7);
    return xa_be_wasm_oob_br(_x_th_8);
  }();
  const auto r4a = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, al_tail(r2), a2);
  const auto r4b = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r4a), al_head(r4a));
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_lhoist_scale(sc, sh, al_head(r4b));
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{124}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(span, fx, _x_th_4);
    return xa_be_wasm_oob_br(_x_th_5);
  }();
  const auto r5 = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, al_tail(r4b), a4);
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_lhoist_scale(sc, sh, xa_obj_wasm_local_get(tb, al_head(r5)));
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{124}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(span, fx, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
    return xa_obj_wasm_end(_x_th_6);
  }();
  return al_cons(a6, al_tail(r5));
}

/// Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`.
// local
[[nodiscard]] AlVal xa_be_wasm_lhoist_emit_list(auto hlst, auto fx, auto mc, auto acc) {
  if (al_is_null(hlst)) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_lhoist_emit_one(al_head(hlst), fx, mc, acc);
    return xa_be_wasm_lhoist_emit_list(al_tail(hlst), fx, al_tail(r), al_head(r));
  }
}

/// Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function.
[[nodiscard]] AlVal xa_be_wasm_mchk_plan(auto blks, auto infos, auto nb, auto scfg, auto ng, auto valtbl, auto vp_pos) {
  const auto preds = xa_be_wasm_ssync_preds(infos, int64_t{0}, nb, AlMap{});
  const auto lend = al_if(al_is_null(scfg), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{1}, scfg); });
  const auto lhs = al_if((al_is_null(scfg) || (al_len(lend) == int64_t{0})), [&]() { return nullptr; }, [&]() { return al_map_keys(lend); });
  const auto aff = xa_be_wasm_mchk_aff_blks(blks, int64_t{0}, nb, AlMap{});
  const auto sar3 = al_if(al_list_empty(lhs), [&]() { return AlMap{}; }, [&]() { return xa_be_wasm_lh_sar3_blks(blks, int64_t{0}, nb, aff, AlMap{}); });
  const auto lh_r = [&]() -> AlVal {
    if (al_list_empty(lhs)) {
      return al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{});
    } else {
      return xa_be_wasm_lh_all_loops(
        lhs,
        lhs,
        blks,
        lend,
        xa_be_wasm_lh_bidx(blks, int64_t{0}, nb, AlMap{}),
        ng,
        valtbl,
        aff,
        sar3,
        vp_pos,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{}
      );
    }
  }();
  const auto res = xa_be_wasm_mchk_blks(
    blks,
    int64_t{0},
    nb,
    preds,
    lend,
    AlMap{},
    al_nth(int64_t{0}, lh_r),
    AlMap{},
    ng,
    valtbl,
    aff
  );
  const auto vlh = xa_be_wasm_vlh_plan(blks, nb, scfg, ng, valtbl, aff);
  const auto sp0 = al_tail(res);
  const auto sp1 = al_if((al_len(al_nth(int64_t{1}, lh_r)) > int64_t{0}), [&]() { return al_put(sp0, "vp-skip", al_nth(int64_t{1}, lh_r)); }, [&]() { return sp0; });
  const auto sp2 = al_if((al_len(al_nth(int64_t{2}, lh_r)) > int64_t{0}), [&]() { return al_put(sp1, "lhoist", al_nth(int64_t{2}, lh_r)); }, [&]() { return sp1; });
  const auto sp3 = al_if((al_len(al_nth(int64_t{3}, lh_r)) > int64_t{0}), [&]() { return al_put(sp2, "ghoist", al_nth(int64_t{3}, lh_r)); }, [&]() { return sp2; });
  const auto sp4 = al_if((al_len(vlh) > int64_t{0}), [&]() { return al_put(sp3, "vlh", vlh); }, [&]() { return sp3; });
  const auto sp5 = al_if((al_len(aff) > int64_t{0}), [&]() { return al_put(sp4, "aff", aff); }, [&]() { return sp4; });
  return al_cons(al_head(res), sp5);
}

/// True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls.
[[nodiscard]] AlVal xa_be_wasm_inline_mem_p(auto bi, auto fx, auto mc) {
  return al_and(
    (!(al_truthy(xa_be_wasm_o(mc, "compact")))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(al_get(fx, "rt-p")))),
        [&]() -> AlVal {
          return al_or(
            [&]() -> AlVal {
              const auto ilb = al_get(fx, "in-loop-blks");
              return ((!al_is_null(ilb)) && (!(al_is_null(al_get(ilb, bi)))));
            }(),
            [&]() -> AlVal {
              return al_and(
                al_get(fx, "use-tlim8"),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto scfg = al_get(fx, "scfg");
                    return ((!al_is_null(scfg)) &&
                      (!(al_truthy(xa_air_v_has_attr_p(
                        xa_air_blk_attrs(xa_air_v_blk_at(al_nth(int64_t{0}, scfg), bi)),
                        "cold"
                      )))));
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

/// Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active.
[[nodiscard]] AlVal xa_be_wasm_chk_limit_fx(auto nb, auto fx, auto acc) {
  if ((nb == int64_t{8}) && al_truthy(al_get(fx, "use-tlim8"))) {
    return xa_obj_wasm_op(int64_t{86}, xa_obj_wasm_local_get(al_get(fx, "tlim8"), acc));
  } else {
    return xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), acc);
  }
}

/// Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`).
[[nodiscard]] AlVal xa_be_wasm_addr_inline(auto base, auto off, auto nb, auto fx, auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  if (al_truthy(xa_be_wasm_bias_p(off))) {
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    return al_cons([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r0);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - int64_t{4096}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{124}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_tee(ta, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(nb, fx, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
      return xa_obj_wasm_op(int64_t{167}, _x_th_7);
    }(), al_tail(r0));
  } else {
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
        return r0;
      } else {
        const auto ro = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
        return al_cons(al_cons(int64_t{124}, al_head(ro)), al_tail(ro));
      }
    }();
    return al_cons([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r1);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(ta, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{4096}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{125}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(nb, fx, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
      return xa_obj_wasm_op(int64_t{167}, _x_th_7);
    }(), al_tail(r1));
  }
}

/// Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset.
[[nodiscard]] AlVal xa_be_wasm_addrx_inline(auto base, auto idx, auto scale, auto off, auto nb, auto fx, auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto r2 = [&]() -> AlVal {
    if (sk == int64_t{1}) {
      return r1;
    } else if (sk == int64_t{2}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{4}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{2}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{8}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, al_head(r1))), al_tail(r1));
    } else {
      const auto rs = xa_be_wasm_op(scale, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(al_cons(int64_t{126}, al_head(rs)), al_tail(rs));
    }
  }();
  const auto a2 = al_cons(int64_t{124}, al_head(r2));
  if (al_truthy(xa_be_wasm_bias_p(off))) {
    return al_cons([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a2;
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - int64_t{4096}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{124}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_tee(ta, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(nb, fx, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
      return xa_obj_wasm_op(int64_t{167}, _x_th_7);
    }(), al_tail(r2));
  } else {
    const auto r3 = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
        return al_cons(a2, al_tail(r2));
      } else {
        const auto ro = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r2), a2);
        return al_cons(al_cons(int64_t{124}, al_head(ro)), al_tail(ro));
      }
    }();
    return al_cons([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r3);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(ta, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{4096}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{125}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(nb, fx, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
      return xa_obj_wasm_op(int64_t{167}, _x_th_7);
    }(), al_tail(r3));
  }
}

/// Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops).
// local
[[nodiscard]] AlVal xa_be_wasm_unchecked_addr(auto base, auto k, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto a1 = xa_obj_wasm_op(int64_t{167}, al_head(r0));
  return al_cons(al_if(((k >= int64_t{0}) && (k <= int64_t{4096})), [&]() { return a1; }, [&]() { return xa_obj_wasm_op(int64_t{106}, xa_obj_wasm_i32_const(k, a1)); }), al_tail(r0));
}

/// Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`.
// local
[[nodiscard]] AlVal xa_be_wasm_unchecked_moff(auto k) {
  if ((k >= int64_t{0}) && (k <= int64_t{4096})) {
    return k;
  } else {
    return int64_t{0};
  }
}

/// Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
/// Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
// local
[[nodiscard]] AlVal xa_be_wasm_unchecked_addrx(auto base, auto idx, auto scale, auto k, auto fx, auto mc, auto acc) {
  const auto bm = al_get(fx, "b32-map");
  const auto bl = al_if(((!al_is_null(bm)) && al_eq(xa_air_v_op_tag(base), al_sym("var"))), [&]() { return al_get(bm, al_str(xa_air_v_op_arg1(base))); }, [&]() { return nullptr; });
  const auto r0 = [&]() -> AlVal {
    if (!al_is_null(bl)) {
      return al_cons(xa_obj_wasm_local_get(bl, acc), mc);
    } else {
      const auto rb = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_obj_wasm_op(int64_t{167}, al_head(rb)), al_tail(rb));
    }
  }();
  const auto il = al_if(((!al_is_null(bm)) && al_eq(xa_air_v_op_tag(idx), al_sym("var"))), [&]() { return al_get(bm, al_str(xa_air_v_op_arg1(idx))); }, [&]() { return nullptr; });
  const auto r1 = [&]() -> AlVal {
    if (!al_is_null(il)) {
      return al_cons(xa_obj_wasm_local_get(il, al_head(r0)), al_tail(r0));
    } else {
      const auto ri = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_obj_wasm_op(int64_t{167}, al_head(ri)), al_tail(ri));
    }
  }();
  const auto a1 = al_head(r1);
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto a2 = [&]() -> AlVal {
    if (sk == int64_t{1}) {
      return a1;
    } else if (sk == int64_t{2}) {
      return xa_obj_wasm_op(int64_t{116}, xa_obj_wasm_i32_const(int64_t{1}, a1));
    } else if (sk == int64_t{4}) {
      return xa_obj_wasm_op(int64_t{116}, xa_obj_wasm_i32_const(int64_t{2}, a1));
    } else if (sk == int64_t{8}) {
      return xa_obj_wasm_op(int64_t{116}, xa_obj_wasm_i32_const(int64_t{3}, a1));
    } else {
      return xa_obj_wasm_op(int64_t{108}, xa_obj_wasm_i32_const(sk, a1));
    }
  }();
  const auto a3 = xa_obj_wasm_op(int64_t{106}, a2);
  return al_cons(al_if(((k >= int64_t{0}) && (k <= int64_t{4096})), [&]() { return a3; }, [&]() { return xa_obj_wasm_op(int64_t{106}, xa_obj_wasm_i32_const(k, a3)); }), al_tail(r1));
}

/// Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`.
// local
[[nodiscard]] AlVal xa_be_wasm_span_addr(auto base, auto k_min, auto span, auto fx, auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r0);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const((k_min - int64_t{4096}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{124}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_tee(ta, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(span, fx, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
    return xa_obj_wasm_op(int64_t{167}, _x_th_7);
  }();
  return al_cons(a1, al_tail(r0));
}

/// Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`.
// local
[[nodiscard]] AlVal xa_be_wasm_span_addrx(auto base, auto idx, auto scale, auto k_min, auto span, auto fx, auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto r2 = [&]() -> AlVal {
    if (sk == int64_t{1}) {
      return r1;
    } else if (sk == int64_t{2}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{4}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{2}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{8}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, al_head(r1))), al_tail(r1));
    } else {
      const auto rs = xa_be_wasm_op(scale, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(al_cons(int64_t{126}, al_head(rs)), al_tail(rs));
    }
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_cons(int64_t{124}, al_head(r2));
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const((k_min - int64_t{4096}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{124}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_tee(ta, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit_fx(span, fx, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
    return xa_obj_wasm_op(int64_t{167}, _x_th_7);
  }();
  return al_cons(a2, al_tail(r2));
}

/// Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops.
[[nodiscard]] AlVal xa_be_wasm_emit_load_opt(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
  const auto off = al_if(al_is_pair(al_tail(rest)), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  const auto skip = al_get(fx, "mchk-skip");
  const auto spans = al_get(fx, "mchk-span");
  if ((!al_is_null(skip)) && (!(al_is_null(al_get(skip, key))))) {
    const auto k = xa_air_v_op_arg1(off);
    const auto r = xa_be_wasm_unchecked_addr(
      al_nth(int64_t{0}, rest),
      k,
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), al_head(r))
    ), al_tail(r));
  } else if ((!al_is_null(spans)) && (!(al_is_null(al_get(spans, key))))) {
    const auto sp = al_get(spans, key);
    const auto r = xa_be_wasm_span_addr(
      al_nth(int64_t{0}, rest),
      al_head(sp),
      al_tail(sp),
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    const auto mo = (int64_t{4096} + (xa_air_v_op_arg1(off) - al_head(sp)));
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, mo, al_head(r))
    ), al_tail(r));
  } else if (al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
    const auto r = xa_be_wasm_addr_inline(
      al_nth(int64_t{0}, rest),
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), al_head(r))
    ), al_tail(r));
  } else {
    return xa_be_wasm_emit_load(ins, fx, mc, acc);
  }
}

/// Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops.
[[nodiscard]] AlVal xa_be_wasm_emit_store_opt(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto off = al_nth(int64_t{1}, rest);
  const auto vop = al_nth(int64_t{2}, rest);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_opty(vop, fx); }, [&]() { return ty; });
  const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  const auto skip = al_get(fx, "mchk-skip");
  if ((!al_is_null(skip)) &&
    (!(al_is_null(al_get(skip, key)))) &&
    (!(al_truthy(xa_be_wasm_o(mc, "compact")) &&
      (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
      (xa_be_wasm_mem_width(mty) == int64_t{8}) &&
      (!al_is_null(xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off))))))) {
    const auto k = xa_air_v_op_arg1(off);
    const auto r0 = xa_be_wasm_unchecked_addr(al_nth(int64_t{0}, rest), k, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), al_head(r1)), al_tail(r1));
  } else if (al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
    const auto r0 = xa_be_wasm_addr_inline(
      al_nth(int64_t{0}, rest),
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      acc
    );
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), al_head(r1)), al_tail(r1));
  } else {
    return xa_be_wasm_emit_store(ins, fx, mc, acc);
  }
}

/// Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops.
[[nodiscard]] AlVal xa_be_wasm_emit_loadx_opt(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
  const auto off = al_if((xa_list_len(rest) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  const auto skip = al_get(fx, "mchk-skip");
  const auto spans = al_get(fx, "mchk-span");
  if ((!al_is_null(skip)) && (!(al_is_null(al_get(skip, key))))) {
    const auto k = xa_air_v_op_arg1(off);
    const auto r = xa_be_wasm_unchecked_addrx(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      al_nth(int64_t{2}, rest),
      k,
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), al_head(r))
    ), al_tail(r));
  } else if ((!al_is_null(spans)) && (!(al_is_null(al_get(spans, key))))) {
    const auto sp = al_get(spans, key);
    const auto r = xa_be_wasm_span_addrx(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      al_nth(int64_t{2}, rest),
      al_head(sp),
      al_tail(sp),
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    const auto mo = (int64_t{4096} + (xa_air_v_op_arg1(off) - al_head(sp)));
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, mo, al_head(r))
    ), al_tail(r));
  } else if (al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
    const auto r = xa_be_wasm_addrx_inline(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      al_nth(int64_t{2}, rest),
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      xa_be_wasm_slot_pre(sk, fx, acc)
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), al_head(r))
    ), al_tail(r));
  } else {
    return xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc);
  }
}

/// Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops.
[[nodiscard]] AlVal xa_be_wasm_emit_storex_opt(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto n = xa_list_len(rest);
  const auto vop = al_nth(al_fx_sub(n, int64_t{1}), rest);
  const auto off = al_if((n >= int64_t{5}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_opty(vop, fx); }, [&]() { return ty; });
  const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  const auto skip = al_get(fx, "mchk-skip");
  if ((!al_is_null(skip)) && (!(al_is_null(al_get(skip, key))))) {
    const auto k = xa_air_v_op_arg1(off);
    const auto r0 = xa_be_wasm_unchecked_addrx(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      al_nth(int64_t{2}, rest),
      k,
      fx,
      mc,
      acc
    );
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), al_head(r1)), al_tail(r1));
  } else if (al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
    const auto r0 = xa_be_wasm_addrx_inline(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      al_nth(int64_t{2}, rest),
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      acc
    );
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), al_head(r1)), al_tail(r1));
  } else {
    return xa_be_wasm_emit_storex_diet(ins, fx, mc, acc);
  }
}

/// Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
/// Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
[[nodiscard]] AlVal xa_be_wasm_emit_call_inline(auto ins, [[maybe_unused]] auto bi, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto nm = xa_air_v_callee_name(args);
  const auto ds = xa_air_inst_dsts(ins);
  const auto vw_p = al_equal(nm, "rt_w1d_vec_writable");
  const auto in_p = al_equal(nm, "rt_w1d_in_nursery");
  if (al_equal(op, "call.rt") &&
    (al_truthy(vw_p) || al_truthy(in_p)) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    (!(al_truthy(xa_be_wasm_o(mc, "compact")))) &&
    (!(al_truthy(al_get(fx, "rt-p"))))) {
    const auto ta = al_get(fx, "ta");
    const auto tb = al_get(fx, "tb");
    const auto b0 = xa_be_wasm_tc_base();
    const auto ns = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("nursery-start")));
    const auto ab = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("arena-base")));
    const auto ne = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("nursery-end")));
    const auto ad = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("arena-depth")));
    const auto os = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("old-start")));
    const auto ob = (b0 + al_nth(int64_t{0}, xa_air_tc_slot_info("old-bump")));
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{126}, nullptr, fx, mc, acc);
    const auto a_nur = xa_be_wasm_asm(
      al_head(r0),
      ltee(ta),
      i32(ns),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      op(int64_t{90}),
      lget(ta),
      i32(ab),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      ltee(tb),
      op(int64_t{90}),
      op(int64_t{113}),
      lget(ta),
      i32(ne),
      mem(int64_t{41}, int64_t{3}, int64_t{0}),
      op(int64_t{84}),
      op(int64_t{113})
    );
    const auto a_res = [&]() -> AlVal {
      if (al_truthy(in_p)) {
        return xa_obj_wasm_op(int64_t{173}, a_nur);
      } else {
        return xa_be_wasm_asm(
          a_nur,
          if_(int64_t{126}),
          i64(int64_t{1}),
          else_(),
          lget(tb),
          i32(ad),
          mem(int64_t{41}, int64_t{3}, int64_t{0}),
          op(int64_t{132}),
          op(int64_t{80}),
          lget(ta),
          i32(os),
          mem(int64_t{41}, int64_t{3}, int64_t{0}),
          op(int64_t{90}),
          op(int64_t{113}),
          lget(ta),
          i32(ob),
          mem(int64_t{41}, int64_t{3}, int64_t{0}),
          op(int64_t{84}),
          op(int64_t{113}),
          op(int64_t{173}),
          end()
        );
      }
    }();
    return al_cons(xa_be_wasm_set(xa_air_v_dst_name(al_head(ds)), int64_t{126}, fx, a_res), al_tail(r0));
  } else {
    return nullptr;
  }
}

/// Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_q_need_list(auto xs, auto d, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_be_wasm_q_need_list(
      al_tail(xs),
      d,
      al_cons(al_cons(al_fx_add(d, int64_t{1}), al_head(xs)), stk)
    );
  }
}

/// Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward.
// local
[[nodiscard]] AlVal xa_be_wasm_q_need_vec(auto xs, auto k, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_be_wasm_q_need_vec(
      al_tail(xs),
      al_fx_add(k, int64_t{1}),
      al_cons(al_cons(k, al_head(xs)), stk)
    );
  }
}

/// Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed).
[[nodiscard]] AlVal xa_be_wasm_q_vec_fill(auto rev_elems, auto d, auto i, auto rest) {
  if (al_is_null(rev_elems)) {
    return rest;
  } else {
    return xa_be_wasm_q_vec_fill(
      al_tail(rev_elems),
      d,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_list(al_sym("visit"), al_fx_add(d, int64_t{1}), al_head(rev_elems)), al_cons(al_list(al_sym("vset"), d, i), rest))
    );
  }
}

/// Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity.
[[nodiscard]] AlVal xa_be_wasm_q_check_cap(auto nslots, auto mc) {
  const auto need = al_fx_mul(int64_t{8}, al_fx_add(nslots, int64_t{2}));
  const auto avail = al_fx_sub(al_fx_sub(xa_be_wasm_shadow_hi(mc), xa_be_wasm_shadow_soft_mc(mc)), int64_t{16384});
  if (need > avail) {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: quoted literal requires ", al_str(nslots), " startup shadow slots (exceeds shadow stack capacity)")));
  } else {
    return true;
  }
}

/// Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`.
// local
[[nodiscard]] AlVal xa_be_wasm_q_need_loop(auto stk, auto mx) {
  if (al_is_null(stk)) {
    return mx;
  } else {
    const auto top = al_head(stk);
    const auto d = al_head(top);
    const auto qv = al_tail(top);
    const auto rem = al_tail(stk);
    const auto mx1 = al_if((al_fx_add(d, int64_t{1}) > mx), [&]() { return al_fx_add(d, int64_t{1}); }, [&]() { return mx; });
    if (al_is_pair(qv) && al_eq(al_head(qv), al_sym("__xa_vec_lit"))) {
      if (!al_truthy(xa_air_proper_list_p(al_tail(qv)))) {
        throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
      } else {
        const auto n = xa_list_len(al_tail(qv));
        if (n >= int64_t{32}) {
          const auto mx2 = al_if((al_fx_add(d, int64_t{2}) > mx1), [&]() { return al_fx_add(d, int64_t{2}); }, [&]() { return mx1; });
          return xa_be_wasm_q_need_loop(xa_be_wasm_q_need_list(al_tail(qv), d, rem), mx2);
        } else {
          const auto need = al_fx_add(al_fx_add(d, n), int64_t{1});
          const auto mx2 = al_if((need > mx1), [&]() { return need; }, [&]() { return mx1; });
          return xa_be_wasm_q_need_loop(
            xa_be_wasm_q_need_vec(al_tail(qv), al_fx_add(d, int64_t{1}), rem),
            mx2
          );
        }
      }
    } else if (al_is_pair(qv) && al_eq(al_head(qv), al_sym("__xa_map_lit"))) {
      return xa_be_wasm_q_need_loop(
        al_cons(al_cons(al_fx_add(d, int64_t{1}), al_tail(qv)), rem),
        mx1
      );
    } else if (al_is_pair(qv)) {
      const auto sp = xa_qpair_split(qv, nullptr);
      return xa_be_wasm_q_need_loop(
        al_cons(al_cons(d, al_tail(sp)), xa_be_wasm_q_need_list(al_head(sp), d, rem)),
        mx1
      );
    } else {
      return xa_be_wasm_q_need_loop(rem, mx1);
    }
  }
}

/// Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`.
[[nodiscard]] AlVal xa_be_wasm_q_need_slots(auto quos) {
  return xa_be_wasm_q_need_all(quos, int64_t{16});
}

/// Accumulate peak shadow-slot count across quote entries `quos` into `mx`.
// local
[[nodiscard]] AlVal xa_be_wasm_q_need_all(auto quos, auto mx) {
  if (al_is_null(quos)) {
    return mx;
  } else {
    return xa_be_wasm_q_need_all(
      al_tail(quos),
      xa_be_wasm_q_need_loop(al_list(al_cons(int64_t{0}, al_tail(al_head(quos)))), mx)
    );
  }
}

/// Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
/// `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_src_word(auto lbl, auto tag, auto st) {
  const auto hit = al_get(al_at_c<1>(st), lbl);
  if (al_is_null(hit)) {
    const auto idx = al_at_c<3>(st);
    if (idx >= int64_t{536870912}) {
      throw std::runtime_error(al_str("xa-be-wasm-qs: source table exceeds 29-bit index limit"));
    } else {
      const auto st1 = al_put(al_put(al_put(st, int64_t{1}, al_put(al_at_c<1>(st), lbl, idx)), int64_t{2}, al_cons(lbl, al_at_c<2>(st))), int64_t{3}, al_fx_add(idx, int64_t{1}));
      return al_cons((al_shl(idx, int64_t{3}) | tag), st1);
    }
  } else {
    return al_cons((al_shl(hit, int64_t{3}) | tag), st);
  }
}

/// Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_wide_word(auto x, auto st) {
  const auto hit = al_get(al_at_c<4>(st), x);
  if (!al_is_null(hit)) {
    return xa_be_wasm_qs_src_word(hit, int64_t{2}, st);
  } else {
    const auto wi = al_at_c<6>(st);
    const auto lbl = xa_obj_sym("xqw_", wi, al_at_c<0>(st));
    const auto st1 = al_put(al_put(al_put(st, int64_t{4}, al_put(al_at_c<4>(st), x, lbl)), int64_t{5}, al_cons(al_cons(lbl, (x * int64_t{8})), al_at_c<5>(st))), int64_t{6}, al_fx_add(wi, int64_t{1}));
    return xa_be_wasm_qs_src_word(lbl, int64_t{2}, st1);
  }
}

/// Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_f64_word(auto x, auto st) {
  const auto bits = xa_be_a64_f64_to_bits(x);
  const auto hit = al_get(al_at_c<7>(st), bits);
  if (!al_is_null(hit)) {
    return xa_be_wasm_qs_src_word(hit, int64_t{5}, st);
  } else {
    const auto fi = al_at_c<9>(st);
    const auto lbl = xa_obj_sym("xbw_qsf64_", fi, al_at_c<0>(st));
    const auto st1 = al_put(al_put(al_put(st, int64_t{7}, al_put(al_at_c<7>(st), bits, lbl)), int64_t{8}, al_cons(al_cons(lbl, bits), al_at_c<8>(st))), int64_t{9}, al_fx_add(fi, int64_t{1}));
    return xa_be_wasm_qs_src_word(lbl, int64_t{5}, st1);
  }
}

/// Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_enc_atom(auto x, auto st) {
  if (al_is_null(x)) {
    return al_cons(int64_t{7}, st);
  } else if (al_is_f64(x)) {
    return xa_be_wasm_qs_f64_word(x, st);
  } else if (al_is_int(x)) {
    if ((x >= int64_t{-268435456}) && (x <= int64_t{268435455})) {
      const auto w0 = al_fx_mul(x, int64_t{8});
      return al_cons(al_if((w0 < int64_t{0}), [&]() { return (w0 + int64_t{4294967296LL}); }, [&]() { return w0; }), st);
    } else if (al_truthy(xa_be_a64_fixnum_fits(x))) {
      return xa_be_wasm_qs_wide_word(x, st);
    } else {
      const auto pr = xa_cmod_intern_big(al_str(x), al_at_c<0>(st));
      return xa_be_wasm_qs_src_word(
        xa_obj_sym("xbig_", al_head(pr), al_tail(pr)),
        int64_t{2},
        al_put(st, int64_t{0}, al_tail(pr))
      );
    }
  } else if (al_is_str(x)) {
    if (al_len(x) == int64_t{0}) {
      return xa_be_wasm_qs_src_word("rt_val_empty_str", int64_t{2}, st);
    } else {
      const auto pr = xa_cmod_intern_str(x, al_at_c<0>(st));
      return xa_be_wasm_qs_src_word(
        xa_obj_sym("xstr_", al_head(pr), al_tail(pr)),
        int64_t{4},
        al_put(st, int64_t{0}, al_tail(pr))
      );
    }
  } else {
    const auto low = al_string_downcase(al_str(x));
    if (al_equal(low, "t")) {
      return xa_be_wasm_qs_src_word("rt_val_t", int64_t{2}, st);
    } else {
      const auto pr = xa_cmod_intern_sym(low, al_at_c<0>(st));
      return xa_be_wasm_qs_src_word(
        xa_obj_sym("xsym_", al_head(pr), al_tail(pr)),
        int64_t{2},
        al_put(st, int64_t{0}, al_tail(pr))
      );
    }
  }
}

/// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_push_cell(auto car_w, auto cdr_w, auto acc) {
  if (cdr_w < int64_t{268435456}) {
    return al_cons(al_bytes_u64((car_w | al_shl(cdr_w, int64_t{32}))), acc);
  } else {
    return al_cons(al_bytes_u32(cdr_w), al_cons(al_bytes_u32(car_w), acc));
  }
}

/// Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_intern_pair(auto car_w, auto cdr_w, auto st) {
  const auto fast_p = ((car_w < int64_t{1073741824}) && (cdr_w < int64_t{1073741824}));
  const auto k = al_if(al_truthy(fast_p), [&]() { return (al_shl(car_w, int64_t{30}) | cdr_w); }, [&]() { return ((car_w * int64_t{4294967296LL}) + cdr_w); });
  const auto slot = (al_truthy(fast_p) ? int64_t{10} : int64_t{11});
  const auto tbl = al_at(st, slot);
  const auto hit = al_get(tbl, k);
  if (!al_is_null(hit)) {
    return al_cons((al_shl(hit, int64_t{3}) | int64_t{1}), st);
  } else {
    const auto idx = al_at_c<13>(st);
    if (idx >= int64_t{536870912}) {
      throw std::runtime_error(al_str("xa-be-wasm-qs: static DAG exceeds 29-bit cell limit"));
    } else {
      const auto b1 = xa_be_wasm_qs_push_cell(car_w, cdr_w, al_at_c<12>(st));
      const auto st1 = al_put(al_put(al_put(st, slot, al_put(tbl, k, idx)), int64_t{12}, b1), int64_t{13}, al_fx_add(idx, int64_t{1}));
      return al_cons((al_shl(idx, int64_t{3}) | int64_t{1}), st1);
    }
  }
}

/// Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_hc_loop(auto stk, auto w_stk, auto st) {
  if (al_is_null(stk)) {
    return al_cons(al_shr(al_head(w_stk), int64_t{3}), st);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_head(top) == int64_t{0}) {
      const auto x = al_tail(top);
      if (al_is_pair(x)) {
        return xa_be_wasm_qs_hc_loop(
          al_cons(al_cons(int64_t{0}, al_head(x)), al_cons(al_cons(int64_t{0}, al_tail(x)), al_cons(al_cons(int64_t{1}, nullptr), rem))),
          w_stk,
          st
        );
      } else {
        const auto r = xa_be_wasm_qs_enc_atom(x, st);
        return xa_be_wasm_qs_hc_loop(rem, al_cons(al_head(r), w_stk), al_tail(r));
      }
    } else {
      const auto cdr_w = al_head(w_stk);
      const auto car_w = al_head(al_tail(w_stk));
      const auto r = xa_be_wasm_qs_intern_pair(car_w, cdr_w, st);
      return xa_be_wasm_qs_hc_loop(rem, al_cons(al_head(r), al_tail(al_tail(w_stk))), al_tail(r));
    }
  }
}

/// Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_images_loop(auto sq, auto roots_rev, auto st) {
  if (al_is_null(sq)) {
    return al_cons(al_reverse(roots_rev), st);
  } else {
    const auto ent = al_head(sq);
    const auto r = xa_be_wasm_qs_hc_loop(al_list(al_cons(int64_t{0}, al_tail(ent))), nullptr, st);
    return xa_be_wasm_qs_images_loop(
      al_tail(sq),
      al_cons(al_cons(al_head(ent), al_head(r)), roots_rev),
      al_tail(r)
    );
  }
}

/// Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_wide_items(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    const auto w = al_head(ws);
    return xa_be_wasm_qs_wide_items(
      al_tail(ws),
      al_cons(al_list(int64_t{48}, xa_qs_word_bytes(al_tail(w))), al_cons(al_list(int64_t{0}, al_head(w)), acc))
    );
  }
}

/// Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_f64_items(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    return xa_be_wasm_qs_f64_items(
      al_tail(fs),
      al_cons(al_list(int64_t{46}, al_tail(f)), al_cons(al_list(int64_t{46}, int64_t{4312}), al_cons(al_list(int64_t{0}, al_head(f)), al_cons(al_list(int64_t{50}), acc))))
    );
  }
}

/// Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_root_items(auto roots, auto mod, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto r = al_head(roots);
    return xa_be_wasm_qs_root_items(
      al_tail(roots),
      mod,
      al_cons(al_list(int64_t{47}, xa_obj_sym("xq_", al_head(r), mod)), al_cons(al_list(int64_t{46}, al_fx_add(al_fx_mul(al_tail(r), int64_t{24}), int64_t{1})), acc))
    );
  }
}

/// Build Wasm32 static-quote DAG plan for live quotes `lquos`.
/// Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
[[nodiscard]] AlVal xa_be_wasm_qs_build(auto lquos, auto mc) {
  const auto sq = xa_qs_static_quos(lquos, nullptr);
  if (al_is_null(sq)) {
    return al_list(lquos, nullptr, nullptr, int64_t{0}, int64_t{0}, mc);
  } else {
    const auto sqm = xa_be_wasm_qs_qid_map(sq, AlMap{});
    const auto equos = xa_qs_eager_quos(lquos, sqm, nullptr);
    const auto st0 = std::vector<AlVal>{
      al_get(mc, "cmod"),
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      AlMap{},
      nullptr,
      int64_t{0},
    };
    const auto res = xa_be_wasm_qs_images_loop(sq, nullptr, st0);
    const auto roots = al_head(res);
    const auto st = al_tail(res);
    const auto mod = al_at_c<0>(st);
    const auto ncells = al_at_c<13>(st);
    const auto nroots = xa_list_len(roots);
    const auto bss_bytes = (al_fx_add(al_fx_mul(ncells, int64_t{24}), int64_t{15}) & int64_t{-16});
    const auto packed = al_bytes_concat(al_reverse(al_at_c<12>(st)));
    const auto qbss = al_list(
      al_list(int64_t{49}, bss_bytes),
      al_list(int64_t{0}, "xa_qs_cells"),
      al_list(int64_t{51})
    );
    const auto qdata = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{50}));
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_qs_wide_items(al_reverse(al_at_c<5>(st)), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_qs_f64_items(al_reverse(al_at_c<8>(st)), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{50}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{0}, "xa_qs_src"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_qs_src_items(al_reverse(al_at_c<2>(st)), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{0}, "xa_qs_roots"), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_qs_root_items(roots, mod, _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, "xqp_all"), _x_th_8);
      return al_cons(al_list(int64_t{48}, packed), _x_th_9);
    }();
    return al_list(equos, qbss, qdata, ncells, nroots, al_put(mc, "cmod", mod));
  }
}

/// Build QID lookup map for static quote entries `sq`.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_qid_map(auto sq, auto m) {
  if (al_is_null(sq)) {
    return m;
  } else {
    return xa_be_wasm_qs_qid_map(al_tail(sq), al_put(m, al_head(al_head(sq)), true));
  }
}

/// Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
/// Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
// local
[[nodiscard]] AlVal xa_be_wasm_qs_unpack_field(auto src_off, auto dst_off, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(int64_t{6}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(int64_t{1}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, src_off, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_tee(int64_t{7}, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_i32_const(int64_t{7}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_op(int64_t{113}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_local_tee(int64_t{8}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_obj_wasm_op(int64_t{70}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_obj_wasm_if(int64_t{126}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_obj_wasm_local_get(int64_t{0}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_obj_wasm_local_get(int64_t{7}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_obj_wasm_i32_const(int64_t{3}, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_obj_wasm_op(int64_t{118}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_obj_wasm_i32_const(int64_t{24}, _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_obj_wasm_op(int64_t{108}, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_obj_wasm_op(int64_t{106}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_obj_wasm_op(int64_t{173}, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_obj_wasm_i64_const(int64_t{1}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_obj_wasm_op(int64_t{132}, _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_obj_wasm_else(_x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_obj_wasm_local_get(int64_t{8}, _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_obj_wasm_i32_const(int64_t{2}, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_obj_wasm_op(int64_t{70}, _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xa_obj_wasm_if(int64_t{126}, _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_obj_wasm_local_get(int64_t{3}, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_obj_wasm_local_get(int64_t{7}, _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_obj_wasm_i32_const(int64_t{-8}, _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_obj_wasm_op(int64_t{113}, _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xa_obj_wasm_op(int64_t{106}, _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, int64_t{0}, _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, int64_t{0}, _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_obj_wasm_else(_x_th_33);
  [[maybe_unused]] const auto _x_th_35 = xa_obj_wasm_local_get(int64_t{8}, _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xa_obj_wasm_i32_const(int64_t{4}, _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = xa_obj_wasm_op(int64_t{70}, _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = xa_obj_wasm_if(int64_t{126}, _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = xa_obj_wasm_local_get(int64_t{3}, _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = xa_obj_wasm_local_get(int64_t{7}, _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_obj_wasm_i32_const(int64_t{-8}, _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_obj_wasm_op(int64_t{113}, _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_obj_wasm_op(int64_t{106}, _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, int64_t{0}, _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_obj_wasm_op(int64_t{173}, _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_obj_wasm_i64_const(int64_t{2}, _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_obj_wasm_op(int64_t{132}, _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_obj_wasm_else(_x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_obj_wasm_local_get(int64_t{8}, _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_obj_wasm_i32_const(int64_t{5}, _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_obj_wasm_op(int64_t{70}, _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = xa_obj_wasm_if(int64_t{126}, _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_obj_wasm_local_get(int64_t{3}, _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_obj_wasm_local_get(int64_t{7}, _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = xa_obj_wasm_i32_const(int64_t{-8}, _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = xa_obj_wasm_op(int64_t{113}, _x_th_55);
  [[maybe_unused]] const auto _x_th_57 = xa_obj_wasm_op(int64_t{106}, _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, int64_t{0}, _x_th_57);
  [[maybe_unused]] const auto _x_th_59 = xa_obj_wasm_op(int64_t{173}, _x_th_58);
  [[maybe_unused]] const auto _x_th_60 = xa_obj_wasm_i64_const(int64_t{5}, _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = xa_obj_wasm_op(int64_t{132}, _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_obj_wasm_else(_x_th_61);
  [[maybe_unused]] const auto _x_th_63 = xa_obj_wasm_local_get(int64_t{7}, _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = xa_obj_wasm_op(int64_t{172}, _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = xa_obj_wasm_end(_x_th_64);
  [[maybe_unused]] const auto _x_th_66 = xa_obj_wasm_end(_x_th_65);
  [[maybe_unused]] const auto _x_th_67 = xa_obj_wasm_end(_x_th_66);
  [[maybe_unused]] const auto _x_th_68 = xa_obj_wasm_end(_x_th_67);
  return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, dst_off, _x_th_68);
}

/// Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs).
[[nodiscard]] AlVal xa_be_wasm_qs_unpack_body() {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_set(int64_t{6}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(int64_t{2}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_set(int64_t{9}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_block(int64_t{64}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_loop(int64_t{64}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_local_get(int64_t{9}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_op(int64_t{69}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_obj_wasm_br_if(int64_t{1}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_obj_wasm_local_get(int64_t{6}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_obj_wasm_i64_const(int64_t{6152}, _x_th_11);
    return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, _x_th_12);
  }();
  const auto a1 = xa_be_wasm_qs_unpack_field(
    int64_t{4},
    int64_t{16},
    xa_be_wasm_qs_unpack_field(int64_t{0}, int64_t{8}, a0)
  );
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(int64_t{8}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{106}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_set(int64_t{1}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_local_get(int64_t{6}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_i32_const(int64_t{24}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_op(int64_t{106}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_obj_wasm_local_set(int64_t{6}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_obj_wasm_local_get(int64_t{9}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_obj_wasm_op(int64_t{107}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_obj_wasm_local_set(int64_t{9}, _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_obj_wasm_br(int64_t{0}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_obj_wasm_end(_x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_obj_wasm_end(_x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_obj_wasm_local_get(int64_t{5}, _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_obj_wasm_local_set(int64_t{9}, _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_obj_wasm_block(int64_t{64}, _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_obj_wasm_loop(int64_t{64}, _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_obj_wasm_local_get(int64_t{9}, _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_obj_wasm_op(int64_t{69}, _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = xa_obj_wasm_br_if(int64_t{1}, _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_obj_wasm_local_get(int64_t{4}, _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, int64_t{8}, _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = xa_obj_wasm_local_get(int64_t{0}, _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = xa_obj_wasm_local_get(int64_t{4}, _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = xa_obj_wasm_mem(int64_t{40}, int64_t{2}, int64_t{0}, _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = xa_obj_wasm_op(int64_t{106}, _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = xa_obj_wasm_op(int64_t{173}, _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = xa_obj_wasm_local_get(int64_t{4}, _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = xa_obj_wasm_i32_const(int64_t{16}, _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = xa_obj_wasm_op(int64_t{106}, _x_th_33);
    [[maybe_unused]] const auto _x_th_35 = xa_obj_wasm_local_set(int64_t{4}, _x_th_34);
    [[maybe_unused]] const auto _x_th_36 = xa_obj_wasm_local_get(int64_t{9}, _x_th_35);
    [[maybe_unused]] const auto _x_th_37 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_36);
    [[maybe_unused]] const auto _x_th_38 = xa_obj_wasm_op(int64_t{107}, _x_th_37);
    [[maybe_unused]] const auto _x_th_39 = xa_obj_wasm_local_set(int64_t{9}, _x_th_38);
    [[maybe_unused]] const auto _x_th_40 = xa_obj_wasm_br(int64_t{0}, _x_th_39);
    [[maybe_unused]] const auto _x_th_41 = xa_obj_wasm_end(_x_th_40);
    return xa_obj_wasm_end(_x_th_41);
  }();
  return al_list(al_list(int64_t{127}, int64_t{127}, int64_t{127}, int64_t{127}), a2);
}

/// Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_str(auto s, auto st) {
  const auto hit = al_get(al_nth(int64_t{0}, st), s);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto pos = al_nth(int64_t{2}, st);
    const auto cs = xa_dw_cstr(s);
    const auto st1 = al_list(
      al_put(al_nth(int64_t{0}, st), s, pos),
      al_cons(cs, al_nth(int64_t{1}, st)),
      al_fx_add(pos, al_len(cs))
    );
    return al_cons(pos, st1);
  }
}

/// Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_user_set(auto i, auto end, auto remap, auto m) {
  if (i >= end) {
    return m;
  } else {
    const auto ni = al_get(remap, i);
    return xa_be_wasm_dw_user_set(
      al_fx_add(i, int64_t{1}),
      end,
      remap,
      al_if(al_is_null(ni), [&]() { return m; }, [&]() { return al_put(m, ni, true); })
    );
  }
}

/// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_fl(auto nm, auto lmap) {
  const auto k = xa_dw_line_key(nm);
  const auto h = al_get(lmap, nm);
  if (al_is_null(h)) {
    return al_get(lmap, k);
  } else {
    return h;
  }
}

/// Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_subs(auto spans, auto names, auto drows, auto user_set, auto lmap, auto idx, auto acc) {
  if (al_is_null(spans)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(spans);
    const auto low = al_head(sp);
    const auto sz = al_tail(sp);
    const auto nm = al_if(al_is_pair(names), [&]() { return al_head(names); }, [&]() { return nullptr; });
    const auto stmts = al_if(al_is_pair(drows), [&]() { return al_head(drows); }, [&]() { return nullptr; });
    const auto fl = al_if(((!(al_is_null(al_get(user_set, idx)))) && al_is_str(nm) && (sz > int64_t{0})), [&]() { return xa_be_wasm_dw_fl(nm, lmap); }, [&]() { return nullptr; });
    return xa_be_wasm_dw_subs(
      al_tail(spans),
      al_if(al_is_pair(names), [&]() { return al_tail(names); }, [&]() { return nullptr; }),
      al_if(al_is_pair(drows), [&]() { return al_tail(drows); }, [&]() { return nullptr; }),
      user_set,
      lmap,
      al_fx_add(idx, int64_t{1}),
      al_if(al_is_null(fl), [&]() { return acc; }, [&]() { return al_cons(al_list(nm, al_head(fl), al_tail(fl), low, sz, stmts), acc); })
    );
  }
}

/// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_bounds(auto subs, auto lo, auto hi) {
  if (al_is_null(subs)) {
    return al_cons(lo, hi);
  } else {
    const auto s = al_head(subs);
    const auto a = al_nth(int64_t{3}, s);
    const auto b = al_fx_add(a, al_nth(int64_t{4}, s));
    return xa_be_wasm_dw_bounds(
      al_tail(subs),
      al_if((a < lo), [&]() { return a; }, [&]() { return lo; }),
      al_if((b > hi), [&]() { return b; }, [&]() { return hi; })
    );
  }
}

/// Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs).
// local
[[nodiscard]] AlVal xa_be_wasm_dw_abbrev() {
  return xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{17}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{37}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{19}),
      xa_dw_u8(int64_t{5}),
      xa_dw_u8(int64_t{3}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{27}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{16}),
      xa_dw_u8(int64_t{23}),
      xa_dw_u8(int64_t{17}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{18}),
      xa_dw_u8(int64_t{6}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{2}),
      xa_dw_u8(int64_t{46}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{3}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{58}),
      xa_dw_u8(int64_t{6}),
      xa_dw_u8(int64_t{59}),
      xa_dw_u8(int64_t{6}),
      xa_dw_u8(int64_t{17}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{18}),
      xa_dw_u8(int64_t{6}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0})
    )
  );
}

/// Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_sub_dies(auto subs, auto st, auto acc) {
  if (al_is_null(subs)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto s = al_head(subs);
    const auto sr = xa_be_wasm_dw_str(al_nth(int64_t{0}, s), st);
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{2}),
        xa_dw_u32(al_head(sr)),
        xa_dw_u32(al_nth(int64_t{1}, s)),
        xa_dw_u32(al_nth(int64_t{2}, s)),
        xa_dw_u32(al_nth(int64_t{3}, s)),
        xa_dw_u32(al_nth(int64_t{4}, s))
      )
    );
    return xa_be_wasm_dw_sub_dies(al_tail(subs), al_tail(sr), al_cons(die, acc));
  }
}

/// Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_line_stmts(auto stmts, auto sz, auto cur_rel, auto cur_file, auto cur_line, auto acc) {
  if (al_is_null(stmts)) {
    return al_cons(cur_rel, acc);
  } else {
    const auto r = al_head(stmts);
    const auto ro = al_head(r);
    const auto src = al_tail(r);
    const auto f = xa_dws_src_file(src);
    const auto l = xa_dws_src_line(src);
    if ((ro <= cur_rel) ||
      (ro >= sz) ||
      (f <= int64_t{0}) ||
      (l <= int64_t{0}) ||
      ((f == cur_file) && (l == cur_line))) {
      return xa_be_wasm_dw_line_stmts(al_tail(stmts), sz, cur_rel, cur_file, cur_line, acc);
    } else {
      const auto a1 = al_if((f == cur_file), [&]() { return acc; }, [&]() { return al_cons(xa_dw_uleb(f), al_cons(xa_dw_u8(int64_t{4}), acc)); });
      const auto a2 = al_if((l == cur_line), [&]() { return a1; }, [&]() { return al_cons(xa_dw_sleb(al_fx_sub(l, cur_line)), al_cons(xa_dw_u8(int64_t{3}), a1)); });
      const auto a3 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_uleb(al_fx_sub(ro, cur_rel)), al_cons(xa_dw_u8(int64_t{2}), a2)));
      return xa_be_wasm_dw_line_stmts(al_tail(stmts), sz, ro, f, l, a3);
    }
  }
}

/// Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
[[nodiscard]] AlVal xa_be_wasm_dw_line_seqs(auto subs, auto acc) {
  if (al_is_null(subs)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto s = al_head(subs);
    const auto f = al_nth(int64_t{1}, s);
    const auto l = al_nth(int64_t{2}, s);
    const auto low = al_nth(int64_t{3}, s);
    const auto sz = al_nth(int64_t{4}, s);
    const auto stmts = al_nth(int64_t{5}, s);
    const auto a0 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_sleb(al_fx_sub(l, int64_t{1})), al_cons(xa_dw_u8(int64_t{3}), al_cons(xa_dw_uleb(f), al_cons(xa_dw_u8(int64_t{4}), al_cons(xa_dw_u32(low), al_cons(xa_dw_u8(int64_t{2}), al_cons(xa_dw_u8(int64_t{5}), al_cons(xa_dw_u8(int64_t{0}), acc)))))))));
    const auto sr = xa_be_wasm_dw_line_stmts(stmts, sz, int64_t{0}, f, l, a0);
    const auto a1 = al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_u8(int64_t{1}), al_cons(xa_dw_u8(int64_t{0}), al_cons(xa_dw_uleb(al_fx_sub(sz, al_head(sr))), al_cons(xa_dw_u8(int64_t{2}), al_tail(sr))))));
    return xa_be_wasm_dw_line_seqs(al_tail(subs), a1);
  }
}

/// Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`.
// local
[[nodiscard]] AlVal xa_be_wasm_dw_line(auto subs, auto usrcs) {
  const auto files = al_if(al_is_null(usrcs), [&]() { return al_list("<alien>"); }, [&]() { return usrcs; });
  const auto pro = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{251}),
      xa_dw_u8(int64_t{14}),
      xa_dw_u8(int64_t{13}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{0}),
      xa_dw_line_files(files, nullptr)
    )
  );
  const auto prog = xa_be_wasm_dw_line_seqs(subs, nullptr);
  const auto ulen = al_fx_add(al_fx_add(int64_t{6}, al_len(pro)), al_len(prog));
  return xa_dw_join(al_list(xa_dw_u32(ulen), xa_dw_u16(int64_t{4}), xa_dw_u32(al_len(pro)), pro, prog));
}

/// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
/// when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_be_wasm_dwarf_customs(auto funcs, auto all_names, auto dbg_rows, auto nimp, auto u_start, auto u_end, auto remap, auto dbg) {
  if (al_is_null(dbg)) {
    return nullptr;
  } else {
    const auto disp = xa_dw_display(dbg);
    const auto cdir = al_at_c<0>(disp);
    const auto usrcs = al_at_c<1>(disp);
    const auto scan = xa_dw_scan_sources(al_nth(int64_t{1}, dbg));
    const auto lmap = al_at_c<0>(scan);
    const auto spans = xa_obj_wasm_code_spans(funcs);
    const auto kept = xa_be_wasm_keep_names(all_names, int64_t{0}, remap, nullptr);
    const auto fnames = xa_be_wasm_drop_n(kept, nimp);
    const auto uset = xa_be_wasm_dw_user_set(u_start, u_end, remap, AlMap{});
    const auto subs = xa_be_wasm_dw_subs(spans, fnames, dbg_rows, uset, lmap, nimp, nullptr);
    const auto bnds = al_if(al_is_null(subs), [&]() { return al_cons(int64_t{0}, int64_t{0}); }, [&]() { return xa_be_wasm_dw_bounds(subs, al_nth(int64_t{3}, al_head(subs)), int64_t{0}); });
    const auto cu_lo = al_head(bnds);
    const auto cu_sz = al_fx_sub(al_tail(bnds), cu_lo);
    const auto st0 = al_list(al_put(AlMap{}, "", int64_t{0}), al_list(xa_dw_u8(int64_t{0})), int64_t{1});
    const auto p0 = xa_be_wasm_dw_str(xa_dw_producer(), st0);
    const auto p1 = xa_be_wasm_dw_str(
      al_if(al_is_pair(usrcs), [&]() { return al_head(usrcs); }, [&]() { return "<alien>"; }),
      al_tail(p0)
    );
    const auto p2 = xa_be_wasm_dw_str(cdir, al_tail(p1));
    const auto sd = xa_be_wasm_dw_sub_dies(subs, al_tail(p2), nullptr);
    const auto cu_die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{1}),
        xa_dw_u32(al_head(p0)),
        xa_dw_u16(xa_dw_lang()),
        xa_dw_u32(al_head(p1)),
        xa_dw_u32(al_head(p2)),
        xa_dw_u32(int64_t{0}),
        xa_dw_u32(cu_lo),
        xa_dw_u32(cu_sz)
      )
    );
    const auto body = xa_dw_join(al_cons(cu_die, xa_append_fast(al_head(sd), al_list(xa_dw_u8(int64_t{0})))));
    const auto info = xa_dw_join(
      al_list(
        xa_dw_u32(al_fx_add(int64_t{7}, al_len(body))),
        xa_dw_u16(int64_t{4}),
        xa_dw_u32(int64_t{0}),
        xa_dw_u8(int64_t{4}),
        body
      )
    );
    const auto abbrev = xa_be_wasm_dw_abbrev();
    const auto line = xa_be_wasm_dw_line(subs, usrcs);
    const auto dstr = xa_dw_join(al_reverse(al_nth(int64_t{1}, al_tail(sd))));
    return al_list(
      al_list(".debug_abbrev", abbrev),
      al_list(".debug_info", info),
      al_list(".debug_line", line),
      al_list(".debug_str", dstr)
    );
  }
}

/// AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses.
// local
[[nodiscard]] AlVal xa_be_wasm_p4_mchk_fixture() {
  return sexp(
    al_sym("air-module"),
    al_sym("wasmp4mchk"),
    sexp(
      al_sym("func"),
      al_sym("rmw_same"),
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        sexp(al_sym("effects"), al_sym("read"), al_sym("write"), al_sym("trap")),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("i"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(
            al_sym("l.loadx"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("p"),
            al_sym("i"),
            sexp(al_sym("i"), int64_t{8}),
            sexp(al_sym("i"), int64_t{16})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("y"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("x"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("l.storex"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("p"),
          al_sym("i"),
          sexp(al_sym("i"), int64_t{8}),
          sexp(al_sym("i"), int64_t{16}),
          al_sym("y")
        ),
        sexp(al_sym("ret"), al_sym("y"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("rmw_diff"),
      sexp(
        sexp(al_sym("p"), al_sym("ptr")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("j"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        sexp(al_sym("effects"), al_sym("read"), al_sym("write"), al_sym("trap")),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(
          sexp(al_sym("p"), al_sym("ptr")),
          sexp(al_sym("i"), al_sym("i64")),
          sexp(al_sym("j"), al_sym("i64"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(
            al_sym("l.loadx"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("p"),
            al_sym("i"),
            sexp(al_sym("i"), int64_t{8}),
            sexp(al_sym("i"), int64_t{16})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("y"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("x"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("l.storex"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("p"),
          al_sym("j"),
          sexp(al_sym("i"), int64_t{8}),
          sexp(al_sym("i"), int64_t{16}),
          al_sym("y")
        ),
        sexp(al_sym("ret"), al_sym("y"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("mix_idx"),
      sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        sexp(al_sym("effects"), al_sym("read"), al_sym("write"), al_sym("trap")),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("p"), al_sym("ptr")), sexp(al_sym("i"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("b"), al_sym("i8")),
          sexp(
            al_sym("l.loadx"),
            sexp(al_sym("type"), al_sym("i8")),
            al_sym("p"),
            al_sym("i"),
            sexp(al_sym("i"), int64_t{1}),
            sexp(al_sym("i"), int64_t{16})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(al_sym("l.zext"), sexp(al_sym("type"), al_sym("i64")), al_sym("b"))
        ),
        sexp(
          al_sym("l.storex"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("p"),
          al_sym("i"),
          sexp(al_sym("i"), int64_t{1}),
          sexp(al_sym("i"), int64_t{16}),
          al_sym("x")
        ),
        sexp(al_sym("ret"), al_sym("x"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("mix_fix"),
      sexp(sexp(al_sym("p"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("attrs"),
        sexp(al_sym("effects"), al_sym("read"), al_sym("write"), al_sym("trap")),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("p"), al_sym("ptr"))),
        sexp(
          al_sym("="),
          sexp(al_sym("b"), al_sym("i8")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i8")),
            al_sym("p"),
            sexp(al_sym("i"), int64_t{16})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("x"), al_sym("i64")),
          sexp(al_sym("l.zext"), sexp(al_sym("type"), al_sym("i64")), al_sym("b"))
        ),
        sexp(
          al_sym("l.store"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("p"),
          sexp(al_sym("i"), int64_t{16}),
          al_sym("x")
        ),
        sexp(al_sym("ret"), al_sym("x"))
      )
    )
  );
}

/// Count `mchk-skip` entries for AIR function `fn`.
// local
[[nodiscard]] AlVal xa_be_wasm_p4_skip_cnt(auto fn) {
  const auto mc = al_put(AlMap{}, "nogc", AlMap{});
  const auto fx = xa_be_wasm_mk_fx(fn, nullptr, nullptr, nullptr, mc);
  const auto sk = al_get(fx, "mchk-skip");
  if (al_is_null(sk)) {
    return int64_t{0};
  } else {
    return al_len(sk);
  }
}

/// Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist).
// local
[[nodiscard]] AlVal xa_be_wasm_p6_peep_dedup_selftest() {
  const auto p1 = xa_be_wasm_peep_opt(
    sexp(
      int64_t{32},
      int64_t{69},
      int64_t{65},
      int64_t{0},
      int64_t{114},
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{70}
  );
  const auto p2 = xa_be_wasm_peep_opt(
    sexp(
      int64_t{65},
      int64_t{69},
      int64_t{65},
      int64_t{0},
      int64_t{26},
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{1}
  );
  const auto p3 = xa_be_wasm_peep_opt(
    sexp(
      int64_t{32},
      int64_t{0},
      int64_t{40},
      int64_t{2},
      int64_t{80},
      int64_t{65},
      int64_t{0},
      int64_t{106},
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{1}
  );
  const auto p4 = xa_be_wasm_peep_opt(
    al_list(
      int64_t{32},
      int64_t{0},
      int64_t{32},
      int64_t{1},
      int64_t{72},
      al_list(al_sym("tbr")),
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{2}
  );
  const auto p5 = xa_be_wasm_peep_opt(
    sexp(
      int64_t{32},
      int64_t{0},
      int64_t{65},
      int64_t{0},
      int64_t{70},
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{1}
  );
  const auto p6 = xa_be_wasm_peep_opt(
    al_list(
      int64_t{32},
      int64_t{0},
      int64_t{65},
      int64_t{0},
      int64_t{70},
      al_list(al_sym("dbg"), int64_t{42}),
      int64_t{69},
      int64_t{69},
      int64_t{11}
    ),
    int64_t{1}
  );
  const auto dd = xa_be_wasm_dedup_loop(
    sexp(
      sexp(int64_t{50}),
      sexp(int64_t{0}, "rt_d_aead_hw_flags"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "rt_d_sha512_hw_flags"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "rt_d_sslot_hdr"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "rt_d_sym_t_obj"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xbw_dr_0"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xbw_dr_1"),
      sexp(int64_t{46}, int64_t{0}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xstr_1"),
      sexp(int64_t{46}, int64_t{42}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xstr_2"),
      sexp(int64_t{46}, int64_t{42}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xbw_df64_0"),
      sexp(int64_t{46}, int64_t{123}),
      sexp(int64_t{50}),
      sexp(int64_t{0}, "xbw_df64_1"),
      sexp(int64_t{46}, int64_t{123})
    ),
    int64_t{0},
    AlMap{},
    AlMap{},
    nullptr
  );
  const auto al = al_tail(dd);
  if (!(al_equal(p1, sexp(int64_t{32}, int64_t{69}, int64_t{69}, int64_t{69}, int64_t{11})))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 local.get 69 failed: ", al_format_sexp(p1))));
  } else if (!(al_equal(p2, sexp(int64_t{65}, int64_t{69}, int64_t{69}, int64_t{69}, int64_t{11})))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 i32.const -59 failed: ", al_format_sexp(p2))));
  } else if (!(al_equal(p3, sexp(
    int64_t{32},
    int64_t{0},
    int64_t{40},
    int64_t{2},
    int64_t{80},
    int64_t{69},
    int64_t{69},
    int64_t{11}
  )))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 i32.load off=80 failed: ", al_format_sexp(p3))));
  } else if (!(al_equal(p4, al_list(
    int64_t{32},
    int64_t{0},
    int64_t{32},
    int64_t{1},
    int64_t{72},
    al_list(al_sym("tbr")),
    int64_t{69},
    int64_t{69},
    int64_t{11}
  )))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 tbr failed: ", al_format_sexp(p4))));
  } else if (!(al_equal(p5, sexp(int64_t{32}, int64_t{0}, int64_t{69}, int64_t{11})))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 genuine i32.eq fold failed: ", al_format_sexp(p5))));
  } else if (!(al_equal(p6, al_list(
    int64_t{32},
    int64_t{0},
    int64_t{69},
    al_list(al_sym("dbg"), int64_t{42}),
    int64_t{11}
  )))) {
    throw std::runtime_error(al_str(al_cat("p6 peep M1 dbg fold failed: ", al_format_sexp(p6))));
  } else if ((!(al_is_null(al_get(al, "rt_d_sha512_hw_flags")))) ||
    (!(al_is_null(al_get(al, "rt_d_sslot_hdr")))) ||
    (!(al_is_null(al_get(al, "rt_d_sym_t_obj")))) ||
    (!(al_is_null(al_get(al, "xbw_dr_1"))))) {
    throw std::runtime_error(al_str(al_cat("p6 dedup M2 collapsed mutable data: ", al_format_sexp(al))));
  } else if (!(al_equal(al_get(al, "xstr_2"), "xstr_1") &&
    al_equal(al_get(al, "xbw_df64_1"), "xbw_df64_0"))) {
    throw std::runtime_error(al_str(al_cat("p6 dedup M2 missed immutable dedup: ", al_format_sexp(al))));
  } else if (!al_truthy(xa_be_wasm_wave2_selftest())) {
    throw std::runtime_error(al_str("wasm wave2 selftest failed"));
  } else {
    return true;
  }
}

/// CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
/// compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
// effects: (!io !try)
[[nodiscard]] AlVal xa_be_wasm_p4_selftest_cli() {
  const auto parsed = xa_air_parse_mod(xa_be_wasm_p4_mchk_fixture());
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(parsed))) {
      throw std::runtime_error(al_str(al_tail(parsed)));
    } else {
      return al_tail(parsed);
    }
  }();
  const auto chk = xa_air_verify_mod_opts(m, true);
  const auto fs = [&]() -> AlVal {
    if (al_truthy(al_head(chk))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, chk), "")));
    }
  }();
  const auto c_same = xa_be_wasm_p4_skip_cnt(al_nth(int64_t{0}, fs));
  const auto c_diff = xa_be_wasm_p4_skip_cnt(al_nth(int64_t{1}, fs));
  const auto c_mixi = xa_be_wasm_p4_skip_cnt(al_nth(int64_t{2}, fs));
  const auto c_mixf = xa_be_wasm_p4_skip_cnt(al_nth(int64_t{3}, fs));
  const auto mc_cmp = al_put(AlMap{}, "wo", al_put(AlMap{}, "compact", true));
  const auto mc_def = al_put(AlMap{}, "wo", AlMap{});
  [[maybe_unused]] const auto _1 = [&]() -> AlVal {
    if ((c_same == int64_t{1}) &&
      (c_diff == int64_t{0}) &&
      (c_mixi == int64_t{0}) &&
      (c_mixf == int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("p4 mchk-skip mismatch: ", al_format_sexp(al_list(c_same, c_diff, c_mixi, c_mixf)))));
    }
  }();
  [[maybe_unused]] const auto _2 = xa_be_wasm_q_check_cap(int64_t{16}, mc_cmp);
  [[maybe_unused]] const auto _3 = xa_be_wasm_q_check_cap(int64_t{20000}, mc_def);
  [[maybe_unused]] const auto _4 = xa_be_wasm_p6_peep_dedup_selftest();
  const auto r_cmp = al_try([=]() -> AlVal {
    return xa_be_wasm_q_check_cap(int64_t{20000}, mc_cmp);
  });
  const auto r_def = al_try([=]() -> AlVal {
    return xa_be_wasm_q_check_cap(int64_t{150000}, mc_def);
  });
  if (al_eq(al_at_c<0>(r_cmp), al_sym("err")) && al_eq(al_at_c<0>(r_def), al_sym("err"))) {
    (void)(al_print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test"));
    return int64_t{0};
  } else {
    throw std::runtime_error(al_str(al_cat("p4 shadow-cap guard did not fail closed: ", al_format_sexp(al_list(r_cmp, r_def)))));
  }
}

/// Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_env_find(auto buf, auto pos, auto n, auto key, auto klen) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto z = al_string_find(buf, al_bytes_byte(int64_t{0}), pos);
    const auto end = al_if((z < int64_t{0}), [&]() { return n; }, [&]() { return z; });
    if ((al_fx_sub(end, pos) >= klen) && al_string_eq_at(buf, pos, key)) {
      return al_sub(buf, al_fx_add(pos, klen), end);
    } else {
      return xa_be_wasm_env_find(buf, al_fx_add(end, int64_t{1}), n, key, klen);
    }
  }
}

/// Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65.
// local
[[nodiscard]] AlVal xa_be_wasm_parse_u64_pos(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    if (n == int64_t{0}) {
      return int64_t{-1};
    } else {
      return acc;
    }
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto nxt = al_if((acc > int64_t{64}), [&]() { return int64_t{65}; }, [&]() { return al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48})); });
      return xa_be_wasm_parse_u64_pos(s, al_fx_add(i, int64_t{1}), n, nxt);
    } else {
      return int64_t{-1};
    }
  }
}

/// Strip trailing ASCII whitespace/CR/LF bytes from string `s`.
// local
[[nodiscard]] AlVal xa_be_wasm_trim_ws(auto s) {
  const auto n = al_len(s);
  if ((n > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(s, al_fx_sub(n, int64_t{1}));
      return ((c == int64_t{10}) || (c == int64_t{13}) || (c == int64_t{32}) || (c == int64_t{9}));
    }())) {
    return xa_be_wasm_trim_ws(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure).
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_be_wasm_detect_darwin_cpus() {
  const auto ci = al_try([=]() -> AlVal {
    return al_read_file("/proc/cpuinfo");
  });
  if (al_eq(al_at_c<0>(ci), al_sym("ok")) && al_is_str(al_at_c<1>(ci))) {
    return int64_t{0};
  } else {
    const auto sr = al_try([=]() -> AlVal {
      return al_sys_exec(al_list("/usr/sbin/sysctl", "-n", "hw.ncpu"), "");
    });
    if (!(al_eq(al_at_c<0>(sr), al_sym("ok")) && (al_at_c<0>(al_at_c<1>(sr)) == int64_t{0}))) {
      return int64_t{0};
    } else {
      const auto s = xa_be_wasm_trim_ws(al_at_c<1>(al_at_c<1>(sr)));
      const auto n = xa_be_wasm_parse_u64_pos(s, int64_t{0}, al_len(s), int64_t{0});
      if (n < int64_t{1}) {
        return int64_t{0};
      } else if (n > int64_t{16}) {
        return int64_t{16};
      } else {
        return n;
      }
    }
  }
}

/// Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_be_wasm_read_par_workers() {
  const auto pr = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/environ");
  });
  const auto v = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(pr), al_sym("ok")) && al_is_str(al_at_c<1>(pr))) {
      return xa_be_wasm_env_find(
        al_at_c<1>(pr),
        int64_t{0},
        al_len(al_at_c<1>(pr)),
        "ALIEN_PAR_WORKERS=",
        int64_t{18}
      );
    } else {
      const auto sr = al_try([=]() -> AlVal {
        return al_sys_exec(al_list("/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""), "");
      });
      if (al_eq(al_at_c<0>(sr), al_sym("ok")) && (al_at_c<0>(al_at_c<1>(sr)) == int64_t{0})) {
        return al_at_c<1>(al_at_c<1>(sr));
      } else {
        return nullptr;
      }
    }
  }();
  const auto n = al_if((al_is_null(v) || (al_len(v) == int64_t{0})), [&]() { return int64_t{0}; }, [&]() { return xa_be_wasm_parse_u64_pos(v, int64_t{0}, al_len(v), int64_t{0}); });
  if (n > int64_t{64}) {
    return int64_t{64};
  } else if (n >= int64_t{1}) {
    return n;
  } else {
    return xa_be_wasm_detect_darwin_cpus();
  }
}

/// Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_choose_workers(auto n, auto mc) {
  const auto w = al_get(mc, "par-workers");
  if (al_is_int(w) && (w == int64_t{1})) {
    return int64_t{1};
  } else if (al_is_int(w) && (w >= int64_t{2})) {
    if (w < n) {
      return w;
    } else {
      return n;
    }
  } else {
    return xa_air_choose_nchunks(n, nullptr);
  }
}

/// Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables.
// local
[[nodiscard]] AlVal xa_be_wasm_preintern_op(auto op, auto boxed, auto dm, auto rt_p, auto mc) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-i")) && al_truthy(boxed) && (!al_truthy(xa_be_a64_fixnum_fits(a1)))) {
    return al_tail(xa_be_wasm_int_val(a1, mc, nullptr));
  } else if (al_eq(tag, al_sym("imm-f")) && al_truthy(boxed)) {
    return al_tail(xa_be_wasm_static_f64_box(xa_be_wasm_fbits(a1), mc, nullptr));
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    return al_tail(xa_be_wasm_sym_const(al_str(a1), mc, nullptr));
  } else if (al_eq(tag, al_sym("imm-str"))) {
    return al_tail(xa_be_wasm_str_const(a1, mc, nullptr));
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto entry = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, a1); });
    if (al_is_null(entry)) {
      return mc;
    } else {
      const auto k = al_nth(int64_t{0}, entry);
      if (al_equal(k, "u8-vec") || al_equal(k, "i32-vec") || al_equal(k, "i64-vec")) {
        return mc;
      } else {
        return al_tail(xa_be_wasm_data_const(
          a1,
          boxed,
          al_put(al_put(AlMap{}, "dm", dm), "rt-p", rt_p),
          mc,
          nullptr
        ));
      }
    }
  } else {
    return mc;
  }
}

/// Pre-intern a list of AIR operands into `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_preintern_ops(auto ops, auto boxed, auto dm, auto rt_p, auto mc) {
  if (al_is_null(ops)) {
    return mc;
  } else {
    return xa_be_wasm_preintern_ops(
      al_tail(ops),
      boxed,
      dm,
      rt_p,
      xa_be_wasm_preintern_op(al_head(ops), boxed, dm, rt_p, mc)
    );
  }
}

/// Pre-intern constant operands of block instructions `i..n-1` into `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_preintern_insts(auto insts, auto i, auto n, auto dm, auto rt_p, auto mc) {
  if (i >= n) {
    return mc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto boxed = (al_equal(op, "h.const") || al_equal(op, "h.box"));
    return xa_be_wasm_preintern_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dm,
      rt_p,
      xa_be_wasm_preintern_ops(xa_air_inst_args(ins), boxed, dm, rt_p, mc)
    );
  }
}

/// Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_preintern_blks(auto blks, auto bi, auto nb, auto dm, auto rt_p, auto mc) {
  if (bi >= nb) {
    return mc;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto mc1 = xa_be_wasm_preintern_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), dm, rt_p, mc);
    const auto tm = xa_air_blk_term(b);
    const auto mc2 = al_if(al_is_null(tm), [&]() { return mc1; }, [&]() { return xa_be_wasm_preintern_ops(xa_air_term_args(tm), nullptr, dm, rt_p, mc1); });
    return xa_be_wasm_preintern_blks(blks, al_fx_add(bi, int64_t{1}), nb, dm, rt_p, mc2);
  }
}

/// Deterministically pre-intern constant operands across `fns` in module order before parallel lowering.
// local
[[nodiscard]] AlVal xa_be_wasm_preintern_fns(auto fns, auto dm, auto rt_p, auto mc) {
  if (al_is_null(fns)) {
    return mc;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_be_wasm_preintern_fns(
      al_tail(fns),
      dm,
      rt_p,
      xa_be_wasm_preintern_blks(blks, int64_t{0}, xa_air_v_nblks(blks), dm, rt_p, mc)
    );
  }
}

/// Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_par_compile_loop(auto items, auto dm, auto flm, auto rt_p, auto mc, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto r = xa_be_wasm_compile_fn(al_tail(it), dm, flm, rt_p, mc);
    return xa_be_wasm_par_compile_loop(
      al_tail(items),
      dm,
      flm,
      rt_p,
      mc,
      al_cons(al_cons(al_head(it), al_if(al_eq(al_tail(r), mc), [&]() { return al_head(r); }, [&]() { return nullptr; })), acc)
    );
  }
}

/// `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records.
[[nodiscard]] AlVal xa_be_wasm_par_compile_chunk(auto task) {
  const auto sh = al_tail(task);
  return xa_be_wasm_par_compile_loop(
    al_head(task),
    al_nth(int64_t{0}, sh),
    al_nth(int64_t{1}, sh),
    al_nth(int64_t{2}, sh),
    al_nth(int64_t{3}, sh),
    nullptr
  );
}

/// Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector.
// local
[[nodiscard]] AlVal xa_be_wasm_par_collect_runs(auto res_vec, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ps = al_vec_ref(res_vec, i);
    return xa_be_wasm_par_collect_runs(
      res_vec,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(ps), [&]() { return acc; }, [&]() { return al_cons(ps, acc); })
    );
  }
}

/// Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially.
// local
[[nodiscard]] AlVal xa_be_wasm_par_merge_compile(auto pairs, auto fns_vec, auto dm, auto flm, auto rt_p, auto mc, auto acc) {
  if (al_is_null(pairs)) {
    return al_cons(acc, mc);
  } else {
    const auto p = al_head(pairs);
    const auto rec = al_tail(p);
    if (!al_is_null(rec)) {
      return xa_be_wasm_par_merge_compile(
        al_tail(pairs),
        fns_vec,
        dm,
        flm,
        rt_p,
        mc,
        al_cons(rec, acc)
      );
    } else {
      const auto r = xa_be_wasm_compile_fn(al_vec_ref(fns_vec, al_head(p)), dm, flm, rt_p, mc);
      return xa_be_wasm_par_merge_compile(
        al_tail(pairs),
        fns_vec,
        dm,
        flm,
        rt_p,
        al_tail(r),
        al_cons(al_head(r), acc)
      );
    }
  }
}

/// Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough.
[[nodiscard]] AlVal xa_be_wasm_compile_fns_par(auto fns, auto dm, auto flm, auto rt_p, auto mc) {
  if (al_is_null(fns)) {
    return al_cons(nullptr, mc);
  } else {
    const auto tg = xa_air_opt_par_tag_all(fns, int64_t{0}, nullptr, int64_t{0});
    const auto n = al_nth(int64_t{1}, tg);
    const auto tw = al_nth(int64_t{2}, tg);
    if ((n < int64_t{16}) || (tw < int64_t{160})) {
      return xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc, nullptr);
    } else {
      const auto mc1 = xa_be_wasm_preintern_fns(fns, dm, rt_p, mc);
      const auto nw = xa_be_wasm_choose_workers(n, mc1);
      if (nw <= int64_t{1}) {
        return xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc1, nullptr);
      } else {
        const auto buckets = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), nw);
        const auto tasks = xa_air_opt_par_mk_tasks(buckets, al_list(dm, flm, rt_p, mc1), nullptr);
        const auto res_vec = al_pmap(xa_be_wasm_par_compile_chunk, tasks);
        const auto merged = xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, int64_t{0}, al_len(res_vec), nullptr));
        return xa_be_wasm_par_merge_compile(
          merged,
          xa_air_list_to_vec(fns),
          dm,
          flm,
          rt_p,
          mc1,
          nullptr
        );
      }
    }
  }
}

/// True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_pure_push_p(auto op) {
  return ((op == int64_t{32}) || (op == int64_t{35}) || ((op >= int64_t{65}) && (op <= int64_t{68})));
}

/// Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_i32z(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (!(al_is_pair(r) && (!al_is_pair(al_head(r))))) {
    return nullptr;
  } else {
    const auto op2 = al_head(r);
    if (op2 == int64_t{70}) {
      return al_list(al_tail(r), al_sym("eqz"), al_cons(int64_t{69}, al_tail(sk)));
    } else if ((op2 == int64_t{106}) ||
      (op2 == int64_t{107}) ||
      (op2 == int64_t{114}) ||
      (op2 == int64_t{115}) ||
      (op2 == int64_t{116}) ||
      (op2 == int64_t{117}) ||
      (op2 == int64_t{118}) ||
      (op2 == int64_t{26})) {
      return al_list(al_tail(r), nullptr, al_tail(sk));
    } else if (op2 == int64_t{71}) {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r), al_tail(sk));
      const auto r2 = al_head(sk2);
      if (al_is_pair(r2) &&
        (!al_is_pair(al_head(r2))) &&
        ((al_head(r2) == int64_t{13}) || (al_head(r2) == int64_t{4}))) {
        return al_list(r2, nullptr, al_tail(sk2));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_i64z(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (!(al_is_pair(r) && (!al_is_pair(al_head(r))))) {
    return nullptr;
  } else {
    const auto op2 = al_head(r);
    if (op2 == int64_t{81}) {
      return al_list(al_tail(r), al_sym("bool"), al_cons(int64_t{80}, al_tail(sk)));
    } else if ((op2 == int64_t{124}) ||
      (op2 == int64_t{125}) ||
      (op2 == int64_t{132}) ||
      (op2 == int64_t{133}) ||
      (op2 == int64_t{134}) ||
      (op2 == int64_t{135}) ||
      (op2 == int64_t{136}) ||
      (op2 == int64_t{26})) {
      return al_list(al_tail(r), nullptr, al_tail(sk));
    } else if (op2 == int64_t{82}) {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r), al_tail(sk));
      const auto r2 = al_head(sk2);
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{69})) {
        return al_list(al_tail(r2), al_sym("bool"), al_cons(int64_t{80}, al_tail(sk2)));
      } else if (al_is_pair(r2) &&
        (!al_is_pair(al_head(r2))) &&
        (al_head(r2) == int64_t{4}) &&
        al_is_pair(al_tail(r2)) &&
        (!al_is_pair(al_head(al_tail(r2))))) {
        const auto sp = xa_be_wasm_peep_split_if(al_tail(al_tail(r2)), int64_t{0}, nullptr, nullptr, nullptr);
        if (al_is_null(sp)) {
          return al_list(
            al_tail(r),
            al_sym("i64ne0"),
            al_cons(int64_t{82}, al_cons(int64_t{0}, al_cons(int64_t{66}, al_tail(sk))))
          );
        } else {
          const auto reord = xa_append_fast(
            al_nth(int64_t{1}, sp),
            al_cons(int64_t{5}, xa_append_fast(al_nth(int64_t{0}, sp), al_cons(int64_t{11}, al_nth(int64_t{2}, sp))))
          );
          return al_list(
            al_cons(int64_t{4}, al_cons(al_head(al_tail(r2)), reord)),
            al_sym("bool"),
            al_cons(int64_t{80}, al_tail(sk2))
          );
        }
      } else {
        return al_list(
          al_tail(r),
          al_sym("i64ne0"),
          al_cons(int64_t{82}, al_cons(int64_t{0}, al_cons(int64_t{66}, al_tail(sk))))
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_eqz_bool(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{69})) {
    return al_list(al_tail(r), al_sym("bool"), al_tail(sk));
  } else {
    return nullptr;
  }
}

/// Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_eqz2(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (!(al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{69}))) {
    return nullptr;
  } else {
    const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r), al_tail(sk));
    const auto r2 = al_head(sk2);
    if (al_is_pair(r2) &&
      (!al_is_pair(al_head(r2))) &&
      ((al_head(r2) == int64_t{13}) || (al_head(r2) == int64_t{4}))) {
      return al_list(r2, nullptr, al_tail(sk2));
    } else {
      return nullptr;
    }
  }
}

/// Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_split_if(auto xs, auto d, auto has_else, auto a_rev, auto cur) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_peep_split_if(al_tail(xs), d, has_else, a_rev, al_cons(al_head(xs), cur));
  } else {
    const auto op = al_head(xs);
    if ((d == int64_t{0}) && (op == int64_t{5})) {
      if (al_truthy(has_else)) {
        return nullptr;
      } else {
        return xa_be_wasm_peep_split_if(al_tail(xs), int64_t{0}, true, cur, nullptr);
      }
    } else if ((d == int64_t{0}) && (op == int64_t{11})) {
      if (al_truthy(has_else)) {
        return al_list(al_reverse(a_rev), al_reverse(cur), al_tail(xs));
      } else {
        return nullptr;
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_cons(op, cur));
      const auto d2 = [&]() -> AlVal {
        if ((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{4}) || (op == int64_t{6})) {
          return al_fx_add(d, int64_t{1});
        } else if ((op == int64_t{11}) || (op == int64_t{24})) {
          return al_fx_sub(d, int64_t{1});
        } else {
          return d;
        }
      }();
      return xa_be_wasm_peep_split_if(al_head(cp), d2, has_else, a_rev, al_tail(cp));
    }
  }
}

/// Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_eqz_if(auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (!(al_is_pair(r) &&
    (!al_is_pair(al_head(r))) &&
    (al_head(r) == int64_t{4}) &&
    al_is_pair(al_tail(r)) &&
    (!al_is_pair(al_head(al_tail(r)))))) {
    return nullptr;
  } else {
    const auto sp = xa_be_wasm_peep_split_if(al_tail(al_tail(r)), int64_t{0}, nullptr, nullptr, nullptr);
    if (al_is_null(sp)) {
      return nullptr;
    } else {
      const auto reord = xa_append_fast(
        al_nth(int64_t{1}, sp),
        al_cons(int64_t{5}, xa_append_fast(al_nth(int64_t{0}, sp), al_cons(int64_t{11}, al_nth(int64_t{2}, sp))))
      );
      return al_list(al_cons(int64_t{4}, al_cons(al_head(al_tail(r)), reord)), nullptr, al_tail(sk));
    }
  }
}

/// True when `prev-op` proves top-of-stack is already a `0`/`1` boolean.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_bool_p(auto prev_op) {
  return (al_eq(prev_op, al_sym("bool")) ||
    al_eq(prev_op, al_sym("eqz")) ||
    al_eq(prev_op, al_sym("i64ne0")) ||
    (al_is_pair(prev_op) && al_eq(al_head(prev_op), al_sym("inv"))));
}

/// Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_next_prev(auto op) {
  if (op == int64_t{69}) {
    return al_sym("eqz");
  } else if (xa_obj_wasm_pp_inv_cmp(op) >= int64_t{0}) {
    return al_cons(al_sym("inv"), op);
  } else if ((op >= int64_t{69}) && (op <= int64_t{102})) {
    return al_sym("bool");
  } else if (al_truthy(xa_obj_wasm_pp_noreturn_p(op))) {
    return al_sym("noret");
  } else {
    return nullptr;
  }
}

/// Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_bytes(auto xs, auto prev_op, auto cstk, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_peep_bytes(
      al_tail(xs),
      al_if(al_eq(al_head(al_head(xs)), al_sym("dbg")), [&]() { return prev_op; }, [&]() { return nullptr; }),
      cstk,
      al_cons(al_head(xs), acc)
    );
  } else if (al_head(xs) == int64_t{1}) {
    return xa_be_wasm_peep_bytes(al_tail(xs), prev_op, cstk, acc);
  } else if ((al_head(xs) == int64_t{0}) && al_eq(prev_op, al_sym("noret"))) {
    return xa_be_wasm_peep_bytes(al_tail(xs), al_sym("noret"), cstk, acc);
  } else {
    const auto op = al_head(xs);
    const auto rest = al_tail(xs);
    const auto m = [&]() -> AlVal {
      if ((op == int64_t{65}) &&
        al_is_pair(rest) &&
        (!al_is_pair(al_head(rest))) &&
        (al_head(rest) == int64_t{0})) {
        return xa_be_wasm_peep_i32z(al_tail(rest), acc);
      } else if ((op == int64_t{65}) &&
        al_is_pair(rest) &&
        (!al_is_pair(al_head(rest))) &&
        (((al_head(rest) == int64_t{1}) && al_truthy(xa_be_wasm_peep_bool_p(prev_op))) ||
          (al_head(rest) == int64_t{127}))) {
        return xa_be_wasm_peep_and_id(
          int64_t{113},
          al_if((al_head(rest) == int64_t{1}), [&]() { return prev_op; }, [&]() { return nullptr; }),
          al_tail(rest),
          acc
        );
      } else if ((op == int64_t{66}) &&
        al_is_pair(rest) &&
        (!al_is_pair(al_head(rest))) &&
        (al_head(rest) == int64_t{0})) {
        const auto m0 = xa_be_wasm_peep_i64z(al_tail(rest), acc);
        if (!al_is_null(m0)) {
          return m0;
        } else {
          return xa_be_wasm_peep_i64_const(rest, acc);
        }
      } else if ((op == int64_t{66}) &&
        al_is_pair(rest) &&
        (!al_is_pair(al_head(rest))) &&
        (al_head(rest) == int64_t{127})) {
        const auto m0 = xa_be_wasm_peep_and_id(int64_t{131}, nullptr, al_tail(rest), acc);
        if (!al_is_null(m0)) {
          return m0;
        } else {
          return xa_be_wasm_peep_i64_const(rest, acc);
        }
      } else if (op == int64_t{66}) {
        const auto m0 = xa_be_wasm_peep_i64and_ne0(rest, acc);
        if (!al_is_null(m0)) {
          return al_list(al_head(m0), nullptr, al_tail(m0));
        } else {
          return xa_be_wasm_peep_i64_const(rest, acc);
        }
      } else if (op == int64_t{167}) {
        return xa_be_wasm_peep_wrap_ext(rest, acc);
      } else if ((op == int64_t{172}) || (op == int64_t{173})) {
        const auto m0 = xa_be_wasm_peep_ext_z(rest, acc);
        if (!al_is_null(m0)) {
          return al_list(al_head(m0), al_head(al_tail(m0)), al_tail(al_tail(m0)));
        } else {
          const auto m1 = xa_be_wasm_peep_ext_dup(op, rest, acc);
          if (!al_is_null(m1)) {
            return m1;
          } else {
            return xa_be_wasm_peep_narrow_unscale(rest, al_cons(op, acc));
          }
        }
      } else if ((op >= int64_t{48}) && (op <= int64_t{53})) {
        return xa_be_wasm_peep_narrow_load(op, rest, acc);
      } else if ((op >= int64_t{194}) && (op <= int64_t{196})) {
        return xa_be_wasm_peep_ext_dup(op, rest, acc);
      } else if ((op == int64_t{91}) || (op == int64_t{92}) || (op == int64_t{97}) || (op == int64_t{98})) {
        return xa_be_wasm_peep_feq_eqz(op, rest, acc);
      } else if (op == int64_t{4}) {
        return xa_be_wasm_peep_if_br(rest, prev_op, acc);
      } else if (op == int64_t{13}) {
        const auto m0 = xa_be_wasm_peep_brif0_br(rest, cstk, prev_op, acc);
        if (al_is_null(m0)) {
          return nullptr;
        } else {
          return al_list(al_head(m0), nullptr, al_tail(m0));
        }
      } else if (op == int64_t{69}) {
        const auto m0 = al_if(al_truthy(xa_be_wasm_peep_bool_p(prev_op)), [&]() { return xa_be_wasm_peep_eqz_bool(rest, acc); }, [&]() { return nullptr; });
        if (!al_is_null(m0)) {
          return m0;
        } else {
          const auto m1 = xa_be_wasm_peep_eqz2(rest, acc);
          if (!al_is_null(m1)) {
            return m1;
          } else {
            return xa_be_wasm_peep_eqz_if(rest, acc);
          }
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(m)) {
      return xa_be_wasm_peep_bytes(
        al_nth(int64_t{0}, m),
        al_nth(int64_t{1}, m),
        cstk,
        al_nth(int64_t{2}, m)
      );
    } else if (al_truthy(xa_be_wasm_peep_pure_push_p(op))) {
      const auto after = al_head(xa_obj_wasm_pp_copy_imm(op, rest, nullptr));
      const auto sk = xa_obj_wasm_pp_skip_dbg(after, acc);
      const auto r = al_head(sk);
      const auto pd = al_if((al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{26})), [&]() { return al_cons(al_tail(r), al_tail(sk)); }, [&]() { return xa_be_wasm_peep_push_drop(after, acc); });
      if (!al_is_null(pd)) {
        return xa_be_wasm_peep_bytes(al_head(pd), nullptr, cstk, al_tail(pd));
      } else {
        const auto cp = xa_obj_wasm_pp_copy_imm(op, rest, al_cons(op, acc));
        return xa_be_wasm_peep_bytes(al_head(cp), nullptr, cstk, al_tail(cp));
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(op, rest, al_cons(op, acc));
      const auto cstk2 = [&]() -> AlVal {
        if (op == int64_t{2}) {
          return al_cons(((al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{64})) ? int64_t{0} : int64_t{2}), cstk);
        } else if (op == int64_t{3}) {
          return al_cons(int64_t{1}, cstk);
        } else if ((op == int64_t{4}) || (op == int64_t{6})) {
          return al_cons(int64_t{2}, cstk);
        } else if ((op == int64_t{11}) || (op == int64_t{24})) {
          if (al_is_pair(cstk)) {
            return al_tail(cstk);
          } else {
            return nullptr;
          }
        } else {
          return cstk;
        }
      }();
      return xa_be_wasm_peep_bytes(al_head(cp), xa_be_wasm_peep_next_prev(op), cstk2, al_tail(cp));
    }
  }
}

/// Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body.
[[nodiscard]] AlVal xa_be_wasm_peep_opt(auto body, auto np) {
  const auto b0 = xa_be_wasm_peep_copy_fwd(body, np);
  const auto cnt = xa_be_wasm_peep_count(b0, AlMap{}, AlMap{}, AlMap{});
  const auto b1 = xa_be_wasm_hoist_blk_suf(
    xa_be_wasm_peep_dead_rw(
      b0,
      np,
      al_nth(int64_t{0}, cnt),
      al_nth(int64_t{1}, cnt),
      al_nth(int64_t{2}, cnt),
      nullptr
    )
  );
  const auto b2 = xa_be_wasm_peep_bytes(b1, nullptr, nullptr, nullptr);
  return xa_be_wasm_peep_dead_blocks(b2);
}

/// Map local index `idx + k` -> valtype from declared local type list `locals`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_lvt_map(auto locals, auto idx, auto m) {
  if (al_is_null(locals)) {
    return m;
  } else {
    return xa_be_wasm_clr_lvt_map(
      al_tail(locals),
      al_fx_add(idx, int64_t{1}),
      al_put(m, idx, al_head(locals))
    );
  }
}

/// Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_inter_loop(auto ks, auto m1, auto m2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_be_wasm_clr_inter_loop(
      al_tail(ks),
      m1,
      m2,
      al_if(al_is_null(al_get(m2, k)), [&]() { return acc; }, [&]() { return al_put(acc, k, true); })
    );
  }
}

/// Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`).
// local
[[nodiscard]] AlVal xa_be_wasm_clr_inter(auto m1, auto m2) {
  if (al_eq(m1, al_sym("top"))) {
    return m2;
  } else if (al_eq(m2, al_sym("top"))) {
    return m1;
  } else if (al_eq(m1, m2)) {
    return m1;
  } else if ((al_len(m1) == int64_t{0}) || (al_len(m2) == int64_t{0})) {
    return AlMap{};
  } else if (al_len(m1) <= al_len(m2)) {
    return xa_be_wasm_clr_inter_loop(al_map_keys(m1), m1, m2, AlMap{});
  } else {
    return xa_be_wasm_clr_inter_loop(al_map_keys(m2), m2, m1, AlMap{});
  }
}

/// Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_br_loop(auto stk, auto d, auto cdef, auto prev) {
  if (al_is_null(stk) || al_is_null(al_tail(stk))) {
    return xa_rev_prepend(prev, stk);
  } else if (d == int64_t{0}) {
    const auto fr = al_head(stk);
    if (al_nth(int64_t{0}, fr) == int64_t{1}) {
      return xa_rev_prepend(prev, stk);
    } else {
      const auto fr2 = al_list(
        al_nth(int64_t{0}, fr),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        xa_be_wasm_clr_inter(al_nth(int64_t{5}, fr), cdef),
        al_nth(int64_t{6}, fr)
      );
      return xa_rev_prepend(prev, al_cons(fr2, al_tail(stk)));
    }
  } else {
    return xa_be_wasm_clr_br_loop(
      al_tail(stk),
      al_fx_sub(d, int64_t{1}),
      cdef,
      al_cons(al_head(stk), prev)
    );
  }
}

/// Record a branch targeting depth `d` if current point is reachable (`not cdead`).
// local
[[nodiscard]] AlVal xa_be_wasm_clr_br(auto stk, auto d, auto cdef, auto cdead) {
  if (al_truthy(cdead)) {
    return stk;
  } else {
    return xa_be_wasm_clr_br_loop(stk, d, cdef, nullptr);
  }
}

/// Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_br_table(auto xs, auto rem, auto stk, auto cdef, auto cdead) {
  if (rem <= int64_t{0}) {
    return stk;
  } else {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_be_wasm_clr_br_table(
      al_tail(r),
      al_fx_sub(rem, int64_t{1}),
      xa_be_wasm_clr_br(stk, al_head(r), cdef, cdead),
      cdef,
      cdead
    );
  }
}

/// Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_touch(auto v, auto op, auto pos, auto cdef, auto cdead, auto linfo) {
  const auto is_r = (op == int64_t{32});
  const auto is_w = ((op == int64_t{33}) || (op == int64_t{34}));
  const auto bad_r = al_and(
    is_r,
    [&]() -> AlVal {
      return ((!al_truthy(cdead)) && al_is_null(al_get(cdef, v)));
    }
  );
  const auto prev = al_get(linfo, v);
  const auto li2 = [&]() -> AlVal {
    if (al_is_null(prev)) {
      return al_put(linfo, v, al_list(pos, pos, bad_r));
    } else {
      return al_put(linfo, v, al_list(
        al_nth(int64_t{0}, prev),
        pos,
        al_or(al_nth(int64_t{2}, prev), [&]() -> AlVal { return bad_r; })
      ));
    }
  }();
  const auto cd2 = al_if((al_truthy(is_w) && (!al_truthy(cdead))), [&]() { return al_put(cdef, v, true); }, [&]() { return cdef; });
  return al_cons(cd2, li2);
}

/// Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_alt(auto stk, auto cdef, auto cdead) {
  if (al_is_null(al_tail(stk))) {
    return al_list(stk, cdef, cdead);
  } else {
    const auto top = al_head(stk);
    const auto fdef = al_if(al_truthy(cdead), [&]() { return al_sym("top"); }, [&]() { return cdef; });
    const auto top2 = al_list(
      al_nth(int64_t{0}, top),
      al_nth(int64_t{1}, top),
      al_nth(int64_t{2}, top),
      al_nth(int64_t{3}, top),
      xa_be_wasm_clr_inter(al_nth(int64_t{4}, top), fdef),
      al_nth(int64_t{5}, top),
      true
    );
    return al_list(al_cons(top2, al_tail(stk)), al_nth(int64_t{2}, top), al_nth(int64_t{3}, top));
  }
}

/// Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_end(auto stk, auto pos, auto cdef, auto cdead, auto loops) {
  if (al_is_null(al_tail(stk))) {
    return al_list(stk, cdef, cdead, loops);
  } else {
    const auto top = al_head(stk);
    const auto kind = al_nth(int64_t{0}, top);
    const auto fdef = al_if(al_truthy(cdead), [&]() { return al_sym("top"); }, [&]() { return cdef; });
    const auto loops2 = al_if((kind == int64_t{1}), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, top), pos), loops); }, [&]() { return loops; });
    const auto merged = [&]() -> AlVal {
      if (kind == int64_t{2}) {
        const auto td = al_if(al_truthy(al_nth(int64_t{6}, top)), [&]() { return al_nth(int64_t{4}, top); }, [&]() { return fdef; });
        const auto ed = [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{6}, top))) {
            return fdef;
          } else if (al_truthy(al_nth(int64_t{3}, top))) {
            return al_sym("top");
          } else {
            return al_nth(int64_t{2}, top);
          }
        }();
        return xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(td, ed), al_nth(int64_t{5}, top));
      } else if (kind == int64_t{3}) {
        return xa_be_wasm_clr_inter(
          xa_be_wasm_clr_inter(al_nth(int64_t{4}, top), fdef),
          al_nth(int64_t{5}, top)
        );
      } else if (kind == int64_t{1}) {
        return fdef;
      } else {
        return xa_be_wasm_clr_inter(fdef, al_nth(int64_t{5}, top));
      }
    }();
    const auto ndead = al_eq(merged, al_sym("top"));
    const auto ndef = al_if(al_truthy(ndead), [&]() { return AlMap{}; }, [&]() { return merged; });
    return al_list(al_tail(stk), ndef, ndead, loops2);
  }
}

/// Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_scan(auto xs, auto np, auto pos, auto stk, auto cdef, auto cdead, auto loops, auto linfo) {
  if (al_is_null(xs)) {
    return al_cons(loops, linfo);
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("dbg"))) {
        return xa_be_wasm_clr_scan(al_tail(xs), np, pos, stk, cdef, cdead, loops, linfo);
      } else if (al_eq(al_head(x), al_sym("loc"))) {
        const auto v = al_nth(int64_t{2}, x);
        if (v >= np) {
          const auto tr = xa_be_wasm_clr_touch(v, al_nth(int64_t{1}, x), pos, cdef, cdead, linfo);
          return xa_be_wasm_clr_scan(
            al_tail(xs),
            np,
            al_fx_add(pos, int64_t{1}),
            stk,
            al_head(tr),
            cdead,
            loops,
            al_tail(tr)
          );
        } else {
          return xa_be_wasm_clr_scan(
            al_tail(xs),
            np,
            al_fx_add(pos, int64_t{1}),
            stk,
            cdef,
            cdead,
            loops,
            linfo
          );
        }
      } else {
        return xa_be_wasm_clr_scan(
          al_tail(xs),
          np,
          al_fx_add(pos, int64_t{1}),
          stk,
          cdef,
          cdead,
          loops,
          linfo
        );
      }
    } else {
      const auto rest = al_head(xa_obj_wasm_pp_copy_imm(x, al_tail(xs), nullptr));
      if ((x == int64_t{2}) || (x == int64_t{3}) || (x == int64_t{4}) || (x == int64_t{6})) {
        const auto kind = [&]() -> AlVal {
          if (x == int64_t{3}) {
            return int64_t{1};
          } else if (x == int64_t{4}) {
            return int64_t{2};
          } else if (x == int64_t{6}) {
            return int64_t{3};
          } else {
            return int64_t{0};
          }
        }();
        const auto sp = al_if((x == int64_t{3}), [&]() { return pos; }, [&]() { return int64_t{-1}; });
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          al_cons(al_list(kind, sp, cdef, cdead, al_sym("top"), al_sym("top"), nullptr), stk),
          cdef,
          cdead,
          loops,
          linfo
        );
      } else if ((x == int64_t{5}) || (x == int64_t{7}) || (x == int64_t{25})) {
        const auto ar = xa_be_wasm_clr_alt(stk, cdef, cdead);
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          al_nth(int64_t{0}, ar),
          al_nth(int64_t{1}, ar),
          al_nth(int64_t{2}, ar),
          loops,
          linfo
        );
      } else if ((x == int64_t{11}) || (x == int64_t{24})) {
        const auto er = xa_be_wasm_clr_end(stk, pos, cdef, cdead, loops);
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          al_nth(int64_t{0}, er),
          al_nth(int64_t{1}, er),
          al_nth(int64_t{2}, er),
          al_nth(int64_t{3}, er),
          linfo
        );
      } else if (x == int64_t{12}) {
        const auto d = al_head(xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1}));
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          xa_be_wasm_clr_br(stk, d, cdef, cdead),
          AlMap{},
          true,
          loops,
          linfo
        );
      } else if (x == int64_t{13}) {
        const auto d = al_head(xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1}));
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          xa_be_wasm_clr_br(stk, d, cdef, cdead),
          cdef,
          cdead,
          loops,
          linfo
        );
      } else if (x == int64_t{14}) {
        const auto rn = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
        const auto stk2 = xa_be_wasm_clr_br_table(
          al_tail(rn),
          al_fx_add(al_head(rn), int64_t{1}),
          stk,
          cdef,
          cdead
        );
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          stk2,
          AlMap{},
          true,
          loops,
          linfo
        );
      } else if ((x == int64_t{0}) || (x == int64_t{8}) || (x == int64_t{9}) || (x == int64_t{15})) {
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          stk,
          AlMap{},
          true,
          loops,
          linfo
        );
      } else {
        return xa_be_wasm_clr_scan(
          rest,
          np,
          al_fx_add(pos, int64_t{1}),
          stk,
          cdef,
          cdead,
          loops,
          linfo
        );
      }
    }
  }
}

/// Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_ext_loops(auto loops, auto s, auto e) {
  if (al_is_null(loops)) {
    return e;
  } else {
    const auto lp = al_head(loops);
    const auto ls = al_head(lp);
    const auto le = al_tail(lp);
    const auto e2 = al_if(((s < ls) && (e >= ls) && (le > e)), [&]() { return le; }, [&]() { return e; });
    return xa_be_wasm_clr_ext_loops(al_tail(loops), s, e2);
  }
}

/// Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_group_ivs(auto ks, auto linfo, auto loops, auto lvt, auto by_vt) {
  if (al_is_null(ks)) {
    return by_vt;
  } else {
    const auto v = al_head(ks);
    const auto info = al_get(linfo, v);
    const auto vt = al_get(lvt, v);
    if (al_is_null(vt)) {
      return xa_be_wasm_clr_group_ivs(al_tail(ks), linfo, loops, lvt, by_vt);
    } else {
      const auto s = al_if(al_truthy(al_nth(int64_t{2}, info)), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{0}, info); });
      const auto e = xa_be_wasm_clr_ext_loops(loops, s, al_nth(int64_t{1}, info));
      const auto key = al_fx_add(al_fx_mul(al_fx_add(s, int64_t{1}), int64_t{1048576}), v);
      const auto cur = al_get(by_vt, vt);
      return xa_be_wasm_clr_group_ivs(
        al_tail(ks),
        linfo,
        loops,
        lvt,
        al_put(by_vt, vt, al_cons(al_cons(key, al_list(s, v, e)), cur))
      );
    }
  }
}

/// Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_alloc_one(auto s, auto v, auto e, auto buckets, auto prev) {
  if (al_is_null(buckets)) {
    return al_cons(v, xa_rev_prepend(prev, al_list(al_cons(e, v))));
  } else {
    const auto b = al_head(buckets);
    if (al_head(b) < s) {
      return al_cons(al_tail(b), xa_rev_prepend(prev, al_cons(al_cons(e, al_tail(b)), al_tail(buckets))));
    } else {
      return xa_be_wasm_clr_alloc_one(s, v, e, al_tail(buckets), al_cons(b, prev));
    }
  }
}

/// Greedy linear-scan local coloring for one valtype's start-sorted interval list.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_assign_vt(auto ivs, auto buckets, auto cmap, auto changed) {
  if (al_is_null(ivs)) {
    return al_cons(cmap, changed);
  } else {
    const auto iv = al_tail(al_head(ivs));
    const auto s = al_nth(int64_t{0}, iv);
    const auto v = al_nth(int64_t{1}, iv);
    const auto e = al_nth(int64_t{2}, iv);
    const auto al = xa_be_wasm_clr_alloc_one(s, v, e, buckets, nullptr);
    const auto c = al_head(al);
    return xa_be_wasm_clr_assign_vt(
      al_tail(ivs),
      al_tail(al),
      al_put(cmap, v, c),
      al_or(changed, [&]() -> AlVal { return (!(c == v)); })
    );
  }
}

/// Run linear-scan local coloring across all Wasm valtypes.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_assign_all(auto vts, auto by_vt, auto cmap, auto changed) {
  if (al_is_null(vts)) {
    return al_cons(cmap, changed);
  } else {
    const auto ivs = al_get(by_vt, al_head(vts));
    if (al_is_null(ivs) || al_is_null(al_tail(ivs))) {
      return xa_be_wasm_clr_assign_all(al_tail(vts), by_vt, cmap, changed);
    } else {
      const auto r = xa_be_wasm_clr_assign_vt(xa_air_ra_sort_car(ivs), nullptr, cmap, changed);
      return xa_be_wasm_clr_assign_all(al_tail(vts), by_vt, al_head(r), al_tail(r));
    }
  }
}

/// Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_rewrite(auto rev, auto np, auto cmap, auto acc) {
  if (al_is_null(rev)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(rev);
    if (al_is_pair(x) && al_eq(al_head(x), al_sym("loc")) && (al_nth(int64_t{2}, x) >= np)) {
      const auto c = al_get(cmap, al_nth(int64_t{2}, x));
      return xa_be_wasm_clr_rewrite(
        al_tail(rev),
        np,
        cmap,
        al_cons(al_if(al_is_null(c), [&]() { return x; }, [&]() { return al_list(al_sym("loc"), al_nth(int64_t{1}, x), c); }), acc)
      );
    } else {
      return xa_be_wasm_clr_rewrite(al_tail(rev), np, cmap, al_cons(x, acc));
    }
  }
}

/// Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`.
// local
[[nodiscard]] AlVal xa_be_wasm_color_locals_map(auto body_rev, auto np, auto pvts, auto locals) {
  if (al_is_null(locals) || (al_is_null(al_tail(locals)) && al_is_null(pvts))) {
    return al_cons(body_rev, nullptr);
  } else {
    const auto lvt = xa_be_wasm_clr_lvt_map(locals, np, AlMap{});
    const auto sc = xa_be_wasm_clr_scan(
      al_reverse(body_rev),
      np,
      int64_t{0},
      al_list(
        al_list(
          int64_t{0},
          int64_t{-1},
          AlMap{},
          nullptr,
          al_sym("top"),
          al_sym("top"),
          nullptr
        )
      ),
      AlMap{},
      nullptr,
      nullptr,
      AlMap{}
    );
    const auto linfo = al_tail(sc);
    if ((al_len(linfo) == int64_t{0}) || ((al_len(linfo) <= int64_t{1}) && al_is_null(pvts))) {
      return al_cons(body_rev, nullptr);
    } else {
      const auto pa = xa_be_wasm_clr_scan_aff(
        al_reverse(body_rev),
        np,
        int64_t{0},
        int64_t{-1},
        AlMap{},
        AlMap{}
      );
      const auto by_vt = xa_be_wasm_clr_group_ivs(al_map_keys(linfo), linfo, al_head(sc), lvt, AlMap{});
      const auto asgn = xa_be_wasm_clr_assign_aff(
        al_list(int64_t{127}, int64_t{126}, int64_t{125}, int64_t{124}, int64_t{123}),
        by_vt,
        pvts,
        al_head(pa),
        al_tail(pa),
        al_head(sc),
        np,
        AlMap{},
        nullptr
      );
      if (!al_truthy(al_tail(asgn))) {
        return al_cons(body_rev, nullptr);
      } else {
        return al_cons(xa_be_wasm_clr_rewrite(body_rev, np, al_head(asgn), nullptr), al_head(asgn));
      }
    }
  }
}

/// Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`.
[[nodiscard]] AlVal xa_be_wasm_color_locals(auto body_rev, auto np, auto locals) {
  return al_head(xa_be_wasm_color_locals_map(body_rev, np, nullptr, locals));
}

/// Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_compose_lmap(auto ks, auto cmap, auto lmap, auto np) {
  if (al_is_null(ks)) {
    return lmap;
  } else {
    const auto k = al_head(ks);
    const auto c = al_get(cmap, k);
    const auto f = [&]() -> AlVal {
      if (al_is_null(c)) {
        return nullptr;
      } else if (c < np) {
        return c;
      } else {
        return al_get(lmap, c);
      }
    }();
    return xa_be_wasm_clr_compose_lmap(
      al_tail(ks),
      cmap,
      al_if(al_is_null(f), [&]() { return lmap; }, [&]() { return al_put(lmap, k, f); }),
      np
    );
  }
}

/// Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal.
// local
[[nodiscard]] AlVal xa_be_wasm_finish_one(auto r, auto tidx, auto amap, auto thunks, auto trap_fn, auto stub_m) {
  const auto np = xa_obj_wasm_len(al_nth(int64_t{1}, r));
  const auto res0 = xa_be_wasm_peep_opt(
    xa_be_wasm_resolve_body(al_nth(int64_t{4}, r), amap, thunks, nullptr),
    np
  );
  const auto fnm = al_nth(int64_t{0}, r);
  const auto res1 = [&]() -> AlVal {
    if (al_is_str(fnm) && al_string_eq_at(fnm, int64_t{0}, "__wasm_")) {
      return res0;
    } else {
      return xa_be_wasm_peep_stub_loads(
        res0,
        stub_m,
        (!(al_is_str(fnm) && al_string_eq_at(fnm, int64_t{0}, "rt_")))
      );
    }
  }();
  const auto rw = xa_obj_wasm_pp_body_rw(res1, np, al_nth(int64_t{3}, r), al_nth(int64_t{2}, r), trap_fn);
  const auto cp = xa_be_wasm_color_locals_map(
    al_head(rw),
    np,
    al_nth(int64_t{1}, r),
    al_nth(int64_t{3}, r)
  );
  const auto crev = xa_be_wasm_pcp_ext(xa_be_wasm_post_color_peep(al_head(cp)), np, stub_m);
  const auto cmap = al_tail(cp);
  const auto lr = xa_be_wasm_relocal_freq(crev, np, al_nth(int64_t{3}, r));
  const auto nspec = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(r)))))), [&]() { return al_nth(int64_t{5}, r); }, [&]() { return nullptr; });
  const auto crev2 = al_if(al_is_null(nspec), [&]() { return crev; }, [&]() { return xa_be_wasm_patch_nat(crev, np, xa_obj_wasm_len(al_head(lr)), nspec); });
  const auto lmap = al_if(al_is_map(cmap), [&]() { return xa_be_wasm_clr_compose_lmap(al_map_keys(cmap), cmap, al_tail(lr), np); }, [&]() { return al_tail(lr); });
  return al_list(tidx, al_head(lr), crev2, al_tail(rw), lmap);
}

/// Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing.
// local
[[nodiscard]] AlVal xa_be_wasm_finish_prep(auto recs, auto idx, auto thunk_base, auto live_seen, auto mc, auto pos, auto witems, auto live_cnt, auto names) {
  if (al_is_null(recs)) {
    return al_list(mc, al_reverse(names), al_reverse(witems), live_cnt, pos);
  } else {
    const auto r = al_head(recs);
    if ((idx < thunk_base) && al_is_null(al_get(live_seen, idx))) {
      return xa_be_wasm_finish_prep(
        al_tail(recs),
        al_fx_add(idx, int64_t{1}),
        thunk_base,
        live_seen,
        mc,
        al_fx_add(pos, int64_t{1}),
        witems,
        live_cnt,
        al_cons(al_nth(int64_t{0}, r), names)
      );
    } else {
      const auto tr = xa_be_wasm_type_idx(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), mc);
      const auto w = al_fx_add(int64_t{1}, xa_list_len(al_nth(int64_t{4}, r)));
      return xa_be_wasm_finish_prep(
        al_tail(recs),
        al_fx_add(idx, int64_t{1}),
        thunk_base,
        live_seen,
        al_tail(tr),
        al_fx_add(pos, int64_t{1}),
        al_cons(al_cons(w, al_list(pos, al_head(tr), r)), witems),
        al_fx_add(live_cnt, int64_t{1}),
        al_cons(al_nth(int64_t{0}, r), names)
      );
    }
  }
}

/// Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items.
// local
[[nodiscard]] AlVal xa_be_wasm_finish_loop(auto items, auto amap, auto thunks, auto trap_fn, auto stub_m, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xa_be_wasm_finish_loop(
      al_tail(items),
      amap,
      thunks,
      trap_fn,
      stub_m,
      al_cons(al_cons(al_nth(int64_t{0}, it), xa_be_wasm_finish_one(
        al_nth(int64_t{2}, it),
        al_nth(int64_t{1}, it),
        amap,
        thunks,
        trap_fn,
        stub_m
      )), acc)
    );
  }
}

/// `pmap-vec` worker finishing one LPT chunk of live Wasm functions.
[[nodiscard]] AlVal xa_be_wasm_finish_chunk(auto task) {
  const auto sh = al_tail(task);
  return xa_be_wasm_finish_loop(
    al_head(task),
    al_nth(int64_t{0}, sh),
    al_nth(int64_t{1}, sh),
    al_nth(int64_t{2}, sh),
    al_nth(int64_t{3}, sh),
    nullptr
  );
}

/// Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order.
// local
[[nodiscard]] AlVal xa_be_wasm_finish_assemble(auto pos, auto total, auto live_pairs, auto acc) {
  if (pos >= total) {
    return al_reverse(acc);
  } else if (al_is_pair(live_pairs) && (al_head(al_head(live_pairs)) == pos)) {
    return xa_be_wasm_finish_assemble(
      al_fx_add(pos, int64_t{1}),
      total,
      al_tail(live_pairs),
      al_cons(al_tail(al_head(live_pairs)), acc)
    );
  } else {
    return xa_be_wasm_finish_assemble(
      al_fx_add(pos, int64_t{1}),
      total,
      live_pairs,
      al_cons(al_list(int64_t{0}, nullptr, nullptr, nullptr, nullptr), acc)
    );
  }
}

/// Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`).
[[nodiscard]] AlVal xa_be_wasm_finish_funcs_live_par(auto recs, auto idx, auto thunk_base, auto live_seen, auto amap, auto mc) {
  const auto stub_m = xa_be_wasm_stub_peep_map(mc);
  const auto seen2 = xa_be_wasm_stub_peep_live(stub_m, live_seen);
  const auto prep = xa_be_wasm_finish_prep(
    recs,
    idx,
    thunk_base,
    seen2,
    mc,
    int64_t{0},
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto mc2 = al_nth(int64_t{0}, prep);
  const auto names = al_nth(int64_t{1}, prep);
  const auto witems = al_nth(int64_t{2}, prep);
  const auto live_cnt = al_nth(int64_t{3}, prep);
  const auto total = al_nth(int64_t{4}, prep);
  const auto thunks = al_get(mc2, "thunks");
  const auto trap_fn = xa_be_wasm_fidx("rt_wasm_oob_trap", mc2);
  const auto nw = xa_be_wasm_choose_workers(live_cnt, mc2);
  const auto live_pairs = [&]() -> AlVal {
    if ((live_cnt < int64_t{16}) || (nw <= int64_t{1})) {
      return xa_be_wasm_finish_loop(
        xa_be_wasm_strip_weights(witems, nullptr),
        amap,
        thunks,
        trap_fn,
        stub_m,
        nullptr
      );
    } else {
      const auto buckets = xa_air_opt_par_lpt_buckets(witems, nw);
      const auto tasks = xa_air_opt_par_mk_tasks(buckets, al_list(amap, thunks, trap_fn, stub_m), nullptr);
      const auto res_vec = al_pmap(xa_be_wasm_finish_chunk, tasks);
      return xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, int64_t{0}, al_len(res_vec), nullptr));
    }
  }();
  return al_list(xa_be_wasm_finish_assemble(int64_t{0}, total, live_pairs, nullptr), mc2, names);
}

/// Strip `(weight . item)` wrappers from `witems` while preserving sequential order.
// local
[[nodiscard]] AlVal xa_be_wasm_strip_weights(auto witems, auto acc) {
  if (al_is_null(witems)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_strip_weights(al_tail(witems), al_cons(al_tail(al_head(witems)), acc));
  }
}

