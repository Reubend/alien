// [Alien pure view (cpp) | 157 fns, 15 structs | 90 effectful]
// effects: spawn=11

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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_raft {

// export: raftcommand, raftlogentry, raftnodestate, raftcluster, raftrole, make-raftlogentry, make-raftnodestate, raftlogentry-term, raftlogentry-index, raftlogentry-cmd, raftnodestate-id, raftnodestate-term, raftnodestate-role, raftnodestate-voted-for, raftnodestate-log, raftnodestate-last-index, raftnodestate-last-term, raftnodestate-commit-index, raftnodestate-last-applied, raftnodestate-snapshot-index, raftnodestate-snapshot-term, raftnodestate-snapshot-kv, raftnodestate-kv, raftnodestate-next-index, raftnodestate-match-index, raftnodestate-alive, raft-role-of, raft-majority, raft-log-up-to-date, raft-term-at, raft-log-length, raft-log-entries, raft-make-node, raft-request-vote, raft-handle-vote-reply, raft-become-leader, raft-client-append, raft-append-entries, raft-handle-append-reply, raft-advance-commit, raft-install-snapshot, raft-handle-snapshot-reply, raft-compact-log, raft-apply-committed, raft-read-ready, raft-cluster-start, raft-start-persistent, raft-kv-put, raft-kv-get, raft-kv-del, raft-kv-cas, raft-kv-put-on, raft-kv-get-on, raft-kv-del-on, raft-kv-cas-on, raft-add-voter, raft-add-voter-on, raft-remove-voter, raft-remove-voter-on, raft-voters, raft-node-voters, raft-partition, raft-heal, raft-kill-node, raft-restart-node, raft-set-chaos, raft-chaos-stats, raft-leader, raft-await-leader, raft-node-state, raft-snapshot, raft-cluster-stop

// namespace ref = acr_ref  (import acr_ref)
// namespace rs = acr_raft_store  (import acr_raft_store)
// namespace rw = acr_raft_wire  (import acr_raft_wire)
// using namespace result  (import result)

/// Raft server role (section 5.1); a closed union so role dispatch is exhaustive and typo-proof.
using RaftRole = AlSym /* 'follower | 'candidate | 'leader */;

/// Fixed-shape command tuple storing tag, key, expected/current value, and replacement value.
using RaftCommand = std::tuple<AlSym, std::string, std::string, std::string>;

/// A Raft log record carrying its originating term, absolute index, and state-machine command.
struct RaftLogEntry {
  int64_t term;
  int64_t index;
  RaftCommand cmd;
};

[[nodiscard]] inline RaftLogEntry make_raftlogentry(int64_t term, int64_t index, RaftCommand cmd) {
  return RaftLogEntry{std::move(term), std::move(index), std::move(cmd)};
}

/// Complete persistent and volatile state for one Raft replica. The log is an absolute-index
/// map holding entries in (snapshot-index, last-index], with the tail term cached for O(1) access.
struct RaftNodeState {
  int64_t id;
  int64_t term;
  RaftRole role;
  std::optional<int64_t> voted_for;
  std::unordered_map<int64_t, RaftLogEntry> log;
  int64_t last_index;
  int64_t last_term;
  int64_t commit_index;
  int64_t last_applied;
  int64_t snapshot_index;
  int64_t snapshot_term;
  std::unordered_map<std::string, std::string> snapshot_kv;
  std::unordered_map<std::string, std::string> kv;
  std::unordered_map<int64_t, int64_t> next_index;
  std::unordered_map<int64_t, int64_t> match_index;
  bool alive;
};

[[nodiscard]] inline RaftNodeState make_raftnodestate(int64_t id, int64_t term, RaftRole role, std::optional<int64_t> voted_for, std::unordered_map<int64_t, RaftLogEntry> log, int64_t last_index, int64_t last_term, int64_t commit_index, int64_t last_applied, int64_t snapshot_index, int64_t snapshot_term, std::unordered_map<std::string, std::string> snapshot_kv, std::unordered_map<std::string, std::string> kv, std::unordered_map<int64_t, int64_t> next_index, std::unordered_map<int64_t, int64_t> match_index, bool alive) {
  return RaftNodeState{std::move(id), std::move(term), std::move(role), std::move(voted_for), std::move(log), std::move(last_index), std::move(last_term), std::move(commit_index), std::move(last_applied), std::move(snapshot_index), std::move(snapshot_term), std::move(snapshot_kv), std::move(kv), std::move(next_index), std::move(match_index), std::move(alive)};
}

/// Typed result payload for one correlated request (ResNotReady: a leader whose current-term no-op is uncommitted).
struct ResBool {
  bool ok;
};

struct ResVal {
  std::optional<std::string> val;
};

struct ResNotLeader {
  int64_t hint;
};

struct ResNotReady {};

struct ResLeader {
  int64_t leader_id;
};

struct ResState {
  std::optional<RaftNodeState> st;
};

struct ResVoters {
  std::vector<int64_t> voters;
};

struct ResStats {
  int64_t forwarded;
  int64_t dropped;
  int64_t duplicated;
  int64_t reordered;
};

using RaftResult = std::variant<ResBool, ResVal, ResNotLeader, ResNotReady, ResLeader, ResState, ResVoters, ResStats>;

/// Reply messages delivered to client actors; every RaftReply carries its request reference.
struct RaftRefReply {
  int64_t ref;
};

struct RaftReply {
  int64_t ref;
  RaftResult res;
};

using RaftReplyControl = std::variant<RaftRefReply, RaftReply>;

using RaftReplyMsg = AlVal /* RaftReplyControl | std::pair<AlSym, int64_t> */;

/// Raft peer-to-peer RPCs and replies; rounds let a leader confirm ReadIndex heartbeat quorums.
struct RpcVoteReq {
  int64_t term;
  int64_t last_index;
  int64_t last_term;
};

struct RpcVoteResp {
  int64_t term;
  bool granted;
};

struct RpcAppendReq {
  int64_t term;
  int64_t prev_index;
  int64_t prev_term;
  std::vector<RaftLogEntry> entries;
  int64_t leader_commit;
  int64_t round;
};

struct RpcAppendResp {
  int64_t term;
  bool success;
  int64_t match_idx;
  int64_t round;
};

struct RpcSnapReq {
  int64_t term;
  int64_t last_index;
  int64_t last_term;
  std::unordered_map<std::string, std::string> kv;
  std::vector<int64_t> voters;
  int64_t round;
};

struct RpcSnapResp {
  int64_t term;
  bool success;
  int64_t last_index;
  int64_t round;
};

using RaftRpc = std::variant<RpcVoteReq, RpcVoteResp, RpcAppendReq, RpcAppendResp, RpcSnapReq, RpcSnapResp>;

/// Client commands accepted by a leader replica.
struct ClientWrite {
  RaftCommand cmd;
};

struct ClientRead {
  std::string key;
};

using RaftClientReq = std::variant<ClientWrite, ClientRead>;

/// Messages accepted by each autonomous replica actor.
struct NodeRpc {
  int64_t from;
  RaftRpc rpc;
};

struct NodeClient {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  RaftClientReq req;
};

struct NodeInspect {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct NodeVoters {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct NodeCompact {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct NodeStoreDone {
  int64_t tok;
  rs::Raftstorereply rep;
};

struct NodeTick {};

struct NodeCrash {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct NodeRestart {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct NodeStop {};

using RaftNodeControl = std::variant<NodeRpc, NodeClient, NodeInspect, NodeVoters, NodeCompact, NodeStoreDone, NodeTick, NodeCrash, NodeRestart, NodeStop>;

/// Both mailbox hops can carry an inline AppendEntries reply unchanged.
using RaftNodeMsg = AlVal /* RaftNodeControl | rw::Packedappend */;

/// The router holds either format during reordering; this wrapper never goes on the wire.
struct TransportRpc {
  RaftRpc rpc;
};

struct TransportPacked {
  rw::Packedappend packed;
};

using RaftTransport = std::variant<TransportRpc, TransportPacked>;

/// Messages accepted by a replica's private heartbeat ticker actor.
struct TickStop {};

using RaftTickMsg = std::variant<TickStop>;

/// Messages accepted by the transport router (peer RPC forwarding, discovery, and test controls).
struct RouterAttach {
  std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes;
};

struct RouterRpc {
  int64_t from;
  int64_t to;
  RaftRpc rpc;
};

struct RouterRole {
  int64_t id;
  int64_t term;
  RaftRole role;
};

struct RouterVoters {
  std::vector<int64_t> voters;
};

struct RouterNewRef {
  AlPid<RaftReplyMsg> reply_to;
};

struct RouterClient {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t target;
  RaftClientReq req;
};

struct RouterInspect {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t id;
};

struct RouterNodeVoters {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t id;
};

struct RouterGetVoters {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct RouterSpawnNode {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t id;
};

struct RouterLeader {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct RouterPartition {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  std::vector<int64_t> group_a;
  std::vector<int64_t> group_b;
};

struct RouterHeal {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct RouterAlive {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t id;
  bool alive;
};

struct RouterSnapshot {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct RouterChaos {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  int64_t drop_every;
  int64_t dup_every;
  int64_t reorder_every;
};

struct RouterStats {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

struct RouterStoreDone {
  int64_t tok;
  bool ok;
};

struct RouterStop {
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

using RaftRouterControl = std::variant<RouterAttach, RouterRpc, RouterRole, RouterVoters, RouterNewRef, RouterClient, RouterInspect, RouterNodeVoters, RouterGetVoters, RouterSpawnNode, RouterLeader, RouterPartition, RouterHeal, RouterAlive, RouterSnapshot, RouterChaos, RouterStats, RouterStoreDone, RouterStop>;

/// Packed replies carry the two routing ids alongside the reply itself.
using RaftRouterMsg = AlVal /* RaftRouterControl | rw::Packedappend */;

/// Opaque handle to a running Raft transport router and its replica actors.
struct RaftCluster {
  int64_t size;
  AlPid<RaftRouterMsg> router;
};

[[nodiscard]] inline RaftCluster make_raftcluster(int64_t size, AlPid<RaftRouterMsg> router) {
  return RaftCluster{std::move(size), std::move(router)};
}

/// A leader-side client write waiting for its log index to commit in the recorded term.
struct RaftPendWrite {
  int64_t term;
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
};

[[nodiscard]] inline RaftPendWrite make_raftpendwrite(int64_t term, AlPid<RaftReplyMsg> reply_to, int64_t ref) {
  return RaftPendWrite{std::move(term), std::move(reply_to), std::move(ref)};
}

/// A leader-side ReadIndex read waiting for a heartbeat quorum acknowledging round or later.
struct RaftPendRead {
  int64_t round;
  AlPid<RaftReplyMsg> reply_to;
  int64_t ref;
  std::string key;
};

[[nodiscard]] inline RaftPendRead make_raftpendread(int64_t round, AlPid<RaftReplyMsg> reply_to, int64_t ref, std::string key) {
  return RaftPendRead{std::move(round), std::move(reply_to), std::move(ref), std::move(key)};
}

/// Actor-private runtime of one replica: Raft state, dynamic voters, storage handle, and pending calls.
struct RaftNodeRt {
  RaftNodeState st;
  int64_t n;
  AlPid<RaftRouterMsg> router;
  std::unordered_map<int64_t, bool> votes;
  int64_t leader_hint;
  int64_t round;
  std::unordered_map<int64_t, int64_t> acked;
  std::unordered_map<int64_t, RaftPendWrite> pend_w;
  std::vector<RaftPendRead> pend_r;
  bool down;
  int64_t idle;
  int64_t leader_idle;
  std::optional<AlPid<RaftTickMsg>> ticker;
  std::vector<int64_t> voters;
  std::vector<int64_t> snap_voters;
  int64_t config_index;
  std::optional<AlPid<rs::Raftstoremsg>> store;
  int64_t store_seq;
};

[[nodiscard]] inline RaftNodeRt make_raftnodert(RaftNodeState st, int64_t n, AlPid<RaftRouterMsg> router, std::unordered_map<int64_t, bool> votes, int64_t leader_hint, int64_t round, std::unordered_map<int64_t, int64_t> acked, std::unordered_map<int64_t, RaftPendWrite> pend_w, std::vector<RaftPendRead> pend_r, bool down, int64_t idle, int64_t leader_idle, std::optional<AlPid<RaftTickMsg>> ticker, std::vector<int64_t> voters, std::vector<int64_t> snap_voters, int64_t config_index, std::optional<AlPid<rs::Raftstoremsg>> store, int64_t store_seq) {
  return RaftNodeRt{std::move(st), std::move(n), std::move(router), std::move(votes), std::move(leader_hint), std::move(round), std::move(acked), std::move(pend_w), std::move(pend_r), std::move(down), std::move(idle), std::move(leader_idle), std::move(ticker), std::move(voters), std::move(snap_voters), std::move(config_index), std::move(store), std::move(store_seq)};
}

/// Transport router state: replica pids, dynamic voters, immutable init-voters, liveness, discovery, storage, chaos.
struct RaftRouterSt {
  int64_t n;
  std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes;
  std::vector<int64_t> voters;
  std::vector<int64_t> init_voters;
  std::optional<AlPid<rs::Raftstoremsg>> store;
  std::unordered_map<int64_t, int64_t> groups;
  std::unordered_map<int64_t, bool> alive;
  std::unordered_map<int64_t, int64_t> terms;
  std::unordered_map<int64_t, RaftRole> roles;
  int64_t cached_leader;
  int64_t next_ref;
  int64_t drop_every;
  int64_t dup_every;
  int64_t reorder_every;
  int64_t counter_offset;
  int64_t held_from;
  int64_t held_to;
  std::optional<RaftTransport> held;
  int64_t stat_fwd;
  int64_t stat_drop;
  int64_t stat_dup;
  int64_t stat_reord;
};

[[nodiscard]] inline RaftRouterSt make_raftrouterst(int64_t n, std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes, std::vector<int64_t> voters, std::vector<int64_t> init_voters, std::optional<AlPid<rs::Raftstoremsg>> store, std::unordered_map<int64_t, int64_t> groups, std::unordered_map<int64_t, bool> alive, std::unordered_map<int64_t, int64_t> terms, std::unordered_map<int64_t, RaftRole> roles, int64_t cached_leader, int64_t next_ref, int64_t drop_every, int64_t dup_every, int64_t reorder_every, int64_t counter_offset, int64_t held_from, int64_t held_to, std::optional<RaftTransport> held, int64_t stat_fwd, int64_t stat_drop, int64_t stat_dup, int64_t stat_reord) {
  return RaftRouterSt{std::move(n), std::move(nodes), std::move(voters), std::move(init_voters), std::move(store), std::move(groups), std::move(alive), std::move(terms), std::move(roles), std::move(cached_leader), std::move(next_ref), std::move(drop_every), std::move(dup_every), std::move(reorder_every), std::move(counter_offset), std::move(held_from), std::move(held_to), std::move(held), std::move(stat_fwd), std::move(stat_drop), std::move(stat_dup), std::move(stat_reord)};
}

struct RaftLogEntry;
struct RaftNodeState;
struct RaftCluster;
struct RaftPendWrite;
struct RaftPendRead;
struct RaftNodeRt;
struct RaftRouterSt;
[[nodiscard]] RaftNodeState advance_commit_voters(RaftNodeState st, std::vector<int64_t> vs, int64_t start_idx);
[[nodiscard]] RaftNodeState become_leader_voters(RaftNodeState st, std::vector<int64_t> vs);
[[nodiscard]] RaftNodeState append_reply_voters(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t match_idx, std::vector<int64_t> vs);
[[nodiscard]] RaftNodeState snapshot_reply_voters(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t snap_index, std::vector<int64_t> vs);
[[nodiscard]] int64_t count_acked_voters(std::vector<int64_t> vs, int64_t self_id, std::unordered_map<int64_t, int64_t> acked, int64_t round, int64_t acc);
[[nodiscard]] AlSym node_loop(RaftNodeRt rt);
[[nodiscard]] std::unordered_map<int64_t, bool> alive_all(int64_t id, int64_t n, std::unordered_map<int64_t, bool> acc);
[[nodiscard]] bool sleep_ms(int64_t ms);
[[nodiscard]] int64_t raft_await_leader(RaftCluster cluster, int64_t timeout_ms);

/// Thread a struct through a sequence of (setter-fn value) updates in left-to-right order.
// macro
[[nodiscard]] AlVal set_st(auto st, const std::vector<AlVal>& updates) {
  const auto go = [=](auto self, auto acc, auto us) -> AlVal {
    if (al_is_null(us)) {
      return acc;
    } else {
      return self(
        self,
        al_list(al_head(al_head(us)), acc, al_head(al_tail(al_head(us)))),
        al_tail(us)
      );
    }
  };
  return go(go, st, updates);
}

/// Emit a correlated router control RPC allocating ref via new-ref and awaiting reply up to 2000 ms.
// macro
[[nodiscard]] AlVal rcall(auto cluster, auto msg_ctor, const std::vector<AlVal>& args) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("__ref"), al_list(al_sym("new-ref"), cluster))),
    al_list(
      al_sym("router-call"),
      cluster,
      al_sym("__ref"),
      al_cons(msg_ctor, al_cons(sexp(al_sym("self")), al_cons(al_sym("__ref"), args))),
      int64_t{2000}
    )
  );
}

/// Emit a correlated router RPC and extract one RaftResult variant, returning default on nil or mismatch.
// macro
[[nodiscard]] AlVal rcall_as(auto cluster, auto msg_ctor, auto args, auto default_, auto pat, auto expr) {
  return al_list(
    al_sym("let"),
    al_list(
      al_list(
        al_sym("__res"),
        al_cons(al_sym("rcall"), al_cons(cluster, al_cons(msg_ctor, args)))
      )
    ),
    al_list(
      al_sym("if"),
      sexp(al_sym("null"), al_sym("__res")),
      default_,
      al_list(
        al_sym("match"),
        al_sym("__res"),
        al_list(pat, expr),
        al_list(al_sym("_"), default_)
      )
    )
  );
}

/// Deterministic staggered election timeout in ticks (6..6+2(n-1) in-memory, 10..10+4(n-1) persistent), rotated by term.
/// so replicas rarely split votes.
// local
[[nodiscard]] int64_t election_ticks(RaftNodeState st, int64_t n, bool has_store) {
  const auto slots = ((n > int64_t{0}) ? n : int64_t{1});
  const auto r0 = al_mod((st.id & int64_t{1152921504606846975LL}), slots);
  const auto r1 = al_mod((st.term & int64_t{1152921504606846975LL}), slots);
  return al_fx_add(rw::min_election_ticks_for(has_store), al_fx_mul(rw::election_stagger_for(has_store), al_mod(al_fx_add(r0, al_fx_mul(int64_t{3}, r1)), slots)));
}

/// Return true when votes form a strict majority of total replicas without 61-bit multiply overflow.
[[nodiscard]] bool raft_majority(int64_t votes, int64_t total) {
  return ((total > int64_t{0}) && (votes > al_fx_div(total, int64_t{2})));
}

/// Compare candidate and voter log tails using Raft's term-first ordering.
[[nodiscard]] bool raft_log_up_to_date(int64_t candidate_term, int64_t candidate_index, int64_t voter_term, int64_t voter_index) {
  return ((candidate_term > voter_term) ||
    ((candidate_term == voter_term) && (candidate_index >= voter_index)));
}

/// Return the term at an absolute index honoring the snapshot boundary, or -1 when absent.
[[nodiscard]] int64_t raft_term_at(RaftNodeState st, int64_t index) {
  const auto snap = st.snapshot_index;
  if (index < snap) {
    return int64_t{-1};
  } else if (index == snap) {
    return st.snapshot_term;
  } else if (index > st.last_index) {
    return int64_t{-1};
  } else if (index == st.last_index) {
    return st.last_term;
  } else {
    const auto entry = al_map_get_or(st.log, index, nullptr);
    if (al_is_null(entry)) {
      return int64_t{-1};
    } else {
      return entry.term;
    }
  }
}

/// Count entries retained after the snapshot boundary.
[[nodiscard]] int64_t raft_log_length(RaftNodeState st) {
  return al_fx_sub(st.last_index, st.snapshot_index);
}

/// Collect retained entries with indices in [from, to] into a chronological list (wrap-safe).
// local
[[nodiscard]] std::vector<RaftLogEntry> log_range(std::unordered_map<int64_t, RaftLogEntry> m, int64_t from, int64_t to, std::vector<RaftLogEntry> acc) {
  if (to < from) {
    return acc;
  } else {
    const auto e = al_map_get_or(m, to, nullptr);
    const auto acc1 = al_if(al_is_null(e), [&]() { return acc; }, [&]() { return al_cons(e, acc); });
    if (to == from) {
      return acc1;
    } else {
      return log_range(m, from, al_fx_sub(to, int64_t{1}), acc1);
    }
  }
}

/// Return every retained entry of a replica as a chronological list (tests and inspection).
[[nodiscard]] std::vector<RaftLogEntry> raft_log_entries(RaftNodeState st) {
  const auto snap = st.snapshot_index;
  const auto last = st.last_index;
  if (last <= snap) {
    return {};
  } else {
    return log_range(st.log, al_fx_add(snap, int64_t{1}), last, {});
  }
}

/// Copy retained entries in [from, to] into a fresh indexed map (wrap-safe at 2^60 - 1).
// local
[[nodiscard]] std::unordered_map<int64_t, RaftLogEntry> log_copy_range(std::unordered_map<int64_t, RaftLogEntry> src, int64_t from, int64_t to, std::unordered_map<int64_t, RaftLogEntry> acc) {
  if (from > to) {
    return acc;
  } else {
    const auto acc1 = al_if(al_has(src, from), [&]() { return al_put(acc, from, al_get(src, from)); }, [&]() { return acc; });
    if (from == to) {
      return acc1;
    } else {
      return log_copy_range(src, al_fx_add(from, int64_t{1}), to, acc1);
    }
  }
}

/// Remove every entry with index in [from, to] from the indexed log (wrap-safe at 2^60 - 1).
// local
[[nodiscard]] std::unordered_map<int64_t, RaftLogEntry> log_drop_range(std::unordered_map<int64_t, RaftLogEntry> m, int64_t from, int64_t to) {
  if (from > to) {
    return m;
  } else {
    const auto m1 = al_if(al_has(m, from), [&]() { return al_del(m, from); }, [&]() { return m; });
    if (from == to) {
      return m1;
    } else {
      return log_drop_range(m1, al_fx_add(from, int64_t{1}), to);
    }
  }
}

/// Change the indexed log and its cached tail together, allocating just one state record.
// local
[[nodiscard]] RaftNodeState st_with_log_tail(RaftNodeState st, std::unordered_map<int64_t, RaftLogEntry> log, int64_t idx, int64_t term) {
  return make_raftnodestate(
    st.id,
    st.term,
    st.role,
    st.voted_for,
    log,
    idx,
    term,
    st.commit_index,
    st.last_applied,
    st.snapshot_index,
    st.snapshot_term,
    st.snapshot_kv,
    st.kv,
    st.next_index,
    st.match_index,
    st.alive
  );
}

/// Append one entry at last-index + 1 in O(log n), updating the cached tail index and term.
// local
[[nodiscard]] RaftNodeState st_append(RaftNodeState st, RaftLogEntry e) {
  const auto idx = e.index;
  return st_with_log_tail(st, al_put(st.log, idx, e), idx, e.term);
}

/// Drop every entry after keep-index (conflict truncation), recomputing the cached tail.
// local
[[nodiscard]] RaftNodeState st_truncate_after(RaftNodeState st, int64_t keep_index) {
  return st_with_log_tail(
    st,
    log_drop_range(st.log, al_fx_add(keep_index, int64_t{1}), st.last_index),
    keep_index,
    raft_term_at(st, keep_index)
  );
}

/// Insert chronological entries into an indexed log map.
// local
[[nodiscard]] std::unordered_map<int64_t, RaftLogEntry> log_index_list(std::vector<RaftLogEntry> entries, std::unordered_map<int64_t, RaftLogEntry> acc) {
  if (al_list_empty(entries)) {
    return acc;
  } else {
    return log_index_list(al_tail(entries), al_put(acc, al_head(entries).index, al_head(entries)));
  }
}

/// Return the last entry of a chronological list, or nil when empty.
// local
[[nodiscard]] std::optional<RaftLogEntry> list_last_entry(std::vector<RaftLogEntry> entries) {
  if (al_list_empty(entries)) {
    return std::nullopt;
  } else if (al_list_empty(al_tail(entries))) {
    return al_head(entries);
  } else {
    return list_last_entry(al_tail(entries));
  }
}

/// Narrow a caller-supplied role symbol for the typed API, aborting on unknown roles.
[[nodiscard]] RaftRole raft_role_of(AlSym role) {
  const auto xar_case_k = role;
  if (al_equal(xar_case_k, al_sym("follower"))) {
    return al_sym("follower");
  } else if (al_equal(xar_case_k, al_sym("candidate"))) {
    return al_sym("candidate");
  } else if (al_equal(xar_case_k, al_sym("leader"))) {
    return al_sym("leader");
  } else {
    throw std::runtime_error(al_str(al_cat("raft: unknown role: ", al_str(role))));
  }
}

/// Build a replica from a chronological entry list and validate the caller's role symbol.
[[nodiscard]] RaftNodeState raft_make_node(int64_t id, int64_t term, AlSym role0, std::optional<int64_t> voted_for, std::vector<RaftLogEntry> entries, int64_t commit_index, int64_t snap_idx, int64_t snap_term) {
  const auto role = raft_role_of(role0);
  const auto last = list_last_entry(entries);
  const auto last_index = al_if(al_is_null(last), [&]() { return snap_idx; }, [&]() { return last.index; });
  const auto last_term = al_if(al_is_null(last), [&]() { return snap_term; }, [&]() { return last.term; });
  return make_raftnodestate(
    id,
    term,
    role,
    voted_for,
    log_index_list(entries, {}),
    last_index,
    last_term,
    commit_index,
    snap_idx,
    snap_idx,
    snap_term,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    true
  );
}

/// Update term, step down to follower, and clear voted-for when rpc-term exceeds current term.
// local
[[nodiscard]] RaftNodeState step_down_if_higher(RaftNodeState st, int64_t rpc_term) {
  if (rpc_term > st.term) {
    return set_st(
      st,
      raftnodestate_with_term(rpc_term),
      raftnodestate_with_role(al_sym("follower")),
      raftnodestate_with_voted_for(nullptr)
    );
  } else {
    return st;
  }
}

/// Transition a replica to follower in its current term without clearing voted-for.
// local
[[nodiscard]] RaftNodeState become_follower(RaftNodeState st) {
  if (al_eq(st.role, al_sym("follower"))) {
    return st;
  } else {
    return raftnodestate_with_role(st, al_sym("follower"));
  }
}

/// Apply one replicated key/value command atomically, returning updated map and CAS status.
// local
[[nodiscard]] std::pair<std::unordered_map<std::string, std::string>, bool> apply_command_res(std::unordered_map<std::string, std::string> kv, RaftCommand cmd) {
  const auto tag = al_at_c<0>(cmd);
  const auto key = al_at_c<1>(cmd);
  if (al_eq(tag, al_sym("put"))) {
    return std::pair<std::unordered_map<std::string, std::string>, bool>{al_put(kv, key, al_at_c<2>(cmd)), true};
  } else if (al_eq(tag, al_sym("del"))) {
    return std::pair<std::unordered_map<std::string, std::string>, bool>{al_if(al_has(kv, key), [&]() { return al_del(kv, key); }, [&]() { return kv; }), true};
  } else if (al_eq(tag, al_sym("cas"))) {
    if (al_has(kv, key) && al_equal(al_get(kv, key), al_at_c<2>(cmd))) {
      return std::pair<std::unordered_map<std::string, std::string>, bool>{al_put(kv, key, al_at_c<3>(cmd)), true};
    } else {
      return std::pair<std::unordered_map<std::string, std::string>, bool>{kv, nullptr};
    }
  } else {
    return std::pair<std::unordered_map<std::string, std::string>, bool>{kv, true};
  }
}

/// Advance the application cursor and its KV image in one state allocation.
// local
[[nodiscard]] RaftNodeState st_with_applied(RaftNodeState st, int64_t idx, std::unordered_map<std::string, std::string> kv) {
  return make_raftnodestate(
    st.id,
    st.term,
    st.role,
    st.voted_for,
    st.log,
    st.last_index,
    st.last_term,
    st.commit_index,
    idx,
    st.snapshot_index,
    st.snapshot_term,
    st.snapshot_kv,
    kv,
    st.next_index,
    st.match_index,
    st.alive
  );
}

/// Apply entries in (last-applied, commit-index] one at a time, collecting (index . result) pairs if needed.
// local
[[nodiscard]] std::pair<RaftNodeState, std::vector<std::pair<int64_t, bool>>> apply_collect(RaftNodeState st, bool collect, std::vector<std::pair<int64_t, bool>> results) {
  const auto idx = al_fx_add(st.last_applied, int64_t{1});
  const auto e = al_if((idx <= st.commit_index), [&]() { return al_get(st.log, idx); }, [&]() { return nullptr; });
  if (al_is_null(e)) {
    return std::pair<RaftNodeState, std::vector<std::pair<int64_t, bool>>>{st, results};
  } else {
    const auto res = apply_command_res(st.kv, e.cmd);
    return apply_collect(
      st_with_applied(st, idx, al_head(res)),
      collect,
      al_if(collect, [&]() { return al_cons(al_cons(idx, al_tail(res)), results); }, [&]() { return results; })
    );
  }
}

/// Advance last-applied up to commit-index, applying newly committed entries to kv.
[[nodiscard]] RaftNodeState raft_apply_committed(RaftNodeState st) {
  return al_head(apply_collect(st, false, {}));
}

/// Evaluate RequestVote without effects, enforcing term, single-vote, bounds, and log freshness rules.
[[nodiscard]] std::pair<RaftNodeState, bool> raft_request_vote(RaftNodeState st, int64_t candidate, int64_t term, int64_t last_term, int64_t last_index) {
  if ((term < st.term) ||
    (term < int64_t{0}) ||
    (term >= int64_t{1152921504606846974LL}) ||
    (candidate < int64_t{0}) ||
    (last_term < int64_t{0}) ||
    (last_term > term) ||
    (last_index < int64_t{0}) ||
    (last_index >= int64_t{1152921504606846974LL})) {
    return std::pair<RaftNodeState, bool>{st, nullptr};
  } else {
    const auto st1 = step_down_if_higher(st, term);
    const auto vf = st1.voted_for;
    const auto vote_ok = (al_is_null(vf) || (vf == candidate));
    const auto log_ok = raft_log_up_to_date(last_term, last_index, st1.last_term, st1.last_index);
    const auto grant = al_and(vote_ok, [&]() -> AlVal { return log_ok; });
    if (al_truthy(grant)) {
      const auto voted = raftnodestate_with_voted_for(st1, candidate);
      return std::pair<RaftNodeState, bool>{al_if((candidate == st1.id), [&]() { return voted; }, [&]() { return become_follower(voted); }), true};
    } else {
      return std::pair<RaftNodeState, bool>{st1, nullptr};
    }
  }
}

/// Process RequestVoteReply: ignore out-of-range terms, step down on higher term, else count vote.
[[nodiscard]] std::pair<RaftNodeState, bool> raft_handle_vote_reply(RaftNodeState st, int64_t reply_term, bool granted) {
  if (reply_term >= int64_t{1152921504606846974LL}) {
    return std::pair<RaftNodeState, bool>{st, nullptr};
  } else if (reply_term > st.term) {
    return std::pair<RaftNodeState, bool>{step_down_if_higher(st, reply_term), nullptr};
  } else {
    return std::pair<RaftNodeState, bool>{st, al_and(
      granted,
      [&]() -> AlVal {
        return (al_eq(st.role, al_sym("candidate")) && (reply_term == st.term));
      }
    )};
  }
}

/// Append a client command at last-index + 1 in the leader's current term (O(log n), wrap-safe).
[[nodiscard]] RaftNodeState raft_client_append(RaftNodeState st, RaftCommand cmd) {
  if (st.last_index >= int64_t{1152921504606846973LL}) {
    return st;
  } else {
    const auto idx = al_fx_add(st.last_index, int64_t{1});
    const auto id = st.id;
    const auto st1 = st_append(st, make_raftlogentry(st.term, idx, cmd));
    return raftnodestate_with_match_index(
      raftnodestate_with_next_index(
        st1,
        al_put(st1.next_index, id, al_fx_add(idx, int64_t{1}))
      ),
      al_put(st1.match_index, id, idx)
    );
  }
}

/// Promote a candidate: reset peer progress and append the current-term no-op entry so the
/// new leader commits an entry of its own term (Raft section 8; required by ReadIndex).
[[nodiscard]] RaftNodeState raft_become_leader(RaftNodeState st, int64_t n) {
  return become_leader_voters(st, rs::voters_init(n));
}

/// Single-pass contiguity check + conflict-only merge + entry count; returns (cons merged last-new)
/// or nil if entries are non-contiguous, carry non-monotonic or invalid terms, or conflict with committed/snapshot state.
// local
[[nodiscard]] std::optional<std::pair<RaftNodeState, int64_t>> merge_contiguous(RaftNodeState st, std::vector<RaftLogEntry> entries, int64_t expected_index, int64_t rpc_term, int64_t prev_term) {
  if (al_list_empty(entries)) {
    return al_cons(st, al_fx_sub(expected_index, int64_t{1}));
  } else {
    const auto e = al_head(entries);
    const auto i = e.index;
    const auto et = e.term;
    if ((!(i == expected_index)) ||
      (et < int64_t{0}) ||
      (expected_index >= int64_t{1152921504606846974LL})) {
      return std::nullopt;
    } else {
      const auto snap = st.snapshot_index;
      const auto last = st.last_index;
      const auto next_exp = al_fx_add(expected_index, int64_t{1});
      if (i < snap) {
        return merge_contiguous(st, al_tail(entries), next_exp, rpc_term, prev_term);
      } else if ((et > rpc_term) || (et < prev_term)) {
        return std::nullopt;
      } else if (i == snap) {
        if (et == st.snapshot_term) {
          return merge_contiguous(st, al_tail(entries), next_exp, rpc_term, et);
        } else {
          return std::nullopt;
        }
      } else if (i > al_fx_add(last, int64_t{1})) {
        return std::nullopt;
      } else if (i == al_fx_add(last, int64_t{1})) {
        return merge_contiguous(st_append(st, e), al_tail(entries), next_exp, rpc_term, et);
      } else if (raft_term_at(st, i) == et) {
        return merge_contiguous(st, al_tail(entries), next_exp, rpc_term, et);
      } else if (i <= st.commit_index) {
        return std::nullopt;
      } else {
        return merge_contiguous(
          st_append(st_truncate_after(st, al_fx_sub(i, int64_t{1})), e),
          al_tail(entries),
          next_exp,
          rpc_term,
          et
        );
      }
    }
  }
}

/// Evaluate AppendEntries: term monotonicity, prev-index/prev-term match, conflict-only
/// truncation, and a monotonic commit-index bounded by the last new entry, then apply.
[[nodiscard]] std::pair<RaftNodeState, bool> raft_append_entries(RaftNodeState st, int64_t term, int64_t prev_index, int64_t prev_term, std::vector<RaftLogEntry> entries, int64_t leader_commit) {
  if ((term < st.term) || (term >= int64_t{1152921504606846974LL})) {
    return std::pair<RaftNodeState, bool>{st, nullptr};
  } else {
    const auto st1 = become_follower(step_down_if_higher(st, term));
    if ((prev_index < int64_t{0}) ||
      (prev_index >= int64_t{1152921504606846974LL}) ||
      (prev_term < int64_t{0}) ||
      (prev_term > term) ||
      (prev_index > st1.last_index)) {
      return std::pair<RaftNodeState, bool>{st1, nullptr};
    } else if ((prev_index >= st1.snapshot_index) && (!(raft_term_at(st1, prev_index) == prev_term))) {
      return std::pair<RaftNodeState, bool>{st1, nullptr};
    } else {
      const auto res = merge_contiguous(st1, entries, al_fx_add(prev_index, int64_t{1}), term, prev_term);
      if (al_is_null(res)) {
        return std::pair<RaftNodeState, bool>{st1, nullptr};
      } else {
        const auto merged = al_head(res);
        const auto last_new = al_tail(res);
        const auto old_commit = merged.commit_index;
        const auto cand = al_if((leader_commit < last_new), [&]() { return leader_commit; }, [&]() { return last_new; });
        const auto new_commit = al_if((cand > old_commit), [&]() { return cand; }, [&]() { return old_commit; });
        const auto st2 = al_if((new_commit > old_commit), [&]() { return raftnodestate_with_commit_index(merged, new_commit); }, [&]() { return merged; });
        return std::pair<RaftNodeState, bool>{al_if((new_commit > st2.last_applied), [&]() { return raft_apply_committed(st2); }, [&]() { return st2; }), true};
      }
    }
  }
}

/// Advance leader commit-index strictly under Raft's Figure 8 rule and apply committed entries.
[[nodiscard]] RaftNodeState raft_advance_commit(RaftNodeState st, int64_t n) {
  return raft_apply_committed(advance_commit_voters(st, rs::voters_init(n), st.last_index));
}

/// Handle AppendEntriesReply on a leader and apply any newly committed entries.
[[nodiscard]] RaftNodeState raft_handle_append_reply(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t match_idx, int64_t cluster_size) {
  return raft_apply_committed(
    append_reply_voters(
      st,
      peer,
      reply_term,
      success,
      match_idx,
      rs::voters_init(cluster_size)
    )
  );
}

/// Evaluate InstallSnapshot: enforce term monotonicity and bounds, ignore stale snapshots, and
/// retain the log suffix only when the snapshot's last entry matches the local log.
[[nodiscard]] std::pair<RaftNodeState, bool> raft_install_snapshot(RaftNodeState st, int64_t term, int64_t last_included_index, int64_t last_included_term, std::unordered_map<std::string, std::string> snap_kv) {
  if ((term < st.term) ||
    (term >= int64_t{1152921504606846974LL}) ||
    (last_included_index <= int64_t{0}) ||
    (last_included_index >= int64_t{1152921504606846974LL}) ||
    (last_included_term < int64_t{0}) ||
    (last_included_term > term)) {
    return std::pair<RaftNodeState, bool>{st, nullptr};
  } else {
    const auto st1 = become_follower(step_down_if_higher(st, term));
    if ((last_included_index <= st1.commit_index) || (last_included_index <= st1.snapshot_index)) {
      return std::pair<RaftNodeState, bool>{st1, true};
    } else {
      const auto same_entry = (raft_term_at(st1, last_included_index) == last_included_term);
      const auto new_log = [&]() -> AlVal {
        if (al_truthy(same_entry)) {
          if (last_included_index == st1.last_index) {
            return AlMap{};
          } else {
            return log_drop_range(st1.log, al_fx_add(st1.snapshot_index, int64_t{1}), last_included_index);
          }
        } else {
          return AlMap{};
        }
      }();
      const auto last_index = al_if(al_truthy(same_entry), [&]() { return st1.last_index; }, [&]() { return last_included_index; });
      const auto last_term = al_if(al_truthy(same_entry), [&]() { return st1.last_term; }, [&]() { return last_included_term; });
      return std::pair<RaftNodeState, bool>{make_raftnodestate(
        st1.id,
        st1.term,
        al_sym("follower"),
        st1.voted_for,
        new_log,
        last_index,
        last_term,
        last_included_index,
        last_included_index,
        last_included_index,
        last_included_term,
        snap_kv,
        snap_kv,
        st1.next_index,
        st1.match_index,
        st1.alive
      ), true};
    }
  }
}

/// Handle InstallSnapshotReply on a leader, ignoring failed installs, and apply commits.
[[nodiscard]] RaftNodeState raft_handle_snapshot_reply(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t snap_index, int64_t cluster_size) {
  return raft_apply_committed(
    snapshot_reply_voters(
      st,
      peer,
      reply_term,
      success,
      snap_index,
      rs::voters_init(cluster_size)
    )
  );
}

/// Compact applied entries up to last-applied into a snapshot, preserving the unapplied suffix.
/// O(1) when all retained entries are compacted, or O(min(prefix, suffix)) otherwise.
[[nodiscard]] RaftNodeState raft_compact_log(RaftNodeState st) {
  const auto st1 = al_if((st.commit_index > st.last_applied), [&]() { return raft_apply_committed(st); }, [&]() { return st; });
  const auto idx = st1.last_applied;
  const auto snap = st1.snapshot_index;
  const auto tm = raft_term_at(st1, idx);
  if ((idx <= snap) || (tm < int64_t{0})) {
    return st1;
  } else {
    const auto last = st1.last_index;
    const auto new_log = [&]() -> AlVal {
      if (idx == last) {
        return AlMap{};
      } else if (al_fx_sub(last, idx) < al_fx_sub(idx, snap)) {
        return log_copy_range(st1.log, al_fx_add(idx, int64_t{1}), last, {});
      } else {
        return log_drop_range(st1.log, al_fx_add(snap, int64_t{1}), idx);
      }
    }();
    return raftnodestate_with_snapshot_kv(
      raftnodestate_with_snapshot_term(
        raftnodestate_with_snapshot_index(raftnodestate_with_log(st1, new_log), idx),
        tm
      ),
      st1.kv
    );
  }
}

/// ReadIndex gate (Raft section 6.4): a leader may serve reads only after committing an entry
/// from its current term, so its commit-index covers every previously committed write.
[[nodiscard]] bool raft_read_ready(RaftNodeState st) {
  return (al_eq(st.role, al_sym("leader")) && (raft_term_at(st, st.commit_index) == st.term));
}

/// True when command cmd is a Raft §6 membership configuration entry.
// local
[[nodiscard]] bool config_cmd_p(RaftCommand cmd) {
  const auto tag = al_at_c<0>(cmd);
  return (al_eq(tag, al_sym("cfg-add")) || al_eq(tag, al_sym("cfg-rem")));
}

/// Apply one config entry to voter list vs.
// local
[[nodiscard]] std::vector<int64_t> apply_cfg_cmd(std::vector<int64_t> vs, RaftCommand cmd) {
  const auto tag = al_at_c<0>(cmd);
  const auto nid = rs::parse_node_id(al_at_c<1>(cmd));
  if (nid < int64_t{0}) {
    return vs;
  } else if (al_eq(tag, al_sym("cfg-add"))) {
    return rs::voters_add(vs, nid);
  } else if (al_eq(tag, al_sym("cfg-rem"))) {
    return rs::voters_rem(vs, nid);
  } else {
    return vs;
  }
}

/// Replay configuration changes in chronological order, retaining the latest config index.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, int64_t> replay_config(std::vector<RaftLogEntry> es, std::vector<int64_t> vs, int64_t cidx) {
  if (al_list_empty(es)) {
    return std::pair<std::vector<int64_t>, int64_t>{vs, cidx};
  } else {
    const auto e = al_head(es);
    const auto cmd = e.cmd;
    if (config_cmd_p(cmd)) {
      return replay_config(al_tail(es), apply_cfg_cmd(vs, cmd), e.index);
    } else {
      return replay_config(al_tail(es), vs, cidx);
    }
  }
}

/// Recompute active voters and latest config index from snapshot voters and retained log.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, int64_t> recompute_config(std::vector<int64_t> snap_voters, RaftNodeState st) {
  return replay_config(raft_log_entries(st), snap_voters, int64_t{0});
}

/// Convert RaftLogEntry list into WalEntry list for disk persistence.
// local
[[nodiscard]] std::vector<rs::Walentry> entries_to_wal(std::vector<RaftLogEntry> es, std::vector<rs::Walentry> acc) {
  if (al_list_empty(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto c = e.cmd;
    return entries_to_wal(
      al_tail(es),
      al_cons(rs::make_walentry(
        e.term,
        e.index,
        al_at_c<0>(c),
        al_at_c<1>(c),
        al_at_c<2>(c),
        al_at_c<3>(c)
      ), acc)
    );
  }
}

/// Convert recovered WalEntry list into RaftLogEntry list.
// local
[[nodiscard]] std::vector<RaftLogEntry> wal_to_entries(std::vector<rs::Walentry> es, std::vector<RaftLogEntry> acc) {
  if (al_list_empty(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    return wal_to_entries(
      al_tail(es),
      al_cons(make_raftlogentry(
        rs::walentry_term(e),
        rs::walentry_index(e),
        std::vector<AlVal>{
          rs::walentry_tag(e),
          rs::walentry_key(e),
          rs::walentry_v1(e),
          rs::walentry_v2(e),
        }
      ), acc)
    );
  }
}

/// One-shot proxy awaiting one RaftStoreReply and delivering it to a replica actor mailbox.
// local
// effects: !actors
[[nodiscard]] AlSym store_await_forward(AlPid<RaftNodeMsg> back, int64_t tok) {
  const auto rep = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{10000}); // recv-match
    if (al_is_null(xar_msg)) {
      return rs::storeack(nullptr, "store timeout");
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      const auto r = xar_m;
      return r;
    }
  }();
  (void)(al_send(back, NodeStoreDone{tok, rep}));
  return al_sym("done");
}

/// One-shot proxy for StoreInitNode.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_init(AlPid<rs::Raftstoremsg> store, int64_t nid, std::vector<int64_t> vs, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storeinitnode(nid, vs, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreSaveMeta.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_meta(AlPid<rs::Raftstoremsg> store, int64_t nid, int64_t term, std::optional<int64_t> vf, std::vector<int64_t> vs, std::vector<int64_t> base_vs, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storesavemeta(nid, term, vf, vs, base_vs, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreAppend.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_append(AlPid<rs::Raftstoremsg> store, int64_t nid, std::vector<rs::Walentry> es, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storeappend(nid, es, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreTruncate.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_trunc(AlPid<rs::Raftstoremsg> store, int64_t nid, int64_t keep, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storetruncate(nid, keep, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreSaveSnap.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_snap(AlPid<rs::Raftstoremsg> store, int64_t nid, int64_t term, std::optional<int64_t> vf, std::vector<int64_t> vs, int64_t sidx, int64_t sterm, std::vector<int64_t> svs, std::unordered_map<std::string, std::string> skv, std::vector<rs::Walentry> rem, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storesavesnap(nid, term, vf, vs, sidx, sterm, svs, skv, rem, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreCloseNode.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_close(AlPid<rs::Raftstoremsg> store, int64_t nid, AlPid<RaftNodeMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storeclosenode(nid, al_self())));
  return store_await_forward(back, tok);
}

/// One-shot proxy for StoreShutdown used by the router on cluster stop.
// local
// effects: !actors
[[nodiscard]] AlSym proxy_shutdown(AlPid<rs::Raftstoremsg> store, AlPid<RaftRouterMsg> back, int64_t tok) {
  (void)(al_send(store, rs::storeshutdown(al_self())));
  const auto ok = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (false) {
        return b;
      }
      return nullptr;
    }
  }();
  (void)(al_send(back, RouterStoreDone{tok, al_truthy(ok)}));
  return al_sym("done");
}

/// Discard stale NodeTick messages queued while a replica was blocked on synchronous disk I/O
/// so a slow fsync cannot trigger an immediate burst of election ticks right after returning.
// local
// effects: !actors
[[nodiscard]] bool drain_stale_ticks(int64_t rem) {
  if (rem <= int64_t{0}) {
    return true;
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return true;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<NodeTick>(xar_m)) {
        (void)xar_v;
        return drain_stale_ticks(al_fx_sub(rem, int64_t{1}));
      }
      return false;
    }
  }
}

/// Selectively await the NodeStoreDone reply matching tok without disturbing other mailbox messages.
// local
// effects: !actors
[[nodiscard]] rs::Raftstorereply await_node_store(int64_t tok) {
  const auto rep = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{10000}); // recv-match
    if (al_is_null(xar_msg)) {
      return rs::storeack(nullptr, "store reply timeout");
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<NodeStoreDone>(xar_m)) {
        const auto t0 = xar_v->tok;
        const auto rep = xar_v->rep;
        if (t0 == tok) {
          return rep;
        }
      }
      return nullptr;
    }
  }();
  (void)(drain_stale_ticks(int64_t{256}));
  return rep;
}

/// Extract boolean acknowledgement from a RaftStoreReply (nil on failure or timeout).
// local
[[nodiscard]] bool store_ack_ok(rs::Raftstorereply rep) {
  (void)(rep);
  if (false) {
    return al_truthy(ok);
  }
  return false;
}

/// Persist hard state (term, voted-for, voters, immutable base-voters) synchronously; returns (cons rt ok).
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_meta(RaftNodeRt rt) {
  const auto store = rt.store;
  if (al_is_null(store)) {
    return std::pair<RaftNodeRt, bool>{rt, true};
  } else {
    const auto st = rt.st;
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    (void)(al_spawn(proxy_meta, al_list(store, st.id, st.term, st.voted_for, rt.voters, rt.snap_voters, al_self(), tok)));
    return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok))};
  }
}

/// Persist appended log entries synchronously; returns (cons rt ok).
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_append(RaftNodeRt rt, std::vector<RaftLogEntry> es) {
  const auto store = rt.store;
  if (al_is_null(store) || al_list_empty(es)) {
    return std::pair<RaftNodeRt, bool>{rt, true};
  } else {
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    (void)(al_spawn(proxy_append, al_list(store, rt.st.id, entries_to_wal(es, {}), al_self(), tok)));
    return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok))};
  }
}

/// Persist a conflict truncation record synchronously; returns (cons rt ok).
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_truncate(RaftNodeRt rt, int64_t keep_idx) {
  const auto store = rt.store;
  if (al_is_null(store)) {
    return std::pair<RaftNodeRt, bool>{rt, true};
  } else {
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    (void)(al_spawn(proxy_trunc, al_list(store, rt.st.id, keep_idx, al_self(), tok)));
    return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok))};
  }
}

/// Persist snapshot + compacted WAL atomically; returns (cons rt ok).
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_snap(RaftNodeRt rt) {
  const auto store = rt.store;
  if (al_is_null(store)) {
    return std::pair<RaftNodeRt, bool>{rt, true};
  } else {
    const auto st = rt.st;
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    const auto rem = entries_to_wal(raft_log_entries(st), {});
    (void)(al_spawn(proxy_snap, al_list(
      store,
      st.id,
      st.term,
      st.voted_for,
      rt.voters,
      st.snapshot_index,
      st.snapshot_term,
      rt.snap_voters,
      st.snapshot_kv,
      rem,
      al_self(),
      tok
    )));
    return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, tok), store_ack_ok(await_node_store(tok))};
  }
}

/// Close a replica's WAL descriptor cleanly on crash simulation.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt persist_close(RaftNodeRt rt) {
  const auto store = rt.store;
  if (al_is_null(store)) {
    return rt;
  } else {
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    (void)(al_spawn(proxy_close, al_list(store, rt.st.id, al_self(), tok)));
    (void)(await_node_store(tok));
    return raftnodert_with_store_seq(rt, tok);
  }
}

/// Recover a persistent replica's state from disk via StoreInitNode; uses immutable snap-voters as fallback base.
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_recover(RaftNodeRt rt) {
  const auto store = rt.store;
  if (al_is_null(store)) {
    return std::pair<RaftNodeRt, bool>{rt, true};
  } else {
    const auto st0 = rt.st;
    const auto nid = st0.id;
    const auto tok = al_fx_add(rt.store_seq, int64_t{1});
    const auto rt0 = raftnodert_with_store_seq(rt, tok);
    (void)(al_spawn(proxy_init, al_list(store, nid, rt0.snap_voters, al_self(), tok)));
    (void)(await_node_store(tok));
    if (false) {
      const auto entries = wal_to_entries(rs::raftrecovered_entries(rec), {});
      const auto sidx = rs::raftrecovered_snap_index(rec);
      const auto sterm = rs::raftrecovered_snap_term(rec);
      const auto skv = rs::raftrecovered_snap_kv(rec);
      const auto svs = rs::raftrecovered_snap_voters(rec);
      const auto last = list_last_entry(entries);
      const auto lidx = al_if(al_is_null(last), [&]() { return sidx; }, [&]() { return last.index; });
      const auto lterm = al_if(al_is_null(last), [&]() { return sterm; }, [&]() { return last.term; });
      const auto st1 = make_raftnodestate(
        nid,
        rs::raftrecovered_term(rec),
        al_sym("follower"),
        rs::raftrecovered_voted_for(rec),
        log_index_list(entries, {}),
        lidx,
        lterm,
        sidx,
        sidx,
        sidx,
        sterm,
        skv,
        skv,
        AlMap{},
        AlMap{},
        true
      );
      const auto cfg = recompute_config(svs, st1);
      const auto vs = al_if(al_is_null(al_head(cfg)), [&]() { return rs::raftrecovered_voters(rec); }, [&]() { return al_head(cfg); });
      const auto rt1 = set_st(
        rt0,
        raftnodert_with_st(st1),
        raftnodert_with_voters(vs),
        raftnodert_with_snap_voters(svs),
        raftnodert_with_config_index(al_tail(cfg)),
        raftnodert_with_n(al_len(vs))
      );
      return std::pair<RaftNodeRt, bool>{rt1, true};
    }
    return std::pair<RaftNodeRt, bool>{rt0, nullptr};
  }
}

/// Count voters in vs whose match-index is at least idx (leader counts itself only if in vs).
// local
[[nodiscard]] int64_t count_replicated_voters(std::vector<int64_t> vs, int64_t idx, int64_t leader_id, int64_t leader_last, std::unordered_map<int64_t, int64_t> match_map, int64_t acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto id = al_head(vs);
    const auto mi = al_if((id == leader_id), [&]() { return leader_last; }, [&]() { return al_map_get_or(match_map, id, int64_t{0}); });
    return count_replicated_voters(
      al_tail(vs),
      idx,
      leader_id,
      leader_last,
      match_map,
      al_if((mi >= idx), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Scan current-term entries downward from start-idx for the highest majority-replicated index over vs.
// local
[[nodiscard]] int64_t find_figure8_commit_voters(RaftNodeState st, std::vector<int64_t> vs, int64_t cur_term, int64_t cur_commit, int64_t idx) {
  if (idx <= cur_commit) {
    return cur_commit;
  } else if (!(raft_term_at(st, idx) == cur_term)) {
    return cur_commit;
  } else if (raft_majority(
    count_replicated_voters(vs, idx, st.id, st.last_index, st.match_index, int64_t{0}),
    al_len(vs)
  )) {
    return idx;
  } else {
    return find_figure8_commit_voters(st, vs, cur_term, cur_commit, al_fx_sub(idx, int64_t{1}));
  }
}

/// Raise a leader's commit-index under Figure 8 using dynamic voter set vs.
// local
[[nodiscard]] RaftNodeState advance_commit_voters(RaftNodeState st, std::vector<int64_t> vs, int64_t start_idx) {
  const auto cur_commit = st.commit_index;
  if ((!(al_eq(st.role, al_sym("leader")))) || (start_idx <= cur_commit)) {
    return st;
  } else {
    const auto best = find_figure8_commit_voters(st, vs, st.term, cur_commit, start_idx);
    if (best > cur_commit) {
      return raftnodestate_with_commit_index(st, best);
    } else {
      return st;
    }
  }
}

/// Initialize leader next-index and match-index maps for every voter in vs.
// local
[[nodiscard]] std::pair<std::unordered_map<int64_t, int64_t>, std::unordered_map<int64_t, int64_t>> init_leader_maps_voters(std::vector<int64_t> vs, int64_t next_val, std::unordered_map<int64_t, int64_t> ni, std::unordered_map<int64_t, int64_t> mi) {
  if (al_list_empty(vs)) {
    return std::pair<std::unordered_map<int64_t, int64_t>, std::unordered_map<int64_t, int64_t>>{ni, mi};
  } else {
    return init_leader_maps_voters(
      al_tail(vs),
      next_val,
      al_put(ni, al_head(vs), next_val),
      al_put(mi, al_head(vs), int64_t{0})
    );
  }
}

/// Promote candidate to leader over dynamic voter set vs and append current-term no-op.
// local
[[nodiscard]] RaftNodeState become_leader_voters(RaftNodeState st, std::vector<int64_t> vs) {
  const auto maps = init_leader_maps_voters(vs, al_fx_add(st.last_index, int64_t{1}), {}, {});
  const auto st1 = raftnodestate_with_match_index(
    raftnodestate_with_next_index(
      raftnodestate_with_role(st, al_sym("leader")),
      al_head(maps)
    ),
    al_tail(maps)
  );
  return raft_client_append(st1, std::make_tuple(al_sym("noop"), "", "", ""));
}

/// AppendEntriesReply core using dynamic voter set vs.
// local
[[nodiscard]] RaftNodeState append_reply_voters(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t match_idx, std::vector<int64_t> vs) {
  if (reply_term >= int64_t{1152921504606846974LL}) {
    return st;
  } else if (reply_term > st.term) {
    return step_down_if_higher(st, reply_term);
  } else if ((!(al_eq(st.role, al_sym("leader")))) || (reply_term < st.term)) {
    return st;
  } else if (success) {
    const auto old_match = al_map_get_or(st.match_index, peer, int64_t{0});
    const auto new_match = al_if((match_idx > old_match), [&]() { return match_idx; }, [&]() { return old_match; });
    const auto capped = al_if((new_match > st.last_index), [&]() { return st.last_index; }, [&]() { return new_match; });
    const auto st1 = raftnodestate_with_match_index(
      raftnodestate_with_next_index(
        st,
        al_put(st.next_index, peer, al_fx_add(capped, int64_t{1}))
      ),
      al_put(st.match_index, peer, capped)
    );
    if ((capped > old_match) && (capped > st1.commit_index)) {
      return advance_commit_voters(st1, vs, capped);
    } else {
      return st1;
    }
  } else {
    const auto old_next = al_map_get_or(st.next_index, peer, al_fx_add(st.last_index, int64_t{1}));
    const auto floor = al_fx_add(al_map_get_or(st.match_index, peer, int64_t{0}), int64_t{1});
    const auto hinted = [&]() -> AlVal {
      if (match_idx < int64_t{0}) {
        return int64_t{1};
      } else if (match_idx >= int64_t{1152921504606846974LL}) {
        return int64_t{1152921504606846975LL};
      } else {
        return al_fx_add(match_idx, int64_t{1});
      }
    }();
    const auto dec = al_if((hinted < al_fx_sub(old_next, int64_t{1})), [&]() { return hinted; }, [&]() { return al_fx_sub(old_next, int64_t{1}); });
    const auto next = al_if((dec > floor), [&]() { return dec; }, [&]() { return floor; });
    return raftnodestate_with_next_index(
      st,
      al_put(st.next_index, peer, al_if((next > int64_t{1}), [&]() { return next; }, [&]() { return int64_t{1}; }))
    );
  }
}

/// InstallSnapshotReply core using dynamic voter set vs.
// local
[[nodiscard]] RaftNodeState snapshot_reply_voters(RaftNodeState st, int64_t peer, int64_t reply_term, bool success, int64_t snap_index, std::vector<int64_t> vs) {
  if (reply_term >= int64_t{1152921504606846974LL}) {
    return st;
  } else if (reply_term > st.term) {
    return step_down_if_higher(st, reply_term);
  } else if ((!(al_eq(st.role, al_sym("leader")))) || (reply_term < st.term) || (!success)) {
    return st;
  } else {
    const auto old_match = al_map_get_or(st.match_index, peer, int64_t{0});
    const auto last_idx = st.last_index;
    const auto raw_match = al_if((snap_index > old_match), [&]() { return snap_index; }, [&]() { return old_match; });
    const auto capped = al_if((raw_match < last_idx), [&]() { return raw_match; }, [&]() { return last_idx; });
    const auto st1 = raftnodestate_with_match_index(
      raftnodestate_with_next_index(
        st,
        al_put(st.next_index, peer, al_fx_add(capped, int64_t{1}))
      ),
      al_put(st.match_index, peer, capped)
    );
    if ((capped > old_match) && (capped > st1.commit_index)) {
      return advance_commit_voters(st1, vs, capped);
    } else {
      return st1;
    }
  }
}

/// Count votes granted by members of vs.
// local
[[nodiscard]] int64_t count_votes_voters(std::vector<int64_t> vs, std::unordered_map<int64_t, bool> votes, int64_t acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    return count_votes_voters(
      al_tail(vs),
      votes,
      al_if(al_truthy(al_map_get_or(votes, al_head(vs), nullptr)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Build the initial follower state for one replica.
// local
[[nodiscard]] RaftNodeState initial_state(int64_t id) {
  return make_raftnodestate(
    id,
    int64_t{0},
    al_sym("follower"),
    nullptr,
    AlMap{},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    true
  );
}

/// Send one peer RPC through the transport router.
// local
// effects: !actors
[[nodiscard]] bool rt_send(RaftNodeRt rt, int64_t to, RaftRpc rpc) {
  (void)(al_send(rt.router, RouterRpc{rt.st.id, to, rpc}));
  return true;
}

/// Build the AppendEntries (or InstallSnapshot when behind the snapshot) a leader owes a peer.
// local
[[nodiscard]] RaftRpc replicate_rpc(RaftNodeRt rt, int64_t peer, int64_t round) {
  const auto st = rt.st;
  const auto last = st.last_index;
  const auto raw_ni = al_map_get_or(st.next_index, peer, al_fx_add(last, int64_t{1}));
  const auto ni = al_if((raw_ni > al_fx_add(last, int64_t{1})), [&]() { return al_fx_add(last, int64_t{1}); }, [&]() { return raw_ni; });
  const auto snap = st.snapshot_index;
  if (ni <= snap) {
    return RpcSnapReq{st.term, snap, st.snapshot_term, st.snapshot_kv, rt.snap_voters, round};
  } else {
    const auto prev = al_fx_sub(ni, int64_t{1});
    const auto hi = al_if((al_fx_sub(last, prev) > rw::max_batch()), [&]() { return al_fx_add(prev, rw::max_batch()); }, [&]() { return last; });
    return RpcAppendReq{st.term, prev, raft_term_at(st, prev), log_range(st.log, ni, hi, {}), st.commit_index, round};
  }
}

/// Use the shared tail RPC for caught-up peers. On a new write, lagging peers continue from
/// their own replies or the next heartbeat instead of getting an overlapping batch per write.
// local
// effects: !actors
[[nodiscard]] bool broadcast_append_fast(RaftNodeRt rt, std::vector<int64_t> peers, int64_t fast_ni, RaftRpc fast_rpc, bool tail_only) {
  if (al_list_empty(peers)) {
    return true;
  } else {
    const auto peer = al_head(peers);
    const auto st = rt.st;
    if (peer == st.id) {
      return broadcast_append_fast(rt, al_tail(peers), fast_ni, fast_rpc, tail_only);
    } else {
      const auto last = st.last_index;
      const auto raw_ni = al_map_get_or(st.next_index, peer, al_fx_add(last, int64_t{1}));
      const auto ni = al_if((raw_ni > al_fx_add(last, int64_t{1})), [&]() { return al_fx_add(last, int64_t{1}); }, [&]() { return raw_ni; });
      if (ni == fast_ni) {
        (void)(rt_send(rt, peer, fast_rpc));
      } else if (tail_only) {
        (void)(true);
      } else {
        (void)(rt_send(rt, peer, replicate_rpc(rt, peer, rt.round)));
      }
      return broadcast_append_fast(rt, al_tail(peers), fast_ni, fast_rpc, tail_only);
    }
  }
}

/// Replicate the new tail, or on a heartbeat send each voter its own outstanding suffix.
// local
// effects: !actors
[[nodiscard]] bool broadcast_append(RaftNodeRt rt, bool tail_only) {
  const auto st = rt.st;
  const auto last = st.last_index;
  const auto snap = st.snapshot_index;
  const auto round = rt.round;
  const auto fast_ni = al_if((last > snap), [&]() { return last; }, [&]() { return al_fx_add(last, int64_t{1}); });
  const auto fast_rpc = [&]() -> AlVal {
    if (last > snap) {
      const auto prev = al_fx_sub(last, int64_t{1});
      return RpcAppendReq{st.term, prev, raft_term_at(st, prev), [&]() -> AlVal {
        const auto entry = al_get(st.log, last);
        if (al_is_null(entry)) {
          return nullptr;
        } else {
          return al_list(entry);
        }
      }(), st.commit_index, round};
    } else {
      return RpcAppendReq{st.term, last, st.last_term, {}, st.commit_index, round};
    }
  }();
  return broadcast_append_fast(rt, rt.voters, fast_ni, fast_rpc, tail_only);
}

/// Send RequestVote for the candidate's current term to every voter in peers (excluding self).
// local
// effects: !actors
[[nodiscard]] bool broadcast_vote(RaftNodeRt rt, std::vector<int64_t> peers) {
  if (al_list_empty(peers)) {
    return true;
  } else {
    const auto peer = al_head(peers);
    const auto st = rt.st;
    if (peer == st.id) {
      return broadcast_vote(rt, al_tail(peers));
    } else {
      (void)(rt_send(rt, peer, RpcVoteReq{st.term, st.last_index, st.last_term}));
      return broadcast_vote(rt, al_tail(peers));
    }
  }
}

/// Start a new heartbeat/replication round (used by ticks and ReadIndex confirmation).
// local
// effects: !actors
[[nodiscard]] RaftNodeRt leader_round(RaftNodeRt rt) {
  const auto rt1 = raftnodert_with_round(rt, al_fx_add(rt.round, int64_t{1}));
  (void)(broadcast_append(rt1, false));
  return rt1;
}

/// Become leader once a strict majority of voters granted votes: append no-op, persist durably, replicate.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt maybe_win(RaftNodeRt rt) {
  const auto st = rt.st;
  const auto vs = rt.voters;
  if (al_eq(st.role, al_sym("candidate")) &&
    raft_majority(count_votes_voters(vs, rt.votes, int64_t{0}), al_len(vs))) {
    const auto st1 = become_leader_voters(st, vs);
    const auto noop_entries = al_if((st1.last_index > st.last_index), [&]() { return al_list(al_get(st1.log, st1.last_index)); }, [&]() { return nullptr; });
    const auto rt1 = set_st(
      rt,
      raftnodert_with_st(st1),
      raftnodert_with_leader_hint(st.id),
      raftnodert_with_leader_idle(int64_t{0}),
      raftnodert_with_acked(AlMap{})
    );
    const auto pr = persist_append(rt1, noop_entries);
    if (!al_truthy(al_tail(pr))) {
      return raftnodert_with_store_seq(rt, al_head(pr).store_seq);
    } else {
      const auto rt2 = al_head(pr);
      (void)(al_send(rt2.router, RouterVoters{rt2.voters}));
      return leader_round(rt2);
    }
  } else {
    return rt;
  }
}

/// Election timeout: increment term, vote for self, persist hard state durably, and request votes.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt start_election(RaftNodeRt rt) {
  const auto st = rt.st;
  if (st.term >= int64_t{1152921504606846973LL}) {
    return rt;
  } else {
    const auto id = st.id;
    const auto st1 = raftnodestate_with_voted_for(
      raftnodestate_with_role(
        raftnodestate_with_term(st, al_fx_add(st.term, int64_t{1})),
        al_sym("candidate")
      ),
      id
    );
    const auto pr = persist_meta(
      raftnodert_with_leader_hint(
        raftnodert_with_votes(raftnodert_with_st(rt, st1), al_put(AlMap{}, id, true)),
        int64_t{-1}
      )
    );
    if (!al_truthy(al_tail(pr))) {
      return raftnodert_with_store_seq(rt, al_head(pr).store_seq);
    } else {
      const auto rt1 = al_head(pr);
      (void)(broadcast_vote(rt1, rt1.voters));
      return maybe_win(rt1);
    }
  }
}

/// Record that a peer acknowledged leadership for a heartbeat round and refresh leader-idle on quorum.
// local
[[nodiscard]] RaftNodeRt note_ack(RaftNodeRt rt, int64_t peer, int64_t round) {
  const auto acked = rt.acked;
  const auto rt1 = al_if((round > al_map_get_or(acked, peer, int64_t{0})), [&]() { return raftnodert_with_acked(rt, al_put(acked, peer, round)); }, [&]() { return rt; });
  if (rt1.leader_idle == int64_t{0}) {
    return rt1;
  } else {
    const auto vs = rt1.voters;
    const auto cnt = count_acked_voters(vs, rt1.st.id, rt1.acked, round, int64_t{0});
    if (raft_majority(cnt, al_len(vs))) {
      return raftnodert_with_leader_idle(rt1, int64_t{0});
    } else {
      return rt1;
    }
  }
}

/// Send a compact AppendEntries reply through the ordinary router, with a full-width fallback.
// local
// effects: !actors
[[nodiscard]] bool send_append_reply(RaftNodeRt rt, int64_t to, bool ok, int64_t idx, int64_t round) {
  const auto st = rt.st;
  const auto term = st.term;
  const auto packed = rw::pack_append(st.id, to, term, ok, idx, round);
  if (al_is_null(packed)) {
    return rt_send(rt, to, RpcAppendResp{term, ok, idx, round});
  } else {
    (void)(al_send(rt.router, packed));
    return true;
  }
}

/// Maintain the active configuration incrementally for a tail extension. Overwritten log
/// suffixes can roll back membership and are recomputed from the snapshot instead.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, int64_t> config_after_append(RaftNodeRt rt, RaftNodeState old, RaftNodeState st, int64_t prev_index, std::vector<RaftLogEntry> entries) {
  const auto old_last = old.last_index;
  const auto log = st.log;
  const auto vs = rt.voters;
  const auto ci = rt.config_index;
  if (al_eq(log, old.log)) {
    return std::pair<std::vector<int64_t>, int64_t>{vs, ci};
  } else if (prev_index == old_last) {
    return replay_config(entries, vs, ci);
  } else {
    return recompute_config(rt.snap_voters, st);
  }
}

/// Locate the first overwritten retained index in an accepted batch; 0 means no truncation.
// local
[[nodiscard]] int64_t first_conflict(RaftNodeState old, std::vector<RaftLogEntry> entries) {
  if (al_list_empty(entries)) {
    return int64_t{0};
  } else {
    const auto e = al_head(entries);
    const auto i = e.index;
    if (i > old.last_index) {
      return int64_t{0};
    } else if ((i > old.snapshot_index) && (!(raft_term_at(old, i) == e.term))) {
      return i;
    } else {
      return first_conflict(old, al_tail(entries));
    }
  }
}

/// Persist hard state and accepted log changes; report success only after every WAL write succeeds.
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> persist_after_append(RaftNodeRt rt, RaftNodeState old, RaftNodeState st1, int64_t prev_index, std::vector<RaftLogEntry> entries, bool ok) {
  const auto cfg = config_after_append(rt, old, st1, prev_index, entries);
  const auto vs1 = al_head(cfg);
  const auto store = rt.store;
  const auto meta_chg = ((!al_is_null(store)) &&
    ((!(old.term == st1.term)) ||
      (!(al_equal(old.voted_for, st1.voted_for))) ||
      (!(al_equal(rt.voters, vs1)))));
  const auto rt0 = al_if(al_eq(old, st1), [&]() { return rt; }, [&]() { return raftnodert_with_st(rt, st1); });
  const auto rt1 = [&]() -> AlVal {
    if (al_eq(vs1, rt.voters) && (al_tail(cfg) == rt.config_index)) {
      return rt0;
    } else {
      return set_st(
        rt0,
        raftnodert_with_voters(vs1),
        raftnodert_with_config_index(al_tail(cfg)),
        raftnodert_with_n(al_len(vs1))
      );
    }
  }();
  const auto mpr = al_if(al_truthy(meta_chg), [&]() { return persist_meta(rt1); }, [&]() { return al_cons(rt1, true); });
  if (!al_truthy(al_tail(mpr))) {
    return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, al_head(mpr).store_seq), nullptr};
  } else if (al_is_null(store) || (!ok) || al_list_empty(entries)) {
    return mpr;
  } else {
    const auto rt2 = al_head(mpr);
    const auto fail_rt = al_if(al_truthy(meta_chg), [&]() { return raftnodert_with_st(rt, become_follower(step_down_if_higher(old, st1.term))); }, [&]() { return rt; });
    const auto old_last = old.last_index;
    const auto new_last = st1.last_index;
    const auto conflict = al_if((prev_index < old_last), [&]() { return first_conflict(old, entries); }, [&]() { return int64_t{0}; });
    const auto tpr = al_if((conflict > int64_t{0}), [&]() { return persist_truncate(rt2, al_fx_sub(conflict, int64_t{1})); }, [&]() { return al_cons(rt2, true); });
    if (!al_truthy(al_tail(tpr))) {
      return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(fail_rt, al_head(tpr).store_seq), nullptr};
    } else {
      const auto rt3 = al_head(tpr);
      const auto append_from = al_if((conflict > int64_t{0}), [&]() { return conflict; }, [&]() { return al_fx_add(old_last, int64_t{1}); });
      const auto to_write = al_if((append_from <= new_last), [&]() { return log_range(st1.log, append_from, new_last, {}); }, [&]() { return nullptr; });
      const auto apr = persist_append(rt3, to_write);
      if (!al_truthy(al_tail(apr))) {
        return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(fail_rt, al_head(apr).store_seq), nullptr};
      } else {
        return apr;
      }
    }
  }
}

/// Persist a higher-term step-down meta change; on storage failure, drop leadership without faking persistence.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt persist_stepdown(RaftNodeRt rt, RaftNodeState st, RaftNodeState st1) {
  if (st.term == st1.term) {
    if (al_eq(st, st1)) {
      return rt;
    } else {
      return raftnodert_with_st(rt, st1);
    }
  } else {
    const auto pr = persist_meta(raftnodert_with_st(rt, st1));
    if (al_truthy(al_tail(pr))) {
      return al_head(pr);
    } else {
      return raftnodert_with_store_seq(
        raftnodert_with_st(rt, become_follower(st)),
        al_head(pr).store_seq
      );
    }
  }
}

/// Reset election clocks on leader contact, avoiding allocations when nothing changed.
// local
[[nodiscard]] RaftNodeRt reset_leader_contact(RaftNodeRt rt, int64_t from) {
  if ((from == rt.leader_hint) && (rt.idle == int64_t{0}) && (rt.leader_idle == int64_t{0})) {
    return rt;
  } else {
    return set_st(
      rt,
      raftnodert_with_leader_hint(from),
      raftnodert_with_idle(int64_t{0}),
      raftnodert_with_leader_idle(int64_t{0})
    );
  }
}

/// Only replies that make progress or back the cursor up may trigger another send.
/// A duplicate/no-progress reply must not echo an outstanding batch indefinitely.
// local
[[nodiscard]] bool append_retry_p(RaftNodeState old, RaftNodeState st, int64_t peer, bool ok) {
  const auto last = st.last_index;
  if (ok) {
    const auto mi = al_map_get_or(st.match_index, peer, int64_t{0});
    return ((mi < last) && (mi > al_map_get_or(old.match_index, peer, int64_t{0})));
  } else {
    const auto default_next = al_fx_add(last, int64_t{1});
    return (al_map_get_or(st.next_index, peer, default_next) < al_map_get_or(old.next_index, peer, default_next));
  }
}

/// Share the exact same replication, retry and leader-contact logic across both reply formats.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt on_append_reply(RaftNodeRt rt, int64_t from, int64_t term, bool ok, int64_t idx, int64_t round) {
  const auto st = rt.st;
  const auto st1 = append_reply_voters(st, from, term, ok, idx, rt.voters);
  const auto rt1 = persist_stepdown(rt, st, st1);
  const auto st2 = rt1.st;
  if ((term == st.term) && al_eq(st2.role, al_sym("leader"))) {
    const auto rt2 = note_ack(rt1, from, round);
    if (((!ok) || (idx < st2.last_index)) && append_retry_p(st, st2, from, ok)) {
      (void)(rt_send(rt2, from, replicate_rpc(rt2, from, rt2.round)));
    } else {
      (void)(true);
    }
    return rt2;
  } else {
    return rt1;
  }
}

/// Handle one peer RPC or reply asynchronously, enforcing §4.2.3 leader-lease and durable persistence before reply.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt node_handle_rpc(RaftNodeRt rt, int64_t from, RaftRpc rpc) {
  const auto st = rt.st;
  const auto cur = st.term;
  const auto vs = rt.voters;
  const auto xar_m = rpc;
  if (const auto* xar_v = std::get_if<RpcVoteReq>(&xar_m)) {
    const auto term = xar_v->term;
    const auto last_index = xar_v->last_index;
    const auto last_term = xar_v->last_term;
    if (rt.leader_idle < rw::min_election_ticks_for((!al_is_null(rt.store)))) {
      return rt;
    } else {
      const auto r = raft_request_vote(st, from, term, last_term, last_index);
      const auto st1 = al_head(r);
      const auto need_m = ((!(st.term == st1.term)) || (!(al_equal(st.voted_for, st1.voted_for))));
      const auto pr = al_if(al_truthy(need_m), [&]() { return persist_meta(raftnodert_with_st(rt, st1)); }, [&]() { return al_cons(raftnodert_with_st(rt, st1), true); });
      if (!al_truthy(al_tail(pr))) {
        return raftnodert_with_store_seq(rt, al_head(pr).store_seq);
      } else {
        const auto rt1 = al_head(pr);
        (void)(rt_send(rt1, from, RpcVoteResp{st1.term, al_truthy(al_tail(r))}));
        if (al_truthy(al_tail(r))) {
          return raftnodert_with_idle(rt1, int64_t{0});
        } else {
          return rt1;
        }
      }
    }
  }
  if (const auto* xar_v = std::get_if<RpcVoteResp>(&xar_m)) {
    const auto term = xar_v->term;
    const auto granted = xar_v->granted;
    const auto r = raft_handle_vote_reply(st, term, al_truthy(granted));
    const auto rt1 = persist_stepdown(rt, st, al_head(r));
    if (al_truthy(al_tail(r)) && al_eq(rt1.st.role, al_sym("candidate"))) {
      return maybe_win(raftnodert_with_votes(rt1, al_put(rt1.votes, from, true)));
    } else {
      return rt1;
    }
  }
  if (const auto* xar_v = std::get_if<RpcAppendReq>(&xar_m)) {
    const auto term = xar_v->term;
    const auto prev_index = xar_v->prev_index;
    const auto prev_term = xar_v->prev_term;
    const auto entries = xar_v->entries;
    const auto leader_commit = xar_v->leader_commit;
    const auto round = xar_v->round;
    const auto r = raft_append_entries(st, term, prev_index, prev_term, entries, leader_commit);
    const auto st1 = al_head(r);
    const auto ok = al_tail(r);
    const auto match_idx = al_if(al_truthy(ok), [&]() { return al_fx_add(prev_index, al_len(entries)); }, [&]() { return st1.last_index; });
    const auto pr = persist_after_append(rt, st, st1, prev_index, entries, al_truthy(ok));
    if (!al_truthy(al_tail(pr))) {
      return al_head(pr);
    } else {
      const auto rt1 = al_head(pr);
      (void)(send_append_reply(rt1, from, al_truthy(ok), match_idx, round));
      if (term >= cur) {
        return reset_leader_contact(rt1, from);
      } else {
        return rt1;
      }
    }
  }
  if (const auto* xar_v = std::get_if<RpcAppendResp>(&xar_m)) {
    const auto term = xar_v->term;
    const auto success = xar_v->success;
    const auto match_idx = xar_v->match_idx;
    const auto round = xar_v->round;
    return on_append_reply(rt, from, term, al_truthy(success), match_idx, round);
  }
  if (const auto* xar_v = std::get_if<RpcSnapReq>(&xar_m)) {
    const auto term = xar_v->term;
    const auto last_index = xar_v->last_index;
    const auto last_term = xar_v->last_term;
    const auto kv = xar_v->kv;
    const auto snap_vs = xar_v->voters;
    const auto round = xar_v->round;
    const auto r = raft_install_snapshot(st, term, last_index, last_term, kv);
    const auto st1 = al_head(r);
    const auto installed = al_and(al_tail(r), [&]() -> AlVal { return (st1.snapshot_index > st.snapshot_index); });
    const auto svs1 = al_if(al_truthy(installed), [&]() { return snap_vs; }, [&]() { return rt.snap_voters; });
    const auto cfg = recompute_config(svs1, st1);
    const auto rt0 = set_st(
      rt,
      raftnodert_with_st(st1),
      raftnodert_with_snap_voters(svs1),
      raftnodert_with_voters(al_head(cfg)),
      raftnodert_with_config_index(al_tail(cfg)),
      raftnodert_with_n(al_len(al_head(cfg)))
    );
    const auto pr = [&]() -> AlVal {
      if (al_truthy(installed)) {
        return persist_snap(rt0);
      } else if (!(st.term == st1.term)) {
        return persist_meta(rt0);
      } else {
        return al_cons(rt0, true);
      }
    }();
    if (!al_truthy(al_tail(pr))) {
      return raftnodert_with_store_seq(rt, al_head(pr).store_seq);
    } else {
      const auto rt1 = al_head(pr);
      (void)(rt_send(rt1, from, RpcSnapResp{st1.term, al_truthy(al_tail(r)), last_index, round}));
      if (term >= cur) {
        return reset_leader_contact(rt1, from);
      } else {
        return rt1;
      }
    }
  }
  if (const auto* xar_v = std::get_if<RpcSnapResp>(&xar_m)) {
    const auto term = xar_v->term;
    const auto success = xar_v->success;
    const auto last_index = xar_v->last_index;
    const auto round = xar_v->round;
    const auto st1 = snapshot_reply_voters(st, from, term, al_truthy(success), last_index, vs);
    const auto rt1 = persist_stepdown(rt, st, st1);
    const auto st2 = rt1.st;
    const auto current = ((term == cur) && al_eq(st2.role, al_sym("leader")));
    if (!al_truthy(current)) {
      return rt1;
    } else {
      const auto rt2 = note_ack(rt1, from, round);
      if (al_map_get_or(st2.match_index, from, int64_t{0}) < st2.last_index) {
        (void)(rt_send(rt2, from, replicate_rpc(rt2, from, rt2.round)));
      } else {
        (void)(true);
      }
      return rt2;
    }
  }
  return {};
}

/// Handle a Raft §6 single-server dynamic membership change ('cfg-add or 'cfg-rem) on the leader.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt handle_config_write(RaftNodeRt rt, AlPid<RaftReplyMsg> reply_to, int64_t ref, RaftCommand cmd) {
  const auto st = rt.st;
  const auto tag = al_at_c<0>(cmd);
  const auto nid = rs::parse_node_id(al_at_c<1>(cmd));
  const auto vs = rt.voters;
  if ((rt.config_index > st.commit_index) ||
    (st.last_index >= int64_t{1152921504606846973LL}) ||
    (nid < int64_t{0}) ||
    (al_eq(tag, al_sym("cfg-add")) && al_truthy(rs::voters_has(vs, nid))) ||
    (al_eq(tag, al_sym("cfg-rem")) &&
      ((!(al_truthy(rs::voters_has(vs, nid)))) || (al_len(vs) <= int64_t{1})))) {
    (void)(al_send(reply_to, RaftReply{ref, ResBool{false}}));
    return rt;
  } else {
    const auto st0 = raft_client_append(st, cmd);
    const auto idx = st0.last_index;
    const auto st1 = [&]() -> AlVal {
      if (al_eq(tag, al_sym("cfg-add"))) {
        return raftnodestate_with_match_index(
          raftnodestate_with_next_index(
            st0,
            al_put(st0.next_index, nid, al_fx_add(idx, int64_t{1}))
          ),
          al_put(st0.match_index, nid, int64_t{0})
        );
      } else {
        return st0;
      }
    }();
    const auto vs1 = apply_cfg_cmd(vs, cmd);
    const auto entry = al_get(st1.log, idx);
    const auto pw = make_raftpendwrite(st1.term, reply_to, ref);
    const auto rt1 = set_st(
      rt,
      raftnodert_with_st(st1),
      raftnodert_with_voters(vs1),
      raftnodert_with_config_index(idx),
      raftnodert_with_n(al_len(vs1)),
      raftnodert_with_pend_w(al_put(rt.pend_w, idx, pw))
    );
    [[maybe_unused]] const auto _hb = ((!al_is_null(rt.store)) ? broadcast_append(rt, false) : true);
    const auto mpr = persist_meta(rt1);
    const auto apr = al_if(al_truthy(al_tail(mpr)), [&]() { return persist_append(al_head(mpr), std::vector<RaftLogEntry>{entry}); }, [&]() { return mpr; });
    if (!al_truthy(al_tail(apr))) {
      (void)(al_send(reply_to, RaftReply{ref, ResBool{false}}));
      return raftnodert_with_store_seq(rt, al_head(apr).store_seq);
    } else {
      const auto rt2 = al_head(apr);
      (void)(al_send(rt2.router, RouterVoters{vs1}));
      (void)(broadcast_append(rt2, false));
      return rt2;
    }
  }
}

/// Accept a client write, membership change, or ReadIndex read on the leader, or redirect.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt node_handle_client(RaftNodeRt rt, AlPid<RaftReplyMsg> reply_to, int64_t ref, RaftClientReq req) {
  const auto st = rt.st;
  if (!(al_eq(st.role, al_sym("leader")))) {
    (void)(al_send(reply_to, RaftReply{ref, ResNotLeader{rt.leader_hint}}));
    return rt;
  } else {
    const auto xar_m = req;
    if (const auto* xar_v = std::get_if<ClientWrite>(&xar_m)) {
      const auto cmd = xar_v->cmd;
      if (!raft_read_ready(st)) {
        (void)(al_send(reply_to, RaftReply{ref, ResNotReady{}}));
        return rt;
      } else if (st.last_index >= int64_t{1152921504606846973LL}) {
        (void)(al_send(reply_to, RaftReply{ref, ResBool{false}}));
        return rt;
      } else if (config_cmd_p(cmd)) {
        return handle_config_write(rt, reply_to, ref, cmd);
      } else {
        const auto st1 = raft_client_append(st, cmd);
        const auto idx = st1.last_index;
        const auto entry = al_get(st1.log, idx);
        const auto pw = make_raftpendwrite(st1.term, reply_to, ref);
        const auto pr = persist_append(
          raftnodert_with_pend_w(raftnodert_with_st(rt, st1), al_put(rt.pend_w, idx, pw)),
          std::vector<RaftLogEntry>{entry}
        );
        if (!al_truthy(al_tail(pr))) {
          (void)(al_send(reply_to, RaftReply{ref, ResBool{false}}));
          return raftnodert_with_store_seq(rt, al_head(pr).store_seq);
        } else {
          const auto rt1 = al_head(pr);
          (void)(broadcast_append(rt1, true));
          return rt1;
        }
      }
    }
    if (const auto* xar_v = std::get_if<ClientRead>(&xar_m)) {
      const auto key = xar_v->key;
      const auto round = al_fx_add(rt.round, int64_t{1});
      const auto pr = make_raftpendread(round, reply_to, ref, key);
      return leader_round(raftnodert_with_pend_r(rt, al_cons(pr, rt.pend_r)));
    }
    return {};
  }
}

/// Reply to pending writes whose indices were just applied, confirming only entries whose
/// committed term matches the term in which the client's command was appended.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt answer_writes(RaftNodeRt rt, std::vector<std::pair<int64_t, bool>> results) {
  if (al_list_empty(results)) {
    return rt;
  } else {
    const auto idx = al_head(al_head(results));
    const auto ok = al_tail(al_head(results));
    const auto pend = rt.pend_w;
    const auto pw = al_get(pend, idx);
    if (al_is_null(pw)) {
      return answer_writes(rt, al_tail(results));
    } else {
      (void)(al_send(pw.reply_to, al_if((al_truthy(ok) && (raft_term_at(rt.st, idx) == pw.term)), [&]() { return al_cons(al_sym("raft-write-ok"), pw.ref); }, [&]() { return RaftReply{pw.ref, ResBool{false}}; })));
      return answer_writes(raftnodert_with_pend_w(rt, al_del(pend, idx)), al_tail(results));
    }
  }
}

/// Report every pending write in keys as not acknowledged (leadership lost or replica crashed).
// local
// effects: !actors
[[nodiscard]] bool fail_writes(std::vector<int64_t> keys, std::unordered_map<int64_t, RaftPendWrite> pend) {
  if (al_list_empty(keys)) {
    return true;
  } else {
    const auto pw = al_get(pend, al_head(keys));
    (void)(al_send(pw.reply_to, RaftReply{pw.ref, ResBool{false}}));
    return fail_writes(al_tail(keys), pend);
  }
}

/// Report every pending read as unavailable after leadership loss.
// local
// effects: !actors
[[nodiscard]] bool fail_reads(std::vector<RaftPendRead> reads) {
  if (al_list_empty(reads)) {
    return true;
  } else {
    const auto pr = al_head(reads);
    (void)(al_send(pr.reply_to, RaftReply{pr.ref, ResVal{std::nullopt}}));
    return fail_reads(al_tail(reads));
  }
}

/// Count voters in vs (self included if in vs) that acknowledged a heartbeat round >= round.
// local
[[nodiscard]] int64_t count_acked_voters(std::vector<int64_t> vs, int64_t self_id, std::unordered_map<int64_t, int64_t> acked, int64_t round, int64_t acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto id = al_head(vs);
    return count_acked_voters(
      al_tail(vs),
      self_id,
      acked,
      round,
      al_if(((id == self_id) || (al_map_get_or(acked, id, int64_t{0}) >= round)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Serve every pending read whose heartbeat round reached a quorum once the ReadIndex gate holds.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt answer_reads(RaftNodeRt rt, std::vector<RaftPendRead> reads, std::vector<RaftPendRead> keep) {
  if (al_list_empty(reads)) {
    return raftnodert_with_pend_r(rt, keep);
  } else {
    const auto pr = al_head(reads);
    const auto st = rt.st;
    const auto vs = rt.voters;
    const auto ready = (raft_read_ready(st) &&
      raft_majority(count_acked_voters(vs, st.id, rt.acked, pr.round, int64_t{0}), al_len(vs)));
    if (al_truthy(ready)) {
      const auto kv = st.kv;
      const auto key = pr.key;
      (void)(al_send(pr.reply_to, RaftReply{pr.ref, ResVal{al_if(al_has(kv, key), [&]() { return al_get(kv, key); }, [&]() { return nullptr; })}}));
      return answer_reads(rt, al_tail(reads), keep);
    } else {
      return answer_reads(rt, al_tail(reads), al_cons(pr, keep));
    }
  }
}

/// Announce a term or role change to the router's discovery table.
// local
// effects: !actors
[[nodiscard]] bool announce(RaftNodeRt rt) {
  const auto st = rt.st;
  (void)(al_send(rt.router, RouterRole{st.id, st.term, st.role}));
  return true;
}

/// Compact applied log entries into a snapshot, updating snap-voters and persisting durably; returns (cons rt ok).
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> node_compact_now(RaftNodeRt rt) {
  const auto st0 = rt.st;
  const auto old_snap = st0.snapshot_index;
  const auto st1 = raft_compact_log(st0);
  const auto new_snap = st1.snapshot_index;
  if (new_snap <= old_snap) {
    return std::pair<RaftNodeRt, bool>{rt, (old_snap > int64_t{0})};
  } else {
    const auto prefix = log_range(st0.log, al_fx_add(old_snap, int64_t{1}), new_snap, {});
    const auto svs1 = al_head(replay_config(prefix, rt.snap_voters, int64_t{0}));
    const auto rt1 = raftnodert_with_snap_voters(raftnodert_with_st(rt, st1), svs1);
    const auto rt2 = al_if((rt1.config_index <= new_snap), [&]() { return raftnodert_with_config_index(rt1, int64_t{0}); }, [&]() { return rt1; });
    const auto pr = persist_snap(rt2);
    if (al_truthy(al_tail(pr))) {
      return pr;
    } else {
      return std::pair<RaftNodeRt, bool>{raftnodert_with_store_seq(rt, al_head(pr).store_seq), nullptr};
    }
  }
}

/// After each event: commit (for 1-voter clusters), apply commits, step down on self-removal,
/// answer/fail pending calls, auto-compact, and announce term/role changes.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt node_progress(RaftNodeState old, RaftNodeRt rt) {
  const auto st0 = rt.st;
  const auto vs = rt.voters;
  const auto st = al_if(((al_len(vs) == int64_t{1}) && al_truthy(rs::voters_has(vs, st0.id))), [&]() { return advance_commit_voters(st0, vs, st0.last_index); }, [&]() { return st0; });
  const auto rt1 = [&]() -> AlVal {
    if (st.commit_index > st.last_applied) {
      const auto ap = apply_collect(st, (al_len(rt.pend_w) > int64_t{0}), {});
      return answer_writes(raftnodert_with_st(rt, al_head(ap)), al_tail(ap));
    } else if (al_eq(st, st0)) {
      return rt;
    } else {
      return raftnodert_with_st(rt, st);
    }
  }();
  const auto st1 = rt1.st;
  const auto self_removed = (al_eq(st1.role, al_sym("leader")) &&
    (!(al_truthy(rs::voters_has(rt1.voters, st1.id)))) &&
    (st1.commit_index >= rt1.config_index));
  const auto rt1b = al_if(al_truthy(self_removed), [&]() { return raftnodert_with_st(rt1, raftnodestate_with_role(st1, al_sym("follower"))); }, [&]() { return rt1; });
  const auto leader = al_eq(rt1b.st.role, al_sym("leader"));
  const auto rt2 = [&]() -> AlVal {
    if (al_truthy(leader)) {
      if (al_is_null(rt1b.pend_r)) {
        return rt1b;
      } else {
        return answer_reads(rt1b, rt1b.pend_r, {});
      }
    } else if ((al_len(rt1b.pend_w) == int64_t{0}) && al_is_null(rt1b.pend_r)) {
      return rt1b;
    } else {
      (void)(fail_writes(al_map_keys(rt1b.pend_w), rt1b.pend_w));
      (void)(fail_reads(rt1b.pend_r));
      return raftnodert_with_pend_r(raftnodert_with_pend_w(rt1b, AlMap{}), nullptr);
    }
  }();
  const auto st2 = rt2.st;
  const auto rt3 = al_if((al_fx_sub(st2.last_applied, st2.snapshot_index) >= rw::compact_threshold()), [&]() { return al_head(node_compact_now(rt2)); }, [&]() { return rt2; });
  if ((!(old.term == st2.term)) || (!(al_eq(old.role, st2.role)))) {
    (void)(announce(rt3));
  } else {
    (void)(true);
  }
  return rt3;
}

/// Crash: drop volatile state, close WAL fd if persistent, and announce follower/down.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt node_crash(RaftNodeRt rt) {
  const auto st = rt.st;
  const auto st1 = raftnodestate_with_alive(raftnodestate_with_role(st, al_sym("follower")), nullptr);
  const auto rt1 = persist_close(
    raftnodert_with_down(
      raftnodert_with_pend_r(
        raftnodert_with_pend_w(
          raftnodert_with_votes(raftnodert_with_st(rt, st1), AlMap{}),
          AlMap{}
        ),
        nullptr
      ),
      true
    )
  );
  (void)(announce(rt1));
  return rt1;
}

/// Restart: replay from disk WAL+snapshot if persistent (or recover in-memory persistent fields).
/// Returns (cons updated-rt ok); ok is nil if disk replay failed due to corruption.
// local
// effects: !actors
[[nodiscard]] std::pair<RaftNodeRt, bool> node_restart(RaftNodeRt rt) {
  if (!al_is_null(rt.store)) {
    const auto rr = persist_recover(rt);
    if (!al_truthy(al_tail(rr))) {
      return std::pair<RaftNodeRt, bool>{al_head(rr), nullptr};
    } else {
      const auto rt1 = set_st(
        al_head(rr),
        raftnodert_with_down(nullptr),
        raftnodert_with_acked(AlMap{}),
        raftnodert_with_leader_hint(int64_t{-1}),
        raftnodert_with_idle(int64_t{0}),
        raftnodert_with_leader_idle(rw::min_election_ticks_for(true))
      );
      (void)(announce(rt1));
      return std::pair<RaftNodeRt, bool>{rt1, true};
    }
  } else {
    const auto st = rt.st;
    const auto snap = st.snapshot_index;
    const auto st1 = make_raftnodestate(
      st.id,
      st.term,
      al_sym("follower"),
      st.voted_for,
      st.log,
      st.last_index,
      st.last_term,
      snap,
      snap,
      snap,
      st.snapshot_term,
      st.snapshot_kv,
      st.snapshot_kv,
      AlMap{},
      AlMap{},
      true
    );
    const auto rt1 = set_st(
      rt,
      raftnodert_with_st(st1),
      raftnodert_with_down(nullptr),
      raftnodert_with_acked(AlMap{}),
      raftnodert_with_leader_hint(int64_t{-1}),
      raftnodert_with_idle(int64_t{0}),
      raftnodert_with_leader_idle(rw::min_election_ticks())
    );
    (void)(announce(rt1));
    return std::pair<RaftNodeRt, bool>{rt1, true};
  }
}

/// Logical clock tick: leaders heartbeat; voters count ticks and elect; removed nodes stay silent.
// local
// effects: !actors
[[nodiscard]] RaftNodeRt node_tick(RaftNodeRt rt) {
  const auto st = rt.st;
  const auto vs = rt.voters;
  const auto idle = al_fx_add(rt.idle, int64_t{1});
  const auto lidle0 = rt.leader_idle;
  const auto lidle = al_if((lidle0 < int64_t{100}), [&]() { return al_fx_add(lidle0, int64_t{1}); }, [&]() { return int64_t{100}; });
  const auto xar_case_k = st.role;
  if (al_equal(xar_case_k, al_sym("leader"))) {
    const auto rt0 = raftnodert_with_leader_idle(
      rt,
      al_if(((al_len(vs) == int64_t{1}) && al_truthy(rs::voters_has(vs, st.id))), [&]() { return int64_t{0}; }, [&]() { return lidle; })
    );
    return leader_round(rt0);
  } else if (al_equal(xar_case_k, al_sym("follower")) || al_equal(xar_case_k, al_sym("candidate"))) {
    const auto rt0 = raftnodert_with_leader_idle(rt, lidle);
    if (!(al_truthy(rs::voters_has(vs, st.id)))) {
      return rt0;
    } else if (idle >= election_ticks(st, al_len(vs), (!al_is_null(rt.store)))) {
      return start_election(raftnodert_with_idle(rt0, int64_t{0}));
    } else {
      return raftnodert_with_idle(rt0, idle);
    }
  } else {
    return {};
  }
}

/// Stop the private ticker actor, if one was started.
// local
// effects: !actors
[[nodiscard]] AlSym stop_ticker(RaftNodeRt rt) {
  const auto tk = rt.ticker;
  if (al_is_null(tk)) {
    return al_sym("stopped");
  } else {
    (void)(al_send(tk, TickStop{}));
    return al_sym("stopped");
  }
}

/// Private ticker actor: sends one NodeTick per period until told to stop.
// local
// effects: !actors
[[nodiscard]] AlSym tick_loop(AlPid<RaftNodeMsg> node) {
  const auto xar_msg = al_recv_timeout(rw::tick_ms()); // recv-match
  if (al_is_null(xar_msg)) {
    (void)(al_send(node, NodeTick{}));
    return tick_loop(node);
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<TickStop>(xar_m)) {
      (void)xar_v;
      return al_sym("stopped");
    }
    return {};
  }
}

/// Crashed replica loop: no timers; drops RPCs and client calls until restarted or stopped.
// local
// effects: !actors
[[nodiscard]] AlSym node_down_loop(RaftNodeRt rt) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<NodeRestart>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto rr = node_restart(rt);
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{al_truthy(al_tail(rr))}}));
    if (al_truthy(al_tail(rr))) {
      return node_loop(al_head(rr));
    } else {
      return node_down_loop(al_head(rr));
    }
  }
  if (const auto* xar_v = al_get_if<NodeInspect>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResState{rt.st}}));
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeVoters>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResVoters{rt.voters}}));
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeCompact>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{false}}));
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeRpc>(xar_msg)) {
    (void)xar_v;
    return node_down_loop(rt);
  }
  if (al_is_pair(xar_msg) && true && true) {
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeClient>(xar_msg)) {
    (void)xar_v;
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeStoreDone>(xar_msg)) {
    (void)xar_v;
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeTick>(xar_msg)) {
    (void)xar_v;
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeCrash>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return node_down_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeStop>(xar_msg)) {
    (void)xar_v;
    return stop_ticker(rt);
  }
  return {};
}

/// Autonomous replica actor loop handling RPCs, client calls, timers, and fault injection.
// local
// effects: !actors
[[nodiscard]] AlSym node_loop(RaftNodeRt rt) {
  const auto old = rt.st;
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<NodeRpc>(xar_msg)) {
    const auto from = xar_v->from;
    const auto rpc = xar_v->rpc;
    return node_loop(node_progress(old, node_handle_rpc(rt, from, rpc)));
  }
  if (al_is_pair(xar_msg) && true && true) {
    const auto a = al_head(xar_msg);
    const auto b = al_tail(xar_msg);
    if (al_truthy(fixnump(a)) && al_truthy(fixnump(b)) && (rw::packed_to(a) == old.id)) {
      return node_loop(
        node_progress(
          old,
          on_append_reply(
            rt,
            rw::packed_from(a),
            rw::packed_term(a),
            al_truthy(rw::packed_ok(a)),
            rw::packed_match(b),
            rw::packed_round(b)
          )
        )
      );
    } else {
      return node_loop(rt);
    }
  }
  if (const auto* xar_v = al_get_if<NodeClient>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto req = xar_v->req;
    return node_loop(node_progress(old, node_handle_client(rt, reply_to, ref_2, req)));
  }
  if (const auto* xar_v = al_get_if<NodeInspect>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResState{rt.st}}));
    return node_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeVoters>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResVoters{rt.voters}}));
    return node_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeCompact>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto cr = node_compact_now(rt);
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{al_truthy(al_tail(cr))}}));
    return node_loop(al_head(cr));
  }
  if (const auto* xar_v = al_get_if<NodeCrash>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto rt1 = node_crash(rt);
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return node_down_loop(rt1);
  }
  if (const auto* xar_v = al_get_if<NodeRestart>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return node_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeStoreDone>(xar_msg)) {
    (void)xar_v;
    return node_loop(rt);
  }
  if (const auto* xar_v = al_get_if<NodeTick>(xar_msg)) {
    (void)xar_v;
    return node_loop(node_progress(old, node_tick(rt)));
  }
  if (const auto* xar_v = al_get_if<NodeStop>(xar_msg)) {
    (void)xar_v;
    (void)(persist_close(rt));
    return stop_ticker(rt);
  }
  return {};
}

/// Replica actor entry: recover from disk if persistent, start ticker, then enter event loop.
// local
// effects: !actors
[[nodiscard]] AlSym node_start(RaftNodeRt rt) {
  const auto rr = persist_recover(rt);
  const auto rt1 = raftnodert_with_ticker(al_head(rr), al_spawn(tick_loop, al_list(al_self())));
  if (al_truthy(al_tail(rr))) {
    (void)(announce(rt1));
    return node_loop(rt1);
  } else {
    return node_down_loop(raftnodert_with_down(rt1, true));
  }
}

/// Spawn one replica actor bound to router with immutable initial config vs and optional storage.
// local
// effects: !actors
[[nodiscard]] AlPid<> spawn_one_node(int64_t id, std::vector<int64_t> vs, AlPid<RaftRouterMsg> router, std::optional<AlPid<rs::Raftstoremsg>> store) {
  const AlPid<> result_2 = [&]() -> AlPid<> {
    const auto rt = make_raftnodert(
      initial_state(id),
      al_len(vs),
      router,
      AlMap{},
      int64_t{-1},
      int64_t{0},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      int64_t{0},
      rw::min_election_ticks_for((!al_is_null(store))),
      nullptr,
      vs,
      vs,
      int64_t{0},
      store,
      int64_t{0}
    );
    return al_spawn(node_start, al_list(rt));
  }();
  al_assert((al_truthy(raftnodecontrol) || al_truthy(rw::packedappend)), "ensures");
  return result_2;
}

/// Spawn every initial replica actor bound to the router and return the id -> pid map.
// local
// effects: !actors
[[nodiscard]] std::unordered_map<int64_t, AlPid<RaftNodeMsg>> spawn_nodes(int64_t id, int64_t n, std::vector<int64_t> vs, AlPid<RaftRouterMsg> router, std::optional<AlPid<rs::Raftstoremsg>> store, std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes) {
  if (id >= n) {
    return nodes;
  } else {
    return spawn_nodes(
      al_fx_add(id, int64_t{1}),
      n,
      vs,
      router,
      store,
      al_put(nodes, id, spawn_one_node(id, vs, router, store))
    );
  }
}

/// Return true when node id exists in the router and is currently alive.
// local
[[nodiscard]] bool router_alive_p(RaftRouterSt rs, int64_t id) {
  return (al_truthy(al_get(rs.alive, id)) && al_has(rs.nodes, id));
}

/// Find the destination of a live link; an empty group map means the cluster is not partitioned.
// local
[[nodiscard]] std::optional<AlPid<RaftNodeMsg>> router_destination(RaftRouterSt rs, int64_t a, int64_t b) {
  if (router_alive_p(rs, a) &&
    al_truthy(al_get(rs.alive, b)) &&
    al_truthy([&]() -> AlVal {
      const auto groups = rs.groups;
      return ((al_len(groups) == int64_t{0}) || (rw::node_group(groups, a) == rw::node_group(groups, b)));
    }())) {
    return al_narrow<std::optional<AlPid<RaftNodeMsg>>>(al_get(rs.nodes, b));
  } else {
    return std::nullopt;
  }
}

/// Count live voters in vs carrying one partition label.
// local
[[nodiscard]] int64_t live_in_group_voters(RaftRouterSt rs, std::vector<int64_t> vs, int64_t group, int64_t acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto id = al_head(vs);
    return live_in_group_voters(
      rs,
      al_tail(vs),
      group,
      al_if((router_alive_p(rs, id) && (rw::node_group(rs.groups, id) == group)), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Discovery: the highest-term live self-announced leader in voters whose component holds a majority.
// local
[[nodiscard]] int64_t router_best_leader_voters(RaftRouterSt rs, std::vector<int64_t> vs, int64_t best, int64_t best_term) {
  if (al_list_empty(vs)) {
    return best;
  } else {
    const auto id = al_head(vs);
    const auto term = al_map_get_or(rs.terms, id, int64_t{0});
    if (router_alive_p(rs, id) &&
      al_eq(al_map_get_or(rs.roles, id, al_sym("follower")), al_sym("leader")) &&
      raft_majority(
        live_in_group_voters(rs, rs.voters, rw::node_group(rs.groups, id), int64_t{0}),
        al_len(rs.voters)
      ) &&
      (term > best_term)) {
      return router_best_leader_voters(rs, al_tail(vs), id, term);
    } else {
      return router_best_leader_voters(rs, al_tail(vs), best, best_term);
    }
  }
}

/// Recompute and cache the discovered majority-backed leader id after topology/role/voter changes.
// local
[[nodiscard]] RaftRouterSt router_refresh_leader(RaftRouterSt rs) {
  return raftrouterst_with_cached_leader(
    rs,
    router_best_leader_voters(rs, rs.voters, int64_t{-1}, int64_t{-1})
  );
}

/// Send an RPC on a link already checked by the router.
// local
// effects: !actors
[[nodiscard]] bool deliver_rpc(AlPid<RaftNodeMsg> p, int64_t from, RaftTransport rpc) {
  {
    const auto xar_m = rpc;
    bool xar_mdone = false;
    if (const auto* xar_v = std::get_if<TransportPacked>(&xar_m); !xar_mdone && xar_v != nullptr) {
      const auto packed = xar_v->packed;
      xar_mdone = true;
      (void)(al_send(p, packed));
    }
    if (const auto* xar_v = std::get_if<TransportRpc>(&xar_m); !xar_mdone && xar_v != nullptr) {
      const auto full = xar_v->rpc;
      xar_mdone = true;
      (void)(al_send(p, NodeRpc{from, full}));
    }
  }
  return true;
}

/// Deliver one RPC to a node when the link is currently up.
// local
// effects: !actors
[[nodiscard]] bool router_deliver(RaftRouterSt rs, int64_t from, int64_t to, RaftTransport rpc) {
  const auto p = router_destination(rs, from, to);
  if (al_is_null(p)) {
    return false;
  } else {
    return deliver_rpc((*p), from, rpc);
  }
}

/// Release a message held back for reordering (it is now delivered after a later message).
// local
// effects: !actors
[[nodiscard]] RaftRouterSt release_held(RaftRouterSt rs) {
  const auto held = rs.held;
  if (al_is_null(held)) {
    return rs;
  } else {
    (void)(router_deliver(rs, rs.held_from, rs.held_to, held));
    return raftrouterst_with_held(rs, nullptr);
  }
}

/// Forward one peer RPC, applying partitions, liveness, and deterministic drop/dup/reorder chaos.
/// Fast-paths the common zero-chaos case without modulo arithmetic or HAMT stat updates.
// local
// effects: !actors
[[nodiscard]] RaftRouterSt router_forward(RaftRouterSt rs, int64_t from, int64_t to, RaftTransport rpc) {
  const auto p = router_destination(rs, from, to);
  if (al_is_null(p)) {
    return raftrouterst_with_stat_drop(rs, al_fx_add(rs.stat_drop, int64_t{1}));
  } else if ((rs.drop_every == int64_t{0}) &&
    (rs.dup_every == int64_t{0}) &&
    (rs.reorder_every == int64_t{0}) &&
    al_is_null(rs.held)) {
    (void)(deliver_rpc((*p), from, rpc));
    return raftrouterst_with_stat_fwd(rs, al_fx_add(rs.stat_fwd, int64_t{1}));
  } else {
    const auto fwd = al_fx_add(rs.stat_fwd, int64_t{1});
    const auto offset = rs.counter_offset;
    const auto c = al_fx_add(offset, fwd);
    if (al_truthy(rw::chaos_hit(rs.drop_every, c))) {
      return set_st(
        rs,
        raftrouterst_with_counter_offset(al_fx_add(offset, int64_t{1})),
        raftrouterst_with_stat_drop(al_fx_add(rs.stat_drop, int64_t{1}))
      );
    } else if (al_truthy(rw::chaos_hit(rs.dup_every, c))) {
      (void)(router_deliver(rs, from, to, rpc));
      (void)(router_deliver(rs, from, to, rpc));
      return release_held(
        set_st(
          rs,
          raftrouterst_with_stat_fwd(fwd),
          raftrouterst_with_stat_dup(al_fx_add(rs.stat_dup, int64_t{1}))
        )
      );
    } else if (al_truthy(rw::chaos_hit(rs.reorder_every, c)) && al_is_null(rs.held)) {
      return set_st(
        rs,
        raftrouterst_with_counter_offset(al_fx_add(offset, int64_t{1})),
        raftrouterst_with_stat_reord(al_fx_add(rs.stat_reord, int64_t{1})),
        raftrouterst_with_held_from(from),
        raftrouterst_with_held_to(to),
        raftrouterst_with_held(rpc)
      );
    } else {
      (void)(router_deliver(rs, from, to, rpc));
      return release_held(raftrouterst_with_stat_fwd(rs, fwd));
    }
  }
}

/// Replace each listed known node's partition label.
// local
[[nodiscard]] std::unordered_map<int64_t, int64_t> label_group(std::vector<int64_t> ids, int64_t label, std::unordered_map<int64_t, int64_t> groups, std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes) {
  if (al_list_empty(ids)) {
    return groups;
  } else {
    const auto id = al_head(ids);
    return label_group(
      al_tail(ids),
      label,
      al_if(al_has(nodes, id), [&]() { return al_put(groups, id, label); }, [&]() { return groups; }),
      nodes
    );
  }
}

/// Stop every replica actor in an id list.
// local
// effects: !actors
[[nodiscard]] bool stop_nodes(std::vector<int64_t> ids, std::unordered_map<int64_t, AlPid<RaftNodeMsg>> nodes) {
  if (al_list_empty(ids)) {
    return true;
  } else {
    (void)(al_send(al_get(nodes, al_head(ids)), NodeStop{}));
    return stop_nodes(al_tail(ids), nodes);
  }
}

/// Forward a request to a node actor, or reply with the fallback result when it is absent.
// local
// effects: !actors
[[nodiscard]] bool router_to_node(RaftRouterSt rs, int64_t id, RaftNodeMsg msg, AlPid<RaftReplyMsg> reply_to, int64_t ref, RaftResult fallback) {
  if (al_has(rs.nodes, id)) {
    (void)(al_send(al_get(rs.nodes, id), msg));
  } else {
    (void)(al_send(reply_to, RaftReply{ref, fallback}));
  }
  return true;
}

/// Spawn a new dynamic replica node id inside the router using immutable init-voters as its base config.
// local
// effects: !actors
[[nodiscard]] RaftRouterSt router_spawn_node(RaftRouterSt rs, int64_t id) {
  if ((id < int64_t{0}) || al_has(rs.nodes, id)) {
    return rs;
  } else {
    const auto p = spawn_one_node(id, rs.init_voters, al_self(), rs.store);
    return set_st(
      rs,
      raftrouterst_with_nodes(al_put(rs.nodes, id, p)),
      raftrouterst_with_alive(al_put(rs.alive, id, true))
    );
  }
}

/// Shut down the cluster's storage actor if one is attached.
// local
// effects: !actors
[[nodiscard]] bool shutdown_store(std::optional<AlPid<rs::Raftstoremsg>> store) {
  if (al_is_null(store)) {
    return true;
  } else {
    (void)(al_spawn(proxy_shutdown, al_list(store, al_self(), int64_t{1})));
    const auto xar_msg = al_recv_timeout(int64_t{5000}); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<RouterStoreDone>(xar_m)) {
        const auto ok = xar_v->ok;
        return al_truthy(ok);
      }
      return false;
    }
  }
}

/// Transport router loop: blocks without timers, forwarding peer RPCs and serving controls.
// local
// effects: !actors
[[nodiscard]] AlSym router_loop(RaftRouterSt rs) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<RouterRpc>(xar_msg)) {
    const auto from = xar_v->from;
    const auto to = xar_v->to;
    const auto rpc = xar_v->rpc;
    return router_loop(router_forward(rs, from, to, TransportRpc{rpc}));
  }
  if (al_is_pair(xar_msg) && true && true) {
    const auto a = al_head(xar_msg);
    const auto b = al_tail(xar_msg);
    if (al_truthy(fixnump(a)) && al_truthy(fixnump(b))) {
      return router_loop(router_forward(rs, rw::packed_from(a), rw::packed_to(a), TransportPacked{al_cons(a, b)}));
    } else {
      return router_loop(rs);
    }
  }
  if (const auto* xar_v = al_get_if<RouterRole>(xar_msg)) {
    const auto id = xar_v->id;
    const auto term = xar_v->term;
    const auto role = xar_v->role;
    return router_loop(
      router_refresh_leader(
        raftrouterst_with_roles(
          raftrouterst_with_terms(rs, al_put(rs.terms, id, term)),
          al_put(rs.roles, id, role)
        )
      )
    );
  }
  if (const auto* xar_v = al_get_if<RouterVoters>(xar_msg)) {
    const auto vs = xar_v->voters;
    return router_loop(router_refresh_leader(raftrouterst_with_voters(rs, vs)));
  }
  if (const auto* xar_v = al_get_if<RouterAttach>(xar_msg)) {
    const auto nodes = xar_v->nodes;
    return router_loop(raftrouterst_with_nodes(rs, nodes));
  }
  if (const auto* xar_v = al_get_if<RouterNewRef>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    (void)(al_send(reply_to, RaftRefReply{rs.next_ref}));
    return router_loop(raftrouterst_with_next_ref(rs, al_fx_add(rs.next_ref, int64_t{1})));
  }
  if (const auto* xar_v = al_get_if<RouterClient>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto target = xar_v->target;
    const auto req = xar_v->req;
    const auto tgt = al_if((target >= int64_t{0}), [&]() { return target; }, [&]() { return rs.cached_leader; });
    if (router_alive_p(rs, tgt)) {
      (void)(router_to_node(
        rs,
        tgt,
        NodeClient{reply_to, ref_2, req},
        reply_to,
        ref_2,
        ResNotLeader{int64_t{-1}}
      ));
    } else {
      (void)(al_send(reply_to, RaftReply{ref_2, ResNotLeader{int64_t{-1}}}));
      (void)(true);
    }
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterInspect>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto id = xar_v->id;
    (void)(router_to_node(
      rs,
      id,
      NodeInspect{reply_to, ref_2},
      reply_to,
      ref_2,
      ResState{std::nullopt}
    ));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterNodeVoters>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto id = xar_v->id;
    (void)(router_to_node(rs, id, NodeVoters{reply_to, ref_2}, reply_to, ref_2, ResVoters{{}}));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterGetVoters>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResVoters{rs.voters}}));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterSpawnNode>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto id = xar_v->id;
    const auto rs1 = router_spawn_node(rs, id);
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{al_has(rs1.nodes, id)}}));
    return router_loop(rs1);
  }
  if (const auto* xar_v = al_get_if<RouterLeader>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResLeader{rs.cached_leader}}));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterPartition>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto a = xar_v->group_a;
    const auto b = xar_v->group_b;
    const auto nodes = rs.nodes;
    const auto g = label_group(
      b,
      int64_t{1},
      label_group(
        a,
        int64_t{0},
        rw::fill_groups_ids(al_map_keys(nodes), int64_t{2}, AlMap{}),
        nodes
      ),
      nodes
    );
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return router_loop(router_refresh_leader(raftrouterst_with_groups(rs, g)));
  }
  if (const auto* xar_v = al_get_if<RouterHeal>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return router_loop(router_refresh_leader(raftrouterst_with_groups(rs, AlMap{})));
  }
  if (const auto* xar_v = al_get_if<RouterAlive>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto id = xar_v->id;
    const auto alive = xar_v->alive;
    if (al_has(rs.nodes, id)) {
      const auto rs1 = router_refresh_leader(raftrouterst_with_alive(rs, al_put(rs.alive, id, alive)));
      (void)(al_send(al_get(rs1.nodes, id), al_if(al_truthy(alive), [&]() { return NodeRestart{reply_to, ref_2}; }, [&]() { return NodeCrash{reply_to, ref_2}; })));
      return router_loop(rs1);
    } else {
      (void)(al_send(reply_to, RaftReply{ref_2, ResBool{false}}));
      return router_loop(rs);
    }
  }
  if (const auto* xar_v = al_get_if<RouterSnapshot>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto lid = rs.cached_leader;
    (void)(router_to_node(rs, lid, NodeCompact{reply_to, ref_2}, reply_to, ref_2, ResBool{false}));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterChaos>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto drop_every = xar_v->drop_every;
    const auto dup_every = xar_v->dup_every;
    const auto reorder_every = xar_v->reorder_every;
    const auto rs1 = set_st(
      rs,
      raftrouterst_with_drop_every(drop_every),
      raftrouterst_with_dup_every(dup_every),
      raftrouterst_with_reorder_every(reorder_every)
    );
    const auto rs2 = al_if((reorder_every > int64_t{0}), [&]() { return rs1; }, [&]() { return release_held(rs1); });
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return router_loop(rs2);
  }
  if (const auto* xar_v = al_get_if<RouterStats>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(al_send(reply_to, RaftReply{ref_2, ResStats{rs.stat_fwd, rs.stat_drop, rs.stat_dup, rs.stat_reord}}));
    return router_loop(rs);
  }
  if (const auto* xar_v = al_get_if<RouterStop>(xar_msg)) {
    const auto reply_to = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    (void)(stop_nodes(al_map_keys(rs.nodes), rs.nodes));
    (void)(sleep_ms(int64_t{25}));
    (void)(shutdown_store(rs.store));
    (void)(al_send(reply_to, RaftReply{ref_2, ResBool{true}}));
    return al_sym("stopped");
  }
  return {};
}

/// Build the initial router state with every node alive in one component.
// local
[[nodiscard]] RaftRouterSt initial_router_st(int64_t n, std::optional<AlPid<rs::Raftstoremsg>> store) {
  const auto vs = rs::voters_init(n);
  return make_raftrouterst(
    n,
    AlMap{},
    vs,
    vs,
    store,
    AlMap{},
    alive_all(int64_t{0}, n, {}),
    AlMap{},
    AlMap{},
    int64_t{-1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{-1},
    int64_t{-1},
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
}

/// Mark node ids [id, n) alive.
// local
[[nodiscard]] std::unordered_map<int64_t, bool> alive_all(int64_t id, int64_t n, std::unordered_map<int64_t, bool> acc) {
  if (id >= n) {
    return acc;
  } else {
    return alive_all(al_fx_add(id, int64_t{1}), n, al_put(acc, id, true));
  }
}

/// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Use a process-local reference on ACR; stock retains the router allocation protocol.
// local
// effects: !actors
[[nodiscard]] int64_t new_ref(RaftCluster cluster) {
  const auto r = ref::acr_make_ref();
  if (!al_is_null(r)) {
    return r;
  } else {
    const auto rt = cluster.router;
    if (!_x_acr_rt_pid_alive(rt)) {
      return int64_t{-1};
    } else {
      (void)(al_send(rt, RouterNewRef{al_self()}));
      const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
      if (al_is_null(xar_msg)) {
        return int64_t{-1};
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<RaftRefReply>(xar_m)) {
          const auto fallback = xar_v->ref;
          return fallback;
        }
        return {};
      }
    }
  }
}

/// Discard queued replies to older (timed-out) requests so they never answer a later call.
// local
// effects: !actors
[[nodiscard]] bool drain_stale(int64_t ref) {
  const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<RaftReply>(xar_m)) {
      const auto r = xar_v->ref;
      if (r < ref) {
        return drain_stale(ref);
      }
    }
    if (al_is_pair(xar_m) && al_eq(al_head(xar_m), al_sym("raft-write-ok")) && true) {
      const auto r = al_tail(xar_m);
      if (al_truthy(fixnump(r)) && (r < ref)) {
        return drain_stale(ref);
      }
    }
    return false;
  }
}

/// Wait at most rem-ms for the reply carrying ref, probing router liveness on short slices (zero leaked monitors).
// local
// effects: !actors
[[nodiscard]] std::optional<RaftResult> await_reply(AlPid<RaftRouterMsg> router, int64_t ref, int64_t slice, int64_t rem) {
  const auto w = [&]() -> AlVal {
    if (rem <= int64_t{0}) {
      return int64_t{0};
    } else if (rem < slice) {
      return rem;
    } else {
      return slice;
    }
  }();
  const auto got = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(w); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) && al_eq(al_head(xar_m), al_sym("raft-write-ok")) && true) {
        const auto r = al_tail(xar_m);
        if (al_truthy(fixnump(r)) && (r == ref)) {
          return ResBool{true};
        }
      }
      if (const auto* xar_v = al_get_if<RaftReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto res = xar_v->res;
        if (r == ref) {
          return res;
        }
      }
      return nullptr;
    }
  }();
  if (!al_is_null(got)) {
    return got;
  } else if (al_fx_sub(rem, w) <= int64_t{0}) {
    return std::nullopt;
  } else if (_x_acr_rt_pid_alive(router)) {
    return await_reply(
      router,
      ref,
      al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{500}; }),
      al_fx_sub(rem, w)
    );
  } else {
    const auto xar_msg = al_recv_timeout(int64_t{0}); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_is_pair(xar_m) && al_eq(al_head(xar_m), al_sym("raft-write-ok")) && true) {
        const auto r = al_tail(xar_m);
        if (al_truthy(fixnump(r)) && (r == ref)) {
          return ResBool{true};
        }
      }
      if (const auto* xar_v = al_get_if<RaftReply>(xar_m)) {
        const auto r = xar_v->ref;
        const auto res = xar_v->res;
        if (r == ref) {
          return res;
        }
      }
      return std::nullopt;
    }
  }
}

/// Send one correlated control request to the router and await its typed result; fast-fails if router is dead.
// local
// effects: !actors
[[nodiscard]] std::optional<RaftResult> router_call(RaftCluster cluster, int64_t ref, RaftRouterMsg msg, int64_t timeout_ms) {
  const auto rt = cluster.router;
  if ((ref < int64_t{0}) || (!_x_acr_rt_pid_alive(rt))) {
    return std::nullopt;
  } else {
    (void)(drain_stale(ref));
    (void)(al_send(rt, msg));
    return await_reply(rt, ref, int64_t{25}, ((timeout_ms > int64_t{0}) ? timeout_ms : int64_t{0}));
  }
}

/// Sleep for ms milliseconds without consuming any mailbox message.
// local
// effects: !actors
[[nodiscard]] bool sleep_ms(int64_t ms) {
  const auto xar_msg = al_recv_timeout(ms); // recv-match
  if (al_is_null(xar_msg)) {
    return true;
  } else {
    return false;
  }
}

/// Route one client request (target -1 = discovered leader) with a strict per-attempt deadline; fast-fails if router died.
// local
// effects: !actors
[[nodiscard]] std::optional<RaftResult> client_call(RaftCluster cluster, int64_t target, RaftClientReq req, int64_t budget) {
  const auto rt = cluster.router;
  if (!_x_acr_rt_pid_alive(rt)) {
    return std::nullopt;
  } else {
    const auto ref_2 = new_ref(cluster);
    if (ref_2 < int64_t{0}) {
      return std::nullopt;
    } else {
      (void)(drain_stale(ref_2));
      (void)(al_send(rt, RouterClient{al_self(), ref_2, target, req}));
      const auto res = await_reply(rt, ref_2, int64_t{25}, ((budget > int64_t{0}) ? budget : int64_t{0}));
      if (al_is_null(res)) {
        return std::nullopt;
      } else if ((budget > int64_t{20}) &&
        al_truthy([&]() -> AlVal {
          const auto xar_m = res;
          if (const auto* xar_v = al_get_if<ResNotLeader>(xar_m)) {
            (void)xar_v;
            return (target < int64_t{0});
          }
          if (const auto* xar_v = al_get_if<ResNotReady>(xar_m)) {
            (void)xar_v;
            return true;
          }
          return nullptr;
        }())) {
        (void)(sleep_ms(int64_t{15}));
        return client_call(cluster, target, req, al_fx_sub(budget, int64_t{20}));
      } else {
        return al_narrow<std::optional<RaftResult>>(res);
      }
    }
  }
}

/// Extract a boolean outcome; any other result or a timeout is nil (not acknowledged).
// local
[[nodiscard]] bool result_bool(std::optional<RaftResult> res) {
  if (al_is_null(res)) {
    return false;
  } else {
    const auto xar_m = res;
    if (const auto* xar_v = al_get_if<ResBool>(xar_m)) {
      const auto ok = xar_v->ok;
      return al_truthy(ok);
    }
    return false;
  }
}

/// Extract a read value; redirects, timeouts and other results are nil.
// local
[[nodiscard]] std::optional<std::string> result_val(std::optional<RaftResult> res) {
  if (al_is_null(res)) {
    return std::nullopt;
  } else {
    const auto xar_m = res;
    if (const auto* xar_v = al_get_if<ResVal>(xar_m)) {
      const auto v = xar_v->val;
      return v;
    }
    return std::nullopt;
  }
}

/// Start n autonomous replicas plus the router (in-memory) and wait (up to 3 s) for an elected leader.
// effects: !actors
[[nodiscard]] RaftCluster raft_cluster_start(int64_t n) {
  if (n <= int64_t{0}) {
    throw std::runtime_error(al_str("raft-cluster-start: n must be positive"));
  } else {
    const auto vs = rs::voters_init(n);
    const auto router = al_spawn(router_loop, al_list(initial_router_st(n, std::nullopt)));
    const auto nodes = spawn_nodes(int64_t{0}, n, vs, router, std::nullopt, {});
    const auto cluster = make_raftcluster(n, router);
    (void)(al_send(router, RouterAttach{nodes}));
    (void)(raft_await_leader(cluster, int64_t{3000}));
    return cluster;
  }
}

/// Start n autonomous replicas backed by durable CRC32C WAL & disk snapshots in data-dir.
/// Recovers term, vote, snapshot, log, and membership when restarted from an existing data-dir.
// effects: (!fs !actors !try)
[[nodiscard]] RaftCluster raft_start_persistent(int64_t n, std::string data_dir) {
  if (n <= int64_t{0}) {
    throw std::runtime_error(al_str("raft-start-persistent: n must be positive"));
  } else {
    const auto vs = rs::voters_init(n);
    const auto store = rs::raft_store_actor_start(data_dir);
    const auto router = al_spawn(router_loop, al_list(initial_router_st(n, store)));
    const auto nodes = spawn_nodes(int64_t{0}, n, vs, router, store, {});
    const auto cluster = make_raftcluster(n, router);
    (void)(al_send(router, RouterAttach{nodes}));
    (void)(raft_await_leader(cluster, int64_t{3000}));
    return cluster;
  }
}

/// Add voter node-id via Raft §6 single-server dynamic membership change (spawning node-id if needed).
// effects: !actors
[[nodiscard]] bool raft_add_voter(RaftCluster cluster, int64_t node_id, int64_t timeout_ms) {
  if (!(result_bool(rcall(cluster, routerspawnnode, node_id)))) {
    return false;
  } else {
    return result_bool(
      client_call(
        cluster,
        int64_t{-1},
        ClientWrite{std::make_tuple(al_sym("cfg-add"), al_str(node_id), "", "")},
        timeout_ms
      )
    );
  }
}

/// Submit an AddVoter config change directly to target-id (rejects overlapping uncommitted config changes).
// effects: !actors
[[nodiscard]] bool raft_add_voter_on(RaftCluster cluster, int64_t target_id, int64_t node_id, int64_t timeout_ms) {
  if (!(result_bool(rcall(cluster, routerspawnnode, node_id)))) {
    return false;
  } else {
    return result_bool(
      client_call(
        cluster,
        target_id,
        ClientWrite{std::make_tuple(al_sym("cfg-add"), al_str(node_id), "", "")},
        timeout_ms
      )
    );
  }
}

/// Remove voter node-id via Raft §6 single-server dynamic membership change (leader steps down on self-removal).
// effects: !actors
[[nodiscard]] bool raft_remove_voter(RaftCluster cluster, int64_t node_id, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      int64_t{-1},
      ClientWrite{std::make_tuple(al_sym("cfg-rem"), al_str(node_id), "", "")},
      timeout_ms
    )
  );
}

/// Submit a RemoveVoter config change directly to target-id.
// effects: !actors
[[nodiscard]] bool raft_remove_voter_on(RaftCluster cluster, int64_t target_id, int64_t node_id, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      target_id,
      ClientWrite{std::make_tuple(al_sym("cfg-rem"), al_str(node_id), "", "")},
      timeout_ms
    )
  );
}

/// Return the cluster's current active voter ID list.
// effects: !actors
[[nodiscard]] std::vector<int64_t> raft_voters(RaftCluster cluster) {
  return rcall_as(cluster, routergetvoters, nullptr, nullptr, ResVoters{vs}, vs);
}

/// Return one replica's current active voter ID list.
// effects: !actors
[[nodiscard]] std::vector<int64_t> raft_node_voters(RaftCluster cluster, int64_t node_id) {
  return rcall_as(cluster, routernodevoters, node_id(), nullptr, ResVoters{vs}, vs);
}

/// Linearizable put via the discovered leader; nil means not acknowledged within timeout-ms.
// effects: !actors
[[nodiscard]] bool raft_kv_put(RaftCluster cluster, std::string key, std::string val, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      int64_t{-1},
      ClientWrite{std::make_tuple(al_sym("put"), key, val, "")},
      timeout_ms
    )
  );
}

/// Put submitted directly to one replica (fails on followers, stale or minority leaders).
// effects: !actors
[[nodiscard]] bool raft_kv_put_on(RaftCluster cluster, int64_t node_id, std::string key, std::string val, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      node_id,
      ClientWrite{std::make_tuple(al_sym("put"), key, val, "")},
      timeout_ms
    )
  );
}

/// Linearizable ReadIndex get via the discovered leader (nil when absent or unavailable).
// effects: !actors
[[nodiscard]] std::optional<std::string> raft_kv_get(RaftCluster cluster, std::string key, int64_t timeout_ms) {
  return result_val(client_call(cluster, int64_t{-1}, ClientRead{key}, timeout_ms));
}

/// ReadIndex get on one replica (nil on followers, partitioned or not-yet-ready leaders).
// effects: !actors
[[nodiscard]] std::optional<std::string> raft_kv_get_on(RaftCluster cluster, int64_t node_id, std::string key, int64_t timeout_ms) {
  return result_val(client_call(cluster, node_id, ClientRead{key}, timeout_ms));
}

/// Replicated delete via the discovered leader.
// effects: !actors
[[nodiscard]] bool raft_kv_del(RaftCluster cluster, std::string key, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      int64_t{-1},
      ClientWrite{std::make_tuple(al_sym("del"), key, "", "")},
      timeout_ms
    )
  );
}

/// Replicated delete submitted directly to one replica.
// effects: !actors
[[nodiscard]] bool raft_kv_del_on(RaftCluster cluster, int64_t node_id, std::string key, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      node_id,
      ClientWrite{std::make_tuple(al_sym("del"), key, "", "")},
      timeout_ms
    )
  );
}

/// Atomic compare-and-set through the replicated log (t only when committed and matched).
// effects: !actors
[[nodiscard]] bool raft_kv_cas(RaftCluster cluster, std::string key, std::string expected, std::string new_val, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      int64_t{-1},
      ClientWrite{std::make_tuple(al_sym("cas"), key, expected, new_val)},
      timeout_ms
    )
  );
}

/// Atomic compare-and-set submitted directly to one replica.
// effects: !actors
[[nodiscard]] bool raft_kv_cas_on(RaftCluster cluster, int64_t node_id, std::string key, std::string expected, std::string new_val, int64_t timeout_ms) {
  return result_bool(
    client_call(
      cluster,
      node_id,
      ClientWrite{std::make_tuple(al_sym("cas"), key, expected, new_val)},
      timeout_ms
    )
  );
}

/// Split the transport into group-a, group-b, and a third group of all unlisted nodes.
// effects: !actors
[[nodiscard]] bool raft_partition(RaftCluster cluster, std::vector<int64_t> group_a, std::vector<int64_t> group_b) {
  return result_bool(rcall(cluster, routerpartition, group_a, group_b));
}

/// Restore full transport connectivity.
// effects: !actors
[[nodiscard]] bool raft_heal(RaftCluster cluster) {
  return result_bool(rcall(cluster, routerheal));
}

/// Crash one replica: it stops participating but keeps persistent state for restart.
// effects: !actors
[[nodiscard]] bool raft_kill_node(RaftCluster cluster, int64_t id) {
  return result_bool(rcall(cluster, routeralive, id, nullptr));
}

/// Restart one replica; it catches up from AppendEntries or an InstallSnapshot.
// effects: !actors
[[nodiscard]] bool raft_restart_node(RaftCluster cluster, int64_t id) {
  return result_bool(rcall(cluster, routeralive, id, true));
}

/// Enable deterministic transport chaos: drop, duplicate, or reorder every k-th peer RPC (0 = off).
// effects: !actors
[[nodiscard]] bool raft_set_chaos(RaftCluster cluster, int64_t drop_every, int64_t dup_every, int64_t reorder_every) {
  return result_bool(rcall(cluster, routerchaos, drop_every, dup_every, reorder_every));
}

/// Return #(forwarded dropped duplicated reordered) peer RPC counters, or nil on timeout.
// effects: !actors
[[nodiscard]] std::optional<std::tuple<int64_t, int64_t, int64_t, int64_t>> raft_chaos_stats(RaftCluster cluster) {
  return rcall_as(
    cluster,
    routerstats,
    nullptr,
    nullptr,
    ResStats{f, d, u, r},
    std::vector<AlVal>{f, d, u, r}
  );
}

/// Return the discovered majority-backed leader id, or -1 while none is known.
// effects: !actors
[[nodiscard]] int64_t raft_leader(RaftCluster cluster) {
  return rcall_as(cluster, routerleader, nullptr, int64_t{-1}, ResLeader{id}, id);
}

/// Poll for a majority-backed leader for up to timeout-ms, returning -1 immediately if the router stopped.
// effects: !actors
[[nodiscard]] int64_t raft_await_leader(RaftCluster cluster, int64_t timeout_ms) {
  if (!_x_acr_rt_pid_alive(cluster.router)) {
    return int64_t{-1};
  } else {
    const auto lid = raft_leader(cluster);
    if ((lid >= int64_t{0}) ||
      (timeout_ms <= int64_t{0}) ||
      (!_x_acr_rt_pid_alive(cluster.router))) {
      return lid;
    } else {
      (void)(sleep_ms(int64_t{10}));
      return raft_await_leader(cluster, al_fx_sub(timeout_ms, int64_t{10}));
    }
  }
}

/// Return a snapshot of one replica's Raft state (alive is nil while crashed), or nil.
// effects: !actors
[[nodiscard]] std::optional<RaftNodeState> raft_node_state(RaftCluster cluster, int64_t id) {
  return rcall_as(cluster, routerinspect, id(), nullptr, ResState{st}, st);
}

/// Compact the discovered leader at lastApplied; lagging peers then receive InstallSnapshot.
// effects: !actors
[[nodiscard]] bool raft_snapshot(RaftCluster cluster) {
  return result_bool(rcall(cluster, routersnapshot));
}

/// Stop the router and every replica actor, consuming router's DOWN notice so follow-up calls see it dead at once.
// effects: !actors
[[nodiscard]] bool raft_cluster_stop(RaftCluster cluster) {
  const auto rt = cluster.router;
  if (!_x_acr_rt_pid_alive(rt)) {
    return false;
  } else {
    const auto ref_2 = new_ref(cluster);
    if (ref_2 < int64_t{0}) {
      return false;
    } else {
      (void)(drain_stale(ref_2));
      (void)(al_monitor(rt));
      (void)(al_send(rt, RouterStop{al_self(), ref_2}));
      const auto xar_msg = al_recv_timeout(int64_t{2000}); // recv-match
      if (al_is_null(xar_msg)) {
        return false;
      } else {
        const auto xar_m = al_at_c<1>(xar_msg);
        if (const auto* xar_v = al_get_if<RaftReply>(xar_m)) {
          const auto r = xar_v->ref;
          const auto res = xar_v->res;
          if (r == ref_2) {
            {
              const auto xar_msg_2 = al_recv_timeout(int64_t{2000}); // recv-match
              if (al_is_null(xar_msg_2)) {
                (void)(nullptr);
              } else {
                const auto xar_m_2 = al_at_c<1>(xar_msg_2);
                bool xar_mdone = false;
                if (!xar_mdone && ((al_is_pair(xar_m_2) &&
                  al_eq(al_head(xar_m_2), al_sym("down")) &&
                  (al_is_pair(al_tail(xar_m_2)) &&
                    (al_is_pair(al_tail(al_tail(xar_m_2))) && al_is_null(al_tail(al_tail(al_tail(xar_m_2))))))))) {
                  const auto p = al_head(al_tail(xar_m_2));
                  if (al_equal(p, rt)) {
                    xar_mdone = true;
                    (void)(true);
                  }
                }
              }
            }
            return result_bool(res);
          }
        }
        if (al_is_pair(xar_m) &&
          al_eq(al_head(xar_m), al_sym("down")) &&
          (al_is_pair(al_tail(xar_m)) &&
            (al_is_pair(al_tail(al_tail(xar_m))) && al_is_null(al_tail(al_tail(al_tail(xar_m))))))) {
          const auto p = al_head(al_tail(xar_m));
          if (al_equal(p, rt)) {
            return false;
          }
        }
        return false;
      }
    }
  }
}

}  // namespace acr_raft

