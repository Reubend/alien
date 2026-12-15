// [Alien pure view (cpp) | 162 fns, 0 structs | 46 effectful]
// effects: sys-exec=13, spawn=1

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
inline AlVal al_recv() { return nullptr; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }

/// List of string tokens (argument vectors, generator pools, variable names, lines).
using XafzStrList = std::vector<std::string>;

/// In-scope generated variable binding paired with its fix61-safety flag.
using XafzVarEntry = std::pair<std::string, bool>;

/// Lexical environment of generated integer variables.
using XafzVarList = std::vector<XafzVarEntry>;

/// Map from string case ID to formatted JIT output string.
using XafzStrMap = std::unordered_map<std::string, std::string>;

/// Heterogeneous runtime configuration map for fuzz flags and helper binary paths.
using XafzCfg = std::unordered_map<std::string, AlVal>;

/// Sampled JIT-batch case pairing case index with Alien source text.
using XafzEvalCase = std::pair<int64_t, std::string>;

/// List of sampled JIT-batch cases to cross-check against alien-eval.
using XafzEvalCaseList = std::vector<XafzEvalCase>;

/// Success/failure status paired with a string payload (path or diagnostic message).
using XafzOkStr = std::pair<bool, std::string>;

/// Success/failure status paired with an optional payload or diagnostic value.
using XafzOkAny = std::pair<bool, AlVal>;

/// List of actor pool job descriptors.
using XafzJobList = std::vector<std::vector<AlVal>>;

/// Curated self-test case descriptor #(mode name src).
using XafzCuratedCase = std::tuple<int64_t, std::string, std::string>;

/// List of curated self-test case descriptors.
using XafzCuratedList = std::vector<XafzCuratedCase>;

/// Active-worker job metadata #(idx case-id).
using XafzJobMetaT = std::tuple<int64_t, std::string>;

/// Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
using XafzWorkerRes = std::tuple<int64_t, std::string, std::optional<std::string>, int64_t, int64_t, std::string>;

/// Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
using XafzPoolRes = std::tuple<std::string, std::optional<std::string>, int64_t, int64_t, std::string>;

/// List of worker actor process IDs in the bounded parallel pool.
using XafzPidList = std::vector<AlPid<>>;

/// Map from worker actor PID to active job metadata.
using XafzActiveMap = std::unordered_map<AlPid<>, XafzJobMetaT>;

/// Map from deterministic job index to settled worker result tuple.
using XafzPoolResMap = std::unordered_map<int64_t, XafzPoolRes>;

/// Pure predicate over an ASCII byte code for string scanning helpers.
using XafzBytePred = std::function<bool(int64_t)>;

[[nodiscard]] std::tuple<int64_t, int64_t, std::string> xaf_gen_int_expr(int64_t seed, int64_t depth, XafzVarList vars, int64_t vid, bool fix_only);
[[nodiscard]] std::tuple<bool, XafzStrMap, int64_t, std::optional<std::string>> xaf_parse_batch_out_loop(std::string text, int64_t i, int64_t n, int64_t exp_n, int64_t exp_t2, XafzStrMap res_map, bool ok_p, int64_t t2_cnt);
[[nodiscard]] XafzOkAny xaf_parse_args_loop(XafzStrList args, XafzCfg cfg);

/// Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
/// VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
// macro
[[nodiscard]] AlVal xafz_m_gen_chain(auto sv, auto depth, auto vars, auto fix, auto names, auto out, const std::vector<AlVal>& body) {
  if (al_is_null(names)) {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(
        sexp(al_unquote(al_head(out)), al_unquote(al_head(sv))),
        sexp(al_unquote(al_head(al_tail(out))), al_unquote(al_head(al_tail(sv))))
      ),
      al_unquote_splice(body)
    ));
  } else {
    return al_quasiquote(sexp(
      al_sym("bind"),
      sexp(al_sym("s#"), al_sym("v#"), al_unquote(al_head(names))),
      sexp(
        al_sym("xaf-gen-int-expr"),
        al_unquote(al_head(sv)),
        al_unquote(depth),
        al_unquote(vars),
        al_unquote(al_head(al_tail(sv))),
        al_unquote(fix)
      ),
      sexp(
        al_sym("xafz-m-gen-chain"),
        sexp(al_sym("s#"), al_sym("v#")),
        al_unquote(depth),
        al_unquote(vars),
        al_unquote(fix),
        al_unquote(al_tail(names)),
        al_unquote(out),
        al_unquote_splice(body)
      )
    ));
  }
}

/// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
[[nodiscard]] bool xaf_is_ws(int64_t cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Check whether a byte code is an ASCII newline byte (LF or CR).
[[nodiscard]] bool xaf_is_nl(int64_t cc) {
  return ((cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate.
// effects: !e
[[nodiscard]] int64_t xaf_scan_left_while(std::string s, int64_t idx, int64_t n, std::function<bool(int64_t)> pred) {
  if (idx >= n) {
    return n;
  } else if (al_truthy(pred(al_at(s, idx)))) {
    return xaf_scan_left_while(s, al_fx_add(idx, int64_t{1}), n, pred);
  } else {
    return idx;
  }
}

/// Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate.
// effects: !e
[[nodiscard]] int64_t xaf_scan_right_while(std::string s, int64_t end, int64_t lo, std::function<bool(int64_t)> pred) {
  if (end <= lo) {
    return lo;
  } else if (al_truthy(pred(al_at(s, al_fx_sub(end, int64_t{1}))))) {
    return xaf_scan_right_while(s, al_fx_sub(end, int64_t{1}), lo, pred);
  } else {
    return end;
  }
}

/// Advance past leading ASCII whitespace to find the first non-blank index.
[[nodiscard]] int64_t xaf_trim_left(std::string s, int64_t idx, int64_t n) {
  return xaf_scan_left_while(s, idx, n, xaf_is_ws);
}

/// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
[[nodiscard]] int64_t xaf_trim_right(std::string s, int64_t end, int64_t lo) {
  return xaf_scan_right_while(s, end, lo, xaf_is_ws);
}

/// Strip leading and trailing ASCII whitespace from captured tool output.
[[nodiscard]] std::string xaf_trim(std::string s) {
  const auto n = al_len(s);
  const auto lo = xaf_trim_left(s, int64_t{0}, n);
  const auto hi = xaf_trim_right(s, n, lo);
  if (lo >= hi) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Test whether a substring appears anywhere in a string (used for output/axiom checks).
[[nodiscard]] bool xaf_contains(std::string hay, std::string needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Truncate diagnostic output to a bounded prefix for compact failure reports.
[[nodiscard]] std::string xaf_trunc(std::string s, int64_t maxn) {
  if (al_len(s) <= maxn) {
    return s;
  } else {
    return al_sub(s, int64_t{0}, maxn);
  }
}

/// Join a directory and relative filename with a single slash separator.
[[nodiscard]] std::string xaf_path_join(std::string dir, std::string name) {
  const auto n = al_len(dir);
  if (n == int64_t{0}) {
    return name;
  } else if (al_at(dir, al_fx_sub(n, int64_t{1})) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors.
// effects: (!fs-ro !try)
[[nodiscard]] bool xaf_executable_p(std::string path) {
  const auto sr = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
  return ((!al_is_null(st)) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// effects: !io
[[nodiscard]] AlVal xaf_ms_since(AlVal t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow.
[[nodiscard]] std::optional<int64_t> xaf_parse_uint_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return std::nullopt;
      } else {
        return xaf_parse_uint_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts.
[[nodiscard]] std::optional<int64_t> xaf_parse_uint(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return std::nullopt;
  } else {
    return xaf_parse_uint_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Return the element at a zero-based index in a list, or default if out of range.
template <typename A = AlVal>
[[nodiscard]] A xaf_nth_list_or(std::vector<A> xs, int64_t idx, A default_) {
  if (idx <= int64_t{0}) {
    return al_list_head_or(xs, default_);
  } else if (al_list_empty(xs)) {
    return default_;
  } else {
    return xaf_nth_list_or(al_tail(xs), al_fx_sub(idx, int64_t{1}), default_);
  }
}

/// Return the element at a zero-based index in a list, or nil if out of range.
template <typename A = AlVal>
[[nodiscard]] std::optional<A> xaf_nth_list(std::vector<A> xs, int64_t idx) {
  if (al_list_empty(xs)) {
    return std::nullopt;
  } else if (idx <= int64_t{0}) {
    return al_head(xs);
  } else {
    return xaf_nth_list(al_tail(xs), al_fx_sub(idx, int64_t{1}));
  }
}

/// Tail-recursive accumulator helper counting elements in a list.
template <typename A = AlVal>
[[nodiscard]] int64_t xaf_list_len_loop(std::vector<A> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xaf_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  }
}

/// Compute the length of a list without deep call-stack growth.
template <typename A = AlVal>
[[nodiscard]] int64_t xaf_list_len(std::vector<A> xs) {
  return xaf_list_len_loop(xs, int64_t{0});
}

/// Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation.
[[nodiscard]] XafzVarList xaf_filter_fix_vars(XafzVarList vars, XafzStrList seen, XafzVarList acc) {
  if (al_list_empty(vars)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(vars);
    const auto nm = al_head(ent);
    if (al_truthy(al_member(nm, seen))) {
      return xaf_filter_fix_vars(al_tail(vars), seen, acc);
    } else {
      return xaf_filter_fix_vars(
        al_tail(vars),
        al_cons(nm, seen),
        al_if(al_truthy(al_tail(ent)), [&]() { return al_cons(ent, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value.
[[nodiscard]] std::tuple<int64_t, int64_t> xaf_rng_next(int64_t seed) {
  const auto s0 = (seed & int64_t{4294967295LL});
  const auto s1 = al_if((s0 == int64_t{0}), [&]() { return int64_t{2463534242LL}; }, [&]() { return s0; });
  const auto x1 = ((s1 ^ al_shl(s1, int64_t{13})) & int64_t{4294967295LL});
  const auto x2 = (x1 ^ al_shr(x1, int64_t{17}));
  const auto x3 = ((x2 ^ al_shl(x2, int64_t{5})) & int64_t{4294967295LL});
  return std::make_tuple(x3, (x3 & int64_t{2147483647}));
}

/// Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream.
[[nodiscard]] std::tuple<int64_t, int64_t> xaf_rng_range(int64_t seed, int64_t n) {
  const auto [s2, r] = xaf_rng_next(seed);
  return std::make_tuple(s2, al_if((n <= int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_mod(r, n); }));
}

/// Select a random element from a list using the pure PRNG stream, returning default if empty.
template <typename A = AlVal>
[[nodiscard]] std::tuple<int64_t, A> xaf_rng_pick_or(int64_t seed, std::vector<A> xs, A default_) {
  const auto n = xaf_list_len(xs);
  const auto [s2, idx] = xaf_rng_range(seed, n);
  return std::make_tuple(s2, xaf_nth_list_or(xs, idx, default_));
}

/// Select a random element from a list using the pure PRNG stream.
template <typename A = AlVal>
[[nodiscard]] std::tuple<int64_t, std::optional<A>> xaf_rng_pick(int64_t seed, std::vector<A> xs) {
  const auto n = xaf_list_len(xs);
  const auto [s2, idx] = xaf_rng_range(seed, n);
  return std::make_tuple(s2, xaf_nth_list(xs, idx));
}

/// Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes.
[[nodiscard]] XafzStrList xaf_int_boundary_pool() {
  return XafzStrList{
    "0",
    "1",
    "-1",
    "2",
    "-3",
    "7",
    "42",
    "1000",
    "1152921504606846975",
    "-1152921504606846976",
  };
}

/// Pool of small integer constants used for ADT leaves, struct fields, and stress parameters.
[[nodiscard]] XafzStrList xaf_small_int_pool() {
  return XafzStrList{"0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"};
}

/// Map an index to a generic arbitrary-precision integer comparison operator.
[[nodiscard]] std::string xaf_int_cmp_op(int64_t idx) {
  return xaf_nth_list_or(al_list("<", "<=", ">", ">=", "="), idx, std::string("<"));
}

/// Map an index to a fixnum-specialized comparison operator.
[[nodiscard]] std::string xaf_fx_cmp_op(int64_t idx) {
  return xaf_nth_list_or(al_list("fx<", "fx<=", "fx>", "fx>=", "fx="), idx, std::string("fx<"));
}

/// Map an index to a generic arbitrary-precision integer binary arithmetic operator.
[[nodiscard]] std::string xaf_int_bin_op(int64_t idx) {
  return xaf_nth_list_or(al_list("+", "-", "*"), idx, std::string("+"));
}

/// Map an index to a fixnum-specialized binary arithmetic operator.
[[nodiscard]] std::string xaf_fx_bin_op(int64_t idx) {
  return xaf_nth_list_or(al_list("fx+", "fx-", "fx*"), idx, std::string("fx+"));
}

/// Map an index to a fixnum-specialized bitwise operator.
[[nodiscard]] std::string xaf_fx_bit_op(int64_t idx) {
  return xaf_nth_list_or(al_list("fxand", "fxor", "fxxor"), idx, std::string("fxand"));
}

/// Pool of valid shift counts within [0, 63] for fixnum left/right shift testing.
[[nodiscard]] XafzStrList xaf_shift_amt_pool() {
  return XafzStrList{"0", "1", "2", "3", "5", "7", "13", "31", "59"};
}

/// Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_int_leaf(int64_t seed, XafzVarList vars, bool fix_only) {
  const auto pool = al_if(fix_only, [&]() { return xaf_filter_fix_vars(vars, {}, {}); }, [&]() { return vars; });
  const auto [s2, k] = xaf_rng_range(seed, int64_t{4});
  if ((!al_list_empty(pool)) && (k < int64_t{2})) {
    const auto [s3, ent] = xaf_rng_pick(s2, pool);
    return std::make_tuple(s3, ((!al_is_null(ent)) ? al_str(al_head(ent)) : al_str("0")));
  } else {
    return xaf_rng_pick_or(s2, xaf_int_boundary_pool(), std::string("0"));
  }
}

/// Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
/// seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, std::string> xaf_m_gen_bin_node(int64_t seed, int64_t depth, XafzVarList vars, int64_t vid, bool fix, std::string op) {
  const auto [s1, v1, e1] = xaf_gen_int_expr(seed, al_fx_sub(depth, int64_t{1}), vars, vid, fix);
  const auto [s2, v2, e2] = xaf_gen_int_expr(s1, al_fx_sub(depth, int64_t{1}), vars, v1, fix);
  return std::make_tuple(s2, v2, al_cat("(", op, " ", e1, " ", e2, ")"));
}

/// Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
/// fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let*/cond/case inside fx args).
/// Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
[[nodiscard]] std::tuple<int64_t, int64_t, std::string> xaf_gen_int_expr(int64_t seed, int64_t depth, XafzVarList vars, int64_t vid, bool fix_only) {
  if (depth <= int64_t{0}) {
    const auto [s2, leaf] = xaf_gen_int_leaf(seed, vars, fix_only);
    return std::make_tuple(s2, vid, leaf);
  } else {
    const auto [s2, mode] = xaf_rng_range(seed, (fix_only ? int64_t{9} : int64_t{13}));
    if (mode == int64_t{0}) {
      const auto [s3, leaf] = xaf_gen_int_leaf(s2, vars, fix_only);
      return std::make_tuple(s3, vid, leaf);
    } else if ((mode == int64_t{1}) || (mode == int64_t{2})) {
      const auto [s3, op_idx] = xaf_rng_range(s2, int64_t{3});
      return xaf_m_gen_bin_node(
        s3,
        depth,
        vars,
        vid,
        fix_only,
        (fix_only ? al_str(xaf_fx_bin_op(op_idx)) : al_str(xaf_int_bin_op(op_idx)))
      );
    } else if (mode == int64_t{3}) {
      const auto [s3, op_idx] = xaf_rng_range(s2, int64_t{5});
      const auto cop = al_if(fix_only, [&]() { return xaf_fx_cmp_op(op_idx); }, [&]() { return xaf_int_cmp_op(op_idx); });
      return xafz_m_gen_chain(
        s3(vid),
        al_fx_sub(depth, int64_t{1}),
        vars,
        fix_only,
        c1(c2, t1, t2),
        s7(v5),
        al_values(s7, v5, al_cat("(if (", cop, " ", c1, " ", c2, ") ", t1, " ", t2, ")"))
      );
    } else if (mode == int64_t{4}) {
      const auto [s3, op_idx] = xaf_rng_range(s2, int64_t{3});
      return xaf_m_gen_bin_node(s3, depth, vars, vid, true, xaf_fx_bin_op(op_idx));
    } else if (mode == int64_t{5}) {
      const auto [s3, op_idx] = xaf_rng_range(s2, int64_t{3});
      return xaf_m_gen_bin_node(s3, depth, vars, vid, true, xaf_fx_bit_op(op_idx));
    } else if (mode == int64_t{6}) {
      const auto [s3, sh_dir] = xaf_rng_range(s2, int64_t{2});
      const auto [s4, dyn_r] = xaf_rng_range(s3, int64_t{2});
      const auto op = ((sh_dir == int64_t{0}) ? "fxshl" : "fxshr");
      const auto [s5, v2, e1] = xaf_gen_int_expr(s4, al_fx_sub(depth, int64_t{1}), vars, vid, true);
      if (dyn_r == int64_t{0}) {
        const auto [s6, amt] = xaf_rng_pick_or(s5, xaf_shift_amt_pool(), std::string("0"));
        return std::make_tuple(s6, v2, al_cat("(", op, " ", e1, " ", amt, ")"));
      } else {
        const auto [s6, leaf] = xaf_gen_int_leaf(s5, vars, true);
        return std::make_tuple(s6, v2, al_cat("(", op, " ", e1, " (fxand ", leaf, " 63))"));
      }
    } else if (mode == int64_t{7}) {
      const auto [s3, dm_r] = xaf_rng_range(s2, int64_t{2});
      const auto op = ((dm_r == int64_t{0}) ? "fx/" : "fxmod");
      const auto [s4, v2, e1] = xaf_gen_int_expr(s3, al_fx_sub(depth, int64_t{1}), vars, vid, true);
      const auto [s5, dleaf] = xaf_gen_int_leaf(s4, vars, true);
      return std::make_tuple(s5, v2, al_cat("(", op, " ", e1, " (if (fx= ", dleaf, " 0) 1 ", dleaf, "))"));
    } else if (mode == int64_t{8}) {
      const auto op = (fix_only ? "fx-" : "-");
      const auto [s3, v2, e1] = xaf_gen_int_expr(s2, al_fx_sub(depth, int64_t{1}), vars, vid, fix_only);
      return std::make_tuple(s3, v2, al_cat("(", op, " ", e1, ")"));
    } else if (mode == int64_t{9}) {
      const auto dn = al_cat("v", al_str(vid));
      const auto vid1 = al_fx_add(vid, int64_t{1});
      const auto [s3, dm_r] = xaf_rng_range(s2, int64_t{2});
      const auto op = ((dm_r == int64_t{0}) ? "/" : "mod");
      const auto [s4, v2, e1] = xaf_gen_int_expr(s3, al_fx_sub(depth, int64_t{1}), vars, vid1, false);
      const auto [s5, v3, d1] = xaf_gen_int_expr(s4, al_fx_sub(depth, int64_t{1}), vars, v2, false);
      return std::make_tuple(s5, v3, al_cat("(let ((", dn, " ", d1, ")) (if (= ", dn, " 0) ", e1, " (", op, " ", e1, " ", dn, ")))"));
    } else if (mode == int64_t{10}) {
      const auto cd = al_if((depth > int64_t{1}), [&]() { return al_fx_sub(depth, int64_t{2}); }, [&]() { return int64_t{0}; });
      const auto [s3, op1] = xaf_rng_range(s2, int64_t{5});
      const auto [s4, op2] = xaf_rng_range(s3, int64_t{5});
      return xafz_m_gen_chain(
        s4(vid),
        cd,
        vars,
        nullptr,
        c1(c2, t1, c3, c4, t2, t3),
        s11(v8),
        al_values(s11, v8, al_cat("(cond ((", xaf_int_cmp_op(op1), " ", c1, " ", c2, ") ", t1, ") ", "((", xaf_int_cmp_op(op2), " ", c3, " ", c4, ") ", t2, ") ", "(t ", t3, "))"))
      );
    } else if (mode == int64_t{11}) {
      const auto cd = al_if((depth > int64_t{1}), [&]() { return al_fx_sub(depth, int64_t{2}); }, [&]() { return int64_t{0}; });
      const auto [s3, v2, sc] = xaf_gen_int_expr(s2, cd, vars, vid, true);
      return xafz_m_gen_chain(
        s3(v2),
        cd,
        vars,
        nullptr,
        b0(b1, b2, b3),
        s7(v6),
        al_values(s7, v6, al_cat("(case (fxand ", sc, " 3) (0 ", b0, ") (1 ", b1, ") (2 ", b2, ") (else ", b3, "))"))
      );
    } else {
      const auto [s3, kind] = xaf_rng_range(s2, int64_t{2});
      if (kind == int64_t{0}) {
        const auto n1 = al_cat("v", al_str(vid));
        const auto n2 = al_cat("v", al_str(al_fx_add(vid, int64_t{1})));
        const auto vid2 = al_fx_add(vid, int64_t{2});
        const auto [s4, f1r] = xaf_rng_range(s3, int64_t{2});
        const auto [s5, f2r] = xaf_rng_range(s4, int64_t{2});
        const auto f1 = (f1r == int64_t{0});
        const auto f2 = (f2r == int64_t{0});
        const auto [s6, v3, e1] = xaf_gen_int_expr(s5, al_fx_sub(depth, int64_t{1}), vars, vid2, al_truthy(f1));
        const auto [s7, v4, e2] = xaf_gen_int_expr(s6, al_fx_sub(depth, int64_t{1}), vars, v3, al_truthy(f2));
        const auto vars2 = al_cons(al_cons(n1, f1), al_cons(al_cons(n2, f2), vars));
        const auto [s8, v5, bd] = xaf_gen_int_expr(s7, al_fx_sub(depth, int64_t{1}), vars2, v4, false);
        return std::make_tuple(s8, v5, al_cat("(let ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")"));
      } else {
        const auto n1 = al_cat("v", al_str(vid));
        const auto vid1 = al_fx_add(vid, int64_t{1});
        const auto [s4, sh_r] = xaf_rng_range(s3, int64_t{3});
        const auto [s5, f1r] = xaf_rng_range(s4, int64_t{2});
        const auto [s6, f2r] = xaf_rng_range(s5, int64_t{2});
        const auto f1 = (f1r == int64_t{0});
        const auto f2 = (f2r == int64_t{0});
        const auto shad = ((sh_r == int64_t{0}) && (!al_list_empty(vars)));
        const auto n2 = al_if(al_truthy(shad), [&]() { return al_head(al_head(vars)); }, [&]() { return al_cat("v", al_str(vid1)); });
        const auto vid2 = al_if(al_truthy(shad), [&]() { return vid1; }, [&]() { return al_fx_add(vid1, int64_t{1}); });
        const auto [s7, v3, e1] = xaf_gen_int_expr(s6, al_fx_sub(depth, int64_t{1}), vars, vid2, al_truthy(f1));
        const auto vars1 = al_cons(al_cons(n1, f1), vars);
        const auto [s8, v4, e2] = xaf_gen_int_expr(s7, al_fx_sub(depth, int64_t{1}), vars1, v3, al_truthy(f2));
        const auto vars2 = al_cons(al_cons(n2, f2), vars1);
        const auto [s9, v5, bd] = xaf_gen_int_expr(s8, al_fx_sub(depth, int64_t{1}), vars2, v4, false);
        return std::make_tuple(s9, v5, al_cat("(let* ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")"));
      }
    }
  }
}

/// Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_int_prog(int64_t seed) {
  const auto hvars = al_list(al_cons("a", true), al_cons("b", true));
  const auto [s1, rk] = xaf_rng_pick_or(seed, al_list("1", "2", "3", "5", "7"), std::string("1"));
  const auto [s2, rn_raw] = xaf_rng_range(s1, int64_t{8});
  const auto [s3, rinit_raw] = xaf_rng_range(s2, int64_t{11});
  const auto [s4, v1, hbody] = xaf_gen_int_expr(s3, int64_t{2}, hvars, int64_t{0}, false);
  const auto [s5, v2, arg1] = xaf_gen_int_expr(s4, int64_t{2}, {}, v1, true);
  const auto [s6, v3, arg2] = xaf_gen_int_expr(s5, int64_t{2}, {}, v2, true);
  const auto [s7, v4, mbody] = xaf_gen_int_expr(s6, int64_t{3}, {}, v3, false);
  const auto rn = al_fx_add(rn_raw, int64_t{1});
  const auto src = al_string_join(al_list(
    "(def f-rec ((n i64) (acc i64)) -> i64",
    al_cat("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n ", rk, ")))))"),
    al_cat("(def f-help ((a i64) (b i64)) ", hbody, ")"),
    al_cat("(def fuzz-main () (+ (f-help ", arg1, " ", arg2, ") (+ (f-rec ", al_str(rn), " ", al_str(rinit_raw), ") ", mbody, ")))")
  ), "\n");
  return std::make_tuple(s7, src);
}

/// Recursively synthesize a random FTree ADT literal up to the requested nesting depth.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_ftree(int64_t seed, int64_t depth) {
  if (depth <= int64_t{0}) {
    const auto [s2, kind] = xaf_rng_range(seed, int64_t{3});
    if (kind == int64_t{0}) {
      return std::make_tuple(s2, "(FZero)");
    } else {
      const auto [s3, c] = xaf_rng_pick_or(s2, xaf_small_int_pool(), std::string("0"));
      return std::make_tuple(s3, al_cat("(FLeaf ", c, ")"));
    }
  } else {
    const auto [s2, kind] = xaf_rng_range(seed, int64_t{4});
    if (kind == int64_t{0}) {
      return std::make_tuple(s2, "(FZero)");
    } else if (kind == int64_t{1}) {
      const auto [s3, c] = xaf_rng_pick_or(s2, xaf_small_int_pool(), std::string("0"));
      return std::make_tuple(s3, al_cat("(FLeaf ", c, ")"));
    } else {
      const auto [s3, l] = xaf_gen_ftree(s2, al_fx_sub(depth, int64_t{1}));
      const auto [s4, r] = xaf_gen_ftree(s3, al_fx_sub(depth, int64_t{1}));
      return std::make_tuple(s4, al_cat("(FNode ", l, " ", r, ")"));
    }
  }
}

/// Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_adt_prog(int64_t seed) {
  const auto [s2, w1] = xaf_rng_pick_or(seed, xaf_small_int_pool(), std::string("0"));
  const auto [s3, w2] = xaf_rng_pick_or(s2, xaf_small_int_pool(), std::string("0"));
  const auto [s4, w3] = xaf_rng_pick_or(s3, xaf_small_int_pool(), std::string("0"));
  const auto [s5, w4] = xaf_rng_pick_or(s4, xaf_small_int_pool(), std::string("0"));
  const auto [s6, t1] = xaf_gen_ftree(s5, int64_t{3});
  const auto [s7, t2] = xaf_gen_ftree(s6, int64_t{2});
  const auto [s8, wild_kind] = xaf_rng_range(s7, int64_t{2});
  const auto [s9, use_update] = xaf_rng_range(s8, int64_t{2});
  const auto wild_tok = ((wild_kind == int64_t{0}) ? "_" : "t");
  const auto p_expr = al_if((use_update == int64_t{0}), [&]() { return al_cat("(make-fpair ", w1, " ", w2, ")"); }, [&]() { return al_cat("(fpair-with-a (make-fpair ", w1, " ", w2, ") ", w3, ")"); });
  const auto src = al_string_join(al_list(
    "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
    "(struct FPair (a i64) (b i64))",
    "(def eval-ft ((tr FTree)) -> i64",
    "  (match tr",
    al_cat("    ((FZero) ", w1, ")"),
    "    ((FLeaf v) v)",
    al_cat("    ((FNode (FLeaf x) (FLeaf y)) (+ ", w2, " (+ x y)))"),
    al_cat("    ((FNode (FLeaf x) _) (+ ", w3, " x))"),
    "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
    "(def mix-fp ((p FPair) (k i64)) -> i64",
    "  (+ (fpair-a p) (+ (fpair-b p) k)))",
    "(def nested-chk ((tr FTree)) -> i64",
    "  (match tr",
    al_cat("    ((FNode (FNode (FLeaf a) _) _) (+ a ", w4, "))"),
    "    ((FNode _ (FLeaf b)) b)",
    "    ((FLeaf v) v)",
    al_cat("    (", wild_tok, " ", w1, ")))"),
    "(def fuzz-main () -> i64",
    al_cat("  (let* ((tr1 ", t1, ")"),
    al_cat("         (tr2 ", t2, ")"),
    al_cat("         (fp ", p_expr, "))"),
    "    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))"
  ), "\n");
  return std::make_tuple(s9, src);
}

/// Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
/// Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_o2_stress_prog_ex(int64_t seed, bool for_jit) {
  const auto [s2, n_raw] = xaf_rng_range(seed, int64_t{20});
  const auto [s3, it_raw] = xaf_rng_range(s2, int64_t{35});
  const auto [s4, k1] = xaf_rng_pick_or(s3, xaf_small_int_pool(), std::string("0"));
  const auto [s5, k2] = xaf_rng_pick_or(s4, xaf_small_int_pool(), std::string("0"));
  const auto [s6, k3] = xaf_rng_pick_or(s5, xaf_small_int_pool(), std::string("0"));
  const auto [s7, licm_n] = xaf_rng_range(s6, int64_t{15});
  const auto vlen = al_fx_add(int64_t{8}, n_raw);
  const auto iters = al_fx_add(int64_t{12}, it_raw);
  const auto ln = al_fx_add(int64_t{3}, licm_n);
  const auto guard_var = (for_jit ? "licm-tmp" : "__xa_licm_0");
  const auto src = al_string_join(al_list(
    "(def- o2-let-shad ((x i64) (y i64) (z i64) g)",
    "  (let ((a (cons x y)) (fx+ g))",
    "    (fx+ (fx+ x y) (fx+ (car a) z))))",
    "(def- o2-let-clo ((x i64) (k i64))",
    "  (let* ((a (cons x k))",
    "         (f (let ((c (car a))) (lambda (u) (+ u c))))",
    "         (k (fx+ k 7)))",
    "    (list (funcall f k) (cdr a))))",
    "(def- o2-iv-loop ((i i64) (n i64) (v i64-vec) (m i64)) -> i64-vec",
    "  (if (fx>= i n) v",
    "    (o2-iv-loop (fx+ i 1) n (i64-vec-set v (fxmod i m) (fx+ i 1)) m)))",
    "(def- o2-fv-loop ((i i64) (n i64) (v f64-vec) (m i64)) -> f64-vec",
    "  (if (fx>= i n) v",
    "    (o2-fv-loop (fx+ i 1) n (f64-vec-set v (fxmod i m) (f64 (fx+ i 2))) m)))",
    "(def- o2-vv-loop ((i i64) (n i64) (v vec) (m i64)) -> vec",
    "  (if (fx>= i n) v",
    "    (o2-vv-loop (fx+ i 1) n (vec-set v (fxmod i m) (fx+ i 3)) m)))",
    "(def- o2-mk-f64-list ((n i64) (acc list)) -> list",
    "  (if (fx<= n 0) acc (o2-mk-f64-list (fx- n 1) (cons (f64 1) acc))))",
    "(def- o2-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
    "  (if (fx>= i n) acc (o2-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
    "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
    "  (if (fx<= n 0) (f64->int a)",
    "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
    "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
    "  (if (fx>= i n) acc",
    "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
    "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
    "  (if (fx<= n 0) (f64->int a)",
    al_cat("    (let ((", guard_var, " (f64+ a (f64 1))))"),
    al_cat("      (o2-licm-guard (f64+ (f64- (f64+ ", guard_var, " ", guard_var, ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
    "(def fuzz-main ()",
    al_cat("  (let* ((sh (o2-let-shad ", k1, " ", k2, " ", k3, " (lambda (u v) (+ u (* v 2)))))"),
    al_cat("         (cl (o2-let-clo ", k1, " ", k2, "))"),
    al_cat("         (iv0 (i64-vec-make ", al_str(vlen), " 5))"),
    al_cat("         (iv1 (o2-iv-loop 0 ", al_str(iters), " iv0 ", al_str(vlen), "))"),
    al_cat("         (fv0 (f64-vec-from-list (o2-mk-f64-list ", al_str(vlen), " nil)))"),
    al_cat("         (fv1 (o2-fv-loop 0 ", al_str(iters), " fv0 ", al_str(vlen), "))"),
    "         (vv0 (vec 0 0 0 0 0 0 0 0))",
    al_cat("         (vv1 (o2-vv-loop 0 ", al_str(iters), " vv0 8))"),
    "         (al0 (i64-vec-make 4 7))",
    "         (al1 (o2-iv-loop 0 4 al0 4))",
    al_cat("         (lh (o2-licm-hoist (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", al_str(ln), "))"),
    al_cat("         (lg (o2-licm-gpr 0 ", al_str(ln), " ", k3, " iv1 0))"),
    al_cat("         (lgr (o2-licm-guard (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", al_str(ln), ")))"),
    "    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
    "          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))"
  ), "\n");
  return std::make_tuple(s7, src);
}

/// Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing).
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_o2_stress_prog(int64_t seed) {
  return xaf_gen_o2_stress_prog_ex(seed, false);
}

/// Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing.
[[nodiscard]] XafzStrList xaf_adv_oob_pool() {
  return XafzStrList{"1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"};
}

/// Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try.
[[nodiscard]] XafzStrList xaf_adv_bad_pool() {
  return XafzStrList{"0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"};
}

/// Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_adv_pick_one(int64_t seed, [[maybe_unused]] int64_t idx) {
  const auto [s2, oob] = xaf_rng_pick_or(seed, xaf_adv_oob_pool(), std::string("1000"));
  const auto [s3, bad] = xaf_rng_pick_or(s2, xaf_adv_bad_pool(), std::string("0"));
  const auto [s4, kind] = xaf_rng_range(s3, int64_t{14});
  const auto expr = [&]() -> AlVal {
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-ref \"a\" ", oob, "))))");
        }
        case int64_t{1}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" ", oob, "))))");
        }
        case int64_t{2}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) ", oob, "))))");
        }
        case int64_t{3}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) ", oob, "))))");
        }
        case int64_t{4}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) ", oob, "))))");
        }
        case int64_t{5}:
        {
          return al_cat("(stringp (substring \"abc\" ", oob, " 2))");
        }
        case int64_t{6}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn ", bad, ") 0))))");
        }
        case int64_t{7}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (substring (adv-dyn ", bad, ") 0 1))))");
        }
        case int64_t{8}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-length (adv-dyn ", bad, ")))))");
        }
        case int64_t{9}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (char-code (adv-dyn ", bad, ")))))");
        }
        case int64_t{10}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn ", bad, ")))))");
        }
        case int64_t{11}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-append (adv-dyn ", bad, ") \"x\"))))");
        }
        case int64_t{12}:
        {
          return al_cat("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn ", bad, ") 0 \"a\"))))");
        }
        default: break;
      }
    }
    return al_cat("(adv-err-p (xa-try (lambda () (string-find (adv-dyn ", bad, ") \"a\" 0))))");
  }();
  return std::make_tuple(s4, expr);
}

/// Generate a list of k adversarial safety check expressions for a single fuzz program.
[[nodiscard]] std::tuple<int64_t, XafzStrList> xaf_adv_gen_list(int64_t seed, int64_t k, XafzStrList acc) {
  if (k <= int64_t{0}) {
    return std::make_tuple(seed, al_reverse(acc));
  } else {
    const auto [s2, e] = xaf_adv_pick_one(seed, k);
    return xaf_adv_gen_list(s2, al_fx_sub(k, int64_t{1}), al_cons(e, acc));
  }
}

/// Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_adv_prog(int64_t seed) {
  const auto [s2, checks] = xaf_adv_gen_list(seed, int64_t{7}, {});
  const auto all_chks = al_cons("(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))", al_cons("(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))", al_cons("(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))", al_cons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", checks))));
  const auto src = al_string_join(al_list(
    "(def adv-dyn (x) x)",
    "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
    "(def fuzz-main () !try",
    al_cat("  (list ", al_string_join(all_chks, " "), "))")
  ), "\n");
  return std::make_tuple(s2, src);
}

/// Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion.
[[nodiscard]] XafzStrList xaf_big_f64_mul_pool() {
  return XafzStrList{
    "1500000000",
    "2000000000",
    "2500000000",
    "3000000000",
    "4000000000",
    "-2000000000",
    "-3000000000",
  };
}

/// Pool of small prime multipliers for closure and multi-value stress expressions.
[[nodiscard]] XafzStrList xaf_small_coef_pool() {
  return XafzStrList{"2", "3", "5", "7", "11"};
}

/// First disjoint pool of string keys for HAMT map put/get/del stress.
[[nodiscard]] XafzStrList xaf_str_key_pool_a() {
  return XafzStrList{"\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""};
}

/// Second disjoint pool of string keys for HAMT map put/get/del stress.
[[nodiscard]] XafzStrList xaf_str_key_pool_b() {
  return XafzStrList{"\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""};
}

/// Third disjoint pool of string keys for HAMT map put/get/del stress.
[[nodiscard]] XafzStrList xaf_str_key_pool_c() {
  return XafzStrList{"\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""};
}

/// First disjoint pool of integer keys for HAMT map put/get/del stress.
[[nodiscard]] XafzStrList xaf_int_key_pool_a() {
  return XafzStrList{"-7", "-3", "101", "505"};
}

/// Second disjoint pool of integer keys for HAMT map put/get/del stress.
[[nodiscard]] XafzStrList xaf_int_key_pool_b() {
  return XafzStrList{"77", "202", "999", "-42"};
}

/// Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_jit_stress_prog(int64_t seed) {
  const auto [s1, k1] = xaf_rng_pick_or(seed, xaf_small_int_pool(), std::string("0"));
  const auto [s2, k2] = xaf_rng_pick_or(s1, xaf_small_int_pool(), std::string("0"));
  const auto [s3, k3] = xaf_rng_pick_or(s2, xaf_small_int_pool(), std::string("0"));
  const auto [s4, c1] = xaf_rng_pick_or(s3, xaf_small_coef_pool(), std::string("2"));
  const auto [s5, c2] = xaf_rng_pick_or(s4, xaf_small_coef_pool(), std::string("2"));
  const auto [s6, c3] = xaf_rng_pick_or(s5, xaf_small_coef_pool(), std::string("2"));
  const auto [s7, sk1] = xaf_rng_pick_or(s6, xaf_str_key_pool_a(), std::string("\"ka\""));
  const auto [s8, sk2] = xaf_rng_pick_or(s7, xaf_str_key_pool_b(), std::string("\"kb\""));
  const auto [s9, sk3] = xaf_rng_pick_or(s8, xaf_str_key_pool_c(), std::string("\"kc\""));
  const auto [s10, ik1] = xaf_rng_pick_or(s9, xaf_int_key_pool_a(), std::string("-7"));
  const auto [s11, ik2] = xaf_rng_pick_or(s10, xaf_int_key_pool_b(), std::string("77"));
  const auto [s12, big_mul] = xaf_rng_pick_or(s11, xaf_big_f64_mul_pool(), std::string("1500000000"));
  const auto [s13, mv_raw] = xaf_rng_range(s12, int64_t{12});
  const auto [s14, it_raw] = xaf_rng_range(s13, int64_t{141});
  const auto [s15, top_sh_kind] = xaf_rng_range(s14, int64_t{2});
  const auto [s16, bi_sh_kind] = xaf_rng_range(s15, int64_t{2});
  const auto mv_n = al_fx_add(int64_t{4}, mv_raw);
  const auto tco_iters = al_fx_add(int64_t{120}, it_raw);
  const auto top_sh_def = ((top_sh_kind == int64_t{0}) ? "(def i64-vec-len (x) (cat \"sh:\" (str x)))" : "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))");
  const auto bi_clo = al_if((bi_sh_kind == int64_t{0}), [&]() { return al_cat("(lambda (v) (cat \"v:\" (str (+ (* v ", c1, ") ", c2, "))))"); }, [&]() { return al_cat("(lambda (v) (+ (* v ", c1, ") ", c2, "))"); });
  const auto src = al_string_join(al_list(
    top_sh_def,
    al_cat("(def error (x) (if (numberp x) (+ x ", k1, ") 0))"),
    "(def- f-id (v) v)",
    "(def f-typed-id ((n int)) -> int n)",
    "(def f-shad-bi (vec-len x) (vec-len x))",
    "(def f-shad-fx (fx+ x y) (fx+ x y))",
    "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
    "(def- f-mv2 ((a i64) (b i64))",
    "  (values (+ a b) (- a b)))",
    "(def- f-mv3 ((n i64) (s i64) (p i64))",
    "  (if (fx<= n 0)",
    "    (values s p (+ s p))",
    al_cat("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n ", c2, ")))))"),
    "(def- f-mk-clo ((base i64) (mult i64))",
    "  (let ((tag (cons base mult)))",
    "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
    "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
    "  (if (fx>= i n)",
    "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
    "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
    "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
    "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
    "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
    "(def fuzz-main ()",
    al_cat("  (bind (mv-a mv-b) (f-mv2 ", k1, " ", k2, ")"),
    al_cat("    (bind (mv-s mv-p mv-t) (f-mv3 ", al_str(mv_n), " mv-a mv-b)"),
    al_cat("      (let* ((sh-top (f-id (i64-vec-len ", k2, ")))"),
    al_cat("             (sh-err (if nil \"dead\" (error ", k3, ")))"),
    al_cat("             (sh-bi (f-shad-bi ", bi_clo, " ", k1, "))"),
    al_cat("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v ", c3, "))) ", k2, " ", k3, "))"),
    al_cat("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id ", k2, ")))"),
    al_cat("             (clo (f-mk-clo ", k1, " ", c2, "))"),
    al_cat("             (fc1 (funcall clo ", k2, " ", k3, "))"),
    al_cat("             (fc2 (apply clo (list ", k3, " ", k1, ")))"),
    al_cat("             (m0 (map ", sk1, " ", k1, " ", ik1, " ", k2, "))"),
    al_cat("             (m1 (put (put m0 ", sk2, " ", k3, ") ", ik2, " (+ ", k1, " ", k2, ")))"),
    al_cat("             (m2 (del m1 ", sk1, "))"),
    al_cat("             (m3 (put (del m2 ", ik1, ") ", sk3, " (+ ", k2, " ", k3, ")))"),
    al_cat("             (m-res (list (get m0 ", sk1, ") (has m2 ", sk1, ") (has m1 ", sk1, ")"),
    al_cat("                          (get m3 ", sk2, ") (get m3 ", sk3, ") (has m3 ", ik1, ")"),
    al_cat("                          (get m3 ", ik2, ") (len m3)))"),
    al_cat("             (fi-sm (f64->int (f64+ (f64 ", k1, ") (f64* (f64 ", k2, ") (f64 ", c3, ")))))"),
    al_cat("             (ii-sm (int (f64- (f64 ", k3, ") (f64 ", k1, "))))"),
    al_cat("             (fb-big (f64* (f64 1000000000) (f64 ", big_mul, ")))"),
    "             (bi1 (f64->int fb-big))",
    "             (bi2 (int fb-big))",
    al_cat("             (bi-res (list bi1 (+ bi1 ", k1, ") bi2 (- bi2 ", k2, ") (+ bi1 bi2)))"),
    al_cat("             (tco-res (f-gc-tco 0 ", al_str(tco_iters), " nil (vec 0 0 0 0) (map) 0)))"),
    "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
    "              (list mv-a mv-b mv-s mv-p mv-t)",
    "              (list fc1 fc2) m-res",
    "              (list fi-sm ii-sm) bi-res tco-res)))))"
  ), "\n");
  return std::make_tuple(s16, src);
}

/// Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_wave2_prog(int64_t seed) {
  const auto [s1, k1_raw] = xaf_rng_range(seed, int64_t{25});
  const auto [s2, k2_raw] = xaf_rng_range(s1, int64_t{20});
  const auto [s3, bv_raw] = xaf_rng_range(s2, int64_t{30});
  const auto [s4, th_raw] = xaf_rng_range(s3, int64_t{20});
  const auto [s5, bkind] = xaf_rng_range(s4, int64_t{3});
  const auto [s6, cr1_raw] = xaf_rng_range(s5, int64_t{12});
  const auto [s7, cr2_raw] = xaf_rng_range(s6, int64_t{12});
  const auto [s8, act_raw] = xaf_rng_range(s7, int64_t{50});
  const auto [s9, u8_raw] = xaf_rng_range(s8, int64_t{100});
  const auto [s10, i32_raw] = xaf_rng_range(s9, int64_t{25});
  const auto [s11, f32_raw] = xaf_rng_range(s10, int64_t{5});
  const auto k1 = al_fx_add(k1_raw, int64_t{1});
  const auto k2 = al_fx_add(k2_raw, int64_t{1});
  const auto bv = al_fx_add(bv_raw, int64_t{1});
  const auto th = al_fx_add(th_raw, int64_t{1});
  const auto box_expr = [&]() -> AlVal {
    const auto xar_case_k = bkind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return "(WEmpty)";
        }
        case int64_t{1}:
        {
          return al_cat("(WFull ", al_str(bv), ")");
        }
        default: break;
      }
    }
    return al_cat("(WAlt ", al_str(bv), ")");
  }();
  const auto act_v = al_fx_add(act_raw, int64_t{1});
  const auto i32_v = al_fx_sub(i32_raw, int64_t{10});
  const auto f32_v = al_fx_add(f32_raw, int64_t{1});
  const auto src = al_string_join(al_list(
    "(module w2m",
    "  (export add-k mk-pair)",
    "  (def add-k ((x i64) (k i64)) -> i64",
    "    (requires (>= k 0))",
    "    (ensures (>= result x))",
    "    (+ x k))",
    "  (def mk-pair ((v i64)) -> (list i64)",
    "    (list v (+ v 1))))",
    "(import w2m :as wm)",
    "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
    "(struct (WPair a b) (fst a) (snd b))",
    "(defmacro w2-twice (x)",
    "  `(let ((g# ,x)) (+ g# g#)))",
    "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
    "  (if (fx>= i n) v",
    "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
    "      (w2-uniq-sum v2 (fx+ i 1) n))))",
    "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
    "  (vec-set v 0 (+ (vec-ref v 0) d)))",
    "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
    "  (match b",
    "    ((WEmpty) -1)",
    "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
    "    ((or (WFull x) (WAlt x)) x)))",
    "(def w2-catch ((n i64)) -> i64",
    "  (catch-return",
    "    (if (> n 5) (return-val (* n 3)) nil)",
    "    (+ n 1)))",
    "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
    "  (send parent (+ x 100)))",
    "(def fuzz-main () !actors",
    al_cat("  (let* ((m1 (wm/add-k ", al_str(k1), " ", al_str(k2), "))"),
    al_cat("         (m2 (car (wm/mk-pair ", al_str(k1), ")))"),
    al_cat("         (p (make-wpair ", al_str(k1), " ", al_str(k2), "))"),
    al_cat("         (mg1 (w2-match-guard ", box_expr, " ", al_str(th), "))"),
    al_cat("         (mg2 (w2-match-guard (WAlt ", al_str(al_fx_add(th, int64_t{5})), ") ", al_str(th), "))"),
    al_cat("         (mc (w2-twice ", al_str(k2), "))"),
    "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
    "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
    al_cat("         ((pv0 (!vec i64)) (vec ", al_str(k1), " ", al_str(k2), "))"),
    al_cat("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 ", al_str(k2), "))"),
    al_cat("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 ", al_str(f32_v), ")))"),
    al_cat("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 ", al_str(i32_v), "))"),
    al_cat("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 ", al_str(u8_raw), "))"),
    "         (inf (f64/ (f64 1) (f64 0)))",
    "         (ninf (f64/ (f64 -1) (f64 0)))",
    "         (nan (f64/ (f64 0) (f64 0)))",
    "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
    "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
    al_cat("         (cr (list (w2-catch ", al_str(cr1_raw), ") (w2-catch ", al_str(cr2_raw), ")))"),
    al_cat("         (w (spawn w2-act-worker (list (self) ", al_str(act_v), ")))"),
    "         (ar (recv)))",
    "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
    "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
    "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
  ), "\n");
  return std::make_tuple(s11, src);
}

/// Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps.
// local
[[nodiscard]] XafzCuratedList xaf_curated_cases_core() {
  return XafzCuratedList{
    std::vector<AlVal>{
      int64_t{0},
      "curated-int-boundary",
      al_string_join(al_list(
        "(def f-help ((a i64) (b i64)) -> i64",
        "  (if (fx< a b) (fx+ a 1) (fx- b 1)))",
        "(def fuzz-main ()",
        "  (let* ((x 1152921504606846975)",
        "         (y (- 0 1152921504606846976))",
        "         (z (fx+ x 1)))",
        "    (+ (+ x y) (+ z (f-help x 0)))))"
      ), "\n"),
    },
    std::vector<AlVal>{
      int64_t{1},
      "curated-adt-struct",
      al_string_join(al_list(
        "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
        "(struct FPair (a i64) (b i64))",
        "(def eval-ft ((tr FTree)) -> i64",
        "  (match tr",
        "    ((FZero) 0)",
        "    ((FLeaf v) v)",
        "    ((FNode (FLeaf x) (FLeaf y)) (+ x y))",
        "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
        "(def fuzz-main () -> i64",
        "  (let ((p (fpair-with-a (make-fpair 10 20) 30))",
        "        (tr (FNode (FLeaf 7) (FNode (FLeaf 8) (FZero)))))",
        "    (match tr",
        "      ((FNode (FLeaf a) (FNode (FLeaf b) _)) (+ (+ a b) (+ (fpair-a p) (fpair-b p))))",
        "      (t (eval-ft tr)))))"
      ), "\n"),
    },
    std::vector<AlVal>{
      int64_t{2},
      "curated-o2-stress",
      al_string_join(al_list(
        "(def- o2-shad ((x i64) (y i64) (z i64) g)",
        "  (let ((a (cons x y)) (fx+ g))",
        "    (fx+ (fx+ x y) (fx+ (car a) z))))",
        "(def- o2-iv ((i i64) (n i64) (v i64-vec)) -> i64-vec",
        "  (if (fx>= i n) v (o2-iv (fx+ i 1) n (i64-vec-set v i (fx* i 2)))))",
        "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
        "  (if (fx<= n 0) (f64->int a)",
        "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
        "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
        "  (if (fx>= i n) acc",
        "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
        "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
        "  (if (fx<= n 0) (f64->int a)",
        "    (let ((__xa_licm_0 (f64+ a (f64 1))))",
        "      (o2-licm-guard (f64+ (f64- (f64+ __xa_licm_0 __xa_licm_0) a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))",
        "(def fuzz-main ()",
        "  (let ((v (o2-iv 0 10 (i64-vec-make 10 0))))",
        "    (list (o2-shad 3 4 5 (lambda (u v) (+ u (* v 2)))) (i64-vec-sum v)",
        "          (o2-licm-hoist (f64 0) (f64 3) (f64 5) 4)",
        "          (o2-licm-gpr 0 6 3 v 0)",
        "          (o2-licm-guard (f64 0) (f64 3) (f64 5) 4))))"
      ), "\n"),
    },
    std::vector<AlVal>{
      int64_t{3},
      "curated-adv-safety",
      al_string_join(al_list(
        "(def adv-dyn (x) x)",
        "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
        "(def fuzz-main () !try",
        "  (list",
        "    (adv-err-p (xa-try (lambda () (string-ref \"a\" 1000))))",
        "    (adv-err-p (xa-try (lambda () (string-ref \"a\" -1000))))",
        "    (adv-err-p (xa-try (lambda () (string-ref (adv-dyn 0) 0))))",
        "    (adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
        "    (adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
        "    (adv-err-p (xa-try (lambda () (substring (adv-dyn 0) 0 1))))",
        "    (adv-err-p (xa-try (lambda () (char-code-at \"abc\" 99))))",
        "    (adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) 9))))))"
      ), "\n"),
    },
  };
}

/// Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO.
// local
[[nodiscard]] XafzCuratedList xaf_curated_cases_jit() {
  return XafzCuratedList{
    std::vector<AlVal>{
      int64_t{4},
      "curated-jit-shadow-hamt-mv",
      al_string_join(al_list(
        "(def i64-vec-len (x) (cat \"sh:\" (str x)))",
        "(def error (x) (if (numberp x) (+ x 11) 0))",
        "(def- f-id (v) v)",
        "(def f-typed-id ((n int)) -> int n)",
        "(def f-shad-bi (vec-len x) (vec-len x))",
        "(def f-shad-fx (fx+ x y) (fx+ x y))",
        "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
        "(def- f-mv2 ((a i64) (b i64)) (values (+ a b) (- a b)))",
        "(def- f-mv3 ((n i64) (s i64) (p i64))",
        "  (if (fx<= n 0) (values s p (+ s p))",
        "    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n 3)))))",
        "(def- f-mk-clo ((base i64) (mult i64))",
        "  (let ((tag (cons base mult)))",
        "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
        "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
        "  (if (fx>= i n)",
        "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
        "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
        "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
        "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
        "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
        "(def fuzz-main ()",
        "  (bind (mv-a mv-b) (f-mv2 17 5)",
        "    (bind (mv-s mv-p mv-t) (f-mv3 10 mv-a mv-b)",
        "      (let* ((sh-top (f-id (i64-vec-len 42)))",
        "             (sh-err (if nil \"dead\" (error 9)))",
        "             (sh-bi (f-shad-bi (lambda (v) (cat \"v:\" (str (+ v 5)))) 7))",
        "             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v 3))) 4 6))",
        "             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id 7)))",
        "             (clo (f-mk-clo 10 3))",
        "             (fc1 (funcall clo 4 5))",
        "             (fc2 (apply clo (list 6 7)))",
        "             (m0 (map \"alpha\" 10 -7 20))",
        "             (m1 (put (put m0 \"beta\" 30) 202 40))",
        "             (m2 (del m1 \"alpha\"))",
        "             (m3 (put (del m2 -7) \"gamma\" 50))",
        "             (m-res (list (get m0 \"alpha\") (has m2 \"alpha\") (has m1 \"alpha\")",
        "                          (get m3 \"beta\") (get m3 \"gamma\") (has m3 -7)",
        "                          (get m3 202) (len m3)))",
        "             (fi-sm (f64->int (f64+ (f64 7) (f64* (f64 11) (f64 3)))))",
        "             (ii-sm (int (f64- (f64 42) (f64 17))))",
        "             (fb-big (f64* (f64 1000000000) (f64 2000000000)))",
        "             (bi1 (f64->int fb-big))",
        "             (bi2 (int fb-big))",
        "             (bi-res (list bi1 (+ bi1 1) bi2 (+ bi2 2) (+ bi1 bi2)))",
        "             (tco-res (f-gc-tco 0 180 nil (vec 0 0 0 0) (map) 0)))",
        "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
        "              (list mv-a mv-b mv-s mv-p mv-t)",
        "              (list fc1 fc2) m-res",
        "              (list fi-sm ii-sm) bi-res tco-res)))))"
      ), "\n"),
    },
  };
}

/// Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors.
// local
[[nodiscard]] XafzCuratedList xaf_curated_cases_wave2() {
  return XafzCuratedList{
    std::vector<AlVal>{
      int64_t{5},
      "curated-wave2",
      al_string_join(al_list(
        "(module w2m",
        "  (export add-k mk-pair)",
        "  (def add-k ((x i64) (k i64)) -> i64",
        "    (requires (>= k 0))",
        "    (ensures (>= result x))",
        "    (+ x k))",
        "  (def mk-pair ((v i64)) -> (list i64)",
        "    (list v (+ v 1))))",
        "(import w2m :as wm)",
        "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
        "(struct (WPair a b) (fst a) (snd b))",
        "(defmacro w2-twice (x)",
        "  `(let ((g# ,x)) (+ g# g#)))",
        "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
        "  (if (fx>= i n) v",
        "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
        "      (w2-uniq-sum v2 (fx+ i 1) n))))",
        "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
        "  (vec-set v 0 (+ (vec-ref v 0) d)))",
        "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
        "  (match b",
        "    ((WEmpty) -1)",
        "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
        "    ((or (WFull x) (WAlt x)) x)))",
        "(def w2-catch ((n i64)) -> i64",
        "  (catch-return",
        "    (if (> n 5) (return-val (* n 3)) nil)",
        "    (+ n 1)))",
        "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
        "  (send parent (+ x 100)))",
        "(def fuzz-main () !actors",
        "  (let* ((m1 (wm/add-k 10 5))",
        "         (m2 (car (wm/mk-pair 7)))",
        "         (p (make-wpair 3 4))",
        "         (mg1 (w2-match-guard (WFull 20) 10))",
        "         (mg2 (w2-match-guard (WAlt 5) 10))",
        "         (mg3 (w2-match-guard (WEmpty) 10))",
        "         (mc (w2-twice 6))",
        "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
        "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
        "         ((pv0 (!vec i64)) (vec 10 20))",
        "         ((pv1 (!vec i64)) (w2-uniq-bump pv0 5))",
        "         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 2)))",
        "         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 5))",
        "         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 25))",
        "         (inf (f64/ (f64 1) (f64 0)))",
        "         (ninf (f64/ (f64 -1) (f64 0)))",
        "         (nan (f64/ (f64 0) (f64 0)))",
        "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
        "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
        "         (cr (list (w2-catch 10) (w2-catch 3)))",
        "         (w (spawn w2-act-worker (list (self) 23)))",
        "         (ar (recv)))",
        "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mg3 mc",
        "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
        "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
      ), "\n"),
    },
  };
}

/// Return the 6 deterministic curated regression programs run under --self-test across all generator families.
[[nodiscard]] XafzCuratedList xaf_curated_cases() {
  return al_append(xaf_curated_cases_core(), al_append(xaf_curated_cases_jit(), xaf_curated_cases_wave2()));
}

/// Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::optional<std::string> xaf_resolve_lean(std::optional<std::string> explicit_) {
  if (!al_is_null(explicit_)) {
    if (xaf_executable_p((*explicit_))) {
      return explicit_;
    } else {
      return std::nullopt;
    }
  } else {
    const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd), "");
    const auto found = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return xaf_trim(al_nth(int64_t{1}, ex)); }, [&]() { return ""; });
    if ((al_len(found) > int64_t{0}) && xaf_executable_p(found)) {
      return found;
    } else if (xaf_executable_p("/usr/local/bin/lean")) {
      return "/usr/local/bin/lean";
    } else if (xaf_executable_p("/usr/bin/lean")) {
      return "/usr/bin/lean";
    } else {
      return std::nullopt;
    }
  }
}

/// Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash.
// effects: !exec
[[nodiscard]] std::tuple<bool, std::string> xaf_run_cmd(XafzStrList argv, std::string label) {
  const auto res = al_sys_exec(al_cons("timeout", al_cons("-k", al_cons("5", al_cons("120", argv)))), "");
  const auto rc = al_nth(int64_t{0}, res);
  const auto out = al_nth(int64_t{1}, res);
  const auto err = al_nth(int64_t{2}, res);
  if (rc == int64_t{124}) {
    return std::make_tuple(false, al_cat(label, " TIMEOUT (120s) out=", xaf_trunc(out, int64_t{160}), " err=", xaf_trunc(err, int64_t{160})));
  } else if ((rc < int64_t{0}) || (rc >= int64_t{128})) {
    return std::make_tuple(false, al_cat(label, " SIGNAL CRASH rc=", al_str(rc), " out=", xaf_trunc(out, int64_t{160}), " err=", xaf_trunc(err, int64_t{160})));
  } else if (!(rc == int64_t{0})) {
    return std::make_tuple(false, al_cat(label, " failed rc=", al_str(rc), " out=", xaf_trunc(out, int64_t{160}), " err=", xaf_trunc(err, int64_t{160})));
  } else {
    return std::make_tuple(true, out);
  }
}

/// Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements.
[[nodiscard]] std::string xaf_format_lean_int(std::string s) {
  if ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{45})) {
    return al_cat("(", s, ")");
  } else {
    return s;
  }
}

/// Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel.
[[nodiscard]] int64_t xaf_find_nl(std::string s, int64_t i, int64_t n) {
  const auto hit = al_bytes_find_byte(s, i, int64_t{10});
  if ((hit < int64_t{0}) || (hit >= n)) {
    return n;
  } else {
    return hit;
  }
}

/// Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs.
[[nodiscard]] bool xaf_allowed_axiom_p(std::string ax) {
  return (al_equal(ax, "propext") || al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound"));
}

/// Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist.
[[nodiscard]] XafzOkAny xaf_check_axioms_csv(std::string s, int64_t i, int64_t n) {
  if (i > n) {
    return XafzOkAny{true, nullptr};
  } else {
    const auto comma = al_string_find(s, ",", i);
    const auto end = al_if((comma < int64_t{0}), [&]() { return n; }, [&]() { return comma; });
    const auto item = xaf_trim(al_sub(s, i, end));
    const auto nxt = al_if((comma < int64_t{0}), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return al_fx_add(comma, int64_t{1}); });
    if (al_len(item) == int64_t{0}) {
      return xaf_check_axioms_csv(s, nxt, n);
    } else if (xaf_allowed_axiom_p(item)) {
      return xaf_check_axioms_csv(s, nxt, n);
    } else {
      return XafzOkAny{nullptr, item};
    }
  }
}

/// Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report.
[[nodiscard]] XafzOkAny xaf_verify_oracle_axioms_loop(std::string text, int64_t i, int64_t n, bool found_ok) {
  if (i >= n) {
    if (found_ok) {
      return XafzOkAny{true, nullptr};
    } else {
      return XafzOkAny{nullptr, "missing #print axioms oracle_match report"};
    }
  } else {
    const auto nl = xaf_find_nl(text, i, n);
    const auto line = al_sub(text, i, nl);
    const auto nxt = al_if((nl < n), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return n; });
    const auto low = al_string_downcase(line);
    if (xaf_contains(low, "warning:")) {
      return XafzOkAny{nullptr, al_cat("lean emitted warning: ", xaf_trunc(line, int64_t{160}))};
    } else {
      const auto noax_p = xaf_contains(line, "'oracle_match' does not depend on any axioms");
      const auto dep_pos = al_string_find(line, "' depends on axioms: [", int64_t{0});
      if (al_truthy(noax_p)) {
        return xaf_verify_oracle_axioms_loop(text, nxt, n, true);
      } else if (dep_pos >= int64_t{0}) {
        const auto lb = al_fx_add(dep_pos, int64_t{22});
        const auto rb = al_string_find(line, "]", lb);
        if (rb < int64_t{0}) {
          return XafzOkAny{nullptr, al_cat("malformed axiom line: ", xaf_trunc(line, int64_t{160}))};
        } else {
          const auto chk = xaf_check_axioms_csv(al_sub(line, lb, rb), int64_t{0}, al_fx_sub(rb, lb));
          if (al_is_null(al_head(chk))) {
            return XafzOkAny{nullptr, al_cat("forbidden axiom in Lean oracle: ", al_tail(chk))};
          } else {
            return xaf_verify_oracle_axioms_loop(
              text,
              nxt,
              n,
              (found_ok || xaf_contains(line, "'oracle_match' depends on axioms:"))
            );
          }
        }
      } else {
        return xaf_verify_oracle_axioms_loop(text, nxt, n, found_ok);
      }
    }
  }
}

/// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
// local
[[nodiscard]] std::optional<std::string> xaf_proc_env_find(std::string buf, int64_t pos, int64_t n, std::string name, int64_t nlen) {
  if (pos >= n) {
    return std::nullopt;
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    const auto end = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return nul; });
    const auto elen = al_fx_sub(end, pos);
    if ((elen > nlen) &&
      (al_at(buf, al_fx_add(pos, nlen)) == int64_t{61}) &&
      al_string_eq_at(buf, pos, name)) {
      return al_sub(buf, al_fx_add(pos, al_fx_add(nlen, int64_t{1})), end);
    } else {
      return xaf_proc_env_find(buf, al_fx_add(end, int64_t{1}), n, name, nlen);
    }
  }
}

/// Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XafzOkStr xaf_proc_env_read() {
  const auto r = al_try([=]() -> std::string {
    return al_read_file("/proc/self/environ");
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return XafzOkStr{true, al_at_c<1>(r)};
  } else {
    return XafzOkStr{nullptr, ""};
  }
}

/// Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::optional<std::string> xaf_getenv(std::string name) {
  const auto pr = xaf_proc_env_read();
  if (al_truthy(al_head(pr))) {
    const auto buf = al_tail(pr);
    return xaf_proc_env_find(buf, int64_t{0}, al_len(buf), name, al_len(name));
  } else {
    return std::nullopt;
  }
}

/// Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR).
// local
[[nodiscard]] bool xaf_lean_path_dir_safe_p(std::string td) {
  return ((al_len(td) > int64_t{0}) &&
    (al_bytes_find_byte(td, int64_t{0}, int64_t{58}) < int64_t{0}) &&
    (al_bytes_find_byte(td, int64_t{0}, int64_t{0}) < int64_t{0}) &&
    (al_bytes_find_byte(td, int64_t{0}, int64_t{10}) < int64_t{0}) &&
    (al_bytes_find_byte(td, int64_t{0}, int64_t{13}) < int64_t{0}));
}

/// Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::string xaf_lean_path_env(std::string td) {
  const auto old = xaf_getenv("LEAN_PATH");
  if ((!al_is_null(old)) && (al_len(old) > int64_t{0})) {
    return al_cat("LEAN_PATH=", td, ":", old);
  } else {
    return al_cat("LEAN_PATH=", td);
  }
}

/// Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
/// Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_prepare_lean_prelude(std::string lean_tool, std::string td) {
  if ((!xaf_lean_path_dir_safe_p(td)) || (!al_truthy(al_head(xaf_proc_env_read())))) {
    return std::nullopt;
  } else {
    const auto probe_aln = xaf_path_join(td, "_prelude_probe.aln");
    const auto probe_lean = xaf_path_join(td, "_prelude_probe.lean");
    const auto pre_lean = xaf_path_join(td, "FuzzPrelude.lean");
    const auto w1 = al_try([=]() -> bool {
      return al_truthy(al_write_file(probe_aln, "(def fuzz-main () 0)\n"));
    });
    if (!(al_is_vec(w1) && al_eq(al_at_c<0>(w1), al_sym("ok")))) {
      return std::nullopt;
    } else {
      const auto [ok_ex, _msg_ex] = xaf_run_cmd(
        XafzStrList{
          lean_tool,
          "--file",
          probe_aln,
          "--module",
          "FuzzCheck",
          "--out",
          probe_lean,
        },
        "lean prelude probe"
      );
      if (al_is_null(ok_ex)) {
        return std::nullopt;
      } else {
        const auto st = al_sys_stat(probe_lean);
        if (al_is_null(st) ||
          al_truthy(al_nth(int64_t{3}, st)) ||
          (al_nth(int64_t{0}, st) <= int64_t{0})) {
          return std::nullopt;
        } else {
          const auto rr = al_try([=]() -> std::string {
            return al_read_file(probe_lean);
          });
          if (!(al_is_vec(rr) && al_eq(al_at_c<0>(rr), al_sym("ok")))) {
            return std::nullopt;
          } else {
            const auto psrc = al_at_c<1>(rr);
            const auto pos = al_string_find(psrc, "\ndef fuzz_main : AVal :=", int64_t{0});
            if (pos <= int64_t{0}) {
              return std::nullopt;
            } else {
              const auto prefix = al_sub(psrc, int64_t{0}, al_fx_add(pos, int64_t{1}));
              if (xaf_contains(prefix, "sorry")) {
                return std::nullopt;
              } else {
                const auto w2 = al_try([=]() -> bool {
                  return al_truthy(al_write_file(pre_lean, al_cat(prefix, "\nend FuzzCheck\n")));
                });
                if (al_is_vec(w2) && al_eq(al_at_c<0>(w2), al_sym("ok"))) {
                  return prefix;
                } else {
                  return std::nullopt;
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output.
// local
// effects: (!fs-ro !exec)
[[nodiscard]] bool xaf_compile_lean_prelude(std::string lean_bin, std::string td) {
  const auto pre_lean = xaf_path_join(td, "FuzzPrelude.lean");
  const auto olean = xaf_path_join(td, "FuzzPrelude.olean");
  const auto res = al_sys_exec(al_list(lean_bin, "-R", td, "-j", "4", "-o", olean, pre_lean), "");
  const auto rc = al_nth(int64_t{0}, res);
  const auto out = xaf_trim(al_nth(int64_t{1}, res));
  const auto err = xaf_trim(al_nth(int64_t{2}, res));
  if ((rc == int64_t{0}) && (al_len(out) == int64_t{0}) && (al_len(err) == int64_t{0})) {
    const auto st = al_sys_stat(olean);
    return ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      (al_nth(int64_t{0}, st) > int64_t{0}));
  } else {
    return false;
  }
}

/// Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_lean_extract_case(std::string lean_tool, std::string td, std::string case_id, std::string lp) {
  if (!xaf_executable_p(lean_tool)) {
    return al_cat(case_id, " Lean oracle requested but alien-lean unavailable");
  } else {
    const auto lean_file = xaf_path_join(td, al_cat(case_id, ".lean"));
    const auto [ok_ex, msg_ex] = xaf_run_cmd(
      XafzStrList{lean_tool, "--file", lp, "--module", "FuzzCheck", "--out", lean_file},
      al_cat(case_id, " alien-lean")
    );
    if (al_is_null(ok_ex)) {
      return msg_ex;
    } else {
      const auto st = al_sys_stat(lean_file);
      if ((!al_is_null(st)) &&
        (!(al_truthy(al_nth(int64_t{3}, st)))) &&
        (al_nth(int64_t{0}, st) > int64_t{0})) {
        return std::nullopt;
      } else {
        return al_cat(case_id, " alien-lean produced no output file: ", lean_file);
      }
    }
  }
}

/// Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
/// arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
/// falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
// local
[[nodiscard]] std::string xaf_lean_oracle_thm(std::string lsrc, std::string native_out) {
  const auto lint = xaf_format_lean_int(native_out);
  const auto has_typed = xaf_contains(lsrc, "def fuzz_main_typed");
  const auto has_fuel = xaf_contains(lsrc, "def fuzz_main (fuel : Nat)");
  const auto has_case = xaf_contains(lsrc, "aCaseHit");
  const auto has_fhelp = xaf_contains(lsrc, "def f_help");
  const auto has_nested = xaf_contains(lsrc, "def nested_chk");
  const auto has_mixfp = xaf_contains(lsrc, "def mix_fp");
  const auto case_lem = al_if(al_truthy(has_case), [&]() { return al_cat("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n", "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n", "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n", "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n", "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n", "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n", "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n"); }, [&]() { return ""; });
  const auto simp_args = al_cat("FuzzCheck.fuzz_main", (al_truthy(has_fhelp) ? ", FuzzCheck.f_help" : ""), (al_truthy(has_nested) ? ", FuzzCheck.nested_chk" : ""), (al_truthy(has_mixfp) ? ", FuzzCheck.mix_fp" : ""), (al_truthy(has_case) ? ", aCaseHit_int" : ""));
  const auto unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
  const auto tactic = al_cat("by\n  first\n  | decide\n  | decide +kernel\n", "  | (simp [", simp_args, "]; first | rfl | decide | ", unfold_dec, ")\n", "  | (simp only [", simp_args, "]; first | decide | ", unfold_dec, ")\n", "  | ", unfold_dec);
  const auto lhs = [&]() -> AlVal {
    if (al_truthy(has_typed)) {
      return "FuzzCheck.fuzz_main_typed";
    } else if (al_truthy(has_fuel)) {
      return "FuzzCheck.fuzz_main 100";
    } else {
      return "FuzzCheck.fuzz_main";
    }
  }();
  const auto rhs = al_if(al_truthy(has_typed), [&]() { return lint; }, [&]() { return al_cat(".int ", lint); });
  return al_cat("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n", "set_option linter.unusedSectionVars false\n", "variable [FuzzCheck.AValModel]\n", case_lem, "\n-- Differential fuzz oracle\n", "set_option maxHeartbeats 1000000 in\n", "set_option linter.unusedSimpArgs false in\n", "theorem oracle_match : ", lhs, " = ", rhs, " := ", tactic, "\n", "#print axioms oracle_match\n");
}

/// Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
/// so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
// local
[[nodiscard]] std::string xaf_lean_fast_header() {
  return al_cat("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n", "set_option linter.unusedSectionVars false\nvariable [AValModel]\n");
}

/// True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text).
// local
[[nodiscard]] bool xaf_before_p(std::string s, std::string a, std::string b) {
  const auto i = al_string_find(s, a, int64_t{0});
  const auto j = al_string_find(s, b, int64_t{0});
  return ((i >= int64_t{0}) && (j > i));
}

/// Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
/// model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
/// (excluding fuel-recursive helpers), and the fast path re-declares the model.
// local
[[nodiscard]] bool xaf_lean_oracle_template_self_test() {
  const auto var = "\nvariable [FuzzCheck.AValModel]\n";
  const auto unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
  const auto bare_unfold = al_cat("\n  | ", unfold_dec, "\n");
  const auto plain = xaf_lean_oracle_thm(
    "def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n",
    "1"
  );
  const auto cased = xaf_lean_oracle_thm(
    al_cat("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n", "def f_help (a : AVal) : AVal := a\n", "def fuzz_main (fuel : Nat) : AVal :=\n", "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"),
    "-5"
  );
  const auto adt = xaf_lean_oracle_thm(
    al_cat("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n", "def mix_fp (p : AVal) (k : AVal) : AVal := k\n", "def nested_chk (tr : AVal) : AVal := tr\n", "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"),
    "189"
  );
  const auto typed = xaf_lean_oracle_thm("def fuzz_main_typed : Int := 3\n", "-3");
  const auto fast = xaf_lean_fast_header();
  return (xaf_before_p(plain, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := ") &&
    xaf_contains(plain, unfold_dec) &&
    xaf_before_p(
      plain,
      "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ",
      bare_unfold
    ) &&
    xaf_contains(plain, "simp only [FuzzCheck.fuzz_main]; ") &&
    (!(xaf_contains(plain, "aCaseHit_int"))) &&
    (!(xaf_contains(plain, "of_decide_eq_true; rfl"))) &&
    xaf_before_p(cased, var, "private theorem aCaseHit_int") &&
    xaf_before_p(
      cased,
      "private theorem aCaseHit_int",
      "theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := "
    ) &&
    xaf_before_p(
      cased,
      "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ",
      bare_unfold
    ) &&
    xaf_contains(cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; ") &&
    (!(xaf_contains(cased, "f_rec"))) &&
    (!(xaf_contains(cased, "of_decide_eq_true; rfl"))) &&
    xaf_before_p(adt, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := ") &&
    xaf_before_p(
      adt,
      "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ",
      bare_unfold
    ) &&
    xaf_contains(
      adt,
      "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; "
    ) &&
    (!(xaf_contains(adt, "eval_ft"))) &&
    xaf_before_p(typed, var, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := ") &&
    xaf_before_p(fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n") &&
    xaf_before_p(fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n"));
}

/// Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available).
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_lean_check_extracted(std::string lean_bin, std::string td, std::string case_id, std::string native_out, std::optional<std::string> prelude_prefix, bool prelude_ok, std::string lean_path_env) {
  const auto lean_file = xaf_path_join(td, al_cat(case_id, ".lean"));
  const auto rr = al_try([=]() -> std::string {
    return al_read_file(lean_file);
  });
  if (!(al_is_vec(rr) && al_eq(al_at_c<0>(rr), al_sym("ok")))) {
    return al_cat(case_id, " failed to read extracted Lean file: ", lean_file);
  } else {
    const auto lsrc = al_at_c<1>(rr);
    const auto thm = xaf_lean_oracle_thm(lsrc, native_out);
    if (xaf_contains(lsrc, "sorry") || xaf_contains(thm, "sorry")) {
      return al_cat(case_id, " generated Lean file contains sorry");
    } else {
      const auto use_fast = al_and(
        prelude_ok,
        [&]() -> AlVal {
          return ((!al_is_null(prelude_prefix)) &&
            xaf_lean_path_dir_safe_p(td) &&
            al_string_eq_at(lsrc, int64_t{0}, prelude_prefix));
        }
      );
      const auto res = [&]() -> AlVal {
        if (al_truthy(use_fast)) {
          const auto fast_file = xaf_path_join(td, al_cat(case_id, "_fast.lean"));
          const auto rest = al_sub(lsrc, al_len(prelude_prefix), al_len(lsrc));
          const auto fast_src = al_cat(xaf_lean_fast_header(), rest, thm);
          (void)(al_write_file(fast_file, fast_src));
          return al_sys_exec(al_list("/usr/bin/env", lean_path_env, lean_bin, "-j", "2", fast_file), "");
        } else {
          (void)(al_write_file(lean_file, al_cat(lsrc, thm)));
          return al_sys_exec(al_list(lean_bin, lean_file), "");
        }
      }();
      const auto rc = al_nth(int64_t{0}, res);
      const auto out = al_nth(int64_t{1}, res);
      const auto err = al_nth(int64_t{2}, res);
      const auto full_out = al_cat(out, "\n", err);
      const auto bt_sorry = al_cat("uses ", al_bytes_byte(int64_t{96}), "sorry", al_bytes_byte(int64_t{96}));
      if ((rc < int64_t{0}) || (rc >= int64_t{128})) {
        return al_cat(case_id, " lean SIGNAL CRASH rc=", al_str(rc));
      } else if (!(rc == int64_t{0})) {
        return al_cat(case_id, " lean oracle mismatch rc=", al_str(rc), " expected=", native_out, " err=", xaf_trunc(err, int64_t{240}), " out=", xaf_trunc(out, int64_t{240}));
      } else if (xaf_contains(full_out, "sorryAx") ||
        xaf_contains(full_out, "uses 'sorry'") ||
        xaf_contains(full_out, bt_sorry)) {
        return al_cat(case_id, " lean oracle used sorryAx/sorry");
      } else {
        const auto ax_chk = xaf_verify_oracle_axioms_loop(full_out, int64_t{0}, al_len(full_out), false);
        if (al_is_null(al_head(ax_chk))) {
          return al_cat(case_id, " lean oracle axiom/warning check failed: ", al_tail(ax_chk));
        } else {
          return std::nullopt;
        }
      }
    }
  }
}

/// Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings.
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_verify_lean_oracle(XafzCfg cfg, std::string td, std::string case_id, std::string lp, std::string native_out) {
  const auto lean_tool = al_get(cfg, "lean");
  const auto lean_bin = al_get(cfg, "lean-bin");
  if (al_is_null(lean_bin) || (!xaf_executable_p(lean_tool))) {
    return al_cat(case_id, " Lean oracle requested but lean tool/binary unavailable");
  } else {
    const auto e_ex = xaf_lean_extract_case(lean_tool, td, case_id, lp);
    if (!al_is_null(e_ex)) {
      return al_narrow<std::optional<std::string>>(e_ex);
    } else {
      return xaf_lean_check_extracted(
        lean_bin,
        td,
        case_id,
        native_out,
        al_narrow<std::optional<std::string>>(al_map_get_or(cfg, "prelude-prefix", nullptr)),
        al_truthy(al_map_get_or(cfg, "prelude-ok", nullptr)),
        al_narrow<std::string>(al_map_get_or(cfg, "lean-path-env", ""))
      );
    }
  }
}

/// Scan a numeric field in a live IR verification summary without copying a substring.
// local
[[nodiscard]] int64_t xaf_ir_summary_digits(std::string out, int64_t pos, int64_t end) {
  if (pos < end) {
    const auto c = al_at(out, pos);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xaf_ir_summary_digits(out, al_fx_add(pos, int64_t{1}), end);
    } else {
      return pos;
    }
  } else {
    return pos;
  }
}

/// Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log.
// local
[[nodiscard]] bool xaf_ir_pass_summary_p(std::string out, int64_t pos, int64_t n, bool seen) {
  if (pos >= n) {
    return seen;
  } else {
    const auto end = xaf_find_nl(out, pos, n);
    if (al_string_eq_at(out, pos, "IR-VERIFY FAIL")) {
      return false;
    } else if (al_string_eq_at(out, pos, "IR-VERIFY PASS (")) {
      const auto start = al_fx_add(pos, int64_t{16});
      const auto after = xaf_ir_summary_digits(out, start, end);
      return ((!seen) &&
        (after > start) &&
        (al_fx_add(after, int64_t{6}) < end) &&
        al_string_eq_at(out, after, " ms): ") &&
        xaf_ir_pass_summary_p(out, al_fx_add(end, int64_t{1}), n, true));
    } else {
      return xaf_ir_pass_summary_p(out, al_fx_add(end, int64_t{1}), n, seen);
    }
  }
}

/// Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]).
// local
[[nodiscard]] bool xaf_ir_output_has_skip_p(std::string out, std::string err) {
  return (xaf_contains(out, "SKIPPED") || xaf_contains(out, "[SKIP]") || xaf_contains(err, "[SKIP]"));
}

/// Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser.
// local
[[nodiscard]] bool xaf_ir_summary_self_test() {
  const auto pass = "IR-VERIFY PASS (10 ms): verified";
  const auto pass_skip = "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)";
  const auto mixed = al_cat(pass, "\nIR-VERIFY FAIL (12 ms): failed\n");
  const auto duplicate = al_cat(pass, "\n", pass, "\n");
  const auto mention = al_cat("warning: expected ", pass);
  const auto malformed = "IR-VERIFY PASS ( ms): verified";
  return (xaf_ir_pass_summary_p(pass, int64_t{0}, al_len(pass), false) &&
    (!(xaf_ir_pass_summary_p(mixed, int64_t{0}, al_len(mixed), false))) &&
    (!(xaf_ir_pass_summary_p(duplicate, int64_t{0}, al_len(duplicate), false))) &&
    (!(xaf_ir_pass_summary_p(mention, int64_t{0}, al_len(mention), false))) &&
    (!(xaf_ir_pass_summary_p(malformed, int64_t{0}, al_len(malformed), false))) &&
    (!(xaf_ir_output_has_skip_p(pass, ""))) &&
    xaf_ir_output_has_skip_p(pass_skip, "") &&
    xaf_ir_output_has_skip_p("[SKIP] encoder: as not found\n", "") &&
    al_equal(xaf_parse_uint("1152921504606846975"), int64_t{1152921504606846975LL}) &&
    al_is_null(xaf_parse_uint("1152921504606846976")) &&
    al_is_null(xaf_parse_uint("9999999999999999999999999999")) &&
    al_truthy([&]() -> AlVal {
      const auto [bok, _bm, _bt, _berr] = xaf_parse_batch_out_loop(
        "BATCH_OK 9999999999999999999999999999 0\n",
        int64_t{0},
        int64_t{40},
        int64_t{1},
        int64_t{0},
        {},
        false,
        int64_t{0}
      );
      return al_is_null(bok);
    }()));
}

/// Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count).
// local
// effects: !exec
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t> xaf_verify_ir_case_ex(XafzCfg cfg, std::string case_id, std::string lp) {
  if (!(al_truthy(al_get(cfg, "ir-verify")))) {
    return std::make_tuple(std::nullopt, int64_t{0});
  } else {
    const auto ir_ver = al_get(cfg, "ir-verifier");
    const auto comp = al_get(cfg, "compiler");
    const auto res = al_sys_exec(al_list("timeout", "-k", "5", "120", ir_ver, "--compiler", comp, "--file", lp), "");
    const auto rc = al_nth(int64_t{0}, res);
    const auto out = al_nth(int64_t{1}, res);
    const auto err = al_nth(int64_t{2}, res);
    if (rc == int64_t{124}) {
      return std::make_tuple(al_cat(case_id, " alien-ir-verify TIMEOUT (120s) out=", xaf_trunc(out, int64_t{320}), " err=", xaf_trunc(err, int64_t{320})), int64_t{0});
    } else if ((rc < int64_t{0}) || (rc >= int64_t{128})) {
      return std::make_tuple(al_cat(case_id, " alien-ir-verify SIGNAL CRASH rc=", al_str(rc), " out=", xaf_trunc(out, int64_t{320}), " err=", xaf_trunc(err, int64_t{320})), int64_t{0});
    } else if (!(rc == int64_t{0})) {
      return std::make_tuple(al_cat(case_id, " alien-ir-verify FAILED rc=", al_str(rc), " out=", xaf_trunc(out, int64_t{320}), " err=", xaf_trunc(err, int64_t{320})), int64_t{0});
    } else if (!(xaf_ir_pass_summary_p(out, int64_t{0}, al_len(out), false))) {
      return std::make_tuple(al_cat(case_id, " alien-ir-verify missing or invalid IR-VERIFY PASS summary", " out=", xaf_trunc(out, int64_t{320}), " err=", xaf_trunc(err, int64_t{320})), int64_t{0});
    } else {
      return std::make_tuple(std::nullopt, (xaf_ir_output_has_skip_p(out, err) ? int64_t{1} : int64_t{0}));
    }
  }
}

/// Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts.
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_verify_air_eval_case(XafzCfg cfg, std::string td, std::string case_id, std::string lp, std::string expected) {
  const auto comp = al_get(cfg, "compiler");
  const auto air_bin = al_get(cfg, "air-eval");
  const auto air_lp = xaf_path_join(td, al_cat(case_id, ".air"));
  if (!xaf_executable_p(air_bin)) {
    return al_cat(case_id, " alien-air-eval binary not executable: ", air_bin);
  } else {
    const auto [ok_em, out_em] = xaf_run_cmd(
      XafzStrList{
        comp,
        "--call",
        "xa-emit-air-text",
        "--aln-file-arg",
        lp,
        "--args",
        "(\"all\" nil nil)",
        "--raw",
      },
      al_cat(case_id, " emit-air")
    );
    if (al_is_null(ok_em)) {
      return out_em;
    } else {
      (void)(al_write_file(air_lp, out_em));
      const auto [ok_ev, out_ev] = xaf_run_cmd(
        XafzStrList{air_bin, "--check-facts", "--file", air_lp, "--call", "fuzz-main"},
        al_cat(case_id, " alien-air-eval")
      );
      if (al_is_null(ok_ev)) {
        return out_ev;
      } else if (al_equal(xaf_trim(out_ev), expected)) {
        return std::nullopt;
      } else {
        return al_cat(case_id, " air-eval mismatch: O1=", expected, " AIR=", xaf_trim(out_ev));
      }
    }
  }
}

/// Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction.
[[nodiscard]] XafzStrList xaf_make_t_tokens(int64_t k, XafzStrList acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xaf_make_t_tokens(al_fx_sub(k, int64_t{1}), al_cons("t", acc));
  }
}

/// Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks.
[[nodiscard]] std::string xaf_make_t_list_str(int64_t n) {
  return al_cat("(", al_string_join(xaf_make_t_tokens(n, {}), " "), ")");
}

/// Return the last element of a non-empty list tail-recursively.
[[nodiscard]] AlVal xaf_last_elem(std::vector<AlVal> xs) {
  if (al_list_empty(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xaf_last_elem(al_tail(xs));
  }
}

/// Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms.
[[nodiscard]] AlVal xaf_find_fuzz_main(std::vector<AlVal> forms) {
  if (al_list_empty(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("def")) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_eq(al_head(al_tail(al_head(forms))), al_sym("fuzz-main"))) {
    return al_head(forms);
  } else {
    return xaf_find_fuzz_main(al_tail(forms));
  }
}

/// Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count.
[[nodiscard]] XafzOkStr xaf_adv_expected_output(std::string src) {
  const auto forms = al_parse_lisp(src);
  const auto fdef = xaf_find_fuzz_main(forms);
  if (al_is_null(fdef) || (!al_is_pair(al_tail(fdef)))) {
    return XafzOkStr{nullptr, "adv case missing (def fuzz-main ...)"};
  } else {
    const auto body = xaf_last_elem(fdef);
    if (al_is_pair(body) && al_eq(al_head(body), al_sym("list"))) {
      const auto n = xaf_list_len(al_tail(body));
      if (n > int64_t{0}) {
        return XafzOkStr{true, xaf_make_t_list_str(n)};
      } else {
        return XafzOkStr{nullptr, "adv case fuzz-main check list is empty"};
      }
    } else {
      return XafzOkStr{nullptr, "adv case fuzz-main body is not a (list ...) of checks"};
    }
  }
}

/// Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
/// (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
// local
// effects: !exec
[[nodiscard]] std::tuple<std::optional<std::string>, std::string, std::string, std::string> xaf_m_build_run3(XafzCfg cfg, std::string td, std::string case_id, std::string lp, std::string c_o1, std::string c_o2) {
  const auto comp = al_get(cfg, "compiler");
  const auto bp1 = xaf_path_join(td, al_cat(case_id, "_o1"));
  const auto bp2 = xaf_path_join(td, al_cat(case_id, "_o2"));
  const auto [ok_c1, m_c1] = xaf_run_cmd(
    XafzStrList{comp, "--call", c_o1, "--aln-file-arg", lp, "--out-elf", bp1},
    al_cat(case_id, " compile -O1")
  );
  if (al_is_null(ok_c1)) {
    return std::make_tuple(m_c1, "", "", "");
  } else {
    const auto [ok_c2, m_c2] = xaf_run_cmd(
      XafzStrList{comp, "--call", c_o2, "--aln-file-arg", lp, "--out-elf", bp2},
      al_cat(case_id, " compile -O2")
    );
    if (al_is_null(ok_c2)) {
      return std::make_tuple(m_c2, "", "", "");
    } else {
      const auto [ok1, out1] = xaf_run_cmd(XafzStrList{bp1, "--call", "fuzz-main"}, al_cat(case_id, " run -O1"));
      if (al_is_null(ok1)) {
        return std::make_tuple(out1, "", "", "");
      } else {
        const auto [ok2, out2] = xaf_run_cmd(XafzStrList{bp2, "--call", "fuzz-main"}, al_cat(case_id, " run -O2"));
        if (al_is_null(ok2)) {
          return std::make_tuple(out2, "", "", "");
        } else {
          const auto [okg, outg] = xaf_run_cmd(
            XafzStrList{bp2, "--gc-size", "65536", "--call", "fuzz-main"},
            al_cat(case_id, " run GC64K")
          );
          if (al_is_null(okg)) {
            return std::make_tuple(outg, "", "", "");
          } else {
            return std::make_tuple(std::nullopt, xaf_trim(out1), xaf_trim(out2), xaf_trim(outg));
          }
        }
      }
    }
  }
}

/// Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
/// first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::optional<std::string> xaf_m_opt_eval_check(XafzCfg cfg, std::string td, std::string case_id, std::string lp, std::string c_o2, std::string want, std::string opt_pfx, std::string eval_pfx) {
  const auto comp = al_get(cfg, "compiler");
  const auto eval_bin = al_get(cfg, "eval");
  const auto opt_bin = al_get(cfg, "opt");
  const auto lp_opt = xaf_path_join(td, al_cat(case_id, "_opt.aln"));
  const auto bp_opt = xaf_path_join(td, al_cat(case_id, "_opt_o2"));
  const auto e_opt = [&]() -> AlVal {
    if (!xaf_executable_p(opt_bin)) {
      return al_cat(case_id, " alien-opt binary not executable: ", opt_bin);
    } else {
      const auto [oko, mo] = xaf_run_cmd(
        XafzStrList{opt_bin, "--file", lp, "--out", lp_opt},
        al_cat(case_id, " alien-opt")
      );
      if (al_is_null(oko)) {
        return mo;
      } else {
        const auto [okco, mco] = xaf_run_cmd(
          XafzStrList{comp, "--call", c_o2, "--aln-file-arg", lp_opt, "--out-elf", bp_opt},
          al_cat(case_id, " compile opt-O2")
        );
        if (al_is_null(okco)) {
          return mco;
        } else {
          const auto [okro, outo] = xaf_run_cmd(XafzStrList{bp_opt, "--call", "fuzz-main"}, al_cat(case_id, " run opt-O2"));
          if (al_is_null(okro)) {
            return outo;
          } else if (al_equal(xaf_trim(outo), want)) {
            return nullptr;
          } else {
            return al_cat(case_id, opt_pfx, want, " OPT=", xaf_trim(outo));
          }
        }
      }
    }
  }();
  if (!al_is_null(e_opt)) {
    return e_opt;
  } else if (!xaf_executable_p(eval_bin)) {
    return al_cat(case_id, " alien-eval binary not executable: ", eval_bin);
  } else {
    const auto [okev, outev] = xaf_run_cmd(
      XafzStrList{eval_bin, "--eval-file", lp, "--call", "fuzz-main"},
      al_cat(case_id, " alien-eval")
    );
    if (al_is_null(okev)) {
      return outev;
    } else if (al_equal(xaf_trim(outev), want)) {
      return std::nullopt;
    } else {
      return al_cat(case_id, eval_pfx, want, " EVAL=", xaf_trim(outev));
    }
  }
}

/// Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips).
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t> xaf_verify_adv_case_ex(XafzCfg cfg, std::string td, std::string case_id, std::string lp, std::string src) {
  const auto exp_res = xaf_adv_expected_output(src);
  if (al_is_null(al_head(exp_res))) {
    return std::make_tuple(al_cat(case_id, " ", al_tail(exp_res)), int64_t{0});
  } else {
    const auto exp_ = al_tail(exp_res);
    const auto c_o2 = "xa-compile-air-m4b-elf-o2";
    const auto [err, s1, s2, sg] = xaf_m_build_run3(cfg, td, case_id, lp, "xa-compile-air-m4b-elf-packed", c_o2);
    if (!al_is_null(err)) {
      return std::make_tuple(err, int64_t{0});
    } else if (!(al_equal(s1, exp_))) {
      return std::make_tuple(al_cat(case_id, " adv -O1 oracle mismatch: expected=", exp_, " got=", s1), int64_t{0});
    } else if (!(al_equal(s2, exp_))) {
      return std::make_tuple(al_cat(case_id, " adv -O2 oracle mismatch: expected=", exp_, " got=", s2), int64_t{0});
    } else if (!(al_equal(sg, exp_))) {
      return std::make_tuple(al_cat(case_id, " adv GC64K oracle mismatch: expected=", exp_, " got=", sg), int64_t{0});
    } else {
      const auto e_oe = xaf_m_opt_eval_check(
        cfg,
        td,
        case_id,
        lp,
        c_o2,
        exp_,
        " adv OPT-O2 mismatch: expected=",
        " adv eval mismatch: expected="
      );
      if (!al_is_null(e_oe)) {
        return std::make_tuple(e_oe, int64_t{0});
      } else {
        return xaf_verify_ir_case_ex(cfg, case_id, lp);
      }
    }
  }
}

/// Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
/// When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, std::string, int64_t> xaf_verify_pure_case_ex(XafzCfg cfg, std::string td, std::string case_id, int64_t mode, std::string lp) {
  const auto c_o1 = ((mode == int64_t{5}) ? "xa-compile-air-m4b-elf-contracts" : "xa-compile-air-m4b-elf-packed");
  const auto c_o2 = ((mode == int64_t{5}) ? "xa-compile-air-m4b-elf-contracts-o2" : "xa-compile-air-m4b-elf-o2");
  const auto [err, s1, s2, sg] = xaf_m_build_run3(cfg, td, case_id, lp, c_o1, c_o2);
  if (!al_is_null(err)) {
    return std::make_tuple(err, "", int64_t{0});
  } else if (!(al_equal(s1, s2))) {
    return std::make_tuple(al_cat(case_id, " -O1 vs -O2 mismatch: O1=", s1, " O2=", s2), "", int64_t{0});
  } else if (!(al_equal(s1, sg))) {
    return std::make_tuple(al_cat(case_id, " -O2 vs GC64K mismatch: O2=", s2, " GC=", sg), "", int64_t{0});
  } else {
    const auto e_oe = xaf_m_opt_eval_check(
      cfg,
      td,
      case_id,
      lp,
      c_o2,
      s1,
      " OPT-O2 mismatch: O1=",
      " eval mismatch: O1="
    );
    if (!al_is_null(e_oe)) {
      return std::make_tuple(e_oe, "", int64_t{0});
    } else {
      const auto e_air = al_if(((mode == int64_t{0}) || (mode == int64_t{1})), [&]() { return xaf_verify_air_eval_case(cfg, td, case_id, lp, s1); }, [&]() { return nullptr; });
      if (!al_is_null(e_air)) {
        return std::make_tuple(e_air, "", int64_t{0});
      } else {
        const auto [e_ir, ir_sk] = xaf_verify_ir_case_ex(cfg, case_id, lp);
        if (!al_is_null(e_ir)) {
          return std::make_tuple(e_ir, "", ir_sk);
        } else if (al_truthy(al_get(cfg, "lean-oracle")) && ((mode == int64_t{0}) || (mode == int64_t{1}))) {
          if (al_truthy(al_map_get_or(cfg, "defer-lean", nullptr))) {
            const auto e_ex = xaf_lean_extract_case(al_narrow<std::string>(al_get(cfg, "lean")), td, case_id, lp);
            if (!al_is_null(e_ex)) {
              return std::make_tuple(e_ex, "", ir_sk);
            } else {
              return std::make_tuple(std::nullopt, s1, ir_sk);
            }
          } else {
            return std::make_tuple(xaf_verify_lean_oracle(cfg, td, case_id, lp, s1), "", ir_sk);
          }
        } else {
          return std::make_tuple(std::nullopt, "", ir_sk);
        }
      }
    }
  }
}

/// Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle.
// effects: (!fs !exec !try)
[[nodiscard]] std::optional<std::string> xaf_verify_pure_case(XafzCfg cfg, std::string td, std::string case_id, int64_t mode, std::string lp) {
  const auto [err, _lo, _sk] = xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp);
  return err;
}

/// Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips).
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, std::string, int64_t> xaf_run_case_ex(XafzCfg cfg, std::string td, std::string case_id, int64_t mode, std::string src) {
  const auto lp = xaf_path_join(td, al_cat(case_id, ".aln"));
  (void)(al_write_file(lp, src));
  if (mode == int64_t{3}) {
    const auto [err, ir_sk] = xaf_verify_adv_case_ex(cfg, td, case_id, lp, src);
    return std::make_tuple(err, "", ir_sk);
  } else {
    return xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp);
  }
}

/// Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
/// integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xaf_m_bump_counts(auto want_lean, auto want_ir, int64_t mode, int64_t lean_cnt, int64_t ir_cnt, int64_t air_cnt) {
  const auto heavy = ((mode == int64_t{0}) || (mode == int64_t{1}));
  return std::make_tuple(al_if((al_truthy(want_lean) && al_truthy(heavy)), [&]() { return al_fx_add(lean_cnt, int64_t{1}); }, [&]() { return lean_cnt; }), al_if(al_truthy(want_ir), [&]() { return al_fx_add(ir_cnt, int64_t{1}); }, [&]() { return ir_cnt; }), al_if(al_truthy(heavy), [&]() { return al_fx_add(air_cnt, int64_t{1}); }, [&]() { return air_cnt; }));
}

/// Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts.
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t, int64_t, int64_t> xaf_run_curated_loop(XafzCfg cfg, std::string td, XafzCuratedList cases, int64_t lean_cnt, int64_t ir_cnt, int64_t air_cnt, int64_t ir_sk_cnt) {
  if (al_list_empty(cases)) {
    return std::make_tuple(std::nullopt, lean_cnt, ir_cnt, air_cnt, ir_sk_cnt);
  } else {
    const auto c = al_head(cases);
    const auto mode = al_at_c<0>(c);
    const auto cname = al_at_c<1>(c);
    const auto src = al_at_c<2>(c);
    const auto [err, _lo, ir_sk] = xaf_run_case_ex(cfg, td, cname, mode, src);
    if (!al_is_null(err)) {
      return std::make_tuple(err, lean_cnt, ir_cnt, air_cnt, al_fx_add(ir_sk_cnt, ir_sk));
    } else {
      const auto [nlean, nir, nair] = xaf_m_bump_counts(
        al_map_get_or(cfg, "lean-oracle", nullptr),
        al_map_get_or(cfg, "ir-verify", nullptr),
        mode,
        lean_cnt,
        ir_cnt,
        air_cnt
      );
      return xaf_run_curated_loop(
        cfg,
        td,
        al_tail(cases),
        nlean,
        nir,
        nair,
        al_fx_add(ir_sk_cnt, ir_sk)
      );
    }
  }
}

/// Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_by_mode(int64_t seed, int64_t mode) {
  const auto xar_case_k = mode;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return xaf_gen_int_prog(seed);
    }
    case int64_t{1}:
    {
      return xaf_gen_adt_prog(seed);
    }
    case int64_t{2}:
    {
      return xaf_gen_o2_stress_prog(seed);
    }
    case int64_t{3}:
    {
      return xaf_gen_adv_prog(seed);
    }
    case int64_t{4}:
    {
      return xaf_gen_jit_stress_prog(seed);
    }
    case int64_t{6}:
    {
      return xaf_gen_t18a_prog(seed);
    }
    default: {
      return xaf_gen_wave2_prog(seed);
    }
  }
}

/// Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes.
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t, int64_t, int64_t, int64_t> xaf_run_fuzz_loop(XafzCfg cfg, std::string td, int64_t i, int64_t total, int64_t seed, int64_t lean_cnt, int64_t ir_cnt, int64_t air_cnt, int64_t ir_sk_cnt) {
  if (i >= total) {
    return std::make_tuple(std::nullopt, lean_cnt, ir_cnt, air_cnt, seed, ir_sk_cnt);
  } else {
    const auto mode = al_mod(i, int64_t{6});
    const auto cid = al_cat("fuzz_", al_str(i));
    const auto [s2, src] = xaf_gen_by_mode(seed, mode);
    const auto [err, _lo, ir_sk] = xaf_run_case_ex(cfg, td, cid, mode, src);
    if (!al_is_null(err)) {
      return std::make_tuple(err, lean_cnt, ir_cnt, air_cnt, s2, al_fx_add(ir_sk_cnt, ir_sk));
    } else {
      const auto [nlean, nir, nair] = xaf_m_bump_counts(
        al_map_get_or(cfg, "lean-oracle", nullptr),
        al_map_get_or(cfg, "ir-verify", nullptr),
        mode,
        lean_cnt,
        ir_cnt,
        air_cnt
      );
      return xaf_run_fuzz_loop(
        cfg,
        td,
        al_fx_add(i, int64_t{1}),
        total,
        s2,
        nlean,
        nir,
        nair,
        al_fx_add(ir_sk_cnt, ir_sk)
      );
    }
  }
}

/// Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf.
[[nodiscard]] bool xaf_jit_t2_sample_p(int64_t idx) {
  return (al_mod(idx, int64_t{4}) == al_mod(al_shr(idx, int64_t{2}), int64_t{4}));
}

/// Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing.
[[nodiscard]] std::tuple<int64_t, std::string> xaf_gen_jit_batch_by_mode(int64_t seed, int64_t mode) {
  const auto xar_case_k = mode;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return xaf_gen_int_prog(seed);
    }
    case int64_t{1}:
    {
      return xaf_gen_adt_prog(seed);
    }
    case int64_t{2}:
    {
      return xaf_gen_o2_stress_prog_ex(seed, true);
    }
    default: {
      return xaf_gen_jit_stress_prog(seed);
    }
  }
}

/// Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf.
[[nodiscard]] std::tuple<int64_t, std::string, XafzEvalCaseList, XafzEvalCaseList> xaf_gen_jit_batch_loop(int64_t i, int64_t n, int64_t seed, XafzStrList acc_lines, XafzEvalCaseList eval_cases, XafzEvalCaseList t2_cases) {
  if (i >= n) {
    return std::make_tuple(seed, al_string_join(al_reverse(acc_lines), "\n"), al_reverse(eval_cases), al_reverse(t2_cases));
  } else {
    const auto mode = xaf_nth_list_or(
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{4}),
      al_mod(i, int64_t{4}),
      int64_t{0}
    );
    const auto [s2, src] = xaf_gen_jit_batch_by_mode(seed, mode);
    const auto datum = al_cat("(", al_str(i), " ", al_format_sexp(src), " (", src, "))");
    const auto ent = al_cons(i, src);
    const auto nevs = al_cons(ent, eval_cases);
    const auto nt2s = al_if(xaf_jit_t2_sample_p(i), [&]() { return al_cons(ent, t2_cases); }, [&]() { return t2_cases; });
    return xaf_gen_jit_batch_loop(
      al_fx_add(i, int64_t{1}),
      n,
      s2,
      al_cons(datum, acc_lines),
      nevs,
      nt2s
    );
  }
}

/// Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs.
[[nodiscard]] std::string xaf_jit_batch_driver_src() {
  return al_string_join(al_list(
    "(def xaf-jb-ok-p (r)",
    "  (and (vecp r) (and (fx>= (len r) 2) (eq (at r 0) 'ok))))",
    "(def xaf-jb-loop (cases idx total t2-cnt run-t2) (!io !jit)",
    "  (if (null cases)",
    "    (progn",
    "      (print (cat \"BATCH_OK \" (str total) \" \" (str t2-cnt)))",
    "      0)",
    "    (let* ((ent (car cases))",
    "           (cid (nth 0 ent))",
    "           (src-str (nth 1 ent))",
    "           (forms (nth 2 ent))",
    "           (r1 (xa-jit-sandbox forms \"fuzz-main\" nil \"none\" 16777216 500000)))",
    "      (if (not (xaf-jb-ok-p r1))",
    "        (progn",
    "          (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 JIT failed: \" (format-sexp r1)))",
    "          1)",
    "        (let ((s1 (format-sexp (at r1 1)))",
    "              (do-t2 (and run-t2 (fx= (fxmod cid 4) (fxmod (fxshr cid 2) 4)))))",
    "          (if (not do-t2)",
    "            (progn",
    "              (print (cat \"CASE \" (str cid) \" \" s1))",
    "              (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) t2-cnt run-t2))",
    "            (let ((r2 (xa-jit-sandbox-isolated src-str \"fuzz-main\" nil \"none\" 16777216 500000 5000)))",
    "              (if (not (xaf-jb-ok-p r2))",
    "                (progn",
    "                  (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier2 seccomp JIT failed: \" (format-sexp r2)))",
    "                  1)",
    "                (let ((s2 (format-sexp (at r2 1))))",
    "                  (if (not (equal s1 s2))",
    "                    (progn",
    "                      (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 vs Tier2 seccomp mismatch: T1=\" s1 \" T2=\" s2))",
    "                      1)",
    "                    (progn",
    "                      (print (cat \"CASE \" (str cid) \" \" s1))",
    "                      (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) (fx+ t2-cnt 1) run-t2))))))))))))",
    "(def xaf-jit-batch-run (cases) (!io !jit)",
    "  (xaf-jb-loop cases 0 0 0 t))",
    "(def xaf-jit-batch-run-t1 (cases) (!io !jit)",
    "  (xaf-jb-loop cases 0 0 0 nil))"
  ), "\n");
}

/// Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts.
[[nodiscard]] std::tuple<bool, XafzStrMap, int64_t, std::optional<std::string>> xaf_parse_batch_out_loop(std::string text, int64_t i, int64_t n, int64_t exp_n, int64_t exp_t2, XafzStrMap res_map, bool ok_p, int64_t t2_cnt) {
  if (i >= n) {
    if (ok_p && (al_len(res_map) == exp_n)) {
      return std::make_tuple(true, res_map, t2_cnt, std::nullopt);
    } else {
      return std::make_tuple(false, res_map, t2_cnt, al_cat("jit-batch incomplete output: parsed=", al_str(al_len(res_map)), " expected=", al_str(exp_n)));
    }
  } else {
    const auto nl = xaf_find_nl(text, i, n);
    const auto line = xaf_trim(al_sub(text, i, nl));
    const auto ln = al_len(line);
    const auto nxt = al_if((nl < n), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return n; });
    if ((ln >= int64_t{10}) && al_equal(al_sub(line, int64_t{0}, int64_t{10}), "BATCH_ERR ")) {
      return std::make_tuple(false, res_map, t2_cnt, al_sub(line, int64_t{10}, ln));
    } else if ((ln >= int64_t{5}) && al_equal(al_sub(line, int64_t{0}, int64_t{5}), "CASE ")) {
      const auto sp = al_string_find(line, " ", int64_t{5});
      if (sp <= int64_t{5}) {
        return std::make_tuple(false, res_map, t2_cnt, al_cat("malformed CASE line: ", xaf_trunc(line, int64_t{160})));
      } else {
        const auto cid_s = al_sub(line, int64_t{5}, sp);
        const auto val_s = xaf_trim(al_sub(line, al_fx_add(sp, int64_t{1}), ln));
        return xaf_parse_batch_out_loop(
          text,
          nxt,
          n,
          exp_n,
          exp_t2,
          al_put(res_map, cid_s, val_s),
          ok_p,
          t2_cnt
        );
      }
    } else if ((ln >= int64_t{9}) && al_equal(al_sub(line, int64_t{0}, int64_t{9}), "BATCH_OK ")) {
      const auto sp = al_string_find(line, " ", int64_t{9});
      if (sp <= int64_t{9}) {
        return std::make_tuple(false, res_map, t2_cnt, al_cat("malformed BATCH_OK line: ", xaf_trunc(line, int64_t{160})));
      } else {
        const auto cnt_n = xaf_parse_uint(al_sub(line, int64_t{9}, sp));
        const auto t2_n = xaf_parse_uint(xaf_trim(al_sub(line, al_fx_add(sp, int64_t{1}), ln)));
        if (al_is_null(cnt_n) || al_is_null(t2_n) || (!((cnt_n == exp_n) && (t2_n == exp_t2)))) {
          return std::make_tuple(false, res_map, t2_cnt, al_cat("unexpected BATCH_OK counts: ", xaf_trunc(line, int64_t{160})));
        } else {
          return xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, true, (*t2_n));
        }
      }
    } else {
      return xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, ok_p, t2_cnt);
    }
  }
}

/// Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic.
[[nodiscard]] std::optional<std::string> xaf_diff_res_maps(XafzStrMap m1, XafzStrMap m2, int64_t i, int64_t n, std::string label) {
  if (i >= n) {
    return std::nullopt;
  } else {
    const auto k = al_str(i);
    const auto v1 = al_map_get_or(m1, k, "");
    const auto v2 = al_map_get_or(m2, k, "");
    if (!(al_has(m1, k))) {
      return al_cat("jit_batch_", k, " missing from Run 1 map");
    } else if (!(al_has(m2, k))) {
      return al_cat("jit_batch_", k, " missing from ", label, " map");
    } else if (!(al_equal(v1, v2))) {
      return al_cat("jit_batch_", k, " Run 1 vs ", label, " mismatch: NORM=", v1, " ", label, "=", v2);
    } else {
      return xaf_diff_res_maps(m1, m2, al_fx_add(i, int64_t{1}), n, label);
    }
  }
}

/// Emit bytes 0..I of N in little-endian order, consing from the most significant byte down.
// local
[[nodiscard]] std::string xaf_m_wire_le(int64_t n, int64_t i, XafzStrList acc) {
  if (i < int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xaf_m_wire_le(
      n,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_bytes_byte((al_shr(n, al_fx_mul(i, int64_t{8})) & int64_t{255})), acc)
    );
  }
}

/// Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC.
[[nodiscard]] std::string xaf_wire_u32(int64_t n) {
  return xaf_m_wire_le(n, int64_t{3}, {});
}

/// Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC.
[[nodiscard]] std::string xaf_wire_i64(int64_t n) {
  return xaf_m_wire_le(n, int64_t{7}, {});
}

/// Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes).
[[nodiscard]] std::string xaf_wire_str(std::string s) {
  return al_bytes_concat(al_list(al_bytes_byte(int64_t{3}), xaf_wire_u32(al_len(s)), s));
}

/// Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE).
[[nodiscard]] std::string xaf_wire_fix(int64_t n) {
  return al_bytes_concat(al_list(al_bytes_byte(int64_t{1}), xaf_wire_i64(n)));
}

/// Decode a 32-bit unsigned little-endian integer from raw wire bytes at off.
[[nodiscard]] int64_t xaf_wire_dec_u32(std::string s, int64_t off) {
  return (al_at(s, off) | (al_shl(al_at(s, al_fx_add(off, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_add(off, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(off, int64_t{3})), int64_t{24}))));
}

/// Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf.
[[nodiscard]] std::string xaf_wire_sbw_req(std::string src) {
  const auto src2 = al_cat(src, "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))");
  const auto payload = al_bytes_concat(al_list(
    al_bytes_byte(int64_t{6}),
    xaf_wire_u32(int64_t{5}),
    xaf_wire_str(src2),
    xaf_wire_str("__xaf-t2-str"),
    al_bytes_byte(int64_t{0}),
    xaf_wire_fix(int64_t{16777216}),
    xaf_wire_fix(int64_t{500000})
  ));
  return al_bytes_concat(al_list(xaf_wire_u32(al_len(payload)), payload));
}

/// Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err).
[[nodiscard]] XafzOkAny xaf_wire_dec_sbw_reply(std::string raw) {
  const auto rlen = al_len(raw);
  if (rlen < int64_t{15}) {
    return XafzOkAny{nullptr, al_cat("truncated sandbox-worker reply bytes=", al_str(rlen))};
  } else {
    const auto plen = xaf_wire_dec_u32(raw, int64_t{0});
    if (!(rlen == al_fx_add(int64_t{4}, plen))) {
      return XafzOkAny{nullptr, al_cat("sandbox-worker reply length mismatch header=", al_str(plen), " actual=", al_str(al_fx_sub(rlen, int64_t{4})))};
    } else if (!(al_at_c<4>(raw) == int64_t{6})) {
      return XafzOkAny{nullptr, al_cat("sandbox-worker reply expected vec tag 6, got ", al_str(al_at_c<4>(raw)))};
    } else if (!(xaf_wire_dec_u32(raw, int64_t{5}) == int64_t{2})) {
      return XafzOkAny{nullptr, al_cat("sandbox-worker reply expected vec len 2, got ", al_str(xaf_wire_dec_u32(raw, int64_t{5})))};
    } else if (!(al_at_c<9>(raw) == int64_t{4})) {
      return XafzOkAny{nullptr, al_cat("sandbox-worker reply expected sym tag 4, got ", al_str(al_at_c<9>(raw)))};
    } else {
      const auto s0len = xaf_wire_dec_u32(raw, int64_t{10});
      const auto p1 = al_fx_add(int64_t{14}, s0len);
      if ((s0len < int64_t{0}) || (al_fx_add(p1, int64_t{5}) > rlen)) {
        return XafzOkAny{nullptr, "sandbox-worker reply symbol length out of bounds"};
      } else {
        const auto sym_s = al_sub(raw, int64_t{14}, p1);
        if (!(al_at(raw, p1) == int64_t{3})) {
          return XafzOkAny{nullptr, al_cat("sandbox-worker reply expected str tag 3, got ", al_str(al_at(raw, p1)))};
        } else {
          const auto s1len = xaf_wire_dec_u32(raw, al_fx_add(p1, int64_t{1}));
          const auto p2 = al_fx_add(p1, int64_t{5});
          if ((s1len < int64_t{0}) || (!(al_fx_add(p2, s1len) == rlen))) {
            return XafzOkAny{nullptr, "sandbox-worker reply string length mismatch"};
          } else {
            return XafzOkAny{true, al_cons(sym_s, al_sub(raw, p2, rlen))};
          }
        }
      }
    }
  }
}

/// Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1.
// effects: !exec
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t> xaf_verify_jit_t2_gc64k_loop(std::string comp, XafzEvalCaseList t2_cases, XafzStrMap res_map, int64_t checked) {
  if (al_list_empty(t2_cases)) {
    return std::make_tuple(std::nullopt, checked);
  } else {
    const auto ent = al_head(t2_cases);
    const auto cid_s = al_str(al_head(ent));
    const auto src = al_tail(ent);
    const auto frame = xaf_wire_sbw_req(src);
    const auto res = al_sys_exec(al_list(comp, "--sandbox-worker", "--gc-size", "65536"), frame);
    const auto rc = al_nth(int64_t{0}, res);
    const auto out = al_nth(int64_t{1}, res);
    const auto err = al_nth(int64_t{2}, res);
    if ((rc < int64_t{0}) || (rc >= int64_t{128})) {
      return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier2 GC64K seccomp SIGNAL CRASH rc=", al_str(rc), " err=", xaf_trunc(err, int64_t{160})), checked);
    } else if (!(rc == int64_t{0})) {
      return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier2 GC64K seccomp failed rc=", al_str(rc), " err=", xaf_trunc(err, int64_t{160})), checked);
    } else {
      const auto dec = xaf_wire_dec_sbw_reply(out);
      if (al_is_null(al_head(dec))) {
        return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier2 GC64K seccomp bad reply: ", al_tail(dec)), checked);
      } else {
        const auto sym_s = al_head(al_tail(dec));
        const auto val_s = al_tail(al_tail(dec));
        const auto exp_ = al_map_get_or(res_map, cid_s, "");
        if (al_equal(sym_s, "err")) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier2 GC64K seccomp error: ", val_s), checked);
        } else if (!(al_equal(sym_s, "ok"))) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier2 GC64K seccomp unexpected tag: ", sym_s), checked);
        } else if (!(al_equal(val_s, exp_))) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " Tier1 vs Tier2 GC64K seccomp mismatch: T1=", exp_, " T2_GC64K=", val_s), checked);
        } else {
          return xaf_verify_jit_t2_gc64k_loop(
            comp,
            al_tail(t2_cases),
            res_map,
            al_fx_add(checked, int64_t{1})
          );
        }
      }
    }
  }
}

/// Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification.
[[nodiscard]] std::tuple<XafzEvalCaseList, XafzEvalCaseList> xaf_take_chunk(XafzEvalCaseList xs, int64_t k, XafzEvalCaseList acc) {
  if (al_list_empty(xs) || (k <= int64_t{0})) {
    return std::make_tuple(al_reverse(acc), xs);
  } else {
    return xaf_take_chunk(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions.
[[nodiscard]] std::string xaf_build_eval_chunk_src(XafzEvalCaseList chunk, XafzStrList mod_lines, XafzStrList call_lines, int64_t cnt) {
  if (al_list_empty(chunk)) {
    return al_string_join(al_list(
      al_string_join(al_reverse(mod_lines), "\n"),
      "(def xaf-ev-batch-run () !io",
      "  (progn",
      al_string_join(al_reverse(call_lines), "\n"),
      al_cat("    (print \"EVAL_OK ", al_str(cnt), "\")"),
      "    0))"
    ), "\n");
  } else {
    const auto ent = al_head(chunk);
    const auto cid_s = al_str(al_head(ent));
    const auto src = al_tail(ent);
    const auto mname = al_cat("c", cid_s);
    const auto mdef = al_cat("(module ", mname, " (export fuzz-main)\n", src, "\n)\n(import ", mname, " :as ", mname, ")");
    const auto cline = al_cat("    (print (cat \"CASE ", cid_s, " \" (format-sexp (", mname, "/fuzz-main))))");
    return xaf_build_eval_chunk_src(
      al_tail(chunk),
      al_cons(mdef, mod_lines),
      al_cons(cline, call_lines),
      al_fx_add(cnt, int64_t{1})
    );
  }
}

/// Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly.
[[nodiscard]] std::tuple<std::optional<std::string>, XafzStrMap> xaf_parse_eval_chunk_out(std::string text, int64_t i, int64_t n, int64_t exp_n, XafzStrMap res_map, XafzStrMap seen, int64_t got_n, bool ok_p) {
  if (i >= n) {
    if (ok_p && (got_n == exp_n)) {
      return std::make_tuple(std::nullopt, seen);
    } else {
      return std::make_tuple(al_cat("jit-batch alien-eval incomplete output: parsed=", al_str(got_n), " expected=", al_str(exp_n)), seen);
    }
  } else {
    const auto nl = xaf_find_nl(text, i, n);
    const auto line = xaf_trim(al_sub(text, i, nl));
    const auto ln = al_len(line);
    const auto nxt = al_if((nl < n), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return n; });
    if ((ln >= int64_t{5}) && al_equal(al_sub(line, int64_t{0}, int64_t{5}), "CASE ")) {
      const auto sp = al_string_find(line, " ", int64_t{5});
      if (sp <= int64_t{5}) {
        return std::make_tuple(al_cat("jit-batch alien-eval malformed CASE line: ", xaf_trunc(line, int64_t{160})), seen);
      } else {
        const auto cid_s = al_sub(line, int64_t{5}, sp);
        const auto ev_s = xaf_trim(al_sub(line, al_fx_add(sp, int64_t{1}), ln));
        if (!(al_has(res_map, cid_s))) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " missing JIT result for eval cross-check"), seen);
        } else if (al_has(seen, cid_s)) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " duplicate eval output"), seen);
        } else if (!(al_equal(ev_s, al_map_get_or(res_map, cid_s, "")))) {
          return std::make_tuple(al_cat("jit_batch_", cid_s, " JIT vs alien-eval mismatch: JIT=", al_map_get_or(res_map, cid_s, ""), " EVAL=", ev_s), seen);
        } else {
          return xaf_parse_eval_chunk_out(
            text,
            nxt,
            n,
            exp_n,
            res_map,
            al_put(seen, cid_s, "1"),
            al_fx_add(got_n, int64_t{1}),
            ok_p
          );
        }
      }
    } else if ((ln >= int64_t{8}) && al_equal(al_sub(line, int64_t{0}, int64_t{8}), "EVAL_OK ")) {
      const auto cnt_n = xaf_parse_uint(xaf_trim(al_sub(line, int64_t{8}, ln)));
      if (al_is_null(cnt_n) || (!(cnt_n == exp_n))) {
        return std::make_tuple(al_cat("jit-batch alien-eval unexpected EVAL_OK count: ", xaf_trunc(line, int64_t{160})), seen);
      } else {
        return xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, true);
      }
    } else {
      return xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, ok_p);
    }
  }
}

/// Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix.
// local
// effects: (!fs !exec)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t> xaf_verify_jit_eval_batched_pfx(std::string eval_bin, std::string td, std::string pfx, XafzEvalCaseList eval_cases, XafzStrMap res_map, XafzStrMap seen, int64_t chunk_idx, int64_t checked) {
  if (al_list_empty(eval_cases)) {
    return std::make_tuple(std::nullopt, checked);
  } else {
    const auto [chunk, rem] = xaf_take_chunk(eval_cases, int64_t{50}, {});
    const auto cn = xaf_list_len(chunk);
    const auto lp = xaf_path_join(td, al_cat(pfx, al_str(chunk_idx), ".aln"));
    const auto csrc = xaf_build_eval_chunk_src(chunk, {}, {}, int64_t{0});
    (void)(al_write_file(lp, csrc));
    const auto [okev, outev] = xaf_run_cmd(
      XafzStrList{eval_bin, "--eval-file", lp, "--call", "xaf-ev-batch-run"},
      al_cat("jit-batch alien-eval chunk ", al_str(chunk_idx))
    );
    if (al_is_null(okev)) {
      return std::make_tuple(outev, checked);
    } else {
      const auto [perr, seen2] = xaf_parse_eval_chunk_out(
        outev,
        int64_t{0},
        al_len(outev),
        cn,
        res_map,
        seen,
        int64_t{0},
        false
      );
      if (!al_is_null(perr)) {
        return std::make_tuple(perr, checked);
      } else {
        return xaf_verify_jit_eval_batched_pfx(
          eval_bin,
          td,
          pfx,
          rem,
          res_map,
          seen2,
          al_fx_add(chunk_idx, int64_t{1}),
          al_fx_add(checked, cn)
        );
      }
    }
  }
}

/// Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval.
// local
// effects: (!fs !exec)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t> xaf_run_jit_shard(XafzCfg cfg, std::string td, std::string drv_lp, int64_t shard_id, int64_t start_i, int64_t end_i, std::string data_src, XafzEvalCaseList eval_cases, XafzEvalCaseList t2_cases) {
  const auto comp = al_get(cfg, "compiler");
  const auto eval_bin = al_get(cfg, "eval");
  const auto shard_n = al_fx_sub(end_i, start_i);
  const auto exp_t2 = xaf_list_len(t2_cases);
  const auto data_lp = xaf_path_join(td, al_cat("jit_batch_s", al_str(shard_id), ".aln"));
  (void)(al_write_file(data_lp, data_src));
  const auto [ok1, out1] = xaf_run_cmd(
    XafzStrList{
      comp,
      "--jit-aln",
      drv_lp,
      "--call",
      "xaf-jit-batch-run",
      "--aln-file-arg",
      data_lp,
    },
    "jit-batch Run 1 (Tier1 + Tier2 seccomp)"
  );
  if (al_is_null(ok1)) {
    return std::make_tuple(out1, int64_t{0}, int64_t{0});
  } else {
    const auto [pok1, res_map, t2_cnt, perr1] = xaf_parse_batch_out_loop(
      out1,
      int64_t{0},
      al_len(out1),
      shard_n,
      exp_t2,
      {},
      false,
      int64_t{0}
    );
    if (al_is_null(pok1)) {
      return std::make_tuple(al_cat("jit-batch Run 1 failed: ", al_or(perr1, [&]() -> AlVal { return "unknown"; })), int64_t{0}, int64_t{0});
    } else {
      const auto [ok2, out2] = xaf_run_cmd(
        XafzStrList{
          comp,
          "--gc-size",
          "65536",
          "--jit-aln",
          drv_lp,
          "--call",
          "xaf-jit-batch-run-t1",
          "--aln-file-arg",
          data_lp,
        },
        "jit-batch Run 2 (GC64K Tier1)"
      );
      if (al_is_null(ok2)) {
        return std::make_tuple(out2, int64_t{0}, int64_t{0});
      } else {
        const auto [pok2, res_map2, _t2_2, perr2] = xaf_parse_batch_out_loop(
          out2,
          int64_t{0},
          al_len(out2),
          shard_n,
          int64_t{0},
          {},
          false,
          int64_t{0}
        );
        if (al_is_null(pok2)) {
          return std::make_tuple(al_cat("jit-batch Run 2 failed: ", al_or(perr2, [&]() -> AlVal { return "unknown"; })), int64_t{0}, int64_t{0});
        } else {
          const auto derr = xaf_diff_res_maps(res_map, res_map2, start_i, end_i, "GC64K_T1");
          if (!al_is_null(derr)) {
            return std::make_tuple(derr, int64_t{0}, int64_t{0});
          } else {
            const auto [et2, t2_gc_cnt] = xaf_verify_jit_t2_gc64k_loop(comp, t2_cases, res_map, int64_t{0});
            if (!al_is_null(et2)) {
              return std::make_tuple(et2, int64_t{0}, int64_t{0});
            } else if (!(t2_gc_cnt == t2_cnt)) {
              return std::make_tuple(al_cat("jit-batch Tier2 GC64K count mismatch: expected=", al_str(t2_cnt), " got=", al_str(t2_gc_cnt)), int64_t{0}, int64_t{0});
            } else {
              const auto [eev, je_cnt] = xaf_verify_jit_eval_batched_pfx(
                eval_bin,
                td,
                al_cat("jit_ev_s", al_str(shard_id), "_chunk_"),
                eval_cases,
                res_map,
                {},
                int64_t{0},
                int64_t{0}
              );
              if (!al_is_null(eev)) {
                return std::make_tuple(eev, int64_t{0}, int64_t{0});
              } else {
                return std::make_tuple(std::nullopt, t2_cnt, je_cnt);
              }
            }
          }
        }
      }
    }
  }
}

/// Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle.
// effects: (!fs !exec)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t> xaf_run_jit_batch(XafzCfg cfg, std::string td, int64_t jit_n, int64_t seed) {
  if (jit_n <= int64_t{0}) {
    return std::make_tuple(std::nullopt, int64_t{0}, int64_t{0});
  } else {
    const auto drv_lp = xaf_path_join(td, "jit_batch_drv.aln");
    const auto [_s2, data_src, eval_cases, t2_cases] = xaf_gen_jit_batch_loop(int64_t{0}, jit_n, (seed ^ int64_t{1659781337}), {}, {}, {});
    (void)(al_write_file(drv_lp, xaf_jit_batch_driver_src()));
    return xaf_run_jit_shard(
      cfg,
      td,
      drv_lp,
      int64_t{0},
      int64_t{0},
      jit_n,
      data_src,
      eval_cases,
      t2_cases
    );
  }
}

/// Return the smaller of two fixnum integers.
[[nodiscard]] int64_t xaf_min2(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers.
[[nodiscard]] XafzCfg xaf_worker_cfg(std::string comp, std::string opt_bin, std::string eval_bin, std::string air_eval_bin, std::string ir_ver, bool ir_verify, std::string lean_tool, AlVal lean_bin, bool lean_oracle, bool defer_lean, AlVal prelude_prefix, bool prelude_ok, std::string lean_path_env, std::string jit_drv) {
  const auto m = AlMap{};
  const auto m_2 = al_put(m, "compiler", comp);
  const auto m_3 = al_put(m_2, "opt", opt_bin);
  const auto m_4 = al_put(m_3, "eval", eval_bin);
  const auto m_5 = al_put(m_4, "air-eval", air_eval_bin);
  const auto m_6 = al_put(m_5, "ir-verifier", ir_ver);
  const auto m_7 = al_put(m_6, "ir-verify", ir_verify);
  const auto m_8 = al_put(m_7, "lean", lean_tool);
  const auto m_9 = al_put(m_8, "lean-bin", lean_bin);
  const auto m_10 = al_put(m_9, "lean-oracle", lean_oracle);
  const auto m_11 = al_put(m_10, "defer-lean", defer_lean);
  const auto m_12 = al_put(m_11, "prelude-prefix", prelude_prefix);
  const auto m_13 = al_put(m_12, "prelude-ok", prelude_ok);
  const auto m_14 = al_put(m_13, "lean-path-env", lean_path_env);
  const auto m_15 = al_put(m_14, "jit-drv", jit_drv);
  return m_15;
}

/// Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor.
// effects: (!fs !exec !try)
[[nodiscard]] XafzWorkerRes xaf_exec_pool_job(XafzCfg cfg, std::string td, std::vector<AlVal> job) {
  const auto kind = al_nth(int64_t{0}, job);
  const auto idx = al_nth(int64_t{1}, job);
  if (al_eq(kind, al_sym("case"))) {
    const auto cid = al_nth(int64_t{2}, job);
    const auto mode = al_nth(int64_t{3}, job);
    const auto src = al_nth(int64_t{4}, job);
    const auto [err, lean_out, ir_sk] = xaf_run_case_ex(cfg, td, cid, mode, src);
    return std::make_tuple(idx, cid, err, ir_sk, int64_t{0}, lean_out);
  } else if (al_eq(kind, al_sym("jit-shard"))) {
    const auto sid = al_nth(int64_t{2}, job);
    const auto s_start = al_nth(int64_t{3}, job);
    const auto s_end = al_nth(int64_t{4}, job);
    const auto dsrc = al_nth(int64_t{5}, job);
    const auto evs = al_nth(int64_t{6}, job);
    const auto t2s = al_nth(int64_t{7}, job);
    const auto [err, t2_n, je_n] = xaf_run_jit_shard(
      cfg,
      td,
      al_narrow<std::string>(al_get(cfg, "jit-drv")),
      sid,
      s_start,
      s_end,
      dsrc,
      evs,
      t2s
    );
    return std::make_tuple(idx, al_cat("jit-shard-", al_str(sid)), err, t2_n, je_n, "");
  } else if (al_eq(kind, al_sym("lean-prelude"))) {
    const auto ok = xaf_compile_lean_prelude(al_narrow<std::string>(al_get(cfg, "lean-bin")), td);
    return std::make_tuple(
      idx,
      "lean-prelude",
      al_if(al_truthy(ok), [&]() { return nullptr; }, [&]() { return "prelude-fallback"; }),
      int64_t{0},
      int64_t{0},
      ""
    );
  } else if (al_eq(kind, al_sym("lean-check"))) {
    const auto cid = al_nth(int64_t{2}, job);
    const auto native_out = al_nth(int64_t{3}, job);
    const auto err = xaf_lean_check_extracted(
      al_narrow<std::string>(al_get(cfg, "lean-bin")),
      td,
      cid,
      native_out,
      al_narrow<std::optional<std::string>>(al_map_get_or(cfg, "prelude-prefix", nullptr)),
      al_truthy(al_map_get_or(cfg, "prelude-ok", nullptr)),
      al_narrow<std::string>(al_map_get_or(cfg, "lean-path-env", ""))
    );
    return std::make_tuple(idx, cid, err, int64_t{0}, int64_t{0}, "");
  } else {
    const auto jit_n = al_nth(int64_t{2}, job);
    const auto seed_after = al_nth(int64_t{3}, job);
    const auto [err, t2_n, je_n] = xaf_run_jit_batch(cfg, td, jit_n, seed_after);
    return std::make_tuple(idx, "jit-batch", err, t2_n, je_n, "");
  }
}

/// Extract the job index and human-readable case id for active-worker tracking and crash attribution.
[[nodiscard]] XafzJobMetaT xaf_job_meta(std::vector<AlVal> job) {
  const auto kind = al_nth(int64_t{0}, job);
  const auto idx = al_nth(int64_t{1}, job);
  if (al_eq(kind, al_sym("case")) || al_eq(kind, al_sym("lean-check"))) {
    return std::make_tuple(idx, al_nth(int64_t{2}, job));
  } else if (al_eq(kind, al_sym("lean-prelude"))) {
    return std::make_tuple(idx, "lean-prelude");
  } else if (al_eq(kind, al_sym("jit-shard"))) {
    return std::make_tuple(idx, al_cat("jit-shard-", al_str(al_nth(int64_t{2}, job))));
  } else {
    return std::make_tuple(idx, "jit-batch");
  }
}

/// Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown.
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xaf_pool_worker_loop(AlPid<> parent, XafzCfg cfg, std::string td) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    const auto tr = al_try([=]() -> XafzWorkerRes {
      return xaf_exec_pool_job(cfg, td, job);
    });
    const auto res = [&]() -> AlVal {
      if (al_is_vec(tr) && al_eq(al_vec_get_or(tr, int64_t{0}, nullptr), al_sym("ok"))) {
        return al_vec_get_or(tr, int64_t{1}, nullptr);
      } else {
        const auto meta = xaf_job_meta(job);
        const auto idx = al_at_c<0>(meta);
        const auto cid = al_at_c<1>(meta);
        return std::vector<AlVal>{
          idx,
          cid,
          al_cat("fuzz worker exception: ", al_str(al_vec_get_or(tr, int64_t{1}, nullptr))),
          int64_t{0},
          int64_t{0},
          "",
        };
      }
    }();
    (void)(al_send(parent, al_cons(al_self(), res)));
    return true;
  }();
  if (al_truthy(cont)) {
    return xaf_pool_worker_loop(parent, cfg, td);
  } else {
    return nullptr;
  }
}

/// Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop.
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xaf_pool_worker(AlPid<> parent, std::string td, std::string comp, std::string opt_bin, std::string eval_bin, std::string air_eval_bin, std::string ir_ver, bool ir_verify, std::string lean_tool, AlVal lean_bin, bool lean_oracle, bool defer_lean, AlVal prelude_prefix, bool prelude_ok, std::string lean_path_env, std::string jit_drv) {
  const auto cfg = xaf_worker_cfg(
    comp,
    opt_bin,
    eval_bin,
    air_eval_bin,
    ir_ver,
    ir_verify,
    lean_tool,
    lean_bin,
    lean_oracle,
    defer_lean,
    prelude_prefix,
    prelude_ok,
    lean_path_env,
    jit_drv
  );
  return xaf_pool_worker_loop(parent, cfg, td);
}

/// Spawn and monitor n worker actors for bounded parallel fuzz execution.
// effects: (!actors !fs !exec !try)
[[nodiscard]] XafzPidList xaf_spawn_pool_workers(AlPid<> parent, int64_t n, std::string td, XafzCfg cfg, XafzPidList acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto pid = al_spawn(xaf_pool_worker, al_list(
      parent,
      td,
      al_get(cfg, "compiler"),
      al_get(cfg, "opt"),
      al_get(cfg, "eval"),
      al_get(cfg, "air-eval"),
      al_get(cfg, "ir-verifier"),
      al_get(cfg, "ir-verify"),
      al_get(cfg, "lean"),
      al_get(cfg, "lean-bin"),
      al_get(cfg, "lean-oracle"),
      al_map_get_or(cfg, "defer-lean", nullptr),
      al_map_get_or(cfg, "prelude-prefix", nullptr),
      al_map_get_or(cfg, "prelude-ok", nullptr),
      al_map_get_or(cfg, "lean-path-env", ""),
      al_map_get_or(cfg, "jit-drv", "")
    ));
    (void)(al_monitor(pid));
    return xaf_spawn_pool_workers(parent, al_fx_sub(n, int64_t{1}), td, cfg, al_cons(pid, acc));
  }
}

/// Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves.
// local
[[nodiscard]] std::unordered_map<AlPid<>, bool> xaf_init_live_pids(XafzPidList pids, std::unordered_map<AlPid<>, bool> acc) {
  if (al_list_empty(pids)) {
    return acc;
  } else {
    return xaf_init_live_pids(al_tail(pids), al_put(acc, al_head(pids), true));
  }
}

/// Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2.
// local
// effects: !actors
[[nodiscard]] AlVal xaf_drain_worker_downs(std::unordered_map<AlPid<>, bool> live) {
  if (al_len(live) <= int64_t{0}) {
    return nullptr;
  } else {
    const auto wpid = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_pair(xar_msg) &&
        al_eq(al_head(xar_msg), al_sym("down")) &&
        (al_is_pair(al_tail(xar_msg)) &&
          (al_is_pair(al_tail(al_tail(xar_msg))) && al_is_null(al_tail(al_tail(al_tail(xar_msg))))))) {
        const auto p = al_head(al_tail(xar_msg));
        if (al_has(live, p)) {
          return p;
        }
      }
      return nullptr;
    }();
    return xaf_drain_worker_downs(al_del(live, wpid));
  }
}

/// Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers).
// effects: !actors
[[nodiscard]] std::tuple<XafzJobList, int64_t, XafzActiveMap> xaf_dispatch_init(XafzPidList pids, XafzJobList jobs, int64_t pending, XafzActiveMap active) {
  if (al_list_empty(pids)) {
    return std::make_tuple(jobs, pending, active);
  } else if (al_list_empty(jobs)) {
    (void)(al_send(al_head(pids), nullptr));
    return xaf_dispatch_init(al_tail(pids), {}, pending, active);
  } else {
    const auto wpid = al_head(pids);
    const auto job = al_head(jobs);
    (void)(al_send(wpid, job));
    return xaf_dispatch_init(
      al_tail(pids),
      al_tail(jobs),
      al_fx_add(pending, int64_t{1}),
      al_put(active, wpid, xaf_job_meta(job))
    );
  }
}

/// Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes.
[[nodiscard]] XafzPoolResMap xaf_fail_queued(XafzJobList rem_jobs, AlVal reason, XafzPoolResMap res_map) {
  if (al_list_empty(rem_jobs)) {
    return res_map;
  } else {
    const auto meta = xaf_job_meta(al_head(rem_jobs));
    const auto idx = al_at_c<0>(meta);
    const auto cid = al_at_c<1>(meta);
    const auto msg = al_cat("fuzz worker crashed on ", cid, ": ", al_str(reason));
    return xaf_fail_queued(
      al_tail(rem_jobs),
      reason,
      al_put(res_map, idx, std::vector<AlVal>{cid, msg, int64_t{0}, int64_t{0}, ""})
    );
  }
}

/// Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle.
// effects: !actors
[[nodiscard]] std::tuple<XafzPoolResMap, std::unordered_map<AlPid<>, bool>> xaf_pool_loop(XafzJobList rem_jobs, int64_t pending, XafzPoolResMap res_map, XafzActiveMap active, std::unordered_map<AlPid<>, bool> live) {
  if (pending <= int64_t{0}) {
    return std::make_tuple(res_map, live);
  } else {
    const auto wrap = al_recv();
    if (al_is_pair(wrap) && al_eq(al_head(wrap), al_sym("down"))) {
      const auto wpid = al_nth(int64_t{1}, wrap);
      const auto reason = al_nth(int64_t{2}, wrap);
      const auto live1 = al_if(al_has(live, wpid), [&]() { return al_del(live, wpid); }, [&]() { return live; });
      if (!(al_has(active, wpid))) {
        return xaf_pool_loop(rem_jobs, pending, res_map, active, live1);
      } else {
        const auto meta = al_get(active, wpid);
        const auto idx = al_at_c<0>(meta);
        const auto cid = al_at_c<1>(meta);
        const auto msg = al_cat("fuzz worker crashed on ", cid, ": ", al_str(reason));
        const auto nactive = al_del(active, wpid);
        const auto nrm = al_put(res_map, idx, std::vector<AlVal>{cid, msg, int64_t{0}, int64_t{0}, ""});
        const auto npend = al_fx_sub(pending, int64_t{1});
        if ((npend <= int64_t{0}) && al_is_pair(rem_jobs)) {
          return std::make_tuple(xaf_fail_queued(rem_jobs, reason, nrm), live1);
        } else {
          return xaf_pool_loop(rem_jobs, npend, nrm, nactive, live1);
        }
      }
    } else {
      const auto wpid = al_head(wrap);
      const auto res = al_tail(wrap);
      const auto idx = al_at_c<0>(res);
      const auto nactive = al_if(al_has(active, wpid), [&]() { return al_del(active, wpid); }, [&]() { return active; });
      const auto nrm = al_put(res_map, idx, std::vector<AlVal>{
        al_at_c<1>(res),
        al_at_c<2>(res),
        al_at_c<3>(res),
        al_at_c<4>(res),
        al_at_c<5>(res),
      });
      if (al_list_empty(rem_jobs)) {
        (void)(al_send(wpid, nullptr));
        return xaf_pool_loop({}, al_fx_sub(pending, int64_t{1}), nrm, nactive, live);
      } else {
        const auto njob = al_head(rem_jobs);
        (void)(al_send(wpid, njob));
        return xaf_pool_loop(
          al_tail(rem_jobs),
          pending,
          nrm,
          al_put(nactive, wpid, xaf_job_meta(njob)),
          live
        );
      }
    }
  }
}

/// Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results.
// local
// effects: (!actors !fs !exec !try)
[[nodiscard]] XafzPoolResMap xaf_run_pool_wave(XafzCfg cfg, std::string td, XafzJobList jobs_list, int64_t max_workers) {
  const auto tot = xaf_list_len(jobs_list);
  if (tot <= int64_t{0}) {
    return {};
  } else {
    const auto nw = xaf_min2(max_workers, tot);
    const auto pids = xaf_spawn_pool_workers(al_self(), nw, td, cfg, {});
    const auto live0 = xaf_init_live_pids(pids, {});
    const auto [rem, pend, active] = xaf_dispatch_init(pids, jobs_list, int64_t{0}, {});
    const auto [res_map, live_rem] = xaf_pool_loop(rem, pend, {}, active, live0);
    (void)(xaf_drain_worker_downs(live_rem));
    return res_map;
  }
}

/// Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks.
[[nodiscard]] std::tuple<XafzJobList, int64_t, int64_t, int64_t, int64_t> xaf_build_curated_jobs(XafzCuratedList cases, int64_t idx, bool want_lean, bool want_ir, int64_t lean_cnt, int64_t ir_cnt, int64_t air_cnt, XafzJobList acc) {
  if (al_list_empty(cases)) {
    return std::make_tuple(al_reverse(acc), idx, lean_cnt, ir_cnt, air_cnt);
  } else {
    const auto c = al_head(cases);
    const auto mode = al_at_c<0>(c);
    const auto cname = al_at_c<1>(c);
    const auto src = al_at_c<2>(c);
    const auto job = al_list(al_sym("case"), idx, cname, mode, src);
    const auto [nlean, nir, nair] = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt);
    return xaf_build_curated_jobs(
      al_tail(cases),
      al_fx_add(idx, int64_t{1}),
      want_lean,
      want_ir,
      nlean,
      nir,
      nair,
      al_cons(job, acc)
    );
  }
}

/// Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order.
[[nodiscard]] std::tuple<XafzJobList, int64_t, int64_t, int64_t, int64_t, int64_t> xaf_build_fuzz_jobs(int64_t i, int64_t total, int64_t idx, int64_t seed, bool want_lean, bool want_ir, int64_t lean_cnt, int64_t ir_cnt, int64_t air_cnt, XafzJobList acc) {
  if (i >= total) {
    return std::make_tuple(al_reverse(acc), idx, seed, lean_cnt, ir_cnt, air_cnt);
  } else {
    const auto mode = al_mod(i, int64_t{6});
    const auto cid = al_cat("fuzz_", al_str(i));
    const auto [s2, src] = xaf_gen_by_mode(seed, mode);
    const auto [nlean, nir, nair] = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt);
    return xaf_build_fuzz_jobs(
      al_fx_add(i, int64_t{1}),
      total,
      al_fx_add(idx, int64_t{1}),
      s2,
      want_lean,
      want_ir,
      nlean,
      nir,
      nair,
      al_cons(al_list(al_sym("case"), idx, cid, mode, src), acc)
    );
  }
}

/// Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence.
// local
[[nodiscard]] std::tuple<XafzJobList, int64_t> xaf_build_jit_shard_jobs(int64_t i, int64_t jit_n, int64_t shard_sz, int64_t shard_id, int64_t job_idx, int64_t seed, XafzJobList acc) {
  if (i >= jit_n) {
    return std::make_tuple(al_reverse(acc), job_idx);
  } else {
    const auto end_i = xaf_min2(al_fx_add(i, shard_sz), jit_n);
    const auto [s2, data_src, eval_cases, t2_cases] = xaf_gen_jit_batch_loop(i, end_i, seed, {}, {}, {});
    const auto job = al_list(
      al_sym("jit-shard"),
      job_idx,
      shard_id,
      i,
      end_i,
      data_src,
      eval_cases,
      t2_cases
    );
    return xaf_build_jit_shard_jobs(
      end_i,
      jit_n,
      shard_sz,
      al_fx_add(shard_id, int64_t{1}),
      al_fx_add(job_idx, int64_t{1}),
      s2,
      al_cons(job, acc)
    );
  }
}

/// Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error.
[[nodiscard]] std::optional<std::string> xaf_check_pool_cases(XafzPoolResMap res_map, int64_t i, int64_t total) {
  if (i >= total) {
    return std::nullopt;
  } else if (!(al_has(res_map, i))) {
    return al_cat("missing pool result for case idx=", al_str(i));
  } else {
    const auto ent = al_get(res_map, i);
    const auto err = al_at_c<1>(ent);
    if (!al_is_null(err)) {
      return err;
    } else {
      return xaf_check_pool_cases(res_map, al_fx_add(i, int64_t{1}), total);
    }
  }
}

/// Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts.
// local
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t> xaf_check_jit_shards(XafzPoolResMap res_map, int64_t i, int64_t end_idx, int64_t t2_acc, int64_t je_acc) {
  if (i >= end_idx) {
    return std::make_tuple(std::nullopt, t2_acc, je_acc);
  } else if (!(al_has(res_map, i))) {
    return std::make_tuple(al_cat("missing pool result for jit-shard idx=", al_str(i)), int64_t{0}, int64_t{0});
  } else {
    const auto ent = al_get(res_map, i);
    const auto err = al_at_c<1>(ent);
    if (!al_is_null(err)) {
      return std::make_tuple(err, int64_t{0}, int64_t{0});
    } else {
      return xaf_check_jit_shards(
        res_map,
        al_fx_add(i, int64_t{1}),
        end_idx,
        al_fx_add(t2_acc, al_at_c<2>(ent)),
        al_fx_add(je_acc, al_at_c<3>(ent))
      );
    }
  }
}

/// Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1].
// local
[[nodiscard]] std::tuple<XafzJobList, int64_t> xaf_collect_deferred_lean_jobs(XafzPoolResMap res_map, int64_t i, int64_t idx2, int64_t lidx, XafzJobList acc) {
  if (i >= idx2) {
    return std::make_tuple(al_reverse(acc), lidx);
  } else {
    const auto ent = al_get(res_map, i);
    const auto cid = al_at_c<0>(ent);
    const auto lout = al_at_c<4>(ent);
    if (al_len(lout) > int64_t{0}) {
      return xaf_collect_deferred_lean_jobs(
        res_map,
        al_fx_add(i, int64_t{1}),
        idx2,
        al_fx_add(lidx, int64_t{1}),
        al_cons(al_list(al_sym("lean-check"), lidx, cid, lout), acc)
      );
    } else {
      return xaf_collect_deferred_lean_jobs(res_map, al_fx_add(i, int64_t{1}), idx2, lidx, acc);
    }
  }
}

/// Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1].
// local
[[nodiscard]] int64_t xaf_sum_pool_ir_skips(XafzPoolResMap res_map, int64_t i, int64_t total, int64_t acc) {
  if (i >= total) {
    return acc;
  } else {
    const auto sk = al_if(al_has(res_map, i), [&]() { return al_at_c<2>(al_get(res_map, i)); }, [&]() { return int64_t{0}; });
    return xaf_sum_pool_ir_skips(res_map, al_fx_add(i, int64_t{1}), total, al_fx_add(acc, sk));
  }
}

/// Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run.
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t> xaf_run_serial(XafzCfg cfg, std::string td, bool self_test, int64_t count, int64_t jit_n) {
  const auto want_lean = al_map_get_or(cfg, "lean-oracle", nullptr);
  const auto est_lean = al_if(al_truthy(want_lean), [&]() { return al_fx_add((self_test ? int64_t{2} : int64_t{0}), al_fx_add(al_div(count, int64_t{3}), ((al_mod(count, int64_t{6}) > int64_t{0}) ? int64_t{1} : int64_t{0}))); }, [&]() { return int64_t{0}; });
  const auto cfg_use = [&]() -> AlVal {
    if (al_truthy(want_lean) && (est_lean >= int64_t{2})) {
      const auto ppfx = xaf_prepare_lean_prelude(al_narrow<std::string>(al_get(cfg, "lean")), td);
      if (al_is_null(ppfx)) {
        return cfg;
      } else {
        const auto pok = xaf_compile_lean_prelude(al_narrow<std::string>(al_get(cfg, "lean-bin")), td);
        return al_put(al_put(al_put(cfg, "prelude-prefix", ppfx), "prelude-ok", pok), "lean-path-env", xaf_lean_path_env(td));
      }
    } else {
      return cfg;
    }
  }();
  const auto [e_cur, lean_c0, ir_c0, air_c0, ir_sk0] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> {
    if (self_test) {
      return xaf_run_curated_loop(
        cfg_use,
        td,
        xaf_curated_cases(),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
    } else {
      return std::make_tuple(nullptr, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
    }
  }();
  if (!al_is_null(e_cur)) {
    return std::make_tuple(e_cur, lean_c0, ir_c0, air_c0, int64_t{0}, int64_t{0}, ir_sk0);
  } else {
    const auto [e_rnd, lean_c1, ir_c1, air_c1, seed_after, ir_sk1] = xaf_run_fuzz_loop(
      cfg_use,
      td,
      int64_t{0},
      count,
      al_narrow<int64_t>(al_map_get_or(cfg_use, "seed", int64_t{1337})),
      lean_c0,
      ir_c0,
      air_c0,
      ir_sk0
    );
    if (!al_is_null(e_rnd)) {
      return std::make_tuple(e_rnd, lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk1);
    } else {
      const auto [e_jb, t2_n, je_n] = xaf_run_jit_batch(cfg_use, td, jit_n, seed_after);
      if (!al_is_null(e_jb)) {
        return std::make_tuple(e_jb, lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk1);
      } else {
        return std::make_tuple(std::nullopt, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk1);
      }
    }
  }
}

/// Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
/// Case indices stay in seed order for result accounting; each group keeps its original order.
// local
[[nodiscard]] XafzJobList xaf_prioritize_cases(XafzJobList jobs, XafzJobList heavy, XafzJobList light) {
  if (al_list_empty(jobs)) {
    return al_append(al_reverse(heavy), al_reverse(light));
  } else {
    const auto job = al_head(jobs);
    const auto mode = al_nth(int64_t{3}, job);
    if ((mode == int64_t{0}) || (mode == int64_t{1})) {
      return xaf_prioritize_cases(al_tail(jobs), al_cons(job, heavy), light);
    } else {
      return xaf_prioritize_cases(al_tail(jobs), heavy, al_cons(job, light));
    }
  }
}

/// Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded.
// local
[[nodiscard]] int64_t xaf_first_pool_err_idx(XafzPoolResMap res_map, int64_t i, int64_t total) {
  if (i >= total) {
    return total;
  } else if (!(al_has(res_map, i))) {
    return i;
  } else if (!(al_is_null(al_at_c<1>(al_get(res_map, i))))) {
    return i;
  } else {
    return xaf_first_pool_err_idx(res_map, al_fx_add(i, int64_t{1}), total);
  }
}

/// Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
/// Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
// effects: (!actors !fs !exec !try)
[[nodiscard]] std::tuple<std::optional<std::string>, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t> xaf_run_parallel(XafzCfg cfg, std::string td, bool self_test, int64_t count, int64_t jit_n, int64_t jobs) {
  const auto want_lean = al_map_get_or(cfg, "lean-oracle", nullptr);
  const auto want_ir = al_map_get_or(cfg, "ir-verify", nullptr);
  const auto seed0 = al_map_get_or(cfg, "seed", int64_t{1337});
  const auto [cur_jobs, idx1, lean_c0, ir_c0, air_c0] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> {
    if (self_test) {
      return xaf_build_curated_jobs(
        xaf_curated_cases(),
        int64_t{0},
        al_truthy(want_lean),
        al_truthy(want_ir),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        {}
      );
    } else {
      return std::make_tuple(nullptr, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
    }
  }();
  const auto [rnd_jobs, idx2, seed_after, lean_c1, ir_c1, air_c1] = xaf_build_fuzz_jobs(
    int64_t{0},
    count,
    idx1,
    seed0,
    al_truthy(want_lean),
    al_truthy(want_ir),
    lean_c0,
    ir_c0,
    air_c0,
    {}
  );
  const auto drv_lp = al_if((jit_n > int64_t{0}), [&]() { return xaf_path_join(td, "jit_batch_drv.aln"); }, [&]() { return ""; });
  [[maybe_unused]] const auto _wdrv = al_if((jit_n > int64_t{0}), [&]() { return al_write_file(drv_lp, xaf_jit_batch_driver_src()); }, [&]() { return nullptr; });
  const auto raw_ssz = al_if((jit_n > int64_t{0}), [&]() { return al_div(al_fx_add(jit_n, al_fx_sub(jobs, int64_t{1})), jobs); }, [&]() { return int64_t{0}; });
  const auto shard_sz = al_if((raw_ssz < int64_t{2}), [&]() { return int64_t{2}; }, [&]() { return raw_ssz; });
  const auto [jit_jobs, idx3] = [&]() -> std::tuple<AlVal, AlVal> {
    if (jit_n > int64_t{0}) {
      return xaf_build_jit_shard_jobs(
        int64_t{0},
        jit_n,
        shard_sz,
        int64_t{0},
        idx2,
        (seed_after ^ int64_t{1659781337}),
        {}
      );
    } else {
      return std::make_tuple(nullptr, idx2);
    }
  }();
  const auto prelude_prefix = al_if((al_truthy(want_lean) && (lean_c1 >= int64_t{2})), [&]() { return xaf_prepare_lean_prelude(al_narrow<std::string>(al_get(cfg, "lean")), td); }, [&]() { return nullptr; });
  const auto use_defer = (!al_is_null(prelude_prefix));
  const auto case_jobs = xaf_prioritize_cases(al_append(cur_jobs, rnd_jobs), {}, {});
  const auto work_jobs = al_append(jit_jobs, case_jobs);
  const auto all_jobs = al_if(al_truthy(use_defer), [&]() { return al_cons(al_list(al_sym("lean-prelude"), idx3), work_jobs); }, [&]() { return work_jobs; });
  const auto cfg_w1 = al_put(al_put(cfg, "defer-lean", use_defer), "jit-drv", drv_lp);
  if (al_is_null(all_jobs)) {
    return std::make_tuple(std::nullopt, lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto res_map = xaf_run_pool_wave(cfg_w1, td, all_jobs, jobs);
    const auto err_idx = xaf_first_pool_err_idx(res_map, int64_t{0}, idx2);
    const auto ir_sk = xaf_sum_pool_ir_skips(res_map, int64_t{0}, idx2, int64_t{0});
    const auto lean_err = [&]() -> AlVal {
      if (!al_truthy(use_defer)) {
        return nullptr;
      } else {
        const auto [lean_jobs, ln] = xaf_collect_deferred_lean_jobs(res_map, int64_t{0}, err_idx, int64_t{0}, {});
        if ((err_idx == idx2) && (!(ln == lean_c1))) {
          return al_cat("deferred Lean oracle count mismatch: expected=", al_str(lean_c1), " got=", al_str(ln));
        } else if (ln <= int64_t{0}) {
          return nullptr;
        } else {
          const auto prelude_ok = (al_has(res_map, idx3) && al_is_null(al_at_c<1>(al_get(res_map, idx3))));
          const auto cfg_w2 = al_put(al_put(al_put(cfg, "prelude-prefix", prelude_prefix), "prelude-ok", prelude_ok), "lean-path-env", xaf_lean_path_env(td));
          const auto lmap = xaf_run_pool_wave(cfg_w2, td, lean_jobs, jobs);
          return xaf_check_pool_cases(lmap, int64_t{0}, ln);
        }
      }
    }();
    if (!al_is_null(lean_err)) {
      return std::make_tuple(lean_err, lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk);
    } else if (err_idx < idx2) {
      return std::make_tuple(xaf_check_pool_cases(res_map, err_idx, idx2), lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk);
    } else {
      const auto [jit_err, t2_n, je_n] = xaf_check_jit_shards(res_map, idx2, idx3, int64_t{0}, int64_t{0});
      if (!al_is_null(jit_err)) {
        return std::make_tuple(jit_err, lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk);
      } else if ((jit_n > int64_t{0}) && (!(je_n == jit_n))) {
        return std::make_tuple(al_cat("jit-batch eval count mismatch: expected=", al_str(jit_n), " got=", al_str(je_n)), lean_c1, ir_c1, air_c1, int64_t{0}, int64_t{0}, ir_sk);
      } else {
        return std::make_tuple(std::nullopt, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk);
      }
    }
  }
}

/// Print CLI usage, flags, and default sibling-binary paths for alien-fuzz.
// effects: !io
[[nodiscard]] int64_t xaf_print_help() {
  (void)(al_print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien-fuzz [options]"));
  (void)(al_print("  --seed <N>            PRNG seed (default: 1337)"));
  (void)(al_print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)"));
  (void)(al_print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)"));
  (void)(al_print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)"));
  (void)(al_print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)"));
  (void)(al_print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)"));
  (void)(al_print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)"));
  (void)(al_print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)"));
  (void)(al_print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)"));
  (void)(al_print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)"));
  (void)(al_print("  --ir-verify           Require live IR CFG verification on every full fuzz case"));
  (void)(al_print("  --no-ir-verify        Disable live IR CFG verification"));
  (void)(al_print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)"));
  (void)(al_print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)"));
  (void)(al_print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)"));
  (void)(al_print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)"));
  (void)(al_print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite"));
  (void)(al_print("  --help, -h            Show this help message"));
  return int64_t{0};
}

/// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
/// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
/// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
/// Scan backward to find the last '/' separator in an absolute executable path.
[[nodiscard]] int64_t xaf_last_slash(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xaf_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink).
// effects: (!fs-ro !exec)
[[nodiscard]] std::optional<std::string> xaf_self_dir() {
  const auto direct = sys_readlink("/proc/self/exe");
  if ((!al_is_null(direct)) &&
    (al_len(direct) > int64_t{1}) &&
    (al_at_c<0>(direct) == int64_t{47})) {
    const auto i = xaf_last_slash(direct, al_fx_sub(al_len(direct), int64_t{1}));
    if (i > int64_t{0}) {
      return al_sub(direct, int64_t{0}, i);
    } else {
      return "/";
    }
  } else {
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"), "");
    const auto raw = al_nth(int64_t{1}, ex);
    const auto n0 = al_len(raw);
    const auto out = al_if(((n0 > int64_t{0}) && (al_at(raw, al_fx_sub(n0, int64_t{1})) == int64_t{10})), [&]() { return al_sub(raw, int64_t{0}, al_fx_sub(n0, int64_t{1})); }, [&]() { return raw; });
    const auto n = al_len(out);
    if ((al_nth(int64_t{0}, ex) == int64_t{0}) &&
      (n > int64_t{1}) &&
      (al_at_c<0>(out) == int64_t{47})) {
      const auto i = xaf_last_slash(out, al_fx_sub(n, int64_t{1}));
      if (i > int64_t{0}) {
        return al_sub(out, int64_t{0}, i);
      } else {
        return "/";
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Construct a sibling binary path under the resolved executable directory.
[[nodiscard]] std::string xaf_default_path(std::optional<std::string> dir, std::string name) {
  if (al_is_null(dir)) {
    return "";
  } else if (al_equal(dir, "/")) {
    return al_cat("/", name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Populate an unset tool-path config key with its default sibling executable path.
[[nodiscard]] XafzCfg xaf_fill_default(XafzCfg cfg, std::string key, std::string name, std::optional<std::string> dir) {
  if (al_is_null(al_map_get_or(cfg, key, nullptr))) {
    return al_put(cfg, key, xaf_default_path(dir, name));
  } else {
    return cfg;
  }
}

/// Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries.
// effects: (!fs-ro !exec)
[[nodiscard]] XafzCfg xaf_fill_defaults(XafzCfg cfg) {
  const auto dir = xaf_self_dir();
  const auto c1 = xaf_fill_default(cfg, "compiler", "alien-compiler", dir);
  const auto c2 = xaf_fill_default(c1, "eval", "alien-eval", dir);
  const auto c3 = xaf_fill_default(c2, "air-eval", "alien-air-eval", dir);
  const auto c4 = xaf_fill_default(c3, "opt", "alien-opt", dir);
  const auto c5 = xaf_fill_default(c4, "ir-verifier", "alien-ir-verify", dir);
  return xaf_fill_default(c5, "lean", "alien-lean", dir);
}

/// Build the initial configuration map with default seed, concurrency, and unset tool overrides.
[[nodiscard]] XafzCfg xaf_default_cfg() {
  const auto m = AlMap{};
  const auto m_2 = al_put(m, "seed", int64_t{1337});
  const auto m_3 = al_put(m_2, "count", nullptr);
  const auto m_4 = al_put(m_3, "jit-batch", nullptr);
  const auto m_5 = al_put(m_4, "jobs", int64_t{6});
  const auto m_6 = al_put(m_5, "compiler", nullptr);
  const auto m_7 = al_put(m_6, "eval", nullptr);
  const auto m_8 = al_put(m_7, "air-eval", nullptr);
  const auto m_9 = al_put(m_8, "opt", nullptr);
  const auto m_10 = al_put(m_9, "ir-verifier", nullptr);
  const auto m_11 = al_put(m_10, "ir-verify-mode", al_sym("auto"));
  const auto m_12 = al_put(m_11, "ir-verify", nullptr);
  const auto m_13 = al_put(m_12, "lean", nullptr);
  const auto m_14 = al_put(m_13, "lean-bin", nullptr);
  const auto m_15 = al_put(m_14, "lean-oracle", nullptr);
  const auto m_16 = al_put(m_15, "keep-workspace", nullptr);
  const auto m_17 = al_put(m_16, "self-test", nullptr);
  const auto m_18 = al_put(m_17, "help", nullptr);
  return m_18;
}

/// Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
/// --jobs alone also rejects 0.
// local
[[nodiscard]] AlVal xaf_m_uint_flag_spec(std::string a) {
  if (al_equal(a, "--seed")) {
    return al_cons(int64_t{4294967295LL}, "invalid integer for --seed (expected 0..4294967295): ");
  } else if (al_equal(a, "--count")) {
    return al_cons(int64_t{1000000}, "invalid integer for --count (expected 0..1000000): ");
  } else if (al_equal(a, "--jit-batch")) {
    return al_cons(int64_t{1000000}, "invalid integer for --jit-batch (expected 0..1000000): ");
  } else if (al_equal(a, "--jobs")) {
    return al_cons(int64_t{16}, "invalid value for --jobs (expected 1..16): ");
  } else {
    return nullptr;
  }
}

/// True for the flags that take one tool-path value stored under the flag name without its `--`.
// local
[[nodiscard]] bool xaf_m_path_flag_p(std::string a) {
  return (!(al_is_null(al_member(a, al_list(
    "--compiler",
    "--eval",
    "--air-eval",
    "--opt",
    "--ir-verifier",
    "--lean",
    "--lean-bin"
  )))));
}

/// Consume the value of a validated numeric flag described by SPEC and continue parsing.
// local
[[nodiscard]] XafzOkAny xaf_m_take_uint(std::string a, XafzStrList rem, XafzCfg cfg, AlVal spec) {
  if (al_list_empty(rem)) {
    return XafzOkAny{nullptr, al_cat("missing value for ", a)};
  } else {
    const auto v = xaf_parse_uint(al_head(rem));
    if (al_is_null(v) || (al_equal(a, "--jobs") && (v < int64_t{1})) || (v > al_head(spec))) {
      return XafzOkAny{nullptr, al_cat(al_tail(spec), al_head(rem))};
    } else {
      return xaf_parse_args_loop(al_tail(rem), al_put(cfg, al_sub(a, int64_t{2}, al_len(a)), v));
    }
  }
}

/// Parse and validate alien-fuzz CLI flags into the configuration map.
[[nodiscard]] XafzOkAny xaf_parse_args_loop(XafzStrList args, XafzCfg cfg) {
  if (al_list_empty(args)) {
    return XafzOkAny{true, cfg};
  } else {
    const auto a = al_head(args);
    const auto rem = al_tail(args);
    const auto uspec = xaf_m_uint_flag_spec(a);
    if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "help", true));
    } else if (!al_is_null(uspec)) {
      return xaf_m_take_uint(a, rem, cfg, uspec);
    } else if (xaf_m_path_flag_p(a)) {
      if (al_list_empty(rem)) {
        return XafzOkAny{nullptr, al_cat("missing value for ", a)};
      } else {
        return xaf_parse_args_loop(
          al_tail(rem),
          al_put(cfg, al_sub(a, int64_t{2}, al_len(a)), al_head(rem))
        );
      }
    } else if (al_equal(a, "--ir-verify")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "ir-verify-mode", al_sym("on")));
    } else if (al_equal(a, "--no-ir-verify")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "ir-verify-mode", al_sym("off")));
    } else if (al_equal(a, "--lean-oracle")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "lean-oracle", true));
    } else if (al_equal(a, "--keep-workspace")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "keep-workspace", true));
    } else if (al_equal(a, "--self-test")) {
      return xaf_parse_args_loop(rem, al_put(cfg, "self-test", true));
    } else {
      return XafzOkAny{nullptr, al_cat("unknown argument: ", a)};
    }
  }
}

/// Strip trailing LF/CR bytes up to end using the shared right-scan helper.
[[nodiscard]] std::string xaf_rstrip_nl_loop(std::string s, int64_t end) {
  const auto hi = xaf_scan_right_while(s, end, int64_t{0}, xaf_is_nl);
  if (hi <= int64_t{0}) {
    return "";
  } else {
    return al_sub(s, int64_t{0}, hi);
  }
}

/// Strip trailing newline bytes from a string.
[[nodiscard]] std::string xaf_rstrip_nl(std::string s) {
  return xaf_rstrip_nl_loop(s, al_len(s));
}

/// Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
/// Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XafzOkStr xaf_mktemp_dir() {
  const auto pr = xaf_proc_env_read();
  if (!al_truthy(al_head(pr))) {
    const auto ex = al_sys_exec(al_list(
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\""
    ), "");
    const auto rc = al_nth(int64_t{0}, ex);
    const auto td = xaf_rstrip_nl(al_nth(int64_t{1}, ex));
    if ((rc == int64_t{0}) && (al_len(td) > int64_t{0}) && (al_at_c<0>(td) == int64_t{47})) {
      return XafzOkStr{true, td};
    } else {
      return XafzOkStr{nullptr, "failed to create private temporary directory"};
    }
  } else {
    const auto buf = al_tail(pr);
    const auto env_td = xaf_proc_env_find(buf, int64_t{0}, al_len(buf), "TMPDIR", int64_t{6});
    const auto base = [&]() -> AlVal {
      if ((!al_is_null(env_td)) &&
        (al_len(env_td) > int64_t{0}) &&
        (al_at_c<0>(env_td) == int64_t{47})) {
        return env_td;
      } else {
        return "/tmp";
      }
    }();
    const auto template_ = xaf_path_join(base, "xa_fuzz.XXXXXXXX");
    const auto ex = al_sys_exec(al_list("mktemp", "-d", "--", template_), "");
    const auto rc = al_nth(int64_t{0}, ex);
    const auto td = xaf_rstrip_nl(al_nth(int64_t{1}, ex));
    if ((rc == int64_t{0}) && (al_len(td) > int64_t{0}) && (al_at_c<0>(td) == int64_t{47})) {
      const auto st = sys_lstat(td);
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{4095}) == int64_t{448})) {
        return XafzOkStr{true, td};
      } else {
        const auto ch = al_sys_exec(al_list("chmod", "00700", "--", td), "");
        if (al_nth(int64_t{0}, ch) == int64_t{0}) {
          return XafzOkStr{true, td};
        } else {
          (void)(al_sys_exec(al_list("/bin/rm", "-rf", "--", td), ""));
          return XafzOkStr{nullptr, "failed to create private temporary directory"};
        }
      }
    } else {
      return XafzOkStr{nullptr, "failed to create private temporary directory"};
    }
  }
}

/// Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner.
// local
// effects: (!io !exec)
[[nodiscard]] int64_t xaf_cleanup_and_exit_opt(std::optional<std::string> td, AlVal t0, AlVal ok_p, std::string msg, bool keep_work) {
  const auto ms = xaf_ms_since(t0);
  const auto preserve = al_and((!al_truthy(ok_p)), [&]() -> AlVal { return keep_work; });
  if ((!al_truthy(preserve)) &&
    (!al_is_null(td)) &&
    (al_len(td) > int64_t{0}) &&
    (al_at_c<0>(td) == int64_t{47})) {
    (void)(al_sys_exec(al_list("/bin/rm", "-rf", "--", td), ""));
  }
  if (al_truthy(ok_p)) {
    if (al_is_str(ok_p)) {
      (void)(al_print(al_cat("FUZZ PASSED WITH SKIPPED CHECKS (", ok_p, ") (", al_str(ms), " ms): ", msg)));
    } else {
      (void)(al_print(al_cat("FUZZ PASS (", al_str(ms), " ms): ", msg)));
    }
    return int64_t{0};
  } else {
    (void)(al_print(al_cat("FUZZ FAIL (", al_str(ms), " ms): ", msg)));
    if (al_truthy(preserve) && (!al_is_null(td)) && (al_len(td) > int64_t{0})) {
      (void)(al_print(al_cat("  reproducer workspace preserved at: ", td)));
    }
    return int64_t{1};
  }
}

/// Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default).
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xaf_cleanup_and_exit(std::optional<std::string> td, AlVal t0, AlVal ok_p, std::string msg) {
  return xaf_cleanup_and_exit_opt(
    td,
    t0,
    ok_p,
    msg,
    al_equal(xaf_getenv("ALIEN_FUZZ_KEEP_WORK"), "1")
  );
}

/// Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary.
// local
// effects: (!io !exec)
[[nodiscard]] int64_t xaf_finish_run(std::string td, AlVal t0, XafzCfg cfg, bool self_test, int64_t count, int64_t jit_n, bool exp_lean_oracle, bool lean_skip, std::string lean_skip_why, bool ir_skip, AlVal skip_banner, bool keep_work, std::vector<AlVal> rv) {
  const auto run_err = al_at_c<0>(rv);
  const auto lean_c1 = al_at_c<1>(rv);
  const auto ir_c1 = al_at_c<2>(rv);
  const auto air_c1 = al_at_c<3>(rv);
  const auto t2_n = al_at_c<4>(rv);
  const auto je_n = al_at_c<5>(rv);
  const auto ir_sk = al_at_c<6>(rv);
  const auto seed_s = al_str(al_get(cfg, "seed"));
  if (!al_is_null(run_err)) {
    return xaf_cleanup_and_exit_opt(
      td,
      t0,
      nullptr,
      al_cat(run_err, " (seed=", seed_s, ")"),
      keep_work
    );
  } else if (exp_lean_oracle && (lean_c1 <= int64_t{0})) {
    return xaf_cleanup_and_exit_opt(
      td,
      t0,
      nullptr,
      al_cat("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=", seed_s, " count=", al_str(count), ")"),
      keep_work
    );
  } else {
    const auto cur_n = al_if(self_test, [&]() { return xaf_list_len(xaf_curated_cases()); }, [&]() { return int64_t{0}; });
    const auto tot = al_fx_add(al_fx_add(cur_n, count), jit_n);
    const auto ir_sk_note = al_cat("alien-ir-verify skipped ", al_str(ir_sk), " sub-check(s)");
    const auto banner = [&]() -> AlVal {
      if (ir_sk > int64_t{0}) {
        if (al_is_str(skip_banner)) {
          return al_cat(skip_banner, "; ", ir_sk_note);
        } else {
          return ir_sk_note;
        }
      } else {
        return skip_banner;
      }
    }();
    return xaf_cleanup_and_exit_opt(
      td,
      t0,
      banner,
      al_cat("cases=", al_str(tot), " curated=", al_str(cur_n), " random=", al_str(count), " seed=", seed_s, " lean_oracles=", al_str(lean_c1), al_if(lean_skip, [&]() { return al_cat("(SKIPPED: ", lean_skip_why, ")"); }, [&]() { return ""; }), " air_eval=", al_str(air_c1), " ir_verified=", al_str(ir_c1), (ir_skip ? "(SKIPPED: alien-ir-verify not found)" : ""), " ir_skips=", al_str(ir_sk), " jit_batch=", al_str(jit_n), " tier2_seccomp=", al_str(t2_n), " jit_eval=", al_str(je_n), " mismatches=0 crashes=0"),
      keep_work
    );
  }
}

/// Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] int64_t xa_cli_main() {
  const auto t0 = al_sys_time_ns();
  const auto argv = al_tail(al_sys_argv());
  if (al_truthy(xaf_t18_cli_intercept_p(argv))) {
    return xaf_t18_cli_main(argv, t0);
  } else {
    const auto pres = xaf_parse_args_loop(argv, xaf_default_cfg());
    if (al_is_null(al_head(pres))) {
      (void)(al_print(al_cat("alien-fuzz: error: ", al_tail(pres))));
      return int64_t{2};
    } else {
      const auto raw_cfg = al_tail(pres);
      const auto exp_lean_tool = al_get(raw_cfg, "lean");
      const auto exp_ir_ver = al_get(raw_cfg, "ir-verifier");
      const auto cfg0 = xaf_fill_defaults(raw_cfg);
      if (al_truthy(al_get(cfg0, "help"))) {
        return xaf_print_help();
      } else {
        const auto self_test = al_get(cfg0, "self-test");
        const auto raw_cnt = al_get(cfg0, "count");
        const auto count = [&]() -> AlVal {
          if (al_is_null(raw_cnt)) {
            if (al_truthy(self_test)) {
              return int64_t{15};
            } else {
              return int64_t{25};
            }
          } else {
            return raw_cnt;
          }
        }();
        const auto raw_jb = al_get(cfg0, "jit-batch");
        const auto jit_n = [&]() -> AlVal {
          if (al_is_null(raw_jb)) {
            if (al_truthy(self_test)) {
              return int64_t{40};
            } else {
              return int64_t{60};
            }
          } else {
            return raw_jb;
          }
        }();
        const auto exp_lean_bin = al_get(cfg0, "lean-bin");
        const auto exp_lean_oracle = al_get(cfg0, "lean-oracle");
        const auto lean_tool = al_get(cfg0, "lean");
        const auto lean_tool_ok = xaf_executable_p(lean_tool);
        const auto exp_lean_bin_bad = ((!al_is_null(exp_lean_bin)) && (!xaf_executable_p(exp_lean_bin)));
        const auto exp_lean_tool_bad = ((!al_is_null(exp_lean_tool)) && (!xaf_executable_p(exp_lean_tool)));
        const auto exp_ir_ver_bad = ((!al_is_null(exp_ir_ver)) && (!xaf_executable_p(exp_ir_ver)));
        const auto lean_bin = [&]() -> AlVal {
          if (al_truthy(exp_lean_bin_bad) ||
            ((!al_truthy(self_test)) && (!al_truthy(exp_lean_oracle)) && al_is_null(exp_lean_bin))) {
            return nullptr;
          } else {
            return xaf_resolve_lean(exp_lean_bin);
          }
        }();
        const auto ir_ver = al_get(cfg0, "ir-verifier");
        const auto ir_mode0 = al_get(cfg0, "ir-verify-mode");
        const auto ir_mode = al_if((al_truthy(self_test) && al_eq(ir_mode0, al_sym("auto"))), [&]() { return al_sym("on"); }, [&]() { return ir_mode0; });
        const auto ir_avail = xaf_executable_p(ir_ver);
        const auto want_ir = [&]() -> AlVal {
          if (al_eq(ir_mode, al_sym("on"))) {
            return true;
          } else if (al_eq(ir_mode, al_sym("off"))) {
            return nullptr;
          } else {
            return ir_avail;
          }
        }();
        const auto comp = al_get(cfg0, "compiler");
        const auto opt_bin = al_get(cfg0, "opt");
        const auto eval_bin = al_get(cfg0, "eval");
        const auto air_eval_bin = al_get(cfg0, "air-eval");
        const auto jobs = al_get(cfg0, "jobs");
        if (al_truthy(exp_lean_bin_bad)) {
          (void)(al_print(al_cat("alien-fuzz: --lean-bin not executable: ", exp_lean_bin)));
          return int64_t{1};
        } else if (al_truthy(exp_lean_tool_bad)) {
          (void)(al_print(al_cat("alien-fuzz: --lean not executable: ", exp_lean_tool)));
          return int64_t{1};
        } else if (al_truthy(exp_ir_ver_bad)) {
          (void)(al_print(al_cat("alien-fuzz: --ir-verifier not executable: ", exp_ir_ver)));
          return int64_t{1};
        } else if (al_truthy(exp_lean_oracle) && al_is_null(lean_bin)) {
          (void)(al_print("alien-fuzz: --lean-oracle requested but lean binary not found"));
          return int64_t{1};
        } else if (al_truthy(exp_lean_oracle) && (!al_truthy(lean_tool_ok))) {
          (void)(al_print(al_cat("alien-fuzz: --lean-oracle requested but alien-lean not executable: ", lean_tool)));
          return int64_t{1};
        } else if (!xaf_executable_p(comp)) {
          (void)(al_print(al_cat("alien-fuzz: compiler not executable: ", comp)));
          return int64_t{1};
        } else if (!xaf_executable_p(opt_bin)) {
          (void)(al_print(al_cat("alien-fuzz: optimizer not executable: ", opt_bin)));
          return int64_t{1};
        } else if (!xaf_executable_p(eval_bin)) {
          (void)(al_print(al_cat("alien-fuzz: evaluator not executable: ", eval_bin)));
          return int64_t{1};
        } else if (!xaf_executable_p(air_eval_bin)) {
          (void)(al_print(al_cat("alien-fuzz: AIR evaluator not executable: ", air_eval_bin)));
          return int64_t{1};
        } else if (al_eq(ir_mode, al_sym("on")) && (!al_truthy(ir_avail))) {
          (void)(al_print(al_cat("alien-fuzz: --ir-verify enabled but verifier not executable: ", ir_ver)));
          return int64_t{1};
        } else if (al_truthy(self_test) && (!xaf_ir_summary_self_test())) {
          (void)(al_print("alien-fuzz: IR summary parser self-test failed"));
          return int64_t{1};
        } else if (al_truthy(self_test) && (!xaf_lean_oracle_template_self_test())) {
          (void)(al_print("alien-fuzz: Lean oracle template self-test failed"));
          return int64_t{1};
        } else {
          const auto lean_skip = al_and(
            self_test,
            [&]() -> AlVal {
              return ((!al_truthy(exp_lean_oracle)) && (al_is_null(lean_bin) || (!al_truthy(lean_tool_ok))));
            }
          );
          const auto lean_skip_why = (al_is_null(lean_bin) ? "lean not found" : "alien-lean not found");
          const auto ir_skip = (al_eq(ir_mode, al_sym("auto")) && (!al_truthy(ir_avail)));
          [[maybe_unused]] const auto _lsk = al_if(al_truthy(lean_skip), [&]() { return al_print(al_cat("[SKIP] Lean 4 differential oracle: ", lean_skip_why)); }, [&]() { return nullptr; });
          [[maybe_unused]] const auto _isk = al_if(al_truthy(ir_skip), [&]() { return al_print("[SKIP] Live IR CFG verifier: alien-ir-verify not found"); }, [&]() { return nullptr; });
          const auto skip_banner = [&]() -> AlVal {
            if (al_truthy(lean_skip) && al_truthy(ir_skip)) {
              return al_cat(lean_skip_why, "; alien-ir-verify not found");
            } else if (al_truthy(lean_skip)) {
              return al_cat(lean_skip_why, "; Lean oracle NOT verified");
            } else if (al_truthy(ir_skip)) {
              return "alien-ir-verify not found; IR verification NOT run";
            } else {
              return true;
            }
          }();
          const auto want_lean = al_and(
            (!al_is_null(lean_bin)),
            [&]() -> AlVal {
              return al_and(
                lean_tool_ok,
                [&]() -> AlVal {
                  return al_or(exp_lean_oracle, [&]() -> AlVal { return self_test; });
                }
              );
            }
          );
          const auto cfg1 = al_put(cfg0, "lean-bin", lean_bin);
          const auto cfg2 = al_put(cfg1, "lean-oracle", want_lean);
          const auto cfg = al_put(cfg2, "ir-verify", want_ir);
          const auto keep_work = ((!(al_is_null(al_get(cfg0, "keep-workspace")))) ||
            al_equal(xaf_getenv("ALIEN_FUZZ_KEEP_WORK"), "1"));
          const auto td_res = xaf_mktemp_dir();
          if (al_is_null(al_head(td_res))) {
            (void)(al_print(al_cat("alien-fuzz: ", al_tail(td_res))));
            return int64_t{1};
          } else {
            const auto td = al_tail(td_res);
            const auto tr = al_try([=]() -> std::vector<AlVal> {
              const auto [run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
                if (jobs <= int64_t{1}) {
                  return xaf_run_serial(cfg, td, al_truthy(self_test), count, jit_n);
                } else {
                  return xaf_run_parallel(cfg, td, al_truthy(self_test), count, jit_n, jobs);
                }
              }();
              return std::vector<AlVal>{run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk};
            });
            if (!(al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok")))) {
              return xaf_cleanup_and_exit_opt(
                td,
                t0,
                nullptr,
                al_cat("fuzz runtime error: ", al_str(al_vec_get_or(tr, int64_t{1}, nullptr)), " (seed=", al_str(al_get(cfg, "seed")), ")"),
                al_truthy(keep_work)
              );
            } else {
              return xaf_finish_run(
                td,
                t0,
                cfg,
                al_truthy(self_test),
                count,
                jit_n,
                al_truthy(exp_lean_oracle),
                al_truthy(lean_skip),
                lean_skip_why,
                al_truthy(ir_skip),
                skip_banner,
                al_truthy(keep_work),
                al_at_c<1>(tr)
              );
            }
          }
        }
      }
    }
  }
}

