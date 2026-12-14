// [Alien pure view (cpp) | 216 fns, 0 structs | 6 effectful]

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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
inline AlVal al_recv() { return nullptr; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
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
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }

/// List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names).
using XaeStrList = std::vector<std::string>;

/// List of symbols (builtin names, parameter lists, symbol key lists).
using XaeSymList = std::vector<AlSym>;

/// Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets).
using XaeStrSet = std::unordered_map<std::string, bool>;

/// String-to-string lookup table (module privacy maps).
using XaeStrMap = std::unordered_map<std::string, std::string>;

/// String-to-integer lookup table (module type-arity maps, macro gensym ownership maps).
using XaeStrIntMap = std::unordered_map<std::string, int64_t>;

/// Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry).
using XaeSymMap = std::unordered_map<AlSym, AlVal>;

/// Pair of strings (module prefix and local name).
using XaeStrPair = std::pair<std::string, std::string>;

/// Lexical environment association list mapping bound symbols to runtime values.
using XaeLenv = std::vector<std::pair<AlSym, AlVal>>;

/// Token stream or iterative formatter work stack of tagged items (tag-code . payload).
using XaeTaggedList = std::vector<std::pair<int64_t, AlVal>>;

/// Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk.
using XaeCallable = std::function<std::vector<AlVal>()>;

/// Result pair from high-level try helpers: (ok-bool . value-or-error-msg).
using XaeTryRes = std::pair<bool, AlVal>;

/// Polymorphic predicate function type used by higher-order list helpers.
template <typename A = AlVal>
using XaePred = std::function<bool(A)>;

[[nodiscard]] int64_t xae_genv_hot_redef(std::vector<AlVal> genv);
[[nodiscard]] bool xae_hot_bi_p(AlSym sym);
[[nodiscard]] std::string xae_format_sexp(auto val);
[[nodiscard]] std::string xae_format_pretty(auto val, int64_t ind);
[[nodiscard]] XaeTaggedList xae_tok_atom(std::string s, int64_t idx, int64_t next, int64_t n, XaeTaggedList acc);
[[nodiscard]] double xae_dot_marker();
[[nodiscard]] std::vector<AlVal> xae_parse_loop(XaeTaggedList toks, std::vector<std::vector<AlVal>> stk, std::vector<int64_t> kstk, std::vector<std::vector<int64_t>> qstk);
[[nodiscard]] AlVal xae_restore_val(std::vector<AlVal> sval, std::vector<AlVal> genv);

/// Unforgeable marker tagging normal return values inside catch-return envelopes.
[[nodiscard]] AlVal xae_ok_sentinel() {
  return nullptr;
}

/// Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return.
[[nodiscard]] AlVal xae_ret_sentinel() {
  return nullptr;
}

/// Unforgeable marker tagging raised runtime errors across catch-return boundaries.
[[nodiscard]] AlVal xae_err_sentinel() {
  return nullptr;
}

/// Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists.
[[nodiscard]] AlVal xae_mv_sentinel() {
  return nullptr;
}

/// Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards.
[[nodiscard]] AlVal xae_lam_ret_tag() {
  return nullptr;
}

/// Unforgeable vector-slot-0 marker identifying interpreted future thunks.
[[nodiscard]] AlVal xae_future_sentinel() {
  return nullptr;
}

/// Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors.
[[nodiscard]] AlVal xae_raw_struct_tag() {
  return nullptr;
}

/// Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors.
[[nodiscard]] AlVal xae_nan_map_tag() {
  return nullptr;
}

/// Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance.
[[nodiscard]] std::vector<AlVal> xae_make_raw_struct(AlSym rkind, std::vector<AlVal> inner) {
  return std::vector<AlVal>{xae_raw_struct_tag, rkind, inner};
}

/// Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors.
[[nodiscard]] bool xae_raw_struct_p(auto v) {
  return (al_is_vec(v) && (al_len(v) == int64_t{3}) && al_eq(al_at_c<0>(v), xae_raw_struct_tag));
}

/// Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper.
[[nodiscard]] AlSym xae_raw_struct_rkind(std::vector<AlVal> v) {
  return al_at_c<1>(v);
}

/// Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper.
[[nodiscard]] std::vector<AlVal> xae_raw_struct_inner(std::vector<AlVal> v) {
  return al_at_c<2>(v);
}

/// Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN.
[[nodiscard]] std::vector<AlVal> xae_make_nan_map(AlMap base, std::vector<AlVal> nans) {
  return std::vector<AlVal>{xae_nan_map_tag, base, nans};
}

/// Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors.
[[nodiscard]] bool xae_nan_map_p(auto v) {
  return (al_is_vec(v) && (al_len(v) == int64_t{3}) && al_eq(al_at_c<0>(v), xae_nan_map_tag));
}

/// Returns the non-NaN host map inside a wrapped nan-map.
[[nodiscard]] AlMap xae_nan_map_base(std::vector<AlVal> v) {
  return al_at_c<1>(v);
}

/// Returns the (key . val) list of NaN-key entries inside a wrapped nan-map.
[[nodiscard]] std::vector<AlVal> xae_nan_map_entries(std::vector<AlVal> v) {
  return al_at_c<2>(v);
}

/// Recognizes any user map value (native host map or wrapped nan-map).
[[nodiscard]] bool xae_mapp(auto v) {
  return (al_is_map(v) || xae_nan_map_p(v));
}

/// Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps).
[[nodiscard]] bool xae_vecp(auto v) {
  return (al_is_vec(v) && (!xae_nan_map_p(v)));
}

/// Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps).
[[nodiscard]] bool xae_plain_vec_p(auto v) {
  return (al_is_vec(v) && (!xae_raw_struct_p(v)) && (!xae_nan_map_p(v)));
}

/// Returns the total entry count of a native host map or wrapped nan-map.
[[nodiscard]] int64_t xae_map_len_val(auto m) {
  if (xae_nan_map_p(m)) {
    return al_fx_add(al_len(xae_nan_map_base(al_narrow<std::vector<AlVal>>(m))), al_len(xae_nan_map_entries(al_narrow<std::vector<AlVal>>(m))));
  } else {
    return al_len(m);
  }
}

/// Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec.
[[nodiscard]] std::vector<AlVal> xae_vec_unwrap(std::vector<AlVal> v) {
  if (xae_raw_struct_p(v)) {
    return al_at_c<2>(v);
  } else {
    return v;
  }
}

/// Unwinds evaluation to the enclosing evaluator boundary with an error envelope.
[[nodiscard]] AlVal xae_raise(std::string msg) {
  al_return_val(al_cons(xae_err_sentinel, msg));
}

/// Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
/// exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
[[nodiscard]] AlVal xae_raise_nonl(std::string msg) {
  al_return_val(al_cons(xae_err_sentinel, std::vector<AlVal>{al_sym("nonl"), msg}));
}

/// Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper.
[[nodiscard]] AlVal xae_err_text(auto m) {
  if (al_is_vec(m)) {
    return al_at_c<1>(m);
  } else {
    return m;
  }
}

/// Recognizes packed multi-value envelopes produced by (values ...) with 2+ results.
[[nodiscard]] bool xae_mvp(auto v) {
  return (al_is_pair(v) && al_eq(al_head(v), xae_mv_sentinel));
}

/// Truncates a multi-value envelope to its primary (first) value for single-value contexts.
[[nodiscard]] AlVal xae_single(auto v) {
  if (al_is_pair(v) && al_eq(al_head(v), xae_mv_sentinel)) {
    return al_list_head_or(al_tail(v), nullptr);
  } else {
    return v;
  }
}

/// Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check).
[[nodiscard]] AlVal xae_fix61p(auto n) {
  return fixnump(n);
}

/// Inline single-value extraction macro avoiding function-call overhead on non-pair values.
// macro
[[nodiscard]] AlVal xae_single_m(auto v) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("_v#"), al_unquote(v))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("pairp"), al_sym("_v#")),
        sexp(al_sym("eq"), sexp(al_sym("car"), al_sym("_v#")), al_sym("xae-mv-sentinel"))
      ),
      sexp(al_sym("list-head-or"), sexp(al_sym("cdr"), al_sym("_v#")), nullptr),
      al_sym("_v#")
    )
  ));
}

/// Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression.
// macro
[[nodiscard]] AlVal xae_depth_limit_m(auto d, auto genv) {
  return al_quasiquote(sexp(
    al_sym("and"),
    sexp(al_sym("fx>="), al_unquote(d), int64_t{2500}),
    sexp(
      al_sym("or"),
      sexp(al_sym("fx>="), al_unquote(d), int64_t{12000}),
      sexp(al_sym("at"), al_unquote(genv), int64_t{4})
    )
  ));
}

/// Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range.
[[nodiscard]] AlVal xae_to_fix61(auto n) {
  if (al_truthy(xae_fix61p(n))) {
    return n;
  } else {
    const auto m = al_mod(n, int64_t{2305843009213693952LL});
    if (m >= int64_t{1152921504606846976LL}) {
      return (m - int64_t{2305843009213693952LL});
    } else {
      return m;
    }
  }
}

/// Interpreted closures and builtins are represented as native 0-arg pure closures
/// returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
/// all behave with 100% exact parity without tag collisions or escaping effects.
/// True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
// local
[[nodiscard]] bool xae_expr_no_tc_p(auto e) {
  if (!al_is_pair(e)) {
    return true;
  } else if (!al_is_sym(al_head(e))) {
    return false;
  } else {
    const auto xar_case_k = al_head(e);
    if (al_equal(xar_case_k, al_sym("+")) || al_equal(xar_case_k, al_sym("-")) || al_equal(xar_case_k, al_sym("*")) || al_equal(xar_case_k, al_sym("=")) || al_equal(xar_case_k, al_sym("<")) || al_equal(xar_case_k, al_sym(">")) || al_equal(xar_case_k, al_sym("<=")) || al_equal(xar_case_k, al_sym(">=")) || al_equal(xar_case_k, al_sym("fx+")) || al_equal(xar_case_k, al_sym("fx-")) || al_equal(xar_case_k, al_sym("fx*")) || al_equal(xar_case_k, al_sym("fx=")) || al_equal(xar_case_k, al_sym("fx<")) || al_equal(xar_case_k, al_sym("fx>")) || al_equal(xar_case_k, al_sym("fx<=")) || al_equal(xar_case_k, al_sym("fx>=")) || al_equal(xar_case_k, al_sym("f64+")) || al_equal(xar_case_k, al_sym("f64-")) || al_equal(xar_case_k, al_sym("cons")) || al_equal(xar_case_k, al_sym("car")) || al_equal(xar_case_k, al_sym("cdr")) || al_equal(xar_case_k, al_sym("cadr")) || al_equal(xar_case_k, al_sym("cddr")) || al_equal(xar_case_k, al_sym("list")) || al_equal(xar_case_k, al_sym("null")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("eq")) || al_equal(xar_case_k, al_sym("equal")) || al_equal(xar_case_k, al_sym("numberp")) || al_equal(xar_case_k, al_sym("symbolp")) || al_equal(xar_case_k, al_sym("pairp")) || al_equal(xar_case_k, al_sym("stringp")) || al_equal(xar_case_k, al_sym("quote"))) {
      return true;
    } else if (al_equal(xar_case_k, al_sym("if"))) {
      return (al_is_pair(al_tail(e)) &&
        al_is_pair(al_tail(al_tail(e))) &&
        xae_expr_no_tc_p(al_head(al_tail(al_tail(e)))) &&
        (al_is_null(al_tail(al_tail(al_tail(e)))) ||
          (al_is_pair(al_tail(al_tail(al_tail(e)))) &&
            al_is_null(al_tail(al_tail(al_tail(al_tail(e))))) &&
            xae_expr_no_tc_p(al_head(al_tail(al_tail(al_tail(e))))))));
    } else {
      return false;
    }
  }
}

/// True when the last expression of implicit progn `body` cannot tail-call a user closure.
// local
[[nodiscard]] bool xae_body_no_tc_p(auto body) {
  if (!al_is_pair(body)) {
    return true;
  } else if (al_is_null(al_tail(body))) {
    return xae_expr_no_tc_p(al_head(body));
  } else {
    return xae_body_no_tc_p(al_tail(body));
  }
}

/// Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
/// bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
[[nodiscard]] int64_t xae_clo_flags(auto reqs, auto ens, auto decs, auto ptypes, auto rt, int64_t rest_idx) {
  const auto f0 = (((!al_is_null(reqs)) || (!al_is_null(ens)) || (!al_is_null(decs))) ? int64_t{1} : int64_t{0});
  const auto f1 = al_if((!al_is_null(ptypes)), [&]() { return (f0 | int64_t{2}); }, [&]() { return f0; });
  const auto has_rt = ((!al_is_null(rt)) &&
    (al_equal(rt, "any") || al_equal(rt, "bool") || (!al_truthy(xae_pt_trivial_p(rt)))));
  const auto f2 = al_if(al_truthy(has_rt), [&]() { return (f1 | int64_t{4}); }, [&]() { return f1; });
  const auto f3 = al_if((rest_idx >= int64_t{0}), [&]() { return (f2 | int64_t{16}); }, [&]() { return f2; });
  if (((!al_is_null(ptypes)) || al_truthy(has_rt)) &&
    (al_truthy(xae_t21_sig_has_lin_p(ptypes, rt)) ||
      al_truthy(xae_t12_any_lenvar_p(ptypes)) ||
      al_truthy(xae_t12_lenvar_pt_p(rt)))) {
    return (f3 | int64_t{64});
  } else {
    return f3;
  }
}

/// Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch.
// local
[[nodiscard]] bool xae_any_hot_bi_p(auto xs) {
  if (al_is_pair(xs)) {
    if (al_is_sym(al_head(xs)) && xae_hot_bi_p(al_head(xs))) {
      return true;
    } else {
      return xae_any_hot_bi_p(al_tail(xs));
    }
  } else if (al_is_sym(xs)) {
    return xae_hot_bi_p(al_narrow<AlSym>(xs));
  } else {
    return false;
  }
}

/// Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin.
// local
[[nodiscard]] bool xae_lenv_has_hot_bi_p(auto nlenv, auto stop) {
  if (al_is_null(nlenv) || al_eq(nlenv, stop)) {
    return false;
  } else if (al_is_sym(al_head(al_head(nlenv))) && xae_hot_bi_p(al_head(al_head(nlenv)))) {
    return true;
  } else {
    return xae_lenv_has_hot_bi_p(al_tail(nlenv), stop);
  }
}

/// Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly.
// local
[[nodiscard]] std::vector<AlVal> xae_genv_mark_hot_if(AlSym sym, std::vector<AlVal> genv) {
  if ((xae_genv_hot_redef(genv) == int64_t{0}) && xae_hot_bi_p(sym)) {
    return al_put(genv, int64_t{16}, int64_t{1});
  } else {
    return genv;
  }
}

/// Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
/// whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
[[nodiscard]] XaeCallable xae_make_clo_trc(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name, auto reqs, auto ens, auto decs, auto ptypes, auto rt, int64_t rest_idx, auto caps) {
  const auto f0 = xae_clo_flags(reqs, ens, decs, ptypes, rt, rest_idx);
  const auto f1 = al_if((xae_any_hot_bi_p(params) || xae_lenv_has_hot_bi_p(lenv, nullptr)), [&]() { return (f0 | int64_t{32}); }, [&]() { return f0; });
  const auto f2 = al_if(((!((f1 & int64_t{4}) == int64_t{0})) && xae_body_no_tc_p(body)), [&]() { return (f1 | int64_t{128}); }, [&]() { return f1; });
  const auto desc = std::vector<AlVal>{
    al_sym("xae-clo"),
    params,
    body,
    lenv,
    genv,
    name,
    reqs,
    ens,
    decs,
    ptypes,
    rt,
    f2,
    rest_idx,
    caps,
  };
  return [=]() -> AlVal {
    return desc;
  };
}

/// Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers).
[[nodiscard]] XaeCallable xae_make_clo_tr(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name, auto reqs, auto ens, auto decs, auto ptypes, auto rt, int64_t rest_idx) {
  return xae_make_clo_trc(
    params,
    body,
    lenv,
    genv,
    name,
    reqs,
    ens,
    decs,
    ptypes,
    rt,
    rest_idx,
    int64_t{-1}
  );
}

/// Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards.
[[nodiscard]] XaeCallable xae_make_clo_t(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name, auto reqs, auto ens, auto decs, auto ptypes, auto rt) {
  return xae_make_clo_tr(
    params,
    body,
    lenv,
    genv,
    name,
    reqs,
    ens,
    decs,
    ptypes,
    rt,
    int64_t{-1}
  );
}

/// Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
/// code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
/// keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
[[nodiscard]] XaeCallable xae_make_lam_clo(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto ptypes, auto rt, int64_t rest_idx) {
  const auto f0 = xae_clo_flags(nullptr, nullptr, nullptr, ptypes, rt, rest_idx);
  const auto f1 = al_if(al_is_null(ptypes), [&]() { return f0; }, [&]() { return (f0 | int64_t{8}); });
  const auto f2 = al_if((xae_any_hot_bi_p(params) || xae_lenv_has_hot_bi_p(lenv, nullptr)), [&]() { return (f1 | int64_t{32}); }, [&]() { return f1; });
  const auto desc = std::vector<AlVal>{
    al_sym("xae-clo"),
    params,
    body,
    lenv,
    genv,
    "<lambda>",
    nullptr,
    nullptr,
    nullptr,
    ptypes,
    rt,
    f2,
    rest_idx,
    int64_t{-1},
  };
  return [=]() -> AlVal {
    return desc;
  };
}

/// Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards).
[[nodiscard]] XaeCallable xae_make_clo_cd(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name, auto reqs, auto ens, auto decs) {
  return xae_make_clo_t(params, body, lenv, genv, name, reqs, ens, decs, nullptr, nullptr);
}

/// Builds an interpreted closure with requires/ensures contracts and no decreases or type guards.
[[nodiscard]] XaeCallable xae_make_clo_c(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name, auto reqs, auto ens) {
  return xae_make_clo_cd(params, body, lenv, genv, name, reqs, ens, nullptr);
}

/// Builds a plain interpreted closure with no contracts or runtime type annotations.
[[nodiscard]] XaeCallable xae_make_clo(auto params, auto body, XaeLenv lenv, std::vector<AlVal> genv, auto name) {
  return xae_make_clo_c(params, body, lenv, genv, name, nullptr, nullptr);
}

/// Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity.
[[nodiscard]] XaeCallable xae_make_builtin(AlSym bname) {
  const auto desc = std::vector<AlVal>{al_sym("xae-builtin"), bname};
  return [=]() -> AlVal {
    return desc;
  };
}

/// Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
/// `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
[[nodiscard]] XaeCallable xae_make_raw_ctor(auto params, AlSym tag, AlSym rkind, auto ptypes, std::vector<AlVal> genv, auto name, auto reqs) {
  const auto desc = std::vector<AlVal>{al_sym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs};
  return [=]() -> AlVal {
    return desc;
  };
}

/// Wraps a thunk closure and memoization id in a future descriptor closure.
[[nodiscard]] XaeCallable xae_make_future_id(int64_t fid, auto val) {
  const auto desc = std::vector<AlVal>{xae_future_sentinel, val, fid};
  return [=]() -> AlVal {
    return desc;
  };
}

/// Wraps a restored or uncached thunk in a future descriptor closure with id -1.
[[nodiscard]] XaeCallable xae_make_future(auto val) {
  return xae_make_future_id(int64_t{-1}, val);
}

/// Recognizes interpreted future objects without misclassifying ordinary closures.
[[nodiscard]] bool xae_futurep(auto v) {
  return (al_truthy(functionp(v)) &&
    al_truthy([&]() -> AlVal {
      const auto desc = v();
      return (al_is_vec(desc) &&
        (al_len(desc) >= int64_t{2}) &&
        al_eq(al_at_c<0>(desc), xae_future_sentinel));
    }()));
}

/// genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
/// pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
/// Reads the global symbol-to-value binding map from evaluator state.
// local
[[nodiscard]] XaeSymMap xae_genv_bindings(std::vector<AlVal> genv) {
  return al_at_c<0>(genv);
}

/// Reads the local distributed-actor node descriptor from evaluator state.
[[nodiscard]] AlVal xae_genv_node(std::vector<AlVal> genv) {
  return al_at_c<1>(genv);
}

/// Reads the map of connected remote actor peer nodes from evaluator state.
[[nodiscard]] AlMap xae_genv_peers(std::vector<AlVal> genv) {
  return al_at_c<2>(genv);
}

/// Reads the set of child actor pids that reported internal crash tags.
[[nodiscard]] AlMap xae_genv_crashed(std::vector<AlVal> genv) {
  return al_at_c<3>(genv);
}

/// Returns whether this evaluator instance runs inside a spawned child actor thread.
[[nodiscard]] bool xae_genv_is_child(std::vector<AlVal> genv) {
  return al_truthy(al_at_c<4>(genv));
}

/// Reads the struct/ADT descriptor and type-declaration registry from evaluator state.
[[nodiscard]] XaeSymMap xae_genv_structs(std::vector<AlVal> genv) {
  return al_at_c<5>(genv);
}

/// Reads the selective-receive mailbox stash of unmatched actor messages.
[[nodiscard]] std::vector<AlVal> xae_genv_stash(std::vector<AlVal> genv) {
  return al_at_c<6>(genv);
}

/// Reads the unique environment identity used to detect cross-environment closure calls.
[[nodiscard]] AlVal xae_genv_id(std::vector<AlVal> genv) {
  return al_at_c<7>(genv);
}

/// Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden.
[[nodiscard]] bool xae_genv_pure_p(std::vector<AlVal> genv) {
  const auto gid = xae_genv_id(genv);
  return (al_is_pair(gid) && al_eq(al_head(gid), al_sym("pure-env")));
}

/// Reads the current non-tail evaluation nesting depth for recursion-limit enforcement.
// local
[[nodiscard]] int64_t xae_genv_depth(std::vector<AlVal> genv) {
  return al_at_c<8>(genv);
}

/// Reads whether --check-contracts runtime contract checking is enabled.
[[nodiscard]] bool xae_genv_ctr(std::vector<AlVal> genv) {
  return al_truthy(al_at_c<9>(genv));
}

/// Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls.
[[nodiscard]] AlVal xae_genv_chk(std::vector<AlVal> genv) {
  return al_at_c<10>(genv);
}

/// Reads the (next-id . results-map) future memoization cache from evaluator state.
[[nodiscard]] AlVal xae_genv_fcache(std::vector<AlVal> genv) {
  return al_at_c<11>(genv);
}

/// 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body)
[[nodiscard]] bool xae_genv_barrier(std::vector<AlVal> genv) {
  return al_truthy(al_at_c<12>(genv));
}

/// Reads the current xa-try nesting depth from evaluator state (0 outside xa-try).
[[nodiscard]] int64_t xae_genv_try_depth(std::vector<AlVal> genv) {
  return al_at_c<13>(genv);
}

/// Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable).
[[nodiscard]] int64_t xae_genv_nest_try(std::vector<AlVal> genv) {
  return al_at_c<14>(genv);
}

/// Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity).
[[nodiscard]] int64_t xae_genv_arena_depth(std::vector<AlVal> genv) {
  return al_at_c<15>(genv);
}

/// Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths.
// local
[[nodiscard]] int64_t xae_genv_hot_redef(std::vector<AlVal> genv) {
  return al_at_c<16>(genv);
}

/// Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations.
// local
[[nodiscard]] bool xae_genv_plain_maps_p(std::vector<AlVal> genv) {
  return al_eq(al_at_c<17>(genv), al_sym("plain-maps"));
}

/// Returns updated evaluator state with a replaced global binding map.
[[nodiscard]] std::vector<AlVal> xae_genv_with_bindings(std::vector<AlVal> genv, XaeSymMap nb) {
  return al_put(genv, int64_t{0}, nb);
}

/// Returns updated evaluator state with a replaced local distributed node descriptor.
[[nodiscard]] std::vector<AlVal> xae_genv_with_node(std::vector<AlVal> genv, auto nn) {
  return al_put(genv, int64_t{1}, nn);
}

/// Returns updated evaluator state with a replaced remote actor peer table.
[[nodiscard]] std::vector<AlVal> xae_genv_with_peers(std::vector<AlVal> genv, AlMap np) {
  return al_put(genv, int64_t{2}, np);
}

/// Returns updated evaluator state with a replaced crashed-child pid set.
[[nodiscard]] std::vector<AlVal> xae_genv_with_crashed(std::vector<AlVal> genv, AlMap nc) {
  return al_put(genv, int64_t{3}, nc);
}

/// Returns updated evaluator state with a replaced struct/ADT metadata registry.
[[nodiscard]] std::vector<AlVal> xae_genv_with_structs(std::vector<AlVal> genv, XaeSymMap ns) {
  return al_put(genv, int64_t{5}, ns);
}

/// Returns updated evaluator state with a replaced selective-receive message stash.
[[nodiscard]] std::vector<AlVal> xae_genv_with_stash(std::vector<AlVal> genv, std::vector<AlVal> nst) {
  return al_put(genv, int64_t{6}, nst);
}

/// Returns updated evaluator state with a replaced non-tail recursion depth counter.
[[nodiscard]] std::vector<AlVal> xae_genv_with_depth(std::vector<AlVal> genv, int64_t nd) {
  return al_put(genv, int64_t{8}, nd);
}

/// Returns updated evaluator state with contract-checking mode toggled.
[[nodiscard]] std::vector<AlVal> xae_genv_with_ctr(std::vector<AlVal> genv, bool nc) {
  return al_put(genv, int64_t{9}, nc);
}

/// Returns updated evaluator state with a replaced pending typed-return check frame.
[[nodiscard]] std::vector<AlVal> xae_genv_with_chk(std::vector<AlVal> genv, auto nck) {
  return al_put(genv, int64_t{10}, nck);
}

/// Returns updated evaluator state with a replaced future memoization cache.
[[nodiscard]] std::vector<AlVal> xae_genv_with_fcache(std::vector<AlVal> genv, auto nfc) {
  return al_put(genv, int64_t{11}, nfc);
}

/// Returns updated evaluator state with the parallel-task catch-return barrier flag updated.
[[nodiscard]] std::vector<AlVal> xae_genv_with_barrier(std::vector<AlVal> genv, bool nb) {
  return al_put(genv, int64_t{12}, nb);
}

/// Returns updated evaluator state with a replaced xa-try nesting depth.
[[nodiscard]] std::vector<AlVal> xae_genv_with_try_depth(std::vector<AlVal> genv, int64_t td) {
  return al_put(genv, int64_t{13}, td);
}

/// Returns updated evaluator state with a replaced native xa-try nestability cache flag.
[[nodiscard]] std::vector<AlVal> xae_genv_with_nest_try(std::vector<AlVal> genv, int64_t nt) {
  return al_put(genv, int64_t{14}, nt);
}

/// Returns updated evaluator state with the active with-arena nesting depth updated.
[[nodiscard]] std::vector<AlVal> xae_genv_with_arena_depth(std::vector<AlVal> genv, int64_t nad) {
  return al_put(genv, int64_t{15}, nad);
}

/// Reads the running function's capability context (slot 18) without `vec-get-or` overhead.
[[nodiscard]] int64_t xae_genv_caps(std::vector<AlVal> genv) {
  if (al_len(genv) > int64_t{18}) {
    return al_at_c<18>(genv);
  } else {
    return int64_t{767};
  }
}

/// Returns updated evaluator state with a replaced capability context.
[[nodiscard]] std::vector<AlVal> xae_genv_with_caps(std::vector<AlVal> genv, int64_t c) {
  return al_put(genv, int64_t{18}, c);
}

/// Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames).
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] AlVal xae_lenv_find(K sym, std::vector<std::pair<K, V>> lenv) {
  if (al_list_empty(lenv)) {
    return nullptr;
  } else {
    const auto e0 = al_head(lenv);
    const auto r1 = al_tail(lenv);
    if (al_eq(al_head(e0), sym)) {
      return e0;
    } else if (al_list_empty(r1)) {
      return nullptr;
    } else {
      const auto e1 = al_head(r1);
      const auto r2 = al_tail(r1);
      if (al_eq(al_head(e1), sym)) {
        return e1;
      } else if (al_list_empty(r2)) {
        return nullptr;
      } else {
        const auto e2 = al_head(r2);
        const auto r3 = al_tail(r2);
        if (al_eq(al_head(e2), sym)) {
          return e2;
        } else if (al_list_empty(r3)) {
          return nullptr;
        } else {
          const auto e3 = al_head(r3);
          if (al_eq(al_head(e3), sym)) {
            return e3;
          } else {
            return xae_lenv_find(sym, al_tail(r3));
          }
        }
      }
    }
  }
}

/// Private missing-binding marker keeps bound nil distinct from an absent global.
[[nodiscard]] AlVal xae_unbound_sentinel() {
  return nullptr;
}

/// Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
/// impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
/// internal dispatcher binding must not make a first-class trait method work here but not when compiled.
// local
[[nodiscard]] AlVal xae_chk_not_trait_value(AlSym sym, auto v) {
  if (al_eq(al_at_c<0>(v()), al_sym("xae-trait-disp"))) {
    return xae_raise(al_cat("Unbound variable: ", al_str(sym)));
  } else {
    return v;
  }
}

/// Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
/// `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
// local
[[nodiscard]] AlVal xae_env_lookup(AlSym sym, XaeLenv lenv, std::vector<AlVal> genv) {
  const auto ent = xae_lenv_find(sym, lenv);
  if (al_truthy(ent)) {
    return al_tail(ent);
  } else {
    const auto v = al_map_get_or(xae_genv_bindings(genv), sym, xae_unbound_sentinel);
    if (!(al_eq(v, xae_unbound_sentinel))) {
      return v;
    } else if (al_eq(sym, true)) {
      return true;
    } else if (al_eq(sym, al_sym("nil"))) {
      return nullptr;
    } else {
      const auto spec = xae_xat_spec_lookup(sym, genv);
      if (al_is_null(spec)) {
        return xae_raise(al_cat("Unbound symbol: ", al_str(sym)));
      } else {
        return spec;
      }
    }
  }
}

/// Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d.
[[nodiscard]] bool xae_hot_bi_p(AlSym sym) {
  const auto xar_case_k = sym;
  if (al_equal(xar_case_k, al_sym("=")) || al_equal(xar_case_k, al_sym("-")) || al_equal(xar_case_k, al_sym("+")) || al_equal(xar_case_k, al_sym("*")) || al_equal(xar_case_k, al_sym("mod")) || al_equal(xar_case_k, al_sym("<")) || al_equal(xar_case_k, al_sym(">")) || al_equal(xar_case_k, al_sym("<=")) || al_equal(xar_case_k, al_sym(">=")) || al_equal(xar_case_k, al_sym("cons")) || al_equal(xar_case_k, al_sym("car")) || al_equal(xar_case_k, al_sym("cdr")) || al_equal(xar_case_k, al_sym("cadr")) || al_equal(xar_case_k, al_sym("cddr")) || al_equal(xar_case_k, al_sym("nth")) || al_equal(xar_case_k, al_sym("list")) || al_equal(xar_case_k, al_sym("apply")) || al_equal(xar_case_k, al_sym("funcall")) || al_equal(xar_case_k, al_sym("null")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("eq")) || al_equal(xar_case_k, al_sym("equal")) || al_equal(xar_case_k, al_sym("numberp")) || al_equal(xar_case_k, al_sym("symbolp")) || al_equal(xar_case_k, al_sym("pairp")) || al_equal(xar_case_k, al_sym("stringp")) || al_equal(xar_case_k, al_sym("map-get")) || al_equal(xar_case_k, al_sym("get")) || al_equal(xar_case_k, al_sym("map-put")) || al_equal(xar_case_k, al_sym("fx+")) || al_equal(xar_case_k, al_sym("fx-")) || al_equal(xar_case_k, al_sym("fx*")) || al_equal(xar_case_k, al_sym("fx=")) || al_equal(xar_case_k, al_sym("fx<")) || al_equal(xar_case_k, al_sym("fx>")) || al_equal(xar_case_k, al_sym("fx<=")) || al_equal(xar_case_k, al_sym("fx>=")) || al_equal(xar_case_k, al_sym("f64+")) || al_equal(xar_case_k, al_sym("f64-")) || al_equal(xar_case_k, al_sym("byte"))) {
    return true;
  } else {
    return false;
  }
}

/// Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed.
[[nodiscard]] std::vector<AlVal> xae_env_define_global(AlSym sym, auto val, std::vector<AlVal> genv) {
  const auto g1 = xae_genv_with_bindings(genv, al_put(xae_genv_bindings(genv), sym, val));
  if ((xae_genv_hot_redef(g1) == int64_t{0}) && xae_hot_bi_p(sym)) {
    return al_put(g1, int64_t{16}, int64_t{1});
  } else {
    return g1;
  }
}

/// Tests whether every element of a proper list satisfies a predicate (tail-recursive).
template <typename A = AlVal>
[[nodiscard]] bool xae_list_all_p(XaePred<A> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xae_list_all_p(pred, al_tail(xs));
  } else {
    return false;
  }
}

/// Tests whether any element of a proper list satisfies a predicate (tail-recursive).
template <typename A = AlVal>
[[nodiscard]] bool xae_list_any_p(XaePred<A> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xae_list_any_p(pred, al_tail(xs));
  }
}

/// Maps a function over a proper list using an accumulator (tail-recursive).
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xae_list_map_acc(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xae_list_map_acc(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails.
[[nodiscard]] int64_t xae_proper_list_len_loop(auto xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xae_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Verifies a value is a proper list and returns its length, raising a formatted error otherwise.
[[nodiscard]] int64_t xae_check_proper_list(auto xs, std::string who) {
  const auto n = xae_proper_list_len_loop(xs, int64_t{0});
  if (n < int64_t{0}) {
    return xae_raise(al_cat(who, ": expected proper list, got ", xae_format_sexp(xs)));
  } else {
    return n;
  }
}

/// Maps a runtime value to the compiler-parity type name used in error diagnostics.
[[nodiscard]] std::string xae_type_name(auto v) {
  if (al_is_null(v)) {
    return "nil";
  } else if (al_is_int(v)) {
    return "integer";
  } else if (al_is_pair(v)) {
    return "pair";
  } else if (al_is_str(v)) {
    return "string";
  } else if (al_is_sym(v)) {
    return "symbol";
  } else if (xae_futurep(v)) {
    return "object";
  } else if (al_truthy(functionp(v))) {
    return "function";
  } else if (al_is_f64(v)) {
    return "f64";
  } else if (xae_nan_map_p(v)) {
    return "map";
  } else if (xae_raw_struct_p(v)) {
    return "struct";
  } else if (al_is_vec(v)) {
    return "vec";
  } else if (al_is_map(v)) {
    return "map";
  } else if (al_truthy(slicep(v))) {
    return "slice";
  } else if (al_is_pid(v)) {
    return "pid";
  } else if (al_is_vec(v)) {
    return "i64-vec";
  } else if (al_is_vec(v)) {
    return "f64-vec";
  } else if (al_is_vec(v)) {
    return "f32-vec";
  } else if (al_is_vec(v)) {
    return "i32-vec";
  } else if (al_is_vec(v)) {
    return "u8-vec";
  } else if (al_truthy(strbufp(v))) {
    return "strbuf";
  } else {
    return "object";
  }
}

/// Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages.
[[nodiscard]] std::string xae_arity_display_name(auto fn_name) {
  if (al_is_null(fn_name) ||
    al_equal(fn_name, "") ||
    al_equal(fn_name, "<lambda>") ||
    al_equal(fn_name, "<future>")) {
    return "function";
  } else {
    return al_narrow<std::string>(fn_name);
  }
}

/// Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format.
[[nodiscard]] AlVal xae_raise_arity(auto fn_name, int64_t expected, int64_t got) {
  return xae_raise(al_cat("Arity mismatch: ", xae_arity_display_name(fn_name), " expects ", al_str(expected), ((expected == int64_t{1}) ? " argument, got " : " arguments, got "), al_str(got)));
}

/// Raises a minimum-arity mismatch error for variadic callables like funcall and apply.
[[nodiscard]] AlVal xae_raise_arity_min(auto fn_name, int64_t min_n, int64_t got) {
  return xae_raise(al_cat("Arity mismatch: ", xae_arity_display_name(fn_name), " expects at least ", al_str(min_n), ((min_n == int64_t{1}) ? " argument, got " : " arguments, got "), al_str(got)));
}

/// Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail.
[[nodiscard]] bool xae_len_gt_p(auto xs, int64_t lim) {
  if (lim <= int64_t{0}) {
    return al_is_pair(xs);
  } else if (al_is_pair(xs)) {
    return xae_len_gt_p(al_tail(xs), al_fx_sub(lim, int64_t{1}));
  } else {
    return false;
  }
}

/// Enforces zero-argument arity for nullary builtins.
[[nodiscard]] AlVal xae_arity0(auto args, [[maybe_unused]] auto name) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    return xae_raise_arity("function", int64_t{0}, xae_proper_list_len_loop(args, int64_t{0}));
  }
}

/// Enforces unary arity and extracts the single argument for 1-arg builtins.
[[nodiscard]] AlVal xae_arity1(auto args, [[maybe_unused]] auto name) {
  if (al_is_pair(args) && al_is_null(al_tail(args))) {
    return al_head(args);
  } else {
    return xae_raise_arity("function", int64_t{1}, xae_proper_list_len_loop(args, int64_t{0}));
  }
}

/// Enforces binary arity for 2-arg builtins.
[[nodiscard]] AlVal xae_arity2(auto args, [[maybe_unused]] auto name) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    return args;
  } else {
    return xae_raise_arity("function", int64_t{2}, xae_proper_list_len_loop(args, int64_t{0}));
  }
}

/// Enforces ternary arity for 3-arg builtins.
[[nodiscard]] AlVal xae_arity3(auto args, [[maybe_unused]] auto name) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_tail(al_tail(al_tail(args))))) {
    return args;
  } else {
    return xae_raise_arity("function", int64_t{3}, xae_proper_list_len_loop(args, int64_t{0}));
  }
}

/// Enforces 4-argument arity for 4-arg builtins.
[[nodiscard]] AlVal xae_arity4(auto args, [[maybe_unused]] auto name) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_pair(al_tail(al_tail(al_tail(args)))) &&
    al_is_null(al_tail(al_tail(al_tail(al_tail(args)))))) {
    return args;
  } else {
    return xae_raise_arity("function", int64_t{4}, xae_proper_list_len_loop(args, int64_t{0}));
  }
}

/// Validates that a builtin argument is an integer (fixnum or BigInt).
[[nodiscard]] AlVal xae_expect_int(auto v, [[maybe_unused]] auto name) {
  if (al_is_int(v)) {
    return v;
  } else {
    return xae_raise("Expected integer");
  }
}

/// Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity.
[[nodiscard]] AlVal xae_expect_idx(auto v, [[maybe_unused]] auto name) {
  if (al_is_int(v) && al_truthy(xae_fix61p(v))) {
    return v;
  } else {
    return xae_raise("Expected integer");
  }
}

/// Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds.
[[nodiscard]] AlVal xae_expect_cidx(auto v, [[maybe_unused]] auto name) {
  if (al_is_int(v) && al_truthy(xae_fix61p(v))) {
    return v;
  } else {
    return xae_raise("Index out of bounds");
  }
}

/// Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error.
[[nodiscard]] AlVal xae_expect_i64(auto v, [[maybe_unused]] auto name) {
  if (al_truthy(xae_fix64p(v))) {
    return v;
  } else if (al_is_int(v)) {
    return xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
  } else {
    return xae_raise(al_cat("Type error: expected i64, got ", xae_type_name(v)));
  }
}

/// Validates that a builtin argument is a string.
[[nodiscard]] AlVal xae_expect_str(auto v, [[maybe_unused]] auto name) {
  if (al_is_str(v)) {
    return v;
  } else {
    return xae_raise("Expected string");
  }
}

/// Validates that an argument is a vector, matching compiled runtime error messages per caller builtin.
[[nodiscard]] AlVal xae_expect_vec(auto v, auto name) {
  if (xae_vecp(v)) {
    return v;
  } else if (al_equal(name, "vec-ref") || al_equal(name, "vec-set")) {
    return xae_raise(al_cat(name, " expects vec, got ", xae_type_name(v)));
  } else if (al_equal(name, "vec-len")) {
    return xae_raise("Index out of bounds");
  } else if (al_equal(name, "pmap-vec")) {
    return xae_raise("Runtime type error");
  } else {
    return xae_raise("Expected vector");
  }
}

/// Validates that a builtin argument is a map.
[[nodiscard]] AlVal xae_expect_map(auto v, [[maybe_unused]] auto name) {
  if (xae_mapp(v)) {
    return v;
  } else {
    return xae_raise("Expected map");
  }
}

/// Validates that a builtin argument is an actor pid.
[[nodiscard]] AlVal xae_expect_pid(auto v, [[maybe_unused]] auto name) {
  if (al_is_pid(v)) {
    return v;
  } else {
    return xae_raise("Expected pid");
  }
}

/// Validates that a builtin argument is a byte slice.
[[nodiscard]] AlVal xae_expect_slice(auto v, [[maybe_unused]] auto name) {
  if (al_truthy(slicep(v))) {
    return v;
  } else {
    return xae_raise("Expected slice");
  }
}

/// Validates that an argument is numeric (f64 or integer) with caller-specific type error parity.
[[nodiscard]] AlVal xae_expect_f64num(auto v, auto name) {
  if (al_is_f64(v) || al_is_int(v)) {
    return v;
  } else if (al_equal(name, "f64-vec-from-list") || al_equal(name, "f64-vec-set")) {
    return xae_raise(al_cat("expected an f64 value, got ", xae_type_name(v)));
  } else {
    return xae_raise("Expected integer");
  }
}

/// Validates that a proper list contains only strings.
[[nodiscard]] AlVal xae_check_str_list(auto xs, auto who) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_expect_str(al_head(xs), who));
    return xae_check_str_list(al_tail(xs), who);
  } else {
    return xae_raise(al_cat(who, " expects proper list of strings"));
  }
}

/// Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics.
[[nodiscard]] AlVal xae_check_str_list_long(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_str(al_head(xs))) {
      return xae_check_str_list_long(al_tail(xs));
    } else {
      return xae_raise(al_cat("string-append expects strings, got ", xae_type_name(al_head(xs))));
    }
  } else {
    return xae_raise("Expected string");
  }
}

/// Validates that a proper list contains only symbols (used by export and macro forms).
[[nodiscard]] AlVal xae_check_sym_list(auto xs, auto who) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_sym(al_head(xs))) {
      return xae_check_sym_list(al_tail(xs), who);
    } else {
      return xae_raise(al_cat(who, " expects symbol, got ", xae_format_sexp(al_head(xs))));
    }
  } else {
    return xae_raise(al_cat(who, " expects proper list of symbols"));
  }
}

/// Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes.
[[nodiscard]] std::string xae_esc_char(int64_t cc, std::string ch) {
  const auto xar_case_k = cc;
  switch (al_int(xar_case_k)) {
    case int64_t{92}:
    {
      return "\\\\";
    }
    case int64_t{34}:
    {
      return "\\\"";
    }
    case int64_t{10}:
    {
      return "\\n";
    }
    case int64_t{9}:
    {
      return "\\t";
    }
    case int64_t{13}:
    {
      return "\\r";
    }
    default: {
      return ch;
    }
  }
}

/// Tail-recursively scans string bytes and wraps the escaped text in double quotes.
[[nodiscard]] std::string xae_esc_loop(std::string s, int64_t idx, int64_t lim, XaeStrList acc) {
  if (idx >= lim) {
    return al_bytes_concat(al_reverse(al_cons("\"", acc)));
  } else {
    const auto cc = al_at(s, idx);
    const auto rep = [&]() -> AlVal {
      if ((cc == int64_t{92}) ||
        (cc == int64_t{34}) ||
        (cc == int64_t{10}) ||
        (cc == int64_t{9}) ||
        (cc == int64_t{13})) {
        return xae_esc_char(cc, "");
      } else {
        return al_string_ref(s, idx);
      }
    }();
    return xae_esc_loop(s, al_fx_add(idx, int64_t{1}), lim, al_cons(rep, acc));
  }
}

/// Formats a string as a double-quoted Lisp literal with standard backslash escapes.
[[nodiscard]] std::string xae_escape_str(std::string s) {
  return xae_esc_loop(s, int64_t{0}, al_len(s), XaeStrList{"\""});
}

/// Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax.
[[nodiscard]] bool xae_is_quote_form(auto v) {
  return (al_is_pair(v) &&
    al_eq(al_head(v), al_sym("quote")) &&
    al_is_pair(al_tail(v)) &&
    al_is_null(al_tail(al_tail(v))));
}

/// Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr).
[[nodiscard]] std::pair<std::vector<AlVal>, AlVal> xae_collect_list(auto cur, std::vector<AlVal> acc) {
  if (al_is_pair(cur)) {
    return xae_collect_list(al_tail(cur), al_cons(al_head(cur), acc));
  } else {
    return std::pair<std::vector<AlVal>, AlVal>{acc, cur};
  }
}

/// Pushes reversed list elements separated by spaces onto the iterative formatter work stack.
[[nodiscard]] XaeTaggedList xae_push_rev_elems(std::vector<AlVal> relems, XaeTaggedList stk) {
  if (al_list_empty(relems)) {
    return stk;
  } else {
    const auto s1 = al_cons(al_cons(int64_t{1}, al_head(relems)), stk);
    const auto nxt = al_tail(relems);
    if (al_list_empty(nxt)) {
      return s1;
    } else {
      return xae_push_rev_elems(nxt, al_cons(al_cons(int64_t{0}, " "), s1));
    }
  }
}

/// Pushes vector elements in index order separated by spaces onto the iterative formatter stack.
[[nodiscard]] XaeTaggedList xae_push_vec_elems(std::vector<AlVal> v, int64_t idx, XaeTaggedList stk) {
  if (idx < int64_t{0}) {
    return stk;
  } else {
    const auto s1 = al_cons(al_cons(int64_t{1}, al_at(v, idx)), stk);
    if (idx == int64_t{0}) {
      return s1;
    } else {
      return xae_push_vec_elems(v, al_fx_sub(idx, int64_t{1}), al_cons(al_cons(int64_t{0}, " "), s1));
    }
  }
}

/// Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>.
[[nodiscard]] std::string xae_fmt_loop(XaeTaggedList stk, XaeStrList out) {
  if (al_list_empty(stk)) {
    return al_bytes_concat(al_reverse(out));
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    const auto item = al_tail(top);
    if (tag == int64_t{0}) {
      return xae_fmt_loop(rem, al_cons(item, out));
    } else if (al_is_null(item)) {
      return xae_fmt_loop(rem, al_cons("nil", out));
    } else if (al_is_sym(item)) {
      return xae_fmt_loop(rem, al_cons(xa_std_sym_repr(al_str(item)), out));
    } else if (al_is_int(item)) {
      return xae_fmt_loop(rem, al_cons(al_str(item), out));
    } else if (al_is_str(item)) {
      return xae_fmt_loop(rem, al_cons(xae_escape_str(item), out));
    } else if (xae_nan_map_p(item)) {
      return xae_fmt_loop(rem, al_cons(al_cat("#<map:", al_str(xae_map_len_val(item)), ">"), out));
    } else if (xae_raw_struct_p(item)) {
      const auto iv = xae_raw_struct_inner(item);
      const auto n = al_len(iv);
      const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
      const auto s2 = xae_push_vec_elems(iv, al_fx_sub(n, int64_t{1}), s1);
      return xae_fmt_loop(s2, al_cons("#(", out));
    } else if (al_is_vec(item)) {
      const auto n = al_len(item);
      const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
      const auto s2 = xae_push_vec_elems(item, al_fx_sub(n, int64_t{1}), s1);
      return xae_fmt_loop(s2, al_cons("#(", out));
    } else if (al_is_map(item)) {
      return xae_fmt_loop(rem, al_cons(al_cat("#<map:", al_str(al_len(item)), ">"), out));
    } else if (al_is_pid(item)) {
      return xae_fmt_loop(rem, al_cons(al_format_sexp(item), out));
    } else if (al_is_f64(item)) {
      return xae_fmt_loop(rem, al_cons(al_str(item), out));
    } else if (al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item)) {
      return xae_fmt_loop(rem, al_cons(al_format_sexp(item), out));
    } else if (al_truthy(slicep(item))) {
      return xae_fmt_loop(rem, al_cons(xae_escape_str(al_str(item)), out));
    } else if (al_truthy(functionp(item))) {
      return xae_fmt_loop(rem, al_cons((xae_futurep(item) ? "#<future>" : "#<fn>"), out));
    } else if (al_is_pair(item)) {
      if (xae_is_quote_form(item)) {
        return xae_fmt_loop(
          al_cons(al_cons(int64_t{1}, al_head(al_tail(item))), rem),
          al_cons("'", out)
        );
      } else {
        const auto col = xae_collect_list(item, {});
        const auto relems = al_head(col);
        const auto tail = al_tail(col);
        const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
        const auto s2 = al_if(al_is_null(tail), [&]() { return s1; }, [&]() { return al_cons(al_cons(int64_t{0}, " . "), al_cons(al_cons(int64_t{1}, tail), s1)); });
        const auto s3 = xae_push_rev_elems(relems, s2);
        return xae_fmt_loop(s3, al_cons("(", out));
      }
    } else {
      return xae_fmt_loop(rem, al_cons("#<obj>", out));
    }
  }
}

/// Formats any Alien runtime value into its canonical S-expression string representation.
[[nodiscard]] std::string xae_format_sexp(auto val) {
  return xae_fmt_loop(XaeTaggedList{al_cons(int64_t{1}, val)}, {});
}

/// Tail-recursively builds an indentation string using 8-space chunks to minimize consing.
[[nodiscard]] std::string xae_spaces_loop(int64_t n, XaeStrList acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else if (n >= int64_t{8}) {
    return xae_spaces_loop(al_fx_sub(n, int64_t{8}), al_cons("        ", acc));
  } else {
    return xae_spaces_loop(al_fx_sub(n, int64_t{1}), al_cons(" ", acc));
  }
}

/// Returns a string of n ASCII spaces for pretty-printer indentation.
[[nodiscard]] std::string xae_spaces(int64_t n) {
  return xae_spaces_loop(n, {});
}

/// Formats a list of values with xae-format-sexp joined by a fixed separator string.
[[nodiscard]] std::string xae_fmt_list_sep(std::vector<AlVal> xs, std::string sep, XaeStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = xae_format_sexp(al_head(xs));
    const auto nxt = al_tail(xs);
    if (al_list_empty(nxt)) {
      return al_bytes_concat(al_reverse(al_cons(s, acc)));
    } else {
      return xae_fmt_list_sep(nxt, sep, al_cons(sep, al_cons(s, acc)));
    }
  }
}

/// Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad.
[[nodiscard]] std::string xae_fmt_pretty_items(std::vector<AlVal> xs, int64_t ind, std::string pad, XaeStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = al_cat(pad, xae_format_pretty(al_head(xs), ind));
    return xae_fmt_pretty_items(al_tail(xs), ind, pad, al_cons(s, acc));
  }
}

/// 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program.
[[nodiscard]] std::string xae_format_pretty(auto val, int64_t ind) {
  if (al_is_pair(val) &&
    (al_eq(al_head(val), al_sym("defun")) ||
      al_eq(al_head(val), al_sym("defun-local")) ||
      al_eq(al_head(val), al_sym("def")) ||
      al_eq(al_head(val), al_sym("def-")))) {
    const auto n = xae_proper_list_len_loop(val, int64_t{0});
    if (n >= int64_t{4}) {
      const auto kw = al_str(al_head(val));
      const auto nm = xae_format_sexp(al_nth(int64_t{1}, val));
      const auto ps = al_nth(int64_t{2}, val);
      const auto pstr = xae_format_sexp(ps);
      const auto body = al_tail(al_tail(al_tail(val)));
      const auto hdr = al_cat("(", kw, " ", nm, " ", pstr);
      const auto flat = al_cat(hdr, " ", xae_fmt_list_sep(body, " ", {}), ")");
      if (al_fx_add(al_len(flat), ind) <= int64_t{88}) {
        return flat;
      } else {
        const auto nind = al_fx_add(ind, int64_t{2});
        const auto pad = al_cat("\n", xae_spaces(nind));
        return al_cat(hdr, xae_fmt_pretty_items(body, nind, pad, {}), ")");
      }
    } else {
      return xae_format_sexp(val);
    }
  } else {
    const auto flat = xae_format_sexp(val);
    if ((al_fx_add(al_len(flat), ind) <= int64_t{88}) || (!al_is_pair(val))) {
      return flat;
    } else {
      const auto n = xae_proper_list_len_loop(val, int64_t{0});
      if (n < int64_t{0}) {
        return flat;
      } else {
        const auto hd = al_head(val);
        const auto nind = al_fx_add(ind, int64_t{2});
        const auto pad = al_cat("\n", xae_spaces(nind));
        if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
          (n >= int64_t{3}) &&
          al_is_pair(al_nth(int64_t{1}, val))) {
          const auto kw = al_str(hd);
          const auto bnds = al_nth(int64_t{1}, val);
          const auto bindind = al_fx_add(ind, (al_eq(hd, al_sym("let")) ? int64_t{6} : int64_t{10}));
          const auto bpad = al_cat("\n", xae_spaces(bindind));
          const auto first_b = xae_format_pretty(al_head(bnds), bindind);
          const auto rest_b = xae_fmt_pretty_items(al_tail(bnds), bindind, bpad, {});
          const auto body = al_tail(al_tail(val));
          return al_cat("(", kw, " (", first_b, rest_b, ")", xae_fmt_pretty_items(body, nind, pad, {}), ")");
        } else if (al_eq(hd, al_sym("if")) && ((n == int64_t{3}) || (n == int64_t{4}))) {
          const auto tst = xae_format_pretty(al_nth(int64_t{1}, val), al_fx_add(ind, int64_t{4}));
          const auto thn = xae_format_pretty(al_nth(int64_t{2}, val), nind);
          if (n == int64_t{4}) {
            return al_cat("(if ", tst, pad, thn, pad, xae_format_pretty(al_nth(int64_t{3}, val), nind), ")");
          } else {
            return al_cat("(if ", tst, pad, thn, ")");
          }
        } else if (al_eq(hd, al_sym("progn")) && (n >= int64_t{2})) {
          return al_cat("(progn", xae_fmt_pretty_items(al_tail(val), nind, pad, {}), ")");
        } else {
          return flat;
        }
      }
    }
  }
}

/// Formats top-level forms separated by blank lines with a single trailing newline.
[[nodiscard]] std::string xae_format_program_loop(std::vector<AlVal> forms, XaeStrList acc) {
  if (al_list_empty(forms)) {
    return al_bytes_concat(al_reverse(al_cons("\n", acc)));
  } else {
    const auto s = xae_format_pretty(al_head(forms), int64_t{0});
    const auto nxt = al_tail(forms);
    if (al_list_empty(nxt)) {
      return xae_format_program_loop(nxt, al_cons(s, acc));
    } else {
      return xae_format_program_loop(nxt, al_cons("\n\n", al_cons(s, acc)));
    }
  }
}

/// Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
/// compiled code.
[[nodiscard]] std::string xae_format_program(auto forms) {
  if (xae_proper_list_len_loop(forms, int64_t{0}) < int64_t{0}) {
    return xae_raise("Expected pair");
  } else if (al_is_null(forms)) {
    return "";
  } else {
    return xae_format_program_loop(al_narrow<std::vector<AlVal>>(forms), {});
  }
}

/// Finds the terminating newline of a comment without allocating a substring.
// local
[[nodiscard]] int64_t xae_skip_comment(std::string s, int64_t idx, int64_t n) {
  const auto end = al_bytes_find_byte(s, idx, int64_t{10});
  if (end < int64_t{0}) {
    return n;
  } else {
    return end;
  }
}

/// Translates backslash escape characters inside string and |symbol| literals.
[[nodiscard]] std::string xae_unesc_char(int64_t cc, std::string ch) {
  const auto xar_case_k = cc;
  switch (al_int(xar_case_k)) {
    case int64_t{110}:
    {
      return "\n";
    }
    case int64_t{116}:
    {
      return "\t";
    }
    case int64_t{114}:
    {
      return "\r";
    }
    case int64_t{34}:
    {
      return "\"";
    }
    case int64_t{92}:
    {
      return "\\";
    }
    default: {
      return ch;
    }
  }
}

/// Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF.
[[nodiscard]] std::pair<int64_t, std::string> xae_scan_str(std::string s, int64_t idx, int64_t n, int64_t seg_start, XaeStrList acc, int64_t term) {
  if (idx >= n) {
    return xae_raise(((term == int64_t{34}) ? al_str("Unterminated string literal") : al_str("Unterminated |symbol|")));
  } else {
    const auto cc = al_at(s, idx);
    if (cc == term) {
      const auto acc2 = al_if((idx > seg_start), [&]() { return al_cons(al_sub(s, seg_start, idx), acc); }, [&]() { return acc; });
      return std::pair<int64_t, std::string>{al_fx_add(idx, int64_t{1}), al_bytes_concat(al_reverse(acc2))};
    } else if ((cc == int64_t{92}) && (al_fx_add(idx, int64_t{1}) < n)) {
      const auto acc2 = al_if((idx > seg_start), [&]() { return al_cons(al_sub(s, seg_start, idx), acc); }, [&]() { return acc; });
      const auto ncc = al_at(s, al_fx_add(idx, int64_t{1}));
      const auto rep = [&]() -> AlVal {
        if ((ncc == int64_t{110}) ||
          (ncc == int64_t{116}) ||
          (ncc == int64_t{114}) ||
          (ncc == int64_t{34}) ||
          (ncc == int64_t{92})) {
          return xae_unesc_char(ncc, "");
        } else {
          return al_string_ref(s, al_fx_add(idx, int64_t{1}));
        }
      }();
      return xae_scan_str(
        s,
        al_fx_add(idx, int64_t{2}),
        n,
        al_fx_add(idx, int64_t{2}),
        al_cons(rep, acc2),
        term
      );
    } else {
      return xae_scan_str(s, al_fx_add(idx, int64_t{1}), n, seg_start, acc, term);
    }
  }
}

/// Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
/// Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
// local
[[nodiscard]] XaeTaggedList xae_tok_loop(std::string s, int64_t start, int64_t n, XaeTaggedList acc) {
  const auto idx = al_bytes_skip_ws(s, start);
  if (idx >= n) {
    return acc;
  } else {
    const auto cc = al_at(s, idx);
    const auto next = al_fx_add(idx, int64_t{1});
    const auto xar_case_k = cc;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{59}:
        {
          return xae_tok_loop(s, xae_skip_comment(s, next, n), n, acc);
        }
        case int64_t{35}:
        {
          if ((next < n) && (al_at(s, next) == int64_t{40})) {
            return xae_tok_loop(s, al_fx_add(next, int64_t{1}), n, al_cons(sexp(int64_t{6}), acc));
          } else {
            return xae_tok_atom(s, idx, next, n, acc);
          }
        }
        case int64_t{40}:
        {
          return xae_tok_loop(s, next, n, al_cons(sexp(int64_t{1}), acc));
        }
        case int64_t{41}:
        {
          return xae_tok_loop(s, next, n, al_cons(sexp(int64_t{2}), acc));
        }
        case int64_t{39}:
        {
          return xae_tok_loop(s, next, n, al_cons(sexp(int64_t{3}), acc));
        }
        case int64_t{96}:
        {
          return xae_tok_loop(s, next, n, al_cons(sexp(int64_t{7}), acc));
        }
        case int64_t{44}:
        {
          if ((next < n) && (al_at(s, next) == int64_t{64})) {
            return xae_tok_loop(s, al_fx_add(next, int64_t{1}), n, al_cons(sexp(int64_t{9}), acc));
          } else {
            return xae_tok_loop(s, next, n, al_cons(sexp(int64_t{8}), acc));
          }
        }
        case int64_t{34}:
        {
          const auto res = xae_scan_str(s, next, n, next, {}, int64_t{34});
          return xae_tok_loop(s, al_head(res), n, al_cons(al_cons(int64_t{4}, al_tail(res)), acc));
        }
        case int64_t{124}:
        {
          const auto res = xae_scan_str(s, next, n, next, {}, int64_t{124});
          return xae_tok_loop(s, al_head(res), n, al_cons(al_cons(int64_t{10}, al_tail(res)), acc));
        }
        default: break;
      }
    }
    return xae_tok_atom(s, idx, next, n, acc);
  }
}

/// Scans the remaining bytes of a bare atom with the runtime reader's delimiter set.
// local
[[nodiscard]] XaeTaggedList xae_tok_atom(std::string s, int64_t idx, int64_t next, int64_t n, XaeTaggedList acc) {
  const auto end = al_bytes_scan_atom(s, next);
  return xae_tok_loop(s, end, n, al_cons(al_cons(int64_t{5}, al_sub(s, idx, end)), acc));
}

/// Checks whether every byte in a string slice is an ASCII decimal digit.
[[nodiscard]] bool xae_all_digits(std::string s, int64_t idx, int64_t n) {
  if (idx >= n) {
    return true;
  } else {
    const auto cc = al_at(s, idx);
    if ((cc < int64_t{48}) || (cc > int64_t{57})) {
      return false;
    } else {
      return xae_all_digits(s, al_fx_add(idx, int64_t{1}), n);
    }
  }
}

/// Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing.
[[nodiscard]] bool xae_is_int_str(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) && (n > int64_t{1})) {
      return xae_all_digits(s, int64_t{1}, n);
    } else {
      return xae_all_digits(s, int64_t{0}, n);
    }
  }
}

/// f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
/// "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
/// Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
[[nodiscard]] int64_t xae_fl_digits(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xae_fl_digits(s, (i + int64_t{1}), n);
    } else {
      return i;
    }
  }
}

/// Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits.
[[nodiscard]] int64_t xae_fl_exp_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (al_equal(al_at(s, i), int64_t{101}) || al_equal(al_at(s, i), int64_t{69}))) {
    const auto j = [&]() -> AlVal {
      if (((i + int64_t{1}) < n) &&
        (al_equal(al_at(s, (i + int64_t{1})), int64_t{45}) ||
          al_equal(al_at(s, (i + int64_t{1})), int64_t{43}))) {
        return (i + int64_t{2});
      } else {
        return (i + int64_t{1});
      }
    }();
    const auto k = xae_fl_digits(s, j, n);
    if (al_equal(k, j)) {
      return int64_t{-1};
    } else {
      return k;
    }
  } else {
    return i;
  }
}

/// Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols.
[[nodiscard]] bool xae_fl_lit_p(std::string s) {
  const auto n = al_len(s);
  const auto c0 = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(s); }, [&]() { return int64_t{0}; });
  const auto i1 = ((al_equal(c0, int64_t{45}) || al_equal(c0, int64_t{43})) ? int64_t{1} : int64_t{0});
  const auto e1 = xae_fl_digits(s, i1, n);
  if (al_equal(e1, i1)) {
    return false;
  } else {
    const auto dot = ((e1 < n) && al_equal(al_at(s, e1), int64_t{46}));
    const auto e2 = al_if(al_truthy(dot), [&]() { return xae_fl_digits(s, (e1 + int64_t{1}), n); }, [&]() { return e1; });
    if (al_truthy(dot) && al_equal(e2, (e1 + int64_t{1}))) {
      return false;
    } else {
      const auto e3 = xae_fl_exp_end(s, e2, n);
      return (al_equal(e3, n) && (al_truthy(dot) || (e3 > e2)));
    }
  }
}

/// Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols.
// local
[[nodiscard]] AlVal xae_parse_atom(std::string s) {
  const auto n = al_len(s);
  const auto cc = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(s); }, [&]() { return int64_t{0}; });
  if ((n == int64_t{1}) && ((cc == int64_t{116}) || (cc == int64_t{84}))) {
    return true;
  } else if ((n == int64_t{3}) &&
    ((cc == int64_t{110}) || (cc == int64_t{78})) &&
    al_equal(al_string_downcase(s), "nil")) {
    return nullptr;
  } else if ((cc == int64_t{45}) || (cc == int64_t{43}) || ((cc >= int64_t{48}) && (cc <= int64_t{57}))) {
    if (xae_is_int_str(s)) {
      return al_int(s);
    } else if (xae_fl_lit_p(s)) {
      return al_f64(s);
    } else {
      return al_sym(s);
    }
  } else if ((n == int64_t{1}) && (cc == int64_t{46})) {
    return xae_dot_marker();
  } else {
    return al_sym(s);
  }
}

/// Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward.
[[nodiscard]] AlVal xae_wrap_quotes(auto val, std::vector<int64_t> qs) {
  if (al_list_empty(qs)) {
    return val;
  } else {
    const auto q = al_head(qs);
    if (q == int64_t{7}) {
      return xae_wrap_quotes(al_list(al_sym("quasiquote"), val), al_tail(qs));
    } else if (q == int64_t{8}) {
      return xae_wrap_quotes(al_list(al_sym("unquote"), val), al_tail(qs));
    } else if (q == int64_t{9}) {
      return xae_wrap_quotes(al_list(al_sym("unquote-splicing"), val), al_tail(qs));
    } else {
      return xae_wrap_quotes(al_list(al_sym("quote"), val), al_tail(qs));
    }
  }
}

/// A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
/// (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
[[nodiscard]] double xae_dot_marker() {
  return (al_f64(int64_t{0}) / al_f64(int64_t{0}));
}

/// Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token.
[[nodiscard]] bool xae_dot_p(auto x) {
  return (al_is_f64(x) && (!(x == x)));
}

/// Converts a non-structural dotted-pair sentinel back into the ordinary symbol '.
[[nodiscard]] AlVal xae_undot(auto x) {
  if (xae_dot_p(x)) {
    return al_sym(".");
  } else {
    return x;
  }
}

/// Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols.
[[nodiscard]] std::vector<AlVal> xae_fix_dots(std::vector<AlVal> ritems, std::vector<AlVal> acc) {
  if (al_list_empty(ritems)) {
    return acc;
  } else {
    return xae_fix_dots(al_tail(ritems), al_cons(xae_undot(al_head(ritems)), acc));
  }
}

/// Reverses elements before a penultimate dot onto the dotted tail cdr.
[[nodiscard]] AlVal xae_build_dotted_rev(std::vector<AlVal> ritems, auto acc) {
  if (al_list_empty(ritems)) {
    return acc;
  } else {
    return xae_build_dotted_rev(al_tail(ritems), al_cons(xae_undot(al_head(ritems)), acc));
  }
}

/// Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b).
[[nodiscard]] bool xae_has_dot_penult(std::vector<AlVal> ritems) {
  return (al_is_pair(ritems) &&
    al_is_pair(al_tail(ritems)) &&
    al_is_pair(al_tail(al_tail(ritems))) &&
    xae_dot_p(al_head(al_tail(ritems))));
}

/// Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals.
[[nodiscard]] AlVal xae_close_frame(int64_t fkind, std::vector<AlVal> ritems) {
  if (fkind == int64_t{2}) {
    if (xae_has_dot_penult(ritems)) {
      return xae_raise("Dotted pair syntax not allowed inside vector literal");
    } else {
      return al_vec_from_list(xae_fix_dots(ritems, {}));
    }
  } else if (xae_has_dot_penult(ritems)) {
    return xae_build_dotted_rev(al_tail(al_tail(ritems)), xae_undot(al_head(ritems)));
  } else {
    return xae_fix_dots(ritems, {});
  }
}

/// Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame.
// local
[[nodiscard]] std::vector<AlVal> xae_parse_attach(auto val, std::vector<std::vector<AlVal>> stk, std::vector<int64_t> kstk, std::vector<std::vector<int64_t>> qstk, XaeTaggedList toks) {
  const auto qs = al_head(qstk);
  if (al_is_null(qs)) {
    return xae_parse_loop(toks, al_cons(al_cons(val, al_head(stk)), al_tail(stk)), kstk, qstk);
  } else {
    const auto w = xae_wrap_quotes(xae_undot(val), qs);
    return xae_parse_loop(
      toks,
      al_cons(al_cons(w, al_head(stk)), al_tail(stk)),
      kstk,
      al_cons(nullptr, al_tail(qstk))
    );
  }
}

/// kstk kinds: 0=TOP, 1=LIST, 2=VEC
/// Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
// local
[[nodiscard]] std::vector<AlVal> xae_parse_loop(XaeTaggedList toks, std::vector<std::vector<AlVal>> stk, std::vector<int64_t> kstk, std::vector<std::vector<int64_t>> qstk) {
  if (al_list_empty(toks)) {
    if (al_is_pair(al_tail(stk)) || (!al_is_null(al_head(qstk)))) {
      return xae_raise("Unclosed '(' or '#(' or dangling quote");
    } else {
      return xae_fix_dots(al_head(stk), {});
    }
  } else {
    const auto tok = al_head(toks);
    const auto rem = al_tail(toks);
    const auto kind = al_head(tok);
    const auto val = al_tail(tok);
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{3}:
        {
          return xae_parse_loop(
            rem,
            stk,
            kstk,
            al_cons(al_cons(int64_t{3}, al_head(qstk)), al_tail(qstk))
          );
        }
        case int64_t{7}:
        {
          return xae_parse_loop(
            rem,
            stk,
            kstk,
            al_cons(al_cons(int64_t{7}, al_head(qstk)), al_tail(qstk))
          );
        }
        case int64_t{8}:
        {
          return xae_parse_loop(
            rem,
            stk,
            kstk,
            al_cons(al_cons(int64_t{8}, al_head(qstk)), al_tail(qstk))
          );
        }
        case int64_t{9}:
        {
          return xae_parse_loop(
            rem,
            stk,
            kstk,
            al_cons(al_cons(int64_t{9}, al_head(qstk)), al_tail(qstk))
          );
        }
        case int64_t{1}:
        {
          return xae_parse_loop(
            rem,
            al_cons(nullptr, stk),
            al_cons(int64_t{1}, kstk),
            al_cons(nullptr, qstk)
          );
        }
        case int64_t{6}:
        {
          return xae_parse_loop(
            rem,
            al_cons(nullptr, stk),
            al_cons(int64_t{2}, kstk),
            al_cons(nullptr, qstk)
          );
        }
        case int64_t{2}:
        {
          if (al_list_empty(al_tail(stk))) {
            return xae_raise("Unexpected ')'");
          } else if (!al_is_null(al_head(qstk))) {
            return xae_raise("Dangling quote before ')'");
          } else {
            const auto closed = xae_close_frame(al_head(kstk), al_head(stk));
            return xae_parse_attach(closed, al_tail(stk), al_tail(kstk), al_tail(qstk), rem);
          }
        }
        case int64_t{4}:
        {
          return xae_parse_attach(val, stk, kstk, qstk, rem);
        }
        case int64_t{10}:
        {
          return xae_parse_attach(al_sym(val), stk, kstk, qstk, rem);
        }
        default: break;
      }
    }
    return xae_parse_attach(xae_parse_atom(val), stk, kstk, qstk, rem);
  }
}

/// Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order.
// local
[[nodiscard]] XaeTaggedList xae_intern_toks(XaeTaggedList toks, AlMap m, XaeTaggedList acc) {
  if (al_list_empty(toks)) {
    return acc;
  } else {
    const auto tok = al_head(toks);
    const auto kind = al_head(tok);
    const auto val = al_tail(tok);
    if (kind == int64_t{4}) {
      const auto hit = al_get(m, val);
      if (al_is_null(hit)) {
        return xae_intern_toks(al_tail(toks), al_put(m, val, val), al_cons(tok, acc));
      } else {
        return xae_intern_toks(al_tail(toks), m, al_cons(al_cons(int64_t{4}, hit), acc));
      }
    } else if ((kind == int64_t{5}) && (al_len(val) >= int64_t{19}) && xae_is_int_str(val)) {
      const auto key = al_list(al_sym("big"), val);
      const auto hit = al_get(m, key);
      const auto n = al_if(al_is_null(hit), [&]() { return al_int(val); }, [&]() { return hit; });
      return xae_intern_toks(
        al_tail(toks),
        al_if(al_is_null(hit), [&]() { return al_put(m, key, n); }, [&]() { return m; }),
        al_cons(al_cons(int64_t{4}, n), acc)
      );
    } else {
      return xae_intern_toks(al_tail(toks), m, al_cons(tok, acc));
    }
  }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
[[nodiscard]] int64_t xae_skip_shebang(std::string s, int64_t n) {
  if ((n >= int64_t{2}) && (al_at_c<0>(s) == int64_t{35}) && (al_at_c<1>(s) == int64_t{33})) {
    const auto nl = xae_skip_comment(s, int64_t{2}, n);
    if (nl < n) {
      return al_fx_add(nl, int64_t{1});
    } else {
      return n;
    }
  } else {
    return int64_t{0};
  }
}

/// Pushes vector elements onto a worklist stack for the O(1)-stack interning scan.
// local
[[nodiscard]] AlVal xae_intern_push_vec_raw(std::vector<AlVal> v, int64_t i, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_intern_push_vec_raw(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), stk));
  }
}

/// O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning.
// local
[[nodiscard]] bool xae_intern_need_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_str(x)) {
      return true;
    } else if (al_is_pair(x)) {
      return xae_intern_need_p(al_cons(al_head(x), al_cons(al_tail(x), rest)));
    } else if (al_is_int(x) && (!al_truthy(xae_fix61p(x)))) {
      return true;
    } else if (al_is_vec(x)) {
      return xae_intern_need_p(xae_intern_push_vec_raw(x, al_fx_sub(al_len(x), int64_t{1}), rest));
    } else {
      return xae_intern_need_p(rest);
    }
  }
}

/// Counts cons cells along the spine of a possibly improper list (O(1) stack).
// local
[[nodiscard]] int64_t xae_intern_list_len(auto x, int64_t n) {
  if (al_is_pair(x)) {
    return xae_intern_list_len(al_tail(x), al_fx_add(n, int64_t{1}));
  } else {
    return n;
  }
}

/// Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack).
// local
[[nodiscard]] AlVal xae_intern_list_tail(auto x) {
  if (al_is_pair(x)) {
    return xae_intern_list_tail(al_tail(x));
  } else {
    return x;
  }
}

/// Collects the spine elements of a possibly improper list in reverse order (O(1) stack).
// local
[[nodiscard]] AlVal xae_intern_rev_spine(auto x, auto acc) {
  if (al_is_pair(x)) {
    return xae_intern_rev_spine(al_tail(x), al_cons(al_head(x), acc));
  } else {
    return acc;
  }
}

/// Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
[[nodiscard]] AlVal xae_intern_push_rev(auto rxs, auto stk) {
  if (al_is_null(rxs)) {
    return stk;
  } else {
    return xae_intern_push_rev(al_tail(rxs), al_cons(al_cons(int64_t{0}, al_head(rxs)), stk));
  }
}

/// Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
[[nodiscard]] AlVal xae_intern_push_vec(std::vector<AlVal> v, int64_t i, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_intern_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_cons(int64_t{0}, al_at(v, i)), stk)
    );
  }
}

/// Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`.
// local
[[nodiscard]] AlVal xae_intern_pop_n(int64_t n, auto vals, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vals);
  } else {
    return xae_intern_pop_n(al_fx_sub(n, int64_t{1}), al_tail(vals), al_cons(al_head(vals), acc));
  }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write).
// local
[[nodiscard]] bool xae_intern_same_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_pair(a) && al_is_pair(b) && al_eq(al_head(a), al_head(b))) {
    return xae_intern_same_p(al_tail(a), al_tail(b));
  } else {
    return false;
  }
}

/// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack).
// local
[[nodiscard]] bool xae_intern_vec_same_p(auto xs, std::vector<AlVal> v, int64_t i) {
  if (al_is_null(xs)) {
    return true;
  } else {
    return (al_eq(al_head(xs), al_at(v, i)) &&
      xae_intern_vec_same_p(al_tail(xs), v, al_fx_add(i, int64_t{1})));
  }
}

/// O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_intern_loop(auto stk, auto vals, AlMap m) {
  if (al_is_null(stk)) {
    return std::make_tuple(al_head(vals), m);
  } else {
    const auto fr = al_head(stk);
    const auto kind = al_head(fr);
    const auto x = al_tail(fr);
    const auto rest = al_tail(stk);
    if (kind == int64_t{0}) {
      if (al_is_str(x) || (al_is_int(x) && (!al_truthy(xae_fix61p(x))))) {
        const auto hit = al_map_get_or(m, x, nullptr);
        if (al_is_null(hit)) {
          return xae_intern_loop(rest, al_cons(x, vals), al_put(m, x, x));
        } else {
          return xae_intern_loop(rest, al_cons(hit, vals), m);
        }
      } else if (al_is_pair(x)) {
        const auto n = xae_intern_list_len(x, int64_t{0});
        const auto tl = xae_intern_list_tail(x);
        const auto rxs = xae_intern_rev_spine(x, nullptr);
        const auto st1 = al_if(al_is_null(tl), [&]() { return al_cons(al_cons(int64_t{1}, al_cons(n, x)), rest); }, [&]() { return al_cons(al_cons(int64_t{0}, tl), al_cons(al_cons(int64_t{2}, al_cons(n, x)), rest)); });
        return xae_intern_loop(xae_intern_push_rev(rxs, st1), vals, m);
      } else if (al_is_vec(x)) {
        const auto n = al_len(x);
        return xae_intern_loop(
          xae_intern_push_vec(
            x,
            al_fx_sub(n, int64_t{1}),
            al_cons(al_cons(int64_t{3}, al_cons(n, x)), rest)
          ),
          vals,
          m
        );
      } else {
        return xae_intern_loop(rest, al_cons(x, vals), m);
      }
    } else if (kind == int64_t{1}) {
      const auto pr = xae_intern_pop_n(al_head(x), vals, nullptr);
      return xae_intern_loop(
        rest,
        al_cons(al_if(xae_intern_same_p(al_head(pr), al_tail(x)), [&]() { return al_tail(x); }, [&]() { return al_head(pr); }), al_tail(pr)),
        m
      );
    } else if (kind == int64_t{2}) {
      const auto pr = xae_intern_pop_n(al_head(x), al_tail(vals), al_head(vals));
      return xae_intern_loop(
        rest,
        al_cons(al_if(xae_intern_same_p(al_head(pr), al_tail(x)), [&]() { return al_tail(x); }, [&]() { return al_head(pr); }), al_tail(pr)),
        m
      );
    } else {
      const auto pr = xae_intern_pop_n(al_head(x), vals, nullptr);
      return xae_intern_loop(
        rest,
        al_cons(al_if(xae_intern_vec_same_p(al_head(pr), al_tail(x), int64_t{0}), [&]() { return al_tail(x); }, [&]() { return al_vec_from_list(al_head(pr)); }), al_tail(pr)),
        m
      );
    }
  }
}

/// Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_intern_ast(auto x, AlMap m) {
  if (xae_intern_need_p(al_list(x))) {
    return xae_intern_loop(al_list(al_cons(int64_t{0}, x)), nullptr, m);
  } else {
    return std::make_tuple(x, m);
  }
}

/// Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity.
[[nodiscard]] std::vector<AlVal> xae_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return xae_raise(al_at_c<1>(r));
  } else {
    const auto forms = al_at_c<1>(r);
    if ((al_len(src) < int64_t{19}) &&
      (al_bytes_find_byte(src, int64_t{0}, int64_t{34}) < int64_t{0})) {
      return forms;
    } else {
      const auto [res, _m] = xae_intern_ast(forms, {});
      return res;
    }
  }
}

/// Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil.
[[nodiscard]] AlVal xae_assq(auto k, std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return nullptr;
  } else if (al_eq(k, al_head(al_head(xs)))) {
    return al_head(xs);
  } else {
    return xae_assq(k, al_tail(xs));
  }
}

/// Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range.
// local
[[nodiscard]] int64_t xae_hmix(int64_t h, int64_t x) {
  return (al_fx_mul((h | x), int64_t{1099511628211LL}) & int64_t{1152921504606846975LL});
}

/// Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
/// Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
// local
[[nodiscard]] int64_t xae_shape_code(auto x) {
  if (al_is_null(x)) {
    return int64_t{1};
  } else if (al_is_f64(x)) {
    return int64_t{2};
  } else if (al_is_int(x)) {
    if (al_truthy(xae_fix61p(x))) {
      return (int64_t{3} | al_shl((x & int64_t{1048575}), int64_t{4}));
    } else {
      return int64_t{3};
    }
  } else if (al_is_str(x)) {
    return (int64_t{4} | al_shl((al_len(x) & int64_t{1048575}), int64_t{4}));
  } else if (al_is_sym(x)) {
    return int64_t{5};
  } else if (al_is_pair(x)) {
    return int64_t{6};
  } else if (al_is_vec(x)) {
    return (int64_t{7} | al_shl((al_len(x) & int64_t{1048575}), int64_t{4}));
  } else if (al_is_map(x)) {
    return (int64_t{8} | al_shl((al_len(x) & int64_t{1048575}), int64_t{4}));
  } else {
    return int64_t{9};
  }
}

/// Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
/// structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
// local
[[nodiscard]] int64_t xae_node_hash(auto x) {
  if (al_is_pair(x)) {
    const auto a = al_head(x);
    const auto d = al_tail(x);
    return xae_hmix(
      xae_hmix(xae_hmix(int64_t{6}, xae_shape_code(a)), xae_shape_code(d)),
      xae_hmix(
        al_if(al_is_pair(a), [&]() { return xae_shape_code(al_head(a)); }, [&]() { return int64_t{0}; }),
        al_if(al_is_pair(d), [&]() { return xae_shape_code(al_head(d)); }, [&]() { return int64_t{0}; })
      )
    );
  } else if (al_is_vec(x)) {
    const auto n = al_len(x);
    return xae_hmix(
      xae_hmix(int64_t{7}, n),
      xae_hmix(
        al_if((n > int64_t{0}), [&]() { return xae_shape_code(al_at_c<0>(x)); }, [&]() { return int64_t{0}; }),
        al_if((n > int64_t{1}), [&]() { return xae_shape_code(al_at_c<1>(x)); }, [&]() { return int64_t{0}; })
      )
    );
  } else if (al_is_map(x)) {
    return xae_hmix(int64_t{8}, al_len(x));
  } else {
    return xae_hmix(int64_t{9}, xae_shape_code(x));
  }
}

/// Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
/// flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
[[nodiscard]] AlMap xae_eqt_new() {
  return {};
}

/// Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes.
[[nodiscard]] bool xae_eqt_has(AlMap tab, auto x) {
  const auto b = al_map_get_or(tab, xae_node_hash(x), nullptr);
  return ((!al_is_null(b)) && al_truthy(xae_memq(x, al_tail(b))));
}

/// Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
/// so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
[[nodiscard]] AlMap xae_eqt_add(AlMap tab, auto x) {
  const auto h = xae_node_hash(x);
  const auto b = al_map_get_or(tab, h, nullptr);
  if (al_is_null(b)) {
    return al_put(tab, h, al_cons(int64_t{1}, al_list(x)));
  } else if (al_head(b) >= int64_t{64}) {
    return tab;
  } else {
    return al_put(tab, h, al_cons(al_fx_add(al_head(b), int64_t{1}), al_cons(x, al_tail(b))));
  }
}

/// Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil.
[[nodiscard]] AlVal xae_eqt_get(AlMap tab, auto x) {
  const auto b = al_map_get_or(tab, xae_node_hash(x), nullptr);
  if (al_is_null(b)) {
    return nullptr;
  } else {
    return xae_assq(x, al_tail(b));
  }
}

/// Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64.
[[nodiscard]] AlMap xae_eqt_put(AlMap tab, auto x, auto v) {
  const auto h = xae_node_hash(x);
  const auto b = al_map_get_or(tab, h, nullptr);
  if (al_is_null(b)) {
    return al_put(tab, h, al_cons(int64_t{1}, al_list(al_cons(x, v))));
  } else if (al_head(b) >= int64_t{64}) {
    return tab;
  } else {
    return al_put(tab, h, al_cons(al_fx_add(al_head(b), int64_t{1}), al_cons(al_cons(x, v), al_tail(b))));
  }
}

/// Pushes vector elements onto an iterative work stack.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xae_push_vec_work(std::vector<A> v, int64_t idx, std::vector<A> stk) {
  if (idx < int64_t{0}) {
    return stk;
  } else {
    return xae_push_vec_work(v, al_fx_sub(idx, int64_t{1}), al_cons(al_at(v, idx), stk));
  }
}

/// Pushes map keys and values onto an iterative work stack.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::vector<AlVal> xae_push_map_work(std::unordered_map<K, V> m, std::vector<K> ks, std::vector<AlVal> stk) {
  if (al_list_empty(ks)) {
    return stk;
  } else {
    const auto k0 = al_head(ks);
    return xae_push_map_work(m, al_tail(ks), al_cons(k0, al_cons(al_get(m, k0), stk)));
  }
}

/// Pushes keys and values from a (key . val) entry list onto an iterative work stack.
[[nodiscard]] std::vector<AlVal> xae_push_entries_work(std::vector<AlVal> entries, std::vector<AlVal> stk) {
  if (al_list_empty(entries)) {
    return stk;
  } else {
    const auto e = al_head(entries);
    return xae_push_entries_work(al_tail(entries), al_cons(al_head(e), al_cons(al_tail(e), stk)));
  }
}

/// Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table).
[[nodiscard]] bool xae_pure_loop(std::vector<AlVal> stk, AlMap seen) {
  if (al_list_empty(stk)) {
    return true;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(item) ||
      al_is_int(item) ||
      al_is_str(item) ||
      al_is_sym(item) ||
      al_is_pid(item) ||
      al_is_f64(item) ||
      al_truthy(slicep(item)) ||
      al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item) ||
      al_is_vec(item)) {
      return xae_pure_loop(rem, seen);
    } else if (xae_futurep(item)) {
      return false;
    } else if (al_is_pair(item) || al_is_vec(item) || al_is_map(item)) {
      if (xae_eqt_has(seen, item)) {
        return xae_pure_loop(rem, seen);
      } else {
        const auto ns = xae_eqt_add(seen, item);
        if (al_is_pair(item)) {
          return xae_pure_loop(al_cons(al_head(item), al_cons(al_tail(item), rem)), ns);
        } else if (xae_raw_struct_p(item)) {
          return xae_pure_loop(al_cons(xae_raw_struct_inner(item), rem), ns);
        } else if (xae_nan_map_p(item)) {
          const auto base = xae_nan_map_base(item);
          const auto s1 = xae_push_entries_work(xae_nan_map_entries(item), rem);
          const auto s2 = xae_push_map_work(base, al_map_keys(base), s1);
          return xae_pure_loop(s2, ns);
        } else if (al_is_vec(item)) {
          return xae_pure_loop(xae_push_vec_work(item, al_fx_sub(al_len(item), int64_t{1}), rem), ns);
        } else {
          return xae_pure_loop(xae_push_map_work(item, al_map_keys(item), rem), ns);
        }
      }
    } else {
      return false;
    }
  }
}

/// Returns true iff a value and all nested containers are pure immutable values safe to send across actors.
[[nodiscard]] bool xae_is_pure_p(auto val) {
  return xae_pure_loop(std::vector<AlVal>{val}, xae_eqt_new());
}

/// Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure.
[[nodiscard]] AlVal xae_check_pure(auto val, std::string who) {
  if (xae_is_pure_p(val)) {
    return val;
  } else {
    return xae_raise(al_cat(who, ": value is not pure immutable: ", xae_format_sexp(val)));
  }
}

/// Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table).
[[nodiscard]] bool xae_wire_needs_pack_loop(std::vector<AlVal> stk, AlMap seen) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    if (xae_raw_struct_p(item) || xae_nan_map_p(item)) {
      return true;
    } else if (al_is_pair(item) || al_is_vec(item) || al_is_map(item)) {
      if (xae_eqt_has(seen, item)) {
        return xae_wire_needs_pack_loop(rem, seen);
      } else {
        const auto ns = xae_eqt_add(seen, item);
        if (al_is_vec(item)) {
          return xae_wire_needs_pack_loop(
            xae_push_vec_work(item, al_fx_sub(al_len(item), int64_t{1}), rem),
            ns
          );
        } else if (al_is_pair(item)) {
          return xae_wire_needs_pack_loop(al_cons(al_head(item), al_cons(al_tail(item), rem)), ns);
        } else {
          return xae_wire_needs_pack_loop(xae_push_map_work(item, al_map_keys(item), rem), ns);
        }
      }
    } else {
      return xae_wire_needs_pack_loop(rem, seen);
    }
  }
}

/// Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision).
[[nodiscard]] bool xae_wire_needs_pack_p(auto val) {
  return ((al_is_vec(val) &&
      (al_len(val) == int64_t{3}) &&
      al_eq(al_at_c<0>(val), al_sym("__xae_wire_dag"))) ||
    xae_wire_needs_pack_loop(std::vector<AlVal>{val}, xae_eqt_new()));
}

/// Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_wp_take(int64_t n, std::vector<AlVal> out, std::vector<AlVal> acc) {
  if (n <= int64_t{0}) {
    return std::make_tuple(acc, out);
  } else {
    return xae_wp_take(al_fx_sub(n, int64_t{1}), al_tail(out), al_cons(al_head(out), acc));
  }
}

/// Splits the first n slots off a child-order slot list, returning both halves in order.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_wp_split(int64_t n, std::vector<AlVal> xs, std::vector<AlVal> acc) {
  if ((n <= int64_t{0}) || al_list_empty(xs)) {
    return std::make_tuple(al_reverse(acc), xs);
  } else {
    return xae_wp_split(al_fx_sub(n, int64_t{1}), al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs.
[[nodiscard]] std::vector<AlVal> xae_wp_pair_slots(std::vector<AlVal> sls, std::vector<AlVal> acc) {
  if (al_list_empty(sls) || al_list_empty(al_tail(sls))) {
    return al_reverse(acc);
  } else {
    return xae_wp_pair_slots(
      al_tail(al_tail(sls)),
      al_cons(al_cons(al_head(sls), al_head(al_tail(sls))), acc)
    );
  }
}

/// Pushes visit frames for vector elements so element 0 is processed first.
[[nodiscard]] std::vector<AlVal> xae_wp_push_vec(std::vector<AlVal> v, int64_t i, std::vector<AlVal> stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_wp_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_cons(al_sym("v"), al_at(v, i)), stk)
    );
  }
}

/// Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order.
[[nodiscard]] std::vector<AlVal> xae_wp_push_map(AlMap m, std::vector<AlVal> rks, std::vector<AlVal> stk) {
  if (al_list_empty(rks)) {
    return stk;
  } else {
    const auto k = al_head(rks);
    return xae_wp_push_map(
      m,
      al_tail(rks),
      al_cons(al_cons(al_sym("v"), k), al_cons(al_cons(al_sym("v"), al_get(m, k)), stk))
    );
  }
}

/// Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order.
[[nodiscard]] std::vector<AlVal> xae_wp_push_entries(std::vector<AlVal> rents, std::vector<AlVal> stk) {
  if (al_list_empty(rents)) {
    return stk;
  } else {
    const auto e = al_head(rents);
    return xae_wp_push_entries(
      al_tail(rents),
      al_cons(al_cons(al_sym("v"), al_head(e)), al_cons(al_cons(al_sym("v"), al_tail(e)), stk))
    );
  }
}

/// Assembles one completed post-order pack frame's wire node from its children's slots on the output stack.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_wp_build(std::vector<AlVal> f, std::vector<AlVal> out) {
  const auto k = al_at_c<0>(f);
  if (al_eq(k, al_sym("ep"))) {
    const auto [sls, rest] = xae_wp_take(int64_t{2}, out, {});
    return std::make_tuple(std::vector<AlVal>{int64_t{1}, al_head(sls), al_head(al_tail(sls))}, rest);
  } else if (al_eq(k, al_sym("ev"))) {
    const auto [sls, rest] = xae_wp_take(al_at_c<2>(f), out, {});
    return std::make_tuple(std::vector<AlVal>{int64_t{2}, sls}, rest);
  } else if (al_eq(k, al_sym("em"))) {
    const auto [sls, rest] = xae_wp_take(al_fx_mul(al_at_c<2>(f), int64_t{2}), out, {});
    return std::make_tuple(std::vector<AlVal>{int64_t{3}, xae_wp_pair_slots(sls, {})}, rest);
  } else {
    const auto [sls, rest] = xae_wp_take(al_fx_mul(al_fx_add(al_at_c<2>(f), al_at_c<3>(f)), int64_t{2}), out, {});
    const auto [bsl, nsl] = xae_wp_split(al_fx_mul(al_at_c<2>(f), int64_t{2}), sls, {});
    return std::make_tuple(std::vector<AlVal>{int64_t{4}, xae_wp_pair_slots(bsl, {}), xae_wp_pair_slots(nsl, {})}, rest);
  }
}

/// Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
/// post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xae_wire_pack_loop(std::vector<AlVal> stk, std::vector<AlVal> out, AlMap memo, std::vector<AlVal> nodes, int64_t nid) {
  if (al_list_empty(stk)) {
    return std::make_tuple(al_head(out), memo, nodes, nid);
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(f)) {
      const auto val = al_tail(f);
      const auto contp = (al_is_pair(val) || al_is_vec(val) || al_is_map(val));
      const auto hit = al_if(al_truthy(contp), [&]() { return xae_eqt_get(memo, val); }, [&]() { return nullptr; });
      if (!al_truthy(contp)) {
        return xae_wire_pack_loop(rem, al_cons(al_cons(int64_t{0}, val), out), memo, nodes, nid);
      } else if (!al_is_null(hit)) {
        return xae_wire_pack_loop(
          rem,
          al_cons(al_cons(int64_t{1}, al_tail(hit)), out),
          memo,
          nodes,
          nid
        );
      } else if (xae_raw_struct_p(val)) {
        return xae_wire_pack_loop(
          rem,
          al_cons(al_cons(int64_t{1}, nid), out),
          xae_eqt_put(memo, val, nid),
          al_cons(std::vector<AlVal>{int64_t{0}, xae_raw_struct_rkind(val), xae_raw_struct_inner(val)}, nodes),
          al_fx_add(nid, int64_t{1})
        );
      } else if (xae_nan_map_p(val)) {
        const auto base = xae_nan_map_base(val);
        const auto bks = al_map_keys(base);
        const auto ents = xae_nan_map_entries(val);
        const auto s1 = xae_wp_push_entries(
          al_reverse(ents),
          al_cons(std::vector<AlVal>{al_sym("en"), val, al_len(bks), al_len(ents)}, rem)
        );
        const auto s2 = xae_wp_push_map(base, al_reverse(bks), s1);
        return xae_wire_pack_loop(s2, out, memo, nodes, nid);
      } else if (al_is_vec(val)) {
        return xae_wire_pack_loop(
          xae_wp_push_vec(
            val,
            al_fx_sub(al_len(val), int64_t{1}),
            al_cons(std::vector<AlVal>{al_sym("ev"), val, al_len(val)}, rem)
          ),
          out,
          memo,
          nodes,
          nid
        );
      } else if (al_is_pair(val)) {
        return xae_wire_pack_loop(
          al_cons(al_cons(al_sym("v"), al_head(val)), al_cons(al_cons(al_sym("v"), al_tail(val)), al_cons(std::vector<AlVal>{al_sym("ep"), val}, rem))),
          out,
          memo,
          nodes,
          nid
        );
      } else {
        const auto ks = al_map_keys(val);
        return xae_wire_pack_loop(
          xae_wp_push_map(
            val,
            al_reverse(ks),
            al_cons(std::vector<AlVal>{al_sym("em"), val, al_len(ks)}, rem)
          ),
          out,
          memo,
          nodes,
          nid
        );
      }
    } else {
      const auto [nd, rest] = xae_wp_build(f, out);
      return xae_wire_pack_loop(
        rem,
        al_cons(al_cons(int64_t{1}, nid), rest),
        xae_eqt_put(memo, al_at_c<1>(f), nid),
        al_cons(nd, nodes),
        al_fx_add(nid, int64_t{1})
      );
    }
  }
}

/// Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire.
[[nodiscard]] AlVal xae_wire_pack_go(auto val, AlMap memo, std::vector<AlVal> nodes, int64_t nid) {
  return xae_wire_pack_loop(std::vector<AlVal>{al_cons(al_sym("v"), val)}, {}, memo, nodes, nid);
}

/// Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent.
[[nodiscard]] AlVal xae_wire_pack(auto val) {
  if (xae_wire_needs_pack_p(val)) {
    const auto [root_sl, _m, nodes, _nid] = xae_wire_pack_go(val, xae_eqt_new(), {}, int64_t{0});
    return std::vector<AlVal>{
      al_sym("__xae_wire_dag"),
      root_sl,
      al_vec_from_list(al_reverse(nodes)),
    };
  } else {
    return val;
  }
}

/// Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table.
[[nodiscard]] AlVal xae_dag_resolve(auto sl, AlMap tbl) {
  if (al_head(sl) == int64_t{0}) {
    return al_tail(sl);
  } else {
    return al_get(tbl, al_tail(sl));
  }
}

/// Resolves a list of DAG wire slots into a proper list of unpacked element values.
[[nodiscard]] std::vector<AlVal> xae_dag_resolve_list(std::vector<AlVal> sls, AlMap tbl, std::vector<AlVal> acc) {
  if (al_list_empty(sls)) {
    return al_reverse(acc);
  } else {
    return xae_dag_resolve_list(
      al_tail(sls),
      tbl,
      al_cons(xae_dag_resolve(al_head(sls), tbl), acc)
    );
  }
}

/// Resolves a list of (k-slot . v-slot) pairs into a native host map.
[[nodiscard]] AlMap xae_dag_resolve_map(std::vector<AlVal> kvs, AlMap tbl, AlMap acc) {
  if (al_list_empty(kvs)) {
    return acc;
  } else {
    const auto kv = al_head(kvs);
    return xae_dag_resolve_map(
      al_tail(kvs),
      tbl,
      al_put(acc, xae_dag_resolve(al_head(kv), tbl), xae_dag_resolve(al_tail(kv), tbl))
    );
  }
}

/// Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map.
[[nodiscard]] std::vector<AlVal> xae_dag_resolve_entries(std::vector<AlVal> kvs, AlMap tbl, std::vector<AlVal> acc) {
  if (al_list_empty(kvs)) {
    return al_reverse(acc);
  } else {
    const auto kv = al_head(kvs);
    return xae_dag_resolve_entries(
      al_tail(kvs),
      tbl,
      al_cons(al_cons(xae_dag_resolve(al_head(kv), tbl), xae_dag_resolve(al_tail(kv), tbl)), acc)
    );
  }
}

/// Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion.
[[nodiscard]] AlMap xae_wire_unpack_dag_loop(std::vector<AlVal> nodes, int64_t i, int64_t n, AlMap tbl) {
  if (i >= n) {
    return tbl;
  } else {
    const auto nd = al_at(nodes, i);
    const auto tag = al_at_c<0>(nd);
    const auto v = [&]() -> AlVal {
      if (tag == int64_t{0}) {
        return xae_make_raw_struct(al_at_c<1>(nd), al_at_c<2>(nd));
      } else if (tag == int64_t{1}) {
        return al_cons(xae_dag_resolve(al_at_c<1>(nd), tbl), xae_dag_resolve(al_at_c<2>(nd), tbl));
      } else if (tag == int64_t{2}) {
        return al_vec_from_list(xae_dag_resolve_list(al_at_c<1>(nd), tbl, {}));
      } else if (tag == int64_t{3}) {
        return xae_dag_resolve_map(al_at_c<1>(nd), tbl, {});
      } else {
        return xae_make_nan_map(
          xae_dag_resolve_map(al_at_c<1>(nd), tbl, {}),
          xae_dag_resolve_entries(al_at_c<2>(nd), tbl, {})
        );
      }
    }();
    return xae_wire_unpack_dag_loop(nodes, al_fx_add(i, int64_t{1}), n, al_put(tbl, i, v));
  }
}

/// Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked.
[[nodiscard]] AlVal xae_wire_unpack(auto val) {
  if (al_is_vec(val) &&
    (al_len(val) == int64_t{3}) &&
    al_eq(al_at_c<0>(val), al_sym("__xae_wire_dag")) &&
    al_is_vec(al_at_c<2>(val))) {
    const auto nodes = al_at_c<2>(val);
    const auto tbl = xae_wire_unpack_dag_loop(nodes, int64_t{0}, al_len(nodes), {});
    return xae_dag_resolve(al_at_c<1>(val), tbl);
  } else {
    return val;
  }
}

/// Extracts the numeric node id from a formatted #<pid node.local> value.
[[nodiscard]] int64_t xae_pid_node_id(AlPid<> pid) {
  const auto s = al_format_sexp(pid);
  const auto dot = al_string_find(s, ".", int64_t{6});
  return al_int(al_sub(s, int64_t{6}, dot));
}

/// Extracts the numeric local actor id from a formatted #<pid node.local> value.
[[nodiscard]] int64_t xae_pid_local_id(AlPid<> pid) {
  const auto s = al_format_sexp(pid);
  const auto dot = al_string_find(s, ".", int64_t{6});
  const auto n = al_len(s);
  return al_int(al_sub(s, al_fx_add(dot, int64_t{1}), al_fx_sub(n, int64_t{1})));
}

/// Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn.
[[nodiscard]] std::vector<AlVal> xae_snap_clo(std::vector<AlVal> desc, XaeLenv sub) {
  const auto rt0 = al_vec_get_or(desc, int64_t{10}, nullptr);
  const auto rt_wire = al_if(al_truthy(xae_lam_pt_p(rt0)), [&]() { return al_cons(al_sym("__xae_wire_lamrt"), al_tail(rt0)); }, [&]() { return rt0; });
  const auto is_lam = (!((al_vec_get_or(desc, int64_t{11}, int64_t{0}) & int64_t{8}) == int64_t{0}));
  return std::vector<AlVal>{
    al_sym("sc"),
    al_at_c<1>(desc),
    al_at_c<2>(desc),
    sub,
    al_at_c<5>(desc),
    al_at_c<6>(desc),
    al_at_c<7>(desc),
    al_vec_get_or(desc, int64_t{9}, nullptr),
    rt_wire,
    is_lam,
    al_vec_get_or(desc, int64_t{12}, int64_t{-1}),
    al_vec_get_or(desc, int64_t{13}, int64_t{-1}),
  };
}

/// Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors.
[[nodiscard]] XaeLenv xae_snap_lenv(XaeLenv lenv, int64_t depth, XaeLenv acc) {
  if (al_list_empty(lenv)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(lenv);
    const auto sym = al_head(ent);
    const auto v = al_tail(ent);
    if (xae_futurep(v)) {
      if (depth > int64_t{0}) {
        const auto tdesc = al_at_c<1>(v())();
        const auto sub = xae_snap_lenv(al_at_c<3>(tdesc), al_fx_sub(depth, int64_t{1}), {});
        return xae_snap_lenv(
          al_tail(lenv),
          depth,
          al_cons(al_cons(sym, std::vector<AlVal>{al_sym("sfut"), xae_snap_clo(tdesc, sub)}), acc)
        );
      } else {
        return xae_snap_lenv(al_tail(lenv), depth, acc);
      }
    } else if (xae_is_pure_p(v)) {
      return xae_snap_lenv(
        al_tail(lenv),
        depth,
        al_cons(al_cons(sym, std::vector<AlVal>{al_sym("sv"), xae_wire_pack(v)}), acc)
      );
    } else if (al_truthy(functionp(v))) {
      const auto desc = v();
      if (al_eq(al_at_c<0>(desc), al_sym("xae-builtin"))) {
        return xae_snap_lenv(
          al_tail(lenv),
          depth,
          al_cons(al_cons(sym, std::vector<AlVal>{al_sym("sb"), al_at_c<1>(desc)}), acc)
        );
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-raw-ctor"))) {
        return xae_snap_lenv(
          al_tail(lenv),
          depth,
          al_cons(al_cons(sym, std::vector<AlVal>{
            al_sym("sraw"),
            al_at_c<1>(desc),
            al_at_c<2>(desc),
            al_at_c<3>(desc),
            al_at_c<4>(desc),
            al_at_c<6>(desc),
            al_at_c<7>(desc),
          }), acc)
        );
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-trait-disp"))) {
        return xae_snap_lenv(
          al_tail(lenv),
          depth,
          al_cons(al_cons(sym, std::vector<AlVal>{
            al_sym("stdisp"),
            al_at_c<1>(desc),
            al_at_c<2>(desc),
            al_at_c<3>(desc),
            al_at_c<4>(desc),
          }), acc)
        );
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-clo")) && (depth > int64_t{0})) {
        const auto sub = xae_snap_lenv(al_at_c<3>(desc), al_fx_sub(depth, int64_t{1}), {});
        return xae_snap_lenv(al_tail(lenv), depth, al_cons(al_cons(sym, xae_snap_clo(desc, sub)), acc));
      } else {
        return xae_snap_lenv(al_tail(lenv), depth, acc);
      }
    } else {
      return xae_snap_lenv(al_tail(lenv), depth, acc);
    }
  }
}

/// Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn.
[[nodiscard]] std::vector<AlVal> xae_snap_fn(XaeCallable fn) {
  const auto desc = fn();
  if (al_eq(al_at_c<0>(desc), al_sym("xae-builtin"))) {
    return std::vector<AlVal>{al_sym("sb"), al_at_c<1>(desc)};
  } else if (al_eq(al_at_c<0>(desc), al_sym("xae-raw-ctor"))) {
    return std::vector<AlVal>{
      al_sym("sraw"),
      al_at_c<1>(desc),
      al_at_c<2>(desc),
      al_at_c<3>(desc),
      al_at_c<4>(desc),
      al_at_c<6>(desc),
      al_at_c<7>(desc),
    };
  } else if (al_eq(al_at_c<0>(desc), al_sym("xae-trait-disp"))) {
    return std::vector<AlVal>{
      al_sym("stdisp"),
      al_at_c<1>(desc),
      al_at_c<2>(desc),
      al_at_c<3>(desc),
      al_at_c<4>(desc),
    };
  } else {
    return xae_snap_clo(desc, xae_snap_lenv(al_at_c<3>(desc), int64_t{4}, {}));
  }
}

/// Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors.
[[nodiscard]] XaeSymMap xae_snap_genv_loop(XaeSymMap m, XaeSymList ks, XaeSymMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto sym = al_head(ks);
    const auto v = al_get(m, sym);
    if (al_truthy(functionp(v))) {
      const auto desc = v();
      if (al_eq(al_at_c<0>(desc), xae_future_sentinel)) {
        return xae_snap_genv_loop(
          m,
          al_tail(ks),
          al_put(acc, sym, std::vector<AlVal>{al_sym("sfut"), xae_snap_fn(al_at_c<1>(desc))})
        );
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-builtin"))) {
        if (al_eq(al_at_c<1>(desc), sym)) {
          return xae_snap_genv_loop(m, al_tail(ks), acc);
        } else {
          return xae_snap_genv_loop(
            m,
            al_tail(ks),
            al_put(acc, sym, std::vector<AlVal>{al_sym("sb"), al_at_c<1>(desc)})
          );
        }
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-raw-ctor"))) {
        return xae_snap_genv_loop(
          m,
          al_tail(ks),
          al_put(acc, sym, std::vector<AlVal>{
            al_sym("sraw"),
            al_at_c<1>(desc),
            al_at_c<2>(desc),
            al_at_c<3>(desc),
            al_at_c<4>(desc),
            al_at_c<6>(desc),
            al_at_c<7>(desc),
          })
        );
      } else if (al_eq(al_at_c<0>(desc), al_sym("xae-trait-disp"))) {
        return xae_snap_genv_loop(
          m,
          al_tail(ks),
          al_put(acc, sym, std::vector<AlVal>{
            al_sym("stdisp"),
            al_at_c<1>(desc),
            al_at_c<2>(desc),
            al_at_c<3>(desc),
            al_at_c<4>(desc),
          })
        );
      } else {
        const auto sub = xae_snap_lenv(al_at_c<3>(desc), int64_t{4}, {});
        return xae_snap_genv_loop(m, al_tail(ks), al_put(acc, sym, xae_snap_clo(desc, sub)));
      }
    } else if (xae_is_pure_p(v)) {
      return xae_snap_genv_loop(
        m,
        al_tail(ks),
        al_put(acc, sym, std::vector<AlVal>{al_sym("sv"), xae_wire_pack(v)})
      );
    } else {
      return xae_snap_genv_loop(m, al_tail(ks), acc);
    }
  }
}

/// Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor.
[[nodiscard]] std::vector<AlVal> xae_snap_genv(std::vector<AlVal> genv) {
  const auto m = xae_genv_bindings(genv);
  return std::vector<AlVal>{
    xae_snap_genv_loop(m, al_map_keys(m), {}),
    xae_genv_node(genv),
    xae_genv_peers(genv),
    xae_genv_structs(genv),
    xae_genv_ctr(genv),
    xae_genv_caps(genv),
  };
}

/// Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot.
[[nodiscard]] XaeLenv xae_restore_lenv(XaeLenv entries, std::vector<AlVal> genv, XaeLenv acc) {
  if (al_list_empty(entries)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(entries);
    const auto sym = al_head(ent);
    const auto val = xae_restore_val(al_tail(ent), genv);
    return xae_restore_lenv(al_tail(entries), genv, al_cons(al_cons(sym, val), acc));
  }
}

/// Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv.
[[nodiscard]] AlVal xae_restore_val(std::vector<AlVal> sval, std::vector<AlVal> genv) {
  const auto tag = al_at_c<0>(sval);
  if (al_eq(tag, al_sym("sv"))) {
    return xae_wire_unpack(al_at_c<1>(sval));
  } else if (al_eq(tag, al_sym("sfut"))) {
    return xae_make_future(xae_restore_val(al_at_c<1>(sval), genv));
  } else if (al_eq(tag, al_sym("sb"))) {
    return al_get(xae_genv_bindings(genv), al_at_c<1>(sval));
  } else if (al_eq(tag, al_sym("sraw"))) {
    return xae_make_raw_ctor(
      al_at_c<1>(sval),
      al_at_c<2>(sval),
      al_at_c<3>(sval),
      al_at_c<4>(sval),
      genv,
      al_at_c<5>(sval),
      al_vec_get_or(sval, int64_t{6}, nullptr)
    );
  } else if (al_eq(tag, al_sym("stdisp"))) {
    return xae_make_trait_disp(
      al_at_c<1>(sval),
      al_at_c<2>(sval),
      al_at_c<3>(sval),
      al_at_c<4>(sval)
    );
  } else {
    const auto rlenv = xae_restore_lenv(al_at_c<3>(sval), genv, {});
    const auto reqs = al_vec_get_or(sval, int64_t{5}, nullptr);
    const auto ens = al_vec_get_or(sval, int64_t{6}, nullptr);
    const auto ptypes = al_vec_get_or(sval, int64_t{7}, nullptr);
    const auto rt_wire = al_vec_get_or(sval, int64_t{8}, nullptr);
    const auto rt = al_if((al_is_pair(rt_wire) && al_eq(al_head(rt_wire), al_sym("__xae_wire_lamrt"))), [&]() { return al_cons(xae_lam_ret_tag, al_tail(rt_wire)); }, [&]() { return rt_wire; });
    const auto is_lam = al_vec_get_or(sval, int64_t{9}, nullptr);
    const auto rest_idx = al_vec_get_or(sval, int64_t{10}, int64_t{-1});
    if (al_truthy(is_lam)) {
      return xae_make_lam_clo(al_at_c<1>(sval), al_at_c<2>(sval), rlenv, genv, ptypes, rt, rest_idx);
    } else {
      return xae_make_clo_trc(
        al_at_c<1>(sval),
        al_at_c<2>(sval),
        rlenv,
        genv,
        al_at_c<4>(sval),
        reqs,
        ens,
        nullptr,
        ptypes,
        rt,
        rest_idx,
        al_vec_get_or(sval, int64_t{11}, int64_t{-1})
      );
    }
  }
}

/// Populates a newly spawned child actor's global environment from the parent's binding snapshot.
[[nodiscard]] std::vector<AlVal> xae_restore_genv_loop(XaeSymMap snap_map, XaeSymList ks, std::vector<AlVal> genv) {
  if (al_list_empty(ks)) {
    return genv;
  } else {
    const auto sym = al_head(ks);
    const auto val = xae_restore_val(al_narrow<std::vector<AlVal>>(al_get(snap_map, sym)), genv);
    const auto ng = xae_env_define_global(sym, val, genv);
    return xae_restore_genv_loop(snap_map, al_tail(ks), ng);
  }
}

/// Top-level zero-capture entry point invoked by native OS-thread (spawn ...)
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_actor_entry(auto fn_snap, auto args, auto genv_snap, [[maybe_unused]] auto spawner_pid) {
  const auto cg0 = xae_make_env_ex(true);
  const auto cg1 = xae_genv_with_node(cg0, al_at_c<1>(genv_snap));
  const auto cg2 = xae_genv_with_peers(cg1, al_at_c<2>(genv_snap));
  const auto cg3 = xae_genv_with_structs(cg2, al_at_c<3>(genv_snap));
  const auto cg4 = xae_genv_with_caps(
    xae_genv_with_ctr(cg3, al_truthy(al_at_c<4>(genv_snap))),
    al_vec_get_or(genv_snap, int64_t{5}, xae_caps_all())
  );
  const auto smap = al_at_c<0>(genv_snap);
  const auto cgenv = xae_restore_genv_loop(smap, al_map_keys(smap), cg4);
  const auto fn = xae_restore_val(al_narrow<std::vector<AlVal>>(fn_snap), cgenv);
  const auto uargs = xae_wire_unpack(args);
  const auto res = al_catch_return([&]() -> AlVal {
    const auto [v, _ng] = xae_apply_tail(fn, uargs, cgenv);
    return al_cons(xae_ok_sentinel, v);
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    (void)(nullptr);
  } else {
    throw std::runtime_error(al_str("actor-crash"));
  }
  return nullptr;
}

/// Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xae_recv_raw_blocking(auto genv) {
  return std::make_tuple(xae_wire_unpack(al_recv()), genv);
}

/// Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal> xae_recv_raw_timeout(auto ms, auto genv) {
  const auto r = recv_timeout(ms);
  return std::make_tuple(al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_cons(al_head(r), xae_wire_unpack(al_tail(r))); }), genv);
}

/// Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match.
// effects: (!io !actors)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_recv_mbox_until(auto deadline, auto genv) {
  if (deadline < int64_t{0}) {
    return std::make_tuple(al_cons(al_sym("ok"), xae_wire_unpack(al_recv())), genv);
  } else if (deadline == int64_t{0}) {
    const auto r = recv_timeout(int64_t{0});
    return std::make_tuple(al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_cons(al_head(r), xae_wire_unpack(al_tail(r))); }), genv);
  } else {
    const auto rem = (deadline - al_sys_time_ns());
    if (rem <= int64_t{0}) {
      return std::make_tuple(nullptr, genv);
    } else {
      const auto wms0 = al_div(rem, int64_t{1000000});
      const auto wms = al_if((wms0 <= int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return wms0; });
      const auto hit = recv_timeout(wms);
      if (al_is_null(hit)) {
        return xae_recv_mbox_until(deadline, genv);
      } else {
        return std::make_tuple(al_cons(al_head(hit), xae_wire_unpack(al_tail(hit))), genv);
      }
    }
  }
}

/// Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive.
// effects: !actors
[[nodiscard]] AlVal xae_recv_loop(auto genv) {
  return xae_recv_raw_blocking(al_if(al_eq(al_at_c<17>(genv), al_sym("plain-maps")), [&]() { return al_put(genv, int64_t{17}, nullptr); }, [&]() { return genv; }));
}

/// Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages.
// effects: !actors
[[nodiscard]] AlVal xae_recv_timeout_loop(auto ms, auto genv) {
  return xae_recv_raw_timeout(
    ms,
    al_if(al_eq(al_at_c<17>(genv), al_sym("plain-maps")), [&]() { return al_put(genv, int64_t{17}, nullptr); }, [&]() { return genv; })
  );
}

