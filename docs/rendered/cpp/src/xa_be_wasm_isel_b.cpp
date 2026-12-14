// [Alien pure view (cpp) | 219 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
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

[[nodiscard]] AlVal xa_be_wasm_nf_keep_not_bad(auto sums, auto bad, auto acc);
[[nodiscard]] AlVal xa_be_wasm_nf_step_raw(auto sums, auto prev, auto use_hot, auto acc);
[[nodiscard]] AlVal xa_be_wasm_back_edge(auto bi, auto j, auto d, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_ret_extra(auto vals, auto k, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_retguard(auto attrs);
[[nodiscard]] AlVal xa_be_wasm_guard_ret(auto tg, auto pvt, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_emit_switch(auto args, auto bi, auto d, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_switch_arms(auto scrut, auto valp, auto arms, auto dflt, auto bi, auto d, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_unsup_blks(auto blks, auto i, auto n, auto mc);
[[nodiscard]] AlVal xa_be_wasm_unsup_insts(auto insts, auto i, auto n, auto mc);
[[nodiscard]] AlVal xa_be_wasm_unsup_term(auto tm, auto mc);
[[nodiscard]] AlVal xa_be_wasm_data_lbl_known_p(auto s, auto mc);
[[nodiscard]] AlVal xa_be_wasm_assign_params(auto ps, auto loc, auto lvt, auto next, auto lts);
[[nodiscard]] AlVal xa_be_wasm_assign_dsts(auto insts, auto i, auto n, auto loc, auto lvt, auto next, auto lts);
[[nodiscard]] AlVal xa_be_wasm_assign_dlist(auto ds, auto loc, auto lvt, auto next, auto lts);
[[nodiscard]] AlVal xa_be_wasm_scan_insts(auto insts, auto i, auto n, auto mc, auto s, auto r, auto am, auto fpp, auto cp);
[[nodiscard]] AlVal xa_be_wasm_emit_insts(auto insts, auto i, auto n, auto bi, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_nosimd_fn(auto fn);
[[nodiscard]] AlVal xa_be_wasm_simd_op_p(auto op);
[[nodiscard]] AlVal xa_be_wasm_vop_p(auto op);
[[nodiscard]] AlVal xa_be_wasm_v128_ty_p(auto ty);
[[nodiscard]] AlVal xa_be_wasm_v_wide_ty_p(auto ty);
[[nodiscard]] AlVal xa_be_wasm_v_wide_p(auto op, auto args, auto dsts);
[[nodiscard]] AlVal xa_be_wasm_sync_tsb_from_fp(auto tmp, auto acc);
[[nodiscard]] AlVal xa_be_wasm_est_nlocals(auto ntot, auto kc, auto srm, auto trees);
[[nodiscard]] AlVal xa_be_wasm_nat_patch_spec(auto fx, auto mc);
[[nodiscard]] AlVal xa_be_wasm_rskip_plan(auto blks, auto nb, auto across, auto ssync);
[[nodiscard]] AlVal xa_be_wasm_slot_res_map_opt(auto slots, auto across, auto rskip, auto uses, auto blks, auto ilb, auto compact_p);

/// True when outlined shadow-frame prologue/epilogue helpers may be emitted strictly as a matched pair.
/// Disabled for functions with catch/try handlers (`has-hnd`) so `$fp`/`tprev` always use local-based restoration.
[[nodiscard]] AlVal xa_be_wasm_outlined_frame_p(auto fx, auto mc) {
  const auto ng = al_get(fx, "noguard");
  return ((!(al_truthy(al_get(fx, "has-hnd")))) &&
    (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi", mc)))) &&
    (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi1", mc)))) &&
    (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ng" : "__wasm_pro"), mc)))) &&
    (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro0_ng" : "__wasm_pro0"), mc)))));
}

/// Emit the frame epilogue (`$ssp += nat` for `ssp-only`, `__wasm_epi` for outlined frames, else inline restore).
[[nodiscard]] AlVal xa_be_wasm_epi(auto fx, auto mc, auto acc) {
  if (!(al_truthy(al_get(fx, "framed")))) {
    return acc;
  } else if (al_truthy(al_get(fx, "ssp-only"))) {
    const auto nat = al_get(fx, "nat");
    const auto f384 = al_get(fx, "ssp384");
    const auto cmp = xa_be_wasm_o(mc, "compact");
    const auto use_out = al_or(cmp, [&]() -> AlVal { return (al_get(fx, "nb") > int64_t{8}); });
    const auto e384 = al_if((al_truthy(use_out) && al_truthy(f384)), [&]() { return xa_be_wasm_fn_info("__wasm_epi_ssp384", mc); }, [&]() { return nullptr; });
    const auto es = al_if((al_truthy(cmp) && al_is_null(e384)), [&]() { return xa_be_wasm_fn_info("__wasm_epi_ssp", mc); }, [&]() { return nullptr; });
    if (!al_is_null(e384)) {
      return xa_obj_wasm_call(al_nth(int64_t{0}, e384), acc);
    } else if (!al_is_null(es)) {
      return xa_be_wasm_asm(acc, i32(nat), call(al_nth(int64_t{0}, es)));
    } else {
      return xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_ssp()),
        i64(al_if(al_truthy(f384), [&]() { return int64_t{384}; }, [&]() { return nat; })),
        op(int64_t{124}),
        gset(xa_be_wasm_g_ssp())
      );
    }
  } else if (al_truthy(xa_be_wasm_outlined_frame_p(fx, mc))) {
    return xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("__wasm_epi", mc)), acc);
  } else {
    const auto a1 = xa_be_wasm_asm(
      acc,
      lget(al_get(fx, "tprev")),
      gset(xa_be_wasm_g_fp()),
      lget(al_get(fx, "tsb")),
      op(int64_t{173}),
      i64(al_fx_mul(int64_t{8}, al_fx_add(al_get(fx, "N"), int64_t{2}))),
      op(int64_t{124}),
      gset(xa_be_wasm_g_ssp())
    );
    if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
      return xa_be_wasm_sync_tsb_from_fp(al_get(fx, "ti"), a1);
    } else {
      return a1;
    }
  }
}

/// True when runtime callee `nm` is a non-recursive fatal error leaf (bounded one-shot exit depth, safe for `noframe-nat`).
// local
[[nodiscard]] AlVal xa_be_wasm_nf_fatal_rt_p(auto nm) {
  return (al_equal(nm, "rt_err_i64_val") ||
    al_equal(nm, "rt_err_not_num") ||
    al_equal(nm, "rt_err_type") ||
    al_equal(nm, "rt_err_pair") ||
    al_equal(nm, "rt_wasm_error_str"));
}

/// Scan instructions of one block for acyclic bounded-depth `noframe-nat` analysis: tracks `(all-bad all-cs hot-bad hot-cs)`.
/// Under `cold-wrap`, safepoints in `(attrs cold)` blocks push their own `__wasm_pro`, so they are excluded from `hot-cs`.
[[nodiscard]] AlVal xa_be_wasm_nf_scan_insts(auto insts, auto i, auto n, auto cold_p, auto known, auto nogc, auto ab, auto ac, auto hb, auto hc) {
  if (i >= n) {
    return al_list(ab, ac, hb, hc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (!al_truthy(xa_be_a64_ev_call_op_p(op))) {
      return xa_be_wasm_nf_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_p,
        known,
        nogc,
        ab,
        ac,
        hb,
        hc
      );
    } else {
      const auto dir_p = (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"));
      const auto nm = al_if(al_truthy(dir_p), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
      const auto rt_leaf = al_and(
        al_equal(op, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            al_is_str(nm),
            [&]() -> AlVal {
              return al_or(xa_be_wasm_rt_nogc_p(nm), [&]() -> AlVal { return xa_be_wasm_nf_fatal_rt_p(nm); });
            }
          );
        }
      );
      const auto known_p = al_and(
        dir_p,
        [&]() -> AlVal {
          return (al_is_str(nm) && (!(al_is_null(al_get(known, nm)))));
        }
      );
      const auto cwrap_sp = al_and(cold_p, [&]() -> AlVal { return xa_be_wasm_safepoint_p(ins, nogc); });
      const auto ab1 = al_or(ab, [&]() -> AlVal { return ((!al_truthy(rt_leaf)) && (!al_truthy(known_p))); });
      const auto ac1 = al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, ac); }, [&]() { return ac; });
      const auto hb1 = al_if(al_truthy(cwrap_sp), [&]() { return hb; }, [&]() { return al_or(hb, [&]() -> AlVal { return ((!al_truthy(rt_leaf)) && (!al_truthy(known_p))); }); });
      const auto hc1 = al_if((al_truthy(cwrap_sp) || al_truthy(rt_leaf) || (!al_truthy(known_p))), [&]() { return hc; }, [&]() { return al_cons(nm, hc); });
      return xa_be_wasm_nf_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_p,
        known,
        nogc,
        ab1,
        ac1,
        hb1,
        hc1
      );
    }
  }
}

/// Scan one terminator for `xa-be-wasm-noframe-nat-set`: tracks `(all-bad all-cs hot-bad hot-cs tail-cs)`.
/// Any tailcall lowered to `call` + `return` (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, or
/// variadic callee) grows the native stack and goes into `all-cs`/`hot-cs`; true `return_call` edges go into `tail-cs`.
[[nodiscard]] AlVal xa_be_wasm_nf_scan_term(auto tm, auto fn_res, auto no_tc_p, auto mc, auto known, auto ab, auto ac, auto hb, auto hc, auto tc) {
  if (al_is_null(tm)) {
    return al_list(ab, ac, hb, hc, tc);
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto nm = xa_air_v_callee_name(xa_air_term_args(tm));
      const auto rt_leaf = al_and(
        al_equal(op, "tailcall.rt"),
        [&]() -> AlVal {
          return al_and(al_is_str(nm), [&]() -> AlVal { return xa_be_wasm_rt_nogc_p(nm); });
        }
      );
      const auto known_p = (al_is_str(nm) && (!(al_is_null(al_get(known, nm)))));
      const auto bad = ((!al_truthy(rt_leaf)) && (!al_truthy(known_p)));
      const auto info = al_if(al_is_str(nm), [&]() { return xa_be_wasm_fn_info(nm, mc); }, [&]() { return nullptr; });
      const auto tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
      const auto real_tc = ((!al_truthy(no_tc_p)) &&
        (!al_is_null(info)) &&
        al_is_null(tg) &&
        al_equal(fn_res, xa_be_wasm_info_rvts(info)) &&
        (!(al_truthy(xa_be_wasm_variadic_p(nm, mc)))));
      if (!al_is_null(tg)) {
        return al_list(
          true,
          al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, ac); }, [&]() { return ac; }),
          true,
          al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, hc); }, [&]() { return hc; }),
          tc
        );
      } else if (!al_truthy(real_tc)) {
        const auto ac1 = al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, ac); }, [&]() { return ac; });
        const auto hc1 = al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, hc); }, [&]() { return hc; });
        return al_list(
          al_or(ab, [&]() -> AlVal { return bad; }),
          ac1,
          al_or(hb, [&]() -> AlVal { return bad; }),
          hc1,
          tc
        );
      } else {
        const auto tc1 = al_if((al_truthy(known_p) && (!al_truthy(rt_leaf))), [&]() { return al_cons(nm, tc); }, [&]() { return tc; });
        return al_list(
          al_or(ab, [&]() -> AlVal { return bad; }),
          ac,
          al_or(hb, [&]() -> AlVal { return bad; }),
          hc,
          tc1
        );
      }
    } else if (al_equal(op, "tailcall.clo")) {
      return al_list(true, ac, true, hc, tc);
    } else {
      return al_list(ab, ac, hb, hc, tc);
    }
  }
}

/// Scan all blocks of one function for `xa-be-wasm-noframe-nat-set`.
[[nodiscard]] AlVal xa_be_wasm_nf_scan_blks(auto blks, auto i, auto n, auto fn_res, auto no_tc_p, auto mc, auto known, auto nogc, auto ab, auto ac, auto hb, auto hc, auto tc) {
  if (i >= n) {
    return al_list(ab, ac, hb, hc, tc);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold");
    const auto insts = xa_air_blk_insts(b);
    const auto r1 = xa_be_wasm_nf_scan_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      cold_p,
      known,
      nogc,
      ab,
      ac,
      hb,
      hc
    );
    const auto r2 = xa_be_wasm_nf_scan_term(
      xa_air_blk_term(b),
      fn_res,
      no_tc_p,
      mc,
      known,
      al_nth(int64_t{0}, r1),
      al_nth(int64_t{1}, r1),
      al_nth(int64_t{2}, r1),
      al_nth(int64_t{3}, r1),
      tc
    );
    return xa_be_wasm_nf_scan_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      fn_res,
      no_tc_p,
      mc,
      known,
      nogc,
      al_nth(int64_t{0}, r2),
      al_nth(int64_t{1}, r2),
      al_nth(int64_t{2}, r2),
      al_nth(int64_t{3}, r2),
      al_nth(int64_t{4}, r2)
    );
  }
}

/// Build per-function call-depth summaries `(name all-bad all-cs hot-bad hot-cs tail-cs)` across `fns`.
[[nodiscard]] AlVal xa_be_wasm_nf_summaries(auto fns, auto known, auto nogc, auto no_tc_p, auto mc, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto f = al_head(fns);
    const auto fnm = xa_air_fn_name(f);
    const auto info = al_if(al_is_null(al_get(mc, "fns")), [&]() { return nullptr; }, [&]() { return xa_be_wasm_fn_info(fnm, mc); });
    const auto fn_res = al_if(al_is_null(info), [&]() { return xa_be_wasm_res_vts(xa_air_fn_rets(f)); }, [&]() { return xa_be_wasm_info_rvts(info); });
    const auto blks = xa_air_fn_blocks(f);
    const auto r = xa_be_wasm_nf_scan_blks(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      fn_res,
      no_tc_p,
      mc,
      known,
      nogc,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    return xa_be_wasm_nf_summaries(
      al_tail(fns),
      known,
      nogc,
      no_tc_p,
      mc,
      al_cons(al_cons(fnm, r), acc)
    );
  }
}

/// True when every callee name in `cs` is present in set `prev`.
[[nodiscard]] AlVal xa_be_wasm_nf_all_in_p(auto cs, auto prev) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_null(al_get(prev, al_head(cs)))) {
    return nullptr;
  } else {
    return xa_be_wasm_nf_all_in_p(al_tail(cs), prev);
  }
}

/// Build reverse tail-call adjacency map `callee -> (callers ...)` from summaries `sums`.
[[nodiscard]] AlVal xa_be_wasm_nf_tail_rev(auto sums, auto rev) {
  if (al_is_null(sums)) {
    return rev;
  } else {
    const auto s = al_head(sums);
    return xa_be_wasm_nf_tail_rev(
      al_tail(sums),
      xa_be_wasm_gc_add_callers(al_nth(int64_t{5}, s), al_nth(int64_t{0}, s), rev)
    );
  }
}

/// Collect summary names absent from candidate set `cand` as worklist seeds for tail-closure pruning.
[[nodiscard]] AlVal xa_be_wasm_nf_outside_seeds(auto sums, auto cand, auto acc) {
  if (al_is_null(sums)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(sums));
    return xa_be_wasm_nf_outside_seeds(
      al_tail(sums),
      cand,
      al_if(al_is_null(al_get(cand, nm)), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
    );
  }
}

/// Greatest-fixpoint tail closure of `cand`: removes every function that can reach a node outside `cand` via
/// zero-weight tail-call edges (rejecting mixed `call` + `return_call` cycles like `F -> call G -> return_call F`).
[[nodiscard]] AlVal xa_be_wasm_nf_tail_close(auto sums, auto cand, auto tail_rev) {
  const auto seeds = xa_be_wasm_nf_outside_seeds(sums, cand, nullptr);
  const auto bad = xa_be_wasm_gc_close(seeds, tail_rev, AlMap{});
  return xa_be_wasm_nf_keep_not_bad(sums, bad, AlMap{});
}

/// Keep every summary name in `sums` absent from pruned set `bad`.
[[nodiscard]] AlVal xa_be_wasm_nf_keep_not_bad(auto sums, auto bad, auto acc) {
  if (al_is_null(sums)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(sums));
    return xa_be_wasm_nf_keep_not_bad(
      al_tail(sums),
      bad,
      al_if(al_is_null(al_get(bad, nm)), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// One bottom-up bounded-depth step (`use-hot` selects hot-only non-tail edges for `cold-wrap`), closed under tail edges.
[[nodiscard]] AlVal xa_be_wasm_nf_step(auto sums, auto prev, auto use_hot, auto tail_rev) {
  return xa_be_wasm_nf_tail_close(
    sums,
    xa_be_wasm_nf_step_raw(sums, prev, use_hot, AlMap{}),
    tail_rev
  );
}

/// Raw local depth check before tail-edge closure.
[[nodiscard]] AlVal xa_be_wasm_nf_step_raw(auto sums, auto prev, auto use_hot, auto acc) {
  if (al_is_null(sums)) {
    return acc;
  } else {
    const auto s = al_head(sums);
    const auto nm = al_nth(int64_t{0}, s);
    const auto bad = al_if(al_truthy(use_hot), [&]() { return al_nth(int64_t{3}, s); }, [&]() { return al_nth(int64_t{1}, s); });
    const auto cs = al_if(al_truthy(use_hot), [&]() { return al_nth(int64_t{4}, s); }, [&]() { return al_nth(int64_t{2}, s); });
    return xa_be_wasm_nf_step_raw(
      al_tail(sums),
      prev,
      use_hot,
      al_if(((!al_truthy(bad)) && al_truthy(xa_be_wasm_nf_all_in_p(cs, prev))), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Inter-procedural acyclic bounded-depth non-tail call sets `(hot-d0 hot-d2 all-d2)` for Wasm32 shadow-frame
/// elision (with zero-weight tail-edge closure so mixed call/tailcall cycles keep frames): `all-d2` needs zero
/// `nat` reserve when `K=S=R=0`; `hot-d0` (zero hot calls) and `hot-d2` (depth `<= 2`) enable cold-only shrink-wrap.
[[nodiscard]] AlVal xa_be_wasm_noframe_nat_set(auto fns, auto nogc, auto mc) {
  const auto known = xa_be_wasm_fn_name_set(fns, AlMap{});
  const auto no_tc_p = xa_be_wasm_o(mc, "no-tail-call");
  const auto sums = xa_be_wasm_nf_summaries(fns, known, nogc, no_tc_p, mc, nullptr);
  const auto trev = xa_be_wasm_nf_tail_rev(sums, AlMap{});
  const auto d0 = xa_be_wasm_nf_step(sums, AlMap{}, nullptr, trev);
  const auto d1 = xa_be_wasm_nf_step(sums, d0, nullptr, trev);
  const auto d2 = xa_be_wasm_nf_step(sums, d1, nullptr, trev);
  const auto hd0 = xa_be_wasm_nf_step(sums, AlMap{}, true, trev);
  const auto hd2 = xa_be_wasm_nf_step(sums, d1, true, trev);
  return al_list(hd0, hd2, d2);
}

/// True when no instruction in `insts` is a safepoint under `nogc`.
[[nodiscard]] AlVal xa_be_wasm_insts_no_sp_p(auto insts, auto i, auto n, auto nogc) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_be_wasm_safepoint_p(xa_air_v_inst_at(insts, i), nogc))) {
    return nullptr;
  } else {
    return xa_be_wasm_insts_no_sp_p(insts, al_fx_add(i, int64_t{1}), n, nogc);
  }
}

/// True when every safepoint in `blks` lies inside an `(attrs cold)` block and no terminator has a ret-guard or
/// `tailcall.clo` (safe to shrink-wrap `__wasm_pro` / `__wasm_epi` strictly around cold safepoint instructions).
[[nodiscard]] AlVal xa_be_wasm_all_sp_cold_p(auto blks, auto i, auto n, auto nogc) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold");
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tm_bad = ((!al_is_null(tm)) &&
      (al_equal(top, "tailcall.clo") || (!al_is_null(xa_be_wasm_retguard(xa_air_term_attrs(tm))))));
    const auto insts = xa_air_blk_insts(b);
    if (al_truthy(tm_bad)) {
      return nullptr;
    } else if ((!al_truthy(cold_p)) &&
      (!(al_truthy(xa_be_wasm_insts_no_sp_p(insts, int64_t{0}, xa_air_v_ninsts(insts), nogc))))) {
      return nullptr;
    } else {
      return xa_be_wasm_all_sp_cold_p(blks, al_fx_add(i, int64_t{1}), n, nogc);
    }
  }
}

/// Emit the frame prologue via outlined `__wasm_pro0` (strictly N=0, R=0, tot=16) or `__wasm_pro`, paired with epilogue.
[[nodiscard]] AlVal xa_be_wasm_pro(auto fx, auto mc, auto acc) {
  if (!(al_truthy(al_get(fx, "framed")))) {
    return acc;
  } else {
    const auto n = al_get(fx, "N");
    const auto rb = al_get(fx, "R");
    const auto tot = al_fx_add(al_fx_mul(int64_t{8}, al_fx_add(n, int64_t{2})), rb);
    const auto ng = al_get(fx, "noguard");
    const auto out_p = xa_be_wasm_outlined_frame_p(fx, mc);
    if (al_truthy(out_p) && (n == int64_t{0}) && (rb == int64_t{0})) {
      [[maybe_unused]] const auto _chk = [&]() -> AlVal {
        if (tot == int64_t{16}) {
          return true;
        } else {
          throw std::runtime_error(al_str("xa-be-wasm: __wasm_pro0 requires tot == 16"));
        }
      }();
      return xa_obj_wasm_call(
        al_nth(int64_t{0}, xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro0_ng" : "__wasm_pro0"), mc)),
        acc
      );
    } else if (al_truthy(out_p) && al_truthy(al_get(fx, "ssp-only")) && al_truthy(al_get(fx, "ssp384"))) {
      return xa_obj_wasm_call(
        al_nth(int64_t{0}, xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ssp384_ng" : "__wasm_pro_ssp384"), mc)),
        acc
      );
    } else if (al_truthy(out_p) && al_truthy(al_get(fx, "ssp-only"))) {
      return xa_be_wasm_asm(
        acc,
        i32(al_get(fx, "nat")),
        call(al_nth(int64_t{0}, xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_nat_ng" : "__wasm_pro_nat"), mc)))
      );
    } else if (al_truthy(out_p)) {
      const auto pinfo = xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ng" : "__wasm_pro"), mc);
      const auto a0 = xa_be_wasm_asm(acc, i32(rb), i32(n), call(al_nth(int64_t{0}, pinfo)));
      if ((rb > int64_t{0}) && (al_len(al_get(fx, "alloca")) > int64_t{0})) {
        return xa_be_wasm_asm(
          a0,
          ltee(al_get(fx, "tsb")),
          i32(rb),
          op(int64_t{107}),
          lset(al_get(fx, "tlow"))
        );
      } else {
        return xa_obj_wasm_local_set(al_get(fx, "tsb"), a0);
      }
    } else {
      const auto ta = al_get(fx, "ta");
      const auto lim = al_if(al_truthy(ng), [&]() { return xa_be_wasm_shadow_lo_mc(mc); }, [&]() { return xa_be_wasm_shadow_soft_mc(mc); });
      const auto err = xa_be_wasm_fidx((al_truthy(ng) ? "rt_wasm_stack_trap" : "rt_sb_stack_err"), mc);
      const auto a0 = xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_ssp()),
        i64(tot),
        op(int64_t{125}),
        ltee(ta),
        i64(lim),
        op(int64_t{83}),
        if_(int64_t{64}),
        call(err),
        unreach(),
        end(),
        lget(ta),
        op(int64_t{167}),
        lset(al_get(fx, "tlow")),
        lget(ta),
        i64(rb),
        op(int64_t{124}),
        op(int64_t{167}),
        lset(al_get(fx, "tsb")),
        gget(xa_be_wasm_g_fp()),
        lset(al_get(fx, "tprev")),
        lget(al_get(fx, "tsb")),
        lget(al_get(fx, "tprev")),
        mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, al_fx_add(n, int64_t{1}))),
        lget(al_get(fx, "tsb")),
        i64(n),
        mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, n))
      );
      const auto a1 = [&]() -> AlVal {
        if (n > int64_t{0}) {
          return xa_be_wasm_asm(
            a0,
            lget(al_get(fx, "tsb")),
            i32(int64_t{0}),
            i32(al_fx_mul(int64_t{8}, n)),
            mfill()
          );
        } else {
          return a0;
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = a1;
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{173}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i64_const(al_fx_mul(int64_t{8}, al_fx_add(n, int64_t{1})), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{124}, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_global_set(xa_be_wasm_g_fp(), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
      return xa_obj_wasm_global_set(xa_be_wasm_g_ssp(), _x_th_7);
    }
  }
}

/// Index of an edge target in the emitted block order.
[[nodiscard]] AlVal xa_be_wasm_edge_idx(auto bref, auto fx) {
  return al_get(al_get(fx, "bidx"), xa_air_v_op_arg1(bref));
}

/// Number of structured labels already closed upon entering b.
[[nodiscard]] AlVal xa_be_wasm_label_level(auto fx, auto b) {
  return al_get(al_get(fx, "label-levels"), b);
}

/// Translate a forward edge into its Wasm label depth, using `lstack` under structured CFG or failing closed.
[[nodiscard]] AlVal xa_be_wasm_fwd_depth(auto bi, auto j, auto d, auto fx) {
  const auto ls = al_get(fx, "lstack");
  if (!al_is_null(ls)) {
    return xa_be_wasm_scfg_depth(al_sym("blk"), j, d, ls);
  } else {
    const auto level = xa_be_wasm_label_level(fx, j);
    if (level <= xa_be_wasm_label_level(fx, al_fx_sub(j, int64_t{1}))) {
      throw std::runtime_error(al_str("xa-be-wasm: missing forward branch label"));
    } else {
      return al_fx_add(al_fx_sub(al_fx_sub(level, xa_be_wasm_label_level(fx, bi)), int64_t{1}), d);
    }
  }
}

/// Emit the copy of an edge (sequential direct stores when conflict-free, else parallel stack copy).
[[nodiscard]] AlVal xa_be_wasm_edge_copy(auto bref, auto j, auto fx, auto mc, auto acc) {
  return xa_be_wasm_edge_copy_opt(
    xa_air_v_op_arg2(bref),
    al_get(al_get(fx, "bparams"), j),
    fx,
    mc,
    acc
  );
}

/// Assign block-parameter locals and branch, omitting the jump on a top-level fallthrough.
[[nodiscard]] AlVal xa_be_wasm_edge(auto bref, auto bi, auto d, auto fx, auto mc, auto acc) {
  const auto j = xa_be_wasm_edge_idx(bref, fx);
  const auto r = xa_be_wasm_edge_copy(bref, j, fx, mc, acc);
  const auto a1 = al_head(r);
  return al_cons([&]() -> AlVal {
    if ((j == al_fx_add(bi, int64_t{1})) && (d == int64_t{0})) {
      return a1;
    } else if (j > bi) {
      return xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, j, d, fx), a1);
    } else {
      return xa_be_wasm_back_edge(bi, j, d, fx, a1);
    }
  }(), al_tail(r));
}

/// Jump back to the enclosing Wasm loop directly under structured CFG, or via `$tpc` dispatch for irreducible CFGs.
[[nodiscard]] AlVal xa_be_wasm_back_edge(auto bi, auto j, auto d, auto fx, auto acc) {
  const auto ls = al_get(fx, "lstack");
  if (!al_is_null(ls)) {
    return xa_obj_wasm_br(xa_be_wasm_scfg_depth(al_sym("loop"), j, d, ls), acc);
  } else {
    const auto route = al_get(fx, "dispatch");
    const auto a1 = al_if(al_is_null(route), [&]() { return acc; }, [&]() { return xa_obj_wasm_local_set(al_get(fx, "tpc"), xa_obj_wasm_i32_const(al_get(route, j), acc)); });
    const auto depth = al_fx_sub(al_get(fx, "nlabels"), xa_be_wasm_label_level(fx, bi));
    return xa_obj_wasm_br(al_fx_add(depth, d), a1);
  }
}

/// Push edge arguments converted to the target parameters' valtypes.
[[nodiscard]] AlVal xa_be_wasm_edge_push(auto eargs, auto params, auto fx, auto mc, auto acc) {
  if (al_is_null(eargs) && al_is_null(params)) {
    return al_cons(acc, mc);
  } else if (al_is_null(eargs) || al_is_null(params)) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: block argument count mismatch in ", al_str(al_get(fx, "name")))));
  } else {
    const auto r = xa_be_wasm_op(al_head(eargs), xa_be_wasm_lvt(al_head(params), fx), nullptr, fx, mc, acc);
    return xa_be_wasm_edge_push(al_tail(eargs), al_tail(params), fx, al_tail(r), al_head(r));
  }
}

/// Pop edge values into the target parameter locals or shadow slots (reverse order).
[[nodiscard]] AlVal xa_be_wasm_edge_pop(auto rparams, auto fx, auto acc) {
  if (al_is_null(rparams)) {
    return acc;
  } else {
    const auto nm = al_head(rparams);
    const auto srm = al_get(fx, "slot-res");
    const auto sk = al_if(al_is_null(srm), [&]() { return nullptr; }, [&]() { return al_get(srm, nm); });
    if (!al_is_null(sk)) {
      const auto wm = al_get(fx, "wslot-m");
      const auto wf = al_if(al_is_null(wm), [&]() { return nullptr; }, [&]() { return al_get(wm, sk); });
      return xa_be_wasm_edge_pop(
        al_tail(rparams),
        fx,
        [&]() -> AlVal {
          if (!al_is_null(wf)) {
            return xa_obj_wasm_call(wf, acc);
          } else {
            const auto ta = al_get(fx, "ta");
            [[maybe_unused]] const auto _x_th_1 = acc;
            [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_set(ta, _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(ta, _x_th_3);
            return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, sk), _x_th_4);
          }
        }()
      );
    } else {
      return xa_be_wasm_edge_pop(
        al_tail(rparams),
        fx,
        xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), acc)
      );
    }
  }
}

/// A no-argument forward non-fallthrough edge (or structured back-edge) can branch on i32 directly via `br_if`.
[[nodiscard]] AlVal xa_be_wasm_brif_p(auto bref, auto bi, auto fx) {
  const auto j = xa_be_wasm_edge_idx(bref, fx);
  return (al_is_null(xa_air_v_op_arg2(bref)) &&
    ((j > al_fx_add(bi, int64_t{1})) || ((!(al_is_null(al_get(fx, "lstack")))) && (j <= bi))));
}

/// Emit `br_if` to the compact label of a no-argument forward edge or structured loop header.
[[nodiscard]] AlVal xa_be_wasm_brif(auto bref, auto bi, auto d, auto fx, auto acc) {
  const auto j = xa_be_wasm_edge_idx(bref, fx);
  if (j <= bi) {
    return xa_obj_wasm_br_if(
      xa_be_wasm_scfg_depth(al_sym("loop"), j, d, al_get(fx, "lstack")),
      acc
    );
  } else {
    return xa_obj_wasm_br_if(xa_be_wasm_fwd_depth(bi, j, d, fx), acc);
  }
}

/// An edge to the next emitted block can fall through after assigning its arguments.
[[nodiscard]] AlVal xa_be_wasm_fall_p(auto bref, auto bi, auto fx) {
  return (xa_be_wasm_edge_idx(bref, fx) == al_fx_add(bi, int64_t{1}));
}

/// Emit a conditional arm, treating the immediate successor as fallthrough out of the `if`.
[[nodiscard]] AlVal xa_be_wasm_br_arm(auto bref, auto bi, auto d, auto fx, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_fall_p(bref, bi, fx))) {
    return xa_be_wasm_edge_copy(bref, al_fx_add(bi, int64_t{1}), fx, mc, acc);
  } else {
    return xa_be_wasm_edge(bref, bi, d, fx, mc, acc);
  }
}

/// Emit a top-level conditional terminator, folding same-target `select`, negated treed comparisons, and `br_if` polarity.
[[nodiscard]] AlVal xa_be_wasm_emit_br(auto args, auto bi, auto fx, auto mc, auto acc) {
  const auto c0 = al_nth(int64_t{0}, args);
  const auto bt = al_nth(int64_t{1}, args);
  const auto bf = al_nth(int64_t{2}, args);
  const auto sel = xa_be_wasm_emit_br_select(c0, bt, bf, bi, fx, mc, acc);
  if (!al_is_null(sel)) {
    return sel;
  } else {
    const auto tf = xa_be_wasm_fall_p(bt, bi, fx);
    const auto ff = xa_be_wasm_fall_p(bf, bi, fx);
    const auto bt_bi = xa_be_wasm_brif_p(bt, bi, fx);
    const auto bf_bi = xa_be_wasm_brif_p(bf, bi, fx);
    if (al_truthy(bt_bi) && al_truthy(bf_bi) && al_truthy(xa_be_wasm_br_prefer_inv_p(c0, fx))) {
      const auto r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
      return xa_be_wasm_edge(
        bt,
        bi,
        int64_t{0},
        fx,
        al_tail(r0),
        xa_be_wasm_brif(bf, bi, int64_t{0}, fx, al_head(r0))
      );
    } else if (al_truthy(bt_bi)) {
      const auto r0 = xa_be_wasm_push_br_cond(c0, nullptr, fx, mc, acc);
      return xa_be_wasm_edge(
        bf,
        bi,
        int64_t{0},
        fx,
        al_tail(r0),
        xa_be_wasm_brif(bt, bi, int64_t{0}, fx, al_head(r0))
      );
    } else if (al_truthy(bf_bi)) {
      const auto r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
      return xa_be_wasm_edge(
        bt,
        bi,
        int64_t{0},
        fx,
        al_tail(r0),
        xa_be_wasm_brif(bf, bi, int64_t{0}, fx, al_head(r0))
      );
    } else if (al_truthy(ff) && al_is_null(xa_air_v_op_arg2(bf))) {
      const auto r0 = xa_be_wasm_push_br_cond(c0, nullptr, fx, mc, acc);
      const auto r1 = xa_be_wasm_br_arm(
        bt,
        bi,
        int64_t{1},
        fx,
        al_tail(r0),
        xa_obj_wasm_if(int64_t{64}, al_head(r0))
      );
      return al_cons(xa_obj_wasm_end(al_head(r1)), al_tail(r1));
    } else if (al_truthy(tf) && al_is_null(xa_air_v_op_arg2(bt))) {
      const auto r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
      const auto r1 = xa_be_wasm_br_arm(
        bf,
        bi,
        int64_t{1},
        fx,
        al_tail(r0),
        xa_obj_wasm_if(int64_t{64}, al_head(r0))
      );
      return al_cons(xa_obj_wasm_end(al_head(r1)), al_tail(r1));
    } else {
      const auto r0 = xa_be_wasm_push_br_cond(c0, nullptr, fx, mc, acc);
      const auto r1 = xa_be_wasm_br_arm(
        bt,
        bi,
        int64_t{1},
        fx,
        al_tail(r0),
        xa_obj_wasm_if(int64_t{64}, al_head(r0))
      );
      const auto r2 = xa_be_wasm_br_arm(bf, bi, int64_t{1}, fx, al_tail(r1), xa_obj_wasm_else(al_head(r1)));
      const auto a1 = xa_obj_wasm_end(al_head(r2));
      return al_cons(al_if((al_truthy(tf) || al_truthy(ff)), [&]() { return a1; }, [&]() { return xa_obj_wasm_unreachable(a1); }), al_tail(r2));
    }
  }
}

/// Lower `ret vals`: primary result, extra results into $mv globals, $mvn, frame pop, return.
[[nodiscard]] AlVal xa_be_wasm_emit_ret(auto vals, auto fx, auto mc, auto acc) {
  const auto res = al_get(fx, "res");
  const auto r0 = [&]() -> AlVal {
    if (al_is_null(res)) {
      return al_cons(acc, mc);
    } else if (al_is_null(vals)) {
      return al_cons(xa_be_wasm_conv(int64_t{126}, al_head(res), xa_obj_wasm_i64_const(int64_t{7}, acc)), mc);
    } else {
      return xa_be_wasm_op(al_head(vals), al_head(res), nullptr, fx, mc, acc);
    }
  }();
  const auto r1 = xa_be_wasm_ret_extra(
    al_if(al_is_null(vals), [&]() { return nullptr; }, [&]() { return al_tail(vals); }),
    int64_t{1},
    fx,
    al_tail(r0),
    al_head(r0)
  );
  const auto cnt = al_if(al_is_null(vals), [&]() { return int64_t{1}; }, [&]() { return xa_list_len(vals); });
  const auto skip_mvn = al_and(
    (cnt == int64_t{1}),
    [&]() -> AlVal {
      return al_or(
        al_is_null(res),
        [&]() -> AlVal {
          return al_or(
            (al_head(res) == int64_t{124}),
            [&]() -> AlVal {
              return al_or(
                (al_head(res) == int64_t{125}),
                [&]() -> AlVal {
                  return al_or(
                    al_get(fx, "sv-nomv"),
                    [&]() -> AlVal {
                      return (!(al_truthy(al_get(fx, "mvn-obs"))));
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
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(al_get(fx, "framed")) &&
      (!(al_truthy(al_get(fx, "ssp-only")))) &&
      (cnt == int64_t{1}) &&
      (!al_truthy(skip_mvn)) &&
      al_truthy(xa_be_wasm_outlined_frame_p(fx, al_tail(r1)))) {
      return xa_be_wasm_fn_info("__wasm_epi1", al_tail(r1));
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(e1)) {
    return al_cons(xa_obj_wasm_return(xa_obj_wasm_call(al_nth(int64_t{0}, e1), al_head(r1))), al_tail(r1));
  } else if (al_truthy(skip_mvn)) {
    return al_cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, al_tail(r1), al_head(r1))), al_tail(r1));
  } else {
    return al_cons([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r1);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(cnt, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_epi(fx, al_tail(r1), _x_th_3);
      return xa_obj_wasm_return(_x_th_4);
    }(), al_tail(r1));
  }
}

/// Store extra results into $mv_k (as raw 64-bit words).
[[nodiscard]] AlVal xa_be_wasm_ret_extra(auto vals, auto k, auto fx, auto mc, auto acc) {
  if (al_is_null(vals) || (k > int64_t{7})) {
    return al_cons(acc, mc);
  } else {
    const auto vt = xa_be_wasm_vt(xa_be_wasm_opty(al_head(vals), fx));
    const auto r = xa_be_wasm_op(
      al_head(vals),
      ((vt == int64_t{124}) ? int64_t{124} : int64_t{126}),
      nullptr,
      fx,
      mc,
      acc
    );
    const auto a1 = xa_obj_wasm_global_set(
      xa_be_wasm_g_mv(k),
      al_if((vt == int64_t{124}), [&]() { return al_cons(int64_t{189}, al_head(r)); }, [&]() { return al_head(r); })
    );
    return xa_be_wasm_ret_extra(al_tail(vals), al_fx_add(k, int64_t{1}), fx, al_tail(r), a1);
  }
}

/// After a non-tail call left a primary result of valtype pvt, convert it to this function's result and return.
[[nodiscard]] AlVal xa_be_wasm_ret_after_call(auto pvt, auto fx, auto mc, auto acc) {
  const auto res = al_get(fx, "res");
  const auto a1 = [&]() -> AlVal {
    if (al_is_null(res)) {
      if (al_is_null(pvt)) {
        return acc;
      } else {
        return xa_obj_wasm_drop(acc);
      }
    } else if (al_is_null(pvt)) {
      return xa_be_wasm_conv(int64_t{126}, al_head(res), xa_obj_wasm_i64_const(int64_t{7}, acc));
    } else {
      return xa_be_wasm_conv(pvt, al_head(res), acc);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = a1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_epi(fx, mc, _x_th_1);
  return xa_obj_wasm_return(_x_th_2);
}

/// Retguard code for a tailcall attribute list (0 = MV truncation only, nil = none).
[[nodiscard]] AlVal xa_be_wasm_retguard(auto attrs) {
  return xa_be_a64_retguard_code(attrs);
}

/// Tail call f: `return_call`, or `call` + `return` under --wasm-no-tail-call (hosts without the tail-call proposal).
[[nodiscard]] AlVal xa_be_wasm_rcall(auto f, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-tail-call"))) {
    return xa_obj_wasm_return(xa_obj_wasm_call(f, acc));
  } else {
    return xa_obj_wasm_return_call(f, acc);
  }
}

/// Tail call through the closure table at type ty: `return_call_indirect`, or `call_indirect` + `return`.
[[nodiscard]] AlVal xa_be_wasm_ricall(auto ty, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "no-tail-call"))) {
    return xa_obj_wasm_return(xa_obj_wasm_call_indirect(ty, acc));
  } else {
    return xa_obj_wasm_return_call_indirect(ty, acc);
  }
}

/// Lower tailcall / tailcall.u: wasm `return_call` (call + return under --wasm-no-tail-call) when result types
/// match, O(1) guarded tailcall when `tg` is set and tail calls are enabled, else call + return.
[[nodiscard]] AlVal xa_be_wasm_emit_tailcall(auto tm, auto fx, auto mc, auto acc) {
  const auto args = xa_air_term_args(tm);
  const auto nm = xa_air_v_callee_name(args);
  const auto info = xa_be_wasm_fn_info(nm, mc);
  (void)([&]() -> AlVal {
    if (al_is_null(info)) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: tail call to unknown function ", al_str(nm))));
    } else {
      return true;
    }
  }());
  const auto res = al_get(fx, "res");
  const auto same = al_equal(res, xa_be_wasm_info_rvts(info));
  const auto tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
  const auto non_var = (!(al_truthy(xa_be_wasm_variadic_p(nm, mc))));
  if (al_truthy(same) && al_is_null(tg) && al_truthy(non_var)) {
    const auto r = xa_be_wasm_ops(al_tail(args), xa_be_wasm_info_pvts(info), fx, mc, acc);
    if (al_truthy(xa_be_wasm_o(al_tail(r), "no-tail-call"))) {
      return al_cons([&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_head(r);
        [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_call(al_nth(int64_t{0}, info), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_epi(fx, al_tail(r), _x_th_2);
        return xa_obj_wasm_return(_x_th_3);
      }(), al_tail(r));
    } else {
      return al_cons(xa_obj_wasm_return_call(
        al_nth(int64_t{0}, info),
        xa_be_wasm_epi(fx, al_tail(r), al_head(r))
      ), al_tail(r));
    }
  } else if (al_truthy(same) &&
    (!al_is_null(tg)) &&
    al_truthy(non_var) &&
    (!(al_truthy(xa_be_wasm_o(mc, "no-tail-call")))) &&
    al_equal(res, al_list(int64_t{126})) &&
    al_truthy(xa_be_wasm_has_tg_p(mc))) {
    const auto a0 = xa_be_wasm_asm(
      acc,
      gget(xa_be_wasm_g_tg_ssp()),
      xa_be_wasm_tg_after_ssp(fx),
      op(int64_t{81}),
      if_(int64_t{64})
    );
    const auto r1 = xa_be_wasm_ops(al_tail(args), xa_be_wasm_info_pvts(info), fx, mc, a0);
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r1);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_epi(fx, al_tail(r1), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_tg_upd(tg, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_return_call(al_nth(int64_t{0}, info), _x_th_3);
      return xa_obj_wasm_end(_x_th_4);
    }();
    const auto r2 = xa_be_wasm_ops(al_tail(args), xa_be_wasm_info_pvts(info), fx, al_tail(r1), a1);
    const auto a2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r2);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_epi(fx, al_tail(r2), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_tg_owner_enter(tg, fx, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_call(al_nth(int64_t{0}, info), _x_th_3);
      return xa_be_wasm_tg_owner_exit(fx, al_tail(r2), _x_th_4);
    }();
    return al_cons(a2, al_tail(r2));
  } else {
    const auto cr = xa_be_wasm_emit_call_core(nm, al_tail(args), fx, mc, acc);
    return al_cons(xa_be_wasm_guard_ret(
      tg,
      al_nth(int64_t{2}, cr),
      fx,
      al_nth(int64_t{1}, cr),
      xa_be_wasm_call_legacy(info, al_nth(int64_t{0}, cr))
    ), al_nth(int64_t{1}, cr));
  }
}

/// Apply an optional return guard to the call result on the stack, then return it.
[[nodiscard]] AlVal xa_be_wasm_guard_ret(auto tg, auto pvt, auto fx, auto mc, auto acc) {
  if (al_is_null(tg) || al_is_null(pvt)) {
    return xa_be_wasm_ret_after_call(pvt, fx, mc, acc);
  } else {
    const auto a1 = [&]() -> AlVal {
      if (tg == int64_t{0}) {
        return acc;
      } else {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_conv(pvt, int64_t{126}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(tg, _x_th_2);
        return xa_obj_wasm_call(
          al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_wasm_retguard", mc)),
          _x_th_3
        );
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i32_const(int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _x_th_2);
    return xa_be_wasm_ret_after_call(
      al_if((tg == int64_t{0}), [&]() { return pvt; }, [&]() { return int64_t{126}; }),
      fx,
      mc,
      _x_th_3
    );
  }
}

/// Stage a tail-call handoff. The thunk consumes this buffer before the next safepoint.
[[nodiscard]] AlVal xa_be_wasm_stage_tail(auto args, auto j, auto fx, auto mc, auto acc) {
  if (al_is_null(args)) {
    return al_cons(acc, mc);
  } else {
    const auto a0 = xa_be_wasm_addr32("rt_wasm_tail_argv", (int64_t{8} * j), acc);
    const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, a0);
    return xa_be_wasm_stage_tail(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      fx,
      al_tail(r),
      xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, al_head(r))
    );
  }
}

/// Lower tailcall.clo: true `return_call_indirect` (including O(1) guarded chains), or guarded call + return.
[[nodiscard]] AlVal xa_be_wasm_emit_tailcall_clo(auto tm, auto fx, auto mc, auto acc) {
  const auto args = xa_air_term_args(tm);
  const auto cargs = al_tail(args);
  const auto tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
  const auto argc = xa_list_len(cargs);
  const auto can_tc = ((!(al_truthy(xa_be_wasm_o(mc, "no-tail-call")))) &&
    (argc <= int64_t{1024}) &&
    al_equal(al_get(fx, "res"), al_list(int64_t{126})));
  const auto tail_p = al_and(can_tc, [&]() -> AlVal { return al_is_null(tg); });
  const auto tg_tc = al_and(
    can_tc,
    [&]() -> AlVal {
      return al_and((!al_is_null(tg)), [&]() -> AlVal { return xa_be_wasm_has_tg_p(mc); });
    }
  );
  const auto r1 = al_if((al_truthy(tail_p) || al_truthy(tg_tc)), [&]() { return xa_be_wasm_stage_tail(cargs, int64_t{0}, fx, mc, acc); }, [&]() { return xa_be_wasm_stage(cargs, int64_t{0}, fx, mc, acc); });
  const auto r2 = xa_be_wasm_clo_callee(
    al_head(args),
    argc,
    al_or(tail_p, [&]() -> AlVal { return tg_tc; }),
    fx,
    al_tail(r1),
    al_head(r1)
  );
  if (al_truthy(tail_p)) {
    return al_cons(xa_be_wasm_ricall(
      xa_be_wasm_clo_type(),
      al_tail(r2),
      xa_be_wasm_epi(fx, al_tail(r2), al_head(r2))
    ), al_tail(r2));
  } else if (al_truthy(tg_tc)) {
    const auto ta = al_get(fx, "ta");
    const auto ti2 = al_get(fx, "ti2");
    const auto cty = xa_be_wasm_clo_type();
    return al_cons(xa_be_wasm_asm(
      al_head(r2),
      lset(ti2),
      op(int64_t{26}),
      op(int64_t{26}),
      op(int64_t{26}),
      xa_be_wasm_epi(fx, al_tail(r2)),
      gget(xa_be_wasm_g_tg_ssp()),
      gget(xa_be_wasm_g_ssp()),
      op(int64_t{81}),
      if_(int64_t{64}),
      xa_be_wasm_tg_upd(tg),
      lget(ta),
      xa_be_wasm_addr32("rt_wasm_tail_argv", int64_t{0}),
      i32(argc),
      lget(ti2),
      xa_obj_wasm_return_call_indirect(cty),
      end(),
      xa_be_wasm_tg_owner_enter(tg, fx),
      lget(ta),
      xa_be_wasm_addr32("rt_wasm_tail_argv", int64_t{0}),
      i32(argc),
      lget(ti2),
      xa_obj_wasm_call_indirect(cty),
      xa_be_wasm_tg_owner_exit(fx, al_tail(r2))
    ), al_tail(r2));
  } else {
    return al_cons(xa_be_wasm_guard_ret(
      tg,
      int64_t{126},
      fx,
      al_tail(r2),
      xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), al_head(r2))
    ), al_tail(r2));
  }
}

/// Map a trap kind to its runtime error routine.
[[nodiscard]] AlVal xa_be_wasm_trap_fn(auto kind) {
  if (al_equal(kind, "user_str")) {
    return "rt_wasm_error_str";
  } else {
    return xa_be_a64_trap_label(kind);
  }
}

/// Lower a block's terminator at the outer level of its structured body.
[[nodiscard]] AlVal xa_be_wasm_lower_term(auto tm, auto bi, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_term_op(tm));
  const auto args = xa_air_term_args(tm);
  if (al_equal(op, "jump")) {
    return xa_be_wasm_edge(al_head(args), bi, int64_t{0}, fx, mc, acc);
  } else if (al_equal(op, "br")) {
    return xa_be_wasm_emit_br(args, bi, fx, mc, acc);
  } else if (al_equal(op, "switch")) {
    return xa_be_wasm_emit_switch(args, bi, int64_t{0}, fx, mc, acc);
  } else if (al_equal(op, "ret")) {
    const auto res = al_get(fx, "res");
    if (!al_is_pair(al_tail(res))) {
      return xa_be_wasm_emit_ret(args, fx, mc, acc);
    } else {
      const auto r = xa_be_wasm_ops(args, res, fx, mc, acc);
      return al_cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, al_tail(r), al_head(r))), al_tail(r));
    }
  } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
    return xa_be_wasm_emit_tailcall(tm, fx, mc, acc);
  } else if (al_equal(op, "tailcall.rt")) {
    return xa_be_wasm_emit_tailcall(tm, fx, mc, acc);
  } else if (al_equal(op, "tailcall.clo")) {
    return xa_be_wasm_emit_tailcall_clo(tm, fx, mc, acc);
  } else if (al_equal(op, "trap")) {
    const auto kind = al_str(xa_air_v_op_arg1(al_head(args)));
    if (al_equal(kind, "user")) {
      const auto targs = al_tail(args);
      const auto r = xa_be_wasm_stage(targs, int64_t{0}, fx, mc, acc);
      return al_cons([&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_head(r);
        [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(xa_list_len(targs), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_argv32(fx, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{173}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_call(
          al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_b_error", al_tail(r))),
          _x_th_4
        );
        return xa_obj_wasm_unreachable(_x_th_5);
      }(), al_tail(r));
    } else {
      const auto fnm = xa_be_wasm_trap_fn(kind);
      const auto info = xa_be_wasm_fn_info(fnm, mc);
      (void)([&]() -> AlVal {
        if (al_is_null(info)) {
          throw std::runtime_error(al_str(al_cat("unsupported on wasm32: trap stub ", fnm)));
        } else {
          return true;
        }
      }());
      const auto np = xa_list_len(al_nth(int64_t{1}, info));
      const auto r = xa_be_wasm_ops(
        xa_be_wasm_take_pad(al_tail(args), np, nullptr),
        xa_be_wasm_info_pvts(info),
        fx,
        mc,
        acc
      );
      const auto a1 = xa_obj_wasm_call(al_nth(int64_t{0}, info), al_head(r));
      const auto a2 = al_if(al_is_null(xa_be_wasm_info_rvt(info)), [&]() { return a1; }, [&]() { return xa_obj_wasm_drop(a1); });
      return al_cons(xa_obj_wasm_unreachable(a2), al_tail(r));
    }
  } else if (al_equal(op, "unreachable")) {
    return al_cons(xa_obj_wasm_unreachable(xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_err_type", mc)), acc)), mc);
  } else {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: AIR terminator ", op)));
  }
}

/// True when a switch edge `bref` has no edge args and a direct Wasm label depth (forward incl. `bi + 1`, or structured loop).
// local
[[nodiscard]] AlVal xa_be_wasm_sw_direct_p(auto bref, auto bi, auto fx) {
  const auto j = xa_be_wasm_edge_idx(bref, fx);
  return (al_is_null(xa_air_v_op_arg2(bref)) &&
    ((j > bi) || ((!(al_is_null(al_get(fx, "lstack")))) && (j <= bi))));
}

/// Compute the Wasm branch depth of direct switch edge `bref` from block `bi` at extra nesting `d`.
// local
[[nodiscard]] AlVal xa_be_wasm_sw_depth(auto bref, auto bi, auto d, auto fx) {
  const auto j = xa_be_wasm_edge_idx(bref, fx);
  if (j <= bi) {
    return xa_be_wasm_scfg_depth(al_sym("loop"), j, d, al_get(fx, "lstack"));
  } else {
    return xa_be_wasm_fwd_depth(bi, j, d, fx);
  }
}

/// Scan switch arms for `br_table` eligibility: returns `(list km min-k max-k)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_sw_scan(auto arms, auto valp, auto bi, auto fx, auto km, auto lo, auto hi) {
  if (al_is_null(arms)) {
    if ((al_len(km) >= int64_t{4}) &&
      (!al_is_null(lo)) &&
      (!al_is_null(hi)) &&
      ((hi - lo) <= int64_t{255}) &&
      ((hi - lo) <= al_fx_mul(int64_t{3}, al_len(km)))) {
      return al_list(km, lo, hi);
    } else {
      return nullptr;
    }
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref = xa_air_v_op_arg2(arm);
    if (al_is_int(key) &&
      (!al_is_f64(key)) &&
      ((!al_truthy(valp)) || al_truthy(xa_be_a64_fixnum_fits(key))) &&
      al_truthy(xa_be_wasm_sw_direct_p(bref, bi, fx))) {
      const auto km2 = al_if(al_is_null(al_get(km, key)), [&]() { return al_put(km, key, bref); }, [&]() { return km; });
      const auto lo2 = al_if((al_is_null(lo) || (key < lo)), [&]() { return key; }, [&]() { return lo; });
      const auto hi2 = al_if((al_is_null(hi) || (key > hi)), [&]() { return key; }, [&]() { return hi; });
      return xa_be_wasm_sw_scan(al_tail(arms), valp, bi, fx, km2, lo2, hi2);
    } else {
      return nullptr;
    }
  }
}

/// Build dense `br_table` depth list for keys `k .. hi` in order, using `def-d` for gaps.
// local
[[nodiscard]] AlVal xa_be_wasm_sw_depths(auto k, auto hi, auto km, auto bi, auto d2, auto def_d, auto fx, auto acc) {
  if (k > hi) {
    return al_reverse(acc);
  } else {
    const auto bref = al_get(km, k);
    const auto dp = al_if(al_is_null(bref), [&]() { return def_d; }, [&]() { return xa_be_wasm_sw_depth(bref, bi, d2, fx); });
    return xa_be_wasm_sw_depths((k + int64_t{1}), hi, km, bi, d2, def_d, fx, al_cons(dp, acc));
  }
}

/// Emit O(1) `br_table` dispatch for dense integer or tagged-fixnum `switch` (using `i64.rotr 3` for `val` tags).
// local
[[nodiscard]] AlVal xa_be_wasm_sw_emit_table(auto scrut, auto valp, auto plan, auto dflt, auto bi, auto d, auto fx, auto mc, auto acc) {
  const auto km = al_nth(int64_t{0}, plan);
  const auto lo = al_nth(int64_t{1}, plan);
  const auto hi = al_nth(int64_t{2}, plan);
  const auto span = (hi - lo);
  const auto dir_def = xa_be_wasm_sw_direct_p(dflt, bi, fx);
  const auto d2 = al_if(al_truthy(dir_def), [&]() { return d; }, [&]() { return al_fx_add(d, int64_t{1}); });
  const auto def_d = al_if(al_truthy(dir_def), [&]() { return xa_be_wasm_sw_depth(dflt, bi, d, fx); }, [&]() { return int64_t{0}; });
  const auto depths = xa_be_wasm_sw_depths(lo, hi, km, bi, d2, def_d, fx, nullptr);
  const auto ta = al_get(fx, "ta");
  const auto a0 = al_if(al_truthy(dir_def), [&]() { return acc; }, [&]() { return xa_obj_wasm_block(int64_t{64}, acc); });
  const auto r0 = xa_be_wasm_op(scrut, int64_t{126}, nullptr, fx, mc, a0);
  const auto base = al_if(al_truthy(valp), [&]() { return (lo * int64_t{8}); }, [&]() { return lo; });
  const auto a1 = al_if((base == int64_t{0}), [&]() { return al_head(r0); }, [&]() { return al_cons(int64_t{125}, xa_obj_wasm_i64_const(base, al_head(r0))); });
  const auto a2 = al_if(al_truthy(valp), [&]() { return al_cons(int64_t{138}, xa_obj_wasm_i64_const(int64_t{3}, a1)); }, [&]() { return a1; });
  const auto a3 = xa_be_wasm_asm(
    a2,
    ltee(ta),
    i64(span),
    op(int64_t{86}),
    xa_obj_wasm_br_if(def_d),
    lget(ta),
    op(int64_t{167}),
    xa_obj_wasm_br_table(depths, def_d)
  );
  if (al_truthy(dir_def)) {
    return al_cons(a3, al_tail(r0));
  } else {
    return xa_be_wasm_edge(dflt, bi, d, fx, al_tail(r0), xa_obj_wasm_end(a3));
  }
}

/// Lower `switch scrut arm... default`: O(1) `br_table` for dense integer/fixnum tables, else compare chain.
[[nodiscard]] AlVal xa_be_wasm_emit_switch(auto args, auto bi, auto d, auto fx, auto mc, auto acc) {
  const auto scrut = al_head(args);
  const auto rev_rest = al_reverse(al_tail(args));
  const auto dflt = al_head(rev_rest);
  const auto arms = al_reverse(al_tail(rev_rest));
  const auto valp = al_equal(xa_be_wasm_opty(scrut, fx), "val");
  const auto plan = xa_be_wasm_sw_scan(arms, valp, bi, fx, AlMap{}, nullptr, nullptr);
  if (!al_is_null(plan)) {
    return xa_be_wasm_sw_emit_table(scrut, valp, plan, dflt, bi, d, fx, mc, acc);
  } else {
    return xa_be_wasm_switch_arms(scrut, valp, arms, dflt, bi, d, fx, mc, acc);
  }
}

/// Emit each switch arm test (direct `br_if` when arm has no edge args), then the default edge.
[[nodiscard]] AlVal xa_be_wasm_switch_arms(auto scrut, auto valp, auto arms, auto dflt, auto bi, auto d, auto fx, auto mc, auto acc) {
  if (al_is_null(arms)) {
    return xa_be_wasm_edge(dflt, bi, d, fx, mc, acc);
  } else {
    const auto arm = al_head(arms);
    const auto key = xa_air_v_op_arg1(arm);
    const auto bref = xa_air_v_op_arg2(arm);
    const auto r0 = xa_be_wasm_op(scrut, int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = [&]() -> AlVal {
      if (al_is_str(key)) {
        return xa_be_wasm_sym_const(key, al_tail(r0), al_head(r0));
      } else if (al_truthy(valp)) {
        return xa_be_wasm_int_val(key, al_tail(r0), al_head(r0));
      } else {
        return al_cons(xa_obj_wasm_i64_const(key, al_head(r0)), al_tail(r0));
      }
    }();
    if (al_truthy(xa_be_wasm_brif_p(bref, bi, fx))) {
      return xa_be_wasm_switch_arms(
        scrut,
        valp,
        al_tail(arms),
        dflt,
        bi,
        d,
        fx,
        al_tail(r1),
        xa_be_wasm_brif(bref, bi, d, fx, al_cons(int64_t{81}, al_head(r1)))
      );
    } else {
      const auto r2 = xa_be_wasm_edge(
        bref,
        bi,
        al_fx_add(d, int64_t{1}),
        fx,
        al_tail(r1),
        xa_obj_wasm_if(int64_t{64}, al_cons(int64_t{81}, al_head(r1)))
      );
      return xa_be_wasm_switch_arms(
        scrut,
        valp,
        al_tail(arms),
        dflt,
        bi,
        d,
        fx,
        al_tail(r2),
        xa_obj_wasm_end(al_head(r2))
      );
    }
  }
}

/// Ops the lowering dispatcher implements (used by the fail-closed pre-scan).
[[nodiscard]] AlVal xa_be_wasm_op_supported_p(auto op) {
  return al_or(
    al_equal(op, "h.const"),
    [&]() -> AlVal {
      return al_or(
        al_equal(op, "h.refine"),
        [&]() -> AlVal {
          return al_or(
            al_equal(op, "h.clo.new"),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "h.arena.enter"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(op, "h.arena.exit"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(op, "h.mv.call"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(op, "call"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(op, "call.u"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(op, "call.rt"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(op, "call.clo"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(op, "call.ext"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(op, "call.ext.raw"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(op, "v.load"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(op, "v.store"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(op, "v.zeroupper"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                xa_be_wasm_simd_op_p(op),
                                                                [&]() -> AlVal {
                                                                  return ((al_len(op) >= int64_t{2}) &&
                                                                    al_equal(al_sub(op, int64_t{0}, int64_t{2}), "l.") &&
                                                                    (!al_is_null(xa_air_op_info(op))) &&
                                                                    (!(al_equal(op, "l.alloca.dyn"))) &&
                                                                    (!(al_equal(op, "l.load.vol"))) &&
                                                                    (!(al_equal(op, "l.store.vol"))) &&
                                                                    (!(al_equal(op, "l.isa"))));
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

/// Return an "unsupported on wasm32" message for the first unsupported construct of a function, or nil.
[[nodiscard]] AlVal xa_be_wasm_fn_unsup(auto fn, auto mc) {
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_wasm_unsup_blks(blks, int64_t{0}, xa_air_v_nblks(blks), mc);
}

/// Scan blocks for unsupported constructs.
[[nodiscard]] AlVal xa_be_wasm_unsup_blks(auto blks, auto i, auto n, auto mc) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto m1 = xa_be_wasm_unsup_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), mc);
    if (!al_is_null(m1)) {
      return m1;
    } else {
      const auto m2 = xa_be_wasm_unsup_term(xa_air_blk_term(b), mc);
      if (!al_is_null(m2)) {
        return m2;
      } else {
        return xa_be_wasm_unsup_blks(blks, al_fx_add(i, int64_t{1}), n, mc);
      }
    }
  }
}

/// Format a user-facing reason for calling a native-only runtime routine on wasm32.
[[nodiscard]] AlVal xa_be_wasm_unsup_rt_msg(auto nm, auto kind) {
  if (al_equal(nm, "rt_b_xa_try")) {
    return "xa-try";
  } else {
    return al_cat(kind, " to native-only routine ", al_str(nm));
  }
}

/// Scan instructions for unsupported constructs.
[[nodiscard]] AlVal xa_be_wasm_unsup_insts(auto insts, auto i, auto n, auto mc) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto m = [&]() -> AlVal {
      if (!al_truthy(xa_be_wasm_op_supported_p(op))) {
        return al_cat("AIR-L op ", op);
      } else if (al_truthy(xa_be_wasm_vop_p(op)) &&
        (!(al_equal(op, "v.zeroupper"))) &&
        al_truthy(xa_be_wasm_o(mc, "no-simd"))) {
        return al_cat("SIMD op ", op, " under --wasm-no-simd");
      } else if (al_truthy(xa_be_wasm_vop_p(op)) &&
        al_truthy(xa_be_wasm_v_wide_p(op, args, xa_air_inst_dsts(ins)))) {
        return al_cat(op, " of a vector that is not 128 bits wide");
      } else if (al_equal(op, "l.fence") && al_truthy(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins)))) {
        return "native hardware I/O fence";
      } else if (al_equal(op, "call.ext.raw")) {
        return al_cat("native-only call.ext.raw ", al_str(xa_air_v_op_arg1(al_head(args))));
      } else if (al_equal(op, "call.ext")) {
        const auto s = al_str(xa_air_v_op_arg1(al_head(args)));
        const auto imp = al_get(al_get(mc, "imports"), s);
        if (al_is_null(imp) ||
          (!(xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{0})) ||
          (!(xa_list_len(al_tail(al_tail(args))) == xa_list_len(al_nth(int64_t{1}, imp))))) {
          return al_cat("undeclared or mismatched host import ", s);
        } else {
          return nullptr;
        }
      } else if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        const auto nm = xa_air_v_callee_name(args);
        if (al_is_null(xa_be_wasm_fn_info(nm, mc))) {
          return xa_be_wasm_unsup_rt_msg(nm, "call");
        } else {
          return nullptr;
        }
      } else if (al_equal(op, "l.sym.addr")) {
        const auto s = al_str(xa_air_v_op_arg1(al_head(args)));
        if (al_is_null(xa_be_wasm_code_lbl_name(s, mc)) &&
          (!(al_truthy(xa_be_wasm_data_lbl_known_p(s, mc))))) {
          return al_cat("address of native-only symbol ", s);
        } else {
          return nullptr;
        }
      } else if (al_equal(op, "h.clo.new") && al_is_null(al_tail(args))) {
        if (al_is_null(xa_be_x64_clo_lbl(xa_air_v_callee_name(args), al_get(mc, "flm-any")))) {
          return al_cat("closure of ", xa_air_v_callee_name(args));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(m)) {
      return m;
    } else {
      return xa_be_wasm_unsup_insts(insts, al_fx_add(i, int64_t{1}), n, mc);
    }
  }
}

/// Scan a terminator for unsupported constructs.
[[nodiscard]] AlVal xa_be_wasm_unsup_term(auto tm, auto mc) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "ret") ||
      al_equal(op, "unreachable") ||
      al_equal(op, "tailcall.clo")) {
      return nullptr;
    } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto nm = xa_air_v_callee_name(args);
      if (al_is_null(xa_be_wasm_fn_info(nm, mc))) {
        return xa_be_wasm_unsup_rt_msg(nm, "tail call");
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "trap")) {
      const auto kind = al_str(xa_air_v_op_arg1(al_head(args)));
      if (al_equal(kind, "user") ||
        (!(al_is_null(xa_be_wasm_fn_info(xa_be_wasm_trap_fn(kind), mc))))) {
        return nullptr;
      } else {
        return al_cat("trap stub ", xa_be_wasm_trap_fn(kind));
      }
    } else {
      return al_cat("AIR terminator ", op);
    }
  }
}

/// Is `s` a data label the image will define (runtime/user data, cmod-interned labels, or wasm pseudo labels)?
[[nodiscard]] AlVal xa_be_wasm_data_lbl_known_p(auto s, auto mc) {
  return (!(al_is_null(al_get(al_get(mc, "data-lbls"), s))));
}

/// Assign wasm locals: params first, then block params and instruction destinations, returning (loc lvt next ltypes-rev).
[[nodiscard]] AlVal xa_be_wasm_assign_locals(auto blks, auto i, auto n, auto loc, auto lvt, auto next, auto lts) {
  if (i >= n) {
    return al_list(loc, lvt, next, lts);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto r1 = al_if((i == int64_t{0}), [&]() { return al_list(loc, lvt, next, lts); }, [&]() { return xa_be_wasm_assign_params(xa_air_blk_params(b), loc, lvt, next, lts); });
    const auto insts = xa_air_blk_insts(b);
    const auto r2 = xa_be_wasm_assign_dsts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      al_nth(int64_t{0}, r1),
      al_nth(int64_t{1}, r1),
      al_nth(int64_t{2}, r1),
      al_nth(int64_t{3}, r1)
    );
    return xa_be_wasm_assign_locals(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_nth(int64_t{0}, r2),
      al_nth(int64_t{1}, r2),
      al_nth(int64_t{2}, r2),
      al_nth(int64_t{3}, r2)
    );
  }
}

/// Assign locals to block parameters.
[[nodiscard]] AlVal xa_be_wasm_assign_params(auto ps, auto loc, auto lvt, auto next, auto lts) {
  if (al_is_null(ps)) {
    return al_list(loc, lvt, next, lts);
  } else {
    const auto nm = xa_air_v_param_name(al_head(ps));
    const auto vt = xa_be_wasm_vt(xa_air_v_param_type(al_head(ps)));
    if (!(al_is_null(al_get(loc, nm)))) {
      return xa_be_wasm_assign_params(al_tail(ps), loc, lvt, next, lts);
    } else {
      return xa_be_wasm_assign_params(
        al_tail(ps),
        al_put(loc, nm, next),
        al_put(lvt, nm, vt),
        al_fx_add(next, int64_t{1}),
        al_cons(vt, lts)
      );
    }
  }
}

/// Assign locals to instruction destinations of a block.
[[nodiscard]] AlVal xa_be_wasm_assign_dsts(auto insts, auto i, auto n, auto loc, auto lvt, auto next, auto lts) {
  if (i >= n) {
    return al_list(loc, lvt, next, lts);
  } else {
    const auto r = xa_be_wasm_assign_dlist(
      xa_air_inst_dsts(xa_air_v_inst_at(insts, i)),
      loc,
      lvt,
      next,
      lts
    );
    return xa_be_wasm_assign_dsts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Assign locals to one destination list.
[[nodiscard]] AlVal xa_be_wasm_assign_dlist(auto ds, auto loc, auto lvt, auto next, auto lts) {
  if (al_is_null(ds)) {
    return al_list(loc, lvt, next, lts);
  } else {
    const auto nm = xa_air_v_dst_name(al_head(ds));
    const auto vt = xa_be_wasm_vt(xa_air_v_param_type(al_head(ds)));
    if (!(al_is_null(al_get(loc, nm)))) {
      return xa_be_wasm_assign_dlist(al_tail(ds), loc, lvt, next, lts);
    } else {
      return xa_be_wasm_assign_dlist(
        al_tail(ds),
        al_put(loc, nm, next),
        al_put(lvt, nm, vt),
        al_fx_add(next, int64_t{1}),
        al_cons(vt, lts)
      );
    }
  }
}

/// Seed param locals (function params, aliased by the entry block's parameter names).
[[nodiscard]] AlVal xa_be_wasm_seed_params(auto fps, auto eps, auto i, auto loc, auto lvt) {
  if (al_is_null(fps)) {
    return al_cons(loc, lvt);
  } else {
    const auto vt = xa_be_wasm_vt(xa_air_v_param_type(al_head(fps)));
    const auto l1 = al_put(loc, xa_air_v_param_name(al_head(fps)), i);
    const auto v1 = al_put(lvt, xa_air_v_param_name(al_head(fps)), vt);
    const auto l2 = al_if(al_is_pair(eps), [&]() { return al_put(l1, xa_air_v_param_name(al_head(eps)), i); }, [&]() { return l1; });
    const auto v2 = al_if(al_is_pair(eps), [&]() { return al_put(v1, xa_air_v_param_name(al_head(eps)), vt); }, [&]() { return v1; });
    return xa_be_wasm_seed_params(
      al_tail(fps),
      al_if(al_is_pair(eps), [&]() { return al_tail(eps); }, [&]() { return nullptr; }),
      al_fx_add(i, int64_t{1}),
      l2,
      v2
    );
  }
}

/// Peak stage-slot need of one instruction.
[[nodiscard]] AlVal xa_be_wasm_inst_stage(auto ins, auto mc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return al_fx_sub(xa_list_len(args), int64_t{1});
  } else if (al_equal(op, "call.rt") || al_equal(op, "call") || al_equal(op, "call.u")) {
    if (al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc))) {
      return al_fx_sub(xa_list_len(args), int64_t{1});
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "h.arena.exit")) {
    if (xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1}) {
      return xa_list_len(args);
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Peak stage-slot need of a terminator.
[[nodiscard]] AlVal xa_be_wasm_term_stage(auto tm, auto mc) {
  if (al_is_null(tm)) {
    return int64_t{0};
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    if (al_equal(op, "tailcall.clo")) {
      return al_fx_sub(xa_list_len(args), int64_t{1});
    } else if (al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
      if (al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc))) {
        return al_fx_sub(xa_list_len(args), int64_t{1});
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "trap") && al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")) {
      return al_fx_sub(xa_list_len(args), int64_t{1});
    } else {
      return int64_t{0};
    }
  }
}

/// True when terminator `tm` lowers to a Wasm `call`/`call_indirect` (not `return_call*`) that keeps the caller's
/// engine frame live on the native stack (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, variadic
/// callee, or `tailcall.clo` with >1024 args / non-i64 return).
[[nodiscard]] AlVal xa_be_wasm_term_calls_p(auto tm, auto fn_res, auto mc) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto nm = xa_air_v_callee_name(xa_air_term_args(tm));
      const auto info = al_if(al_is_str(nm), [&]() { return xa_be_wasm_fn_info(nm, mc); }, [&]() { return nullptr; });
      const auto tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
      return (!((!(al_truthy(xa_be_wasm_o(mc, "no-tail-call")))) &&
        (!al_is_null(info)) &&
        al_is_null(tg) &&
        al_equal(fn_res, xa_be_wasm_info_rvts(info)) &&
        (!(al_truthy(xa_be_wasm_variadic_p(nm, mc))))));
    } else if (al_equal(op, "tailcall.clo")) {
      const auto args = xa_air_term_args(tm);
      const auto tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
      const auto argc = al_fx_sub(xa_list_len(args), int64_t{1});
      return al_or(
        xa_be_wasm_o(mc, "no-tail-call"),
        [&]() -> AlVal {
          return ((!al_is_null(tg)) ||
            (argc > int64_t{1024}) ||
            (!(al_equal(fn_res, al_list(int64_t{126})))));
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Scan a function for stage need, alloca offsets (16-byte aligned), fp.get use and non-tail calls:
/// (S R alloca-map fp-p calls-p).
[[nodiscard]] AlVal xa_be_wasm_scan_fn(auto blks, auto i, auto n, auto fn_res, auto mc, auto s, auto r, auto am, auto fpp, auto cp) {
  if (i >= n) {
    return al_list(s, r, am, fpp, cp);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto tm = xa_air_blk_term(b);
    const auto res = xa_be_wasm_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), mc, s, r, am, fpp, cp);
    const auto s2 = [&]() -> AlVal {
      const auto ts = xa_be_wasm_term_stage(tm, mc);
      if (ts > al_nth(int64_t{0}, res)) {
        return ts;
      } else {
        return al_nth(int64_t{0}, res);
      }
    }();
    const auto cp2 = al_or(
      al_nth(int64_t{4}, res),
      [&]() -> AlVal {
        return xa_be_wasm_term_calls_p(tm, fn_res, mc);
      }
    );
    return xa_be_wasm_scan_fn(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      fn_res,
      mc,
      s2,
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      al_nth(int64_t{3}, res),
      cp2
    );
  }
}

/// Shadow-stack bytes a function that makes calls reserves for its own engine frame: 10 bytes per wasm param or local
/// plus 128, 16-aligned. V8's baseline frames measure about 8.3 bytes per local, so the 960 KiB above the red zone
/// holds less recursion than V8's default 984 KiB stack, and deep Alien recursion raises the recoverable Stack overflow
/// error before the engine could raise an uncatchable RangeError that skips every export-c cleanup.
[[nodiscard]] AlVal xa_be_wasm_native_reserve(auto nvars) {
  return xa_be_wasm_align(al_fx_add(al_fx_mul(int64_t{10}, nvars), int64_t{128}), int64_t{16});
}

/// Scan blocks `i..n-1` of a `nogc` function for bounded-depth `nat-leaf` eligibility given already-proven `ok-callees`:
/// returns `(ok-p . tail-callees)`. Every non-tail call must target a noreturn trap, `rt_wasm_*`, or `ok-callees`.
// local
[[nodiscard]] AlVal xa_be_wasm_nl_blk_calls_ok_p(auto insts, auto i, auto n, auto ok_callees) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (!al_truthy(xa_be_a64_ev_call_op_p(op))) {
      return xa_be_wasm_nl_blk_calls_ok_p(insts, al_fx_add(i, int64_t{1}), n, ok_callees);
    } else {
      const auto nm = al_if((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
      if (al_is_str(nm) &&
        (((!al_is_null(ok_callees)) && (!(al_is_null(al_get(ok_callees, nm))))) ||
          (al_equal(op, "call.rt") &&
            (al_truthy(xa_be_a64_csp_ev_noreturn_p(nm)) ||
              ((al_len(nm) >= int64_t{8}) &&
                al_equal(al_sub(nm, int64_t{0}, int64_t{8}), "rt_wasm_") &&
                (!(al_equal(nm, "rt_wasm_retguard"))) &&
                (!(al_equal(nm, "rt_wasm_retguard_state")))))))) {
        return xa_be_wasm_nl_blk_calls_ok_p(insts, al_fx_add(i, int64_t{1}), n, ok_callees);
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan blocks `i..n-1` of a `nogc` function for `nat-leaf` eligibility: returns `(ok-p . tail-callees)`.
// local
[[nodiscard]] AlVal xa_be_wasm_nl_scan_blks(auto blks, auto i, auto n, auto known, auto ok_callees, auto ok, auto tc) {
  if ((!al_truthy(ok)) || (i >= n)) {
    return al_cons(ok, tc);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    if (!(al_truthy(xa_be_wasm_nl_blk_calls_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts), ok_callees)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto tm = xa_air_blk_term(b);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u") || al_equal(top, "tailcall.rt")) {
        const auto nm = xa_air_v_callee_name(xa_air_term_args(tm));
        if (!al_is_str(nm)) {
          return al_cons(nullptr, nullptr);
        } else if (al_equal(top, "tailcall.rt") && al_truthy(xa_be_a64_csp_ev_noreturn_p(nm))) {
          return xa_be_wasm_nl_scan_blks(blks, al_fx_add(i, int64_t{1}), n, known, ok_callees, ok, tc);
        } else if (!(al_is_null(al_get(known, nm)))) {
          return xa_be_wasm_nl_scan_blks(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            known,
            ok_callees,
            ok,
            al_cons(nm, tc)
          );
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "br.cond") ||
        al_equal(top, "switch") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable") ||
        al_equal(top, "ret") ||
        al_equal(top, "ret.u")) {
        return xa_be_wasm_nl_scan_blks(blks, al_fx_add(i, int64_t{1}), n, known, ok_callees, ok, tc);
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  }
}

/// Seed `nat-leaf` candidate map and reverse tail-call edges over all functions `fns` for one bounded-depth layer.
// local
[[nodiscard]] AlVal xa_be_wasm_nl_seed(auto fns, auto nogc, auto ok_callees, auto bad, auto rev) {
  if (al_is_null(fns)) {
    return al_cons(bad, rev);
  } else {
    const auto f = al_head(fns);
    const auto nm = xa_air_fn_name(f);
    if (al_is_null(al_get(nogc, nm))) {
      return xa_be_wasm_nl_seed(al_tail(fns), nogc, ok_callees, al_cons(nm, bad), rev);
    } else {
      const auto blks = xa_air_fn_blocks(f);
      const auto r = xa_be_wasm_nl_scan_blks(
        blks,
        int64_t{0},
        xa_air_v_nblks(blks),
        nogc,
        ok_callees,
        true,
        nullptr
      );
      if (al_truthy(al_head(r))) {
        return xa_be_wasm_nl_seed(
          al_tail(fns),
          nogc,
          ok_callees,
          bad,
          xa_be_wasm_gc_add_callers(al_tail(r), nm, rev)
        );
      } else {
        return xa_be_wasm_nl_seed(al_tail(fns), nogc, ok_callees, al_cons(nm, bad), rev);
      }
    }
  }
}

/// Compute one bounded-depth `nat-leaf` layer from already-proven lower-layer set `ok-callees`.
// local
[[nodiscard]] AlVal xa_be_wasm_nl_layer(auto fns, auto nogc, auto ok_callees) {
  const auto sd = xa_be_wasm_nl_seed(fns, nogc, ok_callees, nullptr, AlMap{});
  const auto bad_m = xa_be_wasm_gc_close(al_head(sd), al_tail(sd), AlMap{});
  return xa_be_wasm_gc_complement(fns, bad_m, AlMap{});
}

/// Compute the inter-procedural bounded-depth `nat-leaf` set: `nogc` functions executing in O(1) engine stack depth
/// (acyclic non-tail call DAG of depth <= 2, closed under tailcalls). Callers calling only `nat-leaf` need no stack guard.
[[nodiscard]] AlVal xa_be_wasm_nat_leaf_set(auto fns, auto nogc) {
  [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_nl_layer(fns, nogc, AlMap{});
  [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_nl_layer(fns, nogc, _x_th_1);
  return xa_be_wasm_nl_layer(fns, nogc, _x_th_2);
}

/// Scan instructions of one block (see xa-be-wasm-scan-fn).
[[nodiscard]] AlVal xa_be_wasm_scan_insts(auto insts, auto i, auto n, auto mc, auto s, auto r, auto am, auto fpp, auto cp) {
  if (i >= n) {
    return al_list(s, r, am, fpp, cp);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto st = xa_be_wasm_inst_stage(ins, mc);
    const auto s1 = al_if((st > s), [&]() { return st; }, [&]() { return s; });
    const auto alloca_p = al_equal(op, "l.alloca");
    const auto asz = [&]() -> AlVal {
      if (al_truthy(alloca_p)) {
        const auto a0 = al_head(xa_air_inst_args(ins));
        return xa_be_wasm_align(
          al_if(al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return int64_t{8}; }),
          int64_t{16}
        );
      } else {
        return int64_t{0};
      }
    }();
    const auto am1 = al_if(al_truthy(alloca_p), [&]() { return al_put(am, xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), r); }, [&]() { return am; });
    return xa_be_wasm_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      mc,
      s1,
      al_fx_add(r, asz),
      am1,
      al_or(fpp, [&]() -> AlVal { return al_equal(op, "l.fp.get"); }),
      al_or(cp, [&]() -> AlVal { return xa_be_a64_ev_call_op_p(op); })
    );
  }
}

/// Map block index -> parameter names (entry block uses its own parameter names, aliased to function params).
[[nodiscard]] AlVal xa_be_wasm_bparams(auto blks, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_wasm_bparams(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, i, xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, i)), nullptr))
    );
  }
}

/// Mark forward targets that need a label and backward targets that need a dispatcher case, excluding entry.
[[nodiscard]] AlVal xa_be_wasm_label_targets(auto succs, auto i, auto min_j, auto marks, auto back) {
  if (al_is_null(succs)) {
    return al_cons(marks, back);
  } else {
    const auto j = al_head(succs);
    if (j <= i) {
      return xa_be_wasm_label_targets(
        al_tail(succs),
        i,
        min_j,
        al_if((j == int64_t{0}), [&]() { return marks; }, [&]() { return al_put(marks, j, true); }),
        al_put(back, j, true)
      );
    } else if (j >= min_j) {
      return xa_be_wasm_label_targets(al_tail(succs), i, min_j, al_put(marks, j, true), back);
    } else {
      return xa_be_wasm_label_targets(al_tail(succs), i, min_j, marks, back);
    }
  }
}

/// Ignore normal fallthroughs and native 2-block loop bodies. An immediate successor of a switch can still be the target of a nested arm.
[[nodiscard]] AlVal xa_be_wasm_label_marks(auto blks, auto infos, auto nlb, auto i, auto n, auto layout) {
  if (i >= n) {
    return layout;
  } else if (!(al_is_null(al_get(nlb, i)))) {
    return xa_be_wasm_label_marks(blks, infos, nlb, al_fx_add(i, int64_t{1}), n, layout);
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto min_j = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "switch")), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return al_fx_add(i, int64_t{2}); });
    return xa_be_wasm_label_marks(
      blks,
      infos,
      nlb,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_wasm_label_targets(
        al_nth(int64_t{0}, al_get(infos, i)),
        i,
        min_j,
        al_head(layout),
        al_tail(layout)
      )
    );
  }
}

/// Map each block to the prefix count of used labels through its entry.
[[nodiscard]] AlVal xa_be_wasm_label_levels(auto marks, auto i, auto n, auto level, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto level1 = al_if(al_is_null(al_get(marks, i)), [&]() { return level; }, [&]() { return al_fx_add(level, int64_t{1}); });
    return xa_be_wasm_label_levels(
      marks,
      al_fx_add(i, int64_t{1}),
      n,
      level1,
      al_put(acc, i, level1)
    );
  }
}

/// Assign compact PCs to actual backward targets. The extra innermost block gives entry label depth 0.
[[nodiscard]] AlVal xa_be_wasm_dispatch_plan(auto back, auto levels, auto i, auto n, auto pc, auto routes, auto depths) {
  if (i >= n) {
    return al_cons(routes, al_reverse(depths));
  } else if ((i == int64_t{0}) || (!(al_is_null(al_get(back, i))))) {
    return xa_be_wasm_dispatch_plan(
      back,
      levels,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(pc, int64_t{1}),
      al_put(routes, i, pc),
      al_cons(al_get(levels, i), depths)
    );
  } else {
    return xa_be_wasm_dispatch_plan(back, levels, al_fx_add(i, int64_t{1}), n, pc, routes, depths);
  }
}

/// True when any instruction in block `insts` is a catch/try handler op requiring local-based frame epilogues.
[[nodiscard]] AlVal xa_be_wasm_insts_has_hnd_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)));
    if (al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit") ||
      al_equal(op, "l.catch.enter") ||
      al_equal(op, "h.try") ||
      al_equal(op, "l.try")) {
      return true;
    } else {
      return xa_be_wasm_insts_has_hnd_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when any block in `blks` is a catch handler or contains a catch/try handler instruction.
[[nodiscard]] AlVal xa_be_wasm_fn_has_hnd_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      al_truthy(xa_be_wasm_insts_has_hnd_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_wasm_fn_has_hnd_p(blks, al_fx_add(bi, int64_t{1}), nb);
    }
  }
}

/// Build the function context map (locals, liveness, slots, frame layout, structured CFG, bounds plan) for an AIR fn.
[[nodiscard]] AlVal xa_be_wasm_mk_fx(auto fn, auto dm, auto flm, auto rt_p, auto mc) {
  const auto blks0 = xa_air_fn_blocks(fn);
  const auto nb0 = xa_air_v_nblks(blks0);
  const auto has_hnd = xa_be_wasm_fn_has_hnd_p(blks0, int64_t{0}, nb0);
  const auto scfg = xa_be_wasm_scfg_plan(blks0, nb0, has_hnd);
  const auto blks = al_if(al_is_null(scfg), [&]() { return blks0; }, [&]() { return al_nth(int64_t{0}, scfg); });
  const auto nb = xa_air_v_nblks(blks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto fps = xa_air_fn_params(fn);
  const auto np = xa_list_len(fps);
  const auto eps = al_if((nb > int64_t{0}), [&]() { return xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0})); }, [&]() { return nullptr; });
  const auto sp = xa_be_wasm_seed_params(fps, eps, int64_t{0}, AlMap{}, AlMap{});
  const auto al = xa_be_wasm_assign_locals(blks, int64_t{0}, nb, al_head(sp), al_tail(sp), np, nullptr);
  const auto next = al_nth(int64_t{2}, al);
  const auto uses = xa_be_wasm_kconst_uses(blks, int64_t{0}, nb, AlMap{});
  const auto kcs = xa_be_wasm_kconst_map(blks, nb, al_nth(int64_t{1}, al), dm);
  const auto kc = al_head(kcs);
  const auto lvtbl = al_if((al_len(al_tail(kcs)) == int64_t{0}), [&]() { return valtbl; }, [&]() { return xa_be_wasm_kconst_valtbl(al_map_keys(al_tail(kcs)), valtbl); });
  const auto cfg = xa_be_wasm_cfg_info(blks, lvtbl);
  const auto infos = al_nth(int64_t{2}, cfg);
  const auto nloops = al_if(al_is_null(scfg), [&]() { return xa_be_wasm_nloops(blks, infos, al_nth(int64_t{1}, cfg), nb); }, [&]() { return al_cons(AlMap{}, AlMap{}); });
  const auto layout = [&]() -> AlVal {
    if (al_is_null(scfg)) {
      return xa_be_wasm_label_marks(
        blks,
        infos,
        al_tail(nloops),
        int64_t{0},
        nb,
        al_cons(AlMap{}, AlMap{})
      );
    } else {
      return al_cons(al_nth(int64_t{2}, scfg), AlMap{});
    }
  }();
  const auto levels = al_if(al_is_null(scfg), [&]() { return xa_be_wasm_label_levels(al_head(layout), int64_t{0}, nb, int64_t{0}, AlMap{}); }, [&]() { return AlMap{}; });
  const auto back = al_tail(layout);
  const auto entry_only = ((!al_is_null(scfg)) ||
    al_eq(al_len(back), (al_is_null(al_get(back, int64_t{0})) ? int64_t{0} : int64_t{1})));
  const auto dispatch = al_if(al_truthy(entry_only), [&]() { return nullptr; }, [&]() { return xa_be_wasm_dispatch_plan(back, levels, int64_t{0}, nb, int64_t{0}, AlMap{}, nullptr); });
  const auto livein = xa_be_wasm_live_fix(infos, AlMap{}, nb);
  const auto across = xa_be_wasm_across_all(
    blks,
    infos,
    livein,
    int64_t{0},
    nb,
    lvtbl,
    al_get(mc, "nogc"),
    AlMap{}
  );
  const auto sl = xa_be_wasm_assign_slots(al_map_keys(across), across, AlMap{}, int64_t{0});
  const auto bparams = xa_be_wasm_bparams(blks, int64_t{0}, nb, AlMap{});
  const auto ssync0 = xa_be_wasm_ssync_skip(blks, infos, nb, across, bparams, al_head(sl));
  const auto rskip0 = al_if(al_truthy(has_hnd), [&]() { return AlMap{}; }, [&]() { return xa_be_wasm_rskip_plan(blks, nb, across, ssync0); });
  const auto ilb = al_if(al_is_null(scfg), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, scfg); });
  const auto srm = xa_be_wasm_slot_res_map_opt(
    al_head(sl),
    across,
    rskip0,
    uses,
    blks,
    ilb,
    xa_be_wasm_o(mc, "compact")
  );
  const auto vpair = xa_be_wasm_vpair_plan(blks, nb, al_nth(int64_t{1}, al), valtbl, uses, srm, al_head(sl));
  const auto mchk = xa_be_wasm_mchk_plan(
    blks,
    infos,
    nb,
    scfg,
    xa_be_wasm_mc_nogrow(mc),
    valtbl,
    al_head(vpair)
  );
  const auto use_tlim8 = ((!(al_truthy(xa_be_wasm_o(mc, "compact")))) &&
    (!al_truthy(rt_p)) &&
    (!al_is_null(ilb)) &&
    (al_len(ilb) > int64_t{0}));
  const auto k = al_tail(sl);
  const auto fn_nm = xa_air_fn_name(fn);
  const auto rets = xa_air_fn_rets(fn);
  const auto fn_res = [&]() -> AlVal {
    const auto info = al_if(al_is_null(al_get(mc, "fns")), [&]() { return nullptr; }, [&]() { return xa_be_wasm_fn_info(fn_nm, mc); });
    if (al_is_null(info)) {
      return xa_be_wasm_res_vts(rets);
    } else {
      return xa_be_wasm_info_rvts(info);
    }
  }();
  const auto scan = xa_be_wasm_scan_fn(
    blks,
    int64_t{0},
    nb,
    fn_res,
    mc,
    int64_t{0},
    int64_t{0},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto s = al_nth(int64_t{0}, scan);
  const auto r = al_nth(int64_t{1}, scan);
  const auto has_v128 = al_or(
    xa_be_wasm_has_v128_local_p(al_nth(int64_t{3}, al)),
    [&]() -> AlVal {
      return al_or(
        xa_be_wasm_fn_has_sdot_p(blks, int64_t{0}, nb),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_be_wasm_o(mc, "no-simd")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_wasm_o(mc, "compact")))),
                [&]() -> AlVal {
                  return al_and(
                    (!al_truthy(rt_p)),
                    [&]() -> AlVal {
                      return xa_be_wasm_fn_has_f64_loadx_p(blks, int64_t{0}, nb);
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
  const auto temps = [&]() -> AlVal {
    if (al_truthy(has_v128)) {
      return sexp(
        int64_t{126},
        int64_t{126},
        int64_t{126},
        int64_t{124},
        int64_t{124},
        int64_t{125},
        int64_t{125},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{126},
        int64_t{126},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{123},
        int64_t{123},
        int64_t{123},
        int64_t{123}
      );
    } else {
      return sexp(
        int64_t{126},
        int64_t{126},
        int64_t{126},
        int64_t{124},
        int64_t{124},
        int64_t{125},
        int64_t{125},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{126},
        int64_t{126},
        int64_t{127},
        int64_t{127},
        int64_t{127}
      );
    }
  }();
  const auto trees0 = xa_be_wasm_build_trees(blks, nb, kc, srm, al_head(sl));
  const auto est_loc = xa_be_wasm_est_nlocals(xa_list_len(al_nth(int64_t{3}, al)), kc, srm, trees0);
  const auto np_pad = al_if((np > int64_t{4}), [&]() { return al_fx_mul(int64_t{2}, al_fx_sub(np, int64_t{4})); }, [&]() { return int64_t{0}; });
  const auto nat0 = al_if(al_truthy(al_nth(int64_t{4}, scan)), [&]() { return xa_be_wasm_native_reserve(al_fx_add(np, al_fx_add(np_pad, al_fx_add(xa_list_len(temps), est_loc)))); }, [&]() { return int64_t{0}; });
  const auto nf_sets = al_get(mc, "noframe-nat");
  const auto no_nat_pure = ((al_fx_add(k, s) == int64_t{0}) &&
    (r == int64_t{0}) &&
    (!(al_truthy(al_nth(int64_t{3}, scan)))) &&
    (nat0 <= int64_t{2048}) &&
    al_is_pair(nf_sets) &&
    (!(al_is_null(al_get(al_nth(int64_t{2}, nf_sets), fn_nm)))));
  const auto cw_nf_ok = (al_is_pair(nf_sets) &&
    ((!(al_is_null(al_get(al_nth(int64_t{0}, nf_sets), fn_nm)))) ||
      ((nat0 <= int64_t{2048}) && (!(al_is_null(al_get(al_nth(int64_t{1}, nf_sets), fn_nm)))))));
  const auto cold_wrap = al_and(
    (!al_truthy(no_nat_pure)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(rt_p)),
        [&]() -> AlVal {
          return al_and(
            (k > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (s == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (r == int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(al_nth(int64_t{3}, scan)))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_truthy(has_hnd)),
                            [&]() -> AlVal {
                              return al_and(
                                cw_nf_ok,
                                [&]() -> AlVal {
                                  return xa_be_wasm_all_sp_cold_p(blks, int64_t{0}, nb, al_get(mc, "nogc"));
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
  const auto nat = al_if(al_truthy(no_nat_pure), [&]() { return int64_t{0}; }, [&]() { return nat0; });
  const auto srm1 = al_if(al_truthy(cold_wrap), [&]() { return AlMap{}; }, [&]() { return srm; });
  const auto trees = al_if((al_truthy(cold_wrap) && (al_len(srm) > int64_t{0})), [&]() { return xa_be_wasm_build_trees(blks, nb, kc, srm1, al_head(sl)); }, [&]() { return trees0; });
  const auto framed = [&]() -> AlVal {
    if (al_truthy(cold_wrap)) {
      return nullptr;
    } else {
      return al_or(
        (al_fx_add(k, s) > int64_t{0}),
        [&]() -> AlVal {
          return al_or(
            (r > int64_t{0}),
            [&]() -> AlVal {
              return al_or(al_nth(int64_t{3}, scan), [&]() -> AlVal { return (nat > int64_t{0}); });
            }
          );
        }
      );
    }
  }();
  const auto ng = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard");
  const auto ssp_only = al_and(
    framed,
    [&]() -> AlVal {
      return ((!al_truthy(has_hnd)) &&
        (!(al_truthy(al_nth(int64_t{3}, scan)))) &&
        (al_fx_add(k, s) == int64_t{0}) &&
        (r == int64_t{0}) &&
        (nat > int64_t{0}) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_nat_ng" : "__wasm_pro_nat"), mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi1", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ng" : "__wasm_pro"), mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro0_ng" : "__wasm_pro0"), mc)))));
    }
  );
  const auto ssp384 = al_and(
    ssp_only,
    [&]() -> AlVal {
      return ((nat <= int64_t{384}) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ssp384_ng" : "__wasm_pro_ssp384"), mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi_ssp384", mc)))));
    }
  );
  const auto mo_set = al_get(mc, "mvn-obs");
  const auto mvn_obs = (al_is_null(mo_set) ? true : (!(al_is_null(al_get(mo_set, fn_nm)))));
  [[maybe_unused]] const auto _x_th_1 = AlMap{};
  [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("name", fn_nm, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("valtbl", valtbl, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput("kconst", kc, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput("tree", trees, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput("vpair-pos", al_head(vpair), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_mput("dead-add16", al_tail(vpair), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_mput("nloop-hdr", al_head(nloops), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_mput("nloop-body", al_tail(nloops), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_mput("scfg", scfg, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_wasm_mput("in-loop-blks", ilb, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_wasm_mput("use-tlim8", use_tlim8, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_wasm_mput("mchk-skip", al_head(mchk), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_wasm_mput("mchk-span", al_tail(mchk), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_wasm_mput("lvtbl", lvtbl, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_wasm_mput("loc", al_nth(int64_t{0}, al), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = xa_be_wasm_mput("lvt", al_nth(int64_t{1}, al), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_be_wasm_mput("ltypes", xa_obj_wasm_bs(temps, al_nth(int64_t{3}, al)), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_be_wasm_mput("ta", next, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xa_be_wasm_mput("tb", al_fx_add(next, int64_t{1}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_be_wasm_mput("tc", al_fx_add(next, int64_t{2}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = xa_be_wasm_mput("tf", al_fx_add(next, int64_t{3}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_wasm_mput("tf2", al_fx_add(next, int64_t{4}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_be_wasm_mput("tg", al_fx_add(next, int64_t{5}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_be_wasm_mput("tg2", al_fx_add(next, int64_t{6}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = xa_be_wasm_mput("ti", al_fx_add(next, int64_t{7}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_be_wasm_mput("ti2", al_fx_add(next, int64_t{8}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_be_wasm_mput("tpc", al_fx_add(next, int64_t{9}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xa_be_wasm_mput("tsb", al_fx_add(next, int64_t{10}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = xa_be_wasm_mput("tlow", al_fx_add(next, int64_t{11}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xa_be_wasm_mput("tprev", al_fx_add(next, int64_t{12}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_be_wasm_mput("tlim8", al_fx_add(next, int64_t{13}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_be_wasm_mput("tb32a", al_fx_add(next, int64_t{14}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xa_be_wasm_mput("tb32b", al_fx_add(next, int64_t{15}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = xa_be_wasm_mput("tiv32", al_fx_add(next, int64_t{16}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xa_be_wasm_mput(
    "tv0",
    al_if(al_truthy(has_v128), [&]() { return al_fx_add(next, int64_t{17}); }, [&]() { return nullptr; }),
    _x_th_35
  );
  [[maybe_unused]] const auto _x_th_37 = xa_be_wasm_mput(
    "tv1",
    al_if(al_truthy(has_v128), [&]() { return al_fx_add(next, int64_t{18}); }, [&]() { return nullptr; }),
    _x_th_36
  );
  [[maybe_unused]] const auto _x_th_38 = xa_be_wasm_mput(
    "tv2",
    al_if(al_truthy(has_v128), [&]() { return al_fx_add(next, int64_t{19}); }, [&]() { return nullptr; }),
    _x_th_37
  );
  [[maybe_unused]] const auto _x_th_39 = xa_be_wasm_mput(
    "tv3",
    al_if(al_truthy(has_v128), [&]() { return al_fx_add(next, int64_t{20}); }, [&]() { return nullptr; }),
    _x_th_38
  );
  [[maybe_unused]] const auto _x_th_40 = xa_be_wasm_mput("slots", al_head(sl), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = xa_be_wasm_mput("slot-res", srm1, _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = xa_be_wasm_mput("K", k, _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = xa_be_wasm_mput("S", s, _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_be_wasm_mput("N", al_fx_add(k, s), _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = xa_be_wasm_mput("R", al_fx_add(xa_be_wasm_align(r, int64_t{16}), nat), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xa_be_wasm_mput("nat", nat, _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = xa_be_wasm_mput("rb-alloca", xa_be_wasm_align(r, int64_t{16}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = xa_be_wasm_mput("alloca", al_nth(int64_t{2}, scan), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = xa_be_wasm_mput("framed", framed, _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = xa_be_wasm_mput("ssp-only", ssp_only, _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = xa_be_wasm_mput("ssp384", ssp384, _x_th_50);
  [[maybe_unused]] const auto _x_th_52 = xa_be_wasm_mput("mvn-obs", mvn_obs, _x_th_51);
  [[maybe_unused]] const auto _x_th_53 = xa_be_wasm_mput("cold-wrap", cold_wrap, _x_th_52);
  [[maybe_unused]] const auto _x_th_54 = xa_be_wasm_mput("has-hnd", has_hnd, _x_th_53);
  [[maybe_unused]] const auto _x_th_55 = xa_be_wasm_mput("noguard", ng, _x_th_54);
  [[maybe_unused]] const auto _x_th_56 = xa_be_wasm_mput(
    "sv-nomv",
    xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv"),
    _x_th_55
  );
  [[maybe_unused]] const auto _x_th_57 = xa_be_wasm_mput("across", across, _x_th_56);
  [[maybe_unused]] const auto _x_th_58 = xa_be_wasm_mput(
    "ssync",
    al_if(al_truthy(cold_wrap), [&]() { return AlMap{}; }, [&]() { return ssync0; }),
    _x_th_57
  );
  [[maybe_unused]] const auto _x_th_59 = xa_be_wasm_mput(
    "rskip",
    al_if(al_truthy(cold_wrap), [&]() { return AlMap{}; }, [&]() { return rskip0; }),
    _x_th_58
  );
  [[maybe_unused]] const auto _x_th_60 = xa_be_wasm_mput("bidx", al_nth(int64_t{1}, cfg), _x_th_59);
  [[maybe_unused]] const auto _x_th_61 = xa_be_wasm_mput("bparams", bparams, _x_th_60);
  [[maybe_unused]] const auto _x_th_62 = xa_be_wasm_mput("nb", nb, _x_th_61);
  [[maybe_unused]] const auto _x_th_63 = xa_be_wasm_mput("back", (al_len(back) > int64_t{0}), _x_th_62);
  [[maybe_unused]] const auto _x_th_64 = xa_be_wasm_mput("dispatch", al_head(dispatch), _x_th_63);
  [[maybe_unused]] const auto _x_th_65 = xa_be_wasm_mput("dispatch-depths", al_tail(dispatch), _x_th_64);
  [[maybe_unused]] const auto _x_th_66 = xa_be_wasm_mput("label-levels", levels, _x_th_65);
  [[maybe_unused]] const auto _x_th_67 = xa_be_wasm_mput("nlabels", al_len(al_head(layout)), _x_th_66);
  [[maybe_unused]] const auto _x_th_68 = xa_be_wasm_mput("res", fn_res, _x_th_67);
  [[maybe_unused]] const auto _x_th_69 = xa_be_wasm_mput("rets", rets, _x_th_68);
  [[maybe_unused]] const auto _x_th_70 = xa_be_wasm_mput("dm", dm, _x_th_69);
  [[maybe_unused]] const auto _x_th_71 = xa_be_wasm_mput("flm", flm, _x_th_70);
  [[maybe_unused]] const auto _x_th_72 = xa_be_wasm_mput("rt-p", rt_p, _x_th_71);
  [[maybe_unused]] const auto _x_th_73 = xa_be_wasm_mput(
    "rslot-m",
    [&]() -> AlVal {
      const auto ng_2 = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard");
      if (al_truthy(framed) &&
        (!al_truthy(has_hnd)) &&
        al_truthy(xa_be_wasm_o(mc, "compact")) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi1", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng_2) ? "__wasm_pro_ng" : "__wasm_pro"), mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng_2) ? "__wasm_pro0_ng" : "__wasm_pro0"), mc))))) {
        return xa_be_wasm_slot_fidx_map("__wasm_r", int64_t{0}, int64_t{16}, mc, AlMap{});
      } else {
        return nullptr;
      }
    }(),
    _x_th_72
  );
  return xa_be_wasm_mput(
    "wslot-m",
    [&]() -> AlVal {
      const auto ng_2 = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard");
      if (al_truthy(framed) &&
        (!al_truthy(has_hnd)) &&
        al_truthy(xa_be_wasm_o(mc, "compact")) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info("__wasm_epi1", mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng_2) ? "__wasm_pro_ng" : "__wasm_pro"), mc)))) &&
        (!(al_is_null(xa_be_wasm_fn_info((al_truthy(ng_2) ? "__wasm_pro0_ng" : "__wasm_pro0"), mc))))) {
        return xa_be_wasm_slot_fidx_map("__wasm_w", int64_t{0}, int64_t{16}, mc, AlMap{});
      } else {
        return nullptr;
      }
    }(),
    _x_th_73
  );
}

/// Emit one block's instructions and terminator, wrapping native 2-block loops in a direct Wasm `loop ... br 0 ... end`.
[[nodiscard]] AlVal xa_be_wasm_emit_blk(auto b, auto bi, auto fx, auto mc, auto acc) {
  const auto hdr = al_get(al_get(fx, "nloop-hdr"), bi);
  const auto body_h = al_get(al_get(fx, "nloop-body"), bi);
  const auto a0 = al_if(al_is_null(hdr), [&]() { return acc; }, [&]() { return xa_obj_wasm_loop(int64_t{64}, acc); });
  const auto insts = xa_air_blk_insts(b);
  const auto r = xa_be_wasm_emit_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), bi, fx, mc, a0);
  const auto tm = xa_air_blk_term(b);
  const auto r1 = [&]() -> AlVal {
    if (al_is_null(tm)) {
      return al_cons(xa_obj_wasm_unreachable(al_head(r)), al_tail(r));
    } else if (!al_is_null(hdr)) {
      return xa_be_wasm_emit_nloop_br(tm, bi, fx, al_tail(r), al_head(r));
    } else if (!al_is_null(body_h)) {
      return xa_be_wasm_emit_nloop_back(tm, body_h, fx, al_tail(r), al_head(r));
    } else {
      return xa_be_wasm_lower_term(tm, bi, fx, al_tail(r), al_head(r));
    }
  }();
  if (al_is_null(body_h)) {
    return r1;
  } else {
    return al_cons(xa_obj_wasm_end(al_head(r1)), al_tail(r1));
  }
}

/// Emit a block's instructions in order (skipping treed or fused-add16 defs, and fusing paired 2x128-bit vector accesses).
[[nodiscard]] AlVal xa_be_wasm_emit_insts(auto insts, auto i, auto n, auto bi, auto fx, auto mc, auto acc) {
  if (i >= n) {
    return al_cons(acc, mc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) &&
      ((!(al_is_null(xa_be_wasm_tree_of(dn, fx)))) ||
        (!(al_is_null(al_get(al_get(fx, "dead-add16"), dn)))))) {
      return xa_be_wasm_emit_insts(insts, al_fx_add(i, int64_t{1}), n, bi, fx, mc, acc);
    } else if (!(al_is_null(al_get(al_get(fx, "vpair-pos"), al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), i))))) {
      const auto r = xa_be_wasm_emit_vpair(
        ins,
        xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})),
        bi,
        i,
        fx,
        mc,
        acc
      );
      return xa_be_wasm_emit_insts(
        insts,
        al_fx_add(i, int64_t{2}),
        n,
        bi,
        fx,
        al_tail(r),
        al_head(r)
      );
    } else {
      const auto src = xa_air_inst_src(ins);
      const auto acc0 = al_if(((!al_is_null(src)) && (!(al_is_null(xa_be_wasm_o(mc, "dbg"))))), [&]() { return al_cons(al_list(al_sym("dbg"), src), acc); }, [&]() { return acc; });
      const auto cw = al_and(
        al_get(fx, "cold-wrap"),
        [&]() -> AlVal {
          return xa_be_wasm_safepoint_p(ins, al_get(mc, "nogc"));
        }
      );
      const auto acc1 = al_if(al_truthy(cw), [&]() { return xa_be_wasm_pro(al_put(fx, "framed", true), mc, acc0); }, [&]() { return acc0; });
      const auto r = xa_be_wasm_lower_inst(ins, bi, i, fx, mc, acc1);
      const auto a0 = al_if(al_truthy(cw), [&]() { return xa_be_wasm_epi(al_put(fx, "framed", true), al_tail(r), al_head(r)); }, [&]() { return al_head(r); });
      const auto a1 = [&]() -> AlVal {
        if (al_truthy(al_get(fx, "use-tlim8")) &&
          al_truthy(xa_be_wasm_may_grow_p(ins, xa_be_wasm_mc_nogrow(al_tail(r))))) {
          return xa_obj_wasm_local_set(
            al_get(fx, "tlim8"),
            xa_obj_wasm_global_get(xa_be_wasm_g_lim(int64_t{8}), a0)
          );
        } else {
          return a0;
        }
      }();
      return xa_be_wasm_emit_insts(insts, al_fx_add(i, int64_t{1}), n, bi, fx, al_tail(r), a1);
    }
  }
}

/// Emit all blocks in order, closing a Wasm label only when the next block has one.
[[nodiscard]] AlVal xa_be_wasm_emit_blks(auto blks, auto i, auto n, auto fx, auto mc, auto acc) {
  if (i >= n) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, i), i, fx, mc, acc);
    const auto close = ((i < al_fx_sub(n, int64_t{1})) &&
      (xa_be_wasm_label_level(fx, i) < xa_be_wasm_label_level(fx, al_fx_add(i, int64_t{1}))));
    const auto a1 = al_if(al_truthy(close), [&]() { return xa_obj_wasm_end(al_head(r)); }, [&]() { return al_head(r); });
    return xa_be_wasm_emit_blks(blks, al_fx_add(i, int64_t{1}), n, fx, al_tail(r), a1);
  }
}

/// Open k nested void blocks.
[[nodiscard]] AlVal xa_be_wasm_open_blocks(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_wasm_open_blocks(al_fx_sub(k, int64_t{1}), xa_obj_wasm_block(int64_t{64}, acc));
  }
}

/// Force a collection at the slow allocator boundary when the host enables the test mode.
[[nodiscard]] AlVal xa_be_wasm_alloc_pro(auto nm, auto mc, auto acc) {
  if (al_equal(nm, "rt_alloc")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_if(int64_t{64}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_alloc_slow", mc), mc, _x_th_4);
    return xa_obj_wasm_end(_x_th_5);
  } else if (al_equal(nm, "rt_b_cons")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_if(int64_t{64}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_get(int64_t{1}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_cons_slow", mc), mc, _x_th_5);
    return xa_obj_wasm_end(_x_th_6);
  } else if (al_equal(nm, "rt_alloc_slow")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_if(int64_t{64}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_entry", mc), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_i64_const(int64_t{1}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_op(int64_t{124}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress_count(), _x_th_7);
    return xa_obj_wasm_end(_x_th_8);
  } else {
    return acc;
  }
}

/// Enter the loop's first block or the block selected by a previously taken backward edge.
[[nodiscard]] AlVal xa_be_wasm_emit_dispatch(auto fx, auto acc) {
  const auto depths = al_get(fx, "dispatch-depths");
  if (al_is_null(depths)) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_block(int64_t{64}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(al_get(fx, "tpc"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_br_table(depths, int64_t{0}, _x_th_3);
    return xa_obj_wasm_end(_x_th_4);
  }
}

/// Emit one slot-resident entry-parameter store via outlined `__wasm_w<k>` when available, else inline `i64.store`.
// local
[[nodiscard]] AlVal xa_be_wasm_init_slot_store(auto k, auto i, auto tsb, auto wm, auto acc) {
  const auto wf = al_if(al_is_null(wm), [&]() { return nullptr; }, [&]() { return al_get(wm, k); });
  if (!al_is_null(wf)) {
    return xa_obj_wasm_call(wf, xa_obj_wasm_local_get(i, acc));
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(tsb, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(i, _x_th_2);
    return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, k), _x_th_3);
  }
}

/// Tail-recursive worker of xa-be-wasm-init-slot-params.
// local
[[nodiscard]] AlVal xa_be_wasm_init_slot_params_loop(auto fps, auto eps, auto i, auto srm, auto tsb, auto wm, auto acc) {
  if (al_is_null(fps)) {
    return acc;
  } else {
    const auto fnm = xa_air_v_param_name(al_head(fps));
    const auto enm = al_if(al_is_pair(eps), [&]() { return xa_air_v_param_name(al_head(eps)); }, [&]() { return nullptr; });
    const auto k1 = al_get(srm, fnm);
    const auto k2 = al_if(((!al_is_null(enm)) && (!(al_equal(enm, fnm)))), [&]() { return al_get(srm, enm); }, [&]() { return nullptr; });
    const auto a1 = al_if(al_is_null(k1), [&]() { return acc; }, [&]() { return xa_be_wasm_init_slot_store(k1, i, tsb, wm, acc); });
    const auto a2 = al_if(al_is_null(k2), [&]() { return a1; }, [&]() { return xa_be_wasm_init_slot_store(k2, i, tsb, wm, a1); });
    return xa_be_wasm_init_slot_params_loop(
      al_tail(fps),
      al_if(al_is_pair(eps), [&]() { return al_tail(eps); }, [&]() { return nullptr; }),
      al_fx_add(i, int64_t{1}),
      srm,
      tsb,
      wm,
      a2
    );
  }
}

/// Spill any slot-resident entry parameters into their shadow slots before entering the CFG loop.
[[nodiscard]] AlVal xa_be_wasm_init_slot_params(auto fn, auto fx, auto acc) {
  const auto srm = al_get(fx, "slot-res");
  if (al_is_null(srm) || (al_len(srm) == int64_t{0})) {
    return acc;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto eps = al_if((xa_air_v_nblks(blks) > int64_t{0}), [&]() { return xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0})); }, [&]() { return nullptr; });
    return xa_be_wasm_init_slot_params_loop(
      xa_air_fn_params(fn),
      eps,
      int64_t{0},
      srm,
      al_get(fx, "tsb"),
      al_get(fx, "wslot-m"),
      acc
    );
  }
}

/// Emit the whole function body (prologue + structured reducible CFG or fallback dispatcher), returning (body-rev . mc).
[[nodiscard]] AlVal xa_be_wasm_emit_body(auto fn, auto fx, auto mc) {
  if (!(al_is_null(al_get(fx, "scfg")))) {
    return xa_be_wasm_scfg_emit_body(fn, fx, mc);
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto a0 = xa_be_wasm_init_slot_params(
      fn,
      fx,
      xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn), mc, nullptr))
    );
    const auto back = al_get(fx, "back");
    const auto a1 = xa_be_wasm_open_blocks(
      al_get(fx, "nlabels"),
      al_if(al_truthy(back), [&]() { return xa_obj_wasm_loop(int64_t{64}, a0); }, [&]() { return a0; })
    );
    const auto r = xa_be_wasm_emit_blks(
      blks,
      int64_t{0},
      al_get(fx, "nb"),
      fx,
      mc,
      xa_be_wasm_emit_dispatch(fx, a1)
    );
    const auto a2 = al_if(al_truthy(back), [&]() { return xa_obj_wasm_end(al_head(r)); }, [&]() { return al_head(r); });
    return al_cons(xa_obj_wasm_unreachable(a2), al_tail(r));
  }
}

/// Compile one AIR function to (list name type-params type-results locals body-rev), threading mc. Dual-width AVX2
/// selects legalize to 2x128-bit SIMD128 loops (failing closed to xa-air-opt-lv-avx2-strip-fn on unsupported shapes);
/// under --wasm-no-simd they strip to 128-bit, scalarize 128-bit copies, and reject any remaining v128 value.
[[nodiscard]] AlVal xa_be_wasm_compile_fn(auto fn00, auto dm, auto flm, auto rt_p, auto mc) {
  const auto ns = xa_be_wasm_o(mc, "no-simd");
  const auto leaf = al_if(al_truthy(rt_p), [&]() { return xa_be_wasm_media_leaf_rec(xa_air_fn_name(fn00), ns); }, [&]() { return nullptr; });
  if (!al_is_null(leaf)) {
    return al_cons(leaf, mc);
  } else {
    const auto fn0 = al_if(al_truthy(ns), [&]() { return xa_air_opt_lv_avx2_strip_fn(fn00); }, [&]() { return xa_be_wasm_w256_fn(fn00, mc); });
    const auto fn1 = al_if(al_truthy(ns), [&]() { return xa_be_wasm_nosimd_fn(fn0); }, [&]() { return fn0; });
    const auto fn = xa_be_wasm_prune_fn(fn1);
    const auto nm = xa_air_fn_name(fn);
    const auto pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), nullptr);
    const auto msg = xa_be_wasm_fn_unsup(fn, mc);
    if (!al_is_null(msg)) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: ", msg, " in ", al_str(nm))));
    } else {
      const auto fx = xa_be_wasm_mk_fx(fn, dm, flm, rt_p, mc);
      (void)([&]() -> AlVal {
        if (al_truthy(ns) &&
          (al_truthy(xa_air_v_in_list_p(int64_t{123}, pv)) ||
            al_truthy(xa_air_v_in_list_p(int64_t{123}, al_get(fx, "res"))) ||
            al_truthy(xa_air_v_in_list_p(int64_t{123}, al_get(fx, "ltypes"))))) {
          throw std::runtime_error(al_str(al_cat("unsupported on wasm32 with --wasm-no-simd: v128 value in ", al_str(nm))));
        } else {
          return true;
        }
      }());
      const auto r = xa_be_wasm_emit_body(fn, fx, mc);
      const auto mc1 = xa_obj_wasm_rec_dbg_vmap(al_tail(r), rt_p, nm, fn, fx, pv);
      const auto nspec = xa_be_wasm_nat_patch_spec(fx, mc1);
      return al_cons(al_if(al_is_null(nspec), [&]() { return al_list(nm, pv, al_get(fx, "res"), al_reverse(al_get(fx, "ltypes")), al_head(r)); }, [&]() { return al_list(nm, pv, al_get(fx, "res"), al_reverse(al_get(fx, "ltypes")), al_head(r), nspec); }), mc1);
    }
  }
}

/// --wasm-no-simd use counts of a block's instructions, threading (all references, v.store value references, names
/// defined by 128-bit v.load).
[[nodiscard]] AlVal xa_be_wasm_ns_count_insts(auto insts, auto i, auto n, auto c) {
  if (i >= n) {
    return c;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto d = al_head(xa_air_inst_dsts(ins));
    const auto v = al_if(al_equal(op, "v.store"), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; });
    return xa_be_wasm_ns_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_list(
        xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(args, nullptr), al_nth(int64_t{0}, c)),
        al_if(al_eq(xa_air_v_op_tag(v), al_sym("var")), [&]() { return xa_air_ra_chk_cc_count_vids(al_list(al_nth(int64_t{1}, v)), al_nth(int64_t{1}, c)); }, [&]() { return al_nth(int64_t{1}, c); }),
        al_if((al_equal(op, "v.load") && al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_param_type(d)))), [&]() { return al_put(al_nth(int64_t{2}, c), xa_air_v_dst_name(d), true); }, [&]() { return al_nth(int64_t{2}, c); })
      )
    );
  }
}

/// Use counts of all blocks, terminator operands included.
[[nodiscard]] AlVal xa_be_wasm_ns_count(auto blks, auto i, auto n, auto c) {
  if (i >= n) {
    return c;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto c1 = xa_be_wasm_ns_count_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), c);
    const auto tm = xa_air_blk_term(b);
    return xa_be_wasm_ns_count(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_null(tm)) {
          return c1;
        } else {
          return al_cons(xa_air_ra_chk_cc_count_vids(
            xa_be_wasm_ops_vars(xa_air_term_args(tm), nullptr),
            al_head(c1)
          ), al_tail(c1));
        }
      }()
    );
  }
}

/// Whether 128-bit value nm is scalarized: a v.load result whose every reference is a v.store value.
[[nodiscard]] AlVal xa_be_wasm_ns_p(auto nm, auto c) {
  return al_and(
    (!al_is_null(nm)),
    [&]() -> AlVal {
      return al_and(
        al_get(al_nth(int64_t{2}, c), nm),
        [&]() -> AlVal {
          return al_equal(al_get(al_nth(int64_t{0}, c), nm), al_get(al_nth(int64_t{1}, c), nm));
        }
      );
    }
  );
}

/// Rewrite a scalarized v.load (v.store) into two i64 l.load (l.store) at off and off + 8, adding the offset in a
/// fresh i64 when it is not an immediate. Returns (insts-rev . valtbl).
[[nodiscard]] AlVal xa_be_wasm_ns_split(auto ins, auto nm, auto bi, auto i, auto vt, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ld = al_equal(al_str(xa_air_inst_op(ins)), "v.load");
  const auto off = al_nth(int64_t{2}, args);
  const auto imm = al_eq(xa_air_v_op_tag(off), al_sym("imm-i"));
  const auto tmp = al_cat(al_str(nm), al_cat("%o", al_cat(al_str(bi), al_cat("_", al_str(i)))));
  const auto off8 = al_if(al_truthy(imm), [&]() { return al_list(al_sym("imm-i"), (al_nth(int64_t{1}, off) + int64_t{8})); }, [&]() { return al_list(al_sym("var"), tmp); });
  const auto pre = [&]() -> AlVal {
    if (al_truthy(imm)) {
      return acc;
    } else {
      return al_cons(xa_air_mk_inst(
        al_list(al_list(tmp, "i64")),
        "l.add",
        al_list(off, al_list(al_sym("imm-i"), int64_t{8})),
        nullptr,
        nullptr,
        nullptr
      ), acc);
    }
  }();
  const auto lo = al_cat(al_str(nm), "%lo");
  const auto hi = al_cat(al_str(nm), "%hi");
  const auto ty = al_list(al_sym("imm-type"), "i64");
  const auto base = al_nth(int64_t{1}, args);
  const auto vt0 = al_if(al_truthy(imm), [&]() { return vt; }, [&]() { return xa_be_wasm_mput(tmp, al_list(tmp, "i64", nullptr), vt); });
  const auto vt1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = vt0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput(lo, al_list(lo, "i64", nullptr), _x_th_1);
    return xa_be_wasm_mput(hi, al_list(hi, "i64", nullptr), _x_th_2);
  }();
  return al_cons([&]() -> AlVal {
    if (al_truthy(ld)) {
      return al_cons(xa_air_mk_inst(
        al_list(al_list(hi, "i64")),
        "l.load",
        al_list(ty, base, off8),
        nullptr,
        nullptr,
        nullptr
      ), al_cons(xa_air_mk_inst(
        al_list(al_list(lo, "i64")),
        "l.load",
        al_list(ty, base, off),
        nullptr,
        nullptr,
        nullptr
      ), pre));
    } else {
      return al_cons(xa_air_mk_inst(
        nullptr,
        "l.store",
        al_list(ty, base, off8, al_list(al_sym("var"), hi)),
        nullptr,
        nullptr,
        nullptr
      ), al_cons(xa_air_mk_inst(
        nullptr,
        "l.store",
        al_list(ty, base, off, al_list(al_sym("var"), lo)),
        nullptr,
        nullptr,
        nullptr
      ), pre));
    }
  }(), vt1);
}

/// Scalarize one block's instructions. Returns (insts-rev . valtbl).
[[nodiscard]] AlVal xa_be_wasm_ns_insts(auto insts, auto i, auto n, auto bi, auto c, auto vt, auto acc) {
  if (i >= n) {
    return al_cons(acc, vt);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto v = al_nth(int64_t{3}, xa_air_inst_args(ins));
    const auto nm = [&]() -> AlVal {
      if (al_equal(op, "v.load")) {
        return xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
      } else if (al_equal(op, "v.store") && al_eq(xa_air_v_op_tag(v), al_sym("var"))) {
        return al_nth(int64_t{1}, v);
      } else {
        return nullptr;
      }
    }();
    const auto r = al_if(al_truthy(xa_be_wasm_ns_p(nm, c)), [&]() { return xa_be_wasm_ns_split(ins, nm, bi, i, vt, acc); }, [&]() { return al_cons(al_cons(ins, acc), vt); });
    return xa_be_wasm_ns_insts(insts, al_fx_add(i, int64_t{1}), n, bi, c, al_tail(r), al_head(r));
  }
}

/// Scalarize every block. Returns (blocks-rev . valtbl).
[[nodiscard]] AlVal xa_be_wasm_ns_blks(auto blks, auto i, auto n, auto c, auto vt, auto acc) {
  if (i >= n) {
    return al_cons(acc, vt);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto r = xa_be_wasm_ns_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), i, c, vt, nullptr);
    const auto b1 = xa_air_mk_blk(
      xa_air_blk_id(b),
      xa_air_blk_name(b),
      xa_air_blk_params(b),
      xa_air_list_to_vec(al_reverse(al_head(r))),
      xa_air_blk_term(b),
      xa_air_blk_attrs(b)
    );
    return xa_be_wasm_ns_blks(blks, al_fx_add(i, int64_t{1}), n, c, al_tail(r), al_cons(b1, acc));
  }
}

/// --wasm-no-simd: lower the 128-bit copies of the runtime (a v.load feeding only v.stores, as in the GC's object
/// moves) to scalar i64 loads and stores; any other vector code is left for the fail-closed pre-scan.
[[nodiscard]] AlVal xa_be_wasm_nosimd_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto c = xa_be_wasm_ns_count(blks, int64_t{0}, nb, al_list(AlMap{}, AlMap{}, AlMap{}));
  if (al_len(al_nth(int64_t{2}, c)) == int64_t{0}) {
    return fn;
  } else {
    const auto r = xa_be_wasm_ns_blks(
      blks,
      int64_t{0},
      nb,
      c,
      [&]() -> AlVal {
        const auto vt = xa_air_fn_valtbl(fn);
        if (al_is_null(vt)) {
          return AlMap{};
        } else {
          return vt;
        }
      }(),
      nullptr
    );
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_list_to_vec(al_reverse(al_head(r))),
      al_tail(r),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_fn_attrs(fn)
    );
  }
}

/// Compile a list of AIR functions, accumulating compiled records (reversed).
[[nodiscard]] AlVal xa_be_wasm_compile_fns(auto fns, auto dm, auto flm, auto rt_p, auto mc, auto acc) {
  if (al_is_null(fns)) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_compile_fn(al_head(fns), dm, flm, rt_p, mc);
    return xa_be_wasm_compile_fns(
      al_tail(fns),
      dm,
      flm,
      rt_p,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// (ety lanes lane-bytes bytes) of a 16-byte AIR vector type, failing closed on any other type or width: wasm32
/// SIMD128 has only 128-bit vectors (256-bit AIR vectors are x86-64 AVX only).
[[nodiscard]] AlVal xa_be_wasm_vinfo(auto vty) {
  if (al_is_pair(vty) &&
    al_eq(al_head(vty), al_sym("vec")) &&
    (al_nth(int64_t{3}, xa_be_x64_vec_info(vty)) == int64_t{16})) {
    return xa_be_x64_vec_info(vty);
  } else {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: ", al_cat(al_format_sexp(vty), " is not a 128-bit vector type"))));
  }
}

/// Declared AIR type of operand op (a vector variable's (vec T N) type).
[[nodiscard]] AlVal xa_be_wasm_vop_ty(auto op, auto fx) {
  return xa_air_v_op_type(op, al_get(fx, "valtbl"));
}

/// Whether a lane element type is f32 or f64.
[[nodiscard]] AlVal xa_be_wasm_vfl_p(auto ety) {
  return (al_equal(ety, "f32") || al_equal(ety, "f64"));
}

/// SIMD128 sub-opcode of a lane-wise binary AIR op on element type ety, or nil where the op needs an expansion
/// (float and i64 min/max, i8 multiply). Integer compares and min/max are signed.
[[nodiscard]] AlVal xa_be_wasm_vbin_code(auto op, auto ety) {
  const auto k = [&]() -> AlVal {
    if (al_equal(ety, "i8")) {
      return int64_t{0};
    } else if (al_equal(ety, "i16")) {
      return int64_t{1};
    } else if (al_equal(ety, "i32")) {
      return int64_t{2};
    } else if (al_equal(ety, "i64")) {
      return int64_t{3};
    } else if (al_equal(ety, "f32")) {
      return int64_t{4};
    } else {
      return int64_t{5};
    }
  }();
  return xa_be_wasm_str_case(
    op,
    "v.add"(al_nth(k, al_list(
      int64_t{110},
      int64_t{142},
      int64_t{174},
      int64_t{206},
      int64_t{228},
      int64_t{240}
    ))),
    "v.sub"(al_nth(k, al_list(
      int64_t{113},
      int64_t{145},
      int64_t{177},
      int64_t{209},
      int64_t{229},
      int64_t{241}
    ))),
    "v.mul"(al_nth(k, al_list(nullptr, int64_t{149}, int64_t{181}, int64_t{213}, int64_t{230}, int64_t{242}))),
    "v.div"(al_nth(k, al_list(nullptr, nullptr, nullptr, nullptr, int64_t{231}, int64_t{243}))),
    "v.cmpeq"(al_nth(k, al_list(int64_t{35}, int64_t{45}, int64_t{55}, int64_t{214}, int64_t{65}, int64_t{71}))),
    "v.cmpgt"(al_nth(k, al_list(int64_t{39}, int64_t{49}, int64_t{59}, int64_t{217}, int64_t{68}, int64_t{74}))),
    "v.min"(al_nth(k, al_list(int64_t{118}, int64_t{150}, int64_t{182}, nullptr, nullptr, nullptr))),
    "v.max"(al_nth(k, al_list(int64_t{120}, int64_t{152}, int64_t{184}, nullptr, nullptr, nullptr))),
    "v.and"(int64_t{78}),
    "v.or"(int64_t{80}),
    "v.xor"(int64_t{81}),
    else_(nullptr)
  );
}

/// Push vector operands x then y and apply SIMD128 sub-opcode code. Returns (acc . mc).
[[nodiscard]] AlVal xa_be_wasm_vpush2(auto x, auto y, auto code, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(x, int64_t{123}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(y, int64_t{123}, nullptr, fx, al_tail(r0), al_head(r0));
  return al_cons(xa_obj_wasm_simd(code, al_head(r1)), al_tail(r1));
}

/// pmin/pmax sub-opcode for f32/f64 lanes, applied to (b, a): pmin(b, a) = (a < b) ? a : b and pmax(b, a) =
/// (a > b) ? a : b, exactly AIR float v.min/v.max (b on NaN or equal lanes, like minps/maxps with a as destination).
[[nodiscard]] AlVal xa_be_wasm_vfmm_code(auto min_p, auto ety) {
  if (al_equal(ety, "f32")) {
    if (al_truthy(min_p)) {
      return int64_t{234};
    } else {
      return int64_t{235};
    }
  } else if (al_truthy(min_p)) {
    return int64_t{246};
  } else {
    return int64_t{247};
  }
}

/// i64x2 signed min/max: v128.bitselect(a, b, i64x2.gt_s(b, a)) for min, bitselect(a, b, gt_s(a, b)) for max.
[[nodiscard]] AlVal xa_be_wasm_emit_v_i64mm(auto min_p, auto a, auto b, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(a, int64_t{123}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(b, int64_t{123}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto r2 = al_if(al_truthy(min_p), [&]() { return xa_be_wasm_vpush2(b, a, int64_t{217}, fx, al_tail(r1), al_head(r1)); }, [&]() { return xa_be_wasm_vpush2(a, b, int64_t{217}, fx, al_tail(r1), al_head(r1)); });
  return al_cons(xa_obj_wasm_simd(int64_t{82}, al_head(r2)), al_tail(r2));
}

/// i8x16 wrapping multiply: the even (low) bytes of the i16x8.extmul_low/high_i8x16_s products, by one shuffle.
[[nodiscard]] AlVal xa_be_wasm_emit_v_i8mul(auto a, auto b, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_vpush2(a, b, int64_t{156}, fx, mc, acc);
  const auto r1 = xa_be_wasm_vpush2(a, b, int64_t{157}, fx, al_tail(r0), al_head(r0));
  return al_cons(xa_obj_wasm_simd_bytes(
    int64_t{13},
    al_list(
      int64_t{0},
      int64_t{2},
      int64_t{4},
      int64_t{6},
      int64_t{8},
      int64_t{10},
      int64_t{12},
      int64_t{14},
      int64_t{16},
      int64_t{18},
      int64_t{20},
      int64_t{22},
      int64_t{24},
      int64_t{26},
      int64_t{28},
      int64_t{30}
    ),
    al_head(r1)
  ), al_tail(r1));
}

/// Push a lane-wise binary v.* op (add sub mul div min max and or xor cmpeq cmpgt) onto the Wasm stack, keeping
/// the exact AIR operand order of every float op so NaN payload selection matches the scalar -O1 code.
[[nodiscard]] AlVal xa_be_wasm_push_vbin(auto ins, auto op, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto ety = al_nth(int64_t{0}, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)));
  const auto code = xa_be_wasm_vbin_code(op, ety);
  const auto mm = (al_equal(op, "v.min") || al_equal(op, "v.max"));
  if (!al_is_null(code)) {
    return xa_be_wasm_vpush2(a, b, code, fx, mc, acc);
  } else if (al_truthy(mm) && al_truthy(xa_be_wasm_vfl_p(ety))) {
    return xa_be_wasm_vpush2(b, a, xa_be_wasm_vfmm_code(al_equal(op, "v.min"), ety), fx, mc, acc);
  } else if (al_truthy(mm) && al_equal(ety, "i64")) {
    return xa_be_wasm_emit_v_i64mm(al_equal(op, "v.min"), a, b, fx, mc, acc);
  } else if (al_equal(op, "v.mul") && al_equal(ety, "i8")) {
    return xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc);
  } else {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: ", al_cat(op, al_cat(" on ", ety)))));
  }
}

/// Lower a lane-wise binary v.* op into its v128 destination.
[[nodiscard]] AlVal xa_be_wasm_emit_vbin(auto ins, auto op, auto fx, auto mc, auto acc) {
  const auto d0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto r = xa_be_wasm_push_vbin(ins, op, fx, mc, acc);
  return al_cons(xa_be_wasm_set(d0, int64_t{123}, fx, al_head(r)), al_tail(r));
}

/// Push `v.sqrt` of `(vec f32 4)` (`f32x4.sqrt`, 227) or `(vec f64 2)` (`f64x2.sqrt`, 239) onto the Wasm stack.
[[nodiscard]] AlVal xa_be_wasm_push_vsqrt(auto ins, auto fx, auto mc, auto acc) {
  const auto src = al_head(xa_air_inst_args(ins));
  const auto ety = al_nth(int64_t{0}, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
  const auto code = [&]() -> AlVal {
    if (al_equal(ety, "f32")) {
      return int64_t{227};
    } else if (al_equal(ety, "f64")) {
      return int64_t{239};
    } else {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: v.sqrt on ", ety)));
    }
  }();
  const auto r = xa_be_wasm_op(src, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(xa_obj_wasm_simd(code, al_head(r)), al_tail(r));
}

/// Lower `v.sqrt` into its v128 destination, lane-wise IEEE-754 exactly like `l.fsqrt`.
[[nodiscard]] AlVal xa_be_wasm_emit_vsqrt(auto ins, auto fx, auto mc, auto acc) {
  const auto d0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto r = xa_be_wasm_push_vsqrt(ins, fx, mc, acc);
  return al_cons(xa_be_wasm_set(d0, int64_t{123}, fx, al_head(r)), al_tail(r));
}

/// Push lane k of float vector op as an f64 (f32 lanes promoted exactly). Returns (acc . mc).
[[nodiscard]] AlVal xa_be_wasm_vlane_f64(auto op, auto ety, auto k, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_op(op, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(al_if(al_equal(ety, "f32"), [&]() { return al_cons(int64_t{187}, xa_obj_wasm_simd_lane(int64_t{31}, k, al_head(r))); }, [&]() { return xa_obj_wasm_simd_lane(int64_t{33}, k, al_head(r)); }), al_tail(r));
}

/// Push lane k of integer vector op as an i64, sign-extended from the lane width. Returns (acc . mc).
[[nodiscard]] AlVal xa_be_wasm_vlane_i64(auto op, auto ety, auto k, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_op(op, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(xa_be_wasm_str_case(
    ety,
    "i8"(al_cons(int64_t{172}, xa_obj_wasm_simd_lane(int64_t{21}, k, al_head(r)))),
    "i16"(al_cons(int64_t{172}, xa_obj_wasm_simd_lane(int64_t{24}, k, al_head(r)))),
    "i32"(al_cons(int64_t{172}, xa_obj_wasm_simd_lane(int64_t{27}, k, al_head(r)))),
    else_(xa_obj_wasm_simd_lane(int64_t{29}, k, al_head(r)))
  ), al_tail(r));
}

/// Prepend n lanes of the eb-byte little-endian two's-complement image of integer v (v128.const immediate bytes).
[[nodiscard]] AlVal xa_be_wasm_vconst_rep(auto v, auto eb, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_wasm_vconst_rep(v, eb, al_fx_sub(n, int64_t{1}), xa_obj_wasm_le(v, eb, acc));
  }
}

/// Lower v.broadcast: an integer immediate on integer lanes becomes v128.const (the low lane bits of the value), any
/// other source a splat (i64 sources wrapped to i32 for i8/i16/i32 lanes, which keeps the low lane bits exactly).
[[nodiscard]] AlVal xa_be_wasm_emit_vpack(auto ins, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto rem = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto a0 = al_nth(int64_t{0}, rem);
  const auto a1 = al_nth(int64_t{1}, rem);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto hi_p = al_equal(op, "v.packh");
  const auto vec_p = al_or(hi_p, [&]() -> AlVal { return xa_air_v_vec_type_p(xa_be_wasm_vop_ty(a0, fx)); });
  if (al_truthy(vec_p)) {
    const auto r0 = xa_be_wasm_op(a0, int64_t{123}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(a1, int64_t{123}, nullptr, fx, al_tail(r0), al_head(r0));
    const auto lanes = [&]() -> AlVal {
      if (al_truthy(hi_p)) {
        return sexp(
          int64_t{8},
          int64_t{9},
          int64_t{10},
          int64_t{11},
          int64_t{12},
          int64_t{13},
          int64_t{14},
          int64_t{15},
          int64_t{24},
          int64_t{25},
          int64_t{26},
          int64_t{27},
          int64_t{28},
          int64_t{29},
          int64_t{30},
          int64_t{31}
        );
      } else {
        return sexp(
          int64_t{0},
          int64_t{1},
          int64_t{2},
          int64_t{3},
          int64_t{4},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{16},
          int64_t{17},
          int64_t{18},
          int64_t{19},
          int64_t{20},
          int64_t{21},
          int64_t{22},
          int64_t{23}
        );
      }
    }();
    const auto s1 = xa_obj_wasm_simd_bytes(int64_t{13}, lanes, al_head(r1));
    return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{123}, fx, s1), al_tail(r1));
  } else {
    const auto r0 = xa_be_wasm_op(a0, int64_t{124}, nullptr, fx, mc, acc);
    const auto s0 = xa_obj_wasm_simd(int64_t{20}, al_head(r0));
    const auto r1 = xa_be_wasm_op(a1, int64_t{124}, nullptr, fx, al_tail(r0), s0);
    const auto s1 = xa_obj_wasm_simd_lane(int64_t{34}, int64_t{1}, al_head(r1));
    return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{123}, fx, s1), al_tail(r1));
  }
}

[[nodiscard]] AlVal xa_be_wasm_emit_vbcast(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto has_ty = al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"));
  const auto src = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto vi = xa_be_wasm_vinfo(al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_param_type(d); }));
  const auto ety = al_nth(int64_t{0}, vi);
  const auto fl = xa_be_wasm_vfl_p(ety);
  const auto r = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(src), al_sym("imm-i")) && (!al_truthy(fl))) {
      return al_cons(xa_be_wasm_vconst_rep(
        xa_air_v_op_arg1(src),
        al_nth(int64_t{2}, vi),
        al_nth(int64_t{1}, vi),
        xa_obj_wasm_simd(int64_t{12}, acc)
      ), mc);
    } else {
      const auto r0 = xa_be_wasm_op(
        src,
        [&]() -> AlVal {
          if (al_equal(ety, "f64")) {
            return int64_t{124};
          } else if (al_equal(ety, "f32")) {
            return int64_t{125};
          } else {
            return int64_t{126};
          }
        }(),
        nullptr,
        fx,
        mc,
        acc
      );
      const auto a0 = al_if((al_truthy(fl) || al_equal(ety, "i64")), [&]() { return al_head(r0); }, [&]() { return al_cons(int64_t{167}, al_head(r0)); });
      return al_cons(xa_obj_wasm_simd(
        xa_be_wasm_str_case(
          ety,
          "i8"(int64_t{15}),
          "i16"(int64_t{16}),
          "i32"(int64_t{17}),
          "i64"(int64_t{18}),
          "f32"(int64_t{19}),
          else_(int64_t{20})
        ),
        a0
      ), al_tail(r0));
    }
  }();
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{123}, fx, al_head(r)), al_tail(r));
}

/// Lower v.extract of scalar lane k: integer lanes sign-extended into the i64 local (the canonical narrow form, as
/// AArch64 SMOV), float lanes into their f32/f64 local. Vector-part extraction needs a 256-bit source and fails closed.
[[nodiscard]] AlVal xa_be_wasm_emit_vextract(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto rem = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto src = al_nth(int64_t{0}, rem);
  const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, rem));
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx));
  const auto ety = al_nth(int64_t{0}, vi);
  const auto chk = [&]() -> AlVal {
    if (al_is_pair(xa_air_v_param_type(d)) ||
      (!al_is_int(k)) ||
      (k < int64_t{0}) ||
      (k >= al_nth(int64_t{1}, vi))) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: v.extract lane ", al_format_sexp(al_nth(int64_t{1}, rem)))));
    } else {
      return true;
    }
  }();
  const auto r = al_if(al_truthy(xa_be_wasm_vfl_p(ety)), [&]() { return xa_be_wasm_op(src, int64_t{123}, nullptr, fx, mc, acc); }, [&]() { return xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc); });
  const auto pr = [&]() -> AlVal {
    if (al_equal(ety, "f32")) {
      return al_cons(int64_t{125}, xa_obj_wasm_simd_lane(int64_t{31}, k, al_head(r)));
    } else if (al_equal(ety, "f64")) {
      return al_cons(int64_t{124}, xa_obj_wasm_simd_lane(int64_t{33}, k, al_head(r)));
    } else {
      return al_cons(int64_t{126}, al_head(r));
    }
  }();
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), al_head(pr), fx, al_tail(pr)), al_tail(r));
}

/// Lower v.movemask: the lane sign bits in lane order (bit i from lane i, like pmovmskb / movmskps) through
/// i8x16/i16x8/i32x4/i64x2.bitmask, zero-extended to the i64 destination.
[[nodiscard]] AlVal xa_be_wasm_emit_vmovemask(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto src = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
  const auto ety = al_nth(int64_t{0}, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
  const auto code = [&]() -> AlVal {
    if (al_equal(ety, "i8")) {
      return int64_t{100};
    } else if (al_equal(ety, "i16")) {
      return int64_t{132};
    } else if (al_equal(ety, "i32") || al_equal(ety, "f32")) {
      return int64_t{164};
    } else {
      return int64_t{196};
    }
  }();
  const auto r = xa_be_wasm_op(src, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))),
    int64_t{126},
    fx,
    al_cons(int64_t{173}, xa_obj_wasm_simd(code, al_head(r)))
  ), al_tail(r));
}

/// Lower v.widen of the low lanes to double width (the verified forms): i64x2.extend_low_i32x4_s for i32 -> i64 and
/// f64x2.promote_low_f32x4 for f32 -> f64.
[[nodiscard]] AlVal xa_be_wasm_emit_vwiden(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto has_ty = al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"));
  const auto src = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dety = al_nth(int64_t{0}, xa_be_wasm_vinfo(al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_param_type(d); })));
  const auto sety = al_nth(int64_t{0}, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
  const auto code = [&]() -> AlVal {
    if (al_equal(dety, "i64") && al_equal(sety, "i32")) {
      return int64_t{199};
    } else if (al_equal(dety, "f64") && al_equal(sety, "f32")) {
      return int64_t{95};
    } else {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: v.widen ", al_cat(sety, al_cat(" -> ", dety)))));
    }
  }();
  const auto r = xa_be_wasm_op(src, int64_t{123}, nullptr, fx, mc, acc);
  return al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(d),
    int64_t{123},
    fx,
    xa_obj_wasm_simd(code, al_head(r))
  ), al_tail(r));
}

/// Fold integer lanes k..n-1 of src into the i64 accumulator local tb with reduction rop (min/max select the lane
/// on lane < acc / lane > acc, as the AArch64 csel fold).
[[nodiscard]] AlVal xa_be_wasm_vred_i(auto rop, auto src, auto ety, auto k, auto n, auto fx, auto mc, auto acc) {
  if (k >= n) {
    return al_cons(acc, mc);
  } else {
    const auto tb = al_get(fx, "tb");
    const auto tc = al_get(fx, "tc");
    const auto r = xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc);
    const auto a1 = [&]() -> AlVal {
      if (al_equal(rop, "min") || al_equal(rop, "max")) {
        return xa_be_wasm_asm(
          al_head(r),
          lset(tc),
          lget(tc),
          lget(tb),
          lget(tc),
          lget(tb),
          op((al_equal(rop, "min") ? int64_t{83} : int64_t{85})),
          select(),
          lset(tb)
        );
      } else {
        return xa_be_wasm_asm(
          al_head(r),
          lget(tb),
          op(
            xa_be_wasm_str_case(
              rop,
              "mul"(int64_t{126}),
              "and"(int64_t{131}),
              "or"(int64_t{132}),
              "xor"(int64_t{133}),
              "add"(int64_t{124}),
              else_(al_error(al_cat("unsupported on wasm32: v.reduce ", rop)))
            )
          ),
          lset(tb)
        );
      }
    }();
    return xa_be_wasm_vred_i(rop, src, ety, al_fx_add(k, int64_t{1}), n, fx, al_tail(r), a1);
  }
}

/// Fold float lanes k..n-1 of src into the f64 accumulator local tf: add/mul in lane order, min/max keeping a NaN
/// accumulator, else taking a NaN lane, else the ordered min/max (the AArch64 kit's fold, bit for bit).
[[nodiscard]] AlVal xa_be_wasm_vred_f(auto rop, auto src, auto ety, auto k, auto n, auto fx, auto mc, auto acc) {
  if (k >= n) {
    return al_cons(acc, mc);
  } else {
    const auto tf = al_get(fx, "tf");
    const auto tf2 = al_get(fx, "tf2");
    const auto r = xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc);
    const auto a1 = [&]() -> AlVal {
      if (al_equal(rop, "min") || al_equal(rop, "max")) {
        return xa_be_wasm_asm(
          al_head(r),
          lset(tf2),
          lget(tf),
          lget(tf2),
          lget(tf),
          lget(tf),
          op(int64_t{98}),
          lget(tf),
          lget(tf2),
          op((al_equal(rop, "min") ? int64_t{101} : int64_t{102})),
          op(int64_t{114}),
          select(),
          lset(tf)
        );
      } else {
        return xa_be_wasm_asm(
          al_head(r),
          lset(tf2),
          lget(tf),
          lget(tf2),
          op(
            xa_be_wasm_str_case(
              rop,
              "mul"(int64_t{162}),
              "add"(int64_t{160}),
              else_(al_error(al_cat("unsupported on wasm32: v.reduce ", rop)))
            )
          ),
          lset(tf)
        );
      }
    }();
    return xa_be_wasm_vred_f(rop, src, ety, al_fx_add(k, int64_t{1}), n, fx, al_tail(r), a1);
  }
}

/// Keep the reduction accumulator on the stack in lane order, including f32's wide intermediate.
[[nodiscard]] AlVal xa_be_wasm_vred_stack(auto code, auto src, auto ety, auto k, auto n, auto fx, auto mc, auto acc) {
  if (k >= n) {
    return al_cons(acc, mc);
  } else {
    const auto r = al_if(al_truthy(xa_be_wasm_vfl_p(ety)), [&]() { return xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc); }, [&]() { return xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc); });
    return xa_be_wasm_vred_stack(
      code,
      src,
      ety,
      al_fx_add(k, int64_t{1}),
      n,
      fx,
      al_tail(r),
      al_if((k == int64_t{0}), [&]() { return al_head(r); }, [&]() { return al_cons(code, al_head(r)); })
    );
  }
}

/// Select a stack-fold instruction only where the scalar lane order and operand types stay unchanged.
[[nodiscard]] AlVal xa_be_wasm_vred_stack_op(auto rop, auto ety) {
  if (al_truthy(xa_be_wasm_vfl_p(ety))) {
    return xa_be_wasm_str_case(rop, "add"(int64_t{160}), "mul"(int64_t{162}), else_(nullptr));
  } else {
    return xa_be_wasm_str_case(
      rop,
      "add"(int64_t{124}),
      "mul"(int64_t{126}),
      "and"(int64_t{131}),
      "or"(int64_t{132}),
      "xor"(int64_t{133}),
      else_(nullptr)
    );
  }
}

/// Lower v.reduce (add mul and or xor min max, default add) of all lanes in lane order: integer lanes in i64 then
/// wrapped to the lane width, float lanes in f64 with one final rounding for f32.
[[nodiscard]] AlVal xa_be_wasm_emit_vreduce(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto has_rop = al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"));
  const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(al_str(xa_air_v_op_arg1(al_head(args)))); }, [&]() { return "add"; });
  const auto rem = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto src = al_if(al_eq(xa_air_v_op_tag(al_head(rem)), al_sym("imm-type")), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return al_head(rem); });
  const auto vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx));
  const auto ety = al_nth(int64_t{0}, vi);
  const auto d0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto code = xa_be_wasm_vred_stack_op(rop, ety);
  if (!al_is_null(code)) {
    const auto r = xa_be_wasm_vred_stack(code, src, ety, int64_t{0}, al_nth(int64_t{1}, vi), fx, mc, acc);
    const auto a = al_head(r);
    return al_cons([&]() -> AlVal {
      if (al_equal(ety, "f32")) {
        return xa_be_wasm_set(d0, int64_t{125}, fx, al_cons(int64_t{182}, a));
      } else if (al_equal(ety, "f64")) {
        return xa_be_wasm_set(d0, int64_t{124}, fx, a);
      } else {
        return xa_be_wasm_set(d0, int64_t{126}, fx, xa_be_wasm_wrap(ety, a));
      }
    }(), al_tail(r));
  } else if (al_truthy(xa_be_wasm_vfl_p(ety))) {
    const auto tf = al_get(fx, "tf");
    const auto r0 = xa_be_wasm_vlane_f64(src, ety, int64_t{0}, fx, mc, acc);
    const auto r1 = xa_be_wasm_vred_f(
      rop,
      src,
      ety,
      int64_t{1},
      al_nth(int64_t{1}, vi),
      fx,
      al_tail(r0),
      xa_obj_wasm_local_set(tf, al_head(r0))
    );
    const auto a2 = xa_obj_wasm_local_get(tf, al_head(r1));
    return al_cons(al_if(al_equal(ety, "f32"), [&]() { return xa_be_wasm_set(d0, int64_t{125}, fx, al_cons(int64_t{182}, a2)); }, [&]() { return xa_be_wasm_set(d0, int64_t{124}, fx, a2); }), al_tail(r1));
  } else {
    const auto tb = al_get(fx, "tb");
    const auto r0 = xa_be_wasm_vlane_i64(src, ety, int64_t{0}, fx, mc, acc);
    const auto r1 = xa_be_wasm_vred_i(
      rop,
      src,
      ety,
      int64_t{1},
      al_nth(int64_t{1}, vi),
      fx,
      al_tail(r0),
      xa_obj_wasm_local_set(tb, al_head(r0))
    );
    return al_cons(xa_be_wasm_set(
      d0,
      int64_t{126},
      fx,
      xa_be_wasm_wrap(ety, xa_obj_wasm_local_get(tb, al_head(r1)))
    ), al_tail(r1));
  }
}

/// SIMD128-lowered v.* ops beyond v.load / v.store / v.zeroupper (used by the fail-closed pre-scan).
[[nodiscard]] AlVal xa_be_wasm_simd_op_p(auto op) {
  return (al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max") ||
    al_equal(op, "v.and") ||
    al_equal(op, "v.or") ||
    al_equal(op, "v.xor") ||
    al_equal(op, "v.cmpeq") ||
    al_equal(op, "v.cmpgt") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "v.sdot") ||
    al_equal(op, "v.broadcast") ||
    al_equal(op, "v.pack") ||
    al_equal(op, "v.packh") ||
    al_equal(op, "v.extract") ||
    al_equal(op, "v.movemask") ||
    al_equal(op, "v.widen") ||
    al_equal(op, "v.reduce") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow"));
}

/// Whether op is a v.* vector op (the fail-closed pre-scan width-checks every one of them).
[[nodiscard]] AlVal xa_be_wasm_vop_p(auto op) {
  return (al_is_str(op) &&
    (al_len(op) > int64_t{2}) &&
    al_equal(al_sub(op, int64_t{0}, int64_t{2}), "v."));
}

/// Whether vector type ty is a 16-byte (vec T N), the only width SIMD128 holds in one v128.
[[nodiscard]] AlVal xa_be_wasm_v128_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_eq(al_head(ty), al_sym("vec")) &&
    (al_nth(int64_t{3}, xa_be_x64_vec_info(ty)) == int64_t{16}));
}

/// Whether any vector type among the dsts types is not 16 bytes wide.
[[nodiscard]] AlVal xa_be_wasm_v_wide_dsts_p(auto dsts) {
  if (al_is_null(dsts)) {
    return nullptr;
  } else if (al_truthy(xa_be_wasm_v_wide_ty_p(xa_air_v_param_type(al_head(dsts))))) {
    return true;
  } else {
    return xa_be_wasm_v_wide_dsts_p(al_tail(dsts));
  }
}

/// Whether ty is a (vec T N) type that is not 16 bytes wide (scalar types are never wide).
[[nodiscard]] AlVal xa_be_wasm_v_wide_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_eq(al_head(ty), al_sym("vec")) &&
    (!al_truthy(xa_be_wasm_v128_ty_p(ty))));
}

/// Whether v.* op names a vector type SIMD128 cannot hold: a v.load / v.store whose leading imm-type is not a 16-byte
/// vector, any other v.* op whose leading imm-type or result is a vector of another width (every vector operand is
/// some v.* op's result, so checking all of them covers every operand too).
[[nodiscard]] AlVal xa_be_wasm_v_wide_p(auto op, auto args, auto dsts) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto ty = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("imm-type")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
  if (al_equal(op, "v.load") || al_equal(op, "v.store")) {
    return (!al_truthy(xa_be_wasm_v128_ty_p(ty)));
  } else if (al_truthy(xa_be_wasm_v_wide_ty_p(ty))) {
    return true;
  } else {
    return xa_be_wasm_v_wide_dsts_p(dsts);
  }
}

/// Pass 1 of bytecode peephole: elide single-use `local.set L; local.get L`, self-copy `local.get L; local.set L`,
/// dead `local.tee L` (0 gets), and turn dead `local.set L` into `drop`.
[[nodiscard]] AlVal xa_be_wasm_peep_dead_rw(auto xs, auto np, auto gc, auto sc, auto tc, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_peep_dead_rw(al_tail(xs), np, gc, sc, tc, al_cons(al_head(xs), acc));
  } else if (al_head(xs) == int64_t{34}) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r1);
    if ((idx >= np) && al_is_null(al_get(gc, idx))) {
      return xa_be_wasm_peep_dead_rw(al_tail(r1), np, gc, sc, tc, acc);
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{34}, al_tail(xs), al_cons(int64_t{34}, acc));
      return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
    }
  } else if (al_head(xs) == int64_t{32}) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r1);
    const auto sk = xa_obj_wasm_pp_skip_dbg(al_tail(r1), acc);
    const auto r2 = al_head(sk);
    if (al_is_pair(r2) &&
      (!al_is_pair(al_head(r2))) &&
      (al_head(r2) == int64_t{33}) &&
      (al_head(xa_obj_wasm_pp_uleb(al_tail(r2), int64_t{0}, int64_t{1})) == idx)) {
      return xa_be_wasm_peep_dead_rw(
        al_tail(xa_obj_wasm_pp_uleb(al_tail(r2), int64_t{0}, int64_t{1})),
        np,
        gc,
        sc,
        tc,
        al_tail(sk)
      );
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{32}, al_tail(xs), al_cons(int64_t{32}, acc));
      return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
    }
  } else if (al_head(xs) == int64_t{33}) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r1);
    const auto rest = al_tail(r1);
    if ((idx >= np) && al_is_null(al_get(gc, idx)) && al_is_null(al_get(tc, idx))) {
      return xa_be_wasm_peep_dead_rw(rest, np, gc, sc, tc, al_cons(int64_t{26}, acc));
    } else if ((idx >= np) &&
      al_equal(al_get(sc, idx), int64_t{1}) &&
      al_equal(al_get(gc, idx), int64_t{1}) &&
      al_is_null(al_get(tc, idx))) {
      const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
      const auto rest2 = al_head(sk);
      if (al_is_pair(rest2) && (!al_is_pair(al_head(rest2))) && (al_head(rest2) == int64_t{32})) {
        const auto r2 = xa_obj_wasm_pp_uleb(al_tail(rest2), int64_t{0}, int64_t{1});
        if (al_head(r2) == idx) {
          return xa_be_wasm_peep_dead_rw(al_tail(r2), np, gc, sc, tc, al_tail(sk));
        } else {
          const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{33}, al_tail(xs), al_cons(int64_t{33}, acc));
          return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
        }
      } else {
        const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{33}, al_tail(xs), al_cons(int64_t{33}, acc));
        return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{33}, al_tail(xs), al_cons(int64_t{33}, acc));
      return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
    }
  } else {
    const auto cp = xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), al_cons(al_head(xs), acc));
    return xa_be_wasm_peep_dead_rw(al_head(cp), np, gc, sc, tc, al_tail(cp));
  }
}

/// Fold identity `i32.const 1; i32.and` (after bool), `i32.const -1; i32.and`, or `i64.const -1; i64.and`.
[[nodiscard]] AlVal xa_be_wasm_peep_and_id(auto and_op, auto next_prev, auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == and_op)) {
    return al_list(al_tail(r), next_prev, al_tail(sk));
  } else {
    return nullptr;
  }
}

/// Match `i64.const 3; i64.shl; [i64.const 8*K; i64.add/sub;] i64.const 3; i64.shr_s` right after a 32-bit or
/// narrower i64 producer (`i64.extend_i32_{s,u}` or `i64.load{8,16,32}_{s,u}`), unscaling `8*K -> K` (saving 6+ B).
[[nodiscard]] AlVal xa_be_wasm_peep_narrow_unscale(auto after_prod, auto acc_prod) {
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(after_prod, acc_prod);
  const auto r1 = al_head(sk1);
  if (!(al_is_pair(r1) &&
    (!al_is_pair(al_head(r1))) &&
    (al_head(r1) == int64_t{66}) &&
    al_is_pair(al_tail(r1)) &&
    (!al_is_pair(al_head(al_tail(r1)))) &&
    (al_head(al_tail(r1)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r1)), al_tail(sk1));
    const auto r2 = al_head(sk2);
    if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{134}))) {
      return nullptr;
    } else {
      const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(r2), al_tail(sk2));
      const auto r3 = al_head(sk3);
      if (!(al_is_pair(r3) &&
        (!al_is_pair(al_head(r3))) &&
        (al_head(r3) == int64_t{66}) &&
        al_is_pair(al_tail(r3)))) {
        return nullptr;
      } else {
        const auto sl = xa_be_wasm_peep_sleb(al_tail(r3), int64_t{0}, int64_t{1});
        const auto cv = al_head(sl);
        const auto sk4 = xa_obj_wasm_pp_skip_dbg(al_tail(sl), al_tail(sk3));
        const auto r4 = al_head(sk4);
        if (al_equal(cv, int64_t{3}) &&
          al_is_pair(r4) &&
          (!al_is_pair(al_head(r4))) &&
          (al_head(r4) == int64_t{135})) {
          return al_list(al_tail(r4), nullptr, al_tail(sk4));
        } else if (al_is_int(cv) &&
          (cv >= int64_t{-2147483648}) &&
          (cv <= int64_t{2147483640}) &&
          ((cv & int64_t{7}) == int64_t{0}) &&
          al_is_pair(r4) &&
          (!al_is_pair(al_head(r4))) &&
          ((al_head(r4) == int64_t{124}) || (al_head(r4) == int64_t{125}))) {
          const auto aop = al_head(r4);
          const auto sk5 = xa_obj_wasm_pp_skip_dbg(al_tail(r4), al_tail(sk4));
          const auto r5 = al_head(sk5);
          if (!(al_is_pair(r5) &&
            (!al_is_pair(al_head(r5))) &&
            (al_head(r5) == int64_t{66}) &&
            al_is_pair(al_tail(r5)) &&
            (!al_is_pair(al_head(al_tail(r5)))) &&
            (al_head(al_tail(r5)) == int64_t{3}))) {
            return nullptr;
          } else {
            const auto sk6 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r5)), al_tail(sk5));
            const auto r6 = al_head(sk6);
            if (al_is_pair(r6) && (!al_is_pair(al_head(r6))) && (al_head(r6) == int64_t{135})) {
              const auto k = al_shr(cv, int64_t{3});
              const auto a1 = al_if((k == int64_t{0}), [&]() { return al_tail(sk6); }, [&]() { return al_cons(aop, xa_obj_wasm_i64_const(k, al_tail(sk6))); });
              return al_list(al_tail(r6), nullptr, a1);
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
}

/// Classify function name `nm` + approximate token count `ntok` into a 1-char LZ77 cluster prefix:
/// "0" = runtime `rt_*`, "1" = small getters/stubs (`<= 45` tokens), "2" = `make-*` constructors, "3" = other.
// local
[[nodiscard]] AlVal xa_be_wasm_kind_pfx(auto nm, auto ntok) {
  const auto n = al_len(nm);
  if ((n >= int64_t{3}) && al_equal(al_sub(nm, int64_t{0}, int64_t{3}), "rt_")) {
    return "0";
  } else if (ntok <= int64_t{45}) {
    return "1";
  } else if (al_truthy([&]() -> AlVal {
    const auto sl = al_string_find(nm, "/make-", int64_t{0});
    return ((sl >= int64_t{0}) ||
      ((n >= int64_t{5}) && al_equal(al_sub(nm, int64_t{0}, int64_t{5}), "make-")));
  }())) {
    return "2";
  } else {
    return "3";
  }
}

/// Build map `old-idx -> func-name` from `nms` starting at `i`.
[[nodiscard]] AlVal xa_be_wasm_nm_map(auto nms, auto i, auto m) {
  if (al_is_null(nms)) {
    return m;
  } else {
    return xa_be_wasm_nm_map(al_tail(nms), al_fx_add(i, int64_t{1}), al_put(m, i, al_head(nms)));
  }
}

/// Lexicographic byte comparison `a < b` (tail-recursive, Stage-0 safe).
// local
[[nodiscard]] AlVal xa_be_wasm_str_lt(auto a, auto b, auto i, auto na, auto nb) {
  if (i >= na) {
    return (na < nb);
  } else if (i >= nb) {
    return nullptr;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca == cb) {
      return xa_be_wasm_str_lt(a, b, al_fx_add(i, int64_t{1}), na, nb);
    } else {
      return (ca < cb);
    }
  }
}

/// Compare two `(name . (old-idx . fn-rec))` entries by `(name, old-idx)` ascending.
// local
[[nodiscard]] AlVal xa_be_wasm_nm_lt(auto a, auto b) {
  const auto sa = al_head(a);
  const auto sb = al_head(b);
  if (al_equal(sa, sb)) {
    return (al_head(al_tail(a)) < al_head(al_tail(b)));
  } else {
    return xa_be_wasm_str_lt(sa, sb, int64_t{0}, al_len(sa), al_len(sb));
  }
}

/// Merge two name-sorted entry lists.
// local
[[nodiscard]] AlVal xa_be_wasm_nm_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_obj_wasm_bs(b, acc);
  } else if (al_is_null(b)) {
    return xa_obj_wasm_bs(a, acc);
  } else if (al_truthy(xa_be_wasm_nm_lt(al_head(a), al_head(b)))) {
    return xa_be_wasm_nm_merge(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_be_wasm_nm_merge(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Merge adjacent sorted run pairs in one tail-recursive pass.
// local
[[nodiscard]] AlVal xa_be_wasm_nm_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return acc;
  } else if (al_is_null(al_tail(runs))) {
    return al_cons(al_head(runs), acc);
  } else {
    return xa_be_wasm_nm_pass(
      al_tail(al_tail(runs)),
      al_cons(al_reverse(xa_be_wasm_nm_merge(al_head(runs), al_head(al_tail(runs)), nullptr)), acc)
    );
  }
}

/// Repeatedly merge name-sorted runs until one sorted list remains (tail-recursive, Stage-0 safe).
// local
[[nodiscard]] AlVal xa_be_wasm_nm_fold(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_be_wasm_nm_fold(xa_be_wasm_nm_pass(runs, nullptr));
  }
}

/// Count non-`dbg` tokens in a reversed body so `-g` DWARF markers never alter LZ77 function clustering.
// local
[[nodiscard]] AlVal xa_be_wasm_nodbg_len(auto xs, auto n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_is_pair(al_head(xs)) && al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
    return xa_be_wasm_nodbg_len(al_tail(xs), n);
  } else {
    return xa_be_wasm_nodbg_len(al_tail(xs), al_fx_add(n, int64_t{1}));
  }
}

/// Re-key cold hot-entries with `((cat kind-pfx nm) . (old-idx . fn-rec))` for LZ77-friendly clustering.
// local
[[nodiscard]] AlVal xa_be_wasm_rekey_nm(auto es, auto nm_m, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto idx = al_head(al_tail(e));
    const auto rev_body = al_nth(int64_t{2}, al_tail(al_tail(e)));
    const auto nm = [&]() -> AlVal {
      const auto v = al_get(nm_m, idx);
      if (al_is_null(v)) {
        return "";
      } else {
        return v;
      }
    }();
    const auto k = al_cat(xa_be_wasm_kind_pfx(nm, xa_be_wasm_nodbg_len(rev_body, int64_t{0})), nm);
    return xa_be_wasm_rekey_nm(al_tail(es), nm_m, al_cons(al_cons(k, al_tail(e)), acc));
  }
}

/// Partition hot-entries `es` into `(cons named unnamed)` using `nm-m`, keeping unnamed thunks for the contiguous tail.
// local
[[nodiscard]] AlVal xa_be_wasm_split_named(auto es, auto nm_m, auto named, auto unnamed) {
  if (al_is_null(es)) {
    return al_cons(al_reverse(named), al_reverse(unnamed));
  } else {
    const auto e = al_head(es);
    const auto idx = al_head(al_tail(e));
    if (al_is_null(xa_be_wasm_debug_name(al_get(nm_m, idx)))) {
      return xa_be_wasm_split_named(
        al_tail(es),
        nm_m,
        named,
        al_cons(al_cons("", al_tail(e)), unnamed)
      );
    } else {
      return xa_be_wasm_split_named(al_tail(es), nm_m, al_cons(e, named), unnamed);
    }
  }
}

/// Order surviving functions for `--wasm-compact`: top `128 - nimp` hottest named callees in 1-byte ULEB128 indices,
/// remaining named functions clustered by `(kind, name)` for Gzip LZ77 matches, and unnamed thunks at the tail.
// local
[[nodiscard]] AlVal xa_be_wasm_compact_order(auto fs, auto nimp, auto seen, auto all_nms) {
  const auto cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, AlMap{});
  const auto sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, nullptr));
  const auto nm_m = xa_be_wasm_nm_map(all_nms, int64_t{0}, AlMap{});
  const auto part = xa_be_wasm_split_named(sorted, nm_m, nullptr, nullptr);
  const auto sp = xa_obj_wasm_pp_split(al_head(part), al_fx_sub(int64_t{128}, nimp), nullptr);
  const auto hot = al_head(sp);
  const auto cold = xa_be_wasm_nm_fold(xa_obj_elf_singletons(xa_be_wasm_rekey_nm(al_tail(sp), nm_m, nullptr), nullptr));
  const auto thunks = xa_be_wasm_nm_fold(xa_obj_elf_singletons(al_tail(part), nullptr));
  return xa_append_fast(hot, xa_append_fast(cold, thunks));
}

/// Compact Wasm32 shaker: places the top `128 - nimp` hottest named callees in 1-byte ULEB128 indices `nimp..127`,
/// clusters remaining named functions by `(kind, name)` for Gzip LZ77 matches, and keeps unnamed thunks at the tail.
[[nodiscard]] AlVal xa_be_wasm_shake_compact(auto fs, auto nimp, auto roots, auto all_nms) {
  const auto seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, AlMap{}), AlMap{});
  const auto imp_m = xa_obj_wasm_pp_imp_map(int64_t{0}, nimp, AlMap{});
  if (al_fx_add(nimp, al_len(seen)) <= int64_t{128}) {
    const auto remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
    return al_cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, nullptr), remap);
  } else {
    const auto ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms);
    const auto remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m);
    return al_cons(xa_obj_wasm_pp_hot_keep(ordered, remap, nullptr), remap);
  }
}

/// Like `xa-be-wasm-shake-compact`, returning `(list funcs remap exact-dbg-rows lmaps)` so `-g` preserves exact Code bytes.
[[nodiscard]] AlVal xa_be_wasm_shake_compact_dbg(auto fs, auto nimp, auto roots, auto all_nms) {
  const auto seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, AlMap{}), AlMap{});
  const auto imp_m = xa_obj_wasm_pp_imp_map(int64_t{0}, nimp, AlMap{});
  if (al_fx_add(nimp, al_len(seen)) <= int64_t{128}) {
    const auto remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
    const auto kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, nullptr, nullptr, nullptr);
    return al_list(al_nth(int64_t{0}, kr), remap, al_nth(int64_t{1}, kr), al_nth(int64_t{2}, kr));
  } else {
    const auto ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms);
    const auto remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m);
    const auto kr = xa_obj_wasm_pp_hot_keep_dbg(ordered, remap, nullptr, nullptr, nullptr);
    return al_list(al_nth(int64_t{0}, kr), remap, al_nth(int64_t{1}, kr), al_nth(int64_t{2}, kr));
  }
}

/// True when operand `opnd` is a non-heap-pointer immediate (`imm-i` within 61-bit fixnum range, or `imm-nil`/`imm-true`/`imm-bool`).
/// Rejects wide BigInt `imm-i` constants (which lower to heap BigInt objects via `xbig_*` and MUST stay GC-rooted).
// local
[[nodiscard]] AlVal xa_be_wasm_imm_const_opnd_p(auto opnd) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-nil")) ||
    al_eq(tg, al_sym("imm-true")) ||
    al_eq(tg, al_sym("imm-bool"))) {
    return true;
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    return (al_is_int(v) &&
      (!al_is_f64(v)) &&
      (v >= int64_t{-1152921504606846976LL}) &&
      (v <= int64_t{1152921504606846975LL}));
  } else {
    return nullptr;
  }
}

/// True when any block in `blks[i..nb-1]` carries the `"handler"` attribute (in-function catch handler).
// local
[[nodiscard]] AlVal xa_be_wasm_imm_has_hnd_p(auto blks, int64_t i, int64_t nb) {
  if (i >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler"))) {
    return true;
  } else {
    return xa_be_wasm_imm_has_hnd_p(blks, al_fx_add(i, int64_t{1}), nb);
  }
}

/// Scan instructions of one block to collect proven non-heap-pointer (`fix` / `nil` / `t`) `val` names.
/// In block 0 before any GC safepoint (and only when `has-hnd` is false, so failed `chk_i64` cannot jump to an
/// in-function catch handler), `call.rt rt_wasm_chk_i64(v)` proves `v` is a tagged fixnum for its lifetime.
// local
[[nodiscard]] AlVal xa_be_wasm_imm_insts(auto insts, auto i, auto n, auto imm_m, auto imm_fns, auto blk0_p, auto has_hnd, auto safe_seen, auto empty_ng) {
  if (i >= n) {
    return imm_m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_sroa_dst1(ins);
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(dst) &&
        al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_truthy(xa_be_wasm_imm_const_opnd_p(al_head(args)))) {
        return al_put(imm_m, dst, true);
      } else if (al_truthy(dst) && al_equal(op, "l.tag.fix")) {
        return al_put(imm_m, dst, true);
      } else if (al_equal(op, "call.rt") && al_is_pair(args)) {
        const auto cn = xa_air_v_callee_name(args);
        if (al_truthy(dst) && (!al_truthy(has_hnd)) && al_equal(cn, "rt_wasm_sget_i64")) {
          return al_put(imm_m, dst, true);
        } else if (al_truthy(blk0_p) &&
          (!al_truthy(has_hnd)) &&
          (!al_truthy(safe_seen)) &&
          al_equal(cn, "rt_wasm_chk_i64") &&
          (xa_list_len(args) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
          return al_put(imm_m, xa_air_v_op_arg1(al_nth(int64_t{1}, args)), true);
        } else {
          return imm_m;
        }
      } else if (al_truthy(dst) &&
        (al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(args) &&
        (!(al_is_null(al_get(imm_fns, xa_air_v_callee_name(args)))))) {
        return al_put(imm_m, dst, true);
      } else {
        return imm_m;
      }
    }();
    const auto ss1 = al_or(
      safe_seen,
      [&]() -> AlVal {
        return al_and(blk0_p, [&]() -> AlVal { return xa_be_wasm_safepoint_p(ins, empty_ng); });
      }
    );
    return xa_be_wasm_imm_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      m1,
      imm_fns,
      blk0_p,
      has_hnd,
      ss1,
      empty_ng
    );
  }
}

/// Scan all blocks of `fn` to collect proven non-heap-pointer `val` names.
// local
[[nodiscard]] AlVal xa_be_wasm_imm_blks(auto blks, auto bi, auto nb, auto imm_m, auto imm_fns, auto has_hnd, auto empty_ng) {
  if (bi >= nb) {
    return imm_m;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto m1 = xa_be_wasm_imm_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      imm_m,
      imm_fns,
      (bi == int64_t{0}),
      has_hnd,
      nullptr,
      empty_ng
    );
    return xa_be_wasm_imm_blks(blks, al_fx_add(bi, int64_t{1}), nb, m1, imm_fns, has_hnd, empty_ng);
  }
}

/// True when every return terminator across `blks` yields a proven non-heap-pointer immediate (rejecting unknown forms).
// local
[[nodiscard]] AlVal xa_be_wasm_imm_rets_ok_p(auto blks, auto bi, auto nb, auto imm_m, auto imm_fns) {
  if (bi >= nb) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto ok = [&]() -> AlVal {
      if (al_equal(op, "ret")) {
        return al_and(
          (xa_list_len(ta) == int64_t{1}),
          [&]() -> AlVal {
            return al_or(
              xa_be_wasm_imm_const_opnd_p(al_head(ta)),
              [&]() -> AlVal {
                return (al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")) &&
                  (!(al_is_null(al_get(imm_m, xa_air_v_op_arg1(al_head(ta)))))));
              }
            );
          }
        );
      } else if (al_equal(op, "tailcall.rt")) {
        return (al_is_pair(ta) && al_equal(xa_air_v_callee_name(ta), "rt_wasm_sget_i64"));
      } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
        return (al_is_pair(ta) && (!(al_is_null(al_get(imm_fns, xa_air_v_callee_name(ta))))));
      } else if (al_equal(op, "jump") ||
        al_equal(op, "br") ||
        al_equal(op, "switch") ||
        al_equal(op, "trap") ||
        al_equal(op, "unreachable") ||
        al_equal(op, "h.case")) {
        return true;
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ok)) {
      return xa_be_wasm_imm_rets_ok_p(blks, al_fx_add(bi, int64_t{1}), nb, imm_m, imm_fns);
    } else {
      return nullptr;
    }
  }
}

/// Collect names of 1-val-return functions in `fns` whose return value is proven immediate (`fix`/`nil`/`t`).
[[nodiscard]] AlVal xa_be_wasm_imm_ret_round(auto fns, auto imm_fns, auto acc, auto empty_ng) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto rets = xa_air_fn_rets(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks);
    const auto ok = al_and(
      (xa_list_len(rets) == int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_head(rets), "val"),
          [&]() -> AlVal {
            return al_and(
              (nb > int64_t{0}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto hh = xa_be_wasm_imm_has_hnd_p(blks, int64_t{0}, nb);
                  const auto im = xa_be_wasm_imm_blks(blks, int64_t{0}, nb, AlMap{}, imm_fns, hh, empty_ng);
                  return xa_be_wasm_imm_rets_ok_p(blks, int64_t{0}, nb, im, imm_fns);
                }();
              }
            );
          }
        );
      }
    );
    return xa_be_wasm_imm_ret_round(
      al_tail(fns),
      imm_fns,
      al_if(al_truthy(ok), [&]() { return al_put(acc, xa_air_fn_name(fn), true); }, [&]() { return acc; }),
      empty_ng
    );
  }
}

/// Stamp `"nogc-imm"` fact onto proven immediate `val` entries in `vt` while preserving all 6 SSA metadata fields.
// local
[[nodiscard]] AlVal xa_be_wasm_stamp_vt(auto ks, auto vt) {
  if (al_is_null(ks)) {
    return vt;
  } else {
    const auto k = al_head(ks);
    const auto e = al_get(vt, k);
    const auto vt1 = [&]() -> AlVal {
      if (al_is_pair(e) &&
        al_equal(xa_be_wasm_tyname(al_nth(int64_t{1}, e)), "val") &&
        (!(al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, e), "fix")))) &&
        (!(al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, e), "nogc-imm"))))) {
        return al_put(vt, k, al_cons(al_nth(int64_t{0}, e), al_cons(al_nth(int64_t{1}, e), al_cons(al_cons("nogc-imm", al_nth(int64_t{2}, e)), al_tail(al_tail(al_tail(e)))))));
      } else {
        return vt;
      }
    }();
    return xa_be_wasm_stamp_vt(al_tail(ks), vt1);
  }
}

/// Stamp "nogc-imm" across all functions in `fns` using `imm-fns`.
[[nodiscard]] AlVal xa_be_wasm_stamp_imm_fns(auto fns, auto imm_fns, auto empty_ng, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks);
    const auto im = [&]() -> AlVal {
      if (nb > int64_t{0}) {
        return xa_be_wasm_imm_blks(
          blks,
          int64_t{0},
          nb,
          AlMap{},
          imm_fns,
          xa_be_wasm_imm_has_hnd_p(blks, int64_t{0}, nb),
          empty_ng
        );
      } else {
        return AlMap{};
      }
    }();
    const auto fn1 = [&]() -> AlVal {
      if (al_len(im) == int64_t{0}) {
        return fn;
      } else {
        const auto vt0 = xa_air_fn_valtbl(fn);
        const auto vt1 = xa_be_wasm_stamp_vt(al_map_keys(im), vt0);
        return xa_air_mk_fn(
          xa_air_fn_name(fn),
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          blks,
          vt1,
          xa_air_fn_valord(fn),
          xa_air_fn_blkidx(fn),
          xa_air_fn_attrs(fn)
        );
      }
    }();
    return xa_be_wasm_stamp_imm_fns(al_tail(fns), imm_fns, empty_ng, al_cons(fn1, acc));
  }
}

/// Recompute cached `$g_tsb` from restored `$fp` (0 when `$fp == 0`, else `(fp - 8) - 8 * load_i32(fp - 8)`),
/// using i32 scratch local `tmp` so unwind/host-return/reset paths never leave `$g_tsb` pointing at an unwound frame.
[[nodiscard]] AlVal xa_be_wasm_sync_tsb_from_fp(auto tmp, auto acc) {
  return xa_be_wasm_asm(
    acc,
    gget(xa_be_wasm_g_fp()),
    op(int64_t{167}),
    ltee(tmp),
    if_(int64_t{64}),
    lget(tmp),
    i32(int64_t{8}),
    op(int64_t{107}),
    ltee(tmp),
    lget(tmp),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{107}),
    gset(xa_be_wasm_g_tsb()),
    else_(),
    i32(int64_t{0}),
    gset(xa_be_wasm_g_tsb()),
    end()
  );
}

/// Write `$g_tsb` from local `loc` strictly in `--wasm-compact` mode (zero readers exist in default mode).
[[nodiscard]] AlVal xa_be_wasm_set_tsb_opt(auto loc, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    return xa_be_wasm_asm(acc, lget(loc), gset(xa_be_wasm_g_tsb()));
  } else {
    return acc;
  }
}

/// Zero `n` 8-byte GC shadow slots at `tsb`: direct `i64.store 0` for `n <= 4` avoids V8/JSC dynamic `memory.fill` stubs.
[[nodiscard]] AlVal xa_be_wasm_pro_zero_slots(auto tsb, auto n, auto nb, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(n),
    if_(int64_t{64}),
    lget(n),
    i32(int64_t{4}),
    op(int64_t{77}),
    if_(int64_t{64}),
    lget(tsb),
    i64(int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    lget(n),
    i32(int64_t{2}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(tsb),
    i64(int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{8}),
    lget(n),
    i32(int64_t{3}),
    op(int64_t{79}),
    if_(int64_t{64}),
    lget(tsb),
    i64(int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{16}),
    lget(n),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(tsb),
    i64(int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{24}),
    end(),
    end(),
    end(),
    else_(),
    lget(tsb),
    i32(int64_t{0}),
    lget(nb),
    mfill(),
    end(),
    end()
  );
}

/// Sync `$g_tsb` from restored `$fp` strictly in `--wasm-compact` mode.
[[nodiscard]] AlVal xa_be_wasm_sync_tsb_opt(auto tmp, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    return xa_be_wasm_sync_tsb_from_fp(tmp, acc);
  } else {
    return acc;
  }
}

/// Estimate post-treeing local count before coloring for `no-nat-pure` / `cold-wrap` eligibility.
[[nodiscard]] AlVal xa_be_wasm_est_nlocals(auto ntot, auto kc, auto srm, auto trees) {
  const auto d = al_fx_sub(ntot, al_fx_add(al_len(kc), al_fx_add(al_len(srm), al_len(trees))));
  if (d < int64_t{0}) {
    return int64_t{0};
  } else {
    return d;
  }
}

/// Seed `mchk` with proven linear-memory span `[0, align8(N))` right after a constant-size `l.alloc`.
[[nodiscard]] AlVal xa_be_wasm_mchk_alloc_seed(auto ins) {
  if (!(al_equal(al_str(xa_air_inst_op(ins)), "l.alloc"))) {
    return AlMap{};
  } else {
    const auto args = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(args) &&
      al_is_pair(ds) &&
      al_truthy(xa_be_wasm_alloc_imm_p(al_nth(int64_t{0}, args)))) {
      const auto sz = xa_be_wasm_align(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), int64_t{8});
      if (sz >= int64_t{8}) {
        return al_put(AlMap{}, al_str(xa_air_v_dst_name(al_head(ds))), al_put(AlMap{}, int64_t{0}, sz));
      } else {
        return AlMap{};
      }
    } else {
      return AlMap{};
    }
  }
}

/// Map both `flbl` and `clbl` entries of `fn-lbl-map` to their AIR function names in `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_flm_map(auto ks, auto flm, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto nm = al_head(ks);
    const auto h = al_get(flm, nm);
    const auto m1 = al_if((al_is_pair(h) && al_is_str(al_nth(int64_t{0}, h))), [&]() { return al_put(m, al_nth(int64_t{0}, h), nm); }, [&]() { return m; });
    const auto m2 = al_if((al_is_pair(h) && al_is_pair(al_tail(h)) && al_is_str(al_nth(int64_t{1}, h))), [&]() { return al_put(m1, al_nth(int64_t{1}, h), nm); }, [&]() { return m1; });
    return xa_be_wasm_mvn_flm_map(al_tail(ks), flm, al_put(m2, nm, nm));
  }
}

/// Map runtime label map `rt-name -> flbl` into `lbl->fn` map `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_rlm_map(auto ks, auto rlm, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto nm = al_head(ks);
    const auto l = al_get(rlm, nm);
    return xa_be_wasm_mvn_rlm_map(
      al_tail(ks),
      rlm,
      al_if(al_is_str(l), [&]() { return al_put(al_put(m, l, nm), nm, nm); }, [&]() { return al_put(m, nm, nm); })
    );
  }
}

/// Record identity entries `name -> name` for all AIR functions in `fns`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_fn_ids(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    return xa_be_wasm_mvn_fn_ids(
      al_tail(fns),
      al_put(m, xa_air_fn_name(al_head(fns)), xa_air_fn_name(al_head(fns)))
    );
  }
}

/// Seed any operand whose symbol/label resolves to a function in `l2n` (recursing into `blk-ref`/`sw-arm`).
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_seed_ops(auto ops, auto l2n, auto seeds) {
  if (al_is_null(ops)) {
    return seeds;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("imm-sym")) ||
      al_eq(tg, al_sym("imm-str")) ||
      al_eq(tg, al_sym("sym")) ||
      al_eq(tg, al_sym("lbl")) ||
      al_eq(tg, al_sym("imm-s"))) {
      const auto a1 = xa_air_v_op_arg1(o);
      const auto hit = al_if(((!al_is_null(a1)) && (al_is_str(a1) || al_is_sym(a1))), [&]() { return al_get(l2n, al_str(a1)); }, [&]() { return nullptr; });
      return xa_be_wasm_mvn_seed_ops(
        al_tail(ops),
        l2n,
        al_if(al_is_null(hit), [&]() { return seeds; }, [&]() { return al_put(seeds, hit, true); })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_be_wasm_mvn_seed_ops(xa_append_fast(xa_air_v_op_arg2(o), al_tail(ops)), l2n, seeds);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_be_wasm_mvn_seed_ops(al_cons(xa_air_v_op_arg2(o), al_tail(ops)), l2n, seeds);
    } else {
      return xa_be_wasm_mvn_seed_ops(al_tail(ops), l2n, seeds);
    }
  }
}

/// Scan instructions of one block seeding closure-addressed functions into `seeds`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_scan_insts(auto insts, auto i, auto n, auto l2n, auto seeds) {
  if (i >= n) {
    return seeds;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto s1 = [&]() -> AlVal {
      if (al_equal(op, "h.clo.new")) {
        const auto cn = xa_air_v_callee_name(args);
        const auto hit = al_if(al_is_str(cn), [&]() { return al_get(l2n, cn); }, [&]() { return nullptr; });
        const auto s0 = xa_be_wasm_mvn_seed_ops(al_tail(args), l2n, seeds);
        if (al_is_null(hit)) {
          if (al_is_str(cn)) {
            return al_put(s0, cn, true);
          } else {
            return s0;
          }
        } else {
          return al_put(s0, hit, true);
        }
      } else if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        const auto ds = xa_air_inst_dsts(ins);
        const auto s0 = xa_be_wasm_mvn_seed_ops(al_tail(args), l2n, seeds);
        if (al_is_pair(ds) && al_is_pair(al_tail(ds))) {
          const auto cn = xa_air_v_callee_name(args);
          const auto hit = al_if(al_is_str(cn), [&]() { return al_get(l2n, cn); }, [&]() { return nullptr; });
          if (al_is_null(hit)) {
            if (al_is_str(cn)) {
              return al_put(s0, cn, true);
            } else {
              return s0;
            }
          } else {
            return al_put(s0, hit, true);
          }
        } else {
          return s0;
        }
      } else {
        return xa_be_wasm_mvn_seed_ops(args, l2n, seeds);
      }
    }();
    return xa_be_wasm_mvn_scan_insts(insts, al_fx_add(i, int64_t{1}), n, l2n, s1);
  }
}

/// Scan all blocks of function `nm` collecting `$mvn` seeds and forward tail-call adjacency `tadj`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_scan_blks(auto nm, auto blks, auto i, auto n, auto l2n, auto seeds, auto tadj) {
  if (i >= n) {
    return al_cons(seeds, tadj);
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto s1 = xa_be_wasm_mvn_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), l2n, seeds);
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u") || al_equal(top, "tailcall.rt")) {
      const auto targs = xa_air_term_args(tm);
      const auto cal0 = xa_air_v_callee_name(targs);
      const auto cal = [&]() -> AlVal {
        if (al_is_str(cal0)) {
          const auto h = al_get(l2n, cal0);
          if (al_is_null(h)) {
            return cal0;
          } else {
            return h;
          }
        } else {
          return nullptr;
        }
      }();
      const auto s2 = xa_be_wasm_mvn_seed_ops(al_tail(targs), l2n, s1);
      const auto ta2 = al_if(al_is_str(cal), [&]() { return al_put(tadj, nm, al_cons(cal, al_get(tadj, nm))); }, [&]() { return tadj; });
      return xa_be_wasm_mvn_scan_blks(nm, blks, al_fx_add(i, int64_t{1}), n, l2n, s2, ta2);
    } else {
      const auto s2 = al_if(al_is_null(tm), [&]() { return s1; }, [&]() { return xa_be_wasm_mvn_seed_ops(xa_air_term_args(tm), l2n, s1); });
      return xa_be_wasm_mvn_scan_blks(nm, blks, al_fx_add(i, int64_t{1}), n, l2n, s2, tadj);
    }
  }
}

/// Scan all functions in `fns` for `var-results`/multi-result, closure address-taken seeds, and forward tail-call edges.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_scan_fns(auto fns, auto l2n, auto seeds, auto tadj) {
  if (al_is_null(fns)) {
    return al_cons(seeds, tadj);
  } else {
    const auto f = al_head(fns);
    const auto nm = xa_air_fn_name(f);
    const auto s0 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results")) ||
        al_is_pair(al_tail(xa_air_fn_rets(f)))) {
        return al_put(seeds, nm, true);
      } else {
        return seeds;
      }
    }();
    const auto blks = xa_air_fn_blocks(f);
    const auto r = xa_be_wasm_mvn_scan_blks(nm, blks, int64_t{0}, xa_air_v_nblks(blks), l2n, s0, tadj);
    return xa_be_wasm_mvn_scan_fns(al_tail(fns), l2n, al_head(r), al_tail(r));
  }
}

/// Seed functions whose labels appear in a list of label strings `lbls` or `(47 lbl)` data IR directives.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_seed_lbls(auto lbls, auto l2n, auto seeds) {
  if (al_is_null(lbls)) {
    return seeds;
  } else {
    const auto hit = al_get(l2n, al_str(al_head(lbls)));
    return xa_be_wasm_mvn_seed_lbls(
      al_tail(lbls),
      l2n,
      al_if(al_is_null(hit), [&]() { return seeds; }, [&]() { return al_put(seeds, hit, true); })
    );
  }
}

/// Seed functions referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
// local
[[nodiscard]] AlVal xa_be_wasm_mvn_seed_data(auto ins, auto l2n, auto seeds) {
  if (al_is_null(ins)) {
    return seeds;
  } else {
    const auto x = al_head(ins);
    const auto hit = al_if((al_is_pair(x) && (al_head(x) == int64_t{47}) && al_is_str(al_nth(int64_t{1}, x))), [&]() { return al_get(l2n, al_nth(int64_t{1}, x)); }, [&]() { return nullptr; });
    return xa_be_wasm_mvn_seed_data(
      al_tail(ins),
      l2n,
      al_if(al_is_null(hit), [&]() { return seeds; }, [&]() { return al_put(seeds, hit, true); })
    );
  }
}

/// Compute closed-world set of AIR functions whose `$mvn` global can ever be read (`var-results`, thunks, tail-callees).
[[nodiscard]] AlVal xa_be_wasm_mvn_obs_set(auto fns, auto bclo_flbls, auto cmod, auto flm, auto rlm) {
  const auto l0 = xa_be_wasm_mvn_fn_ids(fns, AlMap{});
  const auto l1 = al_if(al_is_map(flm), [&]() { return xa_be_wasm_mvn_flm_map(al_map_keys(flm), flm, l0); }, [&]() { return l0; });
  const auto l2n = al_if(al_is_map(rlm), [&]() { return xa_be_wasm_mvn_rlm_map(al_map_keys(rlm), rlm, l1); }, [&]() { return l1; });
  const auto sc = xa_be_wasm_mvn_scan_fns(fns, l2n, AlMap{}, AlMap{});
  const auto s1 = xa_be_wasm_mvn_seed_lbls(bclo_flbls, l2n, al_head(sc));
  const auto s2 = al_if(al_is_null(cmod), [&]() { return s1; }, [&]() { return xa_be_wasm_mvn_seed_data(xa_norm_insts(xa_cmod_xcmdata(cmod)), l2n, s1); });
  return xa_obj_wasm_pp_reach(al_map_keys(s2), al_tail(sc), AlMap{});
}

/// Build optional post-coloring `nat` patch descriptor for `xa-be-wasm-finish-one`, or nil when inapplicable.
[[nodiscard]] AlVal xa_be_wasm_nat_patch_spec(auto fx, auto mc) {
  const auto nat = al_get(fx, "nat");
  const auto ng = al_get(fx, "noguard");
  if ((!(al_truthy(al_get(fx, "framed")))) ||
    al_is_null(nat) ||
    (nat <= int64_t{0}) ||
    al_truthy(al_get(fx, "ssp384")) ||
    al_truthy(xa_be_wasm_o(mc, "no-tail-call")) ||
    (!(al_truthy(xa_be_wasm_outlined_frame_p(fx, mc))))) {
    return nullptr;
  } else if (al_truthy(al_get(fx, "ssp-only"))) {
    const auto pf = al_nth(int64_t{0}, xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_nat_ng" : "__wasm_pro_nat"), mc));
    const auto ef = [&]() -> AlVal {
      if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
        const auto ei = xa_be_wasm_fn_info("__wasm_epi_ssp", mc);
        if (al_is_null(ei)) {
          return nullptr;
        } else {
          return al_nth(int64_t{0}, ei);
        }
      } else {
        return nullptr;
      }
    }();
    return al_list(al_sym("ssp"), nat, int64_t{0}, int64_t{0}, pf, ef, nullptr);
  } else if (al_truthy(xa_be_wasm_o(mc, "compact"))) {
    const auto rb0 = al_get(fx, "rb-alloca");
    const auto pf = al_nth(int64_t{0}, xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_ng" : "__wasm_pro"), mc));
    const auto pvi = xa_be_wasm_fn_info((al_truthy(ng) ? "__wasm_pro_v_ng" : "__wasm_pro_v"), mc);
    return al_list(
      al_sym("pro"),
      nat,
      int64_t{0},
      rb0,
      pf,
      al_if(al_is_null(pvi), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, pvi); }),
      (al_len(al_get(fx, "alloca")) > int64_t{0})
    );
  } else {
    return nullptr;
  }
}

/// Skip `(dbg src)` markers from forward stream `xs`, prepending them onto `acc`: `(rest . acc)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pn_dbg(auto xs, auto acc) {
  if (al_is_pair(xs) && al_is_pair(al_head(xs)) && al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
    return xa_be_wasm_pn_dbg(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return al_cons(xs, acc);
  }
}

/// Match `i32.const v` (op 65) at head of `xs`, returning `(rest . dbg-acc)` if value equals `want`, else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_pn_i32(auto xs, auto want, auto acc) {
  const auto sk = xa_be_wasm_pn_dbg(xs, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{65})) {
    const auto sl = xa_be_wasm_peep_sleb(al_tail(r), int64_t{0}, int64_t{1});
    if (al_equal(al_head(sl), want)) {
      return al_cons(al_tail(sl), al_tail(sk));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match `(call 16 fidx)` at head of `xs`, returning `(rest . dbg-acc)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_pn_call(auto xs, auto fidx, auto acc) {
  const auto sk = xa_be_wasm_pn_dbg(xs, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) &&
    al_is_pair(al_head(r)) &&
    al_eq(al_head(al_head(r)), al_sym("call")) &&
    (al_nth(int64_t{1}, al_head(r)) == int64_t{16}) &&
    (al_nth(int64_t{2}, al_head(r)) == fidx)) {
    return al_cons(al_tail(r), al_tail(sk));
  } else {
    return nullptr;
  }
}

/// Patch `'ssp` prologue `i32.const old; call pro` and every `$ssp` epilogue (`old -> new`) in forward stream `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_pn_ssp(auto xs, auto old, auto new_, auto pf, auto ef, auto pcnt, auto acc) {
  if (al_is_null(xs)) {
    if (pcnt == int64_t{1}) {
      return acc;
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_pn_ssp(al_tail(xs), old, new_, pf, ef, pcnt, al_cons(al_head(xs), acc));
  } else if (al_head(xs) == int64_t{65}) {
    const auto sl = xa_be_wasm_peep_sleb(al_tail(xs), int64_t{0}, int64_t{1});
    if (!(al_equal(al_head(sl), old))) {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{65}, al_tail(xs), al_cons(int64_t{65}, acc));
      return xa_be_wasm_pn_ssp(al_head(cp), old, new_, pf, ef, pcnt, al_tail(cp));
    } else {
      const auto mp = xa_be_wasm_pn_call(al_tail(sl), pf, nullptr);
      const auto me = al_if(al_is_null(ef), [&]() { return nullptr; }, [&]() { return xa_be_wasm_pn_call(al_tail(sl), ef, nullptr); });
      if (!al_is_null(mp)) {
        return xa_be_wasm_pn_ssp(
          al_head(mp),
          old,
          new_,
          pf,
          ef,
          al_fx_add(pcnt, int64_t{1}),
          al_cons(al_list(al_sym("call"), int64_t{16}, pf), xa_obj_wasm_bs(al_reverse(al_tail(mp)), xa_obj_wasm_i32_const(new_, acc)))
        );
      } else if (!al_is_null(me)) {
        return xa_be_wasm_pn_ssp(
          al_head(me),
          old,
          new_,
          pf,
          ef,
          pcnt,
          al_cons(al_list(al_sym("call"), int64_t{16}, ef), xa_obj_wasm_bs(al_reverse(al_tail(me)), xa_obj_wasm_i32_const(new_, acc)))
        );
      } else {
        const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{65}, al_tail(xs), al_cons(int64_t{65}, acc));
        return xa_be_wasm_pn_ssp(al_head(cp), old, new_, pf, ef, pcnt, al_tail(cp));
      }
    }
  } else if (al_is_null(ef) &&
    (al_head(xs) == int64_t{35}) &&
    al_is_pair(al_tail(xs)) &&
    (!al_is_pair(al_head(al_tail(xs)))) &&
    (al_head(al_tail(xs)) == xa_be_wasm_g_ssp())) {
    const auto gs = xa_be_wasm_g_ssp();
    const auto sk1 = xa_be_wasm_pn_dbg(al_tail(al_tail(xs)), nullptr);
    const auto r1 = al_head(sk1);
    if (al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{66})) {
      const auto sl = xa_be_wasm_peep_sleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto sk2 = al_if(al_equal(al_head(sl), old), [&]() { return xa_be_wasm_pn_dbg(al_tail(sl), nullptr); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_null(sk2), [&]() { return nullptr; }, [&]() { return al_head(sk2); });
      const auto sk3 = al_if((al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{124})), [&]() { return xa_be_wasm_pn_dbg(al_tail(r2), nullptr); }, [&]() { return nullptr; });
      const auto r3 = al_if(al_is_null(sk3), [&]() { return nullptr; }, [&]() { return al_head(sk3); });
      if (al_is_pair(r3) &&
        (!al_is_pair(al_head(r3))) &&
        (al_head(r3) == int64_t{36}) &&
        al_is_pair(al_tail(r3)) &&
        (!al_is_pair(al_head(al_tail(r3)))) &&
        (al_head(al_tail(r3)) == gs)) {
        const auto a1 = xa_obj_wasm_bs(al_reverse(al_tail(sk1)), al_cons(gs, al_cons(int64_t{35}, acc)));
        const auto a2 = xa_obj_wasm_bs(al_reverse(al_tail(sk2)), xa_obj_wasm_i64_const(new_, a1));
        const auto a3 = xa_obj_wasm_bs(al_reverse(al_tail(sk3)), al_cons(int64_t{124}, a2));
        return xa_be_wasm_pn_ssp(
          al_tail(al_tail(r3)),
          old,
          new_,
          pf,
          ef,
          pcnt,
          al_cons(gs, al_cons(int64_t{36}, a3))
        );
      } else {
        const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{35}, al_tail(xs), al_cons(int64_t{35}, acc));
        return xa_be_wasm_pn_ssp(al_head(cp), old, new_, pf, ef, pcnt, al_tail(cp));
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{35}, al_tail(xs), al_cons(int64_t{35}, acc));
      return xa_be_wasm_pn_ssp(al_head(cp), old, new_, pf, ef, pcnt, al_tail(cp));
    }
  } else {
    const auto cp = xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), al_cons(al_head(xs), acc));
    return xa_be_wasm_pn_ssp(al_head(cp), old, new_, pf, ef, pcnt, al_tail(cp));
  }
}

/// Patch `'pro` prologue `i32.const old-rb; i32.const n; call (pf|pfv)` (+ alloca sub if `has-al`).
// local
[[nodiscard]] AlVal xa_be_wasm_pn_pro(auto xs, auto old_rb, auto new_rb, auto pf, auto pfv, auto has_al, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_pn_pro(
      al_tail(xs),
      old_rb,
      new_rb,
      pf,
      pfv,
      has_al,
      al_cons(al_head(xs), acc)
    );
  } else if (al_head(xs) == int64_t{65}) {
    const auto m2 = xa_be_wasm_pn_i32(xs, old_rb, nullptr);
    if (al_is_null(m2)) {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{65}, al_tail(xs), al_cons(int64_t{65}, acc));
      return xa_be_wasm_pn_pro(al_head(cp), old_rb, new_rb, pf, pfv, has_al, al_tail(cp));
    } else {
      const auto sk3 = xa_be_wasm_pn_dbg(al_head(m2), nullptr);
      const auto r3 = al_head(sk3);
      const auto sl3 = al_if((al_is_pair(r3) && (!al_is_pair(al_head(r3))) && (al_head(r3) == int64_t{65})), [&]() { return xa_be_wasm_peep_sleb(al_tail(r3), int64_t{0}, int64_t{1}); }, [&]() { return nullptr; });
      const auto m4a = al_if(al_is_null(sl3), [&]() { return nullptr; }, [&]() { return xa_be_wasm_pn_call(al_tail(sl3), pf, nullptr); });
      const auto m4b = al_if(((!al_is_null(m4a)) || al_is_null(sl3) || al_is_null(pfv)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_pn_call(al_tail(sl3), pfv, nullptr); });
      const auto m4 = al_if((!al_is_null(m4a)), [&]() { return m4a; }, [&]() { return m4b; });
      const auto cf = al_if((!al_is_null(m4a)), [&]() { return pf; }, [&]() { return pfv; });
      if (al_is_null(m4)) {
        const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{65}, al_tail(xs), al_cons(int64_t{65}, acc));
        return xa_be_wasm_pn_pro(al_head(cp), old_rb, new_rb, pf, pfv, has_al, al_tail(cp));
      } else {
        const auto a2 = xa_obj_wasm_i32_const(new_rb, xa_obj_wasm_bs(al_reverse(al_tail(m2)), acc));
        const auto a3 = xa_obj_wasm_i32_const(al_head(sl3), xa_obj_wasm_bs(al_reverse(al_tail(sk3)), a2));
        const auto a4 = al_cons(al_list(al_sym("call"), int64_t{16}, cf), xa_obj_wasm_bs(al_reverse(al_tail(m4)), a3));
        if (!al_truthy(has_al)) {
          return xa_rev_prepend(al_head(m4), a4);
        } else {
          const auto sk5 = xa_be_wasm_pn_dbg(al_head(m4), a4);
          const auto r5 = al_head(sk5);
          if (al_is_pair(r5) &&
            al_is_pair(al_head(r5)) &&
            al_eq(al_head(al_head(r5)), al_sym("loc")) &&
            (al_nth(int64_t{1}, al_head(r5)) == int64_t{34})) {
            const auto m6 = xa_be_wasm_pn_i32(al_tail(r5), old_rb, al_cons(al_head(r5), al_tail(sk5)));
            if (al_is_null(m6)) {
              return nullptr;
            } else {
              return xa_rev_prepend(al_head(m6), xa_obj_wasm_i32_const(new_rb, al_tail(m6)));
            }
          } else {
            return nullptr;
          }
        }
      }
    }
  } else {
    const auto cp = xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), al_cons(al_head(xs), acc));
    return xa_be_wasm_pn_pro(al_head(cp), old_rb, new_rb, pf, pfv, has_al, al_tail(cp));
  }
}

/// Refine `nat` frame reservation in post-coloring reversed body `crev` using exact emitted Wasm var count `3*np + nloc`.
[[nodiscard]] AlVal xa_be_wasm_patch_nat(auto crev, auto np, auto nloc, auto spec) {
  if (al_is_null(spec)) {
    return crev;
  } else {
    const auto kind = al_nth(int64_t{0}, spec);
    const auto old_nat = al_nth(int64_t{1}, spec);
    const auto exact_nat = xa_be_wasm_native_reserve(al_fx_add(al_fx_mul(int64_t{3}, np), nloc));
    if (exact_nat == old_nat) {
      return crev;
    } else {
      const auto patched = [&]() -> AlVal {
        if (al_eq(kind, al_sym("ssp"))) {
          return xa_be_wasm_pn_ssp(
            al_reverse(crev),
            old_nat,
            exact_nat,
            al_nth(int64_t{4}, spec),
            al_nth(int64_t{5}, spec),
            int64_t{0},
            nullptr
          );
        } else {
          return xa_be_wasm_pn_pro(
            al_reverse(crev),
            al_fx_add(al_nth(int64_t{3}, spec), old_nat),
            al_fx_add(al_nth(int64_t{3}, spec), exact_nat),
            al_nth(int64_t{4}, spec),
            al_nth(int64_t{5}, spec),
            al_nth(int64_t{6}, spec),
            nullptr
          );
        }
      }();
      if (al_is_null(patched)) {
        return crev;
      } else {
        return patched;
      }
    }
  }
}

/// Filter out trivial self-moves `(var p) -> p`, returning `(arg . param)` pairs in reverse order so newest args peel first.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_filter(auto eargs, auto params, auto acc) {
  if (al_is_null(eargs) || al_is_null(params)) {
    return acc;
  } else {
    const auto a = al_head(eargs);
    const auto p = al_head(params);
    return xa_be_wasm_topo_filter(
      al_tail(eargs),
      al_tail(params),
      al_if((al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), p)), [&]() { return acc; }, [&]() { return al_cons(al_cons(a, p), acc); })
    );
  }
}

/// True when operand list `ops` (recursively expanding `tree` defs) references variable `target`.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_uses_var_p(auto ops, auto target, auto fx) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto o = al_head(ops);
    if (al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
      const auto nm = xa_air_v_op_arg1(o);
      if (al_equal(nm, target)) {
        return true;
      } else {
        const auto tr = xa_be_wasm_tree_of(nm, fx);
        return xa_be_wasm_topo_uses_var_p(
          al_if(al_is_null(tr), [&]() { return al_tail(ops); }, [&]() { return xa_append_fast(xa_air_inst_args(tr), al_tail(ops)); }),
          target,
          fx
        );
      }
    } else {
      return xa_be_wasm_topo_uses_var_p(al_tail(ops), target, fx);
    }
  }
}

/// Collect all arg operands from move pairs `ps` excluding pair `skip`.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_other_args(auto ps, auto skip, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_eq(al_head(ps), skip)) {
    return xa_be_wasm_topo_other_args(al_tail(ps), skip, acc);
  } else {
    return xa_be_wasm_topo_other_args(al_tail(ps), skip, al_cons(al_head(al_head(ps)), acc));
  }
}

/// Find a move pair `(a . p)` in `ps` whose destination `p` is unread by all other pairs in `all`, returning `(pair . rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_pick(auto ps, auto all, auto fx, auto prev) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto pr = al_head(ps);
    if (!(al_truthy(xa_be_wasm_topo_uses_var_p(
      xa_be_wasm_topo_other_args(all, pr, nullptr),
      al_tail(pr),
      fx
    )))) {
      return al_cons(pr, xa_rev_prepend(prev, al_tail(ps)));
    } else {
      return xa_be_wasm_topo_pick(al_tail(ps), all, fx, al_cons(pr, prev));
    }
  }
}

/// Split move pairs `ps` into `(args . params)` lists for parallel stack copy of remaining cycles.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_unzip(auto ps, auto aacc, auto pacc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(aacc), al_reverse(pacc));
  } else {
    return xa_be_wasm_topo_unzip(
      al_tail(ps),
      al_cons(al_head(al_head(ps)), aacc),
      al_cons(al_tail(al_head(ps)), pacc)
    );
  }
}

/// Peel conflict-free sequential moves one by one, then parallel stack-copy any remaining permutation cycles.
// local
[[nodiscard]] AlVal xa_be_wasm_topo_loop(auto ps, auto fx, auto mc, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(acc, mc);
  } else {
    const auto pk = xa_be_wasm_topo_pick(ps, ps, fx, nullptr);
    if (!al_is_null(pk)) {
      const auto pr = al_head(pk);
      const auto nm = al_tail(pr);
      const auto sk = xa_be_wasm_slot_of(nm, fx);
      const auto vt = al_if(al_is_null(sk), [&]() { return xa_be_wasm_lvt(nm, fx); }, [&]() { return int64_t{126}; });
      const auto r = xa_be_wasm_op(al_head(pr), vt, nullptr, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
      return xa_be_wasm_topo_loop(
        al_tail(pk),
        fx,
        al_tail(r),
        xa_be_wasm_set_pre(nm, sk, vt, fx, al_head(r))
      );
    } else {
      const auto uz = xa_be_wasm_topo_unzip(ps, nullptr, nullptr);
      const auto r = xa_be_wasm_edge_push(al_head(uz), al_tail(uz), fx, mc, acc);
      return al_cons(xa_be_wasm_edge_pop(al_reverse(al_tail(uz)), fx, al_head(r)), al_tail(r));
    }
  }
}

/// Emit edge copy dropping trivial self-copies, peeling sequential moves, and stack-copying only genuine cycles.
[[nodiscard]] AlVal xa_be_wasm_edge_copy_topo(auto eargs, auto params, auto fx, auto mc, auto acc) {
  return xa_be_wasm_topo_loop(xa_be_wasm_topo_filter(eargs, params, nullptr), fx, mc, acc);
}

/// True when every instruction in `insts` is already skipped at emission (`kconst` or `tree`), so `mid` has 0 side effects.
[[nodiscard]] AlVal xa_be_wasm_inlif_all_skipped_p(auto insts, auto i, auto n, auto fx) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(dn)) &&
      ((!(al_is_null(al_get(al_get(fx, "kconst"), dn)))) ||
        (!(al_is_null(xa_be_wasm_tree_of(dn, fx)))))) {
      return xa_be_wasm_inlif_all_skipped_p(insts, al_fx_add(i, int64_t{1}), n, fx);
    } else {
      return nullptr;
    }
  }
}

/// Emit branchless Wasm `select` for a pure 1-parameter `inlif` diamond, or return nil to fall back to `if 64`.
[[nodiscard]] AlVal xa_be_wasm_scfg_try_select(auto bm, auto join, auto ej, auto c0, auto inv_p, auto fx, auto mc, auto acc) {
  const auto tm = xa_air_blk_term(bm);
  const auto jparams = al_get(al_get(fx, "bparams"), join);
  if (!((!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "jump") &&
    al_is_pair(jparams) &&
    al_is_null(al_tail(jparams)))) {
    return nullptr;
  } else {
    const auto im = xa_air_blk_insts(bm);
    const auto ej_args = xa_air_v_op_arg2(ej);
    const auto em_args = xa_air_v_op_arg2(al_head(xa_air_term_args(tm)));
    const auto p = al_head(jparams);
    const auto sk = xa_be_wasm_slot_of(p, fx);
    const auto vt = al_if(al_is_null(sk), [&]() { return xa_be_wasm_lvt(p, fx); }, [&]() { return int64_t{126}; });
    if (!(al_is_pair(ej_args) &&
      al_is_null(al_tail(ej_args)) &&
      al_is_pair(em_args) &&
      al_is_null(al_tail(em_args)) &&
      (!(vt == int64_t{123})) &&
      al_truthy(xa_be_wasm_inlif_all_skipped_p(im, int64_t{0}, xa_air_v_ninsts(im), fx)))) {
      return nullptr;
    } else {
      const auto aj = al_head(ej_args);
      const auto am = al_head(em_args);
      const auto a0 = xa_be_wasm_slot_pre(sk, fx, acc);
      const auto v1 = al_if(al_truthy(inv_p), [&]() { return aj; }, [&]() { return am; });
      const auto v2 = al_if(al_truthy(inv_p), [&]() { return am; }, [&]() { return aj; });
      const auto r1 = xa_be_wasm_op(v1, vt, nullptr, fx, mc, a0);
      const auto r2 = xa_be_wasm_op(v2, vt, nullptr, fx, al_tail(r1), al_head(r1));
      const auto r3 = xa_be_wasm_push_br_cond(c0, nullptr, fx, al_tail(r2), al_head(r2));
      return al_cons(xa_be_wasm_set_pre(p, sk, vt, fx, al_cons(int64_t{27}, al_head(r3))), al_tail(r3));
    }
  }
}

/// Fold `i64.load{8,16,32}_s` + zero-extend mask into `i64.load{8,16,32}_u`, drop redundant `i64.extend{8,16,32}_s`,
/// and chain into `xa-be-wasm-peep-narrow-unscale`.
[[nodiscard]] AlVal xa_be_wasm_peep_narrow_load(auto op, auto rest, auto acc) {
  const auto cp = xa_obj_wasm_pp_copy_imm(op, rest, nullptr);
  const auto after = al_head(cp);
  const auto imm_fwd = al_reverse(al_tail(cp));
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(after, nullptr);
  const auto r1 = al_head(sk1);
  const auto d1 = al_tail(sk1);
  const auto hit = [&]() -> AlVal {
    if ((op == int64_t{48}) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{66})) {
      const auto sl = xa_be_wasm_peep_sleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto sk2 = al_if(al_equal(al_head(sl), int64_t{255}), [&]() { return xa_obj_wasm_pp_skip_dbg(al_tail(sl), d1); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_null(sk2), [&]() { return nullptr; }, [&]() { return al_head(sk2); });
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{131})) {
        return al_list(int64_t{49}, al_tail(r2), al_tail(sk2));
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{50}) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{66})) {
      const auto sl = xa_be_wasm_peep_sleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto sk2 = al_if(al_equal(al_head(sl), int64_t{65535}), [&]() { return xa_obj_wasm_pp_skip_dbg(al_tail(sl), d1); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_null(sk2), [&]() { return nullptr; }, [&]() { return al_head(sk2); });
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{131})) {
        return al_list(int64_t{51}, al_tail(r2), al_tail(sk2));
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{52}) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{167})) {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), d1);
      const auto r2 = al_head(sk2);
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{173})) {
        return al_list(int64_t{53}, al_tail(r2), al_tail(sk2));
      } else {
        return nullptr;
      }
    } else if (al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (((op == int64_t{48}) && (al_head(r1) == int64_t{194})) ||
        ((op == int64_t{50}) && (al_head(r1) == int64_t{195})) ||
        ((op == int64_t{52}) && (al_head(r1) == int64_t{196})))) {
      return al_list(op, al_tail(r1), d1);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(hit)) {
    return xa_be_wasm_peep_narrow_unscale(after, xa_obj_wasm_bs(imm_fwd, al_cons(op, acc)));
  } else {
    const auto a1 = xa_obj_wasm_bs(
      al_reverse(al_nth(int64_t{2}, hit)),
      xa_obj_wasm_bs(imm_fwd, al_cons(al_nth(int64_t{0}, hit), acc))
    );
    const auto u = xa_be_wasm_peep_narrow_unscale(al_nth(int64_t{1}, hit), a1);
    if (!al_is_null(u)) {
      return u;
    } else {
      return al_list(al_nth(int64_t{1}, hit), nullptr, a1);
    }
  }
}

/// Drop redundant `i64.extend32_s` / `i64.extend{8,16,32}_s` immediately after an identical sign-extension.
[[nodiscard]] AlVal xa_be_wasm_peep_ext_dup(auto op, auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, al_cons(op, acc));
  const auto r = al_head(sk);
  if (al_is_pair(r) &&
    (!al_is_pair(al_head(r))) &&
    ((((op == int64_t{172}) || (op == int64_t{196})) && (al_head(r) == int64_t{196})) ||
      ((op == int64_t{194}) && (al_head(r) == int64_t{194})) ||
      ((op == int64_t{195}) && (al_head(r) == int64_t{195})))) {
    return al_list(al_tail(r), nullptr, al_tail(sk));
  } else {
    return nullptr;
  }
}

/// Fold `i64.const` identity ops (`+0/-0/|0/^0/<<0/>>0/*1`), chained `add/sub/and`, and constant binary ops.
[[nodiscard]] AlVal xa_be_wasm_peep_i64_const(auto rest, auto acc) {
  const auto sl1 = xa_be_wasm_peep_sleb(rest, int64_t{0}, int64_t{1});
  const auto k1 = al_head(sl1);
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(sl1), acc);
  const auto r1 = al_head(sk1);
  if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))))) {
    return nullptr;
  } else {
    const auto op1 = al_head(r1);
    if ((k1 == int64_t{0}) &&
      ((op1 == int64_t{124}) ||
        (op1 == int64_t{125}) ||
        (op1 == int64_t{132}) ||
        (op1 == int64_t{133}) ||
        (op1 == int64_t{134}) ||
        (op1 == int64_t{135}) ||
        (op1 == int64_t{136}))) {
      return al_list(al_tail(r1), nullptr, al_tail(sk1));
    } else if ((k1 == int64_t{1}) && (op1 == int64_t{126})) {
      return al_list(al_tail(r1), nullptr, al_tail(sk1));
    } else if (((op1 == int64_t{124}) || (op1 == int64_t{125})) &&
      (k1 >= int64_t{-1125899906842624LL}) &&
      (k1 <= int64_t{1125899906842624LL})) {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{66}))) {
        return nullptr;
      } else {
        const auto sl2 = xa_be_wasm_peep_sleb(al_tail(r2), int64_t{0}, int64_t{1});
        const auto k2 = al_head(sl2);
        const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(sl2), al_tail(sk2));
        const auto r3 = al_head(sk3);
        if (al_is_pair(r3) &&
          (!al_is_pair(al_head(r3))) &&
          ((al_head(r3) == int64_t{124}) || (al_head(r3) == int64_t{125})) &&
          (k2 >= int64_t{-1125899906842624LL}) &&
          (k2 <= int64_t{1125899906842624LL})) {
          const auto d1 = al_if((op1 == int64_t{124}), [&]() { return k1; }, [&]() { return (int64_t{0} - k1); });
          const auto d2 = al_if((al_head(r3) == int64_t{124}), [&]() { return k2; }, [&]() { return (int64_t{0} - k2); });
          const auto sum = (d1 + d2);
          if (sum == int64_t{0}) {
            return al_list(al_tail(r3), nullptr, al_tail(sk3));
          } else if ((sum < int64_t{0}) && ((int64_t{0} - sum) <= int64_t{63})) {
            return al_list(
              al_tail(r3),
              nullptr,
              al_cons(int64_t{125}, xa_obj_wasm_i64_const((int64_t{0} - sum), al_tail(sk3)))
            );
          } else {
            return al_list(
              al_tail(r3),
              nullptr,
              al_cons(int64_t{124}, xa_obj_wasm_i64_const(sum, al_tail(sk3)))
            );
          }
        } else {
          return nullptr;
        }
      }
    } else if ((op1 == int64_t{131}) && (k1 >= int64_t{0}) && (k1 <= int64_t{1125899906842623LL})) {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{66}))) {
        return nullptr;
      } else {
        const auto sl2 = xa_be_wasm_peep_sleb(al_tail(r2), int64_t{0}, int64_t{1});
        const auto k2 = al_head(sl2);
        const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(sl2), al_tail(sk2));
        const auto r3 = al_head(sk3);
        if (al_is_pair(r3) &&
          (!al_is_pair(al_head(r3))) &&
          (al_head(r3) == int64_t{131}) &&
          (k2 >= int64_t{0}) &&
          (k2 <= int64_t{1125899906842623LL})) {
          return al_list(
            al_tail(r3),
            nullptr,
            al_cons(int64_t{131}, xa_obj_wasm_i64_const((k1 & k2), al_tail(sk3)))
          );
        } else {
          return nullptr;
        }
      }
    } else if ((op1 == int64_t{66}) && (k1 >= int64_t{-1073741824}) && (k1 <= int64_t{1073741824})) {
      const auto sl2 = xa_be_wasm_peep_sleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto k2 = al_head(sl2);
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(sl2), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) &&
        (!al_is_pair(al_head(r2))) &&
        (k2 >= int64_t{-1073741824}) &&
        (k2 <= int64_t{1073741824}))) {
        return nullptr;
      } else {
        const auto op2 = al_head(r2);
        if (op2 == int64_t{124}) {
          return al_list(al_tail(r2), nullptr, xa_obj_wasm_i64_const((k1 + k2), al_tail(sk2)));
        } else if (op2 == int64_t{125}) {
          return al_list(al_tail(r2), nullptr, xa_obj_wasm_i64_const((k1 - k2), al_tail(sk2)));
        } else if ((op2 == int64_t{131}) && (k1 >= int64_t{0}) && (k2 >= int64_t{0})) {
          return al_list(al_tail(r2), nullptr, xa_obj_wasm_i64_const((k1 & k2), al_tail(sk2)));
        } else if ((op2 == int64_t{132}) && (k1 >= int64_t{0}) && (k2 >= int64_t{0})) {
          return al_list(al_tail(r2), nullptr, xa_obj_wasm_i64_const((k1 | k2), al_tail(sk2)));
        } else if ((op2 == int64_t{133}) && (k1 >= int64_t{0}) && (k2 >= int64_t{0})) {
          return al_list(al_tail(r2), nullptr, xa_obj_wasm_i64_const((k1 ^ k2), al_tail(sk2)));
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Extend interval end `e` past every loop `(ls . le)` entered from before `ls`.
[[nodiscard]] AlVal xa_be_wasm_clr_ext_loops2(auto loops, auto s, auto e) {
  if (al_is_null(loops)) {
    return e;
  } else {
    const auto lp = al_head(loops);
    const auto ls = al_head(lp);
    const auto le = al_tail(lp);
    const auto e2 = al_if(((s < ls) && (e >= ls) && (le > e)), [&]() { return le; }, [&]() { return e; });
    return xa_be_wasm_clr_ext_loops2(al_tail(loops), s, e2);
  }
}

/// Record symmetric copy-affinity edge `a <-> b` in map `aff`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_add_aff(auto a, auto b, auto aff) {
  return al_put(al_put(aff, a, al_cons(b, al_get(aff, a))), b, al_cons(a, al_get(aff, b)));
}

/// Scan forward `pp-body-rw` stream with identical `pos` steps to `xa-be-wasm-clr-scan`, returning `(pinfo . aff)`.
[[nodiscard]] AlVal xa_be_wasm_clr_scan_aff(auto xs, auto np, auto pos, auto pg, auto pinfo, auto aff) {
  if (al_is_null(xs)) {
    return al_cons(pinfo, aff);
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("dbg"))) {
        return xa_be_wasm_clr_scan_aff(al_tail(xs), np, pos, pg, pinfo, aff);
      } else if (al_eq(al_head(x), al_sym("loc"))) {
        const auto op = al_nth(int64_t{1}, x);
        const auto v = al_nth(int64_t{2}, x);
        const auto pi2 = al_if((v < np), [&]() { return al_put(pinfo, v, pos); }, [&]() { return pinfo; });
        const auto aff2 = al_if(((op == int64_t{33}) && (pg >= int64_t{0}) && (!(pg == v))), [&]() { return xa_be_wasm_clr_add_aff(pg, v, aff); }, [&]() { return aff; });
        const auto pg2 = al_if((op == int64_t{32}), [&]() { return v; }, [&]() { return int64_t{-1}; });
        return xa_be_wasm_clr_scan_aff(al_tail(xs), np, al_fx_add(pos, int64_t{1}), pg2, pi2, aff2);
      } else {
        return xa_be_wasm_clr_scan_aff(
          al_tail(xs),
          np,
          al_fx_add(pos, int64_t{1}),
          int64_t{-1},
          pinfo,
          aff
        );
      }
    } else {
      const auto rest = al_head(xa_obj_wasm_pp_copy_imm(x, al_tail(xs), nullptr));
      return xa_be_wasm_clr_scan_aff(rest, np, al_fx_add(pos, int64_t{1}), int64_t{-1}, pinfo, aff);
    }
  }
}

/// Pre-seed initial color buckets `(end . param-idx)` for function parameters of valtype `vt`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_param_buckets(auto pvts, auto idx, auto vt, auto pinfo, auto loops, auto acc) {
  if (al_is_null(pvts)) {
    return al_reverse(acc);
  } else {
    const auto acc2 = [&]() -> AlVal {
      if (al_head(pvts) == vt) {
        const auto lp = al_get(pinfo, idx);
        const auto pe = al_if(al_is_null(lp), [&]() { return int64_t{-1}; }, [&]() { return xa_be_wasm_clr_ext_loops2(loops, int64_t{-1}, lp); });
        return al_cons(al_cons(pe, idx), acc);
      } else {
        return acc;
      }
    }();
    return xa_be_wasm_clr_param_buckets(
      al_tail(pvts),
      al_fx_add(idx, int64_t{1}),
      vt,
      pinfo,
      loops,
      acc2
    );
  }
}

/// Try to reuse specific color bucket `want` when its `end < s`, returning `(want . new-buckets)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_try_bucket(auto want, auto s, auto e, auto buckets, auto prev) {
  if (al_is_null(buckets)) {
    return nullptr;
  } else {
    const auto b = al_head(buckets);
    if ((al_tail(b) == want) && (al_head(b) < s)) {
      return al_cons(want, xa_rev_prepend(prev, al_cons(al_cons(e, want), al_tail(buckets))));
    } else {
      return xa_be_wasm_clr_try_bucket(want, s, e, al_tail(buckets), al_cons(b, prev));
    }
  }
}

/// Try each copy-affinity partner `u` of `v` for an available same-type bucket (`end < s`).
// local
[[nodiscard]] AlVal xa_be_wasm_clr_alloc_aff(auto ps, auto s, auto e, auto buckets, auto cmap, auto np) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto u = al_head(ps);
    const auto c = al_if((u < np), [&]() { return u; }, [&]() { return al_get(cmap, u); });
    const auto hit = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_be_wasm_clr_try_bucket(c, s, e, buckets, nullptr); });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_be_wasm_clr_alloc_aff(al_tail(ps), s, e, buckets, cmap, np);
    }
  }
}

/// First-fit fallback bucket allocation (`end < s`) or new bucket for `v`.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_alloc_ff(auto s, auto v, auto e, auto buckets, auto prev) {
  if (al_is_null(buckets)) {
    return al_cons(v, xa_rev_prepend(prev, al_list(al_cons(e, v))));
  } else {
    const auto b = al_head(buckets);
    if (al_head(b) < s) {
      return al_cons(al_tail(b), xa_rev_prepend(prev, al_cons(al_cons(e, al_tail(b)), al_tail(buckets))));
    } else {
      return xa_be_wasm_clr_alloc_ff(s, v, e, al_tail(buckets), al_cons(b, prev));
    }
  }
}

/// Affinity-aware linear-scan coloring for one valtype's start-sorted intervals with optional dead-param buckets.
// local
[[nodiscard]] AlVal xa_be_wasm_clr_assign_vt_aff(auto ivs, auto buckets, auto aff, auto np, auto cmap, auto changed) {
  if (al_is_null(ivs)) {
    return al_cons(cmap, changed);
  } else {
    const auto iv = al_tail(al_head(ivs));
    const auto s = al_nth(int64_t{0}, iv);
    const auto v = al_nth(int64_t{1}, iv);
    const auto e = al_nth(int64_t{2}, iv);
    const auto hit = xa_be_wasm_clr_alloc_aff(al_get(aff, v), s, e, buckets, cmap, np);
    const auto al = al_if((!al_is_null(hit)), [&]() { return hit; }, [&]() { return xa_be_wasm_clr_alloc_ff(s, v, e, buckets, nullptr); });
    const auto c = al_head(al);
    return xa_be_wasm_clr_assign_vt_aff(
      al_tail(ivs),
      al_tail(al),
      aff,
      np,
      al_put(cmap, v, c),
      al_or(changed, [&]() -> AlVal { return (!(c == v)); })
    );
  }
}

/// Run affinity-aware linear-scan local coloring with dead-param reuse across all Wasm valtypes.
[[nodiscard]] AlVal xa_be_wasm_clr_assign_aff(auto vts, auto by_vt, auto pvts, auto pinfo, auto aff, auto loops, auto np, auto cmap, auto changed) {
  if (al_is_null(vts)) {
    return al_cons(cmap, changed);
  } else {
    const auto vt = al_head(vts);
    const auto ivs = al_get(by_vt, vt);
    const auto pb = al_if(al_is_null(pvts), [&]() { return nullptr; }, [&]() { return xa_be_wasm_clr_param_buckets(pvts, int64_t{0}, vt, pinfo, loops, nullptr); });
    if (al_is_null(ivs) || (al_is_null(al_tail(ivs)) && al_is_null(pb))) {
      return xa_be_wasm_clr_assign_aff(
        al_tail(vts),
        by_vt,
        pvts,
        pinfo,
        aff,
        loops,
        np,
        cmap,
        changed
      );
    } else {
      const auto r = xa_be_wasm_clr_assign_vt_aff(xa_air_ra_sort_car(ivs), pb, aff, np, cmap, changed);
      return xa_be_wasm_clr_assign_aff(
        al_tail(vts),
        by_vt,
        pvts,
        pinfo,
        aff,
        loops,
        np,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Invert IEEE-754 float `eq`/`ne` (91<->92, 97<->98) across trailing `i32.eqz` (69), NaN-exact.
[[nodiscard]] AlVal xa_be_wasm_peep_feq_eqz(auto op, auto rest, auto acc) {
  const auto sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r = al_head(sk);
  if (al_is_pair(r) && (!al_is_pair(al_head(r))) && (al_head(r) == int64_t{69})) {
    const auto inv = [&]() -> AlVal {
      if (op == int64_t{91}) {
        return int64_t{92};
      } else if (op == int64_t{92}) {
        return int64_t{91};
      } else if (op == int64_t{97}) {
        return int64_t{98};
      } else {
        return int64_t{97};
      }
    }();
    return al_list(al_tail(r), al_sym("bool"), al_cons(inv, al_tail(sk)));
  } else {
    return nullptr;
  }
}

/// True when safepoint instruction `ins` unconditionally reloads `across` (excludes fast-path `l.alloc` and static `h.clo.new`).
// local
[[nodiscard]] AlVal xa_be_wasm_rskip_uncond_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  return ((!(al_equal(op, "l.alloc") &&
      al_is_pair(args) &&
      al_truthy(xa_be_wasm_alloc_imm_p(al_head(args))))) &&
    (!(al_equal(op, "h.clo.new") && al_is_pair(args) && al_is_null(al_tail(args)))));
}

/// True when safepoint `ins` reads operands AFTER its reload (`l.alloc`, `l.alloc.fill`, `h.clo.new`).
// local
[[nodiscard]] AlVal xa_be_wasm_rskip_post_read_p(auto op) {
  return (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill") || al_equal(op, "h.clo.new"));
}

/// Collect names in `xs` safe to skip reloading at `(bi, i)`: unread before `next-sp`, live & `ssync`ed at `next-sp`.
// local
[[nodiscard]] AlVal xa_be_wasm_rskip_pick(auto xs, auto uread, auto post_m, auto nxs, auto nss, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto v = al_head(xs);
    return xa_be_wasm_rskip_pick(
      al_tail(xs),
      uread,
      post_m,
      nxs,
      nss,
      [&]() -> AlVal {
        if (al_is_null(al_get(uread, v)) &&
          al_is_null(al_get(post_m, v)) &&
          (!(al_is_null(al_get(nxs, v)))) &&
          (!(al_is_null(al_get(nss, v))))) {
          return al_put(acc, v, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Backward O(N) scan of instructions `i` down to `0` of block `bi` recording dead intermediate reloads in `rskip`.
// local
[[nodiscard]] AlVal xa_be_wasm_rskip_blk(auto insts, auto i, auto bi, auto across, auto ssync, auto uread, auto next_sp, auto rskip) {
  if (i < int64_t{0}) {
    return rskip;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto avars = xa_be_wasm_ops_vars(xa_air_inst_args(ins), nullptr);
    const auto k = al_fx_add(al_fx_mul(bi, int64_t{100000}), i);
    const auto xs = al_get(across, k);
    const auto rskip1 = [&]() -> AlVal {
      if (al_is_pair(xs) && (!al_is_null(next_sp))) {
        const auto post_m = al_if(al_truthy(xa_be_wasm_rskip_post_read_p(op)), [&]() { return xa_obj_x64_str_set(avars, AlMap{}); }, [&]() { return AlMap{}; });
        const auto sk = xa_be_wasm_rskip_pick(xs, uread, post_m, al_head(next_sp), al_tail(next_sp), AlMap{});
        if (al_len(sk) > int64_t{0}) {
          return al_put(rskip, k, sk);
        } else {
          return rskip;
        }
      } else {
        return rskip;
      }
    }();
    if (al_is_pair(xs) && al_truthy(xa_be_wasm_rskip_uncond_p(ins))) {
      const auto ss = al_get(ssync, k);
      const auto nsp = al_cons(xa_obj_x64_str_set(xs, AlMap{}), al_if(al_is_null(ss), [&]() { return AlMap{}; }, [&]() { return ss; }));
      const auto ur2 = xa_obj_x64_str_set(avars, AlMap{});
      return xa_be_wasm_rskip_blk(
        insts,
        al_fx_sub(i, int64_t{1}),
        bi,
        across,
        ssync,
        ur2,
        nsp,
        rskip1
      );
    } else {
      return xa_be_wasm_rskip_blk(
        insts,
        al_fx_sub(i, int64_t{1}),
        bi,
        across,
        ssync,
        xa_obj_x64_str_set(avars, uread),
        next_sp,
        rskip1
      );
    }
  }
}

/// Plan dead intra-block shadow-stack reloads across blocks `bi..nb-1` (sound for `!has-hnd && !cold-wrap`).
// local
[[nodiscard]] AlVal xa_be_wasm_rskip_blks(auto blks, auto bi, auto nb, auto across, auto ssync, auto rskip) {
  if (bi >= nb) {
    return rskip;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto n = xa_air_v_ninsts(insts);
    return xa_be_wasm_rskip_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      across,
      ssync,
      xa_be_wasm_rskip_blk(
        insts,
        al_fx_sub(n, int64_t{1}),
        bi,
        across,
        ssync,
        AlMap{},
        nullptr,
        rskip
      )
    );
  }
}

/// Build map `(bi*100000 + ii) -> skipped-reload-set` eliminating dead reloads between consecutive safepoints in a block.
[[nodiscard]] AlVal xa_be_wasm_rskip_plan(auto blks, auto nb, auto across, auto ssync) {
  if ((al_len(across) == int64_t{0}) || (al_len(ssync) == int64_t{0})) {
    return AlMap{};
  } else {
    return xa_be_wasm_rskip_blks(blks, int64_t{0}, nb, across, ssync, AlMap{});
  }
}

/// Collect variable names read inside any non-cold loop block `ilb` for loop-aware `slot-res` placement.
// local
[[nodiscard]] AlVal xa_be_wasm_loop_use_insts(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_wasm_loop_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_obj_x64_str_set(
        xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), nullptr),
        m
      )
    );
  }
}

/// Collect all variables read inside non-cold loop blocks `ilb` across `bi..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_loop_uses(auto blks, auto bi, auto nb, auto ilb, auto m) {
  if (bi >= nb) {
    return m;
  } else if (al_is_null(al_get(ilb, bi))) {
    return xa_be_wasm_loop_uses(blks, al_fx_add(bi, int64_t{1}), nb, ilb, m);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto tm = xa_air_blk_term(b);
    const auto m1 = xa_be_wasm_loop_use_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), m);
    const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_term_args(tm), nullptr), m1); });
    return xa_be_wasm_loop_uses(blks, al_fx_add(bi, int64_t{1}), nb, ilb, m2);
  }
}

/// Count effective (non-rskip) reloads per variable across all `across` keys.
// local
[[nodiscard]] AlVal xa_be_wasm_eff_acnt_names(auto xs, auto sk, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto v = al_head(xs);
    return xa_be_wasm_eff_acnt_names(
      al_tail(xs),
      sk,
      [&]() -> AlVal {
        if ((!al_is_null(sk)) && (!(al_is_null(al_get(sk, v))))) {
          return m;
        } else {
          return al_put(m, v, al_fx_add(int64_t{1}, [&]() -> AlVal {
            const auto c = al_get(m, v);
            if (al_is_null(c)) {
              return int64_t{0};
            } else {
              return c;
            }
          }()));
        }
      }()
    );
  }
}

/// Accumulate effective (non-rskip) reload counts across `ks` of `across` (skipping cold blocks).
// local
[[nodiscard]] AlVal xa_be_wasm_eff_acnt(auto ks, auto across, auto rskip, auto blks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    const auto bi = al_fx_div(k, int64_t{100000});
    const auto cold = al_and(
      (bi >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (bi < xa_air_v_nblks(blks)),
          [&]() -> AlVal {
            return xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, bi)), "cold");
          }
        );
      }
    );
    return xa_be_wasm_eff_acnt(
      al_tail(ks),
      across,
      rskip,
      blks,
      al_if(al_truthy(cold), [&]() { return m; }, [&]() { return xa_be_wasm_eff_acnt_names(al_get(across, k), al_get(rskip, k), m); })
    );
  }
}

/// Choose exclusive shadow-slot-resident vals with `rskip`-adjusted reload counts, loop awareness, and compact stub sizing.
// local
[[nodiscard]] AlVal xa_be_wasm_slot_res_opt_loop(auto names, auto slots, auto mult, auto acnt, auto uses, auto luses, auto compact_p, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    const auto nm = al_head(names);
    const auto sl = al_get(slots, nm);
    const auto s = [&]() -> AlVal {
      const auto v = al_get(acnt, nm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto u = [&]() -> AlVal {
      const auto v = al_get(uses, nm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto in_lp = (!(al_is_null(al_get(luses, nm))));
    const auto ok = al_and(
      (al_get(mult, sl) == int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          (s >= int64_t{1}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_truthy(compact_p)) {
                return ((sl < int64_t{16}) || (al_fx_mul(int64_t{3}, u) <= al_fx_mul(int64_t{7}, s)));
              } else {
                return (((!al_truthy(in_lp)) || (u <= int64_t{4})) &&
                  (al_fx_mul(int64_t{3}, u) <= al_fx_mul(int64_t{7}, s)));
              }
            }();
          }
        );
      }
    );
    return xa_be_wasm_slot_res_opt_loop(
      al_tail(names),
      slots,
      mult,
      acnt,
      uses,
      luses,
      compact_p,
      al_if(al_truthy(ok), [&]() { return al_put(m, nm, sl); }, [&]() { return m; })
    );
  }
}

/// Build mode- and loop-aware exclusive slot-resident map (`val-name -> shadow slot index`).
[[nodiscard]] AlVal xa_be_wasm_slot_res_map_opt(auto slots, auto across, auto rskip, auto uses, auto blks, auto ilb, auto compact_p) {
  const auto ks = al_map_keys(slots);
  if (al_list_empty(ks)) {
    return AlMap{};
  } else {
    const auto mult = xa_be_wasm_slot_mult(ks, slots, AlMap{});
    const auto acnt = xa_be_wasm_eff_acnt(al_map_keys(across), across, rskip, blks, AlMap{});
    const auto luses = al_if((al_is_null(ilb) || (al_len(ilb) == int64_t{0})), [&]() { return AlMap{}; }, [&]() { return xa_be_wasm_loop_uses(blks, int64_t{0}, xa_air_v_nblks(blks), ilb, AlMap{}); });
    return xa_be_wasm_slot_res_opt_loop(ks, slots, mult, acnt, uses, luses, compact_p, AlMap{});
  }
}

/// Compact Wasm32 `rt_w1d_strbuf_push_i64` and `rt_fbip_strbuf_push_i64` (replaces 4 KiB unrolled SWAR8).
[[nodiscard]] AlVal xa_be_wasm_diet_strbuf_i64_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_push_i64",
      sexp(
        sexp(al_sym("sb"), al_sym("val")),
        sexp(al_sym("value"), al_sym("val")),
        sexp(al_sym("unique"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("x"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("value"))
          ),
          sexp(
            al_sym("neg"),
            al_sym("i64"),
            sexp(al_sym("if"), sexp(al_sym("<"), al_sym("x"), int64_t{0}), int64_t{1}, int64_t{0})
          ),
          sexp(
            al_sym("u"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("x"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("x")),
              al_sym("x")
            )
          ),
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{24})),
          sexp(al_sym("idx"), al_sym("i64"), int64_t{24})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("u"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("idx"), int64_t{23}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("buf"),
              int64_t{23},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{48})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("u"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1})),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("buf"),
              al_sym("idx"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("u"), int64_t{10}), int64_t{48})
              )
            ),
            sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("udiv"), al_sym("u"), int64_t{10}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1})),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("buf"),
              al_sym("idx"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("-"), int64_t{24}, al_sym("idx")))),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("out"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_strbuf_reserve",
              al_sym("sb"),
              al_sym("cnt"),
              al_sym("unique")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("out")))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("ptr+"), al_sym("p"), sexp(al_sym("+"), al_sym("n"), int64_t{19})),
                sexp(al_sym("ptr+"), al_sym("buf"), al_sym("idx")),
                al_sym("cnt")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("p"),
                int64_t{3},
                sexp(al_sym("+"), al_sym("n"), al_sym("cnt"))
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_push_i64",
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_strbuf_push_i64",
        al_sym("sb"),
        al_sym("x"),
        int64_t{1}
      )
    )
  );
}

/// Frameless struct-getter helpers (`rt_wasm_sget_*`) for `--wasm-compact` 1-block getter outlining.
[[nodiscard]] AlVal xa_be_wasm_diet_sget_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_any",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
          al_sym("off")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_i64",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              al_sym("off")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_chk_i64", al_sym("r")),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_int",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              al_sym("off")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_chk_int", al_sym("r")),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_tag2",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              al_sym("off")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_chk_tag2", al_sym("r")),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_pair",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              al_sym("off")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_chk_pair", al_sym("r")),
        sexp(al_sym("ret"), al_sym("r"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_sget_sub",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64")),
        sexp(al_sym("sub"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_chk_struct",
        al_sym("v"),
        al_sym("len_fx"),
        al_sym("sym")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("v"))),
              al_sym("off")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_chk_sub", al_sym("r"), al_sym("sub")),
        sexp(al_sym("ret"), al_sym("r"))
      )
    )
  );
}

/// True when any parameter `(name . ty)` in `params` has FFI type string `want`.
// local
[[nodiscard]] AlVal xa_be_wasm_params_has_ty_p(auto params, auto want) {
  if (al_is_null(params)) {
    return nullptr;
  } else {
    const auto p = al_head(params);
    const auto ty = al_if(al_is_pair(p), [&]() { return al_str(al_tail(p)); }, [&]() { return al_str(p); });
    if (al_equal(ty, want)) {
      return true;
    } else {
      return xa_be_wasm_params_has_ty_p(al_tail(params), want);
    }
  }
}

/// True when any `export-c` declaration in `exps` takes a parameter of FFI type `want` (e.g. `"c-bytes"`).
[[nodiscard]] AlVal xa_be_wasm_exps_has_ty_p(auto exps, auto want) {
  if (al_is_null(exps)) {
    return nullptr;
  } else if (al_truthy(xa_be_wasm_params_has_ty_p(xa_ffi_exp_params(al_head(exps)), want))) {
    return true;
  } else {
    return xa_be_wasm_exps_has_ty_p(al_tail(exps), want);
  }
}

/// Convert each export parameter into a val stored in frame slot si (consuming 2 i32 locals for `c-bytes`).
[[nodiscard]] AlVal xa_be_wasm_exp_params_at(auto ps, auto si, auto li, auto fx, auto mc, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto ty = al_str(al_tail(al_head(ps)));
    if (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) {
      const auto rfn = (al_equal(ty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      const auto push = xa_be_wasm_asm(
        nullptr,
        lget(li),
        op(int64_t{173}),
        lget(al_fx_add(li, int64_t{1})),
        op(int64_t{173}),
        call_fn(rfn, mc)
      );
      return xa_be_wasm_exp_params_at(
        al_tail(ps),
        al_fx_add(si, int64_t{1}),
        al_fx_add(li, int64_t{2}),
        fx,
        mc,
        xa_be_wasm_slot_put(si, push, fx, acc)
      );
    } else {
      return xa_be_wasm_exp_params_at(
        al_tail(ps),
        al_fx_add(si, int64_t{1}),
        al_fx_add(li, int64_t{1}),
        fx,
        mc,
        xa_be_wasm_slot_put(
          si,
          xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(li, nullptr)),
          fx,
          acc
        )
      );
    }
  }
}

/// Convert each export parameter into a val stored in frame slot i.
[[nodiscard]] AlVal xa_be_wasm_exp_params(auto ps, auto i, auto fx, auto mc, auto acc) {
  return xa_be_wasm_exp_params_at(ps, i, i, fx, mc, acc);
}

/// Wasm valtypes of FFI parameters (`c-bytes` expands to two `i32` params: ptr, len).
[[nodiscard]] AlVal xa_be_wasm_ffi_pvts(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto ty = al_str(al_tail(al_head(ps)));
    if (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) {
      return xa_be_wasm_ffi_pvts(al_tail(ps), al_cons(int64_t{127}, al_cons(int64_t{127}, acc)));
    } else {
      return xa_be_wasm_ffi_pvts(al_tail(ps), al_cons(xa_be_wasm_ffi_vt(ty), acc));
    }
  }
}

