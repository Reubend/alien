// [Alien pure view (cpp) | 258 fns, 0 structs | 42 effectful]
// effects: sys-exec=10, spawn=1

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
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\0'); }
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
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }

using XalStrList = std::vector<std::string>;

using XalIntList = std::vector<int64_t>;

using XalVecList = std::vector<std::vector<AlVal>>;

using XalIntMap = std::unordered_map<std::string, int64_t>;

using XalStrSet = std::unordered_map<std::string, bool>;

using XalVecMap = std::unordered_map<std::string, std::vector<AlVal>>;

using XalIdxIntMap = std::unordered_map<int64_t, int64_t>;

using XalIdxSet = std::unordered_map<int64_t, bool>;

using XalIdxStrMap = std::unordered_map<int64_t, std::string>;

using XalIdxVecMap = std::unordered_map<int64_t, std::vector<AlVal>>;

using XalUniqStrSet = std::unordered_map<std::string, bool>;

using XalUniqIntMap = std::unordered_map<std::string, int64_t>;

using XalUniqVecMap = std::unordered_map<std::string, std::vector<AlVal>>;

using XalUniqAnyMap = std::unordered_map<std::string, AlVal>;

using XalOwnerMaskMap = std::unordered_map<std::string, std::pair<int64_t, int64_t>>;

using XalUniqOwnerMaskMap = std::unordered_map<std::string, std::pair<int64_t, int64_t>>;

using XalStrPair = std::pair<std::string, std::string>;

using XalStrIntPair = std::pair<std::string, int64_t>;

using XalIntStrPair = std::pair<int64_t, std::string>;

using XalIntPair = std::pair<int64_t, int64_t>;

using XalIdxObjPair = std::pair<int64_t, std::vector<AlVal>>;

using XalStrAnyPair = std::pair<std::string, AlVal>;

using XalStrV256 = std::vector<std::vector<std::string>>;

[[nodiscard]] std::string xal_hash16(std::string s);
[[nodiscard]] int64_t xal_symdef_strtab_len(XalStrList syms, int64_t acc);
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_macho_reg_mods(XalStrList mnames, int64_t idx, std::unordered_map<std::string, int64_t> mod_owner);
[[nodiscard]] std::vector<AlVal> xal_macho_push_visit(std::vector<int64_t> idxs, std::vector<AlVal> stack);

/// Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids.
// macro
[[nodiscard]] AlVal xal_err_of(auto form) {
  return al_quasiquote(sexp(al_sym("bind"), sexp(al_sym("_v#"), al_sym("e#")), al_unquote(form), al_sym("e#")));
}

/// Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
/// as a producer reports an error in its second value; body runs only after every producer succeeded.
// macro
[[nodiscard]] AlVal xal_st_let_ok(auto producer, auto err_msg, auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
  } else {
    return al_quasiquote(sexp(
      al_sym("bind"),
      sexp(al_unquote(al_head(al_head(bnds))), al_sym("e#")),
      sexp(al_unquote(producer), al_unquote(al_head(al_tail(al_head(bnds))))),
      sexp(
        al_sym("if"),
        al_sym("e#"),
        al_unquote(err_msg),
        sexp(
          al_sym("xal-st-let-ok"),
          al_unquote(producer),
          al_unquote(err_msg),
          al_unquote(al_tail(bnds)),
          al_unquote_splice(body)
        )
      )
    ));
  }
}

/// Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
/// evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
// macro
[[nodiscard]] AlVal xal_with_toks(auto s, auto p0, auto end, auto bnds, auto fail, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    return al_quasiquote(sexp(
      al_sym("if"),
      sexp(
        al_sym("fx<"),
        sexp(al_sym("xal-skip-ws-l"), al_unquote(s), al_unquote(p0), al_unquote(end)),
        al_unquote(end)
      ),
      al_unquote(fail),
      sexp(al_sym("progn"), al_unquote_splice(body))
    ));
  } else {
    return al_quasiquote(sexp(
      al_sym("bind"),
      sexp(al_unquote(al_head(al_head(bnds))), al_unquote(al_head(al_tail(al_head(bnds))))),
      sexp(al_sym("xal-next-tok"), al_unquote(s), al_unquote(p0), al_unquote(end)),
      sexp(
        al_sym("if"),
        sexp(al_sym("fx<"), al_unquote(al_head(al_head(bnds))), int64_t{0}),
        al_unquote(fail),
        sexp(
          al_sym("xal-with-toks"),
          al_unquote(s),
          al_unquote(al_head(al_tail(al_head(bnds)))),
          al_unquote(end),
          al_unquote(al_tail(bnds)),
          al_unquote(fail),
          al_unquote_splice(body)
        )
      )
    ));
  }
}

/// Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order.
// macro
[[nodiscard]] AlVal xal_binds(auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
  } else {
    return al_quasiquote(sexp(
      al_sym("bind"),
      al_unquote(al_head(al_head(bnds))),
      al_unquote(al_head(al_tail(al_head(bnds)))),
      sexp(al_sym("xal-binds"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
    ));
  }
}

/// Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
/// `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
/// last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
/// `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
// macro
[[nodiscard]] AlVal xal_let_chain(auto on_err, auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
  } else {
    const auto b = al_head(bnds);
    const auto rest = al_tail(bnds);
    if (al_eq(al_head(b), al_sym("bind-ok"))) {
      const auto ev = al_head(al_reverse(al_nth(int64_t{1}, b)));
      return al_quasiquote(sexp(
        al_sym("bind"),
        al_unquote(al_nth(int64_t{1}, b)),
        al_unquote(al_nth(int64_t{2}, b)),
        sexp(
          al_sym("if"),
          al_unquote(ev),
          sexp(al_unquote_splice(on_err), al_unquote(ev)),
          sexp(
            al_sym("xal-let-chain"),
            al_unquote(on_err),
            al_unquote(rest),
            al_unquote_splice(body)
          )
        )
      ));
    } else if (al_eq(al_head(b), al_sym("bind"))) {
      return al_quasiquote(sexp(
        al_sym("bind"),
        al_unquote(al_nth(int64_t{1}, b)),
        al_unquote(al_nth(int64_t{2}, b)),
        sexp(
          al_sym("xal-let-chain"),
          al_unquote(on_err),
          al_unquote(rest),
          al_unquote_splice(body)
        )
      ));
    } else if (al_eq(al_head(b), al_sym("fail-if"))) {
      return al_quasiquote(sexp(
        al_sym("let"),
        sexp(sexp(al_sym("e#"), al_unquote(al_nth(int64_t{1}, b)))),
        sexp(
          al_sym("if"),
          al_sym("e#"),
          sexp(al_unquote_splice(on_err), al_sym("e#")),
          sexp(
            al_sym("xal-let-chain"),
            al_unquote(on_err),
            al_unquote(rest),
            al_unquote_splice(body)
          )
        )
      ));
    } else if (al_eq(al_head(b), al_sym("fail-when"))) {
      return al_quasiquote(sexp(
        al_sym("if"),
        al_unquote(al_nth(int64_t{1}, b)),
        sexp(al_unquote_splice(on_err), al_unquote(al_nth(int64_t{2}, b))),
        sexp(
          al_sym("xal-let-chain"),
          al_unquote(on_err),
          al_unquote(rest),
          al_unquote_splice(body)
        )
      ));
    } else {
      return al_quasiquote(sexp(
        al_sym("let"),
        sexp(al_unquote(b)),
        sexp(
          al_sym("xal-let-chain"),
          al_unquote(on_err),
          al_unquote(rest),
          al_unquote_splice(body)
        )
      ));
    }
  }
}

/// Return the smaller of two fixnum integers.
[[nodiscard]] int64_t xal_min2(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Tail-recursive accumulator helper counting elements in a list.
template <typename A = AlVal>
[[nodiscard]] int64_t xal_list_len_acc(std::vector<A> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xal_list_len_acc(al_tail(xs), al_fx_add(acc, int64_t{1}));
  }
}

/// Compute list length in O(1) stack space.
template <typename A = AlVal>
[[nodiscard]] int64_t xal_list_len(std::vector<A> xs) {
  return xal_list_len_acc(xs, int64_t{0});
}

/// Reverse-append a list onto an accumulator in O(n) tail-recursive steps.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_rev_append(std::vector<A> xs, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xal_rev_append(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Compute the byte padding needed to round offset n up to a multiple of align.
[[nodiscard]] int64_t xal_align_pad(int64_t n, int64_t align) {
  const auto rem = al_mod(n, align);
  if (rem == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_sub(align, rem);
  }
}

/// Round a byte offset or size up to the next 4 KiB ELF page boundary.
[[nodiscard]] int64_t xal_page_align_4096(int64_t n) {
  return (al_fx_add(n, int64_t{4095}) & int64_t{-4096});
}

/// Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1.
[[nodiscard]] std::string xal_slice_opt(std::string s, int64_t p0, int64_t p1) {
  if (p0 >= p1) {
    return "";
  } else {
    return al_sub(s, p0, p1);
  }
}

/// Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation.
[[nodiscard]] std::string xal_repeat_chunk(std::string chunk, int64_t cnt, XalStrList acc) {
  if (cnt <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    const auto nacc = al_if(((cnt & int64_t{1}) == int64_t{1}), [&]() { return al_cons(chunk, acc); }, [&]() { return acc; });
    const auto nh = al_shr(cnt, int64_t{1});
    if (nh <= int64_t{0}) {
      return al_bytes_concat(nacc);
    } else {
      return xal_repeat_chunk(al_cat(chunk, chunk), nh, nacc);
    }
  }
}

/// Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes.
[[nodiscard]] std::string xal_zeros(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    const auto q = al_shr(n, int64_t{3});
    const auto r = (n & int64_t{7});
    const auto qstr = al_if((q > int64_t{0}), [&]() { return xal_repeat_chunk(al_bytes_u64(int64_t{0}), q, {}); }, [&]() { return ""; });
    const auto rstr = al_if((r > int64_t{0}), [&]() { return xal_repeat_chunk(al_bytes_byte(int64_t{0}), r, {}); }, [&]() { return ""; });
    if (q == int64_t{0}) {
      return rstr;
    } else if (r == int64_t{0}) {
      return qstr;
    } else {
      return al_cat(qstr, rstr);
    }
  }
}

/// Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding.
[[nodiscard]] std::string xal_nops(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    return xal_repeat_chunk(al_bytes_byte(int64_t{144}), n, {});
  }
}

/// Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding.
[[nodiscard]] std::string xal_a64_nops(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else if (!((n & int64_t{3}) == int64_t{0})) {
    throw std::runtime_error(al_str("AArch64 NOP padding must be a multiple of 4"));
  } else {
    return xal_repeat_chunk(al_bytes_u32(int64_t{3573751839LL}), al_shr(n, int64_t{2}), {});
  }
}

/// Tail-recursively convert a list of byte values into a binary string.
[[nodiscard]] std::string xal_bytes_of_loop(XalIntList bs, XalStrList acc) {
  if (al_list_empty(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_bytes_of_loop(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Pack a list of unsigned byte integers into a binary string.
[[nodiscard]] std::string xal_bytes_of(XalIntList bs) {
  return xal_bytes_of_loop(bs, {});
}

/// Sign-extend a 32-bit unsigned integer into a signed fixnum.
[[nodiscard]] int64_t xal_u32_to_i32(int64_t u) {
  if (u >= int64_t{2147483648LL}) {
    return al_fx_sub(u, int64_t{4294967296LL});
  } else {
    return u;
  }
}

/// Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap.
[[nodiscard]] AlVal xal_check_range(std::string buf, int64_t pos, int64_t rlen, std::string what) {
  const auto n = al_len(buf);
  if ((pos < int64_t{0}) ||
    (pos > n) ||
    (rlen < int64_t{0}) ||
    (rlen > int64_t{268435456}) ||
    (rlen > al_fx_sub(n, pos))) {
    throw std::runtime_error(al_str(al_cat("Truncated or malformed binary ", what)));
  } else {
    return nullptr;
  }
}

/// Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap.
[[nodiscard]] int64_t xal_check_sec_len(int64_t v, std::string what) {
  if ((v < int64_t{0}) || (v > int64_t{268435456})) {
    throw std::runtime_error(al_str(al_cat("Invalid or oversized section length: ", what)));
  } else {
    return v;
  }
}

/// Bounds-check and read a little-endian u32 from a binary buffer at pos.
[[nodiscard]] int64_t xal_read_u32_at(std::string buf, int64_t pos) {
  (void)(xal_check_range(buf, pos, int64_t{4}, "u32"));
  return al_bytes_u32_at(buf, pos);
}

/// Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60).
[[nodiscard]] AlVal xal_read_u64_at(std::string buf, int64_t pos) {
  (void)(xal_check_range(buf, pos, int64_t{8}, "u64"));
  return bytes_u64_at(buf, pos);
}

/// Bounds-check and extract a binary slice of length rlen starting at pos.
[[nodiscard]] std::string xal_read_slice_at(std::string buf, int64_t pos, int64_t rlen, std::string what) {
  (void)(xal_check_range(buf, pos, rlen, what));
  return xal_slice_opt(buf, pos, al_fx_add(pos, rlen));
}

/// Decode a length-prefixed string and its next offset, checking both fields against one buffer length.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_str_at(std::string buf, int64_t pos) {
  const auto n = al_len(buf);
  if ((pos < int64_t{0}) || (pos > al_fx_sub(n, int64_t{4}))) {
    throw std::runtime_error(al_str("Truncated or malformed binary u32"));
  } else {
    const auto slen = al_bytes_u32_at(buf, pos);
    const auto s0 = al_fx_add(pos, int64_t{4});
    if ((slen > int64_t{268435456}) || (slen > al_fx_sub(n, s0))) {
      throw std::runtime_error(al_str("Truncated or malformed binary string"));
    } else {
      const auto s1 = al_fx_add(s0, slen);
      return std::make_tuple(al_if((slen == int64_t{0}), [&]() { return ""; }, [&]() { return al_sub(buf, s0, s1); }), s1);
    }
  }
}

/// 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
/// Split up to remaining elements off the front of a list for 256-way vector chunking.
template <typename A = AlVal>
[[nodiscard]] std::tuple<AlVal, AlVal> xal_split_prefix(std::vector<A> xs, int64_t remaining, std::vector<A> acc) {
  if (al_list_empty(xs) || (remaining <= int64_t{0})) {
    return std::make_tuple(al_reverse(acc), xs);
  } else {
    return xal_split_prefix(
      al_tail(xs),
      al_fx_sub(remaining, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

/// Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector.
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> xal_v256_chunks(std::vector<A> xs, std::vector<std::vector<A>> acc) {
  if (al_list_empty(xs)) {
    return al_vec_from_list(al_reverse(acc));
  } else {
    const auto [blk, rem] = xal_split_prefix(xs, int64_t{256}, {});
    return xal_v256_chunks(rem, al_cons(al_vec_from_list(blk), acc));
  }
}

/// Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup.
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> xal_list_to_v256(std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return std::vector<std::vector<A>>{};
  } else {
    return xal_v256_chunks(xs, {});
  }
}

/// Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index.
template <typename A = AlVal>
[[nodiscard]] A xal_v256_ref(std::vector<std::vector<A>> v, int64_t idx) {
  const auto hi = al_shr(idx, int64_t{8});
  const auto lo = (idx & int64_t{255});
  if ((idx < int64_t{0}) || (hi >= al_len(v))) {
    throw std::runtime_error(al_str("Relocation symbol index out of bounds"));
  } else {
    const auto blk = al_at(v, hi);
    if (lo >= al_len(blk)) {
      throw std::runtime_error(al_str("Relocation symbol index out of bounds"));
    } else {
      return al_at(blk, lo);
    }
  }
}

/// String comparison & 100% tail-recursive natural bottom-up merge sort
/// Compare bytes from the first nonmatching word or the remaining short suffix.
[[nodiscard]] int64_t xal_str_cmp_byte_loop(std::string a, std::string b, int64_t i, int64_t lim) {
  if (i >= lim) {
    return int64_t{0};
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca == cb) {
      return xal_str_cmp_byte_loop(a, b, al_fx_add(i, int64_t{1}), lim);
    } else if (ca < cb) {
      return int64_t{-1};
    } else {
      return int64_t{1};
    }
  }
}

/// Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch.
[[nodiscard]] int64_t xal_str_cmp_loop(std::string a, std::string b, int64_t i, int64_t lim) {
  if ((al_fx_add(i, int64_t{4}) <= lim) && (al_bytes_u32_at(a, i) == al_bytes_u32_at(b, i))) {
    return xal_str_cmp_loop(a, b, al_fx_add(i, int64_t{4}), lim);
  } else {
    return xal_str_cmp_byte_loop(a, b, i, lim);
  }
}

/// Return true if string a is lexicographically less than string b.
[[nodiscard]] bool xal_str_lt_(std::string a, std::string b) {
  const auto la = al_len(a);
  const auto lb = al_len(b);
  const auto lim = al_if((la < lb), [&]() { return la; }, [&]() { return lb; });
  const auto c = xal_str_cmp_loop(a, b, int64_t{0}, lim);
  if (c == int64_t{0}) {
    return (la < lb);
  } else {
    return (c < int64_t{0});
  }
}

/// Merge two sorted lists of (string . value) pairs in ascending car order.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<std::string, V>> xal_merge_str_car(std::vector<std::pair<std::string, V>> a, std::vector<std::pair<std::string, V>> b, std::vector<std::pair<std::string, V>> acc) {
  if (al_list_empty(a)) {
    return xal_rev_append(acc, b);
  } else if (al_list_empty(b)) {
    return xal_rev_append(acc, a);
  } else if (xal_str_lt_(al_head(al_head(b)), al_head(al_head(a)))) {
    return xal_merge_str_car(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xal_merge_str_car(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Pairwise-merge adjacent sorted runs of (string . value) pairs.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::vector<std::pair<std::string, V>>> xal_merge_str_pass(std::vector<std::vector<std::pair<std::string, V>>> runs, std::vector<std::vector<std::pair<std::string, V>>> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xal_merge_str_pass(
      al_tail(al_tail(runs)),
      al_cons(xal_merge_str_car(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::vector<std::pair<std::string, V>>> xal_runs_str_car(std::vector<std::pair<std::string, V>> xs, std::vector<std::pair<std::string, V>> cur_rev, std::vector<std::vector<std::pair<std::string, V>>> runs) {
  if (al_list_empty(xs)) {
    return al_reverse(al_if(al_list_empty(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else {
    const auto x = al_head(xs);
    if (al_list_empty(cur_rev) || (!(xal_str_lt_(al_head(x), al_head(al_head(cur_rev)))))) {
      return xal_runs_str_car(al_tail(xs), al_cons(x, cur_rev), runs);
    } else {
      return xal_runs_str_car(al_tail(xs), al_list(x), al_cons(al_reverse(cur_rev), runs));
    }
  }
}

/// Repeatedly merge sorted (string . value) runs until a single sorted list remains.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<std::string, V>> xal_msort_str_runs(std::vector<std::vector<std::pair<std::string, V>>> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xal_msort_str_runs(xal_merge_str_pass(runs, {}));
  }
}

/// Tail-recursively sort an association list by ascending string key for deterministic output.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<std::string, V>> xal_sort_by_car_str(std::vector<std::pair<std::string, V>> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    return xal_msort_str_runs(xal_runs_str_car(xs, {}, {}));
  }
}

/// Merge two sorted lists of strings in ascending lexicographical order.
[[nodiscard]] XalStrList xal_merge_str_list(XalStrList a, XalStrList b, XalStrList acc) {
  if (al_list_empty(a)) {
    return xal_rev_append(acc, b);
  } else if (al_list_empty(b)) {
    return xal_rev_append(acc, a);
  } else if (xal_str_lt_(al_head(b), al_head(a))) {
    return xal_merge_str_list(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xal_merge_str_list(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Pairwise-merge adjacent sorted runs of strings.
[[nodiscard]] std::vector<XalStrList> xal_merge_str_list_pass(std::vector<XalStrList> runs, std::vector<XalStrList> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xal_merge_str_list_pass(
      al_tail(al_tail(runs)),
      al_cons(xal_merge_str_list(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Extract ascending natural runs from a string list for bottom-up merge sort.
[[nodiscard]] std::vector<XalStrList> xal_runs_str_list(XalStrList xs, XalStrList cur_rev, std::vector<XalStrList> runs) {
  if (al_list_empty(xs)) {
    return al_reverse(al_if(al_list_empty(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else {
    const auto x = al_head(xs);
    if (al_list_empty(cur_rev) || (!(xal_str_lt_(x, al_head(cur_rev))))) {
      return xal_runs_str_list(al_tail(xs), al_cons(x, cur_rev), runs);
    } else {
      return xal_runs_str_list(al_tail(xs), XalStrList{x}, al_cons(al_reverse(cur_rev), runs));
    }
  }
}

/// Repeatedly merge sorted string runs until one sorted list remains.
[[nodiscard]] XalStrList xal_msort_str_list_runs(std::vector<XalStrList> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xal_msort_str_list_runs(xal_merge_str_list_pass(runs, {}));
  }
}

/// Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing.
[[nodiscard]] XalStrList xal_sort_str_list(XalStrList xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    return xal_msort_str_list_runs(xal_runs_str_list(xs, {}, {}));
  }
}

/// Merge two sorted lists of (fixnum . value) pairs in ascending car order.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<int64_t, V>> xal_merge_fx_car(std::vector<std::pair<int64_t, V>> a, std::vector<std::pair<int64_t, V>> b, std::vector<std::pair<int64_t, V>> acc) {
  if (al_list_empty(a)) {
    return xal_rev_append(acc, b);
  } else if (al_list_empty(b)) {
    return xal_rev_append(acc, a);
  } else if (al_head(al_head(b)) < al_head(al_head(a))) {
    return xal_merge_fx_car(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xal_merge_fx_car(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Pairwise-merge adjacent sorted runs of (fixnum . value) pairs.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::vector<std::pair<int64_t, V>>> xal_merge_fx_pass(std::vector<std::vector<std::pair<int64_t, V>>> runs, std::vector<std::vector<std::pair<int64_t, V>>> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xal_merge_fx_pass(
      al_tail(al_tail(runs)),
      al_cons(xal_merge_fx_car(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Extract ascending natural runs from a list of (fixnum . value) pairs.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::vector<std::pair<int64_t, V>>> xal_runs_fx_car(std::vector<std::pair<int64_t, V>> xs, std::vector<std::pair<int64_t, V>> cur_rev, std::vector<std::vector<std::pair<int64_t, V>>> runs) {
  if (al_list_empty(xs)) {
    return al_reverse(al_if(al_list_empty(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else {
    const auto x = al_head(xs);
    if (al_list_empty(cur_rev) || (al_head(x) >= al_head(al_head(cur_rev)))) {
      return xal_runs_fx_car(al_tail(xs), al_cons(x, cur_rev), runs);
    } else {
      return xal_runs_fx_car(al_tail(xs), al_list(x), al_cons(al_reverse(cur_rev), runs));
    }
  }
}

/// Repeatedly merge sorted (fixnum . value) runs until one sorted list remains.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<int64_t, V>> xal_msort_fx_runs(std::vector<std::vector<std::pair<int64_t, V>>> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xal_msort_fx_runs(xal_merge_fx_pass(runs, {}));
  }
}

/// Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<int64_t, V>> xal_sort_by_car_fx(std::vector<std::pair<int64_t, V>> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    return xal_msort_fx_runs(xal_runs_fx_car(xs, {}, {}));
  }
}

/// Sort job vectors descending by slot `slot` (for LPT scheduling)
/// Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
[[nodiscard]] XalVecList xal_merge_vdesc(XalVecList a, XalVecList b, int64_t slot, XalVecList acc) {
  if (al_list_empty(a)) {
    return xal_rev_append(acc, b);
  } else if (al_list_empty(b)) {
    return xal_rev_append(acc, a);
  } else if (al_at(al_head(b), slot) > al_at(al_head(a), slot)) {
    return xal_merge_vdesc(a, al_tail(b), slot, al_cons(al_head(b), acc));
  } else {
    return xal_merge_vdesc(al_tail(a), b, slot, al_cons(al_head(a), acc));
  }
}

/// Pairwise-merge adjacent descending-sorted vector runs by slot.
[[nodiscard]] std::vector<XalVecList> xal_merge_vdesc_pass(std::vector<XalVecList> runs, int64_t slot, std::vector<XalVecList> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xal_merge_vdesc_pass(
      al_tail(al_tail(runs)),
      slot,
      al_cons(xal_merge_vdesc(al_head(runs), al_head(al_tail(runs)), slot, {}), acc)
    );
  }
}

/// Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling.
[[nodiscard]] std::vector<XalVecList> xal_runs_vdesc(XalVecList xs, int64_t slot, XalVecList cur_rev, std::vector<XalVecList> runs) {
  if (al_list_empty(xs)) {
    return al_reverse(al_if(al_list_empty(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else {
    const auto x = al_head(xs);
    if (al_list_empty(cur_rev) || (al_at(x, slot) <= al_at(al_head(cur_rev), slot))) {
      return xal_runs_vdesc(al_tail(xs), slot, al_cons(x, cur_rev), runs);
    } else {
      return xal_runs_vdesc(al_tail(xs), slot, XalVecList{x}, al_cons(al_reverse(cur_rev), runs));
    }
  }
}

/// Repeatedly merge descending vector runs until a single sorted list remains.
[[nodiscard]] XalVecList xal_msort_vdesc_runs(std::vector<XalVecList> runs, int64_t slot) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xal_msort_vdesc_runs(xal_merge_vdesc_pass(runs, slot, {}), slot);
  }
}

/// Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing.
[[nodiscard]] XalVecList xal_sort_vdesc(XalVecList xs, int64_t slot) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    return xal_msort_vdesc_runs(xal_runs_vdesc(xs, slot, {}, {}), slot);
  }
}

/// Path Helpers
/// Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
[[nodiscard]] int64_t xal_rfind_byte(std::string s, int64_t b, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == b) {
    return i;
  } else {
    return xal_rfind_byte(s, b, al_fx_sub(i, int64_t{1}));
  }
}

/// Return the parent directory portion of a POSIX path.
[[nodiscard]] std::string xal_path_dirname(std::string p) {
  const auto n = al_len(p);
  const auto idx = xal_rfind_byte(p, int64_t{47}, al_fx_sub(n, int64_t{1}));
  if (idx < int64_t{0}) {
    return ".";
  } else if (idx == int64_t{0}) {
    return "/";
  } else {
    return al_sub(p, int64_t{0}, idx);
  }
}

/// Return the final filename component of a POSIX path.
[[nodiscard]] std::string xal_path_basename(std::string p) {
  const auto n = al_len(p);
  const auto idx = xal_rfind_byte(p, int64_t{47}, al_fx_sub(n, int64_t{1}));
  if (idx < int64_t{0}) {
    return p;
  } else {
    return al_sub(p, al_fx_add(idx, int64_t{1}), n);
  }
}

/// Join two path components with a single slash, omitting empty or '.' prefixes.
[[nodiscard]] std::string xal_path_join(std::string a, std::string b) {
  const auto la = al_len(a);
  if ((la == int64_t{0}) || al_equal(a, ".")) {
    return b;
  } else if (al_at(a, al_fx_sub(la, int64_t{1})) == int64_t{47}) {
    return al_cat(a, b);
  } else {
    return al_cat(a, "/", b);
  }
}

/// Strip the trailing '.ext' suffix from a filename when a dot appears after index 0.
[[nodiscard]] std::string xal_strip_ext(std::string name) {
  const auto n = al_len(name);
  const auto idx = xal_rfind_byte(name, int64_t{46}, al_fx_sub(n, int64_t{1}));
  if (idx > int64_t{0}) {
    return al_sub(name, int64_t{0}, idx);
  } else {
    return name;
  }
}

/// Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.').
[[nodiscard]] bool xal_is_stem_ok(int64_t c) {
  return (((c >= int64_t{48}) && (c <= int64_t{57})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}) ||
    (c == int64_t{45}) ||
    (c == int64_t{46}));
}

/// Collapse runs of unsafe path characters into single underscores to form a safe cache stem.
[[nodiscard]] std::string xal_safe_stem_loop(std::string s, int64_t i, int64_t n, bool in_bad, XalStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto c = al_at(s, i);
    if (xal_is_stem_ok(c)) {
      return xal_safe_stem_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        false,
        al_cons(al_bytes_byte(c), acc)
      );
    } else if (in_bad) {
      return xal_safe_stem_loop(s, al_fx_add(i, int64_t{1}), n, true, acc);
    } else {
      return xal_safe_stem_loop(s, al_fx_add(i, int64_t{1}), n, true, al_cons("_", acc));
    }
  }
}

/// Sanitize a source filename stem for cache artifact naming, using fallback if empty.
[[nodiscard]] std::string xal_safe_stem(std::string raw, std::string fallback) {
  const auto res = xal_safe_stem_loop(raw, int64_t{0}, al_len(raw), false, {});
  if (al_len(res) == int64_t{0}) {
    return fallback;
  } else {
    return res;
  }
}

/// Create each missing directory prefix along dir using sys-mkdir.
// effects: !fs-rw
[[nodiscard]] bool xal_mkdir_p_loop(std::string dir, int64_t pos, int64_t n) {
  if (pos >= n) {
    return al_truthy(al_sys_mkdir(dir));
  } else {
    const auto sl = al_string_find(dir, "/", pos);
    if (sl < int64_t{0}) {
      return al_truthy(al_sys_mkdir(dir));
    } else {
      if (sl > int64_t{0}) {
        (void)(al_sys_mkdir(al_sub(dir, int64_t{0}, sl)));
      }
      return xal_mkdir_p_loop(dir, al_fx_add(sl, int64_t{1}), n);
    }
  }
}

/// Ensure a directory and all its parents exist on disk.
// effects: !fs
[[nodiscard]] bool xal_mkdir_p(std::string dir) {
  if (al_equal(dir, "") || al_equal(dir, ".") || al_equal(dir, "/")) {
    return true;
  } else {
    const auto st = al_sys_stat(dir);
    if (al_truthy(st) && al_truthy(al_nth(int64_t{3}, st))) {
      return true;
    } else {
      return xal_mkdir_p_loop(dir, int64_t{1}, al_len(dir));
    }
  }
}

/// Write bytes to a timestamped temp file beside path and atomically rename into place.
// effects: (!io !fs)
[[nodiscard]] bool xal_atomic_write_ts(std::string data, std::string path, int64_t mode, std::string tag, std::string ts) {
  const auto dir = xal_path_dirname(path);
  const auto base = xal_path_basename(path);
  const auto tmp = xal_path_join(dir, al_cat(".tmp_", tag, "_", ts, "_", base));
  (void)(xal_mkdir_p(dir));
  (void)(bytes_write_file(data, tmp, mode));
  if (al_truthy(sys_rename(tmp, path))) {
    return true;
  } else {
    (void)(al_sys_unlink(tmp));
    return false;
  }
}

/// Atomically write a file using the current nanosecond clock to disambiguate temp names.
// effects: (!io !fs)
[[nodiscard]] bool xal_atomic_write(std::string data, std::string path, int64_t mode, std::string tag) {
  return xal_atomic_write_ts(data, path, mode, tag, al_str(al_sys_time_ns()));
}

/// Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes.
[[nodiscard]] std::string xal_mac_msg(std::string path, std::string data) {
  const auto base = xal_path_basename(path);
  return al_bytes_concat(al_list("alien-xao-cache-v1\n", al_str(al_len(base)), ":", base, "\n", data));
}

/// Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact.
[[nodiscard]] std::string xal_mac_path(std::string path) {
  return al_cat(path, ".mac");
}

/// sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
/// (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_lstat_or_err(std::string p) {
  const auto r = al_try([=]() -> AlVal {
    return sys_lstat(p);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return al_sym("err");
  }
}

/// sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_stat_quiet(std::string p) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(p);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// sys-lstat under xa-try that reports an inaccessible path like a missing one (nil).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_lstat_quiet(std::string p) {
  const auto r = xal_lstat_or_err(p);
  if (al_eq(r, al_sym("err"))) {
    return nullptr;
  } else {
    return r;
  }
}

/// sys-readlink under xa-try, returning nil when the link cannot be read.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_readlink_quiet(std::string p) {
  const auto r = al_try([=]() -> AlVal {
    return sys_readlink(p);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices.
[[nodiscard]] bool xal_reg_stat_p(auto st) {
  return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_regular(std::string path) {
  const auto st = xal_stat_quiet(path);
  if (!xal_reg_stat_p(st)) {
    return nullptr;
  } else {
    return xal_read_input(path);
  }
}

/// Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil.
// local
[[nodiscard]] AlVal xal_mac_verified(std::string key, std::string path, auto data, auto mac) {
  if (al_truthy(data) &&
    al_truthy(mac) &&
    (al_len(mac) == int64_t{32}) &&
    al_equal(mac, al_hmac_sha256(key, xal_mac_msg(path, al_narrow<std::string>(data))))) {
    return data;
  } else {
    return nullptr;
  }
}

/// Returns the file bytes only if a valid tag for exactly these bytes exists; else nil.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_authentic(std::string key, std::string path) {
  return xal_mac_verified(
    key,
    path,
    xal_read_regular(path),
    xal_read_regular(xal_mac_path(path))
  );
}

/// Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch.
// effects: !fs-ro
[[nodiscard]] AlVal xal_read_authentic_notry(std::string key, std::string path) {
  return xal_mac_verified(
    key,
    path,
    xal_read_input_notry(path),
    xal_read_input_notry(xal_mac_path(path))
  );
}

/// Return true if a cached file exists and passes HMAC-SHA256 authentication under key.
// effects: (!fs-ro !try)
[[nodiscard]] bool xal_authentic_p(std::string key, std::string path) {
  return (!(al_is_null(xal_read_authentic(key, path))));
}

/// Keep the authenticated object bytes for decoding after the entire plan has passed validation.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_plan_objects(std::string key, XalStrList paths, XalStrList acc) {
  if (al_list_empty(paths)) {
    return std::make_tuple(al_reverse(acc), true);
  } else {
    const auto raw = xal_read_authentic(key, al_head(paths));
    if (al_is_null(raw)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xal_read_plan_objects(key, al_tail(paths), al_cons(raw, acc));
    }
  }
}

/// Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly).
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_plan_obj_worker(auto parent, auto key) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    const auto r = al_try([=]() -> AlVal {
      return xal_read_authentic_notry(al_narrow<std::string>(key), al_tail(job));
    });
    const auto raw = al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    (void)(al_send(parent, std::vector<AlVal>{al_sym("ok"), al_self(), al_head(job), raw}));
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_plan_obj_worker(parent, key);
  } else {
    return nullptr;
  }
}

/// Spawn n actor workers for parallel plan-object HMAC authentication.
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_spawn_plan_workers(auto parent, auto key, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_spawn_plan_workers(
      parent,
      key,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_spawn(xal_plan_obj_worker, al_list(parent, key)), acc)
    );
  }
}

/// Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers.
// effects: !actors
[[nodiscard]] AlVal xal_plan_pool_loop(auto rem_jobs, auto pending, auto res_map) {
  if (pending <= int64_t{0}) {
    return res_map;
  } else {
    const auto msg = [&]() -> AlVal {
      const auto xar_msg = al_recv(); // recv-match
      if (al_is_vec(xar_msg) && (al_len(xar_msg) == int64_t{4}) && al_eq(al_at_c<0>(xar_msg), al_sym("ok")) && true && true && true) {
        const auto wpid = al_at_c<1>(xar_msg);
        const auto idx = al_at_c<2>(xar_msg);
        const auto raw = al_at_c<3>(xar_msg);
        return std::vector<AlVal>{wpid, idx, raw};
      }
      return nullptr;
    }();
    const auto wpid = al_at_c<0>(msg);
    const auto idx = al_at_c<1>(msg);
    const auto raw = al_at_c<2>(msg);
    const auto nmap = al_put(res_map, idx, raw);
    if (al_is_null(rem_jobs)) {
      (void)(al_send(wpid, nullptr));
      return xal_plan_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), nmap);
    } else {
      (void)(al_send(wpid, al_head(rem_jobs)));
      return xal_plan_pool_loop(al_tail(rem_jobs), pending, nmap);
    }
  }
}

/// Build indexed `(idx . path)` jobs for parallel plan-object authentication.
[[nodiscard]] AlVal xal_mk_idx_path_jobs(auto paths, auto idx, auto acc) {
  if (al_is_null(paths)) {
    return al_reverse(acc);
  } else {
    return xal_mk_idx_path_jobs(
      al_tail(paths),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(idx, al_head(paths)), acc)
    );
  }
}

/// Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_collect_plan_raws(auto res_map, auto i, auto n, auto acc) {
  if (i >= n) {
    return std::make_tuple(al_reverse(acc), true);
  } else {
    const auto raw = al_get(res_map, i);
    if (al_is_null(raw)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xal_collect_plan_raws(res_map, al_fx_add(i, int64_t{1}), n, al_cons(raw, acc));
    }
  }
}

/// Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results.
// local
// effects: (!fs-ro !actors !try)
[[nodiscard]] AlVal xal_read_plan_objects_par(std::string key, XalStrList paths, int64_t workers, bool parallel_work) {
  const auto n = xal_list_len(paths);
  if ((!parallel_work) || (workers <= int64_t{1}) || (n < int64_t{16})) {
    return xal_read_plan_objects(key, paths, {});
  } else {
    const auto jobs = xal_mk_idx_path_jobs(paths, int64_t{0}, nullptr);
    const auto nw = xal_min2(workers, n);
    const auto pids = xal_spawn_plan_workers(al_self(), key, nw, nullptr);
    const auto [rem, pend] = xal_dispatch_init(pids, jobs, int64_t{0});
    const auto res_map = xal_plan_pool_loop(rem, pend, AlMap{});
    return xal_collect_plan_raws(res_map, int64_t{0}, n, nullptr);
  }
}

/// Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag.
// effects: (!io !fs)
[[nodiscard]] bool xal_atomic_write_auth_ts(std::string key, std::string data, std::string path, int64_t mode, std::string tag, std::string ts) {
  if (xal_atomic_write_ts(data, path, mode, tag, ts)) {
    return xal_atomic_write_ts(
      al_hmac_sha256(key, xal_mac_msg(path, data)),
      xal_mac_path(path),
      int64_t{384},
      al_cat(tag, "m"),
      ts
    );
  } else {
    return false;
  }
}

/// Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp.
// effects: (!io !fs)
[[nodiscard]] bool xal_atomic_write_auth(std::string key, std::string data, std::string path, int64_t mode, std::string tag) {
  return xal_atomic_write_auth_ts(key, data, path, mode, tag, al_str(al_sys_time_ns()));
}

/// Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback.
[[nodiscard]] std::string xal_sh_me_script() {
  return "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); ";
}

/// Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment.
// local
[[nodiscard]] std::string xal_bsd_host_script() {
  return al_cat("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; ", "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ");
}

/// Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations.
// local
[[nodiscard]] std::string xal_bsd_stat_script() {
  return al_cat("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; ", "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; ", "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; ", "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ");
}

/// Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path.
// local
[[nodiscard]] std::string xal_bsd_realpath_script() {
  return al_cat("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; ", "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; ", "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ");
}

/// Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups.
// local
[[nodiscard]] std::string xal_bsd_pgsafe_script() {
  return al_cat("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; ", "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; ", "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; ", "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; ", "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ");
}

/// Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink.
[[nodiscard]] std::string xal_chk_pfx_script() {
  return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ";
}

/// Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script).
[[nodiscard]] std::string xal_pgsafe_defs_script() {
  return al_cat("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "");
}

/// Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call.
[[nodiscard]] AlVal xal_check_ancestors_script() {
  return al_cat(xal_pgsafe_defs_script(), xal_bsd_pgsafe_script(), "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ");
}

/// Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory.
[[nodiscard]] std::string xal_cache_secret_script() {
  return al_cat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), xal_sh_me_script(), "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); ", xal_check_ancestors_script(), "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; ", "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; ", "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"");
}

/// Returns (values secret-or-nil key-path-or-nil err-or-nil)
/// Establish or load the private per-user HMAC cache key and return both the secret and its file path.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_resolve_cache_secret_with_path() {
  const auto res = al_sys_exec(al_list("/bin/sh", "-c", xal_cache_secret_script()), "");
  const auto out = al_head(al_tail(res));
  const auto nul = ((al_head(res) == int64_t{0}) ? al_bytes_find_byte(out, int64_t{0}, int64_t{0}) : int64_t{-1});
  if ((al_head(res) == int64_t{0}) &&
    (nul > int64_t{0}) &&
    (al_fx_sub(al_len(out), al_fx_add(nul, int64_t{1})) >= int64_t{32})) {
    return std::make_tuple(al_sub(out, al_fx_add(nul, int64_t{1}), al_len(out)), al_sub(out, int64_t{0}, nul), nullptr);
  } else {
    return std::make_tuple(nullptr, nullptr, al_cat("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): ", xal_tail_str(al_nth(int64_t{2}, res), int64_t{300})));
  }
}

/// Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path.
// effects: (!fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_output_staging(std::string path) {
  const auto dir = xal_path_dirname(path);
  const auto check = al_cat("set -eu; umask 077; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), "directory=$(_rp_m \"$1\"); ", xal_sh_me_script(), xal_check_ancestors_script(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\"");
  const auto res = al_sys_exec(al_list("/bin/sh", "-c", check, "_", dir), "");
  const auto out = al_head(al_tail(res));
  if ((!(al_head(res) == int64_t{0})) || (al_len(out) < int64_t{2})) {
    return std::make_tuple(nullptr, "Cannot stage XAO output under an untrusted or inaccessible directory");
  } else {
    return std::make_tuple(al_sub(out, int64_t{0}, al_fx_sub(al_len(out), int64_t{1})), nullptr);
  }
}

/// Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain).
// effects: !exec
[[nodiscard]] AlVal xal_rm_empty_stage(auto dir) {
  if (al_truthy(dir) && (al_len(dir) > int64_t{0})) {
    const auto r = al_sys_exec(al_list("/bin/rmdir", "--", dir), "");
    if (al_head(r) == int64_t{0}) {
      return nullptr;
    } else {
      return xal_rm_temp_dir(dir);
    }
  } else {
    return nullptr;
  }
}

/// Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage.
// local
// effects: (!fs !exec !try)
[[nodiscard]] bool xal_publish_from_staging(std::string data, std::string path, std::string staging) {
  const auto file = xal_path_join(staging, "elf");
  const auto destination = xal_path_join(xal_path_dirname(staging), xal_path_basename(path));
  const auto written = al_try([=]() -> AlVal {
    return bytes_write_file(data, file, int64_t{493});
  });
  const auto published = al_and(
    al_eq(al_at_c<0>(written), al_sym("ok")),
    [&]() -> AlVal {
      return sys_rename(file, destination);
    }
  );
  (void)(xal_rm_empty_stage(staging));
  return al_truthy(published);
}

/// Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place.
// effects: (!fs !exec !try)
[[nodiscard]] bool xal_publish_elf(std::string data, std::string path) {
  const auto [staging, err] = xal_output_staging(path);
  if (al_truthy(err)) {
    return false;
  } else {
    return xal_publish_from_staging(data, path, staging);
  }
}

/// Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xal_publish_elf_with_stage(auto data, auto path, auto stage_info) {
  if (al_is_null(stage_info)) {
    return xal_publish_elf(al_narrow<std::string>(data), al_narrow<std::string>(path));
  } else if (al_eq(al_at_c<0>(stage_info), al_sym("priv"))) {
    const auto odir = al_at_c<1>(stage_info);
    const auto ts = al_at_c<2>(stage_info);
    const auto base = xal_path_basename(al_narrow<std::string>(path));
    const auto dest = xal_path_join(odir, base);
    const auto tmp = xal_path_join(
      odir,
      al_cat(".tmp_elf_", ts, "_", al_sub(xal_hash16(base), int64_t{0}, int64_t{8}))
    );
    const auto written = al_try([=]() -> AlVal {
      return bytes_write_file(data, tmp, int64_t{493});
    });
    if (al_eq(al_at_c<0>(written), al_sym("ok")) && al_truthy(sys_rename(tmp, dest))) {
      return true;
    } else {
      (void)(al_sys_unlink(tmp));
      return nullptr;
    }
  } else {
    return xal_publish_from_staging(
      al_narrow<std::string>(data),
      al_narrow<std::string>(path),
      al_at_c<1>(stage_info)
    );
  }
}

/// Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string.
[[nodiscard]] std::string xal_hex_ch(int64_t n) {
  const auto xar_case_k = n;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "0";
    }
    case int64_t{1}:
    {
      return "1";
    }
    case int64_t{2}:
    {
      return "2";
    }
    case int64_t{3}:
    {
      return "3";
    }
    case int64_t{4}:
    {
      return "4";
    }
    case int64_t{5}:
    {
      return "5";
    }
    case int64_t{6}:
    {
      return "6";
    }
    case int64_t{7}:
    {
      return "7";
    }
    case int64_t{8}:
    {
      return "8";
    }
    case int64_t{9}:
    {
      return "9";
    }
    case int64_t{10}:
    {
      return "a";
    }
    case int64_t{11}:
    {
      return "b";
    }
    case int64_t{12}:
    {
      return "c";
    }
    case int64_t{13}:
    {
      return "d";
    }
    case int64_t{14}:
    {
      return "e";
    }
    default: {
      return "f";
    }
  }
}

/// Pack one byte's two lowercase hex digits into a little-endian 16-bit word.
// local
[[nodiscard]] int64_t xal_hex_pair_word(int64_t b) {
  const auto digits = "0123456789abcdef";
  const auto hi = al_at(digits, al_shr(b, int64_t{4}));
  const auto lo = al_at(digits, (b & int64_t{15}));
  return (hi | al_shl(lo, int64_t{8}));
}

/// Encode pairs of digest bytes with a single string allocation per four hex digits.
// local
[[nodiscard]] std::string xal_digest_hex_loop(std::string d, int64_t i, int64_t n, XalStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = xal_hex_pair_word(al_at(d, i));
    const auto b = xal_hex_pair_word(al_at(d, al_fx_add(i, int64_t{1})));
    const auto four = al_bytes_u32((a | al_shl(b, int64_t{16})));
    return xal_digest_hex_loop(d, al_fx_add(i, int64_t{2}), n, al_cons(four, acc));
  }
}

/// Compute the full 64-character lowercase SHA-256 hex digest of a byte string.
[[nodiscard]] std::string xal_hash16(std::string s) {
  return xal_digest_hex_loop(al_sha256(s), int64_t{0}, int64_t{32}, {});
}

/// Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming.
[[nodiscard]] std::string xal_hash8(std::string s) {
  return xal_digest_hex_loop(al_sha256(s), int64_t{0}, int64_t{4}, {});
}

/// SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts.
[[nodiscard]] std::string xal_hash16_multi_loop(XalStrList xs, XalStrList acc) {
  if (al_list_empty(xs)) {
    return xal_hash16(al_bytes_concat(al_reverse(acc)));
  } else {
    return xal_hash16_multi_loop(
      al_tail(xs),
      al_cons(al_head(xs), al_cons(al_bytes_u64(al_len(al_head(xs))), acc))
    );
  }
}

/// Compute a length-prefixed SHA-256 content identity over a list of byte strings.
[[nodiscard]] std::string xal_hash16_multi(XalStrList xs) {
  return xal_hash16_multi_loop(xs, {});
}

/// Hash a string with SHA-256 and return its lowercase hex digest.
[[nodiscard]] std::string xal_sha256_hex(std::string s) {
  return xal_hash16(s);
}

/// Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing.
[[nodiscard]] std::string xal_frame_parts_loop(XalStrList xs, XalStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto x = al_head(xs);
    return xal_frame_parts_loop(
      al_tail(xs),
      al_cons("\n", al_cons(x, al_cons(":", al_cons(al_str(al_len(x)), acc))))
    );
  }
}

/// Compute an unambiguous SHA-256 hex digest over framed multi-part inputs.
[[nodiscard]] std::string xal_sha256_multi_hex(XalStrList xs) {
  return xal_sha256_hex(xal_frame_parts_loop(xs, {}));
}

/// Decode one ASCII hex digit byte to 0..15, or -1 if invalid.
[[nodiscard]] int64_t xal_hex_nib(int64_t c) {
  if ((c >= int64_t{48}) && (c <= int64_t{57})) {
    return al_fx_sub(c, int64_t{48});
  } else if ((c >= int64_t{97}) && (c <= int64_t{102})) {
    return al_fx_sub(c, int64_t{87});
  } else if ((c >= int64_t{65}) && (c <= int64_t{70})) {
    return al_fx_sub(c, int64_t{55});
  } else {
    return int64_t{-1};
  }
}

/// Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_hex_dec_tail(std::string s, int64_t i, int64_t end, XalStrList acc) {
  if (i >= end) {
    return std::make_tuple(al_bytes_concat(al_reverse(acc)), nullptr);
  } else {
    const auto hi = xal_hex_nib(al_at(s, i));
    const auto lo = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{1})));
    if ((hi < int64_t{0}) || (lo < int64_t{0})) {
      return std::make_tuple(nullptr, "Invalid hex digit");
    } else {
      return xal_hex_dec_tail(
        s,
        al_fx_add(i, int64_t{2}),
        end,
        al_cons(al_bytes_byte((al_shl(hi, int64_t{4}) | lo)), acc)
      );
    }
  }
}

/// Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_hex_dec_u32(std::string s, int64_t i, int64_t lim, int64_t end, XalStrList acc) {
  if (i > lim) {
    return xal_hex_dec_tail(s, i, end, acc);
  } else {
    const auto n0 = xal_hex_nib(al_at(s, i));
    const auto n1 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{1})));
    const auto n2 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{2})));
    const auto n3 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{3})));
    const auto n4 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{4})));
    const auto n5 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{5})));
    const auto n6 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{6})));
    const auto n7 = xal_hex_nib(al_at(s, al_fx_add(i, int64_t{7})));
    if ((((n0 | n1) | (n2 | n3)) | ((n4 | n5) | (n6 | n7))) < int64_t{0}) {
      return std::make_tuple(nullptr, "Invalid hex digit");
    } else {
      const auto b0 = (al_shl(n0, int64_t{4}) | n1);
      const auto b1 = (al_shl(n2, int64_t{4}) | n3);
      const auto b2 = (al_shl(n4, int64_t{4}) | n5);
      const auto b3 = (al_shl(n6, int64_t{4}) | n7);
      const auto w = (b0 | (al_shl(b1, int64_t{8}) | (al_shl(b2, int64_t{16}) | al_shl(b3, int64_t{24}))));
      return xal_hex_dec_u32(s, al_fx_add(i, int64_t{8}), lim, end, al_cons(al_bytes_u32(w), acc));
    }
  }
}

/// Decode an even-length hex slice [start, end) into raw section bytes.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_hex_decode(std::string s, int64_t start, int64_t end) {
  const auto len = al_fx_sub(end, start);
  if (len == int64_t{0}) {
    return std::make_tuple("", nullptr);
  } else if (!((len & int64_t{1}) == int64_t{0})) {
    return std::make_tuple(nullptr, "Odd-length hex string");
  } else {
    return xal_hex_dec_u32(s, start, al_fx_sub(end, int64_t{8}), end, {});
  }
}

/// Tail-recursively encode raw section bytes into lowercase hexadecimal.
[[nodiscard]] std::string xal_hex_enc_loop(std::string s, int64_t i, int64_t n, XalStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(s, i);
    return xal_hex_enc_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xal_hex_ch((b & int64_t{15})), al_cons(xal_hex_ch(al_shr(b, int64_t{4})), acc))
    );
  }
}

/// Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization.
[[nodiscard]] std::string xal_hex_encode(std::string s) {
  return xal_hex_enc_loop(s, int64_t{0}, al_len(s), {});
}

/// Parse unsigned decimal digits within a slice, guarding against fixnum overflow.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_int_digits(std::string s, int64_t i, int64_t end, int64_t acc) {
  if (i >= end) {
    return std::make_tuple(acc, true);
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      if (acc > int64_t{100000000000000LL}) {
        return std::make_tuple(int64_t{0}, nullptr);
      } else {
        return xal_parse_int_digits(
          s,
          al_fx_add(i, int64_t{1}),
          end,
          al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
        );
      }
    } else {
      return std::make_tuple(int64_t{0}, nullptr);
    }
  }
}

/// Parse an optional-sign decimal integer directly from a string slice without allocating substrings.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_int_slice(std::string s, int64_t start, int64_t end) {
  if (start >= end) {
    return std::make_tuple(int64_t{0}, nullptr);
  } else if (al_at(s, start) == int64_t{45}) {
    if (al_fx_add(start, int64_t{1}) == end) {
      return std::make_tuple(int64_t{0}, nullptr);
    } else {
      const auto [v, ok] = xal_parse_int_digits(s, al_fx_add(start, int64_t{1}), end, int64_t{0});
      if (al_truthy(ok)) {
        return std::make_tuple(al_fx_sub(int64_t{0}, v), true);
      } else {
        return std::make_tuple(int64_t{0}, nullptr);
      }
    }
  } else {
    return xal_parse_int_digits(s, start, end, int64_t{0});
  }
}

/// Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0').
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_uint_slice(std::string s, int64_t start, int64_t end) {
  if (start >= end) {
    return std::make_tuple(int64_t{0}, nullptr);
  } else {
    return xal_parse_int_digits(s, start, end, int64_t{0});
  }
}

/// Check that every byte in [i, end) is an ASCII decimal digit.
[[nodiscard]] bool xal_all_digits_slice(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xal_all_digits_slice(s, al_fx_add(i, int64_t{1}), end);
    } else {
      return false;
    }
  }
}

/// Test whether slice [start, end) syntactically represents an optional-sign decimal integer.
[[nodiscard]] bool xal_is_int_slice(std::string s, int64_t start, int64_t end) {
  if (start >= end) {
    return false;
  } else if (al_at(s, start) == int64_t{45}) {
    return ((al_fx_add(start, int64_t{1}) < end) &&
      xal_all_digits_slice(s, al_fx_add(start, int64_t{1}), end));
  } else {
    return xal_all_digits_slice(s, start, end);
  }
}

/// Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_u60_digits(std::string s, int64_t i, int64_t end, int64_t acc) {
  if (i >= end) {
    return std::make_tuple(acc, true);
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return std::make_tuple(int64_t{0}, nullptr);
      } else {
        return xal_parse_u60_digits(
          s,
          al_fx_add(i, int64_t{1}),
          end,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    } else {
      return std::make_tuple(int64_t{0}, nullptr);
    }
  }
}

/// Parse a non-negative 60-bit mask integer directly from a string slice.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_u60_slice(std::string s, int64_t start, int64_t end) {
  if (start >= end) {
    return std::make_tuple(int64_t{0}, nullptr);
  } else {
    return xal_parse_u60_digits(s, start, end, int64_t{0});
  }
}

/// Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals.
[[nodiscard]] bool xal_obj_has_local_pfx(std::string obj_id) {
  const auto n = al_len(obj_id);
  return ((n >= int64_t{3}) &&
    (!(al_equal(obj_id, "_runtime"))) &&
    (al_at_c<0>(obj_id) == int64_t{111}) &&
    (al_at(obj_id, al_fx_sub(n, int64_t{1})) == int64_t{95}));
}

/// Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels).
[[nodiscard]] bool xal_body_suffix_p(std::string sym) {
  const auto n = al_len(sym);
  return ((n >= int64_t{5}) && al_string_eq_at(sym, al_fx_sub(n, int64_t{5}), "_body"));
}

/// Every compiler-emitted public function has a corresponding closure.
/// Older XAO1 compilers also emitted tail entries under xfn:*_body.
[[nodiscard]] XalStrSet xal_body_name_closures(std::vector<XalStrIntPair> defs, XalStrSet acc) {
  if (al_list_empty(defs)) {
    return acc;
  } else {
    const auto sym = al_head(al_head(defs));
    return xal_body_name_closures(
      al_tail(defs),
      al_if((al_string_eq_at(sym, int64_t{0}, "xclo:") && xal_body_suffix_p(sym)), [&]() { return al_put(acc, sym, true); }, [&]() { return acc; })
    );
  }
}

/// Test whether a symbol belongs exclusively to this object unit via its obj-id prefix.
[[nodiscard]] bool xal_is_private_sym(std::string sym, std::string obj_id, bool has_pfx) {
  return (has_pfx && al_string_eq_at(sym, int64_t{0}, obj_id));
}

/// Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries).
[[nodiscard]] bool xal_is_private_text_sym(std::string sym, XalStrSet body_closures) {
  return (al_string_eq_at(sym, int64_t{0}, "xbody:") ||
    (al_string_eq_at(sym, int64_t{0}, "xfn:") &&
      xal_body_suffix_p(sym) &&
      (!(al_has(body_closures, al_cat("xclo:", xal_slice_opt(sym, int64_t{4}, al_len(sym))))))));
}

/// Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off
[[nodiscard]] std::vector<AlVal> xal_split_defs_loop(std::vector<XalStrIntPair> defs, std::string obj_id, bool has_pfx, int64_t sec, int64_t sec_len, XalIntMap loc_map, auto body_closures, XalStrList gacc) {
  if (al_list_empty(defs)) {
    return std::vector<AlVal>{
      al_if(al_list_empty(gacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(gacc)); }),
      loc_map,
    };
  } else {
    const auto d = al_head(defs);
    const auto sym = al_head(d);
    const auto off = al_tail(d);
    if ((off < int64_t{0}) ||
      (off > sec_len) ||
      (off >= int64_t{536870912}) ||
      (((sec == int64_t{1}) || (sec == int64_t{2})) && (sec_len == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("Object ", obj_id, ": def ", sym, " offset ", al_str(off), " out of range")));
    } else if (xal_is_private_sym(sym, obj_id, has_pfx) ||
      ((sec == int64_t{0}) && xal_is_private_text_sym(sym, al_narrow<XalStrSet>(body_closures)))) {
      const auto code = (int64_t{2147483648LL} | (al_shl(sec, int64_t{29}) | off));
      return xal_split_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        sec,
        sec_len,
        al_put(loc_map, sym, code),
        body_closures,
        gacc
      );
    } else {
      return xal_split_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        sec,
        sec_len,
        loc_map,
        body_closures,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), gacc)))
      );
    }
  }
}

/// Partition section definitions into packed global defs binary and a local target-code map.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_split_defs(std::vector<XalStrIntPair> defs, std::string obj_id, bool has_pfx, int64_t sec, int64_t sec_len, XalIntMap loc_map, auto body_closures) {
  const auto r = xal_split_defs_loop(defs, obj_id, has_pfx, sec, sec_len, loc_map, body_closures, {});
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r));
}

/// Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map)
[[nodiscard]] std::vector<AlVal> xal_split_cdata_defs_loop(std::vector<XalStrIntPair> defs, std::string obj_id, bool has_pfx, int64_t clen, XalIntMap loc_map, XalIntMap xclo_map, XalStrList gacc, XalStrList xacc) {
  if (al_list_empty(defs)) {
    return std::vector<AlVal>{
      al_if(al_list_empty(gacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(gacc)); }),
      al_if(al_list_empty(xacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(xacc)); }),
      loc_map,
      xclo_map,
    };
  } else {
    const auto d = al_head(defs);
    const auto sym = al_head(d);
    const auto off = al_tail(d);
    if ((off < int64_t{0}) || (off > clen) || (off >= int64_t{536870912}) || (clen == int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Object ", obj_id, ": CDATA_DEF ", sym, " offset ", al_str(off), " out of range")));
    } else if (xal_is_private_sym(sym, obj_id, has_pfx)) {
      const auto code = (int64_t{2147483648LL} | (int64_t{1610612736} | off));
      return xal_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        al_put(loc_map, sym, code),
        xclo_map,
        gacc,
        xacc
      );
    } else if ((al_len(sym) >= int64_t{5}) && al_string_eq_at(sym, int64_t{0}, "xclo:")) {
      return xal_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        loc_map,
        al_put(xclo_map, sym, off),
        gacc,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), xacc)))
      );
    } else {
      return xal_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        loc_map,
        xclo_map,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), gacc))),
        xacc
      );
    }
  }
}

/// Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_split_cdata_defs(std::vector<XalStrIntPair> defs, std::vector<AlVal> meta, XalIntMap loc_map) {
  const auto r = xal_split_cdata_defs_loop(
    defs,
    al_at_c<0>(meta),
    al_truthy(al_at_c<1>(meta)),
    al_at_c<2>(meta),
    loc_map,
    {},
    {},
    {}
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Resolve relocations against local target codes or intern external symbol names into dense indices.
[[nodiscard]] std::vector<AlVal> xal_intern_rels_loop(std::vector<XalIntStrPair> rels, XalIntMap loc_map, XalIntMap smap, XalStrList srev, int64_t cnt, std::vector<XalIntPair> out) {
  if (al_list_empty(rels)) {
    return std::vector<AlVal>{al_reverse(out), smap, srev, cnt};
  } else {
    const auto r = al_head(rels);
    const auto off = al_head(r);
    const auto sym = al_tail(r);
    const auto lv = al_get(loc_map, sym);
    if (al_truthy(lv)) {
      return xal_intern_rels_loop(
        al_tail(rels),
        loc_map,
        smap,
        srev,
        cnt,
        al_cons(al_cons(off, lv), out)
      );
    } else {
      const auto sv = al_get(smap, sym);
      if (al_truthy(sv)) {
        return xal_intern_rels_loop(
          al_tail(rels),
          loc_map,
          smap,
          srev,
          cnt,
          al_cons(al_cons(off, sv), out)
        );
      } else {
        return xal_intern_rels_loop(
          al_tail(rels),
          loc_map,
          al_put(smap, sym, cnt),
          al_cons(sym, srev),
          al_fx_add(cnt, int64_t{1}),
          al_cons(al_cons(off, cnt), out)
        );
      }
    }
  }
}

/// Intern a section's relocations into local target codes and external symbol table indices.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_intern_rels(std::vector<XalIntStrPair> rels, XalIntMap loc_map, XalIntMap smap, XalStrList srev, int64_t cnt) {
  const auto r = xal_intern_rels_loop(rels, loc_map, smap, srev, cnt, {});
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r));
}

/// Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records.
[[nodiscard]] std::string xal_pack_rel_pairs_loop(std::vector<XalIntPair> rps, XalStrList acc) {
  if (al_list_empty(rps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto p = al_head(rps);
    return xal_pack_rel_pairs_loop(
      al_tail(rps),
      al_cons(al_bytes_u32(al_tail(p)), al_cons(al_bytes_u32(al_head(p)), acc))
    );
  }
}

/// Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table.
[[nodiscard]] std::string xal_pack_rel_pairs(std::vector<XalIntPair> rps) {
  if (al_list_empty(rps)) {
    return "";
  } else {
    return xal_pack_rel_pairs_loop(xal_sort_by_car_fx(rps), {});
  }
}

/// Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag.
template <typename V = AlVal>
[[nodiscard]] std::vector<std::pair<int64_t, std::pair<int64_t, V>>> xal_tag_off29(std::vector<std::pair<int64_t, V>> rps, std::vector<std::pair<int64_t, std::pair<int64_t, V>>> acc) {
  if (al_list_empty(rps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(rps);
    return xal_tag_off29(al_tail(rps), al_cons(al_cons((al_head(p) & int64_t{536870911}), p), acc));
  }
}

/// Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset.
template <typename V = AlVal>
[[nodiscard]] std::vector<V> xal_untag_rel_pairs(std::vector<std::pair<int64_t, V>> tagged, std::vector<V> acc) {
  if (al_list_empty(tagged)) {
    return al_reverse(acc);
  } else {
    return xal_untag_rel_pairs(al_tail(tagged), al_cons(al_tail(al_head(tagged)), acc));
  }
}

/// Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table.
[[nodiscard]] std::string xal_pack_rel_pairs_a64(std::vector<XalIntPair> rps) {
  if (al_list_empty(rps)) {
    return "";
  } else {
    return xal_pack_rel_pairs_loop(
      xal_untag_rel_pairs(xal_sort_by_car_fx(xal_tag_off29(rps, {})), {}),
      {}
    );
  }
}

/// Serialize interned external symbol names into u32-length-prefixed binary records.
[[nodiscard]] std::string xal_pack_syms_loop(XalStrList syms, XalStrList acc) {
  if (al_list_empty(syms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = al_head(syms);
    return xal_pack_syms_loop(al_tail(syms), al_cons(s, al_cons(al_bytes_u32(al_len(s)), acc)));
  }
}

/// Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token).
[[nodiscard]] AlVal xal_parse_cdata_ref(std::string sym, int64_t clen, int64_t need) {
  if ((al_len(sym) >= int64_t{7}) && al_string_eq_at(sym, int64_t{0}, "@cdata+")) {
    const auto [off, ok] = xal_parse_int_slice(sym, int64_t{7}, al_len(sym));
    if (al_truthy(ok) && (off >= int64_t{0}) && (al_fx_add(off, need) <= clen)) {
      return off;
    } else {
      throw std::runtime_error(al_str(al_cat("Malformed @cdata offset: ", sym)));
    }
  } else {
    return nullptr;
  }
}

/// Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets.
[[nodiscard]] std::string xal_pack_exports_loop(XalVecList exps, XalIntMap loc_map, XalIntMap xclo_map, int64_t clen, XalStrList acc) {
  if (al_list_empty(exps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto e = al_head(exps);
    const auto fn = al_at_c<0>(e);
    const auto clo = al_at_c<1>(e);
    const auto cstr = al_at_c<2>(e);
    const auto ar = al_at_c<3>(e);
    const auto a0 = al_cons(fn, al_cons(al_bytes_u32(al_len(fn)), acc));
    const auto xoff0 = xal_parse_cdata_ref(clo, clen, int64_t{16});
    const auto xoff = al_if(al_is_null(xoff0), [&]() { return al_get(xclo_map, clo); }, [&]() { return xoff0; });
    const auto a1 = [&]() -> AlVal {
      if (al_is_null(xoff)) {
        return al_cons(clo, al_cons(al_bytes_u32(al_len(clo)), al_cons(al_bytes_u32(int64_t{4294967295LL}), a0)));
      } else if ((xoff >= int64_t{0}) && (al_fx_add(xoff, int64_t{16}) <= clen)) {
        return al_cons(al_bytes_u32(xoff), a0);
      } else {
        throw std::runtime_error(al_str(al_cat("Malformed EXPORT local closure offset: ", clo)));
      }
    }();
    const auto coff0 = xal_parse_cdata_ref(cstr, clen, int64_t{8});
    const auto lv = al_if(al_is_null(coff0), [&]() { return al_get(loc_map, cstr); }, [&]() { return nullptr; });
    if (!al_is_null(coff0)) {
      return xal_pack_exports_loop(
        al_tail(exps),
        loc_map,
        xclo_map,
        clen,
        al_cons(al_bytes_u32(ar), al_cons(al_bytes_u32(coff0), a1))
      );
    } else if (al_truthy(lv) && ((al_shr(lv, int64_t{29}) & int64_t{3}) == int64_t{3})) {
      const auto coff = (lv & int64_t{536870911});
      if ((coff >= int64_t{0}) && (al_fx_add(coff, int64_t{8}) <= clen)) {
        return xal_pack_exports_loop(
          al_tail(exps),
          loc_map,
          xclo_map,
          clen,
          al_cons(al_bytes_u32(ar), al_cons(al_bytes_u32(coff), a1))
        );
      } else {
        throw std::runtime_error(al_str(al_cat("Malformed EXPORT local cstring offset: ", cstr)));
      }
    } else {
      return xal_pack_exports_loop(
        al_tail(exps),
        loc_map,
        xclo_map,
        clen,
        al_cons(al_bytes_u32(ar), al_cons(cstr, al_cons(al_bytes_u32(al_len(cstr)), al_cons(al_bytes_u32(int64_t{4294967295LL}), a1))))
      );
    }
  }
}

/// Check whether a .text definition list defines '_start', identifying the runtime object.
[[nodiscard]] bool xal_has_start_def(std::vector<XalStrIntPair> defs) {
  if (al_list_empty(defs)) {
    return false;
  } else if (al_equal(al_head(al_head(defs)), "_start")) {
    return true;
  } else {
    return xal_has_start_def(al_tail(defs));
  }
}

/// Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries.
[[nodiscard]] std::string xal_pack_u64_map_loop(XalStrList keys, XalIntMap mp, XalStrList acc) {
  if (al_list_empty(keys)) {
    if (al_list_empty(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto k = al_head(keys);
    return xal_pack_u64_map_loop(
      al_tail(keys),
      mp,
      al_cons(al_bytes_u64(al_map_get_or(mp, k, int64_t{0})), al_cons(k, al_cons(al_bytes_u32(al_len(k)), acc)))
    );
  }
}

/// Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form.
[[nodiscard]] std::string xal_pack_u64_map(XalIntMap mp) {
  const auto keys = al_map_keys(mp);
  if (al_list_empty(keys)) {
    return "";
  } else {
    return xal_pack_u64_map_loop(xal_sort_str_list(keys), mp, {});
  }
}

/// Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map.
[[nodiscard]] XalIntMap xal_unpack_u64_map_loop(std::string bin, int64_t pos, int64_t n, XalIntMap mp) {
  if (pos >= n) {
    return mp;
  } else {
    const auto [nm, p1] = xal_read_str_at(bin, pos);
    const auto val = xal_read_u64_at(bin, p1);
    return xal_unpack_u64_map_loop(bin, al_fx_add(p1, int64_t{8}), n, al_put(mp, nm, val));
  }
}

/// Unpack a binary uniqueness or capability bitmask table from an XAO7 object.
[[nodiscard]] XalIntMap xal_unpack_u64_map(std::string bin) {
  if (al_len(bin) == int64_t{0}) {
    return {};
  } else {
    return xal_unpack_u64_map_loop(bin, int64_t{0}, al_len(bin), {});
  }
}

/// Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing.
[[nodiscard]] XalIntMap xal_build_cdata_off_map(std::vector<XalStrIntPair> defs, XalIntMap mp) {
  if (al_list_empty(defs)) {
    return mp;
  } else {
    const auto d = al_head(defs);
    return xal_build_cdata_off_map(al_tail(defs), al_put(mp, al_head(d), al_tail(d)));
  }
}

/// Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name.
[[nodiscard]] XalStrList xal_pack_btbl_field(std::string sym, XalIntMap cmap, int64_t clen, int64_t need, XalStrList acc) {
  if ((al_len(sym) >= int64_t{7}) && al_string_eq_at(sym, int64_t{0}, "@cdata+")) {
    const auto [off, ok] = xal_parse_int_slice(sym, int64_t{7}, al_len(sym));
    if (al_truthy(ok) && (off >= int64_t{0}) && (al_fx_add(off, need) <= clen)) {
      return al_cons(al_bytes_u32(off), acc);
    } else {
      throw std::runtime_error(al_str(al_cat("Malformed BTBL @cdata offset: ", sym)));
    }
  } else {
    const auto off = al_get(cmap, sym);
    if (!al_is_null(off)) {
      if ((off >= int64_t{0}) && (al_fx_add(off, need) <= clen)) {
        return al_cons(al_bytes_u32(off), acc);
      } else {
        throw std::runtime_error(al_str(al_cat("Malformed BTBL local .cdata offset: ", sym)));
      }
    } else {
      return al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(int64_t{4294967295LL}), acc)));
    }
  }
}

/// Pack BTBL (clo . cstr) pairs into compact XAO7 binary records.
[[nodiscard]] std::string xal_pack_btbl_loop(std::vector<XalStrPair> btbl, XalIntMap cmap, int64_t clen, XalStrList acc) {
  if (al_list_empty(btbl)) {
    if (al_list_empty(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto e = al_head(btbl);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xal_pack_btbl_field(al_head(e), cmap, clen, int64_t{16}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xal_pack_btbl_field(al_tail(e), cmap, clen, int64_t{1}, _x_th_2);
    return xal_pack_btbl_loop(al_tail(btbl), cmap, clen, _x_th_3);
  }
}

/// Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL.
[[nodiscard]] std::vector<AlVal> xal_build_obj_full(std::string obj_id, auto init_sym, bool is_rt, std::string text_b, std::vector<XalStrIntPair> text_defs, std::vector<XalIntStrPair> text_rel32, std::string gdata_b, std::vector<XalStrIntPair> gdata_defs, std::string mdata_b, std::vector<XalStrIntPair> mdata_defs, std::string cdata_b, std::vector<XalStrIntPair> cdata_defs, std::vector<XalIntStrPair> cdata_rel64, XalVecList exports, bool is_a64, std::vector<XalStrPair> btbl, auto user_text_end) {
  const auto rt = al_or(
    is_rt,
    [&]() -> AlVal {
      return (al_equal(obj_id, "_runtime") ||
        al_equal(obj_id, "rt") ||
        al_equal(obj_id, "runtime") ||
        xal_has_start_def(text_defs));
    }
  );
  const auto has_pfx = ((!al_truthy(rt)) && xal_obj_has_local_pfx(obj_id));
  const auto clen = al_len(cdata_b);
  const auto cmap = al_if(al_list_empty(btbl), [&]() { return AlMap{}; }, [&]() { return xal_build_cdata_off_map(cdata_defs, {}); });
  return xal_binds(
    (td_bin(lm1)(xal_split_defs(
      text_defs,
      obj_id,
      al_truthy(has_pfx),
      int64_t{0},
      al_len(text_b),
      {},
      xal_body_name_closures(cdata_defs, {})
    )))(gd_bin(lm2)(xal_split_defs(
      gdata_defs,
      obj_id,
      al_truthy(has_pfx),
      int64_t{1},
      al_len(gdata_b),
      lm1,
      nullptr
    )), md_bin(lm3)(xal_split_defs(
      mdata_defs,
      obj_id,
      al_truthy(has_pfx),
      int64_t{2},
      al_len(mdata_b),
      lm2,
      nullptr
    )), (cd_bin(xc_bin, lm4, xclo_map))(xal_split_cdata_defs(cdata_defs, std::vector<AlVal>{obj_id, has_pfx, clen}, lm3)), (tr_idx(smap1, srev1, cnt1))(xal_intern_rels(text_rel32, lm4, {}, {}, int64_t{0})), (cr_idx(_smap2, srev2, _cnt2))(xal_intern_rels(cdata_rel64, lm4, smap1, srev1, cnt1))),
    std::vector<AlVal>{
      obj_id,
      init_sym,
      rt,
      text_b,
      gdata_b,
      mdata_b,
      cdata_b,
      td_bin,
      gd_bin,
      md_bin,
      cd_bin,
      al_if(is_a64, [&]() { return xal_pack_rel_pairs_a64(tr_idx); }, [&]() { return xal_pack_rel_pairs(tr_idx); }),
      xal_pack_rel_pairs(cr_idx),
      al_if(al_is_null(srev2), [&]() { return ""; }, [&]() { return xal_pack_syms_loop(al_reverse(srev2), {}); }),
      al_if(al_list_empty(exports), [&]() { return ""; }, [&]() { return xal_pack_exports_loop(exports, lm4, xclo_map, clen, {}); }),
      xc_bin,
      "",
      "",
      "",
      "",
      nullptr,
      nullptr,
      al_if(is_a64, [&]() { return true; }, [&]() { return nullptr; }),
      al_if(al_list_empty(btbl), [&]() { return ""; }, [&]() { return xal_pack_btbl_loop(btbl, cmap, clen, {}); }),
      user_text_end,
      "",
      "",
    }
  );
}

/// Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata.
[[nodiscard]] std::vector<AlVal> xal_build_obj_arch(std::string obj_id, auto init_sym, bool is_rt, std::string text_b, std::vector<XalStrIntPair> text_defs, std::vector<XalIntStrPair> text_rel32, std::string gdata_b, std::vector<XalStrIntPair> gdata_defs, std::string mdata_b, std::vector<XalStrIntPair> mdata_defs, std::string cdata_b, std::vector<XalStrIntPair> cdata_defs, std::vector<XalIntStrPair> cdata_rel64, XalVecList exports, bool is_a64) {
  return xal_build_obj_full(
    obj_id,
    init_sym,
    is_rt,
    text_b,
    text_defs,
    text_rel32,
    gdata_b,
    gdata_defs,
    mdata_b,
    mdata_defs,
    cdata_b,
    cdata_defs,
    cdata_rel64,
    exports,
    is_a64,
    {},
    nullptr
  );
}

/// Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections.
[[nodiscard]] std::vector<AlVal> xal_build_obj(std::string obj_id, auto init_sym, bool is_rt, std::string text_b, std::vector<XalStrIntPair> text_defs, std::vector<XalIntStrPair> text_rel32, std::string gdata_b, std::vector<XalStrIntPair> gdata_defs, std::string mdata_b, std::vector<XalStrIntPair> mdata_defs, std::string cdata_b, std::vector<XalStrIntPair> cdata_defs, std::vector<XalIntStrPair> cdata_rel64, XalVecList exports) {
  return xal_build_obj_full(
    obj_id,
    init_sym,
    is_rt,
    text_b,
    text_defs,
    text_rel32,
    gdata_b,
    gdata_defs,
    mdata_b,
    mdata_defs,
    cdata_b,
    cdata_defs,
    cdata_rel64,
    exports,
    false,
    {},
    nullptr
  );
}

/// XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order).
// local
[[nodiscard]] XalStrList xal_xao7_sec_names() {
  return sexp(
    "obj_id",
    "init_sym",
    "text",
    "gdata",
    "mdata",
    "cdata",
    "text_defs",
    "gdata_defs",
    "mdata_defs",
    "cdata_defs",
    "text_rel32",
    "cdata_rel64",
    "rel_syms",
    "exports",
    "xclo_defs",
    "uexp",
    "uchk",
    "cexp",
    "cchk",
    "btbl"
  );
}

/// Collect slots [i, end) of v in order in front of tail.
// local
[[nodiscard]] std::vector<AlVal> xal_vec_slots(std::vector<AlVal> v, int64_t i, int64_t end, auto tail) {
  if (i >= end) {
    return al_narrow<std::vector<AlVal>>(tail);
  } else {
    return xal_vec_slots(
      v,
      i,
      al_fx_sub(end, int64_t{1}),
      al_cons(al_at(v, al_fx_sub(end, int64_t{1})), tail)
    );
  }
}

/// Prepend the u32 length word of every section (in reverse order) to acc.
// local
[[nodiscard]] XalStrList xal_u32_lens_rev(XalStrList xs, XalStrList acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return xal_u32_lens_rev(al_tail(xs), al_cons(al_bytes_u32(al_len(al_head(xs))), acc));
  }
}

/// XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end)
[[nodiscard]] std::string xal_encode_xao2(std::vector<AlVal> obj) {
  const auto init_sym = al_at_c<1>(obj);
  const auto is_a64 = al_vec_get_or(obj, int64_t{22}, nullptr);
  const auto flags = ((al_truthy(al_at_c<2>(obj)) ? int64_t{1} : int64_t{0}) | ((al_truthy(init_sym) ? int64_t{2} : int64_t{0}) | ((al_truthy(al_at_c<20>(obj)) ? int64_t{4} : int64_t{0}) | ((al_truthy(al_at_c<21>(obj)) ? int64_t{8} : int64_t{0}) | (al_truthy(is_a64) ? int64_t{16} : int64_t{0})))));
  const auto secs = al_cons(al_at_c<0>(obj), al_cons(al_or(init_sym, [&]() -> AlVal { return ""; }), xal_vec_slots(obj, int64_t{3}, int64_t{20}, al_list(xal_obj_btbl(obj)))));
  const auto ute = al_if((al_len(obj) > int64_t{24}), [&]() { return al_at_c<24>(obj); }, [&]() { return nullptr; });
  const auto ute_u32 = al_if(al_is_null(ute), [&]() { return int64_t{4294967295LL}; }, [&]() { return ute; });
  const auto be = xal_t18c_obj_bexp(obj);
  const auto bc = xal_t18c_obj_bchk(obj);
  const auto is8 = ((al_len(be) > int64_t{0}) || (al_len(bc) > int64_t{0}));
  const auto secs8 = al_if(al_truthy(is8), [&]() { return xal_rev_append(al_reverse(secs), al_list(be, bc)); }, [&]() { return secs; });
  return al_bytes_concat(al_cons((al_truthy(is8) ? "XAO8" : "XAO7"), al_cons(al_bytes_u32(flags), xal_rev_append(xal_u32_lens_rev(secs8, {}), al_cons(al_bytes_u32(ute_u32), secs8)))));
}

/// Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data.
[[nodiscard]] int64_t xal_btbl_field_end(std::string bin, int64_t pos, int64_t n, int64_t clen, int64_t need) {
  const auto p1 = al_fx_add(pos, int64_t{4});
  if (p1 > n) {
    return int64_t{-1};
  } else {
    const auto off = al_bytes_u32_at(bin, pos);
    if (off == int64_t{4294967295LL}) {
      const auto p2 = al_fx_add(p1, int64_t{4});
      if (p2 > n) {
        return int64_t{-1};
      } else {
        const auto slen = al_bytes_u32_at(bin, p1);
        if ((slen > int64_t{268435456}) || (slen > al_fx_sub(n, p2))) {
          return int64_t{-1};
        } else {
          return al_fx_add(p2, slen);
        }
      }
    } else if (al_fx_add(off, need) <= clen) {
      return p1;
    } else {
      return int64_t{-1};
    }
  }
}

/// Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload.
[[nodiscard]] bool xal_validate_btbl_bin(std::string bin, int64_t pos, int64_t n, int64_t clen) {
  if (pos == n) {
    return true;
  } else if (al_fx_add(pos, int64_t{8}) > n) {
    return false;
  } else {
    const auto clo = al_bytes_u32_at(bin, pos);
    const auto name = al_bytes_u32_at(bin, al_fx_add(pos, int64_t{4}));
    if ((!(clo == int64_t{4294967295LL})) && (!(name == int64_t{4294967295LL}))) {
      return ((al_fx_add(clo, int64_t{16}) <= clen) &&
        (name < clen) &&
        xal_validate_btbl_bin(bin, al_fx_add(pos, int64_t{8}), n, clen));
    } else {
      const auto p1 = xal_btbl_field_end(bin, pos, n, clen, int64_t{16});
      if (p1 < int64_t{0}) {
        return false;
      } else {
        const auto p2 = xal_btbl_field_end(bin, p1, n, clen, int64_t{1});
        return ((p2 >= int64_t{0}) && xal_validate_btbl_bin(bin, p2, n, clen));
      }
    }
  }
}

/// Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
/// effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
/// guards run first so a forged 64-bit word can never reach `fxand`.
[[nodiscard]] bool xal_cchk_mask_valid_p(auto v) {
  return ((v >= int64_t{0}) &&
    (v <= int64_t{131071}) &&
    ((v & int64_t{66559}) == v) &&
    (((v & int64_t{65536}) == int64_t{0}) || ((v & int64_t{1023}) > int64_t{0})));
}

/// Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
/// high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
[[nodiscard]] bool xal_validate_cchk_bin(std::string bin, int64_t pos, int64_t end) {
  if (pos >= end) {
    return (pos == end);
  } else if (al_fx_add(pos, int64_t{4}) > end) {
    return false;
  } else {
    const auto slen = al_bytes_u32_at(bin, pos);
    if ((slen > int64_t{268435456}) || (slen > al_fx_sub(end, al_fx_add(pos, int64_t{4})))) {
      return false;
    } else {
      const auto vpos = al_fx_add(al_fx_add(pos, int64_t{4}), slen);
      const auto npos = al_fx_add(vpos, int64_t{8});
      if (npos > end) {
        return false;
      } else {
        return ((al_bytes_u32_at(bin, al_fx_add(vpos, int64_t{4})) == int64_t{0}) &&
          xal_cchk_mask_valid_p(al_bytes_u32_at(bin, vpos)) &&
          xal_validate_cchk_bin(bin, npos, end));
      }
    }
  }
}

/// Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
/// p0..p20 (p20 is the end of the last section) as a vector.
// local
[[nodiscard]] std::vector<AlVal> xal_xao7_bounds(std::string raw, XalStrList names, int64_t hpos, int64_t pos, XalIntList acc) {
  if (al_list_empty(names)) {
    return al_vec_from_list(al_reverse(al_cons(pos, acc)));
  } else {
    return xal_xao7_bounds(
      raw,
      al_tail(names),
      al_fx_add(hpos, int64_t{4}),
      al_fx_add(pos, xal_check_sec_len(al_bytes_u32_at(raw, hpos), al_head(names))),
      al_cons(pos, acc)
    );
  }
}

/// Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail.
// local
[[nodiscard]] std::vector<AlVal> xal_xao7_slices(std::string raw, std::vector<AlVal> pv, int64_t i, int64_t end, auto tail) {
  if (i >= end) {
    return al_narrow<std::vector<AlVal>>(tail);
  } else {
    return xal_xao7_slices(
      raw,
      pv,
      i,
      al_fx_sub(end, int64_t{1}),
      al_cons(xal_slice_opt(raw, al_at(pv, al_fx_sub(end, int64_t{1})), al_at(pv, end)), tail)
    );
  }
}

/// Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips).
// local
[[nodiscard]] bool xal_validate_defs_bin(std::string bin, int64_t pos, int64_t end, int64_t max_off) {
  if (pos >= end) {
    return (pos == end);
  } else if (al_fx_add(pos, int64_t{8}) > end) {
    return false;
  } else {
    const auto off = al_bytes_u32_at(bin, pos);
    const auto slen = al_bytes_u32_at(bin, al_fx_add(pos, int64_t{4}));
    if (((max_off >= int64_t{0}) && (off > max_off)) ||
      (slen > int64_t{268435456}) ||
      (slen > al_fx_sub(end, al_fx_add(pos, int64_t{8})))) {
      return false;
    } else {
      return xal_validate_defs_bin(bin, al_fx_add(al_fx_add(pos, int64_t{8}), slen), end, max_off);
    }
  }
}

/// Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed.
// local
[[nodiscard]] int64_t xal_count_syms_bin(std::string bin, int64_t pos, int64_t end, int64_t cnt) {
  if (pos >= end) {
    if (pos == end) {
      return cnt;
    } else {
      return int64_t{-1};
    }
  } else if (al_fx_add(pos, int64_t{4}) > end) {
    return int64_t{-1};
  } else {
    const auto slen = al_bytes_u32_at(bin, pos);
    if ((slen > int64_t{268435456}) || (slen > al_fx_sub(end, al_fx_add(pos, int64_t{4})))) {
      return int64_t{-1};
    } else {
      return xal_count_syms_bin(
        bin,
        al_fx_add(al_fx_add(pos, int64_t{4}), slen),
        end,
        al_fx_add(cnt, int64_t{1})
      );
    }
  }
}

/// Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds.
// local
[[nodiscard]] bool xal_validate_exports_bin(std::string bin, int64_t pos, int64_t end, int64_t clen) {
  if (pos >= end) {
    return (pos == end);
  } else if (al_fx_add(pos, int64_t{4}) > end) {
    return false;
  } else {
    const auto fnlen = al_bytes_u32_at(bin, pos);
    if ((fnlen > int64_t{268435456}) || (fnlen > al_fx_sub(end, al_fx_add(pos, int64_t{4})))) {
      return false;
    } else {
      const auto p1 = al_fx_add(al_fx_add(pos, int64_t{4}), fnlen);
      const auto p2 = xal_btbl_field_end(bin, p1, end, clen, int64_t{16});
      if (p2 < int64_t{0}) {
        return false;
      } else {
        const auto p3 = xal_btbl_field_end(bin, p2, end, clen, int64_t{8});
        return ((p3 >= int64_t{0}) &&
          (al_fx_add(p3, int64_t{4}) <= end) &&
          xal_validate_exports_bin(bin, al_fx_add(p3, int64_t{4}), end, clen));
      }
    }
  }
}

/// Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index.
// local
[[nodiscard]] bool xal_validate_rels_bin(std::string bin, int64_t pos, int64_t end, std::vector<int64_t> sec_lens, int64_t nsyms, bool is_text, bool is_a64) {
  if (pos >= end) {
    return (pos == end);
  } else if (al_fx_add(pos, int64_t{8}) > end) {
    return false;
  } else {
    const auto raw_off = al_bytes_u32_at(bin, pos);
    const auto tc = al_bytes_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto site_ok = [&]() -> AlVal {
      if (is_text && is_a64) {
        const auto kind = al_shr(raw_off, int64_t{29});
        const auto off = (raw_off & int64_t{536870911});
        const auto sz = ((kind >= int64_t{2}) ? int64_t{8} : int64_t{4});
        return ((kind <= int64_t{3}) &&
          ((kind == int64_t{3}) || ((off & int64_t{3}) == int64_t{0})) &&
          (al_fx_add(off, sz) <= al_at_c<0>(sec_lens)));
      } else if (is_text) {
        return (al_fx_add(raw_off, int64_t{4}) <= al_at_c<0>(sec_lens));
      } else {
        return (al_fx_add(raw_off, int64_t{8}) <= al_at_c<3>(sec_lens));
      }
    }();
    const auto tgt_ok = ((tc >= int64_t{2147483648LL}) ? ((tc & int64_t{536870911}) <= al_at(sec_lens, (al_shr(tc, int64_t{29}) & int64_t{3}))) : (tc < nsyms));
    return (al_truthy(site_ok) &&
      al_truthy(tgt_ok) &&
      xal_validate_rels_bin(
        bin,
        al_fx_add(pos, int64_t{8}),
        end,
        sec_lens,
        nsyms,
        is_text,
        is_a64
      ));
  }
}

/// Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`).
// local
[[nodiscard]] bool xal_validate_u64_tbl_bin(std::string bin, int64_t pos, int64_t end) {
  if (pos >= end) {
    return (pos == end);
  } else if (al_fx_add(pos, int64_t{4}) > end) {
    return false;
  } else {
    const auto slen = al_bytes_u32_at(bin, pos);
    if ((slen > int64_t{268435456}) ||
      (al_fx_add(slen, int64_t{8}) > al_fx_sub(end, al_fx_add(pos, int64_t{4})))) {
      return false;
    } else {
      return xal_validate_u64_tbl_bin(bin, al_fx_add(al_fx_add(pos, int64_t{12}), slen), end);
    }
  }
}

/// Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
/// XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
/// 26); an `XAO7` object decodes with both empty.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_decode_xao2(std::string raw) {
  const auto n = al_len(raw);
  const auto is8 = xal_t18c_xao8_p(raw);
  const auto hdr = (al_truthy(is8) ? int64_t{100} : int64_t{92});
  const auto last = (al_truthy(is8) ? int64_t{22} : int64_t{20});
  if ((n < hdr) || (!(al_truthy(is8) || al_string_eq_at(raw, int64_t{0}, "XAO7")))) {
    throw std::runtime_error(al_str("Invalid XAO7 magic or truncated header"));
  } else {
    const auto flags = al_bytes_u32_at(raw, int64_t{4});
    const auto is_a64 = (!((flags & int64_t{16}) == int64_t{0}));
    const auto pv = xal_xao7_bounds(
      raw,
      al_if(al_truthy(is8), [&]() { return xal_t18c_xao8_sec_names(); }, [&]() { return xal_xao7_sec_names(); }),
      int64_t{8},
      hdr,
      {}
    );
    const auto l_id = al_fx_sub(al_at_c<1>(pv), al_at_c<0>(pv));
    const auto l_tb = al_fx_sub(al_at_c<3>(pv), al_at_c<2>(pv));
    const auto l_gb = al_fx_sub(al_at_c<4>(pv), al_at_c<3>(pv));
    const auto l_mb = al_fx_sub(al_at_c<5>(pv), al_at_c<4>(pv));
    const auto l_cb = al_fx_sub(al_at_c<6>(pv), al_at_c<5>(pv));
    const auto l_tr = al_fx_sub(al_at_c<11>(pv), al_at_c<10>(pv));
    const auto l_cr = al_fx_sub(al_at_c<12>(pv), al_at_c<11>(pv));
    const auto ute_raw = al_bytes_u32_at(raw, al_fx_sub(hdr, int64_t{4}));
    const auto ute = al_if((ute_raw == int64_t{4294967295LL}), [&]() { return nullptr; }, [&]() { return ute_raw; });
    const auto nsyms = al_if((al_at(pv, last) == n), [&]() { return xal_count_syms_bin(raw, al_at_c<12>(pv), al_at_c<13>(pv), int64_t{0}); }, [&]() { return int64_t{-1}; });
    const auto sec_lens = std::vector<AlVal>{l_tb, l_gb, l_mb, l_cb};
    if (!((flags & int64_t{-32}) == int64_t{0})) {
      throw std::runtime_error(al_str("Malformed XAO7 flags"));
    } else if (l_id == int64_t{0}) {
      throw std::runtime_error(al_str("Malformed XAO7 empty obj_id"));
    } else if (al_truthy(is_a64) && (!((l_tb & int64_t{3}) == int64_t{0}))) {
      throw std::runtime_error(al_str("Malformed XAO7 AArch64 .text length (not a multiple of 4)"));
    } else if ((!((l_tr & int64_t{7}) == int64_t{0})) || (!((l_cr & int64_t{7}) == int64_t{0}))) {
      throw std::runtime_error(al_str("Malformed XAO7 relocation table length"));
    } else if (!(al_at(pv, last) == n)) {
      throw std::runtime_error(al_str("Corrupted XAO7 payload length mismatch"));
    } else if ((!al_is_null(ute)) &&
      ((ute < int64_t{0}) ||
        (ute > l_tb) ||
        (al_truthy(is_a64) && (!((ute & int64_t{3}) == int64_t{0}))))) {
      throw std::runtime_error(al_str("Malformed XAO7 user_text_end"));
    } else if (!((nsyms >= int64_t{0}) &&
      xal_validate_defs_bin(raw, al_at_c<6>(pv), al_at_c<7>(pv), l_tb) &&
      xal_validate_defs_bin(raw, al_at_c<7>(pv), al_at_c<8>(pv), l_gb) &&
      xal_validate_defs_bin(raw, al_at_c<8>(pv), al_at_c<9>(pv), l_mb) &&
      xal_validate_defs_bin(raw, al_at_c<9>(pv), al_at_c<10>(pv), l_cb) &&
      xal_validate_rels_bin(
        raw,
        al_at_c<10>(pv),
        al_at_c<11>(pv),
        sec_lens,
        nsyms,
        true,
        al_truthy(is_a64)
      ) &&
      xal_validate_rels_bin(
        raw,
        al_at_c<11>(pv),
        al_at_c<12>(pv),
        sec_lens,
        nsyms,
        false,
        al_truthy(is_a64)
      ) &&
      xal_validate_exports_bin(raw, al_at_c<13>(pv), al_at_c<14>(pv), l_cb) &&
      al_truthy([&]() -> AlVal {
        if (al_at_c<14>(pv) == al_at_c<15>(pv)) {
          return true;
        } else {
          return ((l_cb >= int64_t{16}) &&
            xal_validate_defs_bin(
              raw,
              al_at_c<14>(pv),
              al_at_c<15>(pv),
              al_fx_sub(l_cb, int64_t{16})
            ));
        }
      }()) &&
      xal_validate_u64_tbl_bin(raw, al_at_c<15>(pv), al_at_c<16>(pv)) &&
      xal_validate_u64_tbl_bin(raw, al_at_c<16>(pv), al_at_c<17>(pv)) &&
      xal_validate_u64_tbl_bin(raw, al_at_c<17>(pv), al_at_c<18>(pv)))) {
      throw std::runtime_error(al_str("Malformed XAO7 packed symbol or metadata table"));
    } else if (!(xal_validate_cchk_bin(raw, al_at_c<18>(pv), al_at_c<19>(pv)))) {
      throw std::runtime_error(al_str("Malformed XAO7 cchk section"));
    } else if (!(xal_validate_btbl_bin(raw, al_at_c<19>(pv), al_at_c<20>(pv), l_cb))) {
      throw std::runtime_error(al_str("Malformed XAO7 btbl section"));
    } else if (al_truthy(is8) && (!(al_truthy(xal_t18c_bor_secs_ok(raw, pv))))) {
      throw std::runtime_error(al_str("Malformed XAO8 borrow-mask section"));
    } else {
      return std::make_tuple(al_vec_from_list(al_cons(xal_slice_opt(raw, al_at_c<0>(pv), al_at_c<1>(pv)), al_cons(al_if(((flags & int64_t{2}) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xal_slice_opt(raw, al_at_c<1>(pv), al_at_c<2>(pv)); }), al_cons((!((flags & int64_t{1}) == int64_t{0})), xal_xao7_slices(
        raw,
        pv,
        int64_t{2},
        int64_t{19},
        al_list(
          (!((flags & int64_t{4}) == int64_t{0})),
          (!((flags & int64_t{8}) == int64_t{0})),
          is_a64,
          xal_slice_opt(raw, al_at_c<19>(pv), al_at_c<20>(pv)),
          ute,
          al_if(al_truthy(is8), [&]() { return xal_slice_opt(raw, al_at_c<20>(pv), al_at_c<21>(pv)); }, [&]() { return ""; }),
          al_if(al_truthy(is8), [&]() { return xal_slice_opt(raw, al_at_c<21>(pv), al_at_c<22>(pv)); }, [&]() { return ""; })
        )
      ))))), nullptr);
    }
  }
}

/// Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xal_decode_xao2_safe(std::string raw) {
  const auto r = al_try([=]() -> AlVal {
    const auto [o, e] = xal_decode_xao2(raw);
    return al_cons(o, e);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return std::make_tuple(al_head(al_at_c<1>(r)), al_tail(al_at_c<1>(r)));
  } else {
    return std::make_tuple(nullptr, al_str(al_at_c<1>(r)));
  }
}

/// Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_load_xao2_file(std::string key, std::string path) {
  const auto raw = xal_read_authentic(key, path);
  if (al_is_null(raw)) {
    return std::make_tuple(nullptr, al_cat("Missing or unauthenticated XAO2 cache file: ", path));
  } else {
    return xal_decode_xao2_safe(raw);
  }
}

/// XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
/// Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
[[nodiscard]] XalStrV256 xal_unpack_syms_v256_loop(std::string bin, int64_t pos, int64_t n, XalStrList acc) {
  if (pos >= n) {
    return xal_list_to_v256(al_reverse(acc));
  } else {
    const auto [s, npos] = xal_read_str_at(bin, pos);
    return xal_unpack_syms_v256_loop(bin, npos, n, al_cons(s, acc));
  }
}

/// Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary.
[[nodiscard]] XalStrV256 xal_unpack_syms_v256(std::string bin) {
  return xal_unpack_syms_v256_loop(bin, int64_t{0}, al_len(bin), {});
}

/// XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
/// Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
[[nodiscard]] AlVal xal_esc_rep(int64_t c) {
  if (c == int64_t{92}) {
    return "\\\\";
  } else if (c == int64_t{32}) {
    return "\\s";
  } else if (c == int64_t{9}) {
    return "\\t";
  } else if (c == int64_t{10}) {
    return "\\n";
  } else if (c == int64_t{13}) {
    return "\\r";
  } else {
    return nullptr;
  }
}

/// Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization.
[[nodiscard]] std::string xal_esc_loop(std::string s, int64_t i, int64_t n, int64_t start, XalStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(s, start, n), acc)));
  } else {
    const auto r = xal_esc_rep(al_at(s, i));
    if (al_is_null(r)) {
      return xal_esc_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else {
      return xal_esc_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(r, al_cons(al_sub(s, start, i), acc))
      );
    }
  }
}

/// Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e).
[[nodiscard]] std::string xal_esc(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return "\\e";
  } else {
    return xal_esc_loop(s, int64_t{0}, al_len(s), int64_t{0}, {});
  }
}

/// Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape.
[[nodiscard]] AlVal xal_unesc_loop(std::string s, int64_t i, int64_t b, int64_t start, XalStrList acc) {
  if (i >= b) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(s, start, b), acc)));
  } else if (!(al_at(s, i) == int64_t{92})) {
    return xal_unesc_loop(s, al_fx_add(i, int64_t{1}), b, start, acc);
  } else if (al_fx_add(i, int64_t{1}) >= b) {
    return nullptr;
  } else {
    const auto c = al_at(s, al_fx_add(i, int64_t{1}));
    const auto rep = [&]() -> AlVal {
      if (c == int64_t{92}) {
        return "\\";
      } else if (c == int64_t{115}) {
        return " ";
      } else if (c == int64_t{116}) {
        return "\t";
      } else if (c == int64_t{110}) {
        return "\n";
      } else if (c == int64_t{114}) {
        return "\r";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rep)) {
      return nullptr;
    } else {
      return xal_unesc_loop(
        s,
        al_fx_add(i, int64_t{2}),
        b,
        al_fx_add(i, int64_t{2}),
        al_cons(rep, al_cons(al_sub(s, start, i), acc))
      );
    }
  }
}

/// Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes.
[[nodiscard]] AlVal xal_unesc_slice(std::string s, int64_t a, int64_t b) {
  if ((al_fx_sub(b, a) == int64_t{2}) &&
    (al_at(s, a) == int64_t{92}) &&
    (al_at(s, al_fx_add(a, int64_t{1})) == int64_t{101})) {
    return "";
  } else {
    return xal_unesc_loop(s, a, b, a, {});
  }
}

/// Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines.
[[nodiscard]] XalStrList xal_ser_defs_loop(std::string tag, std::string bin, int64_t pos, int64_t n, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto off = xal_read_u32_at(bin, pos);
    const auto slen = xal_read_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto s0 = al_fx_add(pos, int64_t{8});
    const auto sym = xal_read_slice_at(bin, s0, slen, "def sym");
    const auto s1 = al_fx_add(s0, slen);
    const auto ln = al_bytes_concat(al_list(tag, " ", xal_esc(sym), " ", al_str(off), "\n"));
    return xal_ser_defs_loop(tag, bin, s1, n, al_cons(ln, acc));
  }
}

/// Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines.
[[nodiscard]] XalStrList xal_ser_rels_loop(std::string tag, std::string bin, int64_t pos, int64_t n, XalStrV256 sv256, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto off = xal_read_u32_at(bin, pos);
    const auto idx = xal_read_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto sym = xal_v256_ref(sv256, idx);
    const auto ln = al_bytes_concat(al_list(tag, " ", al_str(off), " ", xal_esc(sym), "\n"));
    return xal_ser_rels_loop(tag, bin, al_fx_add(pos, int64_t{8}), n, sv256, al_cons(ln, acc));
  }
}

/// Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_read_exp_field_str(std::string bin, int64_t pos) {
  const auto off = xal_read_u32_at(bin, pos);
  if (off == int64_t{4294967295LL}) {
    return xal_read_str_at(bin, al_fx_add(pos, int64_t{4}));
  } else {
    return std::make_tuple(al_cat("@cdata+", al_str(off)), al_fx_add(pos, int64_t{4}));
  }
}

/// Serialize packed binary EXPORT records into XAO1 ASCII lines.
[[nodiscard]] XalStrList xal_ser_exports_loop(std::string bin, int64_t pos, int64_t n, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    return xal_binds(
      (fn(p1)(xal_read_str_at(bin, pos)))(clo(p2)(xal_read_exp_field_str(bin, p1)), cstr(p3)(xal_read_exp_field_str(bin, p2))),
      [&]() -> AlVal {
        const auto ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
        const auto ln = al_bytes_concat(al_list(
          "EXPORT ",
          xal_esc(fn),
          " ",
          xal_esc(clo),
          " ",
          xal_esc(cstr),
          " ",
          al_str(ar),
          "\n"
        ));
        return xal_ser_exports_loop(bin, al_fx_add(p3, int64_t{4}), n, al_cons(ln, acc));
      }()
    );
  }
}

/// Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines.
[[nodiscard]] XalStrList xal_ser_btbl_loop(std::string bin, int64_t pos, int64_t n, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [clo, p1] = xal_read_exp_field_str(bin, pos);
    const auto [cstr, p2] = xal_read_exp_field_str(bin, p1);
    const auto ln = al_bytes_concat(al_list("BTBL ", xal_esc(clo), " ", xal_esc(cstr), "\n"));
    return xal_ser_btbl_loop(bin, p2, n, al_cons(ln, acc));
  }
}

/// Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines.
[[nodiscard]] XalStrList xal_ser_uniq_lines_loop(std::string tag, std::string bin, int64_t pos, int64_t n, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto [nm, p1] = xal_read_str_at(bin, pos);
    const auto um = xal_read_u64_at(bin, p1);
    const auto ln = al_bytes_concat(al_list(tag, " ", xal_esc(nm), " ", al_str(um), "\n"));
    return xal_ser_uniq_lines_loop(tag, bin, al_fx_add(p1, int64_t{8}), n, al_cons(ln, acc));
  }
}

/// Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name.
[[nodiscard]] std::string xal_a64_rel_tag(int64_t kind) {
  const auto xar_case_k = kind;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "TEXT_REL_A64_CALL26";
    }
    case int64_t{1}:
    {
      return "TEXT_REL_A64_JUMP26";
    }
    case int64_t{2}:
    {
      return "TEXT_REL_A64_ADR21";
    }
    case int64_t{3}:
    {
      return "TEXT_REL_A64_ABS64";
    }
    default: {
      throw std::runtime_error(al_str("Invalid AArch64 relocation kind"));
    }
  }
}

/// Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines.
[[nodiscard]] XalStrList xal_ser_a64_rels_loop(std::string bin, int64_t pos, int64_t n, XalStrV256 sv256, XalStrList acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto raw_off = xal_read_u32_at(bin, pos);
    const auto kind = (al_shr(raw_off, int64_t{29}) & int64_t{7});
    const auto off = (raw_off & int64_t{536870911});
    const auto idx = xal_read_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto sym = xal_v256_ref(sv256, idx);
    const auto tag = xal_a64_rel_tag(kind);
    const auto ln = al_bytes_concat(al_list(tag, " ", al_str(off), " ", xal_esc(sym), "\n"));
    return xal_ser_a64_rels_loop(bin, al_fx_add(pos, int64_t{8}), n, sv256, al_cons(ln, acc));
  }
}

/// Serialize an in-memory XaoObject back into canonical XAO1 ASCII format.
[[nodiscard]] std::string xal_serialize_xao1(std::vector<AlVal> obj) {
  const auto obj_id = al_at_c<0>(obj);
  const auto init_sym = al_at_c<1>(obj);
  const auto tb = al_at_c<3>(obj);
  const auto gb = al_at_c<4>(obj);
  const auto mb = al_at_c<5>(obj);
  const auto cb = al_at_c<6>(obj);
  const auto td = al_at_c<7>(obj);
  const auto gd = al_at_c<8>(obj);
  const auto md = al_at_c<9>(obj);
  const auto cd = al_at_c<10>(obj);
  const auto tr = al_at_c<11>(obj);
  const auto cr = al_at_c<12>(obj);
  const auto sv = xal_unpack_syms_v256(al_at_c<13>(obj));
  const auto ex = al_at_c<14>(obj);
  const auto xc = al_at_c<15>(obj);
  const auto ue = al_at_c<16>(obj);
  const auto uc = al_at_c<17>(obj);
  const auto ce = al_at_c<18>(obj);
  const auto cc = al_at_c<19>(obj);
  const auto ee = al_at_c<20>(obj);
  const auto pi = al_at_c<21>(obj);
  const auto is_a64 = al_vec_get_or(obj, int64_t{22}, nullptr);
  const auto bt = xal_obj_btbl(obj);
  const auto ute = al_if((al_len(obj) > int64_t{24}), [&]() { return al_at_c<24>(obj); }, [&]() { return nullptr; });
  const auto a0 = al_list(al_cat("XAO1 ", obj_id, "\n"));
  const auto a0a = al_if(al_truthy(is_a64), [&]() { return al_cons("ARCH aarch64\n", a0); }, [&]() { return a0; });
  const auto a1 = al_cons(al_cat("INIT ", al_or(init_sym, [&]() -> AlVal { return "NONE"; }), "\n"), a0a);
  const auto a2 = al_cons(al_cat("TEXT_LEN ", al_str(al_len(tb)), "\n"), a1);
  const auto a3 = al_cons(al_cat("TEXT_HEX ", xal_hex_encode(tb), "\n"), a2);
  const auto a4 = xal_ser_defs_loop("TEXT_DEF", td, int64_t{0}, al_len(td), a3);
  const auto a5 = al_if(al_truthy(is_a64), [&]() { return xal_ser_a64_rels_loop(tr, int64_t{0}, al_len(tr), sv, a4); }, [&]() { return xal_ser_rels_loop("TEXT_REL32", tr, int64_t{0}, al_len(tr), sv, a4); });
  const auto a6 = al_cons(al_cat("GDATA_LEN ", al_str(al_len(gb)), "\n"), a5);
  const auto a7 = al_cons(al_cat("GDATA_HEX ", xal_hex_encode(gb), "\n"), a6);
  const auto a8 = xal_ser_defs_loop("GDATA_DEF", gd, int64_t{0}, al_len(gd), a7);
  const auto a9 = [&]() -> AlVal {
    if ((al_len(mb) > int64_t{0}) || (al_len(md) > int64_t{0})) {
      [[maybe_unused]] const auto _x_th_1 = a8;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_cat("MDATA_LEN ", al_str(al_len(mb)), "\n"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_cat("MDATA_HEX ", xal_hex_encode(mb), "\n"), _x_th_2);
      return xal_ser_defs_loop("MDATA_DEF", md, int64_t{0}, al_len(md), _x_th_3);
    } else {
      return a8;
    }
  }();
  const auto a10 = al_cons(al_cat("CDATA_LEN ", al_str(al_len(cb)), "\n"), a9);
  const auto a11 = al_cons(al_cat("CDATA_HEX ", xal_hex_encode(cb), "\n"), a10);
  const auto a12 = xal_ser_defs_loop("CDATA_DEF", cd, int64_t{0}, al_len(cd), a11);
  const auto a12b = xal_ser_defs_loop("CDATA_DEF", xc, int64_t{0}, al_len(xc), a12);
  const auto a13 = xal_ser_rels_loop("CDATA_REL64", cr, int64_t{0}, al_len(cr), sv, a12b);
  const auto a14 = xal_ser_exports_loop(ex, int64_t{0}, al_len(ex), a13);
  const auto a14b = xal_ser_btbl_loop(bt, int64_t{0}, al_len(bt), a14);
  const auto a14t = al_if(al_is_null(ute), [&]() { return a14b; }, [&]() { return al_cons(al_cat("USER_TEXT_END ", al_str(ute), "\n"), a14b); });
  const auto a14u = xal_ser_uniq_lines_loop("UNIQ_EXPORT", ue, int64_t{0}, al_len(ue), a14t);
  const auto a14c0 = xal_ser_uniq_lines_loop("UNIQ_CHECKED", uc, int64_t{0}, al_len(uc), a14u);
  const auto a14bx = xal_ser_uniq_lines_loop(
    "UNIQ_BORROW",
    xal_t18c_obj_bexp(obj),
    int64_t{0},
    al_len(xal_t18c_obj_bexp(obj)),
    a14c0
  );
  const auto a14c = xal_ser_uniq_lines_loop(
    "UNIQ_BORROW_CHECKED",
    xal_t18c_obj_bchk(obj),
    int64_t{0},
    al_len(xal_t18c_obj_bchk(obj)),
    a14bx
  );
  const auto a14ce = xal_ser_uniq_lines_loop("CAP_EXPORT", ce, int64_t{0}, al_len(ce), a14c);
  const auto a14cc = xal_ser_uniq_lines_loop("CAP_CHECKED", cc, int64_t{0}, al_len(cc), a14ce);
  const auto a14ee = al_if(al_truthy(ee), [&]() { return al_cons("EFF_ESCAPE 1\n", a14cc); }, [&]() { return a14cc; });
  [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(pi), [&]() { return al_cons("PURE_IND_CALL 1\n", a14ee); }, [&]() { return a14ee; });
  [[maybe_unused]] const auto _x_th_2 = al_cons("END\n", _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_reverse(_x_th_2);
  return al_bytes_concat(_x_th_3);
}

/// XAO1 ASCII Parser (zero-line-copy fast path using string-find)
/// Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
[[nodiscard]] bool xal_is_line_ws(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13}));
}

/// Advance past leading horizontal whitespace within an XAO1 line slice.
[[nodiscard]] int64_t xal_skip_ws_l(std::string s, int64_t i, int64_t end) {
  if ((i < end) && xal_is_line_ws(al_at(s, i))) {
    return xal_skip_ws_l(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Retreat past trailing horizontal whitespace within an XAO1 line slice.
[[nodiscard]] int64_t xal_trim_ws_r(std::string s, int64_t start, int64_t i) {
  if ((i > start) && xal_is_line_ws(al_at(s, al_fx_sub(i, int64_t{1})))) {
    return xal_trim_ws_r(s, start, al_fx_sub(i, int64_t{1}));
  } else {
    return i;
  }
}

/// Scan forward to the next whitespace byte or line end to delimit an XAO1 token.
[[nodiscard]] int64_t xal_scan_nonws(std::string s, int64_t i, int64_t end) {
  if ((i < end) && (!(xal_is_line_ws(al_at(s, i))))) {
    return xal_scan_nonws(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_next_tok(std::string s, int64_t i, int64_t end) {
  const auto t0 = xal_skip_ws_l(s, i, end);
  if (t0 >= end) {
    return std::make_tuple(int64_t{-1}, int64_t{-1});
  } else {
    return std::make_tuple(t0, xal_scan_nonws(s, t0, end));
  }
}

/// Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive.
[[nodiscard]] AlVal xal_parse_def_args(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(b0(b1)),
    al_values(nullptr, int64_t{0}, nullptr),
    [&]() -> AlVal {
      const auto [off, ok] = xal_parse_int_slice(s, b0, b1);
      const auto nm = xal_unesc_slice(s, a0, a1);
      if (al_truthy(ok) && al_truthy(nm)) {
        return al_values(nm, off, true);
      } else {
        return al_values(nullptr, int64_t{0}, nullptr);
      }
    }()
  );
}

/// Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive.
[[nodiscard]] AlVal xal_parse_rel_args(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(b0(b1)),
    al_values(int64_t{0}, nullptr, nullptr),
    [&]() -> AlVal {
      const auto [off, ok] = xal_parse_int_slice(s, a0, a1);
      const auto nm = xal_unesc_slice(s, b0, b1);
      if (al_truthy(ok) && al_truthy(nm)) {
        return al_values(off, nm, true);
      } else {
        return al_values(int64_t{0}, nullptr, nullptr);
      }
    }()
  );
}

/// Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive.
[[nodiscard]] AlVal xal_parse_exp_args(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(b0(b1), c0(c1), d0(d1)),
    al_values(nullptr, nullptr),
    [&]() -> AlVal {
      const auto [ar, ok] = xal_parse_int_slice(s, d0, d1);
      const auto n1 = xal_unesc_slice(s, a0, a1);
      const auto n2 = xal_unesc_slice(s, b0, b1);
      const auto n3 = xal_unesc_slice(s, c0, c1);
      if (al_truthy(ok) && (ar >= int64_t{0}) && al_truthy(n1) && al_truthy(n2) && al_truthy(n3)) {
        return al_values(std::vector<AlVal>{n1, n2, n3, ar}, true);
      } else {
        return al_values(nullptr, nullptr);
      }
    }()
  );
}

/// Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive.
[[nodiscard]] AlVal xal_parse_btbl_args(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(b0(b1)),
    al_values(nullptr, nullptr),
    [&]() -> AlVal {
      const auto n1 = xal_unesc_slice(s, a0, a1);
      const auto n2 = xal_unesc_slice(s, b0, b1);
      if (al_truthy(n1) && al_truthy(n2)) {
        return al_values(al_cons(n1, n2), true);
      } else {
        return al_values(nullptr, nullptr);
      }
    }()
  );
}

/// Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length.
[[nodiscard]] AlVal xal_check_btbl_field_bounds(std::string sym, XalIntMap cmap, int64_t clen, int64_t need, std::string obj_id, std::string tag) {
  if ((al_len(sym) >= int64_t{7}) && al_string_eq_at(sym, int64_t{0}, "@cdata+")) {
    const auto [off, ok] = xal_parse_int_slice(sym, int64_t{7}, al_len(sym));
    if (al_truthy(ok) && (off >= int64_t{0}) && (al_fx_add(off, need) <= clen)) {
      return nullptr;
    } else {
      return al_cat("Object ", obj_id, ": ", tag, " @cdata offset out of range: ", sym);
    }
  } else {
    const auto off = al_get(cmap, sym);
    if ((!al_is_null(off)) && ((off < int64_t{0}) || (al_fx_add(off, need) > clen))) {
      return al_cat("Object ", obj_id, ": ", tag, " local symbol offset out of range: ", sym);
    } else {
      return nullptr;
    }
  }
}

/// Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
[[nodiscard]] AlVal xal_check_exports_bounds(XalVecList exps, XalIntMap cmap, int64_t clen, std::string obj_id) {
  if (al_list_empty(exps)) {
    return nullptr;
  } else {
    const auto e = al_head(exps);
    const auto e1 = xal_check_btbl_field_bounds(al_at_c<1>(e), cmap, clen, int64_t{16}, obj_id, "EXPORT");
    if (al_truthy(e1)) {
      return e1;
    } else {
      const auto e2 = xal_check_btbl_field_bounds(al_at_c<2>(e), cmap, clen, int64_t{8}, obj_id, "EXPORT");
      if (al_truthy(e2)) {
        return e2;
      } else {
        return xal_check_exports_bounds(al_tail(exps), cmap, clen, obj_id);
      }
    }
  }
}

/// Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
[[nodiscard]] AlVal xal_check_btbl_bounds(std::vector<XalStrPair> btbl, XalIntMap cmap, int64_t clen, std::string obj_id) {
  if (al_list_empty(btbl)) {
    return nullptr;
  } else {
    const auto e = al_head(btbl);
    const auto e1 = xal_check_btbl_field_bounds(al_head(e), cmap, clen, int64_t{16}, obj_id, "BTBL");
    if (al_truthy(e1)) {
      return e1;
    } else {
      const auto e2 = xal_check_btbl_field_bounds(al_tail(e), cmap, clen, int64_t{1}, obj_id, "BTBL");
      if (al_truthy(e2)) {
        return e2;
      } else {
        return xal_check_btbl_bounds(al_tail(btbl), cmap, clen, obj_id);
      }
    }
  }
}

/// Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives.
[[nodiscard]] AlVal xal_parse_uniq_args(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(b0(b1)),
    al_values(nullptr, int64_t{0}, nullptr),
    [&]() -> AlVal {
      const auto [um, ok] = xal_parse_u60_slice(s, b0, b1);
      const auto nm = xal_unesc_slice(s, a0, a1);
      if (al_truthy(ok) && al_truthy(nm)) {
        return al_values(nm, um, true);
      } else {
        return al_values(nullptr, int64_t{0}, nullptr);
      }
    }()
  );
}

/// Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives.
[[nodiscard]] AlVal xal_parse_flag_arg(std::string s, int64_t p0, int64_t end) {
  return xal_with_toks(
    s,
    p0,
    end,
    a0(a1)(),
    al_values(nullptr, nullptr),
    [&]() -> AlVal {
      const auto [v, ok] = xal_parse_int_slice(s, a0, a1);
      if (al_truthy(ok) && ((v == int64_t{0}) || (v == int64_t{1}))) {
        return al_values((v == int64_t{1}), true);
      } else {
        return al_values(nullptr, nullptr);
      }
    }()
  );
}

/// Parse state vec (30 slots):
///  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
///  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
/// 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
/// 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
/// 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
/// 27:btbl 28:user-text-end 29:seen-ute
/// Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
[[nodiscard]] AlVal xal_check_defs_bounds(std::vector<XalStrIntPair> defs, int64_t sec_len, bool disallow_empty, std::string kind, std::string obj_id) {
  if (al_list_empty(defs)) {
    return nullptr;
  } else {
    const auto d = al_head(defs);
    const auto sym = al_head(d);
    const auto off = al_tail(d);
    if ((off < int64_t{0}) ||
      (off > sec_len) ||
      (off >= int64_t{536870912}) ||
      (disallow_empty && (sec_len == int64_t{0}))) {
      return al_cat("Object ", obj_id, ": ", kind, " ", sym, " offset ", al_str(off), " out of range");
    } else {
      return xal_check_defs_bounds(al_tail(defs), sec_len, disallow_empty, kind, obj_id);
    }
  }
}

/// Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound).
[[nodiscard]] AlVal xal_check_rels_bounds(std::vector<XalIntStrPair> rels, int64_t sec_len, bool is_a64, bool is_cdata, std::string obj_id) {
  if (al_list_empty(rels)) {
    return nullptr;
  } else {
    const auto r = al_head(rels);
    const auto raw = al_head(r);
    const auto kind = al_if((is_a64 && (!is_cdata)), [&]() { return al_shr(raw, int64_t{29}); }, [&]() { return int64_t{0}; });
    const auto off = al_if((is_a64 && (!is_cdata)), [&]() { return (raw & int64_t{536870911}); }, [&]() { return raw; });
    const auto need = [&]() -> AlVal {
      if (is_cdata) {
        return int64_t{8};
      } else if (is_a64 && (kind >= int64_t{2})) {
        return int64_t{8};
      } else {
        return int64_t{4};
      }
    }();
    const auto tag = [&]() -> AlVal {
      if (is_cdata) {
        return "CDATA_REL64";
      } else if (is_a64) {
        return "TEXT_REL_A64";
      } else {
        return "TEXT_REL32";
      }
    }();
    if ((off < int64_t{0}) || (al_fx_add(off, need) > sec_len)) {
      return al_cat("Object ", obj_id, ": ", tag, " offset out of range");
    } else {
      return xal_check_rels_bounds(al_tail(rels), sec_len, is_a64, is_cdata, obj_id);
    }
  }
}

/// Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xao1_finish(std::vector<AlVal> st, bool saw_end) {
  const auto obj_id = al_at_c<0>(st);
  const auto init_sym = al_at_c<1>(st);
  const auto tlen = al_at_c<2>(st);
  const auto tb = al_at_c<3>(st);
  const auto glen = al_at_c<6>(st);
  const auto gb = al_at_c<7>(st);
  const auto mlen = al_at_c<9>(st);
  const auto mb = al_at_c<10>(st);
  const auto clen = al_at_c<12>(st);
  const auto cb = al_at_c<13>(st);
  const auto is_a64 = al_at_c<23>(st);
  const auto saw_a64_rel = al_at_c<24>(st);
  const auto saw_x64_rel = al_at_c<25>(st);
  const auto tdefs = al_reverse(al_at_c<4>(st));
  const auto trels = al_reverse(al_at_c<5>(st));
  const auto gdefs = al_reverse(al_at_c<8>(st));
  const auto mdefs = al_reverse(al_at_c<11>(st));
  const auto cdefs = al_reverse(al_at_c<14>(st));
  const auto crels = al_reverse(al_at_c<15>(st));
  const auto exps = al_reverse(al_at_c<16>(st));
  const auto btbl = al_reverse(al_at_c<27>(st));
  const auto ute = al_at_c<28>(st);
  const auto def_err = al_and(
    obj_id,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto cmap = al_if((al_is_null(exps) && al_is_null(btbl)), [&]() { return AlMap{}; }, [&]() { return xal_build_cdata_off_map(cdefs, {}); });
        return al_or(
          xal_check_defs_bounds(tdefs, al_len(tb), false, "TEXT_DEF", obj_id),
          [&]() -> AlVal {
            return al_or(
              xal_check_defs_bounds(gdefs, al_len(gb), true, "GDATA_DEF", obj_id),
              [&]() -> AlVal {
                return al_or(
                  xal_check_defs_bounds(mdefs, al_len(mb), true, "MDATA_DEF", obj_id),
                  [&]() -> AlVal {
                    return al_or(
                      xal_check_defs_bounds(cdefs, al_len(cb), true, "CDATA_DEF", obj_id),
                      [&]() -> AlVal {
                        return al_or(
                          xal_check_exports_bounds(exps, cmap, al_len(cb), obj_id),
                          [&]() -> AlVal {
                            return al_or(
                              xal_check_btbl_bounds(btbl, cmap, al_len(cb), obj_id),
                              [&]() -> AlVal {
                                return al_or(
                                  xal_check_rels_bounds(trels, al_len(tb), al_truthy(is_a64), false, obj_id),
                                  [&]() -> AlVal {
                                    return xal_check_rels_bounds(crels, al_len(cb), al_truthy(is_a64), true, obj_id);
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
      }();
    }
  );
  if (al_is_null(obj_id)) {
    return std::make_tuple(nullptr, "Missing XAO1 header");
  } else if (al_is_null(saw_end)) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": missing END directive"));
  } else if ((al_len(tb) > int64_t{268435456}) ||
    (al_len(gb) > int64_t{268435456}) ||
    (al_len(mb) > int64_t{268435456}) ||
    (al_len(cb) > int64_t{268435456})) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": section exceeds 256 MiB limit"));
  } else if ((tlen >= int64_t{0}) && (!(al_len(tb) == tlen))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": TEXT_LEN mismatch"));
  } else if (al_truthy(is_a64) && (!((al_len(tb) & int64_t{3}) == int64_t{0}))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": malformed AArch64 .text length (not a multiple of 4)"));
  } else if ((!al_is_null(ute)) &&
    ((ute < int64_t{0}) ||
      (ute > al_len(tb)) ||
      (al_truthy(is_a64) && (!((ute & int64_t{3}) == int64_t{0}))))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": malformed USER_TEXT_END"));
  } else if (al_truthy(is_a64) && al_truthy(saw_x64_rel)) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": TEXT_REL32 not valid in ARCH aarch64 object"));
  } else if ((!al_truthy(is_a64)) && al_truthy(saw_a64_rel)) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": AArch64 text relocations require ARCH aarch64"));
  } else if ((glen >= int64_t{0}) && (!(al_len(gb) == glen))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": GDATA_LEN mismatch"));
  } else if ((mlen >= int64_t{0}) && (!(al_len(mb) == mlen))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": MDATA_LEN mismatch"));
  } else if ((clen >= int64_t{0}) && (!(al_len(cb) == clen))) {
    return std::make_tuple(nullptr, al_cat("Object ", obj_id, ": CDATA_LEN mismatch"));
  } else if (al_truthy(def_err)) {
    return std::make_tuple(nullptr, def_err);
  } else {
    const auto obj0 = xal_build_obj_full(
      obj_id,
      init_sym,
      false,
      tb,
      tdefs,
      trels,
      gb,
      gdefs,
      mb,
      mdefs,
      cb,
      cdefs,
      crels,
      exps,
      al_truthy(is_a64),
      btbl,
      ute
    );
    const auto obj1 = al_put(al_put(al_put(al_put(al_put(al_put(obj0, int64_t{16}, xal_pack_u64_map(al_at_c<17>(st))), int64_t{17}, xal_pack_u64_map(al_at_c<18>(st))), int64_t{18}, xal_pack_u64_map(al_at_c<19>(st))), int64_t{19}, xal_pack_u64_map(al_at_c<20>(st))), int64_t{20}, al_at_c<21>(st)), int64_t{21}, al_at_c<22>(st));
    return std::make_tuple(al_put(al_put(obj1, int64_t{25}, xal_pack_u64_map(al_at_c<30>(st))), int64_t{26}, xal_pack_u64_map(al_at_c<31>(st))), nullptr);
  }
}

/// Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB].
[[nodiscard]] bool xal_xao1_sec_len_ok(int64_t v, bool ok) {
  return (ok && (v >= int64_t{0}) && (v <= int64_t{268435456}));
}

/// Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_parse_a64_rel_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t kind, std::string tag) {
  const auto [off, sym, ok] = xal_parse_rel_args(text, r0, l1);
  if (al_truthy(ok) &&
    (off >= int64_t{0}) &&
    (off < int64_t{536870912}) &&
    ((kind == int64_t{3}) || ((off & int64_t{3}) == int64_t{0}))) {
    const auto packed = (al_shl(kind, int64_t{29}) | off);
    const auto st1 = al_put(st, int64_t{5}, al_cons(al_cons(packed, sym), al_at_c<5>(st)));
    return std::make_tuple(al_put(st1, int64_t{24}, true), nullptr, nullptr);
  } else {
    return std::make_tuple(nullptr, nullptr, al_cat("Line ", al_str(lineno), ": malformed ", tag));
  }
}

/// Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_bad(int64_t lineno, std::string msg) {
  return std::make_tuple(nullptr, nullptr, al_cat("Line ", al_str(lineno), ": ", msg));
}

/// Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_def_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag) {
  const auto [sym, off, ok] = xal_parse_def_args(text, r0, l1);
  if (al_truthy(ok)) {
    return std::make_tuple(al_put(st, slot, al_cons(al_cons(sym, off), al_at(st, slot))), nullptr, nullptr);
  } else {
    return xal_xao1_bad(lineno, al_cat("malformed ", tag));
  }
}

/// Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_rel_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag) {
  const auto [off, sym, ok] = xal_parse_rel_args(text, r0, l1);
  if (al_truthy(ok) && (off >= int64_t{0}) && (off <= int64_t{268435456})) {
    return std::make_tuple(al_put(st, slot, al_cons(al_cons(off, sym), al_at(st, slot))), nullptr, nullptr);
  } else {
    return xal_xao1_bad(lineno, al_cat("malformed ", tag));
  }
}

/// Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_mask_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag, bool skip_zero, bool cap_chk) {
  const auto [nm, m, ok] = xal_parse_uniq_args(text, r0, l1);
  if (!(al_truthy(ok) && ((!cap_chk) || xal_cchk_mask_valid_p(m)))) {
    return xal_xao1_bad(lineno, al_cat("malformed ", tag));
  } else if (skip_zero && (!(m > int64_t{0}))) {
    return std::make_tuple(st, nullptr, nullptr);
  } else {
    return std::make_tuple(al_put(st, slot, al_put(al_at(st, slot), al_string_downcase(nm), m)), nullptr, nullptr);
  }
}

/// Parse a `<TAG> 0|1` boolean flag line into slot.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_flag_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag) {
  const auto [flg, ok] = xal_parse_flag_arg(text, r0, l1);
  if (al_truthy(ok)) {
    return std::make_tuple(al_put(st, slot, flg), nullptr, nullptr);
  } else {
    return xal_xao1_bad(lineno, al_cat("malformed ", tag));
  }
}

/// Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_len_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag) {
  const auto [v, ok] = xal_parse_int_slice(text, r0, l1);
  if (xal_xao1_sec_len_ok(v, al_truthy(ok))) {
    return std::make_tuple(al_put(st, slot, v), nullptr, nullptr);
  } else {
    return xal_xao1_bad(lineno, al_cat("bad ", tag));
  }
}

/// Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_hex_line(std::string text, int64_t r0, int64_t l1, int64_t lineno, std::vector<AlVal> st, int64_t slot, std::string tag) {
  if (al_fx_sub(l1, r0) > int64_t{536870912}) {
    return xal_xao1_bad(lineno, al_cat(tag, " exceeds 256 MiB limit"));
  } else {
    const auto [b, err] = xal_hex_decode(text, r0, l1);
    if (al_truthy(err)) {
      return xal_xao1_bad(lineno, err);
    } else {
      return std::make_tuple(al_put(st, slot, b), nullptr, nullptr);
    }
  }
}

/// Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_one_tok(std::string text, int64_t r0, int64_t l1, std::string tag) {
  const auto [a0, a1] = xal_next_tok(text, r0, l1);
  if (a0 < int64_t{0}) {
    return std::make_tuple(a0, a1, al_cat("missing ", tag, " value"));
  } else if (xal_skip_ws_l(text, a1, l1) >= l1) {
    return std::make_tuple(a0, a1, nullptr);
  } else {
    return std::make_tuple(a0, a1, al_cat("malformed ", tag));
  }
}

/// Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xao1_line(std::string text, int64_t l0, int64_t l1, int64_t lineno, std::vector<AlVal> st) {
  const auto [k0, k1] = xal_next_tok(text, l0, l1);
  const auto tag = al_sub(text, k0, k1);
  const auto r0 = xal_skip_ws_l(text, k1, l1);
  if (al_equal(tag, "TEXT_REL32")) {
    const auto [st2, done, err] = xal_xao1_rel_line(text, r0, l1, lineno, st, int64_t{5}, tag);
    return std::make_tuple(al_if(al_truthy(err), [&]() { return nullptr; }, [&]() { return al_put(st2, int64_t{25}, true); }), done, err);
  } else if (al_equal(tag, "TEXT_REL_A64_CALL26")) {
    return xal_parse_a64_rel_line(text, r0, l1, lineno, st, int64_t{0}, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_JUMP26")) {
    return xal_parse_a64_rel_line(text, r0, l1, lineno, st, int64_t{1}, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_ADR21")) {
    return xal_parse_a64_rel_line(text, r0, l1, lineno, st, int64_t{2}, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_ABS64")) {
    return xal_parse_a64_rel_line(text, r0, l1, lineno, st, int64_t{3}, tag);
  } else if (al_equal(tag, "ARCH")) {
    if (al_truthy(al_at_c<26>(st))) {
      return xal_xao1_bad(lineno, "Duplicate ARCH directive in XAO1");
    } else {
      const auto [a0, a1, terr] = xal_xao1_one_tok(text, r0, l1, tag);
      const auto arch = al_if(al_truthy(terr), [&]() { return ""; }, [&]() { return al_sub(text, a0, a1); });
      const auto st1 = al_put(st, int64_t{26}, true);
      if (al_truthy(terr)) {
        return xal_xao1_bad(lineno, terr);
      } else if (al_equal(arch, "aarch64")) {
        return std::make_tuple(al_put(st1, int64_t{23}, true), nullptr, nullptr);
      } else if (al_equal(arch, "x86_64")) {
        return std::make_tuple(al_put(st1, int64_t{23}, nullptr), nullptr, nullptr);
      } else {
        return xal_xao1_bad(lineno, al_cat("unknown ARCH ", arch));
      }
    }
  } else if (al_equal(tag, "TEXT_DEF")) {
    return xal_xao1_def_line(text, r0, l1, lineno, st, int64_t{4}, tag);
  } else if (al_equal(tag, "CDATA_DEF")) {
    return xal_xao1_def_line(text, r0, l1, lineno, st, int64_t{14}, tag);
  } else if (al_equal(tag, "CDATA_REL64")) {
    return xal_xao1_rel_line(text, r0, l1, lineno, st, int64_t{15}, tag);
  } else if (al_equal(tag, "GDATA_DEF")) {
    return xal_xao1_def_line(text, r0, l1, lineno, st, int64_t{8}, tag);
  } else if (al_equal(tag, "MDATA_DEF")) {
    return xal_xao1_def_line(text, r0, l1, lineno, st, int64_t{11}, tag);
  } else if (al_equal(tag, "EXPORT")) {
    const auto [exp_, ok] = xal_parse_exp_args(text, r0, l1);
    if (al_truthy(ok)) {
      return std::make_tuple(al_put(st, int64_t{16}, al_cons(exp_, al_at_c<16>(st))), nullptr, nullptr);
    } else {
      return xal_xao1_bad(lineno, "malformed EXPORT");
    }
  } else if (al_equal(tag, "BTBL")) {
    const auto [bt, ok] = xal_parse_btbl_args(text, r0, l1);
    if (al_truthy(ok)) {
      return std::make_tuple(al_put(st, int64_t{27}, al_cons(bt, al_at_c<27>(st))), nullptr, nullptr);
    } else {
      return xal_xao1_bad(lineno, "malformed BTBL");
    }
  } else if (al_equal(tag, "USER_TEXT_END")) {
    if (al_truthy(al_at_c<29>(st))) {
      return xal_xao1_bad(lineno, "Duplicate USER_TEXT_END directive in XAO1");
    } else {
      const auto [a0, a1, terr] = xal_xao1_one_tok(text, r0, l1, tag);
      if (al_truthy(terr)) {
        return xal_xao1_bad(lineno, terr);
      } else {
        const auto [v, ok] = xal_parse_int_slice(text, a0, a1);
        if (xal_xao1_sec_len_ok(v, al_truthy(ok))) {
          return std::make_tuple(al_put(al_put(st, int64_t{28}, v), int64_t{29}, true), nullptr, nullptr);
        } else {
          return xal_xao1_bad(lineno, "bad USER_TEXT_END");
        }
      }
    }
  } else if (al_equal(tag, "UNIQ_EXPORT")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{17}, tag, true, false);
  } else if (al_equal(tag, "UNIQ_CHECKED")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{18}, tag, false, false);
  } else if (al_equal(tag, "UNIQ_BORROW")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{30}, tag, true, false);
  } else if (al_equal(tag, "UNIQ_BORROW_CHECKED")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{31}, tag, false, false);
  } else if (al_equal(tag, "CAP_EXPORT")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{19}, tag, true, false);
  } else if (al_equal(tag, "CAP_CHECKED")) {
    return xal_xao1_mask_line(text, r0, l1, lineno, st, int64_t{20}, tag, false, true);
  } else if (al_equal(tag, "EFF_ESCAPE")) {
    return xal_xao1_flag_line(text, r0, l1, lineno, st, int64_t{21}, tag);
  } else if (al_equal(tag, "PURE_IND_CALL")) {
    return xal_xao1_flag_line(text, r0, l1, lineno, st, int64_t{22}, tag);
  } else if (al_equal(tag, "END")) {
    return std::make_tuple(st, true, nullptr);
  } else if (al_equal(tag, "XAO1")) {
    if (!al_is_null(al_at_c<0>(st))) {
      return xal_xao1_bad(lineno, "Duplicate XAO1 directive");
    } else if (r0 >= l1) {
      return xal_xao1_bad(lineno, "XAO1 missing obj_id");
    } else {
      return std::make_tuple(al_put(st, int64_t{0}, al_sub(text, r0, l1)), nullptr, nullptr);
    }
  } else if (al_equal(tag, "INIT")) {
    const auto v = al_if((r0 >= l1), [&]() { return ""; }, [&]() { return al_sub(text, r0, l1); });
    return std::make_tuple(al_put(st, int64_t{1}, al_if((al_equal(v, "") || al_equal(v, "NONE")), [&]() { return nullptr; }, [&]() { return v; })), nullptr, nullptr);
  } else if (al_equal(tag, "TEXT_LEN")) {
    return xal_xao1_len_line(text, r0, l1, lineno, st, int64_t{2}, tag);
  } else if (al_equal(tag, "TEXT_HEX")) {
    return xal_xao1_hex_line(text, r0, l1, lineno, st, int64_t{3}, tag);
  } else if (al_equal(tag, "GDATA_LEN")) {
    return xal_xao1_len_line(text, r0, l1, lineno, st, int64_t{6}, tag);
  } else if (al_equal(tag, "GDATA_HEX")) {
    return xal_xao1_hex_line(text, r0, l1, lineno, st, int64_t{7}, tag);
  } else if (al_equal(tag, "MDATA_LEN")) {
    return xal_xao1_len_line(text, r0, l1, lineno, st, int64_t{9}, tag);
  } else if (al_equal(tag, "MDATA_HEX")) {
    return xal_xao1_hex_line(text, r0, l1, lineno, st, int64_t{10}, tag);
  } else if (al_equal(tag, "CDATA_LEN")) {
    return xal_xao1_len_line(text, r0, l1, lineno, st, int64_t{12}, tag);
  } else if (al_equal(tag, "CDATA_HEX")) {
    return xal_xao1_hex_line(text, r0, l1, lineno, st, int64_t{13}, tag);
  } else {
    return xal_xao1_bad(lineno, al_cat("unknown XAO1 directive ", tag));
  }
}

/// Stream through XAO1 text line by line without copying lines until END or EOF.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_xao1_loop(std::string text, int64_t pos, int64_t n, int64_t lineno, std::vector<AlVal> st) {
  if (pos >= n) {
    return xal_xao1_finish(st, false);
  } else {
    const auto nl = al_bytes_find_byte(text, pos, int64_t{10});
    const auto raw_end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
    const auto l0 = xal_skip_ws_l(text, pos, raw_end);
    const auto l1 = xal_trim_ws_r(text, l0, raw_end);
    if (l0 >= l1) {
      return xal_parse_xao1_loop(text, nxt, n, al_fx_add(lineno, int64_t{1}), st);
    } else {
      const auto [st2, done, err] = xal_xao1_line(text, l0, l1, lineno, st);
      if (al_truthy(err)) {
        return std::make_tuple(nullptr, err);
      } else if (al_truthy(done)) {
        return xal_xao1_finish(st2, true);
      } else {
        return xal_parse_xao1_loop(text, nxt, n, al_fx_add(lineno, int64_t{1}), st2);
      }
    }
  }
}

/// Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_parse_xao1(std::string text) {
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto [obj, err] = xal_parse_xao1_loop(
      text,
      int64_t{0},
      al_len(text),
      int64_t{1},
      std::vector<AlVal>{
        nullptr,
        nullptr,
        int64_t{-1},
        "",
        nullptr,
        nullptr,
        int64_t{-1},
        "",
        nullptr,
        int64_t{-1},
        "",
        nullptr,
        int64_t{-1},
        "",
        nullptr,
        nullptr,
        nullptr,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        AlMap{},
        AlMap{},
      }
    );
    return std::vector<AlVal>{obj, err};
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r));
}

/// Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64).
[[nodiscard]] bool xal_macho_arm64_valid_p(std::string bs) {
  return (al_is_str(bs) &&
    (al_len(bs) >= int64_t{32}) &&
    (al_at_c<0>(bs) == int64_t{207}) &&
    (al_at_c<1>(bs) == int64_t{250}) &&
    (al_at_c<2>(bs) == int64_t{237}) &&
    (al_at_c<3>(bs) == int64_t{254}) &&
    (al_at_c<4>(bs) == int64_t{12}) &&
    (al_at_c<5>(bs) == int64_t{0}) &&
    (al_at_c<6>(bs) == int64_t{0}) &&
    (al_at_c<7>(bs) == int64_t{1}) &&
    (al_at_c<12>(bs) == int64_t{1}) &&
    (al_at_c<13>(bs) == int64_t{0}) &&
    (al_at_c<14>(bs) == int64_t{0}) &&
    (al_at_c<15>(bs) == int64_t{0}));
}

/// Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`.
// local
[[nodiscard]] int64_t xal_u32_le(std::string bs, int64_t off) {
  return (al_at(bs, off) | (al_shl(al_at(bs, al_fx_add(off, int64_t{1})), int64_t{8}) | (al_shl(al_at(bs, al_fx_add(off, int64_t{2})), int64_t{16}) | al_shl(al_at(bs, al_fx_add(off, int64_t{3})), int64_t{24}))));
}

/// Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes.
// local
[[nodiscard]] std::string xal_put_u32_le(int64_t v) {
  return al_bytes_concat(al_list(
    al_bytes_byte((v & int64_t{255})),
    al_bytes_byte((al_shr(v, int64_t{8}) & int64_t{255})),
    al_bytes_byte((al_shr(v, int64_t{16}) & int64_t{255})),
    al_bytes_byte((al_shr(v, int64_t{24}) & int64_t{255}))
  ));
}

/// Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil.
// local
[[nodiscard]] AlVal xal_macho_find_symtab(std::string bs, int64_t off, int64_t rem, int64_t n) {
  if ((rem <= int64_t{0}) || (al_fx_add(off, int64_t{8}) > n)) {
    return nullptr;
  } else {
    const auto cmd = xal_u32_le(bs, off);
    const auto csz = xal_u32_le(bs, al_fx_add(off, int64_t{4}));
    if (csz < int64_t{8}) {
      return nullptr;
    } else if ((cmd == int64_t{2}) && (csz >= int64_t{24}) && (al_fx_add(off, int64_t{24}) <= n)) {
      return std::vector<AlVal>{
        xal_u32_le(bs, al_fx_add(off, int64_t{8})),
        xal_u32_le(bs, al_fx_add(off, int64_t{12})),
        xal_u32_le(bs, al_fx_add(off, int64_t{16})),
        xal_u32_le(bs, al_fx_add(off, int64_t{20})),
      };
    } else {
      return xal_macho_find_symtab(bs, al_fx_add(off, csz), al_fx_sub(rem, int64_t{1}), n);
    }
  }
}

/// Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
/// deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
// local
[[nodiscard]] XalStrList xal_macho_collect_ext_syms(std::string bs, int64_t symoff, int64_t i, int64_t nsyms, int64_t stroff, int64_t strlim, int64_t n, std::unordered_map<int64_t, bool> seen, int64_t rem, XalStrList acc) {
  if ((i >= nsyms) || (rem <= int64_t{0})) {
    return acc;
  } else {
    const auto eoff = al_fx_add(symoff, al_fx_mul(i, int64_t{16}));
    if (al_fx_add(eoff, int64_t{16}) > n) {
      return acc;
    } else {
      const auto strx = xal_u32_le(bs, eoff);
      const auto ntype = al_at(bs, al_fx_add(eoff, int64_t{4}));
      if ((ntype == int64_t{15}) &&
        (strx > int64_t{0}) &&
        (!(al_has(seen, strx))) &&
        (al_fx_add(stroff, strx) < strlim)) {
        const auto s0 = al_fx_add(stroff, strx);
        const auto nul = bytes_find_byte_in(bs, s0, strlim, int64_t{0});
        const auto s1 = al_if((nul >= s0), [&]() { return nul; }, [&]() { return strlim; });
        const auto slen = al_fx_sub(s1, s0);
        if ((slen <= int64_t{0}) || (slen > rem)) {
          return xal_macho_collect_ext_syms(
            bs,
            symoff,
            al_fx_add(i, int64_t{1}),
            nsyms,
            stroff,
            strlim,
            n,
            al_put(seen, strx, true),
            ((slen > rem) ? int64_t{0} : rem),
            acc
          );
        } else {
          return xal_macho_collect_ext_syms(
            bs,
            symoff,
            al_fx_add(i, int64_t{1}),
            nsyms,
            stroff,
            strlim,
            n,
            al_put(seen, strx, true),
            al_fx_sub(rem, slen),
            al_cons(al_sub(bs, s0, s1), acc)
          );
        }
      } else {
        return xal_macho_collect_ext_syms(
          bs,
          symoff,
          al_fx_add(i, int64_t{1}),
          nsyms,
          stroff,
          strlim,
          n,
          seen,
          rem,
          acc
        );
      }
    }
  }
}

/// Tail-recursively deduplicate adjacent repeats from an already-sorted string list.
// local
[[nodiscard]] XalStrList xal_dedup_sorted_strs(XalStrList xs, AlVal prev, XalStrList acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_str(prev) && al_equal(x, prev)) {
      return xal_dedup_sorted_strs(al_tail(xs), prev, acc);
    } else {
      return xal_dedup_sorted_strs(al_tail(xs), x, al_cons(x, acc));
    }
  }
}

/// Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N).
// local
[[nodiscard]] XalStrList xal_macho_ext_syms(std::string bs) {
  const auto n = al_len(bs);
  const auto ncmds = al_if((n >= int64_t{32}), [&]() { return xal_u32_le(bs, int64_t{16}); }, [&]() { return int64_t{0}; });
  const auto st = xal_macho_find_symtab(bs, int64_t{32}, ncmds, n);
  if (al_is_null(st)) {
    return {};
  } else {
    const auto stroff = al_at_c<2>(st);
    const auto strsize = al_at_c<3>(st);
    const auto strlim = [&]() -> AlVal {
      if ((stroff < int64_t{0}) || (stroff > n)) {
        return n;
      } else {
        const auto e = al_fx_add(stroff, strsize);
        if (e < n) {
          return e;
        } else {
          return n;
        }
      }
    }();
    return xal_dedup_sorted_strs(
      xal_sort_str_list(
        xal_macho_collect_ext_syms(
          bs,
          al_at_c<0>(st),
          int64_t{0},
          al_at_c<1>(st),
          stroff,
          strlim,
          n,
          {},
          al_fx_add(al_fx_mul(n, int64_t{2}), int64_t{65536}),
          {}
        )
      ),
      nullptr,
      {}
    );
  }
}

/// Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers.
// local
[[nodiscard]] std::string xal_ar_pad_right(std::string s, int64_t w) {
  const auto n = al_len(s);
  if (n >= w) {
    return al_sub(s, int64_t{0}, w);
  } else {
    return xal_ar_pad_right(al_cat(s, " "), w);
  }
}

/// Encode one BSD `ar` member header + payload (with even-byte padding).
// local
[[nodiscard]] std::string xal_ar_member(std::string name, std::string mode, std::string payload) {
  const auto sz = al_len(payload);
  const auto hdr = al_bytes_concat(al_list(
    xal_ar_pad_right(name, int64_t{16}),
    xal_ar_pad_right("0", int64_t{12}),
    xal_ar_pad_right("0", int64_t{6}),
    xal_ar_pad_right("0", int64_t{6}),
    xal_ar_pad_right(mode, int64_t{8}),
    xal_ar_pad_right(al_str(sz), int64_t{10}),
    "`\n"
  ));
  const auto pad = (((sz & int64_t{1}) == int64_t{1}) ? "\n" : "");
  return al_bytes_concat(al_list(hdr, payload, pad));
}

/// Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_symdef_build_loop(XalStrList syms, int64_t member_off, int64_t strx, XalStrList rl_acc, XalStrList st_acc) {
  if (al_list_empty(syms)) {
    return std::make_tuple(al_bytes_concat(al_reverse(rl_acc)), al_bytes_concat(al_reverse(st_acc)), strx);
  } else {
    const auto s = al_head(syms);
    const auto entry = al_bytes_concat(al_list(xal_put_u32_le(strx), xal_put_u32_le(member_off)));
    const auto s_nul = al_cat(s, al_bytes_byte(int64_t{0}));
    return xal_symdef_build_loop(
      al_tail(syms),
      member_off,
      al_fx_add(strx, al_len(s_nul)),
      al_cons(entry, rl_acc),
      al_cons(s_nul, st_acc)
    );
  }
}

/// Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names.
// local
[[nodiscard]] std::string xal_nul_pad(int64_t k, XalStrList acc) {
  if (k <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xal_nul_pad(al_fx_sub(k, int64_t{1}), al_cons(al_bytes_byte(int64_t{0}), acc));
  }
}

/// Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
/// and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
// local
[[nodiscard]] std::string xal_bsd_ar_pack(std::string obj_name, std::string obj_bytes) {
  const auto syms = xal_macho_ext_syms(obj_bytes);
  const auto nsyms = al_len(syms);
  const auto rl_bytes = al_fx_mul(nsyms, int64_t{8});
  const auto st_raw_len = xal_symdef_strtab_len(syms, int64_t{0});
  const auto st_pad = (al_fx_sub(int64_t{8}, (st_raw_len & int64_t{7})) & int64_t{7});
  const auto st_len = al_fx_add(st_raw_len, st_pad);
  const auto toc_body_len = al_fx_add(int64_t{20}, al_fx_add(int64_t{4}, al_fx_add(rl_bytes, al_fx_add(int64_t{4}, st_len))));
  const auto obj_off = al_fx_add(int64_t{68}, toc_body_len);
  const auto name_len = al_len(obj_name);
  const auto name_min = al_fx_add(name_len, int64_t{1});
  const auto ext_name_len = al_fx_add(name_min, (al_fx_sub(int64_t{4}, (name_min & int64_t{7})) & int64_t{7}));
  const auto ext_name_bytes = al_cat(obj_name, xal_nul_pad(al_fx_sub(ext_name_len, name_len), {}));
  const auto [rl_blob, st_blob, _sl] = xal_symdef_build_loop(syms, obj_off, int64_t{0}, {}, {});
  const auto toc_name = al_cat("__.SYMDEF SORTED", xal_nul_pad(int64_t{4}, {}));
  const auto toc_body = al_bytes_concat(al_list(
    toc_name,
    xal_put_u32_le(rl_bytes),
    rl_blob,
    xal_put_u32_le(st_len),
    st_blob,
    xal_nul_pad(st_pad, {})
  ));
  const auto m1 = xal_ar_member("#1/20", "0", toc_body);
  const auto m2 = xal_ar_member(
    al_cat("#1/", al_str(ext_name_len)),
    "100644",
    al_cat(ext_name_bytes, obj_bytes)
  );
  return al_bytes_concat(al_list("!<arch>\n", m1, m2));
}

/// Sum exact NUL-terminated string table bytes across `syms`.
// local
[[nodiscard]] int64_t xal_symdef_strtab_len(XalStrList syms, int64_t acc) {
  if (al_list_empty(syms)) {
    return acc;
  } else {
    return xal_symdef_strtab_len(
      al_tail(syms),
      al_fx_add(acc, al_fx_add(al_len(al_head(syms)), int64_t{1}))
    );
  }
}

/// Extract `(mod-names . import-names)` from top-level parsed forms of one source file.
// local
[[nodiscard]] std::pair<XalStrList, XalStrList> xal_macho_scan_forms(AlVal forms, XalStrList mods, XalStrList imps) {
  if (!al_is_pair(forms)) {
    return std::pair<XalStrList, XalStrList>{al_reverse(mods), al_reverse(imps)};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") && al_is_sym(al_head(al_tail(f)))) {
        const auto mn = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto sub_res = xal_macho_scan_forms(al_tail(al_tail(f)), {}, {});
        return xal_macho_scan_forms(
          al_tail(forms),
          al_cons(mn, mods),
          al_append(al_tail(sub_res), imps)
        );
      } else if (al_equal(hn, "import") && al_is_sym(al_head(al_tail(f)))) {
        return xal_macho_scan_forms(
          al_tail(forms),
          mods,
          al_cons(al_string_downcase(al_str(al_head(al_tail(f)))), imps)
        );
      } else {
        return xal_macho_scan_forms(al_tail(forms), mods, imps);
      }
    } else {
      return xal_macho_scan_forms(al_tail(forms), mods, imps);
    }
  }
}

/// Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering.
// local
[[nodiscard]] std::pair<XalStrList, XalStrList> xal_macho_file_meta(std::string src) {
  const auto pr = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
    return xal_macho_scan_forms(al_at_c<1>(pr), {}, {});
  } else {
    return std::pair<XalStrList, XalStrList>{nullptr, nullptr};
  }
}

/// Return true when `xs` is a proper list containing only strings.
// local
[[nodiscard]] bool xal_macho_str_list_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_str(al_head(xs))) {
    return xal_macho_str_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_macho_read_meta_cache(std::string path, std::string mkey) {
  const auto raw = xal_read_input(path);
  if (al_is_null(raw) ||
    (al_len(raw) < int64_t{74}) ||
    (!(al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "ALNMM1\n"))) ||
    (!(al_at(raw, int64_t{71}) == int64_t{10}))) {
    return nullptr;
  } else {
    const auto csum = al_sub(raw, int64_t{7}, int64_t{71});
    const auto payload = al_sub(raw, int64_t{72}, al_len(raw));
    const auto want = xal_sha256_hex(al_cat("ALNMM1-SUM\n", mkey, "\n", payload));
    if (!(al_equal(want, csum))) {
      return nullptr;
    } else {
      const auto pr = al_try_parse_lisp(payload);
      if (al_eq(al_at_c<0>(pr), al_sym("ok")) &&
        al_is_pair(al_at_c<1>(pr)) &&
        al_is_null(al_tail(al_at_c<1>(pr))) &&
        al_is_pair(al_head(al_at_c<1>(pr)))) {
        const auto rec = al_head(al_at_c<1>(pr));
        if (xal_macho_str_list_p(al_head(rec)) && xal_macho_str_list_p(al_tail(rec))) {
          return rec;
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600).
// local
// effects: (!io !fs !try)
[[nodiscard]] AlVal xal_macho_write_meta_cache(std::string path, std::string mkey, std::pair<XalStrList, XalStrList> meta) {
  const auto payload = al_format_sexp(meta);
  const auto csum = xal_sha256_hex(al_cat("ALNMM1-SUM\n", mkey, "\n", payload));
  const auto body = al_cat("ALNMM1\n", csum, "\n", payload);
  const auto tmp = al_cat(path, ".tmp.", al_str(al_sys_time_ns()));
  const auto wr = al_try([=]() -> AlVal {
    return al_and(
      bytes_write_file(body, tmp, int64_t{384}),
      [&]() -> AlVal {
        return sys_rename(tmp, path);
      }
    );
  });
  if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
    return nullptr;
  } else {
    (void)(al_try([=]() -> AlVal {
      return al_sys_unlink(tmp);
    }));
    return nullptr;
  }
}

/// Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses.
// local
// effects: (!io !fs !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_macho_load_metas_loop(int64_t idx, int64_t n, std::vector<AlVal> fvec, AlVal src_map, std::string comp_key, std::string cache_dir, std::vector<AlVal> metas_acc, std::unordered_map<std::string, int64_t> mod_owner, int64_t hits, int64_t misses) {
  if (idx >= n) {
    return std::make_tuple(al_vec_from_list(al_reverse(metas_acc)), mod_owner, hits, misses);
  } else {
    const auto fs = al_at(fvec, idx);
    const auto fpath = al_at_c<1>(fs);
    const auto fhash = al_at_c<4>(fs);
    const auto mkey = xal_hash16_multi(XalStrList{"macho-meta-v1", comp_key, fhash});
    const auto mpath = xal_path_join(cache_dir, al_cat("mmeta_", mkey, ".meta"));
    const auto hit = xal_macho_read_meta_cache(mpath, mkey);
    if (!al_is_null(hit)) {
      return xal_macho_load_metas_loop(
        al_fx_add(idx, int64_t{1}),
        n,
        fvec,
        src_map,
        comp_key,
        cache_dir,
        al_cons(hit, metas_acc),
        xal_macho_reg_mods(al_head(hit), idx, mod_owner),
        al_fx_add(hits, int64_t{1}),
        misses
      );
    } else {
      const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
      const auto src = al_or(
        cached,
        [&]() -> AlVal {
          return al_or(
            xal_read_matching_source(fpath, fhash),
            [&]() -> AlVal {
              return al_or(xal_read_input(fpath), [&]() -> AlVal { return ""; });
            }
          );
        }
      );
      const auto meta = xal_macho_file_meta(src);
      (void)(xal_macho_write_meta_cache(mpath, mkey, meta));
      return xal_macho_load_metas_loop(
        al_fx_add(idx, int64_t{1}),
        n,
        fvec,
        src_map,
        comp_key,
        cache_dir,
        al_cons(meta, metas_acc),
        xal_macho_reg_mods(al_head(meta), idx, mod_owner),
        hits,
        al_fx_add(misses, int64_t{1})
      );
    }
  }
}

/// Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`.
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_macho_reg_mods(XalStrList mnames, int64_t idx, std::unordered_map<std::string, int64_t> mod_owner) {
  if (al_list_empty(mnames)) {
    return mod_owner;
  } else {
    return xal_macho_reg_mods(al_tail(mnames), idx, al_put(mod_owner, al_head(mnames), idx));
  }
}

/// Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest).
// local
[[nodiscard]] std::vector<int64_t> xal_macho_imp_idxs(XalStrList imps, int64_t self_idx, std::unordered_map<std::string, int64_t> mod_owner, std::vector<int64_t> acc) {
  if (al_list_empty(imps)) {
    return al_reverse(acc);
  } else {
    const auto owner = al_get(mod_owner, al_head(imps));
    if ((!al_is_null(owner)) && (!(owner == self_idx))) {
      return xal_macho_imp_idxs(al_tail(imps), self_idx, mod_owner, al_cons(owner, acc));
    } else {
      return xal_macho_imp_idxs(al_tail(imps), self_idx, mod_owner, acc);
    }
  }
}

/// Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers.
// local
[[nodiscard]] std::pair<std::unordered_map<int64_t, bool>, std::vector<int64_t>> xal_macho_topo_dfs(std::vector<AlVal> stack, std::vector<AlVal> metas, std::unordered_map<std::string, int64_t> mod_owner, std::unordered_map<int64_t, bool> visiting, std::unordered_map<int64_t, bool> visited, std::vector<int64_t> order_rev) {
  if (al_list_empty(stack)) {
    return std::pair<std::unordered_map<int64_t, bool>, std::vector<int64_t>>{visited, order_rev};
  } else {
    const auto fr = al_head(stack);
    const auto rem = al_tail(stack);
    const auto tag = al_head(fr);
    const auto idx = al_tail(fr);
    if (al_eq(tag, al_sym("done"))) {
      return xal_macho_topo_dfs(
        rem,
        metas,
        mod_owner,
        al_del(visiting, idx),
        al_put(visited, idx, true),
        al_cons(idx, order_rev)
      );
    } else if (al_has(visited, idx) || al_has(visiting, idx)) {
      return xal_macho_topo_dfs(rem, metas, mod_owner, visiting, visited, order_rev);
    } else {
      const auto deps = xal_macho_imp_idxs(al_tail(al_at(metas, idx)), idx, mod_owner, {});
      const auto st1 = al_cons(al_cons(al_sym("done"), idx), rem);
      const auto st2 = xal_macho_push_visit(deps, st1);
      return xal_macho_topo_dfs(
        st2,
        metas,
        mod_owner,
        al_put(visiting, idx, true),
        visited,
        order_rev
      );
    }
  }
}

/// Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order.
// local
[[nodiscard]] std::vector<AlVal> xal_macho_push_visit(std::vector<int64_t> idxs, std::vector<AlVal> stack) {
  if (al_list_empty(idxs)) {
    return stack;
  } else {
    return xal_macho_push_visit(
      al_tail(idxs),
      al_cons(al_cons(al_sym("visit"), al_head(idxs)), stack)
    );
  }
}

/// Compute a complete topological ordering of manifest indices `0..n-1`.
// local
[[nodiscard]] std::vector<int64_t> xal_macho_topo_all(int64_t i, int64_t n, std::vector<AlVal> metas, std::unordered_map<std::string, int64_t> mod_owner, std::unordered_map<int64_t, bool> visited, std::vector<int64_t> order_rev) {
  if (i >= n) {
    return al_reverse(order_rev);
  } else if (al_has(visited, i)) {
    return xal_macho_topo_all(al_fx_add(i, int64_t{1}), n, metas, mod_owner, visited, order_rev);
  } else {
    const auto res = xal_macho_topo_dfs(
      std::vector<AlVal>{al_cons(al_sym("visit"), i)},
      metas,
      mod_owner,
      {},
      visited,
      order_rev
    );
    return xal_macho_topo_all(
      al_fx_add(i, int64_t{1}),
      n,
      metas,
      mod_owner,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`.
// local
[[nodiscard]] XalStrList xal_macho_idx_field(std::vector<int64_t> idxs, std::vector<AlVal> fvec, int64_t slot, XalStrList acc) {
  if (al_list_empty(idxs)) {
    return al_reverse(acc);
  } else {
    return xal_macho_idx_field(
      al_tail(idxs),
      fvec,
      slot,
      al_cons(al_at(al_at(fvec, al_head(idxs)), slot), acc)
    );
  }
}

/// Push repeated `flag val` pairs onto `acc` in original list order.
// local
[[nodiscard]] XalStrList xal_dbg_push_kv_loop(std::string flag, XalStrList xs, XalStrList acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xal_dbg_push_kv_loop(flag, al_tail(xs), al_cons(al_head(xs), al_cons(flag, acc)));
  }
}

/// Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order.
// local
[[nodiscard]] XalStrList xal_dbg_push_map_loop(std::vector<XalStrPair> ps, XalStrList acc) {
  if (al_list_empty(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xal_dbg_push_map_loop(
      al_tail(ps),
      al_cons(al_cat(al_head(p), "=", al_tail(p)), al_cons("--debug-map", acc))
    );
  }
}

/// Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off.
[[nodiscard]] XalStrList xal_dbg_obj_cli_flags(std::string tc_mode, std::string cwd, XalStrList dbg_srcs) {
  if (!al_truthy(xal_dbg_mode_p(tc_mode))) {
    return {};
  } else {
    const auto pmaps = xal_dbg_extract_maps(tc_mode, int64_t{0}, nullptr);
    const auto s_flags = xal_dbg_push_kv_loop("--debug-src", dbg_srcs, {});
    const auto m_flags = xal_dbg_push_map_loop(pmaps, {});
    return al_append(al_list("--debug-comp-dir", cwd), al_append(s_flags, m_flags));
  }
}

/// Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags.
// local
[[nodiscard]] XalStrList xal_macho_obj_argv(std::string comp_bin, std::string tc_mode, std::string in_flag, std::string in_val, std::string out_obj, std::string cwd, XalStrList dbg_srcs) {
  const auto b0 = al_list(
    comp_bin,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    "aarch64-apple-darwin",
    "--out-obj",
    out_obj
  );
  const auto b1 = al_if(al_truthy(xal_o2_mode_p(tc_mode)), [&]() { return al_append(b0, al_list("-O2")); }, [&]() { return al_append(b0, al_list("-O1")); });
  const auto b2 = [&]() -> AlVal {
    if (al_string_find(tc_mode, "strict", int64_t{0}) >= int64_t{0}) {
      return al_append(b1, al_list("--strict-types"));
    } else if (al_string_find(tc_mode, "notc", int64_t{0}) >= int64_t{0}) {
      return al_append(b1, al_list("--no-typecheck"));
    } else {
      return b1;
    }
  }();
  const auto b3 = al_if((al_string_find(tc_mode, "verify-ir", int64_t{0}) >= int64_t{0}), [&]() { return al_append(b2, al_list("--verify-ir")); }, [&]() { return b2; });
  const auto b4 = al_if((al_string_find(tc_mode, "+fp-contract=fast", int64_t{0}) >= int64_t{0}), [&]() { return al_append(b3, al_list("--fp-contract=fast")); }, [&]() { return b3; });
  const auto lse = xal_a64_lse_dd_flag(tc_mode);
  const auto dp = xal_a64_dp_dd_flag(tc_mode);
  const auto b5 = al_if(al_truthy(lse), [&]() { return al_append(b4, al_list(lse)); }, [&]() { return b4; });
  const auto b6 = al_if(al_truthy(dp), [&]() { return al_append(b5, al_list(dp)); }, [&]() { return b5; });
  const auto dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs);
  const auto b7 = al_if((!al_list_empty(dflags)), [&]() { return al_append(b6, dflags); }, [&]() { return b6; });
  return al_append(b7, al_list(in_flag, in_val));
}

/// Join manifest file paths with trailing newlines for temporary ordered compilation manifests.
// local
[[nodiscard]] XalStrList xal_macho_man_lines(XalStrList ps, XalStrList acc) {
  if (al_list_empty(ps)) {
    return al_reverse(acc);
  } else {
    return xal_macho_man_lines(al_tail(ps), al_cons(al_cat(al_head(ps), "\n"), acc));
  }
}

/// Encode a list of strings as a JSON array of quoted strings.
// local
[[nodiscard]] std::string xal_macho_json_arr(XalStrList xs, XalStrList acc) {
  if (al_list_empty(xs)) {
    return al_cat("[", al_bytes_concat(al_reverse(acc)), "]");
  } else {
    return xal_macho_json_arr(
      al_tail(xs),
      al_cons(al_cat((al_list_empty(acc) ? "" : ", "), xal_json_str(al_head(xs))), acc)
    );
  }
}

/// Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive.
// local
[[nodiscard]] std::string xal_macho_exe_out_path(std::string out_path) {
  const auto n = al_len(out_path);
  if ((n > int64_t{2}) && al_equal(al_sub(out_path, al_fx_sub(n, int64_t{2}), n), ".a")) {
    return al_sub(out_path, int64_t{0}, al_fx_sub(n, int64_t{2}));
  } else {
    return al_cat(out_path, ".out");
  }
}

/// Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command.
// local
[[nodiscard]] std::string xal_macho_link_plan_json(std::string out_path, std::string obj_path, int64_t parse_hits, int64_t parse_misses, bool obj_hit, bool dbg_p) {
  const auto exe_out = xal_macho_exe_out_path(out_path);
  const auto cmd = al_list("clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", exe_out);
  return al_bytes_concat(al_list(
    "{\n",
    "  \"target\": \"aarch64-apple-darwin\",\n",
    "  \"archive\": ",
    xal_json_str(out_path),
    ",\n",
    "  \"object\": ",
    xal_json_str(obj_path),
    ",\n",
    "  \"exe_out\": ",
    xal_json_str(exe_out),
    ",\n",
    "  \"link_cmd\": ",
    xal_macho_json_arr(cmd, {}),
    ",\n",
    "  \"mod_parse_hits\": ",
    al_str(parse_hits),
    ",\n",
    "  \"mod_parse_misses\": ",
    al_str(parse_misses),
    ",\n",
    "  \"obj_hit\": ",
    (obj_hit ? "true" : "false"),
    ",\n",
    "  \"debug\": ",
    (dbg_p ? "true" : "false"),
    "\n",
    "}\n"
  ));
}

/// True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly.
// local
// effects: (!exec !try)
[[nodiscard]] bool xal_host_darwin_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_exec(al_list("/usr/bin/uname", "-s"), "");
  });
  return (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    (al_head(al_at_c<1>(r)) == int64_t{0}) &&
    (al_string_find(al_head(al_tail(al_at_c<1>(r))), "Darwin", int64_t{0}) >= int64_t{0}));
}

/// Unlink every file path in `paths`, ignoring missing files.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xal_macho_unlink_list(XalStrList paths) {
  if (al_list_empty(paths)) {
    return nullptr;
  } else {
    (void)(al_try([=]() -> AlVal {
      return al_sys_unlink(al_head(paths));
    }));
    return xal_macho_unlink_list(al_tail(paths));
  }
}

/// Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache.
// local
// effects: (!fs !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_macho_stage_srcs(std::vector<int64_t> idxs, std::vector<AlVal> fvec, AlVal src_map, std::string stage_dir, int64_t out_i, XalStrList acc) {
  if (al_list_empty(idxs)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else {
    const auto midx = al_head(idxs);
    const auto fs = al_at(fvec, midx);
    const auto p = al_at_c<1>(fs);
    const auto fhash = al_at_c<4>(fs);
    const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, midx); }, [&]() { return nullptr; });
    const auto src = al_or(cached, [&]() -> AlVal { return xal_read_matching_source(p, fhash); });
    if (!al_is_str(src)) {
      return std::make_tuple(al_reverse(acc), al_cat("Source changed or unreadable during Mach-O staging: ", p));
    } else {
      const auto stem = xal_safe_stem(xal_strip_ext(xal_path_basename(p)), "mod");
      const auto sp = xal_path_join(stage_dir, al_cat("u", al_str(out_i), "_", stem, ".aln"));
      if (al_truthy(bytes_write_file(src, sp, int64_t{384}))) {
        return xal_macho_stage_srcs(
          al_tail(idxs),
          fvec,
          src_map,
          stage_dir,
          al_fx_add(out_i, int64_t{1}),
          al_cons(sp, acc)
        );
      } else {
        return std::make_tuple(al_reverse(acc), al_cat("Cannot write staged Mach-O source snapshot: ", sp));
      }
    }
  }
}

/// Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
/// and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_macho_ensure_obj(std::vector<int64_t> topo_idxs, std::vector<AlVal> fvec, XalStrList ordered_hashes, AlVal src_map, std::vector<AlVal> compiler, std::string tc_mode, std::string cache_dir) {
  const auto comp_key = al_at_c<1>(compiler);
  const auto dbg_p = xal_dbg_mode_p(tc_mode);
  const auto cwd = al_if(al_truthy(dbg_p), [&]() { return xal_dbg_cwd(); }, [&]() { return ""; });
  const auto abs_paths = al_if(al_truthy(dbg_p), [&]() { return xal_dbg_abs_paths(cwd, xal_macho_idx_field(topo_idxs, fvec, int64_t{1}, {}), nullptr); }, [&]() { return nullptr; });
  const auto dbg_srcs = al_if(al_truthy(dbg_p), [&]() { return al_reverse(abs_paths); }, [&]() { return nullptr; });
  const auto okey = al_if(al_truthy(dbg_p), [&]() { return xal_hash16_multi(al_cons("macho-obj-dbg-v1", al_cons(comp_key, al_cons("aarch64-apple-darwin", al_cons(tc_mode, al_cons(cwd, al_append(abs_paths, ordered_hashes))))))); }, [&]() { return xal_hash16_multi(al_cons("macho-obj-v2", al_cons(comp_key, al_cons("aarch64-apple-darwin", al_cons(tc_mode, ordered_hashes))))); });
  const auto obj_path = xal_path_join(cache_dir, al_cat("macho_", okey, ".o"));
  const auto sha_path = xal_path_join(cache_dir, al_cat("macho_", okey, ".sha256"));
  const auto c_obj = xal_read_input(obj_path);
  const auto c_sha = xal_read_input(sha_path);
  const auto hit_p = (al_is_str(c_obj) &&
    al_is_str(c_sha) &&
    xal_macho_arm64_valid_p(c_obj) &&
    al_equal(xal_sha256_hex(al_cat("MACHO-OBJ-V2\n", okey, "\n", c_obj)), c_sha));
  if (al_truthy(hit_p)) {
    return std::make_tuple(obj_path, c_obj, true, nullptr);
  } else {
    const auto snap0 = al_at_c<0>(compiler);
    const auto comp_bytes = al_vec_get_or(compiler, int64_t{7}, nullptr);
    const auto comp_bin = [&]() -> AlVal {
      if (al_is_str(snap0) && (al_len(snap0) > int64_t{0})) {
        return snap0;
      } else if (al_is_str(comp_bytes)) {
        return xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(comp_bin)) {
      return std::make_tuple(nullptr, nullptr, nullptr, "Cannot materialize private compiler snapshot for Mach-O build");
    } else {
      const auto tmp_tag = al_str(al_sys_time_ns());
      const auto stage_dir = al_cat(obj_path, ".src.", tmp_tag);
      if (!al_truthy(al_sys_mkdir(stage_dir))) {
        return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Cannot create private Mach-O source staging directory: ", stage_dir));
      } else {
        const auto [staged_paths, serr] = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, int64_t{0}, {});
        if (al_truthy(serr)) {
          (void)(xal_macho_unlink_list(staged_paths));
          (void)(xal_rm_empty_stage(stage_dir));
          return std::make_tuple(nullptr, nullptr, nullptr, serr);
        } else {
          const auto tmp_obj = al_cat(obj_path, ".tmp.", tmp_tag);
          const auto single_p = (al_is_pair(staged_paths) && al_is_null(al_tail(staged_paths)));
          const auto tmp_man = al_if(al_truthy(single_p), [&]() { return nullptr; }, [&]() { return al_cat(obj_path, ".man.", tmp_tag); });
          [[maybe_unused]] const auto _wm = [&]() -> AlVal {
            if (al_truthy(tmp_man)) {
              return bytes_write_file(
                al_bytes_concat(xal_macho_man_lines(staged_paths, {})),
                tmp_man,
                int64_t{384}
              );
            } else {
              return nullptr;
            }
          }();
          const auto argv = xal_macho_obj_argv(
            comp_bin,
            tc_mode,
            (al_truthy(tmp_man) ? al_str("--aln-manifest") : al_str("--file")),
            al_or(tmp_man, [&]() -> AlVal { return al_head(staged_paths); }),
            tmp_obj,
            cwd,
            dbg_srcs
          );
          const auto ex = al_sys_exec(argv, "");
          if (al_truthy(tmp_man)) {
            (void)(al_sys_unlink(tmp_man));
          }
          (void)(xal_macho_unlink_list(staged_paths));
          (void)(xal_rm_empty_stage(stage_dir));
          if (!(al_head(ex) == int64_t{0})) {
            (void)(al_sys_unlink(tmp_obj));
            return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Mach-O arm64 compile failed: ", al_nth(int64_t{2}, ex), al_head(al_tail(ex))));
          } else {
            const auto bs = xal_read_input(tmp_obj);
            if (!xal_macho_arm64_valid_p(bs)) {
              (void)(al_sys_unlink(tmp_obj));
              return std::make_tuple(nullptr, nullptr, nullptr, "Invalid Mach-O arm64 object emitted");
            } else {
              const auto dig = xal_sha256_hex(al_cat("MACHO-OBJ-V2\n", okey, "\n", bs));
              const auto tmp_sha = al_cat(sha_path, ".tmp.", tmp_tag);
              const auto ch_ok = (al_head(al_sys_exec(al_list("/bin/chmod", "0600", tmp_obj), "")) == int64_t{0});
              const auto pub_ok = al_and(
                ch_ok,
                [&]() -> AlVal {
                  return al_and(
                    bytes_write_file(dig, tmp_sha, int64_t{384}),
                    [&]() -> AlVal {
                      return al_and(
                        sys_rename(tmp_obj, obj_path),
                        [&]() -> AlVal {
                          return sys_rename(tmp_sha, sha_path);
                        }
                      );
                    }
                  );
                }
              );
              if (al_truthy(pub_ok)) {
                return std::make_tuple(obj_path, bs, nullptr, nullptr);
              } else {
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_obj);
                }));
                (void)(al_try([=]() -> AlVal {
                  return al_sys_unlink(tmp_sha);
                }));
                return std::make_tuple(nullptr, nullptr, nullptr, al_cat("Cannot publish cached Mach-O object: ", obj_path));
              }
            }
          }
        }
      }
    }
  }
}

/// Human-readable label for a link-plan sidecar path based on its target suffix.
// local
[[nodiscard]] std::string xal_plan_label(std::string plan_p) {
  if (al_string_find(plan_p, ".win64-link.json", int64_t{0}) >= int64_t{0}) {
    return "Win64 link plan";
  } else if (al_string_find(plan_p, ".ios-link.json", int64_t{0}) >= int64_t{0}) {
    return "iOS link plan";
  } else {
    return "Darwin link plan";
  }
}

/// Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_macho_plan_safe_err(std::string plan_p, std::string cache_dir, AlVal key_path, AlVal staging_dir, std::string compiler_label, std::string manifest_path, XalStrList user_paths) {
  const auto lbl = xal_plan_label(plan_p);
  if (al_truthy(xal_lstat_symlink_p(plan_p))) {
    return al_cat("Refusing symlinked ", lbl, " output: ", plan_p);
  } else if (al_truthy([&]() -> AlVal {
    const auto st = xal_lstat_or_err(plan_p);
    return al_and(al_is_pair(st), [&]() -> AlVal { return al_nth(int64_t{3}, st); });
  }())) {
    return al_cat(lbl, " output is a directory: ", plan_p);
  } else {
    const auto [calias, cerr] = xal_output_cache_alias(plan_p, cache_dir, key_path, nullptr, staging_dir);
    if (al_truthy(cerr)) {
      return cerr;
    } else if (al_truthy(calias)) {
      return calias;
    } else {
      const auto [ialias, ierr] = xal_output_input_alias(
        plan_p,
        al_cons(compiler_label, al_cons(manifest_path, user_paths))
      );
      if (al_truthy(ierr)) {
        return ierr;
      } else if (al_truthy(ialias)) {
        return al_cat(lbl, " output aliases a build input: ", ialias);
      } else {
        return nullptr;
      }
    }
  }
}

/// Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
/// from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_macho_publish_pair(std::string out_path, std::string ar_bytes, std::string plan_p, std::string plan_json, AlVal stage_info) {
  const auto lbl = xal_plan_label(plan_p);
  const auto have_stage = al_and(
    stage_info,
    [&]() -> AlVal {
      return al_eq(al_at_c<0>(stage_info), al_sym("stage"));
    }
  );
  const auto priv = al_and(stage_info, [&]() -> AlVal { return al_eq(al_at_c<0>(stage_info), al_sym("priv")); });
  const auto st_res = [&]() -> AlVal {
    if (al_truthy(have_stage)) {
      return al_cons(al_at_c<1>(stage_info), nullptr);
    } else if (al_truthy(priv)) {
      return al_cons(al_at_c<1>(stage_info), nullptr);
    } else {
      const auto [d, e] = xal_output_staging(out_path);
      return al_cons(d, e);
    }
  }();
  const auto staging = al_head(st_res);
  const auto serr = al_tail(st_res);
  if (al_truthy(serr)) {
    return serr;
  } else {
    const auto odir = al_if(al_truthy(priv), [&]() { return staging; }, [&]() { return xal_path_dirname(staging); });
    const auto ts = al_str(al_sys_time_ns());
    const auto ar_tmp = [&]() -> AlVal {
      if (al_truthy(priv)) {
        return xal_path_join(
          odir,
          al_cat(".tmp_mar_", ts, "_", al_sub(xal_hash16(out_path), int64_t{0}, int64_t{8}))
        );
      } else {
        return xal_path_join(staging, "archive.a");
      }
    }();
    const auto pl_tmp = [&]() -> AlVal {
      if (al_truthy(priv)) {
        return xal_path_join(
          odir,
          al_cat(".tmp_mpl_", ts, "_", al_sub(xal_hash16(plan_p), int64_t{0}, int64_t{8}))
        );
      } else {
        return xal_path_join(staging, "plan.json");
      }
    }();
    const auto ar_dst = xal_path_join(odir, xal_path_basename(out_path));
    const auto pl_dst = xal_path_join(odir, xal_path_basename(plan_p));
    const auto w_ar = al_try([=]() -> AlVal {
      return bytes_write_file(ar_bytes, ar_tmp, int64_t{420});
    });
    const auto w_pl = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(w_ar), al_sym("ok")) && al_truthy(al_at_c<1>(w_ar))) {
        return al_try([=]() -> AlVal {
          return bytes_write_file(plan_json, pl_tmp, int64_t{420});
        });
      } else {
        return std::vector<AlVal>{al_sym("err"), nullptr};
      }
    }();
    const auto err = [&]() -> AlVal {
      if (!(al_eq(al_at_c<0>(w_ar), al_sym("ok")) && al_truthy(al_at_c<1>(w_ar)))) {
        return al_cat("Cannot write archive: ", out_path);
      } else if (!(al_eq(al_at_c<0>(w_pl), al_sym("ok")) && al_truthy(al_at_c<1>(w_pl)))) {
        return al_cat("Cannot write ", lbl, ": ", plan_p);
      } else if (!(al_truthy(sys_rename(ar_tmp, ar_dst)))) {
        return al_cat("Cannot publish archive: ", out_path);
      } else if (!(al_truthy(sys_rename(pl_tmp, pl_dst)))) {
        return al_cat("Cannot publish ", lbl, ": ", plan_p);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(err)) {
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(ar_tmp);
      }));
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(pl_tmp);
      }));
    }
    if (al_truthy(have_stage) || al_truthy(priv)) {
      (void)(nullptr);
    } else {
      (void)(xal_rm_empty_stage(staging));
    }
    return err;
  }
}

/// True when `p` is an absolute path to a regular executable file accessible via `sys-stat`.
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xal_darwin_exec_file_p(std::string p) {
  return (al_is_str(p) &&
    (al_len(p) > int64_t{0}) &&
    (al_at_c<0>(p) == int64_t{47}) &&
    al_truthy([&]() -> AlVal {
      const auto st = xal_stat_quiet(p);
      return (al_is_pair(st) &&
        ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
        (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
    }()));
}

/// Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::string xal_darwin_find_dsymutil() {
  const auto ev = xal_getenv("DSYMUTIL");
  if (al_is_str(ev) && xal_darwin_exec_file_p(ev)) {
    return ev;
  } else if (xal_darwin_exec_file_p("/usr/bin/dsymutil")) {
    return "/usr/bin/dsymutil";
  } else if (xal_darwin_exec_file_p("/opt/llvm/bin/dsymutil")) {
    return "/opt/llvm/bin/dsymutil";
  } else {
    const auto r = al_sys_exec(al_list("/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"), "");
    const auto o0 = al_if((al_head(r) == int64_t{0}), [&]() { return al_head(al_tail(r)); }, [&]() { return ""; });
    const auto n = al_len(o0);
    const auto o = al_if(((n > int64_t{1}) && (al_at(o0, al_fx_sub(n, int64_t{1})) == int64_t{10})), [&]() { return al_sub(o0, int64_t{0}, al_fx_sub(n, int64_t{1})); }, [&]() { return o0; });
    if (xal_darwin_exec_file_p(o)) {
      return o;
    } else {
      return "";
    }
  }
}

/// Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xal_darwin_finish_dsym(std::string dsymutil, std::string staged_exe, std::string staged_dsym, std::string staged_obj, std::string out_dst) {
  const auto dsym_dst = al_cat(out_dst, ".dSYM");
  const auto dx = al_sys_exec(al_list(dsymutil, "-o", staged_dsym, staged_exe), "");
  (void)(al_try([=]() -> AlVal {
    return al_sys_unlink(staged_obj);
  }));
  if (!(al_head(dx) == int64_t{0})) {
    return al_cat("dsymutil failed: ", al_nth(int64_t{2}, dx), al_head(al_tail(dx)));
  } else if (al_is_null(xal_stat_quiet(staged_dsym))) {
    return al_cat("dsymutil did not produce expected bundle: ", dsym_dst);
  } else if (al_truthy(xal_lstat_symlink_p(out_dst))) {
    return al_cat("Refusing symlinked Darwin output: ", out_dst);
  } else if (al_truthy([&]() -> AlVal {
    const auto ost = xal_lstat_or_err(out_dst);
    return al_and(al_is_pair(ost), [&]() -> AlVal { return al_nth(int64_t{3}, ost); });
  }())) {
    return al_cat("Darwin output is a directory: ", out_dst);
  } else if (al_truthy(xal_lstat_symlink_p(dsym_dst))) {
    return al_cat("Refusing symlinked dSYM output: ", dsym_dst);
  } else {
    if (al_is_pair(xal_lstat_or_err(dsym_dst))) {
      (void)(xal_rm_temp_dir(dsym_dst));
    }
    if (!(al_truthy(sys_rename(staged_dsym, dsym_dst)))) {
      return al_cat("Cannot publish dSYM bundle: ", dsym_dst);
    } else if (!(al_truthy(sys_rename(staged_exe, out_dst)))) {
      (void)(xal_rm_temp_dir(dsym_dst));
      return al_cat("Cannot publish Darwin executable: ", out_dst);
    } else {
      return nullptr;
    }
  }
}

/// Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_darwin_link_dbg(std::string out_path, std::string obj_bytes, AlVal stage_info) {
  const auto dsym_out = al_cat(out_path, ".dSYM");
  const auto base = xal_path_basename(out_path);
  const auto dsymutil = xal_darwin_find_dsymutil();
  if (al_equal(base, "") || al_equal(base, ".") || al_equal(base, "..")) {
    return al_cat("Invalid Darwin output path: ", out_path);
  } else if (al_truthy(xal_lstat_symlink_p(out_path))) {
    return al_cat("Refusing symlinked Darwin output: ", out_path);
  } else if (al_truthy(xal_lstat_symlink_p(dsym_out))) {
    return al_cat("Refusing symlinked dSYM output: ", dsym_out);
  } else if (al_equal(dsymutil, "")) {
    return "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)";
  } else {
    const auto have_stage = al_and(
      stage_info,
      [&]() -> AlVal {
        return al_eq(al_at_c<0>(stage_info), al_sym("stage"));
      }
    );
    const auto st_res = [&]() -> AlVal {
      if (al_truthy(have_stage)) {
        return al_cons(al_at_c<1>(stage_info), nullptr);
      } else {
        const auto [d, e] = xal_output_staging(out_path);
        return al_cons(d, e);
      }
    }();
    const auto staging = al_head(st_res);
    const auto serr = al_tail(st_res);
    if (al_truthy(serr)) {
      return serr;
    } else {
      const auto odir = xal_path_dirname(staging);
      const auto ts = al_str(al_sys_time_ns());
      const auto staged_obj = xal_path_join(staging, al_cat(".tmp_mobj_", ts, ".o"));
      const auto staged_exe = xal_path_join(staging, base);
      const auto staged_dsym = xal_path_join(staging, al_cat(base, ".dSYM"));
      const auto out_dst = xal_path_join(odir, base);
      const auto w_obj = al_try([=]() -> AlVal {
        return bytes_write_file(obj_bytes, staged_obj, int64_t{384});
      });
      const auto err = [&]() -> AlVal {
        if (!(al_eq(al_at_c<0>(w_obj), al_sym("ok")) && al_truthy(al_at_c<1>(w_obj)))) {
          return al_cat("Cannot stage Mach-O -g object for Darwin link: ", staged_obj);
        } else {
          const auto lx = al_sys_exec(al_list("clang", "-arch", "arm64", "-Wl,-dead_strip", staged_obj, "-o", staged_exe), "");
          if (!(al_head(lx) == int64_t{0})) {
            return al_cat("clang arm64 link failed: ", al_nth(int64_t{2}, lx), al_head(al_tail(lx)));
          } else {
            return xal_darwin_finish_dsym(dsymutil, staged_exe, staged_dsym, staged_obj, out_dst);
          }
        }
      }();
      if (al_truthy(err)) {
        (void)(xal_rm_temp_dir(staging));
      } else if (al_truthy(have_stage)) {
        (void)(nullptr);
      } else {
        (void)(xal_rm_empty_stage(staging));
      }
      return err;
    }
  }
}

/// Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xal_darwin_link_plain(std::string out_path, std::string obj_path, AlVal stage_info) {
  const auto base = xal_path_basename(out_path);
  if (al_equal(base, "") || al_equal(base, ".") || al_equal(base, "..")) {
    return al_cat("Invalid Darwin output path: ", out_path);
  } else if (al_truthy(xal_lstat_symlink_p(out_path))) {
    return al_cat("Refusing symlinked Darwin output: ", out_path);
  } else {
    const auto have_stage = al_and(
      stage_info,
      [&]() -> AlVal {
        return al_eq(al_at_c<0>(stage_info), al_sym("stage"));
      }
    );
    const auto st_res = [&]() -> AlVal {
      if (al_truthy(have_stage)) {
        return al_cons(al_at_c<1>(stage_info), nullptr);
      } else {
        const auto [d, e] = xal_output_staging(out_path);
        return al_cons(d, e);
      }
    }();
    const auto staging = al_head(st_res);
    const auto serr = al_tail(st_res);
    if (al_truthy(serr)) {
      return serr;
    } else {
      const auto odir = xal_path_dirname(staging);
      const auto staged_exe = xal_path_join(staging, base);
      const auto out_dst = xal_path_join(odir, base);
      const auto lx = al_sys_exec(al_list("clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", staged_exe), "");
      const auto err = [&]() -> AlVal {
        if (!(al_head(lx) == int64_t{0})) {
          return al_cat("clang arm64 link failed: ", al_nth(int64_t{2}, lx));
        } else if (al_truthy(xal_lstat_symlink_p(out_dst))) {
          return al_cat("Refusing symlinked Darwin output: ", out_dst);
        } else if (!(al_truthy(sys_rename(staged_exe, out_dst)))) {
          return al_cat("Cannot publish Darwin executable: ", out_dst);
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(err)) {
        (void)(xal_rm_temp_dir(staging));
      } else if (al_truthy(have_stage)) {
        (void)(nullptr);
      } else {
        (void)(xal_rm_empty_stage(staging));
      }
      return err;
    }
  }
}

/// Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
/// Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
/// Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_build_macho_manifest(std::string manifest_path, std::string out_path, std::vector<AlVal> compiler, std::string cache_dir, XalIntPair wb_pair, int64_t t_tot0) {
  const auto nw = al_if((al_head(wb_pair) <= int64_t{0}), [&]() { return xal_default_workers(); }, [&]() { return al_head(wb_pair); });
  const auto comp_key = al_at_c<1>(compiler);
  const auto compiler_label = al_at_c<2>(compiler);
  const auto key_path = al_vec_get_or(compiler, int64_t{5}, nullptr);
  const auto staging_dir = al_vec_get_or(compiler, int64_t{6}, nullptr);
  const auto stage_info = al_vec_get_or(compiler, int64_t{8}, nullptr);
  const auto pre_upaths = al_vec_get_or(compiler, int64_t{9}, nullptr);
  const auto tc_mode = al_vec_get_or(compiler, int64_t{10}, "");
  const auto dbg_p = xal_dbg_mode_p(tc_mode);
  const auto acr_m = xal_acr_mode_of(tc_mode);
  const auto t_scan0 = al_sys_time_ns();
  if (!(al_equal(acr_m, ""))) {
    return xal_fail_staged(
      stage_info,
      "--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"
    );
  } else {
    const auto [user_paths, merr] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(pre_upaths)) {
        return std::make_tuple(pre_upaths, nullptr);
      } else {
        return xal_read_manifest(manifest_path);
      }
    }();
    if (al_truthy(merr)) {
      return xal_fail_staged(stage_info, merr);
    } else {
      const auto is_ar_out = ((al_len(out_path) >= int64_t{2}) &&
        al_equal(al_sub(out_path, al_fx_sub(al_len(out_path), int64_t{2}), al_len(out_path)), ".a"));
      const auto use_darwin_ld = (xal_host_darwin_p() && (!al_truthy(is_ar_out)));
      const auto plan_p = al_cat(out_path, ".darwin-link.json");
      const auto plan_err = [&]() -> AlVal {
        if (al_truthy(use_darwin_ld)) {
          return nullptr;
        } else {
          return xal_macho_plan_safe_err(
            plan_p,
            cache_dir,
            key_path,
            staging_dir,
            compiler_label,
            manifest_path,
            user_paths
          );
        }
      }();
      if (al_truthy(plan_err)) {
        return xal_fail_staged(stage_info, plan_err);
      } else {
        const auto [fstats, src_map, ferr] = xal_hash_all_sources_with_srcs(user_paths, nw);
        if (al_truthy(ferr)) {
          return xal_fail_staged(stage_info, ferr);
        } else {
          const auto fvec = al_vec_from_list(fstats);
          const auto n_user = al_len(fvec);
          const auto [metas, mod_owner, parse_hits, parse_misses] = xal_macho_load_metas_loop(
            int64_t{0},
            n_user,
            fvec,
            src_map,
            comp_key,
            cache_dir,
            {},
            {},
            int64_t{0},
            int64_t{0}
          );
          const auto scan_ns = al_fx_sub(al_sys_time_ns(), t_scan0);
          const auto t_comp0 = al_sys_time_ns();
          const auto topo_idxs = xal_macho_topo_all(int64_t{0}, n_user, metas, mod_owner, {}, {});
          const auto ord_hashes = xal_macho_idx_field(topo_idxs, fvec, int64_t{4}, {});
          const auto [obj_path, obj_bytes, obj_hit, oerr] = xal_macho_ensure_obj(topo_idxs, fvec, ord_hashes, src_map, compiler, tc_mode, cache_dir);
          if (al_truthy(oerr)) {
            return xal_fail_staged(stage_info, oerr);
          } else {
            const auto comp_ns = al_fx_sub(al_sys_time_ns(), t_comp0);
            const auto t_lnk0 = al_sys_time_ns();
            const auto link_err = [&]() -> AlVal {
              if (al_truthy(use_darwin_ld) && al_truthy(dbg_p)) {
                return xal_darwin_link_dbg(out_path, obj_bytes, stage_info);
              } else if (al_truthy(use_darwin_ld)) {
                return xal_darwin_link_plain(out_path, obj_path, stage_info);
              } else {
                const auto ar_bytes = xal_bsd_ar_pack("app.o", obj_bytes);
                const auto plan_json = xal_macho_link_plan_json(
                  out_path,
                  obj_path,
                  parse_hits,
                  parse_misses,
                  al_truthy(obj_hit),
                  al_truthy(dbg_p)
                );
                return xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info);
              }
            }();
            if (al_truthy(link_err)) {
              return xal_fail_staged(stage_info, link_err);
            } else {
              const auto lnk_ns = al_fx_sub(al_sys_time_ns(), t_lnk0);
              const auto tot_ns = al_fx_sub(al_sys_time_ns(), t_tot0);
              const auto out_bs = al_or(xal_read_input(out_path), [&]() -> AlVal { return ""; });
              const auto out_sz = al_len(out_bs);
              (void)(xal_cleanup_stage_info(stage_info));
              return std::make_tuple(std::vector<AlVal>{
                out_path,
                manifest_path,
                compiler_label,
                cache_dir,
                n_user,
                n_user,
                nullptr,
                parse_hits,
                parse_misses,
                parse_hits,
                parse_misses,
                obj_hit,
                nullptr,
                al_fx_div(al_fx_add(scan_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(comp_ns, int64_t{50000}), int64_t{100000}),
                int64_t{0},
                al_fx_div(al_fx_add(lnk_ns, int64_t{50000}), int64_t{100000}),
                al_fx_div(al_fx_add(tot_ns, int64_t{50000}), int64_t{100000}),
                out_sz,
                al_len(obj_bytes),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                "aarch64-apple-darwin",
                al_if(al_truthy(use_darwin_ld), [&]() { return ""; }, [&]() { return plan_p; }),
              }, nullptr);
            }
          }
        }
      }
    }
  }
}

