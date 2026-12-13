// [Alien pure view (cpp) | 179 fns, 0 structs | 12 effectful]
// effects: spawn=1

#include <any>
#include <cmath>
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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename R, typename T> inline R al_narrow(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);
  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }
  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {
    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};
    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
  } else if constexpr (requires { x.template try_as<R>(); }) {
    if (const auto* p = x.template try_as<R>()) return *p;
    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
    else return R{};
  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&
                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&
                     requires { x.begin(); x.end(); x.size(); }) {
    R out;
    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());
    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));
    return out;
  } else { (void)x; return R{}; }
}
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
template <typename A> inline auto al_fx_neg(const A& a) {
  using DA = std::decay_t<A>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {
    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));
  } else if constexpr (std::is_floating_point_v<DA>) {
    return -static_cast<double>(a);
  } else { return -AlVal(a); }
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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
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
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline AlPid<> al_self() { return 0; }
inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }
template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }
inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }
inline double al_f32_fma(double a, double b, double c) {
  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));
}

// Alien `int` is an exact integer; this C++20 view spells it as 64-bit AlInt: int arithmetic is checked and
// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.
using AlInt = int64_t;

[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_equal_loop(std::vector<AlVal> stk, std::vector<AlVal> ok_self, int64_t ok_cnt, bool probe, bool plain);
[[nodiscard]] bool xae_equal(auto a, auto b);
[[nodiscard]] bool xae_val_has_raw_loop(std::vector<AlVal> stk, AlMap seen);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_raw_go(auto v, AlMap memo);
[[nodiscard]] std::vector<AlVal> xae_raw_undeco(std::vector<AlVal> xs, std::vector<AlVal> acc);
[[nodiscard]] std::string xae_mod_trait_decl_name(auto f, std::string mname);
[[nodiscard]] XaeStrList xae_mod_trait_method_names(auto ms0, std::string mname, XaeStrList acc);
[[nodiscard]] XaeStrList xae_mod_trait_method_names_l(auto ms, std::string mname, XaeStrList acc);
[[nodiscard]] XaeStrSet xae_mod_add_trait_defs(XaeStrList names, XaeStrSet defmap);
[[nodiscard]] AlVal xae_mod_rw_type_list(auto xs, auto tpset, auto env, auto acc);
[[nodiscard]] AlVal xae_mod_subpat_eval(auto pat, auto headp, auto env, auto pvars, auto base_lex);
[[nodiscard]] AlVal xae_mod_pat_list(auto xs, auto env, auto pvars, auto base_lex, auto acc);
[[nodiscard]] std::vector<AlVal> xae_mod_params_binders(std::vector<AlVal> ps, std::vector<AlVal> acc);
[[nodiscard]] AlVal xae_mod_rw_params_loop(auto ps, auto lex, auto env, auto acc);
[[nodiscard]] AlVal xae_mod_rw_param_spec(auto p, auto lex, auto env);

/// Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard.
[[nodiscard]] AlVal xae_bmac_wrap_arg(auto expr, auto kind, auto bname) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("any"))) {
    return expr;
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    return al_list(al_sym("xae-expect-str"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return al_list(al_sym("xae-expect-int"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("idx"))) {
    return al_list(al_sym("xae-expect-idx"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("cidx"))) {
    return al_list(al_sym("xae-expect-cidx"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    return al_list(al_sym("xae-expect-vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("map"))) {
    return al_list(al_sym("xae-expect-map"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("pid"))) {
    return al_list(al_sym("xae-expect-pid"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("slice"))) {
    return al_list(al_sym("xae-expect-slice"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return al_list(al_sym("xae-expect-f64"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("f64num"))) {
    return al_list(al_sym("xae-expect-f64num"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("f64num-f64"))) {
    return al_list(al_sym("f64"), al_list(al_sym("xae-expect-f64num"), expr, bname));
  } else if (al_equal(xar_case_k, al_sym("f64vec"))) {
    return al_list(al_sym("xae-expect-f64vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("i64vec"))) {
    return al_list(al_sym("xae-expect-i64vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("f32vec"))) {
    return al_list(al_sym("xae-expect-f32vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("i32vec"))) {
    return al_list(al_sym("xae-expect-i32vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("u8vec"))) {
    return al_list(al_sym("xae-expect-u8vec"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return al_list(al_sym("xae-expect-i32"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("u8"))) {
    return al_list(al_sym("xae-expect-u8"), expr, bname);
  } else if (al_equal(xar_case_k, al_sym("pvec"))) {
    return al_list(al_sym("xae-expect-pvec"), expr, bname);
  } else {
    throw std::runtime_error(al_str(al_cat("Unknown xae-def-b arg kind: ", al_str(kind))));
  }
}

/// Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation.
[[nodiscard]] AlVal xae_bmac_build(auto fname, auto bname, auto caps, auto op, auto kinds, auto asym, auto gsym) {
  const auto body = [&]() -> AlVal {
    if (al_is_null(kinds)) {
      return al_list(al_list(al_sym("xae-arity0"), asym, bname), al_list(op));
    } else if (al_is_null(al_tail(kinds))) {
      return al_list(
        al_list(
          op,
          xae_bmac_wrap_arg(al_list(al_sym("xae-arity1"), asym, bname), al_head(kinds), bname)
        )
      );
    } else if (al_is_null(al_tail(al_tail(kinds)))) {
      return al_list(
        al_list(al_sym("xae-arity2"), asym, bname),
        al_list(
          op,
          xae_bmac_wrap_arg(al_list(al_sym("car"), asym), al_head(kinds), bname),
          xae_bmac_wrap_arg(al_list(al_sym("cadr"), asym), al_head(al_tail(kinds)), bname)
        )
      );
    } else if (al_is_null(al_tail(al_tail(al_tail(kinds))))) {
      return al_list(
        al_list(al_sym("xae-arity3"), asym, bname),
        al_list(
          op,
          xae_bmac_wrap_arg(al_list(al_sym("car"), asym), al_head(kinds), bname),
          xae_bmac_wrap_arg(al_list(al_sym("cadr"), asym), al_head(al_tail(kinds)), bname),
          xae_bmac_wrap_arg(
            al_list(al_sym("nth"), int64_t{2}, asym),
            al_nth(int64_t{2}, kinds),
            bname
          )
        )
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported xae-def-b arity for ", bname)));
    }
  }();
  if (al_is_null(caps)) {
    return al_cons(al_sym("def"), al_cons(fname, al_cons(al_list(asym, gsym), body)));
  } else {
    return al_cons(al_sym("def"), al_cons(fname, al_cons(al_list(asym, gsym), al_cons(caps, body))));
  }
}

/// Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks.
// macro
[[nodiscard]] AlVal xae_def_b(auto fname, auto bname, auto op, const std::vector<AlVal>& kinds) {
  return xae_bmac_build(
    fname,
    bname,
    nullptr,
    op,
    kinds,
    al_quasiquote(al_sym("a#")),
    al_quasiquote(al_sym("g#"))
  );
}

/// Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result.
// local
[[nodiscard]] double xae_fma_result(double x) {
  if (x == x) {
    return x;
  } else {
    return bits_to_f64(int64_t{9221120237041090560LL});
  }
}

/// Delegate to the native exact fallback or fused instruction, not a multiply and add.
// local
[[nodiscard]] double xae_fma64(double a, double b, double c) {
  return xae_fma_result(al_f64_fma(a, b, c));
}

/// Round inputs and result at binary32 precision through the public builtin.
// local
[[nodiscard]] double xae_fma32(double a, double b, double c) {
  return xae_fma_result(al_f32_fma(a, b, c));
}

[[maybe_unused]] static const int xar_init_6 = []() -> int {
  (void)(xae_def_b(xae_b_f64_fma, "f64-fma", xae_fma64, f64num_f64, f64num_f64, f64num_f64));
  return 0;
}();

[[maybe_unused]] static const int xar_init_7 = []() -> int {
  (void)(xae_def_b(xae_b_f32_fma, "f32-fma", xae_fma32, f64num_f64, f64num_f64, f64num_f64));
  return 0;
}();

[[maybe_unused]] static const int xar_init_8 = []() -> int {
  (void)(xae_def_b(xae_b_f64_floor, "f64-floor", f64_floor, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_9 = []() -> int {
  (void)(xae_def_b(xae_b_f64_ceil, "f64-ceil", f64_ceil, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_10 = []() -> int {
  (void)(xae_def_b(xae_b_f64_trunc, "f64-trunc", f64_trunc, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_11 = []() -> int {
  (void)(xae_def_b(xae_b_f16_widen, "f16-bits->f32", f16_bits_to_f32, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_12 = []() -> int {
  (void)(xae_def_b(xae_b_f16_narrow, "f32->f16-bits", f32_to_f16_bits, f64num_f64));
  return 0;
}();

/// Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive.
// macro
[[nodiscard]] AlVal xae_def_b_cap(auto fname, auto bname, auto caps, auto op, const std::vector<AlVal>& kinds) {
  return xae_bmac_build(
    fname,
    bname,
    caps,
    op,
    kinds,
    al_quasiquote(al_sym("a#")),
    al_quasiquote(al_sym("g#"))
  );
}

/// Resolves a signed index after the caller has checked the container and index types.
// local
[[nodiscard]] int64_t xae_checked_relative_index(int64_t idx, int64_t n, auto nonl_msg) {
  const auto resolved = al_if((idx < int64_t{0}), [&]() { return (idx + n); }, [&]() { return idx; });
  if ((resolved >= int64_t{0}) && (resolved < n)) {
    return resolved;
  } else if (al_truthy(nonl_msg)) {
    return xae_raise_nonl(nonl_msg);
  } else {
    return xae_raise("Index out of bounds");
  }
}

/// Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors.
// macro
[[nodiscard]] AlVal xae_def_b_ref(auto fname, auto bname, auto ckind, auto ikind, auto len_fn, auto ref_fn) {
  const auto asym = al_quasiquote(al_sym("a#"));
  const auto gsym = al_quasiquote(al_sym("g#"));
  const auto c_expr = xae_bmac_wrap_arg(al_list(al_sym("car"), asym), ckind, bname);
  const auto i_expr = xae_bmac_wrap_arg(al_list(al_sym("cadr"), asym), ikind, bname);
  const auto is_pvec = al_equal(bname, "pvec-ref");
  const auto oob = al_if(al_truthy(is_pvec), [&]() { return "pvec-ref: index out of bounds"; }, [&]() { return nullptr; });
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_unquote(asym), al_unquote(gsym)),
    sexp(al_sym("xae-arity2"), al_unquote(asym), al_unquote(bname)),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("v#"), al_unquote(c_expr)),
        sexp(al_sym("idx#"), al_unquote(i_expr)),
        sexp(
          al_sym("ridx#"),
          sexp(
            al_sym("xae-checked-relative-index"),
            al_sym("idx#"),
            sexp(al_unquote(len_fn), al_sym("v#")),
            al_unquote(oob)
          )
        )
      ),
      sexp(al_unquote(ref_fn), al_sym("v#"), al_sym("ridx#"))
    )
  ));
}

/// Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
/// compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
// macro
[[nodiscard]] AlVal xae_def_b_set(auto fname, auto bname, auto ckind, auto vkind, auto len_fn, auto set_fn) {
  const auto asym = al_quasiquote(al_sym("a#"));
  const auto gsym = al_quasiquote(al_sym("g#"));
  const auto is_pvec = al_equal(bname, "pvec-set");
  const auto c_expr = xae_bmac_wrap_arg(al_list(al_sym("car"), asym), ckind, bname);
  const auto i_expr = xae_bmac_wrap_arg(
    al_list(al_sym("cadr"), asym),
    (al_truthy(is_pvec) ? al_sym("idx") : al_sym("cidx")),
    bname
  );
  const auto v_expr = xae_bmac_wrap_arg(al_list(al_sym("nth"), int64_t{2}, asym), vkind, bname);
  const auto oob = al_if(al_truthy(is_pvec), [&]() { return "pvec-set: index out of bounds"; }, [&]() { return nullptr; });
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_unquote(asym), al_unquote(gsym)),
    sexp(al_sym("xae-arity3"), al_unquote(asym), al_unquote(bname)),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("v#"), al_unquote(c_expr)),
        sexp(al_sym("idx#"), al_unquote(i_expr)),
        sexp(
          al_sym("ridx#"),
          sexp(
            al_sym("xae-checked-relative-index"),
            al_sym("idx#"),
            sexp(al_unquote(len_fn), al_sym("v#")),
            al_unquote(oob)
          )
        )
      ),
      sexp(al_unquote(set_fn), al_sym("v#"), al_sym("ridx#"), al_unquote(v_expr))
    )
  ));
}

/// Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op.
// macro
[[nodiscard]] AlVal xae_def_b_veclen2(auto fname, auto bname, auto vkind, auto len_fn, auto op) {
  const auto asym = al_quasiquote(al_sym("a#"));
  const auto gsym = al_quasiquote(al_sym("g#"));
  const auto a_expr = xae_bmac_wrap_arg(al_list(al_sym("car"), asym), vkind, bname);
  const auto b_expr = xae_bmac_wrap_arg(al_list(al_sym("cadr"), asym), vkind, bname);
  const auto mm = al_if((al_equal(bname, "f32-vec-add") || al_equal(bname, "i32-vec-add")), [&]() { return al_cat(bname, " length mismatch"); }, [&]() { return "Index out of bounds"; });
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_unquote(asym), al_unquote(gsym)),
    sexp(al_sym("xae-arity2"), al_unquote(asym), al_unquote(bname)),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("x#"), al_unquote(a_expr)), sexp(al_sym("y#"), al_unquote(b_expr))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("not"),
          sexp(
            al_sym("fx="),
            sexp(al_unquote(len_fn), al_sym("x#")),
            sexp(al_unquote(len_fn), al_sym("y#"))
          )
        ),
        sexp(al_sym("xae-raise"), al_unquote(mm)),
        sexp(al_unquote(op), al_sym("x#"), al_sym("y#"))
      )
    )
  ));
}

/// Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length.
// macro
[[nodiscard]] AlVal xae_def_b_bytes_at(auto fname, auto bname, auto width, auto op) {
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_sym("a#"), al_sym("g#")),
    sexp(al_sym("xae-arity2"), al_sym("a#"), al_unquote(bname)),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("s#"),
          sexp(al_sym("xae-expect-str"), sexp(al_sym("car"), al_sym("a#")), al_unquote(bname))
        ),
        sexp(al_sym("off#"), sexp(al_sym("cadr"), al_sym("a#"))),
        sexp(al_sym("n#"), sexp(al_sym("len"), al_sym("s#")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("not"),
            sexp(
              al_sym("and"),
              sexp(al_sym("numberp"), al_sym("off#")),
              sexp(al_sym("xae-fix61p"), al_sym("off#"))
            )
          ),
          sexp(al_sym("<"), al_sym("off#"), int64_t{0}),
          sexp(al_sym(">"), sexp(al_sym("+"), al_sym("off#"), al_unquote(width)), al_sym("n#"))
        ),
        sexp(al_sym("xae-raise"), "Index out of bounds"),
        sexp(al_unquote(op), al_sym("s#"), al_sym("off#"))
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_19 = []() -> int {
  (void)(xae_def_b(xae_b_cons, "cons", cons, any, any));
  return 0;
}();

/// Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error).
[[nodiscard]] AlVal xae_safe_car(auto x, [[maybe_unused]] auto who) {
  if (al_is_null(x)) {
    return nullptr;
  } else if (al_is_pair(x)) {
    return al_head(x);
  } else {
    return xae_raise("Expected pair");
  }
}

/// Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error).
[[nodiscard]] AlVal xae_safe_cdr(auto x, [[maybe_unused]] auto who) {
  if (al_is_null(x)) {
    return nullptr;
  } else if (al_is_pair(x)) {
    return al_tail(x);
  } else {
    return xae_raise("Expected pair");
  }
}

/// Builtin handler for car with nil-tolerance and non-pair error parity.
[[nodiscard]] AlVal xae_b_car(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_car(xae_arity1(args, "car"), "car");
}

/// Builtin handler for cdr with nil-tolerance and non-pair error parity.
[[nodiscard]] AlVal xae_b_cdr(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_cdr(xae_arity1(args, "cdr"), "cdr");
}

/// Builtin handler for cadr composing nil-tolerant cdr then car.
[[nodiscard]] AlVal xae_b_cadr(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_car(xae_safe_cdr(xae_arity1(args, "cadr"), "cadr"), "cadr");
}

/// Builtin handler for cddr composing two nil-tolerant cdr steps.
[[nodiscard]] AlVal xae_b_cddr(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_cdr(xae_safe_cdr(xae_arity1(args, "cddr"), "cddr"), "cddr");
}

/// Builtin handler for caar composing two nil-tolerant car steps.
[[nodiscard]] AlVal xae_b_caar(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_car(xae_safe_car(xae_arity1(args, "caar"), "caar"), "caar");
}

/// Builtin handler for cdar composing nil-tolerant car then cdr.
[[nodiscard]] AlVal xae_b_cdar(auto args, [[maybe_unused]] auto genv) {
  return xae_safe_cdr(xae_safe_car(xae_arity1(args, "cdar"), "cdar"), "cdar");
}

/// Builtin handler for list returning its evaluated argument list directly.
[[nodiscard]] AlVal xae_b_list(auto args, [[maybe_unused]] auto genv) {
  return args;
}

[[maybe_unused]] static const int xar_init_29 = []() -> int {
  (void)(xae_def_b(xae_b_null, "null", null, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_30 = []() -> int {
  (void)(xae_def_b(xae_b_not, "not", not_, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_31 = []() -> int {
  (void)(xae_def_b(xae_b_pairp, "pairp", pairp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_32 = []() -> int {
  (void)(xae_def_b(xae_b_symbolp, "symbolp", symbolp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_33 = []() -> int {
  (void)(xae_def_b(xae_b_stringp, "stringp", stringp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_34 = []() -> int {
  (void)(xae_def_b(xae_b_numberp, "numberp", numberp, any));
  return 0;
}();

/// Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
/// range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
[[nodiscard]] AlVal xae_b_fixnump(auto args, [[maybe_unused]] auto genv) {
  const auto v = xae_arity1(args, "fixnump");
  return al_and(
    al_is_int(v),
    [&]() -> AlVal {
      return al_and(
        (!al_is_f64(v)),
        [&]() -> AlVal {
          return al_and(xae_fix61p(v), [&]() -> AlVal { return true; });
        }
      );
    }
  );
}

/// Builtin handler for functionp that excludes interpreted futures from matching as functions.
[[nodiscard]] AlVal xae_b_functionp(auto args, [[maybe_unused]] auto genv) {
  const auto v = xae_arity1(args, "functionp");
  return al_and(functionp(v), [&]() -> AlVal { return (!al_truthy(xae_futurep(v))); });
}

[[maybe_unused]] static const int xar_init_37 = []() -> int {
  (void)(xae_def_b(xae_b_eq, "eq", eq, any, any));
  return 0;
}();

/// Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack.
[[nodiscard]] std::vector<AlVal> xae_push_eq_vec(std::vector<AlVal> a, std::vector<AlVal> b, int64_t i, int64_t nd, std::vector<AlVal> stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_push_eq_vec(
      a,
      b,
      al_fx_sub(i, int64_t{1}),
      nd,
      al_cons(al_cons(nd, al_cons(al_at(a, i), al_at(b, i))), stk)
    );
  }
}

/// Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
/// contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
[[nodiscard]] AlVal xae_map_find_eq_key_loop(AlMap m, auto k, bool k_has_raw, std::vector<AlVal> ks) {
  if (al_list_empty(ks)) {
    return nullptr;
  } else if ((k_has_raw || xae_val_has_raw_loop(std::vector<AlVal>{al_head(ks)}, xae_eqt_new())) &&
    xae_equal(al_head(ks), k)) {
    return al_cons(true, al_head(ks));
  } else {
    return xae_map_find_eq_key_loop(m, k, k_has_raw, al_tail(ks));
  }
}

/// Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct.
[[nodiscard]] AlVal xae_map_find_eq_key(AlMap m, auto k, std::vector<AlVal> ks) {
  if (al_list_empty(ks)) {
    return nullptr;
  } else {
    const auto k_raw = xae_val_has_raw_loop(std::vector<AlVal>{k}, xae_eqt_new());
    if (al_truthy(k_raw) || xae_val_has_raw_loop(ks, xae_eqt_new())) {
      return xae_map_find_eq_key_loop(m, k, al_truthy(k_raw), ks);
    } else {
      return nullptr;
    }
  }
}

/// Tests whether any element of an f64-vec is IEEE NaN.
[[nodiscard]] bool xae_f64_vec_has_nan_p(std::vector<double> v, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_vec_ref(v, i);
    return (!(x == x));
  }())) {
    return true;
  } else {
    return xae_f64_vec_has_nan_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Tests whether any element of an f32-vec is IEEE NaN.
[[nodiscard]] bool xae_f32_vec_has_nan_p(std::vector<float> v, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_vec_ref(v, i);
    return (!(x == x));
  }())) {
    return true;
  } else {
    return xae_f32_vec_has_nan_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table).
// local
[[nodiscard]] bool xae_has_nan_loop(std::vector<AlVal> stk, AlMap seen) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_f64(item)) {
      if (!(item == item)) {
        return true;
      } else {
        return xae_has_nan_loop(rem, seen);
      }
    } else if (al_truthy(xae_nan_map_p(item))) {
      return true;
    } else if (al_is_vec(item)) {
      if (xae_f64_vec_has_nan_p(item, int64_t{0}, al_len(item))) {
        return true;
      } else {
        return xae_has_nan_loop(rem, seen);
      }
    } else if (al_is_vec(item)) {
      if (xae_f32_vec_has_nan_p(item, int64_t{0}, al_len(item))) {
        return true;
      } else {
        return xae_has_nan_loop(rem, seen);
      }
    } else if (al_truthy(xae_raw_struct_p(item))) {
      if (al_truthy(xae_eqt_has(seen, item))) {
        return xae_has_nan_loop(rem, seen);
      } else {
        return xae_has_nan_loop(al_cons(xae_raw_struct_inner(item), rem), xae_eqt_add(seen, item));
      }
    } else if (al_is_pair(item) || al_is_vec(item)) {
      if (al_truthy(xae_eqt_has(seen, item))) {
        return xae_has_nan_loop(rem, seen);
      } else {
        const auto ns = xae_eqt_add(seen, item);
        if (al_is_pair(item)) {
          return xae_has_nan_loop(al_cons(al_head(item), al_cons(al_tail(item), rem)), ns);
        } else {
          return xae_has_nan_loop(xae_push_vec_work(item, al_fx_sub(al_len(item), int64_t{1}), rem), ns);
        }
      }
    } else {
      return xae_has_nan_loop(rem, seen);
    }
  }
}

/// The root of the walk has no pending siblings. Peel unary spines without building an identity table;
/// a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
// local
[[nodiscard]] bool xae_has_nan_p(auto v) {
  if (al_is_null(v) ||
    al_is_int(v) ||
    al_is_sym(v) ||
    al_is_str(v) ||
    al_is_pid(v) ||
    al_truthy(slicep(v)) ||
    al_is_map(v) ||
    al_is_vec(v) ||
    al_is_vec(v) ||
    al_is_vec(v) ||
    al_truthy(functionp(v))) {
    return false;
  } else if (al_is_f64(v)) {
    return (!(v == v));
  } else if (al_is_pair(v) && al_is_null(al_tail(v))) {
    return xae_has_nan_p(al_head(v));
  } else if (al_is_vec(v) && (al_len(v) == int64_t{1})) {
    return xae_has_nan_p(al_at_c<0>(v));
  } else if (al_is_vec(v) && (al_len(v) == int64_t{2}) && al_is_int(al_at_c<1>(v))) {
    return xae_has_nan_p(al_at_c<0>(v));
  } else if (al_truthy(xae_nan_map_p(v))) {
    return true;
  } else {
    return xae_has_nan_loop(std::vector<AlVal>{v}, xae_eqt_new());
  }
}

/// Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free).
[[nodiscard]] bool xae_host_map_vals_have_nan_p(AlMap m, std::vector<AlVal> ks) {
  if (al_list_empty(ks)) {
    return false;
  } else if (xae_has_nan_p(al_get(m, al_head(ks)))) {
    return true;
  } else {
    return xae_host_map_vals_have_nan_p(m, al_tail(ks));
  }
}

/// Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss.
[[nodiscard]] AlVal xae_host_map_get_eq(AlMap m, auto k, auto default_, bool plain) {
  const auto hit = al_map_get_or(m, k, xae_unbound_sentinel);
  if (!(al_eq(hit, xae_unbound_sentinel))) {
    return hit;
  } else if (plain) {
    return default_;
  } else if (al_truthy(xae_raw_struct_p(k))) {
    const auto h2 = al_map_get_or(m, xae_raw_struct_inner(k), xae_unbound_sentinel);
    if (!(al_eq(h2, xae_unbound_sentinel))) {
      return h2;
    } else {
      return default_;
    }
  } else if (al_is_vec(k) || al_is_pair(k) || al_is_map(k)) {
    const auto found = xae_map_find_eq_key(m, k, al_map_keys(m));
    if (al_truthy(found)) {
      return al_get(m, al_tail(found));
    } else {
      return default_;
    }
  } else {
    return default_;
  }
}

/// Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity.
[[nodiscard]] AlVal xae_map_get_eq(auto m, auto k, auto default_, bool plain) {
  if (xae_has_nan_p(k)) {
    return default_;
  } else {
    return xae_host_map_get_eq(
      al_if(al_truthy(xae_nan_map_p(m)), [&]() { return xae_nan_map_base(m); }, [&]() { return m; }),
      k,
      default_,
      plain
    );
  }
}

/// Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs).
[[nodiscard]] bool xae_map_has_eq(auto m, auto k, bool plain) {
  return (!(al_eq(xae_map_get_eq(m, k, xae_unbound_sentinel, plain), xae_unbound_sentinel)));
}

/// Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k.
[[nodiscard]] AlMap xae_host_map_put_eq(AlMap m, auto k, auto v, bool plain) {
  if (plain || (!(al_is_pair(k) || al_is_vec(k) || al_is_map(k)))) {
    return al_put(m, k, v);
  } else if (al_has(m, k)) {
    return al_put(m, k, v);
  } else if (al_truthy(xae_raw_struct_p(k))) {
    const auto iv = xae_raw_struct_inner(k);
    if (al_has(m, iv)) {
      return al_put(al_del(m, iv), k, v);
    } else {
      return al_put(m, k, v);
    }
  } else if (al_is_vec(k) || al_is_pair(k) || al_is_map(k)) {
    const auto found = xae_map_find_eq_key(m, k, al_map_keys(m));
    if (al_truthy(found)) {
      return al_put(al_del(m, al_tail(found)), k, v);
    } else {
      return al_put(m, k, v);
    }
  } else {
    return al_put(m, k, v);
  }
}

/// Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value.
[[nodiscard]] AlVal xae_map_put_eq(auto m, auto k, auto v, bool plain) {
  if (xae_has_nan_p(k)) {
    if (al_truthy(xae_nan_map_p(m))) {
      return xae_make_nan_map(xae_nan_map_base(m), al_cons(al_cons(k, v), xae_nan_map_entries(m)));
    } else {
      return xae_make_nan_map(m, al_list(al_cons(k, v)));
    }
  } else if (al_truthy(xae_nan_map_p(m))) {
    const auto nbase = xae_host_map_put_eq(xae_nan_map_base(m), k, v, plain);
    const auto entries = xae_nan_map_entries(m);
    if ((!al_is_null(entries)) ||
      xae_has_nan_p(v) ||
      xae_host_map_vals_have_nan_p(nbase, al_map_keys(nbase))) {
      return xae_make_nan_map(nbase, entries);
    } else {
      return nbase;
    }
  } else if (xae_has_nan_p(v)) {
    return xae_make_nan_map(xae_host_map_put_eq(al_narrow<AlMap>(m), k, v, plain), nullptr);
  } else {
    return xae_host_map_put_eq(al_narrow<AlMap>(m), k, v, plain);
  }
}

/// Removes any key structurally equal to non-NaN key k from host map m.
[[nodiscard]] AlMap xae_host_map_del_eq(AlMap m, auto k, bool plain) {
  if (plain || (!(al_is_pair(k) || al_is_vec(k) || al_is_map(k)))) {
    return al_del(m, k);
  } else if (al_has(m, k)) {
    return al_del(m, k);
  } else if (al_truthy(xae_raw_struct_p(k))) {
    const auto iv = xae_raw_struct_inner(k);
    if (al_has(m, iv)) {
      return al_del(m, iv);
    } else {
      return m;
    }
  } else if (al_is_vec(k) || al_is_pair(k) || al_is_map(k)) {
    const auto found = xae_map_find_eq_key(m, k, al_map_keys(m));
    if (al_truthy(found)) {
      return al_del(m, al_tail(found));
    } else {
      return m;
    }
  } else {
    return m;
  }
}

/// Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain.
[[nodiscard]] AlVal xae_map_del_eq(auto m, auto k, bool plain) {
  if (xae_has_nan_p(k)) {
    return m;
  } else if (al_truthy(xae_nan_map_p(m))) {
    const auto base = xae_nan_map_base(m);
    const auto entries = xae_nan_map_entries(m);
    const auto nbase = xae_host_map_del_eq(base, k, plain);
    if (al_eq(nbase, base)) {
      return m;
    } else if ((!al_is_null(entries)) || xae_host_map_vals_have_nan_p(nbase, al_map_keys(nbase))) {
      return xae_make_nan_map(nbase, entries);
    } else {
      return nbase;
    }
  } else {
    return xae_host_map_del_eq(al_narrow<AlMap>(m), k, plain);
  }
}

/// Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
/// (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
[[nodiscard]] AlVal xae_equal_map_get(AlMap mb, auto k, bool plain) {
  const auto v = al_if(plain, [&]() { return al_map_get_or(mb, k, xae_unbound_sentinel); }, [&]() { return xae_map_get_eq(mb, k, xae_unbound_sentinel, false); });
  if (al_eq(v, xae_unbound_sentinel)) {
    return nullptr;
  } else {
    return al_list(v);
  }
}

/// Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
/// settles every scalar-keyed entry before a compound key lookup that might raise.
[[nodiscard]] std::vector<AlVal> xae_equal_map_key_order(std::vector<AlVal> ks, std::vector<AlVal> sc, std::vector<AlVal> cp) {
  if (al_list_empty(ks)) {
    return al_append(al_reverse(sc), al_reverse(cp));
  } else if (al_is_pair(al_head(ks)) || al_is_vec(al_head(ks)) || al_is_map(al_head(ks))) {
    return xae_equal_map_key_order(al_tail(ks), sc, al_cons(al_head(ks), cp));
  } else {
    return xae_equal_map_key_order(al_tail(ks), al_cons(al_head(ks), sc), cp);
  }
}

/// Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
/// nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
/// nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_equal_map_entries(AlMap ma, AlMap mb, std::vector<AlVal> ks, int64_t nd, bool undec, std::vector<AlVal> ok_self, int64_t ok_cnt, bool plain) {
  if (al_list_empty(ks)) {
    return std::make_tuple(al_if(undec, [&]() { return al_sym("undec"); }, [&]() { return true; }), ok_self, ok_cnt);
  } else {
    const auto k = al_head(ks);
    const auto hit = xae_equal_map_get(mb, k, plain);
    if (al_is_null(hit)) {
      return std::make_tuple(nullptr, ok_self, ok_cnt);
    } else {
      const auto [r, ok2, cnt2] = xae_equal_loop(
        std::vector<AlVal>{al_cons(nd, al_cons(al_get(ma, k), al_head(hit)))},
        ok_self,
        ok_cnt,
        true,
        plain
      );
      if (al_is_null(r)) {
        return std::make_tuple(nullptr, ok2, cnt2);
      } else if (al_eq(r, true)) {
        return xae_equal_map_entries(ma, mb, al_tail(ks), nd, undec, ok2, cnt2, plain);
      } else {
        return xae_equal_map_entries(ma, mb, al_tail(ks), nd, true, ok2, cnt2, plain);
      }
    }
  }
}

/// Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error.
[[nodiscard]] AlVal xae_equal_depth_hit(bool probe) {
  if (probe) {
    return al_sym("undec");
  } else {
    return xae_raise("Maximum recursion depth exceeded");
  }
}

/// Checks pointer identity membership (eq) in a list without triggering structural hashing or equality.
[[nodiscard]] bool xae_memq(auto x, std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_eq(x, al_head(xs))) {
    return true;
  } else {
    return xae_memq(x, al_tail(xs));
  }
}

/// Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
/// equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
/// 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
/// depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_equal_loop(std::vector<AlVal> stk, std::vector<AlVal> ok_self, int64_t ok_cnt, bool probe, bool plain) {
  if (al_list_empty(stk)) {
    return std::make_tuple(true, ok_self, ok_cnt);
  } else {
    const auto ent = al_head(stk);
    const auto rem = al_tail(stk);
    const auto d = al_head(ent);
    const auto p = al_tail(ent);
    const auto a = al_head(p);
    const auto b = al_tail(p);
    if (al_eq(a, b) &&
      (al_is_null(a) || al_is_sym(a) || al_is_str(a) || (al_is_int(a) && (!al_is_f64(a))))) {
      return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
    } else if (al_eq(a, b)) {
      if (xae_memq(a, ok_self)) {
        return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
      } else if (xae_has_nan_p(a)) {
        return std::make_tuple(nullptr, ok_self, ok_cnt);
      } else if (ok_cnt < int64_t{1024}) {
        return xae_equal_loop(rem, al_cons(a, ok_self), al_fx_add(ok_cnt, int64_t{1}), probe, plain);
      } else {
        return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
      }
    } else if (al_truthy(xae_nan_map_p(a)) || al_truthy(xae_nan_map_p(b))) {
      if ((d >= int64_t{512}) &&
        al_truthy(xae_mapp(a)) &&
        al_truthy(xae_mapp(b)) &&
        (xae_map_len_val(a) == xae_map_len_val(b))) {
        return std::make_tuple(xae_equal_depth_hit(probe), ok_self, ok_cnt);
      } else {
        return std::make_tuple(nullptr, ok_self, ok_cnt);
      }
    } else {
      const auto aa = al_if(al_truthy(xae_raw_struct_p(a)), [&]() { return xae_raw_struct_inner(a); }, [&]() { return a; });
      const auto bb = al_if(al_truthy(xae_raw_struct_p(b)), [&]() { return xae_raw_struct_inner(b); }, [&]() { return b; });
      if (al_truthy(xae_raw_struct_p(a)) &&
        al_truthy(xae_raw_struct_p(b)) &&
        (!(al_eq(xae_raw_struct_rkind(a), xae_raw_struct_rkind(b))))) {
        return std::make_tuple(nullptr, ok_self, ok_cnt);
      } else if (al_is_pair(aa) && al_is_pair(bb)) {
        if (d >= int64_t{512}) {
          return std::make_tuple(xae_equal_depth_hit(probe), ok_self, ok_cnt);
        } else {
          return xae_equal_loop(
            al_cons(al_cons(al_fx_add(d, int64_t{1}), al_cons(al_head(aa), al_head(bb))), al_cons(al_cons(d, al_cons(al_tail(aa), al_tail(bb))), rem)),
            ok_self,
            ok_cnt,
            probe,
            plain
          );
        }
      } else if (al_is_vec(aa) && al_is_vec(bb)) {
        if (!(al_len(aa) == al_len(bb))) {
          return std::make_tuple(nullptr, ok_self, ok_cnt);
        } else if (al_len(aa) == int64_t{0}) {
          return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
        } else if (d >= int64_t{512}) {
          return std::make_tuple(xae_equal_depth_hit(probe), ok_self, ok_cnt);
        } else {
          return xae_equal_loop(
            xae_push_eq_vec(
              aa,
              bb,
              al_fx_sub(al_len(aa), int64_t{1}),
              al_fx_add(d, int64_t{1}),
              rem
            ),
            ok_self,
            ok_cnt,
            probe,
            plain
          );
        }
      } else if (al_is_map(aa) && al_is_map(bb)) {
        if (!(al_len(aa) == al_len(bb))) {
          return std::make_tuple(nullptr, ok_self, ok_cnt);
        } else if (al_len(aa) == int64_t{0}) {
          return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
        } else if (d >= int64_t{512}) {
          return std::make_tuple(xae_equal_depth_hit(probe), ok_self, ok_cnt);
        } else {
          const auto [r, ok2, cnt2] = xae_equal_map_entries(
            aa,
            bb,
            xae_equal_map_key_order(al_map_keys(aa), {}, {}),
            al_fx_add(d, int64_t{1}),
            false,
            ok_self,
            ok_cnt,
            plain
          );
          if (al_is_null(r)) {
            return std::make_tuple(nullptr, ok2, cnt2);
          } else if (al_eq(r, true)) {
            return xae_equal_loop(rem, ok2, cnt2, probe, plain);
          } else {
            return std::make_tuple(xae_equal_depth_hit(probe), ok2, cnt2);
          }
        }
      } else if (al_equal(aa, bb)) {
        return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain);
      } else {
        return std::make_tuple(nullptr, ok_self, ok_cnt);
      }
    }
  }
}

/// Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values.
// local
[[nodiscard]] bool xae_equal_mode(auto a, auto b, bool plain) {
  if (al_is_pair(a) ||
    al_is_vec(a) ||
    al_is_map(a) ||
    al_is_pair(b) ||
    al_is_vec(b) ||
    al_is_map(b)) {
    const auto [r, _ok, _cnt] = xae_equal_loop(
      std::vector<AlVal>{al_cons(int64_t{0}, al_cons(a, b))},
      {},
      int64_t{0},
      false,
      plain
    );
    return al_eq(r, true);
  } else {
    return al_equal(a, b);
  }
}

/// Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
/// order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
/// program provenance is available.
[[nodiscard]] bool xae_equal(auto a, auto b) {
  return xae_equal_mode(a, b, false);
}

/// Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality.
[[nodiscard]] AlVal xae_b_equal(auto args, auto genv) {
  (void)(xae_arity2(args, "equal"));
  return xae_equal_mode(
    al_head(args),
    al_head(al_tail(args)),
    al_truthy(xae_genv_plain_maps_p(genv))
  );
}

/// Validates that all non-final arguments to append are proper lists.
[[nodiscard]] AlVal xae_append_check_prefix(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return true;
  } else {
    (void)(xae_check_proper_list(al_head(xs), "append"));
    return xae_append_check_prefix(al_tail(xs));
  }
}

/// Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity.
[[nodiscard]] AlVal xae_append_chk_long_rev(auto rxs) {
  if (al_is_null(rxs)) {
    return true;
  } else {
    const auto a = al_head(rxs);
    if (al_is_null(a) || al_is_pair(a)) {
      return xae_append_chk_long_rev(al_tail(rxs));
    } else {
      return xae_raise(al_cat("append expects lists, got ", xae_type_name(a)));
    }
  }
}

/// Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above.
[[nodiscard]] AlVal xae_b_append(auto args, [[maybe_unused]] auto genv) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_truthy(xae_len_gt_p(args, int64_t{1030}))) {
    (void)(xae_append_chk_long_rev(al_tail(al_reverse(args))));
    return al_apply(append, args);
  } else {
    return al_apply(append, args);
  }
}

[[maybe_unused]] static const int xar_init_65 = []() -> int {
  (void)(xae_def_b(xae_b_reverse, "reverse", reverse, any));
  return 0;
}();

/// Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
/// nan-map isolation for AOT length parity.
[[nodiscard]] int64_t xae_length_val(auto v) {
  if (al_truthy(xae_nan_map_p(v))) {
    return int64_t{0};
  } else if (al_truthy(xae_raw_struct_p(v))) {
    return al_len(xae_raw_struct_inner(v));
  } else {
    return al_len(v);
  }
}

[[maybe_unused]] static const int xar_init_67 = []() -> int {
  (void)(xae_def_b(xae_b_length, "length", xae_length_val, any));
  return 0;
}();

/// Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions.
[[nodiscard]] AlVal xae_nth_walk(auto idx, auto cur) {
  if ((idx <= int64_t{0}) || (!al_is_pair(cur))) {
    if ((idx == int64_t{0}) && al_is_pair(cur)) {
      return al_head(cur);
    } else {
      return nullptr;
    }
  } else {
    return xae_nth_walk((idx - int64_t{1}), al_tail(cur));
  }
}

/// Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices.
[[nodiscard]] AlVal xae_b_nth(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "nth"));
  const auto idx = xae_expect_idx(al_head(args), "nth");
  const auto lst = al_head(al_tail(args));
  if (idx < int64_t{0}) {
    return nullptr;
  } else {
    return xae_nth_walk(idx, lst);
  }
}

/// Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
/// Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
[[nodiscard]] AlVal xae_b_elt(auto args, auto genv) {
  (void)(xae_arity2(args, "elt"));
  const auto seq = al_head(args);
  const auto idx = xae_expect_idx(al_head(al_tail(args)), "elt");
  if (al_truthy(xae_plain_vec_p(seq))) {
    return xae_b_vec_ref(args, genv);
  } else if (al_is_str(seq)) {
    const auto n = al_len(seq);
    const auto ridx = al_if((idx < int64_t{0}), [&]() { return (idx + n); }, [&]() { return idx; });
    if ((ridx < int64_t{0}) || (ridx >= n)) {
      return xae_raise("Index out of bounds");
    } else {
      return al_string_ref(seq, ridx);
    }
  } else {
    if (idx < int64_t{0}) {
      return nullptr;
    } else {
      return xae_nth_walk(idx, seq);
    }
  }
}

/// Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity.
[[nodiscard]] AlVal xae_assoc_loop(auto k, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && xae_equal(al_head(al_head(xs)), k)) {
    return al_head(xs);
  } else {
    return xae_assoc_loop(k, al_tail(xs));
  }
}

/// Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails.
[[nodiscard]] AlVal xae_member_loop(auto k, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (xae_equal(al_head(xs), k)) {
    return xs;
  } else {
    return xae_member_loop(k, al_tail(xs));
  }
}

[[maybe_unused]] static const int xar_init_73 = []() -> int {
  (void)(xae_def_b(xae_b_assoc, "assoc", xae_assoc_loop, any, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_74 = []() -> int {
  (void)(xae_def_b(xae_b_member, "member", xae_member_loop, any, any));
  return 0;
}();

/// Validates that a value is an f64 float, raising a descriptive type error otherwise.
[[nodiscard]] AlVal xae_expect_f64(auto v, [[maybe_unused]] auto name) {
  if (al_is_f64(v)) {
    return v;
  } else {
    return xae_raise(al_cat("expected an f64 value, got ", xae_type_name(v)));
  }
}

/// Accumulates variadic integer addition while type-checking each operand.
[[nodiscard]] AlVal xae_add_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_add_loop(al_tail(xs), (acc + xae_expect_int(al_head(xs), "+")));
  }
}

/// Accumulates variadic f64 addition after binary float dispatch.
[[nodiscard]] AlVal xae_f64_add_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_f64_add_loop(al_tail(xs), (acc + xae_expect_f64(al_head(xs), "+")));
  }
}

/// Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition.
[[nodiscard]] AlVal xae_b_add(auto args, [[maybe_unused]] auto genv) {
  if (al_is_null(args)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(args))) {
    return xae_expect_int(al_head(args), "+");
  } else if (al_is_f64(al_head(args)) && al_is_f64(al_head(al_tail(args)))) {
    return xae_f64_add_loop(al_tail(al_tail(args)), (al_head(args) + al_head(al_tail(args))));
  } else {
    return xae_add_loop(args, int64_t{0});
  }
}

/// Accumulates variadic integer subtraction while type-checking each operand.
[[nodiscard]] AlVal xae_sub_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_sub_loop(al_tail(xs), (acc - xae_expect_int(al_head(xs), "-")));
  }
}

/// Accumulates variadic f64 subtraction after binary float dispatch.
[[nodiscard]] AlVal xae_f64_sub_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_f64_sub_loop(al_tail(xs), (acc - xae_expect_f64(al_head(xs), "-")));
  }
}

/// Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction.
[[nodiscard]] AlVal xae_b_sub(auto args, [[maybe_unused]] auto genv) {
  if (al_is_null(args)) {
    return xae_raise("Arity mismatch");
  } else {
    const auto a0 = al_head(args);
    if (al_is_null(al_tail(args))) {
      return (int64_t{0} - xae_expect_int(a0, "-"));
    } else if (al_is_f64(a0) && al_is_f64(al_head(al_tail(args)))) {
      return xae_f64_sub_loop(al_tail(al_tail(args)), (a0 - al_head(al_tail(args))));
    } else {
      return xae_sub_loop(al_tail(args), xae_expect_int(a0, "-"));
    }
  }
}

/// Accumulates variadic integer multiplication while type-checking each operand.
[[nodiscard]] AlVal xae_mul_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_mul_loop(al_tail(xs), (acc * xae_expect_int(al_head(xs), "*")));
  }
}

/// Accumulates variadic f64 multiplication after binary float dispatch.
[[nodiscard]] AlVal xae_f64_mul_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_f64_mul_loop(al_tail(xs), (acc * xae_expect_f64(al_head(xs), "*")));
  }
}

/// Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products.
[[nodiscard]] AlVal xae_b_mul(auto args, [[maybe_unused]] auto genv) {
  if (al_is_null(args)) {
    return int64_t{1};
  } else if (al_is_null(al_tail(args))) {
    return xae_expect_int(al_head(args), "*");
  } else if (al_is_f64(al_head(args)) && al_is_f64(al_head(al_tail(args)))) {
    return xae_f64_mul_loop(al_tail(al_tail(args)), (al_head(args) * al_head(al_tail(args))));
  } else {
    return xae_mul_loop(args, int64_t{1});
  }
}

/// Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error.
[[nodiscard]] AlVal xae_b_div(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "/"));
  if (al_is_f64(al_head(args)) && al_is_f64(al_head(al_tail(args)))) {
    return (al_head(args) / al_head(al_tail(args)));
  } else {
    const auto a = xae_expect_int(al_head(args), "/");
    const auto b = xae_expect_int(al_head(al_tail(args)), "/");
    if (b == int64_t{0}) {
      return xae_raise("Division by zero");
    } else {
      return al_div(a, b);
    }
  }
}

/// Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor.
[[nodiscard]] AlVal xae_b_mod(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "mod"));
  const auto a = xae_expect_int(al_head(args), "mod");
  const auto b = xae_expect_int(al_head(al_tail(args)), "mod");
  if (b == int64_t{0}) {
    return xae_raise("Division by zero");
  } else {
    return al_mod(a, b);
  }
}

/// Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise.
// macro
[[nodiscard]] AlVal xae_def_b_num_cmp(auto fname, auto bname, auto int_op, auto f64_op) {
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_sym("args#"), al_sym("genv#")),
    sexp(al_sym("xae-arity2"), al_sym("args#"), al_unquote(bname)),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("a#"), sexp(al_sym("car"), al_sym("args#"))),
        sexp(al_sym("b#"), sexp(al_sym("cadr"), al_sym("args#")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("f64p"), al_sym("a#")),
          sexp(al_sym("f64p"), al_sym("b#"))
        ),
        sexp(al_unquote(f64_op), al_sym("a#"), al_sym("b#")),
        sexp(
          al_unquote(int_op),
          sexp(al_sym("xae-expect-int"), al_sym("a#"), al_unquote(bname)),
          sexp(al_sym("xae-expect-int"), al_sym("b#"), al_unquote(bname))
        )
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_88 = []() -> int {
  (void)(xae_def_b_num_cmp(xae_b_lt, "<", _lt_, f64_lt_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_89 = []() -> int {
  (void)(xae_def_b_num_cmp(xae_b_gt, ">", _gt_, f64_gt_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_90 = []() -> int {
  (void)(xae_def_b(xae_b_le, "<=", _lt_x_eq_, int_, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_91 = []() -> int {
  (void)(xae_def_b(xae_b_ge, ">=", _gt_x_eq_, int_, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_92 = []() -> int {
  (void)(xae_def_b_num_cmp(xae_b_num_eq, "=", _eq_, f64_eq_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_93 = []() -> int {
  (void)(xae_def_b(xae_b_string_length, "string-length", len, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_94 = []() -> int {
  (void)(xae_def_b_ref(xae_b_string_ref, "string-ref", str, idx, len, string_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_95 = []() -> int {
  (void)(xae_def_b(xae_b_substring, "substring", sub, str, idx, idx));
  return 0;
}();

/// Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat.
[[nodiscard]] AlVal xae_b_string_append(auto args, [[maybe_unused]] auto genv) {
  if (al_truthy(xae_len_gt_p(args, int64_t{1030}))) {
    (void)(xae_check_str_list_long(args));
  } else {
    (void)(xae_check_str_list(args, "string-append"));
  }
  return al_bytes_concat(args);
}

[[maybe_unused]] static const int xar_init_97 = []() -> int {
  (void)(xae_def_b(xae_b_sha256, "sha256", sha256, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_98 = []() -> int {
  (void)(xae_def_b(xae_b_hmac_sha256, "hmac-sha256", hmac_sha256, str, str));
  return 0;
}();

/// Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks.
[[nodiscard]] AlVal xae_b_bytes_sha256_slice(auto args, [[maybe_unused]] auto genv) {
  if (!(al_len(args) == int64_t{4})) {
    (void)(xae_raise("bytes-sha256-slice expects 4 arguments"));
  }
  const auto hdr = al_nth(int64_t{0}, args);
  const auto data = al_nth(int64_t{1}, args);
  const auto off = al_nth(int64_t{2}, args);
  const auto slen = al_nth(int64_t{3}, args);
  if (!(al_is_str(hdr) && al_is_str(data))) {
    (void)(xae_raise("Runtime type error: bytes-sha256-slice expects str"));
  }
  if (!(al_truthy(fixnump(off)) && al_truthy(fixnump(slen)))) {
    (void)(xae_raise("Runtime type error: bytes-sha256-slice expects i64"));
  }
  return bytes_sha256_slice(hdr, data, off, slen);
}

[[maybe_unused]] static const int xar_init_100 = []() -> int {
  (void)(xae_def_b(xae_b_string_downcase, "string-downcase", string_downcase, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_101 = []() -> int {
  (void)(xae_def_b(xae_b_char_code, "char-code", char_code, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_102 = []() -> int {
  (void)(xae_def_b(xae_b_string_to_symbol, "string-to-symbol", sym, str));
  return 0;
}();

/// Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error.
[[nodiscard]] AlVal xae_b_symbol_to_string(auto args, [[maybe_unused]] auto genv) {
  const auto x = xae_arity1(args, "symbol-to-string");
  if (al_is_null(x)) {
    return "nil";
  } else if (al_is_sym(x)) {
    return al_str(x);
  } else {
    return xae_raise("Runtime type error");
  }
}

[[maybe_unused]] static const int xar_init_104 = []() -> int {
  (void)(xae_def_b(xae_b_string_to_number, "string-to-number", int_, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_105 = []() -> int {
  (void)(xae_def_b(xae_b_number_to_string, "number-to-string", str, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_106 = []() -> int {
  (void)(xae_def_b_ref(xae_b_char_code_at, "char-code-at", str, idx, len, at));
  return 0;
}();

/// Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping.
[[nodiscard]] AlVal xae_b_string_eq_at(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "string-eq-at"));
  const auto s = xae_expect_str(al_head(args), "string-eq-at");
  const auto pat = xae_expect_str(al_nth(int64_t{2}, args), "string-eq-at");
  const auto off = xae_expect_int(al_head(al_tail(args)), "string-eq-at");
  if ((off < int64_t{0}) || (!al_truthy(xae_fix61p(off)))) {
    return nullptr;
  } else {
    return al_string_eq_at(s, off, pat);
  }
}

/// Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0.
[[nodiscard]] AlVal xae_b_string_find(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "string-find"));
  const auto s = xae_expect_str(al_head(args), "string-find");
  const auto pat = xae_expect_str(al_head(al_tail(args)), "string-find");
  const auto st = xae_expect_idx(al_nth(int64_t{2}, args), "string-find");
  const auto rst = al_if((st < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return st; });
  return al_string_find(s, pat, rst);
}

/// Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors.
[[nodiscard]] AlVal xae_check_join_list(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_str(al_head(xs))) {
      return xae_check_join_list(al_tail(xs));
    } else {
      return xae_raise("Expected string");
    }
  } else {
    return xae_raise("Expected pair");
  }
}

/// Builtin handler for string-join checking separator and string-list types before delegating natively.
[[nodiscard]] AlVal xae_b_string_join(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "string-join"));
  const auto xs = al_head(args);
  const auto sep = al_head(al_tail(args));
  if (!al_is_str(sep)) {
    return xae_raise("Expected string");
  } else {
    (void)(xae_check_join_list(xs));
    return al_string_join(xs, sep);
  }
}

[[maybe_unused]] static const int xar_init_111 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_new, "strbuf-new", strbuf_new, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_112 = []() -> int {
  (void)(xae_def_b(xae_b_strbufp, "strbufp", strbufp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_113 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_len, "strbuf-len", strbuf_len, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_114 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_push_byte, "strbuf-push-byte!", strbuf_push_byte_bang, any, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_115 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_push_str, "strbuf-push-str!", strbuf_push_str_bang, any, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_116 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_push_i64, "strbuf-push-i64!", strbuf_push_i64_bang, any, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_117 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_to_str, "strbuf-to-str", strbuf_to_str, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_118 = []() -> int {
  (void)(xae_def_b(xae_b_strbuf_clear, "strbuf-clear!", strbuf_clear_bang, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_119 = []() -> int {
  (void)(xae_def_b(
    xae_b_strbuf_push_backref,
    "strbuf-push-backref!",
    strbuf_push_backref_bang,
    any,
    any,
    any
  ));
  return 0;
}();

/// Delegate span validation and copy-on-write to the native shared append.
// local
[[nodiscard]] Strbuf xae_b_strbuf_push_slice(std::vector<AlVal> args, [[maybe_unused]] AlVal genv) {
  (void)(xae_arity4(args, "strbuf-push-slice!"));
  return strbuf_push_slice_bang(
    al_head(args),
    al_head(al_tail(args)),
    al_nth(int64_t{2}, args),
    al_nth(int64_t{3}, args)
  );
}

/// Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_funcall(auto args, auto genv) {
  if (al_is_null(args)) {
    return xae_raise_arity_min("funcall", int64_t{1}, int64_t{0});
  } else {
    return xae_apply_tail(al_head(args), al_tail(args), genv);
  }
}

/// Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_apply(auto args, auto genv) {
  if (al_is_null(args) || al_is_null(al_tail(args))) {
    return xae_raise_arity_min("apply", int64_t{2}, xae_proper_list_len_loop(args, int64_t{0}));
  } else {
    return xae_apply_tail(
      al_head(args),
      xae_flatten_apply_args(al_head(args), al_tail(args), nullptr, int64_t{0}),
      genv
    );
  }
}

/// Builtin handler for read-file verifying file existence via sys-stat before reading bytes.
// effects: !fs-ro
[[nodiscard]] AlVal xae_b_read_file(auto args, [[maybe_unused]] auto genv) {
  const auto p = xae_expect_str(xae_arity1(args, "read-file"), "read-file");
  if (al_is_null(al_sys_stat(p))) {
    return xae_raise(al_cat("read-file failed: ", p));
  } else {
    return al_read_file(p);
  }
}

[[maybe_unused]] static const int xar_init_124 = []() -> int {
  (void)(xae_def_b_cap(xae_b_write_file, "write-file", _bangfs, write_file, str, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_125 = []() -> int {
  (void)(xae_def_b_cap(xae_b_write_stdout, "write-stdout", _bangio, write_stdout, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_126 = []() -> int {
  (void)(xae_def_b_cap(xae_b_append_file, "append-file", _bangfs, append_file, str, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_127 = []() -> int {
  (void)(xae_def_b_cap(xae_b_read_line, "read-line", _bangio, read_line));
  return 0;
}();

[[maybe_unused]] static const int xar_init_128 = []() -> int {
  (void)(xae_def_b_cap(xae_b_cli_args, "cli-args", _bangio, cli_args));
  return 0;
}();

[[maybe_unused]] static const int xar_init_129 = []() -> int {
  (void)(xae_def_b(xae_b_format_sexp, "format-sexp", xae_format_sexp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_130 = []() -> int {
  (void)(xae_def_b(xae_b_format_program, "format-program", xae_format_program, any));
  return 0;
}();

/// Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity.
[[nodiscard]] AlVal xae_b_parse_lisp(auto args, [[maybe_unused]] auto genv) {
  const auto src = xae_expect_str(xae_arity1(args, "parse-lisp"), "parse-lisp");
  const auto res = al_catch_return([&]() -> AlVal {
    return al_cons(xae_ok_sentinel, xae_parse_lisp(src));
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return al_tail(res);
  } else {
    return xae_raise_nonl(xae_err_text(al_tail(res)));
  }
}

/// Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try.
[[nodiscard]] AlVal xae_b_try_parse_lisp(auto args, [[maybe_unused]] auto genv) {
  const auto src = xae_expect_str(xae_arity1(args, "try-parse-lisp"), "try-parse-lisp");
  const auto res = al_catch_return([&]() -> AlVal {
    return al_cons(xae_ok_sentinel, xae_parse_lisp(src));
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return std::vector<AlVal>{al_sym("ok"), al_tail(res)};
  } else {
    return std::vector<AlVal>{al_sym("err"), xae_err_text(al_tail(res))};
  }
}

/// Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it).
[[nodiscard]] AlVal xae_b_xa_std_parse_lisp_try(auto args, auto genv) {
  return xae_b_try_parse_lisp(args, genv);
}

/// Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value.
[[nodiscard]] AlVal xae_fmt_print_items(auto args, auto acc, auto last) {
  if (al_is_null(args)) {
    return al_cons(al_string_join(al_reverse(acc), " "), last);
  } else {
    const auto x = al_head(args);
    const auto s = al_if(al_is_str(x), [&]() { return x; }, [&]() { return xae_format_sexp(x); });
    return xae_fmt_print_items(al_tail(args), al_cons(s, acc), x);
  }
}

/// Builtin handler for print writing space-separated formatted args to stdout and returning the last value.
// effects: !io
[[nodiscard]] AlVal xae_b_print(auto args, [[maybe_unused]] auto genv) {
  const auto res = xae_fmt_print_items(args, nullptr, nullptr);
  (void)(al_print(al_head(res)));
  return al_tail(res);
}

/// Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value.
// effects: !io
[[nodiscard]] AlVal xae_b_print_err(auto args, [[maybe_unused]] auto genv) {
  const auto res = xae_fmt_print_items(args, nullptr, nullptr);
  (void)(al_print_err(al_head(res)));
  return al_tail(res);
}

/// Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
/// argument joined by spaces (strings verbatim), or "error" when called with no arguments.
[[nodiscard]] AlVal xae_b_error(auto args, [[maybe_unused]] auto genv) {
  if (al_is_null(args)) {
    return xae_raise_nonl("error");
  } else {
    const auto res = xae_fmt_print_items(args, nullptr, nullptr);
    return xae_raise_nonl(al_head(res));
  }
}

/// Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments.
[[nodiscard]] AlVal xae_b_vec(auto args, [[maybe_unused]] auto genv) {
  return al_vec_from_list(args);
}

/// Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper.
[[nodiscard]] int64_t xae_vec_len_val(std::vector<AlVal> v) {
  return al_len(xae_vec_unwrap(v));
}

/// Reads slot idx from a plain boxed vec or genuine raw-struct wrapper.
[[nodiscard]] AlVal xae_vec_ref_val(std::vector<AlVal> v, int64_t idx) {
  return al_at(xae_vec_unwrap(v), idx);
}

[[maybe_unused]] static const int xar_init_141 = []() -> int {
  (void)(xae_def_b_ref(xae_b_vec_ref, "vec-ref", vec, cidx, xae_vec_len_val, xae_vec_ref_val));
  return 0;
}();

/// Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise.
[[nodiscard]] AlVal xae_b_vec_set(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "vec-set"));
  const auto v = xae_expect_vec(al_head(args), "vec-set");
  const auto idx = xae_expect_cidx(al_head(al_tail(args)), "vec-set");
  const auto val = al_nth(int64_t{2}, args);
  const auto is_raw = xae_raw_struct_p(v);
  const auto iv = al_if(al_truthy(is_raw), [&]() { return xae_raw_struct_inner(v); }, [&]() { return v; });
  const auto ridx = xae_checked_relative_index(idx, al_len(iv), nullptr);
  const auto nv = al_put(iv, ridx, val);
  if (al_truthy(is_raw)) {
    const auto rk = xae_raw_struct_rkind(v);
    if ((ridx > int64_t{0}) &&
      ((al_eq(rk, al_sym("raw-i64")) && al_truthy(xae_fix64p(val))) ||
        (al_eq(rk, al_sym("raw-f64")) && al_is_f64(val)))) {
      return xae_make_raw_struct(rk, nv);
    } else {
      return nv;
    }
  } else {
    return nv;
  }
}

[[maybe_unused]] static const int xar_init_143 = []() -> int {
  (void)(xae_def_b(xae_b_vec_len, "vec-len", xae_vec_len_val, vec));
  return 0;
}();

[[maybe_unused]] static const int xar_init_144 = []() -> int {
  (void)(xae_def_b(xae_b_vecp, "vecp", xae_vecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_145 = []() -> int {
  (void)(xae_def_b(xae_b_make_map, "make-map", map));
  return 0;
}();

/// Shares the certified HAMT lookup between direct and first-class calls.
/// Uncertified programs can receive opaque raw keys even without a local raw type declaration.
// local
[[nodiscard]] AlVal xae_map_get_mode(auto m, auto k, std::vector<AlVal> genv) {
  const auto checked = xae_expect_map(m, "map-get");
  const auto plain = xae_genv_plain_maps_p(genv);
  if (al_truthy(plain) && (!al_truthy(xae_nan_map_p(checked)))) {
    return al_map_get_or(checked, k, nullptr);
  } else {
    return xae_map_get_eq(checked, k, nullptr, al_truthy(plain));
  }
}

/// Validates map-get arity before routing to the shared mode-aware key lookup.
[[nodiscard]] AlVal xae_b_map_get(auto args, auto genv) {
  (void)(xae_arity2(args, "map-get"));
  return xae_map_get_mode(
    al_head(args),
    al_head(al_tail(args)),
    al_narrow<std::vector<AlVal>>(genv)
  );
}

/// Preserves special key representation while allowing certified plain maps to use native HAMT updates.
// local
[[nodiscard]] AlVal xae_b_map_put(auto args, std::vector<AlVal> genv) {
  (void)(xae_arity3(args, "map-put"));
  return xae_map_put_eq(
    xae_expect_map(al_head(args), "map-put"),
    al_head(al_tail(args)),
    al_nth(int64_t{2}, args),
    al_truthy(xae_genv_plain_maps_p(genv))
  );
}

/// Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable.
// local
[[nodiscard]] AlVal xae_b_map_del(auto args, std::vector<AlVal> genv) {
  (void)(xae_arity2(args, "map-del"));
  return xae_map_del_eq(
    xae_expect_map(al_head(args), "map-del"),
    al_head(al_tail(args)),
    al_truthy(xae_genv_plain_maps_p(genv))
  );
}

/// Distinguishes a stored nil from a missing key in either map representation.
// local
[[nodiscard]] bool xae_b_map_has(auto args, std::vector<AlVal> genv) {
  (void)(xae_arity2(args, "map-has"));
  return xae_map_has_eq(
    xae_expect_map(al_head(args), "map-has"),
    al_head(al_tail(args)),
    al_truthy(xae_genv_plain_maps_p(genv))
  );
}

[[maybe_unused]] static const int xar_init_151 = []() -> int {
  (void)(xae_def_b(xae_b_map_len, "map-len", xae_map_len_val, map));
  return 0;
}();

/// Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table).
[[nodiscard]] bool xae_val_has_raw_loop(std::vector<AlVal> stk, AlMap seen) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xae_raw_struct_p(item))) {
      return true;
    } else if (al_is_pair(item) || al_is_vec(item) || al_is_map(item)) {
      if (al_truthy(xae_eqt_has(seen, item))) {
        return xae_val_has_raw_loop(rem, seen);
      } else {
        const auto ns = xae_eqt_add(seen, item);
        if (al_truthy(xae_nan_map_p(item))) {
          const auto base = xae_nan_map_base(item);
          const auto s1 = xae_push_entries_work(xae_nan_map_entries(item), rem);
          const auto s2 = xae_push_map_work(base, al_map_keys(base), s1);
          return xae_val_has_raw_loop(s2, ns);
        } else if (al_is_pair(item)) {
          return xae_val_has_raw_loop(al_cons(al_head(item), al_cons(al_tail(item), rem)), ns);
        } else if (al_is_vec(item)) {
          return xae_val_has_raw_loop(
            xae_push_vec_work(item, al_fx_sub(al_len(item), int64_t{1}), rem),
            ns
          );
        } else {
          return xae_val_has_raw_loop(xae_push_map_work(item, al_map_keys(item), rem), ns);
        }
      }
    } else {
      return xae_val_has_raw_loop(rem, seen);
    }
  }
}

/// Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_raw_vec(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> acc, AlMap memo) {
  if (i >= n) {
    return std::make_tuple(al_vec_from_list(al_reverse(acc)), memo);
  } else {
    const auto [ue, m1] = xae_unwrap_raw_go(al_at(v, i), memo);
    return xae_unwrap_raw_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(ue, acc), m1);
  }
}

/// Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_raw_map(AlMap m, std::vector<AlVal> ks, AlMap acc, AlMap memo) {
  if (al_list_empty(ks)) {
    return std::make_tuple(acc, memo);
  } else {
    const auto k = al_head(ks);
    const auto [uk, m1] = xae_unwrap_raw_go(k, memo);
    const auto [uv, m2] = xae_unwrap_raw_go(al_get(m, k), m1);
    return xae_unwrap_raw_map(m, al_tail(ks), al_put(acc, uk, uv), m2);
  }
}

/// Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_raw_entries(std::vector<AlVal> entries, AlMap acc, AlMap memo) {
  if (al_list_empty(entries)) {
    return std::make_tuple(acc, memo);
  } else {
    const auto e = al_head(entries);
    const auto [uk, m1] = xae_unwrap_raw_go(al_head(e), memo);
    const auto [uv, m2] = xae_unwrap_raw_go(al_tail(e), m1);
    return xae_unwrap_raw_entries(al_tail(entries), al_put(acc, uk, uv), m2);
  }
}

/// Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
/// memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_unwrap_raw_go(auto v, AlMap memo) {
  if (!(al_is_pair(v) || al_is_vec(v) || al_is_map(v))) {
    return std::make_tuple(v, memo);
  } else {
    const auto hit = xae_eqt_get(memo, v);
    if (!al_is_null(hit)) {
      return std::make_tuple(al_tail(hit), memo);
    } else {
      const auto [res, m1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(xae_raw_struct_p(v))) {
          return xae_unwrap_raw_go(xae_raw_struct_inner(v), memo);
        } else if (al_truthy(xae_nan_map_p(v))) {
          const auto base = xae_nan_map_base(v);
          const auto [ub, m0] = xae_unwrap_raw_map(base, al_map_keys(base), {}, memo);
          return xae_unwrap_raw_entries(xae_nan_map_entries(v), ub, m0);
        } else if (al_is_pair(v)) {
          const auto [ua, m0] = xae_unwrap_raw_go(al_head(v), memo);
          const auto [ud, ma] = xae_unwrap_raw_go(al_tail(v), m0);
          return std::make_tuple(al_if((al_eq(ua, al_head(v)) && al_eq(ud, al_tail(v))), [&]() { return v; }, [&]() { return al_cons(ua, ud); }), ma);
        } else if (al_is_vec(v)) {
          return xae_unwrap_raw_vec(al_narrow<std::vector<AlVal>>(v), int64_t{0}, al_len(v), {}, memo);
        } else {
          return xae_unwrap_raw_map(al_narrow<AlMap>(v), al_map_keys(v), {}, memo);
        }
      }();
      return std::make_tuple(res, xae_eqt_put(m1, v, res));
    }
  }
}

/// Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only.
[[nodiscard]] AlVal xae_unwrap_raw_deep(auto v) {
  const auto [res, _m] = xae_unwrap_raw_go(v, xae_eqt_new());
  return res;
}

/// Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity.
[[nodiscard]] std::vector<AlVal> xae_deco_keys_loop(std::vector<AlVal> ks, std::vector<AlVal> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xae_deco_keys_loop(
      al_tail(ks),
      al_cons(al_cons(xa_std_deco(xae_unwrap_raw_deep(k)), k), acc)
    );
  }
}

/// Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations.
[[nodiscard]] std::vector<AlVal> xae_raw_ms_merge(std::vector<AlVal> a, std::vector<AlVal> b, std::vector<AlVal> acc) {
  if (al_list_empty(a)) {
    return al_append(al_reverse(acc), b);
  } else if (al_list_empty(b)) {
    return al_append(al_reverse(acc), a);
  } else if (xa_std_dcmp(al_head(al_head(a)), al_head(al_head(b))) <= int64_t{0}) {
    return xae_raw_ms_merge(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xae_raw_ms_merge(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Performs one bottom-up merge pass over decorated-key runs.
[[nodiscard]] std::vector<AlVal> xae_raw_ms_pass(std::vector<AlVal> runs, std::vector<AlVal> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xae_raw_ms_pass(
      al_tail(al_tail(runs)),
      al_cons(xae_raw_ms_merge(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Iterates bottom-up merge passes until one sorted run remains, returning the original keys.
[[nodiscard]] std::vector<AlVal> xae_raw_ms_loop(std::vector<AlVal> runs) {
  if (al_list_empty(al_tail(runs))) {
    return xae_raw_undeco(al_head(runs), {});
  } else {
    return xae_raw_ms_loop(xae_raw_ms_pass(runs, {}));
  }
}

/// Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order.
[[nodiscard]] std::vector<AlVal> xae_raw_undeco(std::vector<AlVal> xs, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xae_raw_undeco(al_tail(xs), al_cons(al_tail(al_head(xs)), acc));
  }
}

/// Wraps each decorated entry as a singleton run for bottom-up merge sort.
[[nodiscard]] std::vector<AlVal> xae_raw_singles(std::vector<AlVal> xs, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xae_raw_singles(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Prepends entry keys from a nan-map entry list onto an existing key list.
[[nodiscard]] std::vector<AlVal> xae_prepend_entry_keys(std::vector<AlVal> entries, std::vector<AlVal> acc) {
  if (al_list_empty(entries)) {
    return acc;
  } else {
    return xae_prepend_entry_keys(al_tail(entries), al_cons(al_head(al_head(entries)), acc));
  }
}

/// Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form.
[[nodiscard]] std::vector<AlVal> xae_map_keys(auto m, bool plain) {
  if (al_truthy(xae_nan_map_p(m))) {
    const auto ks = xae_prepend_entry_keys(xae_nan_map_entries(m), al_map_keys(xae_nan_map_base(m)));
    if (al_list_empty(ks) || al_list_empty(al_tail(ks))) {
      return ks;
    } else {
      return xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, {}), {}));
    }
  } else {
    const auto ks = al_map_keys(m);
    if (plain ||
      al_list_empty(ks) ||
      al_list_empty(al_tail(ks)) ||
      (!(xae_val_has_raw_loop(ks, xae_eqt_new())))) {
      return ks;
    } else {
      return xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, {}), {}));
    }
  }
}

/// Returns native canonical keys directly if no raw wrapper can change their order.
// local
[[nodiscard]] std::vector<AlVal> xae_b_map_keys(auto args, std::vector<AlVal> genv) {
  return xae_map_keys(
    xae_expect_map(xae_arity1(args, "map-keys"), "map-keys"),
    al_truthy(xae_genv_plain_maps_p(genv))
  );
}

[[maybe_unused]] static const int xar_init_167 = []() -> int {
  (void)(xae_def_b(xae_b_mapp, "mapp", xae_mapp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_168 = []() -> int {
  (void)(xae_def_b(xae_b_bytes_byte, "bytes-byte", bytes_byte, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_169 = []() -> int {
  (void)(xae_def_b(xae_b_bytes_u32, "bytes-u32", bytes_u32, int_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_170 = []() -> int {
  (void)(xae_def_b(xae_b_bytes_u64, "bytes-u64", bytes_u64, int_));
  return 0;
}();

/// Builtin handler for bytes-concat validating a proper list of byte strings before concatenating.
[[nodiscard]] AlVal xae_b_bytes_concat(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "bytes-concat");
  (void)(xae_check_join_list(xs));
  return al_bytes_concat(xs);
}

/// Check byte offsets before inspecting the patch value, matching native type and bounds errors.
[[nodiscard]] AlVal xae_b_bytes_patch_u32(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "bytes-patch-u32"));
  const auto s = xae_expect_str(al_head(args), "bytes-patch-u32");
  const auto off = al_head(al_tail(args));
  if ((!(al_is_int(off) && al_truthy(xae_fix61p(off)))) ||
    (off < int64_t{0}) ||
    ((off + int64_t{4}) > al_len(s))) {
    return xae_raise("Index out of bounds");
  } else {
    return bytes_patch_u32(
      s,
      off,
      al_mod(xae_expect_int(al_nth(int64_t{2}, args), "bytes-patch-u32"), int64_t{4294967296LL})
    );
  }
}

[[maybe_unused]] static const int xar_init_173 = []() -> int {
  (void)(xae_def_b_cap(
    xae_b_bytes_write_file,
    "bytes-write-file",
    _bangfs,
    bytes_write_file,
    str,
    str,
    idx
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_174 = []() -> int {
  (void)(xae_def_b_bytes_at(xae_b_bytes_u32_at, "bytes-u32-at", int64_t{4}, bytes_u32_at));
  return 0;
}();

[[maybe_unused]] static const int xar_init_175 = []() -> int {
  (void)(xae_def_b_bytes_at(xae_b_bytes_u64_at, "bytes-u64-at", int64_t{8}, bytes_u64_at));
  return 0;
}();

[[maybe_unused]] static const int xar_init_176 = []() -> int {
  (void)(xae_def_b(xae_b_fx_add, "fx+", fx_plus_, idx, idx));
  return 0;
}();

/// Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction.
[[nodiscard]] AlVal xae_b_fx_sub(auto args, [[maybe_unused]] auto genv) {
  if (al_is_pair(args) && al_is_null(al_tail(args))) {
    return al_fx_neg(xae_expect_idx(al_head(args), "fx-"));
  } else if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    return al_fx_sub(xae_expect_idx(al_head(args), "fx-"), xae_expect_idx(al_head(al_tail(args)), "fx-"));
  } else {
    return xae_raise("Arity mismatch");
  }
}

[[maybe_unused]] static const int xar_init_178 = []() -> int {
  (void)(xae_def_b(xae_b_fx_mul, "fx*", fx_star_, idx, idx));
  return 0;
}();

/// Defines a fixnum division operation that validates both types before testing for zero.
// macro
[[nodiscard]] AlVal xae_def_b_fx_divisor(auto fname, auto bname, auto op) {
  return al_quasiquote(sexp(
    al_sym("def"),
    al_unquote(fname),
    sexp(al_sym("args#"), al_sym("genv#")),
    sexp(al_sym("xae-arity2"), al_sym("args#"), al_unquote(bname)),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("a#"),
          sexp(al_sym("xae-expect-idx"), sexp(al_sym("car"), al_sym("args#")), al_unquote(bname))
        ),
        sexp(
          al_sym("b#"),
          sexp(al_sym("xae-expect-idx"), sexp(al_sym("cadr"), al_sym("args#")), al_unquote(bname))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("fx="), al_sym("b#"), int64_t{0}),
        sexp(al_sym("xae-raise"), "Division by zero"),
        sexp(al_unquote(op), al_sym("a#"), al_sym("b#"))
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_180 = []() -> int {
  (void)(xae_def_b_fx_divisor(xae_b_fx_div, "fx/", fx_div_));
  return 0;
}();

[[maybe_unused]] static const int xar_init_181 = []() -> int {
  (void)(xae_def_b_fx_divisor(xae_b_fx_mod, "fxmod", fxmod));
  return 0;
}();

[[maybe_unused]] static const int xar_init_182 = []() -> int {
  (void)(xae_def_b(xae_b_fx_lt, "fx<", fx_lt_, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_183 = []() -> int {
  (void)(xae_def_b(xae_b_fx_gt, "fx>", fx_gt_, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_184 = []() -> int {
  (void)(xae_def_b(xae_b_fx_le, "fx<=", fx_lt_x_eq_, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_185 = []() -> int {
  (void)(xae_def_b(xae_b_fx_ge, "fx>=", fx_gt_x_eq_, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_186 = []() -> int {
  (void)(xae_def_b(xae_b_fx_eq, "fx=", fx_eq_, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_187 = []() -> int {
  (void)(xae_def_b(xae_b_fxand, "fxand", fxand, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_188 = []() -> int {
  (void)(xae_def_b(xae_b_fxor, "fxor", fxor, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_189 = []() -> int {
  (void)(xae_def_b(xae_b_fxxor, "fxxor", fxxor, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_190 = []() -> int {
  (void)(xae_def_b(xae_b_fxshl, "fxshl", fxshl, idx, idx));
  return 0;
}();

[[maybe_unused]] static const int xar_init_191 = []() -> int {
  (void)(xae_def_b(xae_b_fxshr, "fxshr", fxshr, idx, idx));
  return 0;
}();

/// Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply).
[[nodiscard]] AlVal xae_check_spawn_args(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(xs)) {
    return xae_check_spawn_args(al_tail(xs));
  } else {
    return xae_raise(al_cat("spawn: expected proper list, got ", xae_type_name(xs)));
  }
}

/// Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_spawn(auto args, auto genv) {
  (void)(xae_arity2(args, "spawn"));
  const auto fn = al_head(args);
  const auto a_list = al_head(al_tail(args));
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else {
    (void)(xae_check_spawn_args(a_list));
    (void)(xae_check_pure(a_list, "spawn"));
    const auto fn_snap = xae_snap_fn(fn);
    const auto genv_snap = xae_snap_genv(genv);
    return al_spawn(xae_actor_entry, al_list(fn_snap, xae_wire_pack(a_list), genv_snap, al_self()));
  }
}

[[maybe_unused]] static const int xar_init_194 = []() -> int {
  (void)(xae_def_b_cap(xae_b_self, "self", _bangactors, self));
  return 0;
}();

[[maybe_unused]] static const int xar_init_195 = []() -> int {
  (void)(xae_def_b(xae_b_pidp, "pidp", pidp, any));
  return 0;
}();

/// Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid.
// effects: !net
[[nodiscard]] AlVal xae_b_make_pid(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "make-pid"));
  const auto nid = al_head(args);
  const auto lid = al_head(al_tail(args));
  if ((!al_is_int(nid)) ||
    (!al_is_int(lid)) ||
    (nid < int64_t{0}) ||
    (lid < int64_t{0}) ||
    (nid > int64_t{4294967295LL}) ||
    (lid > int64_t{4294967295LL})) {
    return xae_raise("make-pid expects node and local ids in 0..4294967295");
  } else {
    return al_make_pid(nid, lid);
  }
}

/// Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
/// the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
// effects: !actors
[[nodiscard]] AlVal xae_b_send(auto args, auto genv) {
  (void)(xae_arity2(args, "send"));
  const auto pid = xae_expect_pid(al_head(args), "send");
  const auto msg = al_head(al_tail(args));
  (void)(xae_check_pure(msg, "send"));
  if (!al_truthy(xae_genv_is_child(genv))) {
    const auto tnid = xae_pid_node_id(pid);
    const auto lnid = xae_pid_node_id(al_self());
    if ((!(tnid == lnid)) && (!(tnid == int64_t{0})) && (!(al_has(xae_genv_peers(genv), tnid)))) {
      (void)(xae_raise(al_cat("send: remote node ", al_str(tnid), " is not connected")));
    }
  }
  return al_send(pid, xae_wire_pack(msg));
}

/// Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox.
// effects: !actors
[[nodiscard]] AlVal xae_b_recv(auto args, auto genv) {
  (void)(xae_arity0(args, "recv"));
  return xae_recv_loop(genv);
}

/// Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting.
// effects: !actors
[[nodiscard]] AlVal xae_b_recv_timeout(auto args, auto genv) {
  const auto ms = xae_expect_int(xae_arity1(args, "recv-timeout"), "recv-timeout");
  if (al_truthy(xae_fix61p(ms))) {
    return xae_recv_timeout_loop(ms, genv);
  } else {
    return xae_raise("Expected integer");
  }
}

[[maybe_unused]] static const int xar_init_200 = []() -> int {
  (void)(xae_def_b_cap(xae_b_monitor, "monitor", _bangactors, monitor, pid));
  return 0;
}();

/// Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
/// authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
/// and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
/// (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
// effects: !net
[[nodiscard]] std::tuple<AlVal, AlVal> xae_b_node_listen(auto args, auto genv) {
  (void)(xae_arity2(args, "node-listen"));
  const auto nid = xae_expect_int(al_head(args), "node-listen");
  const auto port = xae_expect_int(al_head(al_tail(args)), "node-listen");
  if ((nid < int64_t{0}) || (port < int64_t{0}) || (port > int64_t{65535})) {
    return xae_raise("node-listen expects valid node-id and port 0..65535");
  } else {
    const auto r = al_node_listen(nid, port);
    return std::make_tuple(r, xae_genv_with_node(genv, nid));
  }
}

/// Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv.
// effects: !net
[[nodiscard]] std::tuple<AlVal, AlVal> xae_b_node_connect(auto args, auto genv) {
  (void)(xae_arity3(args, "node-connect"));
  const auto peer = xae_expect_int(al_head(args), "node-connect");
  const auto host = xae_expect_str(al_head(al_tail(args)), "node-connect");
  const auto port = xae_expect_int(al_nth(int64_t{2}, args), "node-connect");
  if ((peer < int64_t{0}) || (port <= int64_t{0}) || (port > int64_t{65535})) {
    return xae_raise("node-connect expects valid peer-node-id and port 1..65535");
  } else {
    const auto r = al_node_connect(peer, host, port);
    return std::make_tuple(r, xae_genv_with_peers(genv, al_put(xae_genv_peers(genv), peer, true)));
  }
}

/// Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _).
[[nodiscard]] AlVal xae_mod_alpha_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -).
[[nodiscard]] AlVal xae_mod_rest_p(auto c) {
  return al_or(
    xae_mod_alpha_p(c),
    [&]() -> AlVal {
      return (((c >= int64_t{48}) && (c <= int64_t{57})) || (c == int64_t{45}));
    }
  );
}

/// Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p.
[[nodiscard]] AlVal xae_mod_valid_seg_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xae_mod_rest_p(al_at(s, i)))) {
    return xae_mod_valid_seg_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore.
[[nodiscard]] AlVal xae_mod_valid_seg_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return al_and(
                xae_mod_alpha_p(al_at_c<0>(s)),
                [&]() -> AlVal {
                  return xae_mod_valid_seg_loop(s, int64_t{1}, al_len(s));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_).
[[nodiscard]] AlVal xae_mod_valid_name_loop(auto s, auto i, auto n, auto dotstart, auto seg_cnt) {
  if (i >= n) {
    return ((i > dotstart) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      if ((i == dotstart) || (seg_cnt >= int64_t{8})) {
        return nullptr;
      } else {
        return xae_mod_valid_name_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_fx_add(seg_cnt, int64_t{1})
        );
      }
    } else if (i == dotstart) {
      if (al_truthy(xae_mod_alpha_p(c))) {
        return xae_mod_valid_name_loop(s, al_fx_add(i, int64_t{1}), n, dotstart, seg_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xae_mod_rest_p(c))) {
      return xae_mod_valid_name_loop(s, al_fx_add(i, int64_t{1}), n, dotstart, seg_cnt);
    } else {
      return nullptr;
    }
  }
}

/// Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity.
[[nodiscard]] AlVal xae_mod_valid_name_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return xae_mod_valid_name_loop(s, int64_t{0}, al_len(s), int64_t{0}, int64_t{1});
            }
          );
        }
      );
    }
  );
}

/// Finds the byte index of the rightmost '/' in a string, or -1 if unqualified.
[[nodiscard]] int64_t xae_mod_last_slash(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xae_mod_last_slash(
      s,
      al_fx_add(i, int64_t{1}),
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
/// inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
/// every generated helper name derived from it, keeps the base name `cmp`.
[[nodiscard]] std::string xae_base_name(std::string nm) {
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nm;
  } else {
    return al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
  }
}

/// Module a qualified lowercase name belongs to, or nil for an unqualified one.
[[nodiscard]] AlVal xae_name_mod(std::string nm) {
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl <= int64_t{0}) {
    return nullptr;
  } else {
    return al_sub(nm, int64_t{0}, sl);
  }
}

/// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
/// gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
[[nodiscard]] bool xae_qual_name_ok_p(std::string nm) {
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (al_len(nm) == int64_t{0}) {
    return false;
  } else if (sl < int64_t{0}) {
    return true;
  } else if ((sl == int64_t{0}) || (sl == al_fx_sub(al_len(nm), int64_t{1}))) {
    return false;
  } else if (al_string_find(al_sub(nm, int64_t{0}, sl), "/", int64_t{0}) >= int64_t{0}) {
    return false;
  } else {
    return al_truthy(xae_mod_valid_name_p(al_sub(nm, int64_t{0}, sl)));
  }
}

/// Fast-path check testing whether a top-level form list contains any module or import declarations.
[[nodiscard]] bool xae_mod_has_forms_p(std::vector<AlVal> forms) {
  if (al_list_empty(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") || al_equal(hn, "import")) {
        return true;
      } else {
        return xae_mod_has_forms_p(al_tail(forms));
      }
    } else {
      return xae_mod_has_forms_p(al_tail(forms));
    }
  }
}

/// Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text.
[[nodiscard]] std::string xae_mod_check_no_slash_sym(auto sym, std::string what) {
  if (!al_is_sym(sym)) {
    return xae_raise(al_cat("Module error: expected identifier for ", what));
  } else {
    const auto s = al_str(sym);
    if (al_string_find(s, "/", int64_t{0}) >= int64_t{0}) {
      return xae_raise(al_cat("Module error: identifier cannot contain '/': ", s));
    } else {
      return al_string_downcase(s);
    }
  }
}

/// Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
/// an improper tail so the expanded struct's field validator reports it (as the compiler does).
[[nodiscard]] XaeStrSet xae_mod_add_struct_defs(std::string nstr, AlVal fields, XaeStrSet defmap) {
  if (!al_is_pair(fields)) {
    return defmap;
  } else {
    const auto f0 = al_head(fields);
    const auto fsym = al_if(al_is_pair(f0), [&]() { return al_head(f0); }, [&]() { return f0; });
    const auto fnm = al_string_downcase(al_str(fsym));
    const auto d1 = al_put(defmap, al_cat(nstr, "-", fnm), true);
    const auto d2 = al_put(d1, al_cat(nstr, "-with-", fnm), true);
    return xae_mod_add_struct_defs(nstr, al_tail(fields), d2);
  }
}

/// Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
/// so the expanded `data` validator reports it (as the compiler does).
[[nodiscard]] XaeStrSet xae_mod_add_data_var_defs(std::string vname, AlVal fspecs, XaeStrSet defmap) {
  if (!al_is_pair(fspecs)) {
    return defmap;
  } else {
    const auto f0 = al_head(fspecs);
    const auto fsym = al_if(al_is_pair(f0), [&]() { return al_head(f0); }, [&]() { return f0; });
    const auto fnm = al_string_downcase(al_str(fsym));
    return xae_mod_add_data_var_defs(
      vname,
      al_tail(fspecs),
      al_put(defmap, al_cat(vname, "-", fnm), true)
    );
  }
}

/// Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
/// `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
/// matching the compiler).
[[nodiscard]] std::pair<XaeStrSet, std::unordered_map<std::string, AlSym>> xae_mod_add_data_vars(std::string tname, AlVal vars, XaeStrSet defmap, std::unordered_map<std::string, AlSym> adtset) {
  if (!al_is_pair(vars)) {
    return std::pair<XaeStrSet, std::unordered_map<std::string, AlSym>>{defmap, adtset};
  } else {
    const auto v = al_head(vars);
    const auto vsym = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return v;
      } else if (al_is_pair(v)) {
        return al_head(v);
      } else {
        return nullptr;
      }
    }();
    const auto vn = xae_mod_check_no_slash_sym(vsym, al_cat("variant of ", tname));
    const auto fspecs = al_if(al_is_sym(v), [&]() { return nullptr; }, [&]() { return al_tail(v); });
    [[maybe_unused]] const auto _fchk = xae_mod_chk_no_slash_names(fspecs);
    const auto d1 = al_put(al_put(defmap, vn, true), al_cat(vn, "-p"), true);
    const auto d2 = xae_mod_add_data_var_defs(vn, fspecs, d1);
    const auto a1 = al_put(adtset, vn, (al_is_null(fspecs) ? al_sym("nullary") : al_sym("ctor")));
    return xae_mod_add_data_vars(tname, al_tail(vars), d2, a1);
  }
}

/// Collects validated lowercase symbol names from an (export ...) form inside a module body.
[[nodiscard]] XaeStrList xae_mod_add_exports_loop(std::vector<AlVal> syms, std::string mname, XaeStrList exps) {
  if (al_list_empty(syms)) {
    return exps;
  } else {
    const auto nm = xae_mod_check_no_slash_sym(al_head(syms), al_cat("export in module ", mname));
    return xae_mod_add_exports_loop(al_tail(syms), mname, al_cons(nm, exps));
  }
}

/// Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list.
[[nodiscard]] bool xae_mod_field_texpr_p(auto texpr, XaeStrSet tpset, XaeStrIntMap typmap) {
  if (al_truthy(xae_known_type_sym_p(texpr))) {
    return true;
  } else if (al_truthy(xae_sym_bang_p(texpr))) {
    (void)(xae_check_bang_type(texpr));
    return true;
  } else if (al_is_sym(texpr)) {
    const auto low = al_string_downcase(al_str(texpr));
    return ((al_string_find(low, "/", int64_t{0}) >= int64_t{0}) ||
      al_has(tpset, low) ||
      al_has(typmap, low));
  } else if (al_is_pair(texpr) &&
    (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(texpr))) {
    return true;
  } else {
    return false;
  }
}

/// Normalizes parenthesized vs flat struct field lists during module definition scanning.
[[nodiscard]] AlVal xae_mod_raw_struct_fields(auto r2, auto tpset, auto typmap) {
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_null(al_tail(r2)) && (al_is_null(al_head(r2)) || al_is_pair(al_head(r2)))) {
    const auto f0 = al_head(r2);
    if (al_is_null(f0)) {
      return nullptr;
    } else if (al_is_sym(al_head(f0)) &&
      al_is_pair(al_tail(f0)) &&
      al_is_null(al_tail(al_tail(f0))) &&
      (al_truthy(xae_t21a_ntbase_p(al_head(al_tail(f0)))) ||
        xae_mod_field_texpr_p(
          al_head(al_tail(f0)),
          al_narrow<XaeStrSet>(tpset),
          al_narrow<XaeStrIntMap>(typmap)
        ))) {
      return al_list(f0);
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
[[nodiscard]] int64_t xae_mod_sym_list_len(auto xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_eq(al_head(xs), true)))) {
    return xae_mod_sym_list_len(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
[[nodiscard]] AlVal xae_mod_try_type_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
    return al_cons(al_string_downcase(al_str(hdr)), int64_t{0});
  } else if (al_is_pair(hdr) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true)))) {
    const auto n = xae_mod_sym_list_len(al_tail(hdr), int64_t{0});
    if (n >= int64_t{0}) {
      return al_cons(al_string_downcase(al_str(al_head(hdr))), n);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
[[nodiscard]] AlVal xae_mod_prescan_types_safe(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        const auto hi = xae_mod_try_type_hdr(al_head(al_tail(f)));
        if (al_is_null(hi)) {
          return xae_mod_prescan_types_safe(al_tail(body), acc);
        } else {
          return xae_mod_prescan_types_safe(al_tail(body), al_put(acc, al_head(hi), al_tail(hi)));
        }
      } else {
        return xae_mod_prescan_types_safe(al_tail(body), acc);
      }
    } else {
      return xae_mod_prescan_types_safe(al_tail(body), acc);
    }
  }
}

/// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
[[nodiscard]] AlVal xae_mod_prescan_exp_syms(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else if (al_is_pair(syms) && al_is_sym(al_head(syms))) {
    return xae_mod_prescan_exp_syms(
      al_tail(syms),
      al_put(acc, al_string_downcase(al_str(al_head(syms))), true)
    );
  } else if (al_is_pair(syms)) {
    return xae_mod_prescan_exp_syms(al_tail(syms), acc);
  } else {
    return acc;
  }
}

/// Walks a module body collecting all declared export names into a map set.
[[nodiscard]] AlVal xae_mod_prescan_mod_exports(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      return xae_mod_prescan_mod_exports(al_tail(body), xae_mod_prescan_exp_syms(al_tail(f), acc));
    } else {
      return xae_mod_prescan_mod_exports(al_tail(body), acc);
    }
  }
}

/// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
[[nodiscard]] AlVal xae_mod_filter_exp_types(auto ks, auto typmap, auto expset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(expset, k)) {
      return xae_mod_filter_exp_types(al_tail(ks), typmap, expset, al_put(acc, k, al_get(typmap, k)));
    } else {
      return xae_mod_filter_exp_types(al_tail(ks), typmap, expset, acc);
    }
  }
}

/// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
[[nodiscard]] AlVal xae_mod_prescan_mod_exptyps(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      al_truthy(xae_proper_list_p(f))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      if (al_truthy(xae_mod_valid_name_p(mname)) && (!(al_has(acc, mname)))) {
        const auto body = al_tail(al_tail(f));
        const auto typs = xae_mod_prescan_types_safe(body, AlMap{});
        const auto exps = xae_mod_prescan_mod_exports(body, AlMap{});
        const auto exptyps = xae_mod_filter_exp_types(al_map_keys(typs), typs, exps, AlMap{});
        return xae_mod_prescan_mod_exptyps(al_tail(forms), al_put(acc, mname, exptyps));
      } else {
        return xae_mod_prescan_mod_exptyps(al_tail(forms), acc);
      }
    } else {
      return xae_mod_prescan_mod_exptyps(al_tail(forms), acc);
    }
  }
}

/// Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints.
[[nodiscard]] AlVal xae_mod_scan_imp_opts(auto opts, auto hasas, auto hasonly, auto onlyset) {
  if (!al_is_pair(opts)) {
    return std::vector<AlVal>{hasas, hasonly, onlyset};
  } else {
    const auto kw = al_head(opts);
    if (!al_is_sym(kw)) {
      return std::vector<AlVal>{true, nullptr, AlMap{}};
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (al_is_pair(al_tail(opts))) {
          return xae_mod_scan_imp_opts(al_tail(al_tail(opts)), true, hasonly, onlyset);
        } else {
          return std::vector<AlVal>{true, nullptr, AlMap{}};
        }
      } else if (al_equal(ks, ":only")) {
        if (al_is_pair(al_tail(opts)) && al_truthy(xae_proper_list_p(al_head(al_tail(opts))))) {
          return xae_mod_scan_imp_opts(
            al_tail(al_tail(opts)),
            hasas,
            true,
            xae_mod_prescan_exp_syms(al_head(al_tail(opts)), onlyset)
          );
        } else {
          return std::vector<AlVal>{true, nullptr, AlMap{}};
        }
      } else {
        return std::vector<AlVal>{true, nullptr, AlMap{}};
      }
    }
  }
}

/// Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`.
[[nodiscard]] AlVal xae_mod_put_imp_types(auto ks, auto exptyps, auto hasonly, auto onlyset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_truthy(hasonly) && (!(al_has(onlyset, k)))) {
      return xae_mod_put_imp_types(al_tail(ks), exptyps, hasonly, onlyset, acc);
    } else {
      return xae_mod_put_imp_types(
        al_tail(ks),
        exptyps,
        hasonly,
        onlyset,
        al_put(acc, k, al_get(exptyps, k))
      );
    }
  }
}

/// Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope.
[[nodiscard]] AlVal xae_mod_scan_imp_types(auto impform, auto mod_exptyps, auto field_types) {
  if (al_truthy(xae_proper_list_p(impform)) &&
    al_is_pair(al_tail(impform)) &&
    al_is_sym(al_head(al_tail(impform)))) {
    const auto tname = al_string_downcase(al_str(al_head(al_tail(impform))));
    if (!(al_has(mod_exptyps, tname))) {
      return field_types;
    } else {
      const auto opts = xae_mod_scan_imp_opts(al_tail(al_tail(impform)), nullptr, nullptr, AlMap{});
      const auto hasas = al_at_c<0>(opts);
      const auto hasonly = al_at_c<1>(opts);
      const auto onlyset = al_at_c<2>(opts);
      const auto exptyps = al_get(mod_exptyps, tname);
      if (al_truthy(hasas)) {
        return field_types;
      } else {
        return xae_mod_put_imp_types(al_map_keys(exptyps), exptyps, hasonly, onlyset, field_types);
      }
    }
  } else {
    return field_types;
  }
}

/// Prescans type headers so forward declarations and outer types disambiguate one-field structs.
[[nodiscard]] AlVal xae_mod_prescan_types(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if (al_equal(hn, "type")) {
      const auto hinfo = xae_parse_type_alias_hdr(al_head(al_tail(f)));
      return xae_mod_prescan_types(al_tail(forms), al_put(acc, al_at_c<0>(hinfo), al_at_c<1>(hinfo)));
    } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) {
      const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Type error");
      return xae_mod_prescan_types(al_tail(forms), al_put(acc, al_at_c<0>(hinfo), al_at_c<1>(hinfo)));
    } else {
      return xae_mod_prescan_types(al_tail(forms), acc);
    }
  }
}

/// Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
/// modules/defvar and a `/` in a definition, type, variant or field name.
[[nodiscard]] AlVal xae_mod_scan_body(auto field_types, auto mod_exptyps, auto body, auto mname, auto exps, auto defmap, auto typmap, auto adtset) {
  if (al_is_null(body)) {
    return std::vector<AlVal>{al_reverse(exps), defmap, typmap, adtset};
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        return xae_raise("Module error: nested modules are not allowed");
      } else if (al_equal(hn, "import")) {
        return xae_mod_scan_body(
          xae_mod_scan_imp_types(f, mod_exptyps, field_types),
          mod_exptyps,
          al_tail(body),
          mname,
          exps,
          defmap,
          typmap,
          adtset
        );
      } else if (al_equal(hn, "export")) {
        if (xae_proper_list_len_loop(f, int64_t{0}) < int64_t{0}) {
          return xae_raise(al_cat("Module error: invalid export form in module ", mname));
        } else {
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            xae_mod_add_exports_loop(
              al_tail(f),
              al_narrow<std::string>(mname),
              al_narrow<XaeStrList>(exps)
            ),
            defmap,
            typmap,
            adtset
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise(al_cat("Module error: malformed definition in module ", mname));
        } else {
          const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
          const auto nm = xae_mod_check_no_slash_sym(al_at_c<0>(hinfo), al_cat(hn, " in module ", mname));
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            exps,
            al_put(defmap, nm, true),
            typmap,
            adtset
          );
        }
      } else if (al_equal(hn, "defmacro")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise(al_cat("Module error: malformed definition in module ", mname));
        } else {
          const auto nm = xae_mod_check_no_slash_sym(al_head(al_tail(f)), al_cat(hn, " in module ", mname));
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            exps,
            al_put(defmap, nm, true),
            typmap,
            adtset
          );
        }
      } else if (al_equal(hn, "type")) {
        if (!(xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
          return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const auto hinfo = xae_parse_type_alias_hdr(al_head(al_tail(f)));
          const auto aname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(aname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: type alias name cannot contain '/': ", aname)); }, [&]() { return true; });
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            exps,
            al_put(defmap, aname, true),
            al_put(typmap, aname, ntparams),
            adtset
          );
        }
      } else if (al_equal(hn, "defvar")) {
        return xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if (al_equal(hn, "trait")) {
        return xae_mod_scan_body(
          field_types,
          mod_exptyps,
          al_tail(body),
          mname,
          exps,
          xae_mod_add_trait_defs(
            al_cons(xae_mod_trait_decl_name(f, al_narrow<std::string>(mname)), xae_mod_trait_method_names(al_tail(al_tail(f)), al_narrow<std::string>(mname), nullptr)),
            al_narrow<XaeStrSet>(defmap)
          ),
          xae_t15_mod_add_trait_assocs(f, typmap),
          adtset
        );
      } else if (al_equal(hn, "impl")) {
        return xae_mod_scan_body(
          field_types,
          mod_exptyps,
          al_tail(body),
          mname,
          exps,
          defmap,
          typmap,
          adtset
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise(al_cat("Module error: invalid struct in module ", mname));
        } else {
          const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
          const auto sname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(sname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: struct name cannot contain '/': ", sname)); }, [&]() { return true; });
          [[maybe_unused]] const auto _pchk = al_if(al_truthy(xae_proper_list_p(f)), [&]() { return true; }, [&]() { return xae_raise("Struct error: malformed struct form"); });
          const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
          const auto fields = xae_mod_raw_struct_fields(al_tail(al_tail(f)), tpset, map_merge(field_types, typmap));
          [[maybe_unused]] const auto _fchk = xae_mod_chk_no_slash_names(fields);
          const auto d0 = al_put(al_put(al_put(defmap, sname, true), al_cat("make-", sname), true), al_cat(sname, "-p"), true);
          const auto d1 = xae_mod_add_struct_defs(sname, fields, d0);
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            exps,
            d1,
            al_put(typmap, sname, ntparams),
            adtset
          );
        }
      } else if (al_equal(hn, "data")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise(al_cat("Module error: invalid data type in module ", mname));
        } else {
          const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
          const auto tname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(tname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: data name cannot contain '/': ", tname)); }, [&]() { return true; });
          const auto d0 = al_put(al_put(defmap, tname, true), al_cat(tname, "-p"), true);
          const auto res = xae_mod_add_data_vars(
            tname,
            al_tail(al_tail(f)),
            d0,
            al_narrow<std::unordered_map<std::string, AlSym>>(adtset)
          );
          return xae_mod_scan_body(
            field_types,
            mod_exptyps,
            al_tail(body),
            mname,
            exps,
            al_head(res),
            al_put(typmap, tname, ntparams),
            al_tail(res)
          );
        }
      } else {
        return xae_mod_scan_body(
          field_types,
          mod_exptyps,
          al_tail(body),
          mname,
          exps,
          defmap,
          typmap,
          adtset
        );
      }
    } else {
      return xae_mod_scan_body(
        field_types,
        mod_exptyps,
        al_tail(body),
        mname,
        exps,
        defmap,
        typmap,
        adtset
      );
    }
  }
}

/// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
[[nodiscard]] std::string xae_mod_trait_decl_name(auto f, std::string mname) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return xae_mod_check_no_slash_sym(al_head(hdr), al_cat("trait in module ", mname));
  } else {
    return xae_raise(al_cat("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module ", mname));
  }
}

/// Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
/// each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
[[nodiscard]] XaeStrList xae_mod_trait_method_names(auto ms0, std::string mname, XaeStrList acc) {
  return xae_mod_trait_method_names_l(xae_trait_body_items(ms0), mname, acc);
}

/// Spine walk of xae-mod-trait-method-names over the method items.
[[nodiscard]] XaeStrList xae_mod_trait_method_names_l(auto ms, std::string mname, XaeStrList acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto mh = xae_trait_item_head(m);
    return xae_mod_trait_method_names_l(
      al_tail(ms),
      mname,
      al_if((al_is_sym(mh) && (!al_is_null(mh))), [&]() { return al_cons(xae_mod_check_no_slash_sym(mh, al_cat("trait method in module ", mname)), acc); }, [&]() { return acc; })
    );
  }
}

/// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
/// kept private and imported exactly as the module's functions and types are.
[[nodiscard]] XaeStrSet xae_mod_add_trait_defs(XaeStrList names, XaeStrSet defmap) {
  if (al_is_null(names)) {
    return defmap;
  } else {
    return xae_mod_add_trait_defs(al_tail(names), al_put(defmap, al_head(names), true));
  }
}

/// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
[[nodiscard]] AlVal xae_mod_trait_exp_map(std::vector<AlVal> body, std::string mname, auto acc) {
  if (al_list_empty(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "trait") &&
      al_is_pair(al_tail(f))) {
      return xae_mod_trait_exp_map(
        al_tail(body),
        mname,
        al_put(acc, xae_mod_trait_decl_name(f, mname), xae_mod_trait_method_names(al_tail(al_tail(f)), mname, nullptr))
      );
    } else {
      return xae_mod_trait_exp_map(al_tail(body), mname, acc);
    }
  }
}

/// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
/// declares, while an unexported trait and its methods stay private to the module.
[[nodiscard]] XaeStrList xae_mod_add_trait_exports(XaeStrList exps, auto tmap, XaeStrList acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(exps);
    const auto ms = al_get(tmap, e);
    return xae_mod_add_trait_exports(
      al_tail(exps),
      tmap,
      al_if(al_is_null(ms), [&]() { return al_cons(e, acc); }, [&]() { return xae_rev_onto(al_reverse(ms), al_cons(e, acc)); })
    );
  }
}

/// Verifies every symbol named in (export ...) is actually defined in the module and builds the export map.
[[nodiscard]] XaeStrSet xae_mod_verify_exports(XaeStrList exps, XaeStrSet defmap, std::string mname, XaeStrSet acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    const auto e = al_head(exps);
    if (!(al_has(defmap, e))) {
      return xae_raise(al_cat("Module error: exported symbol ", e, " is not defined in module ", mname));
    } else {
      return xae_mod_verify_exports(al_tail(exps), defmap, mname, al_put(acc, e, true));
    }
  }
}

/// Collects lowercase names of all defmacro definitions inside a module body for import conflict checks.
[[nodiscard]] XaeStrSet xae_mod_macro_names(auto body, XaeStrSet acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "defmacro") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xae_mod_macro_names(
        al_tail(body),
        al_put(acc, al_string_downcase(al_str(al_head(al_tail(f)))), true)
      );
    } else {
      return xae_mod_macro_names(al_tail(body), acc);
    }
  }
}

/// First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting.
[[nodiscard]] AlVal xae_mod_collect_loop(auto outer_types, auto mod_exptyps, auto forms, auto modmap, auto topdefs, auto toptypes, auto topadt) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{modmap, topdefs, toptypes, topadt};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        if ((xae_proper_list_len_loop(f, int64_t{0}) < int64_t{0}) ||
          (!al_is_pair(al_tail(f))) ||
          (!al_is_sym(al_head(al_tail(f))))) {
          return xae_raise("Module error: expected (module name ...)");
        } else {
          const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
          if (!al_truthy(xae_mod_valid_name_p(mname))) {
            return xae_raise(al_cat("Module error: invalid module name ", al_str(al_head(al_tail(f)))));
          } else if (al_has(modmap, mname)) {
            return xae_raise(al_cat("Module error: duplicate module ", mname));
          } else {
            const auto local_types = xae_mod_prescan_types(al_tail(al_tail(f)), AlMap{});
            const auto sc = xae_mod_scan_body(
              outer_types,
              mod_exptyps,
              al_tail(al_tail(f)),
              mname,
              nullptr,
              AlMap{},
              local_types,
              AlMap{}
            );
            const auto exps = xae_mod_add_trait_exports(
              al_at_c<0>(sc),
              xae_mod_trait_exp_map(al_tail(al_tail(f)), mname, AlMap{}),
              nullptr
            );
            const auto expmap = xae_mod_verify_exports(exps, al_at_c<1>(sc), mname, AlMap{});
            const auto mrec = std::vector<AlVal>{
              expmap,
              al_at_c<1>(sc),
              al_at_c<2>(sc),
              al_at_c<3>(sc),
              xae_mod_macro_names(al_tail(al_tail(f)), AlMap{}),
            };
            return xae_mod_collect_loop(
              outer_types,
              mod_exptyps,
              al_tail(forms),
              al_put(modmap, mname, mrec),
              topdefs,
              toptypes,
              topadt
            );
          }
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (al_is_pair(al_tail(f))) {
          const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
          const auto nm = xae_mod_check_no_slash_sym(al_at_c<0>(hinfo), hn);
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            al_put(topdefs, nm, true),
            toptypes,
            topadt
          );
        } else {
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            topdefs,
            toptypes,
            topadt
          );
        }
      } else if (al_equal(hn, "defmacro")) {
        if (al_is_pair(al_tail(f))) {
          const auto nm = xae_mod_check_no_slash_sym(al_head(al_tail(f)), hn);
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            al_put(topdefs, nm, true),
            toptypes,
            topadt
          );
        } else {
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            topdefs,
            toptypes,
            topadt
          );
        }
      } else if (al_equal(hn, "type")) {
        if (!(xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
          return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const auto hinfo = xae_parse_type_alias_hdr(al_head(al_tail(f)));
          const auto aname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(aname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", aname)); }, [&]() { return true; });
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            topdefs,
            al_put(toptypes, aname, ntparams),
            topadt
          );
        }
      } else if (al_equal(hn, "defvar")) {
        return xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise("Struct error: invalid struct form");
        } else {
          const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
          const auto sname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(sname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", sname)); }, [&]() { return true; });
          [[maybe_unused]] const auto _pchk = al_if(al_truthy(xae_proper_list_p(f)), [&]() { return true; }, [&]() { return xae_raise("Struct error: malformed struct form"); });
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            topdefs,
            al_put(toptypes, sname, ntparams),
            topadt
          );
        }
      } else if (al_equal(hn, "data")) {
        if (!al_is_pair(al_tail(f))) {
          return xae_raise("Data error: invalid data form");
        } else {
          const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
          const auto tname = al_at_c<0>(hinfo);
          const auto ntparams = al_at_c<1>(hinfo);
          [[maybe_unused]] const auto _chk = al_if((al_string_find(tname, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", tname)); }, [&]() { return true; });
          const auto res = xae_mod_add_data_vars(
            tname,
            al_tail(al_tail(f)),
            al_narrow<XaeStrSet>(topdefs),
            al_narrow<std::unordered_map<std::string, AlSym>>(topadt)
          );
          return xae_mod_collect_loop(
            outer_types,
            mod_exptyps,
            al_tail(forms),
            modmap,
            al_head(res),
            al_put(toptypes, tname, ntparams),
            al_tail(res)
          );
        }
      } else {
        return xae_mod_collect_loop(
          outer_types,
          mod_exptyps,
          al_tail(forms),
          modmap,
          topdefs,
          toptypes,
          topadt
        );
      }
    } else {
      return xae_mod_collect_loop(
        outer_types,
        mod_exptyps,
        al_tail(forms),
        modmap,
        topdefs,
        toptypes,
        topadt
      );
    }
  }
}

/// Validates every symbol in an import's :only (...) list against the target module's exports.
[[nodiscard]] XaeStrSet xae_mod_parse_only_list(std::vector<AlVal> syms, std::string tname, XaeStrSet expmap, XaeStrSet onlyset) {
  if (al_list_empty(syms)) {
    return onlyset;
  } else {
    const auto s = xae_mod_check_no_slash_sym(al_head(syms), al_cat(":only import of ", tname));
    if (!(al_has(expmap, s))) {
      return xae_raise(al_cat("Module error: symbol ", s, " is not exported by module ", tname));
    } else {
      return xae_mod_parse_only_list(al_tail(syms), tname, expmap, al_put(onlyset, s, true));
    }
  }
}

/// Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys.
[[nodiscard]] AlVal xae_mod_parse_imp_opts(auto opts, auto tname, auto expmap, auto alias, auto onlyset, auto hasonly) {
  if (al_is_null(opts)) {
    return std::vector<AlVal>{alias, onlyset, hasonly};
  } else {
    const auto kw = al_head(opts);
    if (!al_is_sym(kw)) {
      return xae_raise(al_cat("Module error: invalid import option in import of ", tname));
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (!al_is_null(alias)) {
          return xae_raise(al_cat("Module error: duplicate :as option in import of ", tname));
        } else if ((!al_is_pair(al_tail(opts))) || (!al_is_sym(al_head(al_tail(opts))))) {
          return xae_raise(al_cat("Module error: invalid :as option in import of ", tname));
        } else {
          const auto al = al_string_downcase(al_str(al_head(al_tail(opts))));
          if (!al_truthy(xae_mod_valid_seg_p(al))) {
            return xae_raise(al_cat("Module error: invalid import alias ", al_str(al_head(al_tail(opts)))));
          } else {
            return xae_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if (al_truthy(hasonly) ||
          (!al_is_pair(al_tail(opts))) ||
          (xae_proper_list_len_loop(al_head(al_tail(opts)), int64_t{0}) < int64_t{0})) {
          return xae_raise(al_cat("Module error: invalid :only option in import of ", tname));
        } else {
          const auto os = xae_mod_parse_only_list(
            al_head(al_tail(opts)),
            al_narrow<std::string>(tname),
            al_narrow<XaeStrSet>(expmap),
            AlMap{}
          );
          return xae_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, alias, os, true);
        }
      } else {
        return xae_raise(al_cat("Module error: unknown import option ", ks));
      }
    }
  }
}

/// Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports.
[[nodiscard]] std::unordered_map<std::string, XaeStrPair> xae_mod_bind_unqual_keys(XaeStrList keys, std::string tname, auto curmod, XaeStrSet localdefs, std::unordered_map<std::string, XaeStrPair> unqual, XaeStrSet macset) {
  if (al_is_null(keys)) {
    return unqual;
  } else {
    const auto k = al_head(keys);
    if ((!al_is_null(curmod)) && al_has(localdefs, k)) {
      return xae_raise(al_cat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod));
    } else {
      const auto prev = al_get(unqual, k);
      const auto nq = al_cat(tname, "/", k);
      if (al_is_null(curmod) && al_has(localdefs, k)) {
        if (al_has(macset, k)) {
          (void)(xae_raise(al_cat("Module error: local definition of ", k, " conflicts with imported macro ", nq)));
        } else {
          (void)(xae_raise(al_cat("Module error: top-level definition of ", k, " conflicts with imported ", nq)));
        }
      }
      if ((!al_is_null(prev)) && (!(al_equal(al_tail(prev), nq)))) {
        return xae_raise(al_cat("Module error: ambiguous unqualified import of ", k, " from ", al_head(prev), " and ", tname));
      } else {
        return xae_mod_bind_unqual_keys(
          al_tail(keys),
          tname,
          curmod,
          localdefs,
          al_put(unqual, k, al_cons(tname, nq)),
          macset
        );
      }
    }
  }
}

/// Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables.
[[nodiscard]] AlVal xae_mod_process_import(auto impform, auto curmod, auto localdefs, auto unqual, auto aliases, auto modmap) {
  if ((xae_proper_list_len_loop(impform, int64_t{0}) < int64_t{0}) ||
    (!al_is_pair(al_tail(impform))) ||
    (!al_is_sym(al_head(al_tail(impform))))) {
    return xae_raise("Module error: invalid import declaration");
  } else {
    const auto tname = al_string_downcase(al_str(al_head(al_tail(impform))));
    if (!al_truthy(xae_mod_valid_name_p(tname))) {
      return xae_raise(al_cat("Module error: invalid module name ", al_str(al_head(al_tail(impform)))));
    } else if ((!al_is_null(curmod)) && al_equal(tname, curmod)) {
      return xae_raise(al_cat("Module error: module cannot import itself: ", curmod));
    } else {
      const auto mrec = al_get(modmap, tname);
      if (al_is_null(mrec)) {
        return xae_raise(al_cat("Module error: unknown module ", tname));
      } else {
        const auto expmap = al_at_c<0>(mrec);
        const auto opts = xae_mod_parse_imp_opts(
          al_tail(al_tail(impform)),
          tname,
          expmap,
          nullptr,
          AlMap{},
          nullptr
        );
        const auto alias = al_at_c<0>(opts);
        const auto onlyset = al_at_c<1>(opts);
        const auto hasonly = al_at_c<2>(opts);
        const auto allowed = al_if(al_truthy(hasonly), [&]() { return onlyset; }, [&]() { return expmap; });
        const auto qallowed = al_if(al_is_null(alias), [&]() { return expmap; }, [&]() { return allowed; });
        const auto apfx = al_if(al_is_null(alias), [&]() { return tname; }, [&]() { return alias; });
        const auto aprev = al_get(aliases, apfx);
        if ((!al_is_null(aprev)) && (!(al_equal(al_at_c<0>(aprev), tname)))) {
          return xae_raise(al_cat("Module error: duplicate import alias ", apfx));
        } else {
          const auto naliases = al_put(aliases, apfx, std::vector<AlVal>{tname, qallowed, expmap});
          if (al_is_null(alias)) {
            const auto nunqual = xae_mod_bind_unqual_keys(
              al_map_keys(allowed),
              tname,
              curmod,
              al_narrow<XaeStrSet>(localdefs),
              al_narrow<std::unordered_map<std::string, XaeStrPair>>(unqual),
              al_at_c<4>(mrec)
            );
            return al_cons(nunqual, naliases);
          } else {
            return al_cons(unqual, naliases);
          }
        }
      }
    }
  }
}

/// Checks whether a symbol is both exported and declared as a struct/data type by a given module.
[[nodiscard]] bool xae_mod_is_exported_type_p(std::string tmod, std::string nm, std::unordered_map<std::string, std::vector<AlVal>> modmap) {
  const auto mrec = al_get(modmap, tmod);
  if (al_is_null(mrec)) {
    return false;
  } else {
    return (al_has(al_at_c<0>(mrec), nm) && al_has(al_at_c<2>(mrec), nm));
  }
}

/// Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor.
[[nodiscard]] AlVal xae_mod_is_adt_ctor_p(auto nm, auto unqual, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto adtset = al_at_c<3>(env);
  const auto modmap = al_at_c<6>(env);
  if ((!al_is_null(curmod)) && al_eq(al_get(adtset, nm), al_sym("nullary"))) {
    return true;
  } else {
    const auto uhit = al_get(unqual, nm);
    if (al_is_null(uhit)) {
      return nullptr;
    } else {
      const auto mrec = al_get(modmap, al_head(uhit));
      if (al_is_null(mrec)) {
        return nullptr;
      } else {
        return (al_has(al_at_c<0>(mrec), nm) && al_eq(al_get(al_at_c<3>(mrec), nm), al_sym("nullary")));
      }
    }
  }
}

/// Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules.
[[nodiscard]] AlVal xae_mod_rw_sym(auto s, auto lex, auto istype, auto env) {
  if (!al_is_sym(s)) {
    return s;
  } else {
    const auto nm = al_string_downcase(al_str(s));
    if (al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/") || al_has(lex, nm)) {
      return s;
    } else {
      const auto curmod = al_at_c<0>(env);
      const auto defmap = al_at_c<1>(env);
      const auto typmap = al_at_c<2>(env);
      const auto unqual = al_at_c<4>(env);
      const auto aliases = al_at_c<5>(env);
      const auto modmap = al_at_c<6>(env);
      const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
      if (sl >= int64_t{0}) {
        const auto pfx = al_sub(nm, int64_t{0}, sl);
        const auto mem = al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
        if ((al_len(pfx) == int64_t{0}) || (al_len(mem) == int64_t{0})) {
          return xae_raise(al_cat("Module error: invalid qualified symbol ", nm));
        } else {
          const auto ahit = al_get(aliases, pfx);
          if (al_is_null(ahit)) {
            const auto mrec = al_get(modmap, pfx);
            if (al_is_null(mrec)) {
              return xae_raise(al_cat("Module error: undefined alias ", pfx, " in ", nm));
            } else if (!(al_has(al_at_c<0>(mrec), mem))) {
              return xae_raise(al_cat("Module error: symbol ", mem, " is not exported by module ", pfx));
            } else {
              return xae_raise(al_cat("Module error: module ", pfx, " is not imported for ", nm));
            }
          } else {
            const auto tm = al_at_c<0>(ahit);
            if (!(al_has(al_at_c<2>(ahit), mem))) {
              return xae_raise(al_cat("Module error: symbol ", mem, " is not exported by module ", tm));
            } else if (!(al_has(al_at_c<1>(ahit), mem))) {
              return xae_raise(al_cat("Module error: symbol ", mem, " is not imported from module ", tm));
            } else {
              return al_sym(al_cat(tm, "/", mem));
            }
          }
        }
      } else if (al_truthy(istype)) {
        if ((!al_is_null(curmod)) && al_has(typmap, nm)) {
          return al_sym(al_cat(curmod, "/", nm));
        } else {
          const auto uhit = al_get(unqual, nm);
          if ((!al_is_null(uhit)) && xae_mod_is_exported_type_p(al_head(uhit), nm, modmap)) {
            return al_sym(al_tail(uhit));
          } else {
            return s;
          }
        }
      } else if ((!al_is_null(curmod)) && al_has(defmap, nm)) {
        return al_sym(al_cat(curmod, "/", nm));
      } else {
        const auto uhit = al_get(unqual, nm);
        if (!al_is_null(uhit)) {
          return al_sym(al_tail(uhit));
        } else {
          return s;
        }
      }
    }
  }
}

/// Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map.
[[nodiscard]] XaeStrSet xae_mod_env_tpset(std::vector<AlVal> env) {
  return al_vec_get_or(env, int64_t{11}, AlMap{});
}

/// Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11.
[[nodiscard]] std::vector<AlVal> xae_mod_env_with_tpset(std::vector<AlVal> env, XaeStrSet tpset) {
  return std::vector<AlVal>{
    al_at_c<0>(env),
    al_at_c<1>(env),
    al_at_c<2>(env),
    al_at_c<3>(env),
    al_at_c<4>(env),
    al_at_c<5>(env),
    al_at_c<6>(env),
    al_at_c<7>(env),
    al_at_c<8>(env),
    al_at_c<9>(env),
    al_at_c<10>(env),
    tpset,
    al_vec_get_or(env, int64_t{12}, AlMap{}),
  };
}

/// Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
/// A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
[[nodiscard]] AlVal xae_mod_rw_type(auto texpr, auto tpset, auto env) {
  if (al_is_null(texpr)) {
    return nullptr;
  } else if (al_is_sym(texpr)) {
    const auto s = al_str(texpr);
    if ((al_len(s) > int64_t{0}) &&
      ((al_at_c<0>(s) == int64_t{33}) || (al_at_c<0>(s) == int64_t{38}))) {
      return xae_t21a_mod_rw_qual_sym(texpr, tpset, env);
    } else {
      return xae_mod_rw_sym(texpr, tpset, true, env);
    }
  } else if (al_truthy(xae_t21a_ntbase_p(texpr))) {
    return al_list(xae_t21a_ntbase_tag, xae_mod_rw_type(al_head(al_tail(texpr)), tpset, env));
  } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
    return texpr;
  } else if (al_truthy(xae_t18b_dyn_form_p(texpr))) {
    return xae_t18b_mod_rw_dyn_type(texpr, tpset, env);
  } else if (al_truthy(xae_t15_record_form_p(texpr))) {
    return xae_t15_mod_rw_record(texpr, tpset, env, AlMap{});
  } else if (al_truthy(xae_t12_refine_shape_p(texpr)) &&
    al_truthy(xae_t12_mod_refine_base_p(al_head(texpr), tpset, env))) {
    return xae_t12_mod_rw_rtype(texpr, tpset, env, AlMap{});
  } else if (al_is_pair(texpr) && (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0})) {
    const auto hd = al_head(texpr);
    const auto args = al_tail(texpr);
    if (al_is_sym(hd) &&
      (!al_is_null(hd)) &&
      al_truthy([&]() -> AlVal {
        const auto hs = al_string_downcase(al_str(hd));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      }()) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      (al_is_null(al_tail(al_tail(args))) || al_is_null(al_tail(al_tail(al_tail(args)))))) {
      const auto ps = al_head(args);
      const auto rps = al_if((al_is_pair(ps) && (xae_proper_list_len_loop(ps, int64_t{0}) >= int64_t{0})), [&]() { return xae_mod_rw_type_list(ps, tpset, env, nullptr); }, [&]() { return xae_mod_rw_type(ps, tpset, env); });
      const auto rret = xae_mod_rw_type(al_head(al_tail(args)), tpset, env);
      if (al_is_null(al_tail(al_tail(args)))) {
        return al_list(hd, rps, rret);
      } else {
        return al_list(hd, rps, rret, al_nth(int64_t{2}, args));
      }
    } else {
      return xae_mod_rw_type_list(texpr, tpset, env, nullptr);
    }
  } else {
    return texpr;
  }
}

/// Maps xae-mod-rw-type across argument type expressions inside a compound type form.
[[nodiscard]] AlVal xae_mod_rw_type_list(auto xs, auto tpset, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_type_list(
      al_tail(xs),
      tpset,
      env,
      al_cons(xae_mod_rw_type(al_head(xs), tpset, env), acc)
    );
  }
}

/// Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
/// (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
[[nodiscard]] AlVal xae_mod_pat_eval(auto pat, auto headp, auto env, auto pvars) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return al_cons(pat, pvars);
  } else {
    return xae_mod_subpat_eval(pat, headp, env, pvars, pvars);
  }
}

/// Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults.
[[nodiscard]] AlVal xae_mod_subpat_eval(auto pat, auto headp, auto env, auto pvars, auto base_lex) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return al_cons(pat, pvars);
  } else if (al_is_sym(pat)) {
    const auto sn = al_string_downcase(al_str(pat));
    if (al_equal(sn, "_") || al_equal(sn, "nil") || al_equal(sn, "t")) {
      return al_cons(pat, pvars);
    } else if (al_truthy(headp)) {
      return al_cons(xae_mod_rw_sym(pat, AlMap{}, nullptr, env), pvars);
    } else if ((xae_mod_last_slash(sn, int64_t{0}, int64_t{-1}) >= int64_t{0}) ||
      al_truthy(xae_mod_is_adt_ctor_p(sn, al_at_c<4>(env), env))) {
      return al_cons(xae_mod_rw_sym(pat, AlMap{}, nullptr, env), pvars);
    } else {
      return al_cons(pat, al_put(pvars, sn, true));
    }
  } else if (!al_is_pair(pat)) {
    return al_cons(pat, pvars);
  } else {
    const auto hd = al_head(pat);
    if (!al_is_sym(hd)) {
      return al_cons(pat, pvars);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return al_cons(pat, pvars);
      } else if (!al_truthy(xae_proper_list_p(al_tail(pat)))) {
        return xae_raise((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
      } else if (al_equal(hn, ":") && al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
        const auto r1 = xae_mod_subpat_eval(al_head(al_tail(pat)), nullptr, env, pvars, base_lex);
        const auto nt = xae_mod_rw_type(
          al_nth(int64_t{2}, pat),
          xae_mod_env_tpset(al_narrow<std::vector<AlVal>>(env)),
          env
        );
        return al_cons(al_cons(hd, al_cons(al_head(r1), al_cons(nt, al_tail(al_tail(al_tail(pat)))))), al_tail(r1));
      } else if (al_equal(hn, "record")) {
        const auto res = xae_t18_mod_rw_rec_pat(al_tail(pat), base_lex, env, pvars, nullptr);
        return al_cons(al_cons(hd, al_head(res)), al_tail(res));
      } else {
        const auto nhd = al_if((al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or")), [&]() { return hd; }, [&]() { return xae_mod_rw_sym(hd, AlMap{}, nullptr, env); });
        const auto res = xae_mod_pat_list(al_tail(pat), env, pvars, base_lex, nullptr);
        return al_cons(al_cons(nhd, al_head(res)), al_tail(res));
      }
    }
  }
}

/// Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings.
[[nodiscard]] AlVal xae_mod_pat_list(auto xs, auto env, auto pvars, auto base_lex, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), pvars);
  } else {
    const auto r1 = xae_mod_subpat_eval(al_head(xs), nullptr, env, pvars, base_lex);
    return xae_mod_pat_list(al_tail(xs), env, al_tail(r1), base_lex, al_cons(al_head(r1), acc));
  }
}

/// Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map.
[[nodiscard]] XaeStrSet xae_mod_add_syms_lex(std::vector<AlVal> xs, XaeStrSet lex) {
  if (al_list_empty(xs)) {
    return lex;
  } else {
    const auto x = al_head(xs);
    const auto s = al_if(al_is_pair(x), [&]() { return al_head(x); }, [&]() { return x; });
    const auto nlex = al_if(al_is_sym(s), [&]() { return al_put(lex, al_string_downcase(al_str(s)), true); }, [&]() { return lex; });
    return xae_mod_add_syms_lex(al_tail(xs), nlex);
  }
}

/// Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
/// binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
/// binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
/// (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
[[nodiscard]] AlVal xae_mod_rw_bnd_pair(auto b, auto lex, auto env) {
  if (al_is_pair(b)) {
    const auto lhs = al_head(b);
    if (al_is_pair(lhs) && al_is_pair(al_tail(lhs))) {
      const auto slex = al_if((al_is_sym(al_head(lhs)) && (!al_is_null(al_head(lhs)))), [&]() { return al_put(lex, al_string_downcase(al_str(al_head(lhs))), true); }, [&]() { return lex; });
      return al_cons(al_head(lhs), al_cons(xae_mod_rw_type_lex(
        al_head(al_tail(lhs)),
        xae_mod_env_tpset(al_narrow<std::vector<AlVal>>(env)),
        env,
        slex
      ), al_tail(al_tail(lhs))));
    } else {
      return lhs;
    }
  } else {
    return b;
  }
}

/// Extracts the variable symbols from a reversed list of rewritten let binding pairs.
[[nodiscard]] AlVal xae_mod_rw_bnd_names(auto rbnds, auto acc) {
  if (al_is_null(rbnds)) {
    return al_reverse(acc);
  } else {
    const auto lhs = al_head(al_head(rbnds));
    const auto s = al_if(al_is_pair(lhs), [&]() { return al_head(lhs); }, [&]() { return lhs; });
    return xae_mod_rw_bnd_names(al_tail(rbnds), al_cons(s, acc));
  }
}

/// Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map.
[[nodiscard]] AlVal xae_mod_rw_let_bnds(auto bnds, auto lex, auto baselex, auto isstar, auto env, auto acc) {
  if (al_is_null(bnds)) {
    const auto rbnds = al_reverse(acc);
    return al_cons(rbnds, [&]() -> AlVal {
      if (al_truthy(isstar)) {
        return lex;
      } else {
        return xae_mod_add_syms_lex(
          xae_mod_rw_bnd_names(rbnds, nullptr),
          al_narrow<XaeStrSet>(baselex)
        );
      }
    }());
  } else {
    const auto b = al_head(bnds);
    const auto nlhs = xae_mod_rw_bnd_pair(b, lex, env);
    const auto nrhs = xae_mod_rw_expr(al_head(al_tail(b)), lex, env);
    const auto vname = al_string_downcase(al_str(al_if(al_is_pair(nlhs), [&]() { return al_head(nlhs); }, [&]() { return nlhs; })));
    const auto nlex = al_if(al_truthy(isstar), [&]() { return al_put(lex, vname, true); }, [&]() { return lex; });
    return xae_mod_rw_let_bnds(
      al_tail(bnds),
      nlex,
      baselex,
      isstar,
      env,
      al_cons(al_list(nlhs, nrhs), acc)
    );
  }
}

/// Rewrites test and body expressions across every clause of a cond form.
[[nodiscard]] AlVal xae_mod_rw_cond_cls(auto cls, auto lex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_cond_cls(
      al_tail(cls),
      lex,
      env,
      al_cons(xae_mod_rw_exprs(al_head(cls), lex, env), acc)
    );
  }
}

/// Rewrites case clause bodies while leaving literal datum keys untouched.
[[nodiscard]] AlVal xae_mod_rw_case_cls(auto cls, auto lex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_mod_rw_case_cls(
      al_tail(cls),
      lex,
      env,
      al_cons(al_cons(al_head(cl), xae_mod_rw_exprs(al_tail(cl), lex, env)), acc)
    );
  }
}

/// Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes.
[[nodiscard]] AlVal xae_mod_rw_match_cls(auto cls, auto isrecv, auto lex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    if (al_truthy(isrecv) &&
      al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after")) {
      const auto a0 = al_head(cl);
      const auto nt = xae_mod_rw_expr(al_head(al_tail(a0)), lex, env);
      const auto nb = xae_mod_rw_exprs(al_tail(cl), lex, env);
      return xae_mod_rw_match_cls(
        al_tail(cls),
        isrecv,
        lex,
        env,
        al_cons(al_cons(al_list(al_sym(":after"), nt), nb), acc)
      );
    } else {
      const auto pr = xae_mod_pat_eval(al_head(cl), nullptr, env, lex);
      const auto npat = al_head(pr);
      const auto clex = al_tail(pr);
      const auto nb = xae_mod_rw_exprs(al_tail(cl), clex, env);
      return xae_mod_rw_match_cls(al_tail(cls), isrecv, lex, env, al_cons(al_cons(npat, nb), acc));
    }
  }
}

/// Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
/// or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
[[nodiscard]] AlVal xae_mod_rw_params(auto ps, auto lex, auto env) {
  const auto nlex = [&]() -> AlVal {
    if (al_truthy(xae_proper_list_p(ps))) {
      return xae_mod_add_syms_lex(
        xae_mod_params_binders(al_narrow<std::vector<AlVal>>(ps), {}),
        al_narrow<XaeStrSet>(lex)
      );
    } else {
      return lex;
    }
  }();
  return al_cons(xae_mod_rw_params_loop(ps, nlex, env, nullptr), nlex);
}

/// Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names.
[[nodiscard]] std::vector<AlVal> xae_mod_params_binders(std::vector<AlVal> ps, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (al_truthy(xae_rest_marker_p(al_head(ps)))) {
    return xae_mod_params_binders(al_tail(ps), acc);
  } else {
    return xae_mod_params_binders(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
/// bare-symbol or dotted tail verbatim.
[[nodiscard]] AlVal xae_mod_rw_params_loop(auto ps, auto lex, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return xae_rev_onto(acc, ps);
  } else {
    return xae_mod_rw_params_loop(
      al_tail(ps),
      lex,
      env,
      al_cons(xae_mod_rw_param_spec(al_head(ps), lex, env), acc)
    );
  }
}

/// Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
/// `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
[[nodiscard]] AlVal xae_mod_rw_param_spec(auto p, auto lex, auto env) {
  if (al_is_pair(p) && al_is_pair(al_tail(p))) {
    const auto nt = xae_mod_rw_type_lex(
      al_head(al_tail(p)),
      xae_mod_env_tpset(al_narrow<std::vector<AlVal>>(env)),
      env,
      lex
    );
    const auto tl = al_tail(al_tail(p));
    if (al_is_pair(tl)) {
      return al_cons(al_head(p), al_cons(nt, al_cons(xae_mod_rw_expr(al_head(tl), lex, env), al_tail(tl))));
    } else {
      return al_cons(al_head(p), al_cons(nt, tl));
    }
  } else {
    return p;
  }
}

