// [Alien pure view (cpp) | 214 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_a64_rt_fixed_arity_1_g2(auto rt_name);
[[nodiscard]] AlVal xa_be_a64_switch_jtbl_info(auto args, auto valtbl);
[[nodiscard]] AlVal xa_be_a64_insts_have_call_p(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_be_a64_ra_loc(auto locs, auto vid);
[[nodiscard]] AlVal xa_be_a64_resolve_loc_typed(auto loc, auto simd_p, auto fr);
[[nodiscard]] AlVal xa_be_a64_load_const_reg(auto op, auto reg, auto box_int_p, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_a64_mir_inst_op(auto ins, auto opstr, auto c0, auto vmap, auto vrep_m, auto target, auto all_caller_clobs);
[[nodiscard]] AlVal xa_be_a64_build_mir_with_scan_nhr(auto air_fn, auto target, auto fn_lbl_map, auto nhr_m);
[[nodiscard]] AlVal xa_be_a64_build_mir_with_scan_nhr_csp(auto air_fn, auto target, auto fn_lbl_map, auto nhr_m, auto csp_on);
[[nodiscard]] AlVal xa_be_a64_lower_call_core(auto ins, auto ctx, auto st, auto opstr, auto args, auto dsts, auto valtbl);
[[nodiscard]] AlVal xa_be_a64_csp_count_eq_insts(auto insts, auto i, auto n, auto ins, auto k);
[[nodiscard]] AlVal xa_be_a64_cold_csp_ok_p(auto air_fn);
[[nodiscard]] AlVal xa_be_a64_mir_cold_call(auto op, auto mi);
[[nodiscard]] AlVal xa_be_a64_csp_site_saves(auto sites, auto ins);
[[nodiscard]] AlVal xa_be_a64_csp_call_sites(auto air_fn, auto ra_res);
[[nodiscard]] AlVal xa_be_a64_csp_ev_xb_drop_acc(auto r, auto xb, auto acc);
[[nodiscard]] AlVal xa_be_a64_csp_ev_scrub_end(auto v, auto k, auto n);
[[nodiscard]] AlVal xa_be_a64_csp_ev_ld_span(auto ins);
[[nodiscard]] AlVal xa_be_a64_csp_ev_nil_src_p(auto v, auto j, auto lo, auto r);
[[nodiscard]] AlVal xa_be_a64_csp_ev_text(auto v);

/// Return the 38 caller-saved AArch64 registers (x0..x15, d0..d7, d16..d29) clobbered across calls.
[[nodiscard]] XaBeA64StrList xa_be_a64_c_clobbers() {
  return sexp(
    "x0",
    "x1",
    "x2",
    "x3",
    "x4",
    "x5",
    "x6",
    "x7",
    "x8",
    "x9",
    "x10",
    "x11",
    "x12",
    "x13",
    "x14",
    "x15",
    "d0",
    "d1",
    "d2",
    "d3",
    "d4",
    "d5",
    "d6",
    "d7",
    "d16",
    "d17",
    "d18",
    "d19",
    "d20",
    "d21",
    "d22",
    "d23",
    "d24",
    "d25",
    "d26",
    "d27",
    "d28",
    "d29"
  );
}

/// Identify runtime functions using the variadic `(x0=argc, x1=argv_ptr)` ABI rather than fixed arg regs.
[[nodiscard]] bool xa_be_a64_rt_variadic_p(std::string rt_name) {
  const auto xar_case_k = al_len(rt_name);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{8}:
      {
        return (al_equal(rt_name, "rt_b_vec") ||
          al_equal(rt_name, "rt_b_add") ||
          al_equal(rt_name, "rt_b_sub") ||
          al_equal(rt_name, "rt_b_mul"));
      }
      case int64_t{9}:
      {
        return al_equal(rt_name, "rt_b_list");
      }
      case int64_t{10}:
      {
        return (al_equal(rt_name, "rt_b_print") ||
          al_equal(rt_name, "rt_b_apply") ||
          al_equal(rt_name, "rt_b_error"));
      }
      case int64_t{11}:
      {
        return al_equal(rt_name, "rt_b_append");
      }
      case int64_t{12}:
      {
        return (al_equal(rt_name, "rt_b_funcall") || al_equal(rt_name, "rt_b_map_new"));
      }
      case int64_t{13}:
      {
        return al_equal(rt_name, "rt_b_fx_sub_v");
      }
      case int64_t{14}:
      {
        return al_equal(rt_name, "rt_b_print_err");
      }
      case int64_t{18}:
      {
        return al_equal(rt_name, "rt_b_string_append");
      }
      case int64_t{19}:
      {
        return al_equal(rt_name, "rt_b_xa_jit_sandbox");
      }
      case int64_t{25}:
      {
        return al_equal(rt_name, "rt_b_xa_jit_sandbox_stats");
      }
      case int64_t{28}:
      {
        return al_equal(rt_name, "rt_b_xa_jit_sandbox_isolated");
      }
      default: break;
    }
  }
  return false;
}

/// Whitelist runtime helpers proven not to allocate or trigger GC so call.rt sites need no safepoint.
[[nodiscard]] bool xa_be_a64_rt_nogc_p(std::string rt_name) {
  if (al_truthy(xa_word_rt_nogc_p(rt_name)) || al_truthy(xa_air_ffi_nogc_p(rt_name))) {
    return true;
  } else {
    const auto xar_case_k = al_len(rt_name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{6}:
        {
          return al_equal(rt_name, "rt_cmp");
        }
        case int64_t{7}:
        {
          return (al_equal(rt_name, "rt_b_eq") ||
            al_equal(rt_name, "rt_b_lt") ||
            al_equal(rt_name, "rt_b_gt") ||
            al_equal(rt_name, "rt_b_le") ||
            al_equal(rt_name, "rt_b_ge"));
        }
        case int64_t{8}:
        {
          return (al_equal(rt_name, "rt_b_not") ||
            al_equal(rt_name, "rt_cmp_i") ||
            al_equal(rt_name, "rt_b_len") ||
            al_equal(rt_name, "rt_b_nth"));
        }
        case int64_t{9}:
        {
          return (al_equal(rt_name, "rt_b_fxor") ||
            al_equal(rt_name, "rt_b_null") ||
            al_equal(rt_name, "rt_b_vecp") ||
            al_equal(rt_name, "rt_b_mapp") ||
            al_equal(rt_name, "rt_b_pidp") ||
            al_equal(rt_name, "rt_b_f64p"));
        }
        case int64_t{10}:
        {
          return (al_equal(rt_name, "rt_b_fx_lt") ||
            al_equal(rt_name, "rt_b_fx_gt") ||
            al_equal(rt_name, "rt_b_fx_le") ||
            al_equal(rt_name, "rt_b_fx_ge") ||
            al_equal(rt_name, "rt_b_fx_eq") ||
            al_equal(rt_name, "rt_b_fxand") ||
            al_equal(rt_name, "rt_b_fxxor") ||
            al_equal(rt_name, "rt_b_fxshl") ||
            al_equal(rt_name, "rt_b_fxshr") ||
            al_equal(rt_name, "rt_b_pairp") ||
            al_equal(rt_name, "rt_b_equal") ||
            al_equal(rt_name, "rt_el_core"));
        }
        case int64_t{11}:
        {
          return (al_equal(rt_name, "rt_b_fx_add") ||
            al_equal(rt_name, "rt_b_fx_sub") ||
            al_equal(rt_name, "rt_b_fx_mul") ||
            al_equal(rt_name, "rt_b_fx_div") ||
            al_equal(rt_name, "rt_b_fx_mod") ||
            al_equal(rt_name, "rt_b_slicep") ||
            al_equal(rt_name, "rt_b_length") ||
            al_equal(rt_name, "rt_b_f64_lt") ||
            al_equal(rt_name, "rt_b_f64_gt") ||
            al_equal(rt_name, "rt_b_f64_eq") ||
            al_equal(rt_name, "rt_rem_slot") ||
            al_equal(rt_name, "rt_b_num_eq") ||
            al_equal(rt_name, "rt_f64_both"));
        }
        case int64_t{12}:
        {
          return (al_equal(rt_name, "rt_b_symbolp") ||
            al_equal(rt_name, "rt_b_stringp") ||
            al_equal(rt_name, "rt_b_numberp") ||
            al_equal(rt_name, "rt_b_futurep") ||
            al_equal(rt_name, "rt_b_u8_vecp") ||
            al_equal(rt_name, "rt_b_vec_len") ||
            al_equal(rt_name, "rt_b_map_len") ||
            al_equal(rt_name, "rt_slice_chk") ||
            al_equal(rt_name, "rt_b_map_has") ||
            al_equal(rt_name, "rt_b_map_get") ||
            al_equal(rt_name, "rt_f64_unbox") ||
            al_equal(rt_name, "rt_crc32c_hw"));
        }
        case int64_t{13}:
        {
          return (al_equal(rt_name, "rt_b_fx_sub_v") ||
            al_equal(rt_name, "rt_b_f64_vecp") ||
            al_equal(rt_name, "rt_b_i64_vecp") ||
            al_equal(rt_name, "rt_b_f32_vecp") ||
            al_equal(rt_name, "rt_b_i32_vecp") ||
            al_equal(rt_name, "rt_equal_bool") ||
            al_equal(rt_name, "rt_b_slice_eq") ||
            al_equal(rt_name, "rt_val_to_i64") ||
            al_equal(rt_name, "rt_ryu_ent_mv") ||
            al_equal(rt_name, "rt_ryu_format") ||
            al_equal(rt_name, "rt_err_u8_rng"));
        }
        case int64_t{14}:
        {
          return (al_equal(rt_name, "rt_b_functionp") ||
            al_equal(rt_name, "rt_b_slice_len") ||
            al_equal(rt_name, "rt_b_char_code") ||
            al_equal(rt_name, "rt_b_slice_ref") ||
            al_equal(rt_name, "rt_arena_enter") ||
            al_equal(rt_name, "rt_big_cmp_abs") ||
            al_equal(rt_name, "rt_err_i32_rng"));
        }
        case int64_t{15}:
        {
          return (al_equal(rt_name, "rt_b_u8_vec_len") ||
            al_equal(rt_name, "rt_b_u8_vec_ref") ||
            al_equal(rt_name, "rt_b_u8_vec_sum") ||
            al_equal(rt_name, "rt_str_range_eq") ||
            al_equal(rt_name, "rt_b_bytes_byte") ||
            al_equal(rt_name, "rt_b_unix_close"));
        }
        case int64_t{16}:
        {
          return (al_equal(rt_name, "rt_b_f64_vec_len") ||
            al_equal(rt_name, "rt_b_i64_vec_len") ||
            al_equal(rt_name, "rt_b_f32_vec_len") ||
            al_equal(rt_name, "rt_b_i32_vec_len") ||
            al_equal(rt_name, "rt_b_string_find") ||
            al_equal(rt_name, "rt_b_i32_vec_ref") ||
            al_equal(rt_name, "rt_b_u8_vec_find") ||
            al_equal(rt_name, "rt_b_map_get_raw") ||
            al_equal(rt_name, "rt_b_map_has_raw") ||
            al_equal(rt_name, "rt_arena_exit_mv") ||
            al_equal(rt_name, "rt_w1d_hash_seed"));
        }
        case int64_t{17}:
        {
          return (al_equal(rt_name, "rt_b_char_code_at") ||
            al_equal(rt_name, "rt_b_string_eq_at") ||
            al_equal(rt_name, "rt_b_bytes_u32_at") ||
            al_equal(rt_name, "rt_val_to_raw_i64") ||
            al_equal(rt_name, "rt_f64_from_i64_u") ||
            al_equal(rt_name, "rt_w1d_in_nursery") ||
            al_equal(rt_name, "rt_ffi_memcpy_raw"));
        }
        case int64_t{18}:
        {
          return (al_equal(rt_name, "rt_b_string_length") ||
            al_equal(rt_name, "rt_b_bytes_skip_ws") ||
            al_equal(rt_name, "rt_arena_unwind_to") ||
            al_equal(rt_name, "rt_b_recv_deadline") ||
            al_equal(rt_name, "rt_b_f64_vec_sum_u") ||
            al_equal(rt_name, "rt_b_f64_vec_dot_u"));
        }
        case int64_t{19}:
        {
          return (al_equal(rt_name, "rt_b_recv_stash_put") ||
            al_equal(rt_name, "rt_b_shm_ring_close") ||
            al_equal(rt_name, "rt_w1d_vec_writable") ||
            al_equal(rt_name, "rt_b_map_get_id_sub"));
        }
        case int64_t{20}:
        {
          return (al_equal(rt_name, "rt_map_get_str_range") ||
            al_equal(rt_name, "rt_b_map_get_sym_raw") ||
            al_equal(rt_name, "rt_b_map_has_sym_raw") ||
            al_equal(rt_name, "rt_b_map_get_str_sub") ||
            al_equal(rt_name, "rt_b_bytes_find_byte") ||
            al_equal(rt_name, "rt_b_recv_stash_take") ||
            al_equal(rt_name, "rt_b_shm_ring_attach") ||
            al_equal(rt_name, "rt_sha1_blocks_shani"));
        }
        case int64_t{22}:
        {
          return al_equal(rt_name, "rt_sha256_blocks_shani");
        }
        case int64_t{24}:
        {
          return al_equal(rt_name, "rt_arena_unwind_to_depth");
        }
        case int64_t{25}:
        {
          return al_equal(rt_name, "rt_b_bytes_find_non_ascii");
        }
        case int64_t{28}:
        {
          return al_equal(rt_name, "rt_b_bytes_find_html_special");
        }
        default: break;
      }
    }
    return false;
  }
}

/// Length-bucketed O(1) lookup table for all fixed-arity AArch64 runtime helpers (0, 1, 2, 3, 4, or 7 args; -1 if unknown).
[[nodiscard]] AlVal xa_be_a64_rt_fixed_arity_1(auto rt_name) {
  if (al_truthy(xa_word_rt_arity2_p(rt_name))) {
    return int64_t{2};
  } else if (al_truthy(xa_word_rt_arity1_p(rt_name))) {
    return int64_t{1};
  } else if (al_truthy(xa_word_rt_arity4_p(rt_name))) {
    return int64_t{4};
  } else if (al_truthy(xa_word_rt_arity3_p(rt_name))) {
    return int64_t{3};
  } else if (al_truthy(xa_word_rt_arity5_p(rt_name))) {
    return int64_t{5};
  } else if (al_truthy(xa_word_rt_arity6_p(rt_name))) {
    return int64_t{6};
  } else if (al_truthy(xa_word_rt_arity7_p(rt_name))) {
    return int64_t{7};
  } else if (al_truthy(xa_word_rt_arity8_p(rt_name))) {
    return int64_t{8};
  } else if (al_truthy(xa_word_rt_arity9_p(rt_name))) {
    return int64_t{9};
  } else {
    const auto xar_case_k = al_len(rt_name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{6}:
        {
          if (al_equal(rt_name, "rt_neg")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_cmp")) {
            return int64_t{2};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{7}:
        {
          if (al_equal(rt_name, "rt_add2") ||
            al_equal(rt_name, "rt_b_at") ||
            al_equal(rt_name, "rt_b_eq") ||
            al_equal(rt_name, "rt_b_ge") ||
            al_equal(rt_name, "rt_b_gt") ||
            al_equal(rt_name, "rt_b_le") ||
            al_equal(rt_name, "rt_b_lt") ||
            al_equal(rt_name, "rt_div2") ||
            al_equal(rt_name, "rt_mod2") ||
            al_equal(rt_name, "rt_mul2") ||
            al_equal(rt_name, "rt_sub2")) {
            return int64_t{2};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{8}:
        {
          if (al_equal(rt_name, "rt_alloc") ||
            al_equal(rt_name, "rt_b_car") ||
            al_equal(rt_name, "rt_b_cdr") ||
            al_equal(rt_name, "rt_b_f64") ||
            al_equal(rt_name, "rt_b_int") ||
            al_equal(rt_name, "rt_b_len") ||
            al_equal(rt_name, "rt_b_not") ||
            al_equal(rt_name, "rt_b_str") ||
            al_equal(rt_name, "rt_b_sym")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_elt") ||
            al_equal(rt_name, "rt_b_nth") ||
            al_equal(rt_name, "rt_cmp_i")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_put")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{9}:
        {
          if (al_equal(rt_name, "rt_b_recv") || al_equal(rt_name, "rt_b_self")) {
            return int64_t{0};
          } else if (al_equal(rt_name, "rt_b_caar") ||
            al_equal(rt_name, "rt_b_cadr") ||
            al_equal(rt_name, "rt_b_cdar") ||
            al_equal(rt_name, "rt_b_cddr") ||
            al_equal(rt_name, "rt_b_f64p") ||
            al_equal(rt_name, "rt_b_mapp") ||
            al_equal(rt_name, "rt_b_null") ||
            al_equal(rt_name, "rt_b_pidp") ||
            al_equal(rt_name, "rt_b_vecp")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_cons") ||
            al_equal(rt_name, "rt_b_fxor") ||
            al_equal(rt_name, "rt_b_pmap") ||
            al_equal(rt_name, "rt_b_send")) {
            return int64_t{2};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{10}:
        {
          if (al_equal(rt_name, "rt_b_force") ||
            al_equal(rt_name, "rt_b_pairp") ||
            al_equal(rt_name, "rt_f64_box")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_assoc") ||
            al_equal(rt_name, "rt_b_equal") ||
            al_equal(rt_name, "rt_b_fx_eq") ||
            al_equal(rt_name, "rt_b_fx_ge") ||
            al_equal(rt_name, "rt_b_fx_gt") ||
            al_equal(rt_name, "rt_b_fx_le") ||
            al_equal(rt_name, "rt_b_fx_lt") ||
            al_equal(rt_name, "rt_b_fxand") ||
            al_equal(rt_name, "rt_b_fxshl") ||
            al_equal(rt_name, "rt_b_fxshr") ||
            al_equal(rt_name, "rt_b_fxxor") ||
            al_equal(rt_name, "rt_b_spawn")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_slice")) {
            return int64_t{3};
          } else if (al_equal(rt_name, "rt_b_pfold")) {
            return int64_t{4};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{11}:
        {
          if (al_equal(rt_name, "rt_b_future") ||
            al_equal(rt_name, "rt_b_length") ||
            al_equal(rt_name, "rt_b_sha256") ||
            al_equal(rt_name, "rt_b_slicep") ||
            al_equal(rt_name, "rt_b_xa_try")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_f64_eq") ||
            al_equal(rt_name, "rt_b_f64_gt") ||
            al_equal(rt_name, "rt_b_f64_lt") ||
            al_equal(rt_name, "rt_b_fx_add") ||
            al_equal(rt_name, "rt_b_fx_div") ||
            al_equal(rt_name, "rt_b_fx_mod") ||
            al_equal(rt_name, "rt_b_fx_mul") ||
            al_equal(rt_name, "rt_b_fx_sub") ||
            al_equal(rt_name, "rt_b_member") ||
            al_equal(rt_name, "rt_b_num_eq") ||
            al_equal(rt_name, "rt_rem_slot")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_call_clo")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{12}:
        {
          if (al_equal(rt_name, "rt_b_f64_i64") ||
            al_equal(rt_name, "rt_b_futurep") ||
            al_equal(rt_name, "rt_b_map_len") ||
            al_equal(rt_name, "rt_b_monitor") ||
            al_equal(rt_name, "rt_b_numberp") ||
            al_equal(rt_name, "rt_b_par_run") ||
            al_equal(rt_name, "rt_b_reverse") ||
            al_equal(rt_name, "rt_b_stringp") ||
            al_equal(rt_name, "rt_b_symbolp") ||
            al_equal(rt_name, "rt_b_u8_vecp") ||
            al_equal(rt_name, "rt_b_vec_len") ||
            al_equal(rt_name, "rt_f64_unbox")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_f64_add") ||
            al_equal(rt_name, "rt_b_f64_div") ||
            al_equal(rt_name, "rt_b_f64_mul") ||
            al_equal(rt_name, "rt_b_f64_sub") ||
            al_equal(rt_name, "rt_b_map_del") ||
            al_equal(rt_name, "rt_b_map_get") ||
            al_equal(rt_name, "rt_b_map_has") ||
            al_equal(rt_name, "rt_b_vec_ref") ||
            al_equal(rt_name, "rt_vref_f64s") ||
            al_equal(rt_name, "rt_vref_i64s") ||
            al_equal(rt_name, "rt_add2_fold") ||
            al_equal(rt_name, "rt_sub2_fold") ||
            al_equal(rt_name, "rt_mul2_fold")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_map_put") ||
            al_equal(rt_name, "rt_b_vec_set") ||
            al_equal(rt_name, "rt_slice_chk") ||
            al_equal(rt_name, "rt_crc32c_hw")) {
            return int64_t{3};
          } else if (al_equal(rt_name, "rt_alloc_clo")) {
            return int64_t{4};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{13}:
        {
          if (al_equal(rt_name, "rt_b_cli_args") ||
            al_equal(rt_name, "rt_b_make_map") ||
            al_equal(rt_name, "rt_b_sys_argv") ||
            al_equal(rt_name, "rt_err_u8_rng")) {
            return int64_t{0};
          } else if (al_equal(rt_name, "rt_arena_exit") ||
            al_equal(rt_name, "rt_b_f32_vecp") ||
            al_equal(rt_name, "rt_b_f64_sqrt") ||
            al_equal(rt_name, "rt_b_f64_floor") ||
            al_equal(rt_name, "rt_b_f64_ceil") ||
            al_equal(rt_name, "rt_b_f64_trunc") ||
            al_equal(rt_name, "rt_b_f64_vecp") ||
            al_equal(rt_name, "rt_b_i32_vecp") ||
            al_equal(rt_name, "rt_b_i64_vecp") ||
            al_equal(rt_name, "rt_b_map_keys") ||
            al_equal(rt_name, "rt_b_sys_stat") ||
            al_equal(rt_name, "rt_i64_to_val") ||
            al_equal(rt_name, "rt_sb_longjmp") ||
            al_equal(rt_name, "rt_u64_to_val") ||
            al_equal(rt_name, "rt_val_to_i64")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_make_pid") ||
            al_equal(rt_name, "rt_b_pmap_vec") ||
            al_equal(rt_name, "rt_b_slice_eq") ||
            al_equal(rt_name, "rt_b_sys_exec") ||
            al_equal(rt_name, "rt_equal_bool")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_map_fold") || al_equal(rt_name, "rt_ryu_format")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{14}:
        {
          if (al_equal(rt_name, "rt_arena_enter") ||
            al_equal(rt_name, "rt_b_read_line") ||
            al_equal(rt_name, "rt_err_i32_rng")) {
            return int64_t{0};
          } else if (al_equal(rt_name, "rt_b_bytes_u32") ||
            al_equal(rt_name, "rt_b_bytes_u64") ||
            al_equal(rt_name, "rt_b_char_code") ||
            al_equal(rt_name, "rt_b_functionp") ||
            al_equal(rt_name, "rt_b_mmap_file") ||
            al_equal(rt_name, "rt_b_print_str") ||
            al_equal(rt_name, "rt_b_proc_wait") ||
            al_equal(rt_name, "rt_b_read_file") ||
            al_equal(rt_name, "rt_b_slice_len") ||
            al_equal(rt_name, "rt_b_sys_lstat") ||
            al_equal(rt_name, "rt_b_sys_mkdir")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_map_merge") ||
            al_equal(rt_name, "rt_b_slice_ref") ||
            al_equal(rt_name, "rt_cstr_to_num") ||
            al_equal(rt_name, "rt_str_append2")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_substring")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{15}:
        {
          if (al_equal(rt_name, "rt_b_sys_getcwd")) {
            return int64_t{0};
          } else if (al_equal(rt_name, "rt_b_bytes_byte") ||
            al_equal(rt_name, "rt_b_f64_to_int") ||
            al_equal(rt_name, "rt_b_f64_to_str") ||
            al_equal(rt_name, "rt_b_parse_lisp") ||
            al_equal(rt_name, "rt_b_proc_spawn") ||
            al_equal(rt_name, "rt_b_sys_unlink") ||
            al_equal(rt_name, "rt_b_u8_vec_len") ||
            al_equal(rt_name, "rt_b_u8_vec_sum") ||
            al_equal(rt_name, "rt_b_unix_close") ||
            al_equal(rt_name, "rt_f64_box_slow") ||
            al_equal(rt_name, "rt_fbip_reverse")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_proc_write") ||
            al_equal(rt_name, "rt_b_string_ref") ||
            al_equal(rt_name, "rt_b_sys_rename") ||
            al_equal(rt_name, "rt_b_u8_vec_ref") ||
            al_equal(rt_name, "rt_b_unix_write") ||
            al_equal(rt_name, "rt_b_write_file") ||
            al_equal(rt_name, "rt_call_clo_vec")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_u8_vec_set") ||
            al_equal(rt_name, "rt_fbip_map_put") ||
            al_equal(rt_name, "rt_fbip_vec_set")) {
            return int64_t{3};
          } else if (al_equal(rt_name, "rt_clone_thread") || al_equal(rt_name, "rt_str_range_eq")) {
            return int64_t{4};
          } else {
            return int64_t{-1};
          }
        }
        case int64_t{16}:
        {
          if (al_equal(rt_name, "rt_arena_exit_mv") ||
            al_equal(rt_name, "rt_b_sys_time_ns") ||
            al_equal(rt_name, "rt_ffi_state_get")) {
            return int64_t{0};
          } else if (al_equal(rt_name, "rt_b_f32_vec_len") ||
            al_equal(rt_name, "rt_b_f32_vec_sum") ||
            al_equal(rt_name, "rt_b_f64_vec_len") ||
            al_equal(rt_name, "rt_b_f64_vec_sum") ||
            al_equal(rt_name, "rt_b_format_sexp") ||
            al_equal(rt_name, "rt_b_i32_vec_len") ||
            al_equal(rt_name, "rt_b_i32_vec_sum") ||
            al_equal(rt_name, "rt_b_i64_vec_len") ||
            al_equal(rt_name, "rt_b_i64_vec_sum") ||
            al_equal(rt_name, "rt_b_sys_readdir") ||
            al_equal(rt_name, "rt_b_unix_accept") ||
            al_equal(rt_name, "rt_b_unix_listen") ||
            al_equal(rt_name, "rt_ffi_state_set") ||
            al_equal(rt_name, "rt_unwind_return")) {
            return int64_t{1};
          } else if (al_equal(rt_name, "rt_b_append_file") ||
            al_equal(rt_name, "rt_b_f32_vec_add") ||
            al_equal(rt_name, "rt_b_f32_vec_dot") ||
            al_equal(rt_name, "rt_b_f32_vec_ref") ||
            al_equal(rt_name, "rt_b_f64_vec_add") ||
            al_equal(rt_name, "rt_b_f64_vec_dot") ||
            al_equal(rt_name, "rt_b_f64_vec_mul") ||
            al_equal(rt_name, "rt_b_f64_vec_ref") ||
            al_equal(rt_name, "rt_b_hmac_sha256") ||
            al_equal(rt_name, "rt_b_i32_vec_add") ||
            al_equal(rt_name, "rt_b_i32_vec_dot") ||
            al_equal(rt_name, "rt_b_i32_vec_ref") ||
            al_equal(rt_name, "rt_b_i64_vec_ref") ||
            al_equal(rt_name, "rt_b_map_get_raw") ||
            al_equal(rt_name, "rt_b_map_has_raw") ||
            al_equal(rt_name, "rt_b_node_listen") ||
            al_equal(rt_name, "rt_b_string_join") ||
            al_equal(rt_name, "rt_b_u8_vec_make")) {
            return int64_t{2};
          } else if (al_equal(rt_name, "rt_b_f32_vec_set") ||
            al_equal(rt_name, "rt_b_f64_vec_set") ||
            al_equal(rt_name, "rt_b_i32_vec_set") ||
            al_equal(rt_name, "rt_b_i64_vec_set") ||
            al_equal(rt_name, "rt_b_string_find") ||
            al_equal(rt_name, "rt_b_u8_vec_find") ||
            al_equal(rt_name, "rt_b_xa_jit_call")) {
            return int64_t{3};
          } else {
            return int64_t{-1};
          }
        }
        default: break;
      }
    }
    return xa_be_a64_rt_fixed_arity_1_g2(rt_name);
  }
}

/// Dispatch group 2 of `xa-be-a64-rt-fixed-arity-1` covering the `17` through `28` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
[[nodiscard]] AlVal xa_be_a64_rt_fixed_arity_1_g2(auto rt_name) {
  const auto xar_case_k = al_len(rt_name);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{17}:
      {
        if (al_equal(rt_name, "rt_b_bytes_concat") ||
          al_equal(rt_name, "rt_b_recv_timeout") ||
          al_equal(rt_name, "rt_b_sys_readlink") ||
          al_equal(rt_name, "rt_b_unix_connect") ||
          al_equal(rt_name, "rt_b_write_stdout") ||
          al_equal(rt_name, "rt_f64_from_i64_u") ||
          al_equal(rt_name, "rt_f64_to_str_raw") ||
          al_equal(rt_name, "rt_ffi_handle_new") ||
          al_equal(rt_name, "rt_ffi_handle_get") ||
          al_equal(rt_name, "rt_val_to_raw_i64")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_bytes_i64_at") ||
          al_equal(rt_name, "rt_b_bytes_u32_at") ||
          al_equal(rt_name, "rt_b_bytes_u64_at") ||
          al_equal(rt_name, "rt_b_char_code_at") ||
          al_equal(rt_name, "rt_b_f32_vec_make") ||
          al_equal(rt_name, "rt_b_i32_vec_make") ||
          al_equal(rt_name, "rt_b_i64_vec_make") ||
          al_equal(rt_name, "rt_ffi_handle_set") ||
          al_equal(rt_name, "rt_ffi_handle_put")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_f64_vec_axpy") ||
          al_equal(rt_name, "rt_b_node_connect") ||
          al_equal(rt_name, "rt_b_string_eq_at")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{18}:
      {
        if (al_equal(rt_name, "rt_b_print_err_str") ||
          al_equal(rt_name, "rt_b_recv_deadline") ||
          al_equal(rt_name, "rt_b_recv_mbox_raw") ||
          al_equal(rt_name, "rt_b_string_length") ||
          al_equal(rt_name, "rt_b_f64_vec_sum_u") ||
          al_equal(rt_name, "rt_ffi_handle_free") ||
          al_equal(rt_name, "rt_ffi_handle_take")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_arena_unwind_to") ||
          al_equal(rt_name, "rt_b_bytes_skip_ws") ||
          al_equal(rt_name, "rt_b_f32_vec_scale") ||
          al_equal(rt_name, "rt_b_f64_vec_scale") ||
          al_equal(rt_name, "rt_b_write_elf_raw") ||
          al_equal(rt_name, "rt_b_f64_vec_dot_u")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_shm_ring_call")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{19}:
      {
        if (al_equal(rt_name, "rt_b_format_program") ||
          al_equal(rt_name, "rt_b_map_from_pairs") ||
          al_equal(rt_name, "rt_b_proc_read_line") ||
          al_equal(rt_name, "rt_b_recv_stash_put") ||
          al_equal(rt_name, "rt_b_shm_ring_close") ||
          al_equal(rt_name, "rt_b_unix_read_line")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_str_range_to_str") ||
          al_equal(rt_name, "rt_str_range_to_sym") ||
          al_equal(rt_name, "rt_b_map_get_id_sub")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_jit_invoke_tramp")) {
          return int64_t{7};
        } else if (al_equal(rt_name, "rt_b_f64_vec_axpy_u")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{20}:
      {
        if (al_equal(rt_name, "rt_b_recv_stash_take")) {
          return int64_t{0};
        } else if (al_equal(rt_name, "rt_b_shm_ring_attach") ||
          al_equal(rt_name, "rt_b_slice_to_string") ||
          al_equal(rt_name, "rt_b_slice_to_symbol") ||
          al_equal(rt_name, "rt_b_string_downcase") ||
          al_equal(rt_name, "rt_b_f64_vec_scale_u") ||
          al_equal(rt_name, "rt_ffi_handle_poison")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_bytes_scan_atom") ||
          al_equal(rt_name, "rt_b_map_get_sym_raw") ||
          al_equal(rt_name, "rt_b_map_has_sym_raw") ||
          al_equal(rt_name, "rt_ffi_cbytes_to_val")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_bytes_find_byte") ||
          al_equal(rt_name, "rt_b_bytes_patch_u32") ||
          al_equal(rt_name, "rt_b_map_get_str_sub") ||
          al_equal(rt_name, "rt_ffi_f64_dot_ptr_u") ||
          al_equal(rt_name, "rt_sha1_blocks_shani")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_map_get_str_range")) {
          return int64_t{4};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{21}:
      {
        if (al_equal(rt_name, "rt_b_sys_wall_seconds")) {
          return int64_t{0};
        } else if (al_equal(rt_name, "rt_b_number_to_string") ||
          al_equal(rt_name, "rt_b_string_to_number") ||
          al_equal(rt_name, "rt_b_string_to_symbol") ||
          al_equal(rt_name, "rt_b_symbol_to_string") ||
          al_equal(rt_name, "rt_b_u8_vec_from_list") ||
          al_equal(rt_name, "rt_ffi_handle_valid_p")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_bytes_write_file")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{22}:
      {
        if (al_equal(rt_name, "rt_b_f32_vec_from_list") ||
          al_equal(rt_name, "rt_b_f64_vec_from_list") ||
          al_equal(rt_name, "rt_b_i32_vec_from_list") ||
          al_equal(rt_name, "rt_b_i64_vec_from_list")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_fbip_f64_vec_axpy_u")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_sha256_blocks_shani")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{23}:
      {
        if (al_equal(rt_name, "rt_b_unix_write_bounded")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_ffi_cmutbytes_to_val")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{24}:
      {
        if (al_equal(rt_name, "rt_arena_unwind_to_depth")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{25}:
      {
        if (al_equal(rt_name, "rt_b_bytes_find_non_ascii")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{27}:
      {
        if (al_equal(rt_name, "rt_b_unix_read_line_bounded")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{28}:
      {
        if (al_equal(rt_name, "rt_b_bytes_find_html_special")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Legacy alias forwarding to O(1) length-bucketed `xa-be-a64-rt-fixed-arity-1`.
[[nodiscard]] AlVal xa_be_a64_rt_fixed_arity_2(auto rt_name) {
  return xa_be_a64_rt_fixed_arity_1(rt_name);
}

/// Build the AArch64 runtime ABI descriptor `(name arity variadic-p gc-p clobbers kind)`.
[[nodiscard]] AlVal xa_be_a64_rt_abi(auto rt_name) {
  const auto var_p = xa_be_a64_rt_variadic_p(al_narrow<std::string>(rt_name));
  const auto arity = al_if(al_truthy(var_p), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_rt_fixed_arity_1(rt_name); });
  const auto gc_p = (!xa_be_a64_rt_nogc_p(al_narrow<std::string>(rt_name)));
  const auto clobs = xa_be_a64_c_clobbers();
  const auto kind = (al_truthy(var_p) ? al_sym("variadic") : al_sym("fixed"));
  return al_list(rt_name, arity, var_p, gc_p, clobs, kind);
}

/// Map an AArch64 GPR name (`"x0"`..`"x30"`, `"sp"`) to register number 0..31, or -1.
[[nodiscard]] AlVal xa_be_a64_gpr_id(auto rname) {
  if (!al_is_str(rname)) {
    return int64_t{-1};
  } else {
    const auto n = al_len(rname);
    if (n == int64_t{2}) {
      const auto c0 = al_at_c<0>(rname);
      const auto c1 = al_at_c<1>(rname);
      if ((c0 == int64_t{120}) && (c1 >= int64_t{48}) && (c1 <= int64_t{57})) {
        return al_fx_sub(c1, int64_t{48});
      } else if ((c0 == int64_t{115}) && (c1 == int64_t{112})) {
        return int64_t{31};
      } else {
        return int64_t{-1};
      }
    } else if ((n == int64_t{3}) && (al_at_c<0>(rname) == int64_t{120})) {
      const auto c1 = al_at_c<1>(rname);
      const auto c2 = al_at_c<2>(rname);
      if ((c1 == int64_t{49}) && (c2 >= int64_t{48}) && (c2 <= int64_t{57})) {
        return al_fx_add(int64_t{10}, al_fx_sub(c2, int64_t{48}));
      } else if ((c1 == int64_t{50}) && (c2 >= int64_t{48}) && (c2 <= int64_t{57})) {
        return al_fx_add(int64_t{20}, al_fx_sub(c2, int64_t{48}));
      } else if ((c1 == int64_t{51}) && (c2 == int64_t{48})) {
        return int64_t{30};
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Map an AArch64 FP/SIMD register name (`"d0"`..`"d31"`) to register number 0..31, or -1.
[[nodiscard]] AlVal xa_be_a64_fpr_id(auto rname) {
  if (!al_is_str(rname)) {
    return int64_t{-1};
  } else {
    const auto n = al_len(rname);
    if ((n == int64_t{2}) && (al_at_c<0>(rname) == int64_t{100})) {
      const auto c1 = al_at_c<1>(rname);
      if ((c1 >= int64_t{48}) && (c1 <= int64_t{57})) {
        return al_fx_sub(c1, int64_t{48});
      } else {
        return int64_t{-1};
      }
    } else if ((n == int64_t{3}) && (al_at_c<0>(rname) == int64_t{100})) {
      const auto c1 = al_at_c<1>(rname);
      const auto c2 = al_at_c<2>(rname);
      if ((c1 == int64_t{49}) && (c2 >= int64_t{48}) && (c2 <= int64_t{57})) {
        return al_fx_add(int64_t{10}, al_fx_sub(c2, int64_t{48}));
      } else if ((c1 == int64_t{50}) && (c2 >= int64_t{48}) && (c2 <= int64_t{57})) {
        return al_fx_add(int64_t{20}, al_fx_sub(c2, int64_t{48}));
      } else if ((c1 == int64_t{51}) && ((c2 == int64_t{48}) || (c2 == int64_t{49}))) {
        return al_fx_add(int64_t{30}, al_fx_sub(c2, int64_t{48}));
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Frame descriptor (28-element vector, indices 0..27):
/// (vec 'a64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
///      stage-start saved-roots saved-raw-offs saved-rawsave-offs saved-fpsave-offs
///      raw-off-map tmp0-off tmp1-off tmp2-off tmp3-off total-below vrep-m has-simd live-m
///      prof-fid prof-off alloca-base alloca-map pos-after-prof xloc-map tier2-out-bytes csp-call-sites)
/// Frame accessor: whether the prologue writes a GC-scanned slot count at `[x29 - 8]`.
[[nodiscard]] AlVal xa_be_a64_fr_counted_p(auto fr) {
  return al_at_c<1>(fr);
}

/// Frame accessor: whether the leaf function omits `stp x29, x30` and stack frame allocation.
[[nodiscard]] AlVal xa_be_a64_fr_frameless_p(auto fr) {
  return al_at_c<2>(fr);
}

/// Frame accessor: number of RA-allocated GC spill slots plus saved callee-root slots.
[[nodiscard]] AlVal xa_be_a64_fr_n_gc_ra(auto fr) {
  return al_at_c<3>(fr);
}

/// Frame accessor: peak GC-rooted staging slots needed for variadic/closure calls, closures, or arena exits.
[[nodiscard]] AlVal xa_be_a64_fr_max_stage(auto fr) {
  return al_at_c<4>(fr);
}

/// Frame accessor: total GC-scanned slots below `[x29 - 8]`, padded so `(1 + n-tot)` is even for 16B alignment.
[[nodiscard]] AlVal xa_be_a64_fr_n_tot(auto fr) {
  return al_at_c<5>(fr);
}

/// Frame accessor: starting GC-slot index of the reusable call/closure staging area.
[[nodiscard]] AlVal xa_be_a64_fr_stage_start(auto fr) {
  return al_at_c<6>(fr);
}

/// Frame accessor: callee-saved GC-root GPR names (`x19..x22`) preserved by this function.
[[nodiscard]] AlVal xa_be_a64_fr_saved_roots(auto fr) {
  return al_at_c<7>(fr);
}

/// Frame accessor: `(reg . fp-off)` save offsets for callee-saved root GPRs in uncounted frames.
[[nodiscard]] AlVal xa_be_a64_fr_saved_raw_offs(auto fr) {
  return al_at_c<8>(fr);
}

/// Frame accessor: `(reg . fp-off)` save offsets for raw callee-saved GPRs (`x23..x25`).
[[nodiscard]] AlVal xa_be_a64_fr_saved_rawsave(auto fr) {
  return al_at_c<9>(fr);
}

/// Frame accessor: `(reg . fp-off)` save offsets for callee-saved FP registers (`d8..d15`).
[[nodiscard]] AlVal xa_be_a64_fr_saved_fpsave(auto fr) {
  return al_at_c<10>(fr);
}

/// Frame accessor: map from RA raw/SIMD spill slot index to negative `x29` byte offset.
[[nodiscard]] AlVal xa_be_a64_fr_raw_map(auto fr) {
  return al_at_c<11>(fr);
}

/// Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp0.
[[nodiscard]] AlVal xa_be_a64_fr_tmp0(auto fr) {
  return al_at_c<12>(fr);
}

/// Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp1.
[[nodiscard]] AlVal xa_be_a64_fr_tmp1(auto fr) {
  return al_at_c<13>(fr);
}

/// Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp2.
[[nodiscard]] AlVal xa_be_a64_fr_tmp2(auto fr) {
  return al_at_c<14>(fr);
}

/// Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp3.
[[nodiscard]] AlVal xa_be_a64_fr_tmp3(auto fr) {
  return al_at_c<15>(fr);
}

/// Frame accessor: total 16B-aligned bytes subtracted from `sp` below saved `(x29, x30)`.
[[nodiscard]] AlVal xa_be_a64_fr_tot_below(auto fr) {
  return al_at_c<16>(fr);
}

/// Frame accessor: map from vreg id to normalized representation (`"val"`, `"f64"`, `"simd"`, etc.).
[[nodiscard]] AlVal xa_be_a64_fr_vrep_m(auto fr) {
  return al_at_c<17>(fr);
}

/// Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte Q-register saves/moves.
[[nodiscard]] AlVal xa_be_a64_fr_has_simd(auto fr) {
  return al_at_c<18>(fr);
}

/// Frame accessor: lookup set of live vreg ids used to elide stores to dead parameters/destinations.
[[nodiscard]] AlVal xa_be_a64_fr_live_m(auto fr) {
  return al_at_c<19>(fr);
}

/// Frame accessor: profiler function id from `(prof-fid N)`, or nil when unprofiled.
[[nodiscard]] AlVal xa_be_a64_fr_prof_fid(auto fr) {
  return al_at_c<20>(fr);
}

/// Frame accessor: negative `x29` offset of the 8-byte `CNTVCT_EL0` entry timestamp slot.
[[nodiscard]] AlVal xa_be_a64_fr_prof_off(auto fr) {
  return al_at_c<21>(fr);
}

/// Frame accessor: lowest negative `x29` offset anchoring `l.alloca` raw stack buffers.
[[nodiscard]] AlVal xa_be_a64_fr_alloca_base(auto fr) {
  return al_at_c<22>(fr);
}

/// Frame accessor: map from `l.alloca` destination vreg name to offset relative to `alloca-base`.
[[nodiscard]] AlVal xa_be_a64_fr_alloca_map(auto fr) {
  return al_at_c<23>(fr);
}

/// Frame accessor: byte offset below `x29` immediately after spills and optional profiler slot.
[[nodiscard]] AlVal xa_be_a64_fr_pos_after_prof(auto fr) {
  return al_at_c<24>(fr);
}

/// Frame accessor: pre-resolved `vname -> xloc` operand map built once per function.
[[nodiscard]] AlVal xa_be_a64_fr_xloc_map(auto fr) {
  return al_at_c<25>(fr);
}

/// Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
/// frame trimming never shrinks it.
[[nodiscard]] AlVal xa_be_a64_fr_tier2_out_bytes(auto fr) {
  if (al_len(fr) > int64_t{26}) {
    return al_at_c<26>(fr);
  } else {
    return int64_t{0};
  }
}

/// Frame accessor: the cold-safepoint call sites `((ins . saves) ...)` of xa-be-a64-csp-call-sites (nil for hand-built
/// frames, which hold no cold-safepoint call).
[[nodiscard]] AlVal xa_be_a64_fr_csp_call_sites(auto fr) {
  if (al_len(fr) > int64_t{27}) {
    return al_at_c<27>(fr);
  } else {
    return nullptr;
  }
}

/// Test whether an AIR attribute list has a truthy flag (bare attribute or `(key val)`).
[[nodiscard]] AlVal xa_be_a64_attr_flag_p(auto attrs, auto key) {
  const auto h = xa_air_v_get_attr(attrs, key);
  if (al_is_null(h)) {
    return xa_air_v_has_attr_p(attrs, key);
  } else {
    return (!al_is_null(al_tail(h)));
  }
}

/// Validate that all switch arms have fixnum-sized integer keys and compute their `[min, max]` range.
[[nodiscard]] AlVal xa_be_a64_switch_jtbl_scan(auto arms, auto mn, auto mx, auto n) {
  if (al_is_null(arms)) {
    return al_list(n, mn, mx);
  } else {
    const auto key = xa_air_v_op_arg1(al_head(arms));
    if ((!al_is_int(key)) || al_is_f64(key) || (!al_truthy(xa_be_a64_fixnum_fits(key)))) {
      return nullptr;
    } else {
      const auto nmn = al_if((al_is_null(mn) || (key < mn)), [&]() { return key; }, [&]() { return mn; });
      const auto nmx = al_if((al_is_null(mx) || (key > mx)), [&]() { return key; }, [&]() { return mx; });
      return xa_be_a64_switch_jtbl_scan(al_tail(arms), nmn, nmx, al_fx_add(n, int64_t{1}));
    }
  }
}

/// Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
[[nodiscard]] AlVal xa_be_a64_switch_jtbl_info_fn(auto air_fn, auto args, auto valtbl) {
  return xa_be_leaf_nojt_jinfo(
    xa_be_leaf_nojt_p(air_fn),
    xa_be_a64_switch_jtbl_info(args, valtbl)
  );
}

/// Check if a switch qualifies for dense jump-table dispatch (>=4 integer arms, span <= 256, dense)
/// and return its jump-table metadata.
[[nodiscard]] AlVal xa_be_a64_switch_jtbl_info(auto args, auto valtbl) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto op_scrut = al_head(args);
    const auto sty = xa_air_v_op_type(op_scrut, valtbl);
    const auto scrut_val_p = xa_air_v_type_is_p(sty, "val");
    const auto rev_rest = al_reverse(al_tail(args));
    const auto def_bref = al_head(rev_rest);
    const auto arms = al_reverse(al_tail(rev_rest));
    const auto sc = xa_be_a64_switch_jtbl_scan(arms, nullptr, nullptr, int64_t{0});
    if (al_is_null(sc)) {
      return nullptr;
    } else {
      const auto n = al_nth(int64_t{0}, sc);
      const auto mn = al_nth(int64_t{1}, sc);
      const auto mx = al_nth(int64_t{2}, sc);
      const auto span = ((mx - mn) + int64_t{1});
      if ((n >= int64_t{4}) &&
        (span > int64_t{0}) &&
        (span <= int64_t{256}) &&
        (span <= (al_fx_mul(int64_t{2}, n) + int64_t{8}))) {
        return al_list(op_scrut, scrut_val_p, mn, span, arms, def_bref);
      } else {
        return nullptr;
      }
    }
  }
}

/// Find the maximum raw spill slot index across allocated vregs and mark which indices are 16B SIMD slots.
[[nodiscard]] AlVal xa_be_a64_scan_raw_slots(auto vregs, auto i, auto n, auto loc_map, auto simd_m, auto max_idx) {
  if (i >= n) {
    return al_cons(simd_m, max_idx);
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = xa_air_ra_vreg_id(vr);
    const auto rep = xa_air_ra_vreg_rep(vr);
    const auto loc = xa_be_a64_ra_loc(loc_map, vid);
    if ((!al_is_null(loc)) && al_truthy(xa_air_ra_raw_slot_p(loc))) {
      const auto sidx = al_nth(int64_t{1}, loc);
      const auto nmax = al_if((sidx > max_idx), [&]() { return sidx; }, [&]() { return max_idx; });
      const auto nsm = al_if(al_equal(rep, "simd"), [&]() { return al_put(simd_m, sidx, true); }, [&]() { return simd_m; });
      return xa_be_a64_scan_raw_slots(vregs, al_fx_add(i, int64_t{1}), n, loc_map, nsm, nmax);
    } else {
      return xa_be_a64_scan_raw_slots(vregs, al_fx_add(i, int64_t{1}), n, loc_map, simd_m, max_idx);
    }
  }
}

/// Detect whether any MIR vreg has `"simd"` representation so FPR moves preserve all 128 bits.
[[nodiscard]] AlVal xa_be_a64_vregs_has_simd_p(auto vregs, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(xa_air_ra_vreg_rep(al_vec_ref(vregs, i)), "simd")) {
    return true;
  } else {
    return xa_be_a64_vregs_has_simd_p(vregs, al_fx_add(i, int64_t{1}), n);
  }
}

/// Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
[[nodiscard]] std::pair<XaBeA64I64List, XaBeA64I64List> xa_be_a64_split_raw_slots(int64_t i, int64_t max_idx, auto simd_m, XaBeA64I64List s16_acc, XaBeA64I64List s8_acc) {
  if (i > max_idx) {
    return std::pair<XaBeA64I64List, XaBeA64I64List>{al_reverse(s16_acc), al_reverse(s8_acc)};
  } else if (al_has(simd_m, i)) {
    return xa_be_a64_split_raw_slots(
      al_fx_add(i, int64_t{1}),
      max_idx,
      simd_m,
      al_cons(i, s16_acc),
      s8_acc
    );
  } else {
    return xa_be_a64_split_raw_slots(
      al_fx_add(i, int64_t{1}),
      max_idx,
      simd_m,
      s16_acc,
      al_cons(i, s8_acc)
    );
  }
}

/// Assign 16-byte-aligned negative `x29` offsets to SIMD spill slots.
[[nodiscard]] XaBeA64SlotMap xa_be_a64_map_16b_slots(XaBeA64I64List slots, int64_t base_pos, XaBeA64SlotMap m) {
  if (al_is_null(slots)) {
    return m;
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{16});
    return xa_be_a64_map_16b_slots(
      al_tail(slots),
      npos,
      al_put(m, al_head(slots), al_fx_sub(int64_t{0}, npos))
    );
  }
}

/// Assign 8-byte negative `x29` offsets to scalar raw spill slots.
[[nodiscard]] XaBeA64SlotMap xa_be_a64_map_8b_slots(XaBeA64I64List slots, int64_t base_pos, XaBeA64SlotMap m) {
  if (al_is_null(slots)) {
    return m;
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{8});
    return xa_be_a64_map_8b_slots(
      al_tail(slots),
      npos,
      al_put(m, al_head(slots), al_fx_sub(int64_t{0}, npos))
    );
  }
}

/// Extract callee-saved GC-root register names from RA's `saved-roots` descriptor list.
[[nodiscard]] XaBeA64StrList xa_be_a64_extract_root_regs(auto saved_roots, XaBeA64StrList acc) {
  if (al_is_null(saved_roots)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(saved_roots);
    const auto r = al_if(al_is_pair(it), [&]() { return al_tail(it); }, [&]() { return it; });
    return xa_be_a64_extract_root_regs(al_tail(saved_roots), al_cons(r, acc));
  }
}

/// Assign 8-byte negative `x29` save offsets to a list of callee-saved register names.
[[nodiscard]] XaBeA64RegOffList xa_be_a64_map_saved_regs(XaBeA64StrList regs, int64_t base_pos, XaBeA64RegOffList acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{8});
    return xa_be_a64_map_saved_regs(
      al_tail(regs),
      npos,
      al_cons(al_cons(al_head(regs), al_fx_sub(int64_t{0}, npos)), acc)
    );
  }
}

/// Count GPR versus FP/SIMD function parameters.
[[nodiscard]] XaBeA64I64Pair xa_be_a64_count_params_kinds(auto params, int64_t gcnt, int64_t fcnt) {
  if (al_is_null(params)) {
    return al_cons(gcnt, fcnt);
  } else {
    const auto pty = xa_air_v_param_type(al_head(params));
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(pty), [&]() { return "val"; }, [&]() { return pty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_a64_count_params_kinds(al_tail(params), gcnt, al_fx_add(fcnt, int64_t{1}));
    } else {
      return xa_be_a64_count_params_kinds(al_tail(params), al_fx_add(gcnt, int64_t{1}), fcnt);
    }
  }
}

/// Count GPR versus FP/SIMD arguments to detect register-ABI overflow (>8 GPR or >8 FPR).
[[nodiscard]] XaBeA64I64Pair xa_be_a64_count_args_kinds(auto args, int64_t gcnt, int64_t fcnt, auto valtbl) {
  if (al_is_null(args)) {
    return al_cons(gcnt, fcnt);
  } else {
    const auto oty = xa_air_v_op_type(al_head(args), valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_a64_count_args_kinds(al_tail(args), gcnt, al_fx_add(fcnt, int64_t{1}), valtbl);
    } else {
      return xa_be_a64_count_args_kinds(al_tail(args), al_fx_add(gcnt, int64_t{1}), fcnt, valtbl);
    }
  }
}

/// Scan all blocks and terminators to determine if the function makes any call (disqualifying frameless leaves).
[[nodiscard]] AlVal xa_be_a64_fn_has_any_call_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto term = xa_air_blk_term(blk);
    const auto tm_op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if (al_truthy(xa_be_a64_insts_have_call_p(insts, int64_t{0}, ni)) ||
      al_equal(tm_op, "tailcall.clo") ||
      al_equal(tm_op, "tailcall.rt") ||
      al_equal(tm_op, "h.catch-ret") ||
      (al_equal(tm_op, "trap") &&
        al_is_pair(xa_air_term_args(term)) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(term)))), "user"))) {
      return true;
    } else {
      return xa_be_a64_fn_has_any_call_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Check whether a block contains any `call.ext.raw` instruction.
[[nodiscard]] AlVal xa_be_a64_blk_has_raw_ext_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "call.ext.raw")) {
    return true;
  } else {
    return xa_be_a64_blk_has_raw_ext_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Check whether any block in `blks` contains `call.ext.raw`.
[[nodiscard]] AlVal xa_be_a64_blks_have_raw_ext_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    if (al_truthy(xa_be_a64_blk_has_raw_ext_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_a64_blks_have_raw_ext_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Return true when `air-fn` runs without an Alien TC (`no-tc` attr or `noguard` + `call.ext.raw`),
/// so `ret` must never touch `[x28 + 224]`.
[[nodiscard]] AlVal xa_be_a64_fn_no_tc_p(auto air_fn) {
  const auto fattrs = xa_air_fn_attrs(air_fn);
  return al_or(
    xa_air_v_has_attr_p(fattrs, "no-tc"),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(fattrs, "noguard"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto blks = xa_air_fn_blocks(air_fn);
            return xa_be_a64_blks_have_raw_ext_p(blks, int64_t{0}, xa_air_v_nblks(blks));
          }();
        }
      );
    }
  );
}

/// Check whether a block contains any call, allocation, write barrier, arena, catch, or memset op.
[[nodiscard]] AlVal xa_be_a64_insts_have_call_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.ext") ||
      al_equal(op, "call.ext.raw") ||
      al_equal(op, "h.mv.call") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.fill") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "l.memset") ||
      (al_equal(op, "h.clo.new") && (xa_list_len(args) > int64_t{1}))) {
      return true;
    } else {
      return xa_be_a64_insts_have_call_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Compute peak GC-rooted staging slots required by one instruction across a safepoint.
[[nodiscard]] AlVal xa_be_a64_inst_stage_need(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
  } else if (al_equal(op, "call.rt")) {
    const auto rt_name = xa_air_v_callee_name(args);
    if (al_is_str(rt_name) && xa_be_a64_rt_variadic_p(rt_name)) {
      return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "h.arena.exit")) {
    if (xa_list_len(dsts) > int64_t{1}) {
      return xa_list_len(args);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "h.clo.new") && (xa_list_len(args) > int64_t{1})) {
    return xa_list_len(args);
  } else if (al_equal(op, "l.alloc.fill")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Compute GC-rooted staging slots required by `tailcall.clo`, variadic `tailcall.rt`, or user `trap`.
[[nodiscard]] AlVal xa_be_a64_term_stage_need(auto term) {
  if (al_is_null(term)) {
    return int64_t{0};
  } else {
    const auto op = al_str(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    if (al_equal(op, "tailcall.clo")) {
      return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
    } else if (al_equal(op, "tailcall.rt")) {
      const auto rt_name = xa_air_v_callee_name(args);
      if (al_is_str(rt_name) && xa_be_a64_rt_variadic_p(rt_name)) {
        return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "trap")) {
      if (al_is_pair(args) && al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")) {
        return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  }
}

/// Compute the maximum staging slot requirement across a block's instructions.
[[nodiscard]] AlVal xa_be_a64_blk_max_stage(auto insts, auto i, auto n, auto mx) {
  if (i >= n) {
    return mx;
  } else {
    const auto need = xa_be_a64_inst_stage_need(xa_air_v_inst_at(insts, i));
    return xa_be_a64_blk_max_stage(insts, al_fx_add(i, int64_t{1}), n, xa_be_a64_max2(mx, need));
  }
}

/// Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
[[nodiscard]] AlVal xa_be_a64_fn_max_stage(auto blks, auto i, auto n, auto mx) {
  if (i >= n) {
    return mx;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_be_a64_blk_max_stage(insts, int64_t{0}, xa_air_v_ninsts(insts), mx);
    const auto m2 = xa_be_a64_term_stage_need(xa_air_blk_term(blk));
    return xa_be_a64_fn_max_stage(blks, al_fx_add(i, int64_t{1}), n, xa_be_a64_max2(m1, m2));
  }
}

/// Check whether a resolved parallel-copy move list references frame-relative scratch slots.
[[nodiscard]] AlVal xa_be_a64_movs_need_tmp_p(auto movs) {
  if (al_is_null(movs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_nth(int64_t{1}, al_head(movs));
    const auto s = al_nth(int64_t{2}, al_head(movs));
    return ((al_is_pair(d) &&
        (al_eq(al_head(d), al_sym("scratch-slot")) ||
          al_eq(al_head(d), al_sym("fp-tmp")) ||
          al_eq(al_head(d), al_sym("fp-tmp2")) ||
          al_eq(al_head(d), al_sym("simd-tmp")) ||
          al_eq(al_head(d), al_sym("simd-tmp2")))) ||
      (al_is_pair(s) &&
        (al_eq(al_head(s), al_sym("scratch-slot")) ||
          al_eq(al_head(s), al_sym("fp-tmp")) ||
          al_eq(al_head(s), al_sym("fp-tmp2")) ||
          al_eq(al_head(s), al_sym("simd-tmp")) ||
          al_eq(al_head(s), al_sym("simd-tmp2")))));
  }())) {
    return true;
  } else {
    return xa_be_a64_movs_need_tmp_p(al_tail(movs));
  }
}

/// Check whether any RA parallel copy in the function requires frame scratch slots.
[[nodiscard]] AlVal xa_be_a64_parcopies_need_tmp_p(auto pcs) {
  if (al_is_null(pcs)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_movs_need_tmp_p(al_nth(int64_t{2}, al_head(pcs))))) {
    return true;
  } else {
    return xa_be_a64_parcopies_need_tmp_p(al_tail(pcs));
  }
}

/// Detect terminators (>8 GPR / >=2 FP tailcalls, jump-table switches, MV ret) that may need `x29` scratch slots.
[[nodiscard]] AlVal xa_be_a64_term_may_use_tmp_p(auto tm, auto valtbl, auto nojt) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    return al_or(
      al_and(
        (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto kc = xa_be_a64_count_args_kinds(al_tail(args), int64_t{0}, int64_t{0}, valtbl);
                return ((al_head(kc) > int64_t{8}) || (al_tail(kc) >= int64_t{2}));
              }();
            }
          );
        }
      ),
      [&]() -> AlVal {
        return ((al_equal(op, "switch") &&
            al_is_pair(args) &&
            ((!(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")))) ||
              (!(al_is_null(xa_be_leaf_nojt_jinfo(nojt, xa_be_a64_switch_jtbl_info(args, valtbl))))))) ||
          (al_equal(op, "ret") && (xa_list_len(args) > int64_t{1})));
      }
    );
  }
}

/// Check whether any block terminator in a function may require frame scratch slots (nojt: a `leaf-nojt` fn).
[[nodiscard]] AlVal xa_be_a64_fn_uses_tmp_p(auto blks, auto i, auto n, auto valtbl, auto nojt) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    if (al_truthy(xa_be_a64_term_may_use_tmp_p(xa_air_blk_term(blk), valtbl, nojt))) {
      return true;
    } else {
      return xa_be_a64_fn_uses_tmp_p(blks, al_fx_add(i, int64_t{1}), n, valtbl, nojt);
    }
  }
}

/// Build a lookup set of vreg ids with valid live-interval starts (filtering unused params/defs).
[[nodiscard]] AlVal xa_be_a64_live_vids_map(auto ivs, auto m) {
  if (al_is_null(ivs)) {
    return m;
  } else {
    const auto iv = al_head(ivs);
    const auto s = xa_air_ra_iv_start(iv);
    return xa_be_a64_live_vids_map(
      al_tail(ivs),
      al_if((s >= int64_t{0}), [&]() { return al_put(m, xa_air_ra_iv_vid(iv), true); }, [&]() { return m; })
    );
  }
}

/// Single-pass scan for `(list max-stage has-call has-sw has-fp)` over all A64 blocks/instructions.
[[nodiscard]] AlVal xa_be_a64_scan_blk_frame(auto insts, auto i, auto n, auto mx, auto hc, auto hfp) {
  if (i >= n) {
    return al_list(mx, hc, hfp);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    if (c0 == int64_t{108}) {
      const auto c2 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
      if ((c2 == int64_t{97}) && al_equal(op, "l.alloc")) {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, true, hfp);
      } else if ((c2 == int64_t{97}) && al_equal(op, "l.alloc.fill")) {
        return xa_be_a64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx, int64_t{1}),
          true,
          hfp
        );
      } else if (((c2 == int64_t{115}) && al_equal(op, "l.store.wb")) ||
        ((c2 == int64_t{109}) && al_equal(op, "l.memset"))) {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, true, hfp);
      } else if ((c2 == int64_t{102}) && al_equal(op, "l.fp.get")) {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, true);
      } else {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, hfp);
      }
    } else if (c0 == int64_t{99}) {
      if (al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "call.ext") ||
        al_equal(op, "call.ext.raw")) {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, true, hfp);
      } else if (al_equal(op, "call.clo")) {
        const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(xa_air_inst_args(ins)), int64_t{1}));
        return xa_be_a64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx, need),
          true,
          hfp
        );
      } else if (al_equal(op, "call.rt")) {
        const auto args = xa_air_inst_args(ins);
        const auto rt_name = xa_air_v_callee_name(args);
        const auto need = al_if((al_is_str(rt_name) && xa_be_a64_rt_variadic_p(rt_name)), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1})); }, [&]() { return int64_t{0}; });
        return xa_be_a64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx, need),
          true,
          hfp
        );
      } else {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, hfp);
      }
    } else if (c0 == int64_t{104}) {
      if (al_equal(op, "h.mv.call")) {
        const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(xa_air_inst_args(ins)), int64_t{1}));
        return xa_be_a64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx, need),
          true,
          hfp
        );
      } else if (al_equal(op, "h.arena.exit")) {
        const auto need = al_if((xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1}), [&]() { return xa_list_len(xa_air_inst_args(ins)); }, [&]() { return int64_t{0}; });
        return xa_be_a64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx, need),
          true,
          hfp
        );
      } else if (al_equal(op, "h.clo.new")) {
        const auto na = xa_list_len(xa_air_inst_args(ins));
        if (na > int64_t{1}) {
          return xa_be_a64_scan_blk_frame(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            xa_be_a64_max2(mx, na),
            true,
            hfp
          );
        } else {
          return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, hfp);
        }
      } else if (al_equal(op, "h.arena.enter") || al_equal(op, "h.catch.enter")) {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, true, hfp);
      } else {
        return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, hfp);
      }
    } else {
      return xa_be_a64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, hc, hfp);
    }
  }
}

/// Scan all blocks for peak staging slots, call presence, switch presence, and `l.fp.get` usage in one pass.
[[nodiscard]] AlVal xa_be_a64_scan_fn_frame(auto blks, auto i, auto n, auto mx, auto hc, auto hsw, auto hfp) {
  if (i >= n) {
    return al_list(mx, hc, hsw, hfp);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_be_a64_scan_blk_frame(insts, int64_t{0}, xa_air_v_ninsts(insts), mx, hc, hfp);
    const auto mx1 = al_nth(int64_t{0}, r1);
    const auto hc1 = al_nth(int64_t{1}, r1);
    const auto hfp1 = al_nth(int64_t{2}, r1);
    const auto term = xa_air_blk_term(blk);
    if (al_is_null(term)) {
      return xa_be_a64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, hc1, hsw, hfp1);
    } else {
      const auto tm_op = xa_be_a64_op_str(xa_air_term_op(term));
      if (al_equal(tm_op, "tailcall.clo") || al_equal(tm_op, "tailcall.rt")) {
        const auto tneed = xa_be_a64_term_stage_need(term);
        return xa_be_a64_scan_fn_frame(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx1, tneed),
          true,
          hsw,
          hfp1
        );
      } else if (al_equal(tm_op, "trap")) {
        const auto targs = xa_air_term_args(term);
        const auto user_p = (al_is_pair(targs) && al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(al_head(targs))), "user"));
        const auto tneed = al_if(al_truthy(user_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(targs), int64_t{1})); }, [&]() { return int64_t{0}; });
        return xa_be_a64_scan_fn_frame(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_a64_max2(mx1, tneed),
          al_or(hc1, [&]() -> AlVal { return user_p; }),
          hsw,
          hfp1
        );
      } else if (al_equal(tm_op, "h.catch-ret")) {
        return xa_be_a64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, true, hsw, hfp1);
      } else if (al_equal(tm_op, "switch")) {
        return xa_be_a64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, hc1, true, hfp1);
      } else {
        return xa_be_a64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, hc1, hsw, hfp1);
      }
    }
  }
}

/// Read a vreg's allocated location from the dense RA result, or a legacy fixture map.
[[nodiscard]] AlVal xa_be_a64_ra_loc(auto locs, auto vid) {
  if (al_is_vec(locs)) {
    if (al_is_null(vid)) {
      return nullptr;
    } else {
      return al_vec_ref(locs, vid);
    }
  } else {
    return al_get(locs, vid);
  }
}

/// Resolve static locations once in vreg order, including nil for unallocated registers.
// local
[[nodiscard]] AlVal xa_be_a64_build_xlocs(auto vregs, auto i, auto n, auto locs, auto fr, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto loc = xa_be_a64_ra_loc(locs, xa_air_ra_vreg_id(vr));
    const auto xloc = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_be_a64_resolve_loc_typed(loc, al_equal(xa_air_ra_vreg_rep(vr), "simd"), fr); });
    return xa_be_a64_build_xlocs(vregs, al_fx_add(i, int64_t{1}), n, locs, fr, al_cons(xloc, acc));
  }
}

/// Compute the complete 16B-aligned AArch64 stack frame layout using a precomputed `(max-stage has-call has-sw has-fp)` scan.
[[nodiscard]] AlVal xa_be_a64_build_frame_with_scan(auto air_fn, auto mfn, auto ra_res, auto vrep_m, auto fscan, auto force_frame_p) {
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto vregs = xa_air_ra_mfn_vregs(mfn);
  const auto nv = al_len(vregs);
  const auto loc_map = al_or(
    xa_air_ra_res_loc_vec(ra_res),
    [&]() -> AlVal {
      return xa_air_ra_res_loc_map(ra_res);
    }
  );
  const auto ra_counted = xa_air_ra_res_counted_p(ra_res);
  const auto ra_ngc = xa_air_ra_res_n_gc_slots(ra_res);
  const auto fscan1 = al_if(al_is_null(fscan), [&]() { return xa_be_a64_scan_fn_frame(blks, int64_t{0}, nb, int64_t{0}, nullptr, nullptr, nullptr); }, [&]() { return fscan; });
  const auto max_stage = al_nth(int64_t{0}, fscan1);
  const auto has_call = al_nth(int64_t{1}, fscan1);
  const auto has_simd = xa_be_a64_vregs_has_simd_p(vregs, int64_t{0}, nv);
  const auto live_m = xa_be_a64_live_vids_map(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(ra_res)), AlMap{});
  const auto saved_roots = xa_be_a64_extract_root_regs(xa_air_ra_res_saved_roots(ra_res), nullptr);
  const auto saved_rawsave = xa_air_ra_res_saved_rawsave(ra_res);
  const auto saved_fpsave = xa_air_ra_res_saved_fpsave(ra_res);
  const auto k_roots = xa_list_len(saved_roots);
  const auto eff_counted = al_or(ra_counted, [&]() -> AlVal { return (max_stage > int64_t{0}); });
  const auto eff_ngc_ra = [&]() -> AlVal {
    if (al_truthy(eff_counted)) {
      if (al_truthy(ra_counted)) {
        return ra_ngc;
      } else {
        return k_roots;
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto n_tot0 = al_if(al_truthy(eff_counted), [&]() { return al_fx_add(eff_ngc_ra, max_stage); }, [&]() { return int64_t{0}; });
  const auto n_tot = [&]() -> AlVal {
    if (al_truthy(eff_counted) &&
      (al_mod(al_fx_add(int64_t{1}, n_tot0), int64_t{2}) == int64_t{1})) {
      return al_fx_add(n_tot0, int64_t{1});
    } else {
      return n_tot0;
    }
  }();
  const auto stage_start = eff_ngc_ra;
  const auto rscan = xa_be_a64_scan_raw_slots(vregs, int64_t{0}, nv, loc_map, AlMap{}, int64_t{-1});
  const auto simd_m = al_head(rscan);
  const auto max_raw_idx = xa_be_a64_plan_max_raw(xa_air_ra_res_save_plan(ra_res), al_tail(rscan));
  const auto has_raw = (max_raw_idx >= int64_t{0});
  const auto prof_h = xa_air_v_get_attr(xa_air_fn_attrs(air_fn), "prof-fid");
  const auto prof_fid = al_if(((!al_is_null(prof_h)) && al_is_int(al_tail(prof_h))), [&]() { return al_tail(prof_h); }, [&]() { return nullptr; });
  const auto alloca_scan = xa_air_ra_scan_allocas(air_fn);
  const auto total_alloca_bytes = al_head(alloca_scan);
  const auto alloca_offs_map = al_tail(alloca_scan);
  const auto has_alloca = (total_alloca_bytes > int64_t{0});
  const auto isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "isr");
  const auto t2_out = xa_be_a64_tier2_out_bytes(air_fn);
  const auto can_frameless_base = ((!al_truthy(force_frame_p)) &&
    (t2_out == int64_t{0}) &&
    (!al_truthy(xa_be_a64_tier2_in_p(air_fn))) &&
    (!al_truthy(eff_counted)) &&
    (!al_truthy(isr_p)) &&
    (!al_truthy(has_call)) &&
    (!al_truthy(has_simd)) &&
    al_is_null(saved_roots) &&
    al_is_null(saved_rawsave) &&
    al_is_null(saved_fpsave) &&
    (!al_truthy(has_raw)) &&
    al_is_null(prof_fid) &&
    (!al_truthy(has_alloca)));
  const auto frameless_p = al_and(
    can_frameless_base,
    [&]() -> AlVal {
      return ((!al_truthy(xa_be_a64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(ra_res)))) &&
        (!(al_truthy(xa_be_a64_fn_uses_tmp_p(
          blks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(air_fn),
          xa_be_leaf_nojt_p(air_fn)
        )))));
    }
  );
  const auto rsplit = al_if(al_truthy(has_raw), [&]() { return xa_be_a64_split_raw_slots(int64_t{0}, max_raw_idx, simd_m, nullptr, nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto s16 = al_head(rsplit);
  const auto s8 = al_tail(rsplit);
  const auto n16 = xa_list_len(s16);
  const auto n8 = xa_list_len(s8);
  const auto top_used = al_fx_mul(int64_t{8}, al_fx_add(int64_t{1}, n_tot));
  const auto pos_after_16 = [&]() -> AlVal {
    if (n16 > int64_t{0}) {
      const auto first16 = xa_be_a64_align_up(top_used, int64_t{16});
      return al_fx_add(first16, al_fx_mul(int64_t{16}, n16));
    } else {
      return top_used;
    }
  }();
  const auto rmap0 = al_if((n16 > int64_t{0}), [&]() { return xa_be_a64_map_16b_slots(s16, xa_be_a64_align_up(top_used, int64_t{16}), AlMap{}); }, [&]() { return AlMap{}; });
  const auto saved_raw_regs = [&]() -> AlVal {
    if (al_truthy(eff_counted)) {
      return nullptr;
    } else if (al_truthy(isr_p)) {
      return xa_append_fast(
        saved_roots,
        sexp(
          "x16",
          "x17",
          "x1",
          "x2",
          "x3",
          "x4",
          "x5",
          "x6",
          "x7",
          "x8",
          "x9",
          "x10",
          "x11",
          "x12",
          "x13",
          "x14",
          "x15"
        )
      );
    } else {
      return saved_roots;
    }
  }();
  const auto saved_raw_offs = xa_be_a64_map_saved_regs(saved_raw_regs, pos_after_16, nullptr);
  const auto pos_after_rr = al_fx_add(pos_after_16, al_fx_mul(int64_t{8}, xa_list_len(saved_raw_regs)));
  const auto saved_rawsave_offs = xa_be_a64_map_saved_regs(saved_rawsave, pos_after_rr, nullptr);
  const auto pos_after_rs = al_fx_add(pos_after_rr, al_fx_mul(int64_t{8}, xa_list_len(saved_rawsave)));
  const auto saved_fpsave_offs = xa_be_a64_map_saved_regs(saved_fpsave, pos_after_rs, nullptr);
  const auto pos_after_fs = al_fx_add(pos_after_rs, al_fx_mul(int64_t{8}, xa_list_len(saved_fpsave)));
  const auto rmap1 = xa_be_a64_map_8b_slots(s8, pos_after_fs, rmap0);
  const auto pos_after_8 = al_fx_add(pos_after_fs, al_fx_mul(int64_t{8}, n8));
  const auto prof_off = al_if(al_is_null(prof_fid), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(int64_t{0}, al_fx_add(pos_after_8, int64_t{8})); });
  const auto pos_after_prof = al_if(al_is_null(prof_fid), [&]() { return pos_after_8; }, [&]() { return al_fx_add(pos_after_8, int64_t{8}); });
  const auto tmp_base = xa_be_a64_align_up(pos_after_prof, int64_t{16});
  const auto tmp0_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{16}));
  const auto tmp1_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{32}));
  const auto tmp2_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{48}));
  const auto tmp3_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{64}));
  const auto alloca_start_pos = xa_be_a64_align_up(al_fx_add(tmp_base, int64_t{64}), int64_t{16});
  const auto alloca_end_pos = xa_be_a64_align_up(al_fx_add(alloca_start_pos, total_alloca_bytes), int64_t{16});
  const auto alloca_base_fp_off = al_if(al_truthy(has_alloca), [&]() { return al_fx_sub(int64_t{0}, alloca_end_pos); }, [&]() { return int64_t{0}; });
  const auto total_below = [&]() -> AlVal {
    if (al_truthy(frameless_p)) {
      return int64_t{0};
    } else if (al_truthy(has_alloca)) {
      return al_fx_add(alloca_end_pos, t2_out);
    } else {
      return al_fx_add(xa_be_a64_align_up(al_fx_add(tmp_base, int64_t{64}), int64_t{16}), t2_out);
    }
  }();
  const auto fr = std::vector<AlVal>{
    al_sym("a64-frame"),
    eff_counted,
    frameless_p,
    eff_ngc_ra,
    max_stage,
    n_tot,
    stage_start,
    saved_roots,
    saved_raw_offs,
    saved_rawsave_offs,
    saved_fpsave_offs,
    rmap1,
    tmp0_off,
    tmp1_off,
    tmp2_off,
    tmp3_off,
    total_below,
    vrep_m,
    has_simd,
    live_m,
    prof_fid,
    prof_off,
    alloca_base_fp_off,
    alloca_offs_map,
    pos_after_prof,
    nullptr,
    t2_out,
    xa_be_a64_csp_call_sites(air_fn, ra_res),
  };
  return al_put(fr, int64_t{25}, xa_be_a64_build_xlocs(vregs, int64_t{0}, nv, loc_map, fr, nullptr));
}

/// Compute the complete 16B-aligned AArch64 stack frame layout: counted GC area, callee-saved
/// roots/raw/FP regs, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area.
[[nodiscard]] AlVal xa_be_a64_build_frame_opts(auto air_fn, auto mfn, auto ra_res, auto vrep_m, auto force_frame_p) {
  return xa_be_a64_build_frame_with_scan(air_fn, mfn, ra_res, vrep_m, nullptr, force_frame_p);
}

/// Build an AArch64 frame descriptor allowing optimistic frameless leaf emission.
[[nodiscard]] AlVal xa_be_a64_build_frame(auto air_fn, auto mfn, auto ra_res, auto vrep_m) {
  return xa_be_a64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, nullptr);
}

/// Convert an RA location (reg name, gc-slot, raw/simd-slot, scratch/tmp) into a concrete AArch64 operand.
[[nodiscard]] AlVal xa_be_a64_resolve_loc_typed(auto loc, auto simd_p, auto fr) {
  if (al_is_str(loc)) {
    const auto gid = xa_be_a64_gpr_id(loc);
    if (gid >= int64_t{0}) {
      return al_cons(al_sym("gpr"), gid);
    } else {
      const auto fid = xa_be_a64_fpr_id(loc);
      if (fid >= int64_t{0}) {
        return al_cons(al_sym("fpr"), fid);
      } else {
        throw std::runtime_error(al_str(al_cat("Unknown A64 register: ", loc)));
      }
    }
  } else if (al_is_pair(loc)) {
    const auto tag = al_head(loc);
    if (al_eq(tag, al_sym("gc-slot"))) {
      return al_cons(al_sym("mem"), al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, al_nth(int64_t{1}, loc))));
    } else if (al_eq(tag, al_sym("raw-slot"))) {
      const auto off = al_get(xa_be_a64_fr_raw_map(fr), al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        throw std::runtime_error(al_str(al_cat("Missing raw-slot offset: ", al_str(al_nth(int64_t{1}, loc)))));
      } else {
        return al_cons((al_truthy(simd_p) ? al_sym("mem-simd") : al_sym("mem")), off);
      }
    } else if (al_eq(tag, al_sym("simd-slot"))) {
      const auto off = al_get(xa_be_a64_fr_raw_map(fr), al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        throw std::runtime_error(al_str(al_cat("Missing simd-slot offset: ", al_str(al_nth(int64_t{1}, loc)))));
      } else {
        return al_cons(al_sym("mem-simd"), off);
      }
    } else if (al_eq(tag, al_sym("scratch-slot"))) {
      return al_cons(al_sym("mem"), xa_be_a64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("fp-tmp"))) {
      return al_cons(al_sym("mem-16tmp"), xa_be_a64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("fp-tmp2"))) {
      return al_cons(al_sym("mem-16tmp"), xa_be_a64_fr_tmp1(fr));
    } else if (al_eq(tag, al_sym("simd-tmp"))) {
      return al_cons(al_sym("mem-simd"), xa_be_a64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("simd-tmp2"))) {
      return al_cons(al_sym("mem-simd"), xa_be_a64_fr_tmp1(fr));
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported A64 loc: ", al_format_sexp(loc))));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid A64 loc: ", al_format_sexp(loc))));
  }
}

/// Resolve an RA location to a non-SIMD concrete AArch64 operand.
[[nodiscard]] AlVal xa_be_a64_resolve_loc(auto loc, auto fr) {
  return xa_be_a64_resolve_loc_typed(loc, nullptr, fr);
}

/// Compute the `x29` byte offset for counted GC slot `s`: `-16 - 8*s` (below `[x29 - 8]` slot count).
[[nodiscard]] AlVal xa_be_a64_gc_slot_off(auto s) {
  return al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, s));
}

/// Compute the `x29` byte offset for reusable GC staging slot `idx`.
[[nodiscard]] AlVal xa_be_a64_stage_slot_off(auto fr, auto idx) {
  return xa_be_a64_gc_slot_off(al_fx_add(xa_be_a64_fr_stage_start(fr), idx));
}

/// Return the lowest `x29` offset of a reverse-staged argv array so `[argv + 8*j]` increases with `j`.
[[nodiscard]] AlVal xa_be_a64_stage_argv_off(auto fr, auto argc) {
  return xa_be_a64_gc_slot_off(al_fx_add(xa_be_a64_fr_stage_start(fr), al_fx_sub(argc, int64_t{1})));
}

/// State threaded through codegen: (list acc cold-acc cmod)
/// Prepend one AArch64 IR instruction onto the hot code accumulator.
[[nodiscard]] AlVal xa_be_a64_emit(auto ins, auto st) {
  return al_cons(al_cons(ins, al_head(st)), al_tail(st));
}

/// Prepend one AArch64 IR instruction onto the out-of-line cold code accumulator.
[[nodiscard]] AlVal xa_be_a64_emit_cold(auto ins, auto st) {
  const auto t1 = al_tail(st);
  return al_cons(al_head(st), al_cons(al_cons(ins, al_head(t1)), al_tail(t1)));
}

/// Allocate a fresh numeric/local code label from `cmod` while preserving codegen accumulators.
[[nodiscard]] AlVal xa_be_a64_new_lbl(auto pfx, auto st) {
  const auto t1 = al_tail(st);
  const auto lp = xa_cmod_label(pfx, al_head(al_tail(t1)));
  return al_cons(al_head(lp), al_cons(al_head(st), al_cons(al_head(t1), al_cons(al_tail(lp), nullptr))));
}

/// Allocate a unique parallel-safe static data label carrying the module's object prefix.
[[nodiscard]] AlVal xa_be_a64_new_data_lbl(auto pfx, auto st) {
  const auto t1 = al_tail(st);
  const auto lp = xa_cmod_next_id(al_head(al_tail(t1)));
  const auto cm1 = al_tail(lp);
  return al_cons(xa_obj_sym(pfx, al_head(lp), cm1), al_cons(al_head(st), al_cons(al_head(t1), al_cons(cm1, nullptr))));
}

/// Emit a 64-bit immediate load into `reg` directly onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_imm64(auto reg, auto val, auto st) {
  return al_cons(xa_be_a64_emit_imm64_onto(reg, val, al_head(st)), al_tail(st));
}

/// Emit `rd = rn + off` directly onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_add_off(auto rd, auto rn, auto off, auto tmp, auto st) {
  return al_cons(xa_be_a64_emit_add_off_onto(rd, rn, off, tmp, al_head(st)), al_tail(st));
}

/// Emit a typed load from `[rn + off]` directly onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_load_off(auto wk, auto rt, auto rn, auto off, auto tmp_hint, auto st) {
  return al_cons(xa_be_a64_emit_load_off_onto(wk, rt, rn, off, tmp_hint, al_head(st)), al_tail(st));
}

/// Emit a typed store to `[rn + off]` directly onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_store_off(auto wk, auto rt, auto rn, auto off, auto tmp_hint, auto st) {
  return al_cons(xa_be_a64_emit_store_off_onto(wk, rt, rn, off, tmp_hint, al_head(st)), al_tail(st));
}

/// Emit a logical bitmask operation (immediate or materialized via `tmp`) onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_bitm(auto bm_op, auto rr_op, auto rd, auto rn, auto val, auto tmp, auto st) {
  return al_cons(xa_be_a64_emit_bitm_op_onto(bm_op, rr_op, rd, rn, val, tmp, al_head(st)), al_tail(st));
}

/// Extract the GPR number (0..30) from a resolved operand, or -1 if memory/FPR.
[[nodiscard]] AlVal xa_be_a64_op_gpr_id(auto xloc) {
  if (al_is_pair(xloc) && al_eq(al_head(xloc), al_sym("gpr"))) {
    return al_tail(xloc);
  } else {
    return int64_t{-1};
  }
}

/// Extract the FPR/SIMD register number (0..31) from a resolved operand, or -1 if memory/GPR.
[[nodiscard]] AlVal xa_be_a64_op_fpr_id(auto xloc) {
  if (al_is_pair(xloc) && al_eq(al_head(xloc), al_sym("fpr"))) {
    return al_tail(xloc);
  } else {
    return int64_t{-1};
  }
}

/// Return the first candidate register id not in the forbidden list (defaulting to x8).
[[nodiscard]] int64_t xa_be_a64_pick_temp_loop(XaBeA64I64List cands, XaBeA64I64List forbid) {
  if (al_is_null(cands)) {
    return int64_t{8};
  } else if (al_truthy(xa_be_a64_in_list_p(al_head(cands), forbid))) {
    return xa_be_a64_pick_temp_loop(al_tail(cands), forbid);
  } else {
    return al_head(cands);
  }
}

/// Scratch temps from caller-saved x8..x15, x0..x7 (never x16/x17/x18/x26..x31)
[[nodiscard]] int64_t xa_be_a64_pick_gpr_temp(XaBeA64I64List forbid) {
  return xa_be_a64_pick_temp_loop(
    sexp(
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7}
    ),
    forbid
  );
}

/// Pick a temporary caller-saved FPR outside the forbidden list (preferring d29..d22, never d30/d31).
[[nodiscard]] int64_t xa_be_a64_pick_fpr_temp(XaBeA64I64List forbid) {
  return xa_be_a64_pick_temp_loop(
    sexp(
      int64_t{29},
      int64_t{28},
      int64_t{27},
      int64_t{26},
      int64_t{25},
      int64_t{24},
      int64_t{23},
      int64_t{22},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5}
    ),
    forbid
  );
}

/// Load a resolved GPR, any `x29`-relative slot (8 bytes, the low lane of a 16-byte `mem-simd`/`mem-16tmp` slot such as
/// a parcopy FP cycle temp), or FPR operand into GPR `reg`; a dead (nil) location is a no-op, anything else fails closed.
[[nodiscard]] AlVal xa_be_a64_load_gpr(auto xloc, auto reg, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("gpr"))) {
    if (val == reg) {
      return st;
    } else {
      return xa_be_a64_emit(al_list(al_sym("mov-rr"), reg, val), st);
    }
  } else if (al_eq(tag, al_sym("mem")) ||
    al_eq(tag, al_sym("mem-simd")) ||
    al_eq(tag, al_sym("mem-16tmp"))) {
    return xa_be_a64_emit_load_off(
      al_sym("x"),
      reg,
      int64_t{29},
      val,
      ((reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
      st
    );
  } else if (al_eq(tag, al_sym("fpr"))) {
    return xa_be_a64_emit(al_list(al_sym("fmov-xd"), reg, val), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("a64: GPR load from unsupported location ", al_format_sexp(xloc))));
  }
}

/// Store GPR `reg` into a resolved GPR, any `x29`-relative slot (8 bytes, including `mem-simd`/`mem-16tmp`), or FPR,
/// preserving `x16` via a temporary stack push if storing `x17` to a deep frame offset; nil is a no-op, else fail closed.
[[nodiscard]] AlVal xa_be_a64_store_gpr(auto xloc, auto reg, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("gpr"))) {
    if (val == reg) {
      return st;
    } else {
      return xa_be_a64_emit(al_list(al_sym("mov-rr"), val, reg), st);
    }
  } else if (al_eq(tag, al_sym("mem")) ||
    al_eq(tag, al_sym("mem-simd")) ||
    al_eq(tag, al_sym("mem-16tmp"))) {
    if ((reg == int64_t{17}) && (!(al_truthy(xa_be_a64_off_direct_p(val, int64_t{8}))))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_add_off(int64_t{16}, int64_t{29}, val, int64_t{16}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_5);
      return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_6);
    } else {
      return xa_be_a64_emit_store_off(
        al_sym("x"),
        reg,
        int64_t{29},
        val,
        ((reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        st
      );
    }
  } else if (al_eq(tag, al_sym("fpr"))) {
    return xa_be_a64_emit(al_list(al_sym("fmov-dx"), val, reg), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("a64: GPR store to unsupported location ", al_format_sexp(xloc))));
  }
}

/// Load a resolved operand into FPR `freg`; FPR->FPR copies keep all 128 bits (`v-mov`) when SIMD is active. A dead
/// (nil) location is a no-op and any unknown location fails closed.
[[nodiscard]] AlVal xa_be_a64_load_fpr(auto xloc, auto freg, auto fr, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("fpr"))) {
    if (val == freg) {
      return st;
    } else if (al_truthy(xa_be_a64_fr_has_simd(fr))) {
      return xa_be_a64_emit(al_list(al_sym("v-mov"), freg, val), st);
    } else {
      return xa_be_a64_emit(al_list(al_sym("fmov-dd"), freg, val), st);
    }
  } else if (al_eq(tag, al_sym("mem"))) {
    return xa_be_a64_emit_load_off(al_sym("d"), freg, int64_t{29}, val, int64_t{17}, st);
  } else if (al_eq(tag, al_sym("mem-simd")) || al_eq(tag, al_sym("mem-16tmp"))) {
    return xa_be_a64_emit_load_off(al_sym("q"), freg, int64_t{29}, val, int64_t{17}, st);
  } else if (al_eq(tag, al_sym("gpr"))) {
    return xa_be_a64_emit(al_list(al_sym("fmov-dx"), freg, val), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("a64: FPR load from unsupported location ", al_format_sexp(xloc))));
  }
}

/// Save an FPR to `[base + off]` using 16B `str-q`/`stur-q` when SIMD is active, else 8B `str-d`/`stur-d`.
[[nodiscard]] AlVal xa_be_a64_fpr_save_st(auto fr, auto base, auto off, auto freg, auto st) {
  return xa_be_a64_emit_store_off(
    (al_truthy(xa_be_a64_fr_has_simd(fr)) ? al_sym("q") : al_sym("d")),
    freg,
    base,
    off,
    int64_t{17},
    st
  );
}

/// Restore an FPR from `[base + off]` using 16B `ldr-q`/`ldur-q` when SIMD is active, else 8B `ldr-d`/`ldur-d`.
[[nodiscard]] AlVal xa_be_a64_fpr_rest_st(auto fr, auto freg, auto base, auto off, auto st) {
  return xa_be_a64_emit_load_off(
    (al_truthy(xa_be_a64_fr_has_simd(fr)) ? al_sym("q") : al_sym("d")),
    freg,
    base,
    off,
    int64_t{17},
    st
  );
}

/// Store FPR `freg` into a resolved destination, preserving full 128-bit lanes when SIMD is active. A dead (nil)
/// location is a no-op and any unknown location fails closed.
[[nodiscard]] AlVal xa_be_a64_store_fpr(auto xloc, auto freg, auto fr, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("fpr"))) {
    if (val == freg) {
      return st;
    } else if (al_truthy(xa_be_a64_fr_has_simd(fr))) {
      return xa_be_a64_emit(al_list(al_sym("v-mov"), val, freg), st);
    } else {
      return xa_be_a64_emit(al_list(al_sym("fmov-dd"), val, freg), st);
    }
  } else if (al_eq(tag, al_sym("mem"))) {
    return xa_be_a64_emit_store_off(al_sym("d"), freg, int64_t{29}, val, int64_t{17}, st);
  } else if (al_eq(tag, al_sym("mem-simd")) || al_eq(tag, al_sym("mem-16tmp"))) {
    return xa_be_a64_emit_store_off(al_sym("q"), freg, int64_t{29}, val, int64_t{17}, st);
  } else if (al_eq(tag, al_sym("gpr"))) {
    return xa_be_a64_emit(al_list(al_sym("fmov-xd"), val, freg), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("a64: FPR store to unsupported location ", al_format_sexp(xloc))));
  }
}

/// Never clobbers x16 (parcopy cycle temp)!
/// Emit a move between any two resolved AArch64 locations (routing mem-to-mem via x17 or q30)
/// while strictly preserving parcopy cycle temporary `x16`.
[[nodiscard]] AlVal xa_be_a64_mov_xloc(auto dst_xloc, auto src_xloc, auto fr, auto st) {
  if (al_equal(dst_xloc, src_xloc)) {
    return st;
  } else {
    const auto dt = al_head(dst_xloc);
    const auto dv = al_tail(dst_xloc);
    const auto s_t = al_head(src_xloc);
    const auto sv = al_tail(src_xloc);
    if (al_eq(dt, al_sym("gpr"))) {
      return xa_be_a64_load_gpr(src_xloc, dv, st);
    } else if (al_eq(s_t, al_sym("gpr"))) {
      return xa_be_a64_store_gpr(dst_xloc, sv, st);
    } else if (al_eq(dt, al_sym("fpr"))) {
      return xa_be_a64_load_fpr(src_xloc, dv, fr, st);
    } else if (al_eq(s_t, al_sym("fpr"))) {
      return xa_be_a64_store_fpr(dst_xloc, sv, fr, st);
    } else if ((al_eq(dt, al_sym("mem-simd")) || al_eq(dt, al_sym("mem-16tmp"))) &&
      (al_eq(s_t, al_sym("mem-simd")) || al_eq(s_t, al_sym("mem-16tmp")))) {
      if (al_truthy(xa_be_a64_off_direct_p(sv, int64_t{16})) &&
        al_truthy(xa_be_a64_off_direct_p(dv, int64_t{16}))) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("q"), int64_t{30}, int64_t{29}, sv, int64_t{17}, _x_th_1);
        return xa_be_a64_emit_store_off(
          al_sym("q"),
          int64_t{30},
          int64_t{29},
          dv,
          int64_t{17},
          _x_th_2
        );
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_load_off(al_sym("q"), int64_t{30}, int64_t{29}, sv, int64_t{17}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_store_off(
          al_sym("q"),
          int64_t{30},
          int64_t{29},
          dv,
          int64_t{17},
          _x_th_4
        );
        [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_5);
        return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_6);
      }
    } else {
      const auto st1 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{17}, int64_t{29}, sv, int64_t{17}, st);
      if (al_truthy(xa_be_a64_off_direct_p(dv, int64_t{8}))) {
        return xa_be_a64_emit_store_off(al_sym("x"), int64_t{17}, int64_t{29}, dv, int64_t{17}, st1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_add_off(int64_t{16}, int64_t{29}, dv, int64_t{16}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}), _x_th_5);
        return xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_6);
      }
    }
  }
}

/// Fast O(1) resolver for 0- and 1-move parallel copies, delegating 2+ moves to `xa-air-ra-resolve-parcopy`.
[[nodiscard]] AlVal xa_be_a64_resolve_parcopy_fast(auto pairs) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else if (al_is_null(al_tail(pairs))) {
    const auto p = al_head(pairs);
    if (al_equal(al_head(p), al_tail(p))) {
      return nullptr;
    } else {
      return al_list(al_list(al_sym("mov"), al_head(p), al_tail(p)));
    }
  } else {
    return xa_air_ra_resolve_parcopy(pairs, "x16");
  }
}

/// Lower a cycle-free RA parallel-copy move list into AArch64 instructions.
[[nodiscard]] AlVal xa_be_a64_emit_parcopy_movs(auto movs, auto fr, auto st) {
  if (al_is_null(movs)) {
    return st;
  } else {
    const auto m = al_head(movs);
    const auto dloc = xa_be_a64_resolve_loc(al_nth(int64_t{1}, m), fr);
    const auto sloc = xa_be_a64_resolve_loc(al_nth(int64_t{2}, m), fr);
    return xa_be_a64_emit_parcopy_movs(al_tail(movs), fr, xa_be_a64_mov_xloc(dloc, sloc, fr, st));
  }
}

/// Emit an 8B-aligned immutable f64 heap box (header 4312 + bits) in `.data` and load its tag-5 pointer.
[[nodiscard]] AlVal xa_be_a64_emit_static_f64_box(auto bits, auto reg, auto st) {
  const auto lp = xa_be_a64_new_data_lbl("xba_df64_", st);
  const auto lbl = al_head(lp);
  const auto st1 = al_tail(lp);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
    [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, int64_t{4312}), _x_th_3);
    return xa_cmod_emit_data(al_list(int64_t{46}, bits), _x_th_4);
  }();
  [[maybe_unused]] const auto _x_th_2 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), _x_th_1);
  return xa_be_a64_emit(al_list(al_sym("adr-lbl-add"), reg, lbl, int64_t{5}), _x_th_2);
}

/// Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
/// 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
[[nodiscard]] AlVal xa_be_a64_emit_raw_str_data(auto lbl, auto payload, auto cm) {
  const auto n = al_len(payload);
  [[maybe_unused]] const auto _x_th_1 = cm;
  [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{48}, payload), _x_th_3);
  return xa_cmod_emit_data(
    al_list(int64_t{49}, (xa_be_a64_align_up((n + int64_t{1}), int64_t{8}) - n)),
    _x_th_4
  );
}

/// Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-a64-load-const-reg and laid
/// out by the AArch64 data pipeline from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
[[nodiscard]] AlVal xa_be_a64_raw_str_align_ok_p(auto n) {
  if (n < int64_t{0}) {
    return true;
  } else {
    const auto dm = xa_sb_put(
      "rs",
      al_list("raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", int64_t{0}, n)),
      AlMap{}
    );
    const auto st = xa_be_a64_load_const_reg(
      al_list(al_sym("imm-data"), "rs"),
      int64_t{0},
      nullptr,
      dm,
      al_list(nullptr, nullptr, xa_cmod_new())
    );
    const auto forms = xa_be_a64_x86data_to_a64_loop(
      al_reverse(xa_cmod_xcmdata(al_nth(int64_t{2}, st))),
      nullptr
    );
    const auto lay = xa_be_a64_layout_loop(forms, int64_t{3}, int64_t{0}, nullptr, AlMap{});
    const auto li = al_nth(int64_t{1}, forms);
    if (al_eq(al_head(li), al_sym("lbl")) &&
      (xa_be_a64_lookup_lbl(al_nth(int64_t{1}, li), al_tail(lay), nullptr) == int64_t{8}) &&
      (al_head(lay) == (int64_t{8} + xa_be_a64_align_up((n + int64_t{1}), int64_t{8})))) {
      return xa_be_a64_raw_str_align_ok_p((n - int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Self-test helper: an xa-rt-data-bclo static closure record, converted and laid out like AArch64 .data from an odd
/// offset, must self-align to 8 (its tagged value is address + 4) and span exactly 40 bytes.
[[nodiscard]] AlVal xa_be_a64_bclo_align_ok_p() {
  const auto lay = xa_be_a64_layout_loop(
    xa_be_a64_x86data_to_a64_loop(
      al_reverse(xa_rt_data_bclo("c", "f", int64_t{1}, nullptr)),
      nullptr
    ),
    int64_t{3},
    int64_t{0},
    nullptr,
    AlMap{}
  );
  return ((xa_be_a64_lookup_lbl("c", al_tail(lay), nullptr) == int64_t{8}) &&
    (al_head(lay) == int64_t{48}));
}

/// Pack a list of bytes little-endian into 64-bit data words in the module data section.
[[nodiscard]] AlVal xa_be_a64_emit_byte_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto b0 = (al_head(xs) & int64_t{255});
    const auto r1 = al_tail(xs);
    const auto b1 = al_if(al_is_pair(r1), [&]() { return (al_head(r1) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto b2 = al_if(al_is_pair(r2), [&]() { return (al_head(r2) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r3 = al_if(al_is_pair(r2), [&]() { return al_tail(r2); }, [&]() { return nullptr; });
    const auto b3 = al_if(al_is_pair(r3), [&]() { return (al_head(r3) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r4 = al_if(al_is_pair(r3), [&]() { return al_tail(r3); }, [&]() { return nullptr; });
    const auto b4 = al_if(al_is_pair(r4), [&]() { return (al_head(r4) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r5 = al_if(al_is_pair(r4), [&]() { return al_tail(r4); }, [&]() { return nullptr; });
    const auto b5 = al_if(al_is_pair(r5), [&]() { return (al_head(r5) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r6 = al_if(al_is_pair(r5), [&]() { return al_tail(r5); }, [&]() { return nullptr; });
    const auto b6 = al_if(al_is_pair(r6), [&]() { return (al_head(r6) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r7 = al_if(al_is_pair(r6), [&]() { return al_tail(r6); }, [&]() { return nullptr; });
    const auto b7 = al_if(al_is_pair(r7), [&]() { return (al_head(r7) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto rest = al_if(al_is_pair(r7), [&]() { return al_tail(r7); }, [&]() { return nullptr; });
    const auto lo32 = (b0 + ((b1 * int64_t{256}) + ((b2 * int64_t{65536}) + (b3 * int64_t{16777216}))));
    const auto hi32 = (b4 + ((b5 * int64_t{256}) + ((b6 * int64_t{65536}) + (b7 * int64_t{16777216}))));
    const auto qw = xa_be_a64_u64_to_i64((lo32 + (hi32 * int64_t{4294967296LL})));
    return xa_be_a64_emit_byte_list_data(rest, xa_cmod_emit_data(al_list(int64_t{46}, qw), cm));
  }
}

/// Emit a sequence of 64-bit integer words into the module data section.
[[nodiscard]] AlVal xa_be_a64_emit_i64_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    return xa_be_a64_emit_i64_list_data(
      al_tail(xs),
      xa_cmod_emit_data(al_list(int64_t{46}, al_head(xs)), cm)
    );
  }
}

/// Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
[[nodiscard]] AlVal xa_be_a64_emit_i32_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto w0 = al_mod((al_head(xs) + int64_t{4294967296LL}), int64_t{4294967296LL});
    const auto w1 = al_if(al_is_pair(al_tail(xs)), [&]() { return al_mod((al_head(al_tail(xs)) + int64_t{4294967296LL}), int64_t{4294967296LL}); }, [&]() { return int64_t{0}; });
    const auto rest = al_if(al_is_pair(al_tail(xs)), [&]() { return al_tail(al_tail(xs)); }, [&]() { return nullptr; });
    const auto qw = xa_be_a64_u64_to_i64((w0 + (w1 * int64_t{4294967296LL})));
    return xa_be_a64_emit_i32_list_data(rest, xa_cmod_emit_data(al_list(int64_t{46}, qw), cm));
  }
}

/// Load constant operand into GPR `reg` (reg != x17 if cmod load/adr needed)
[[nodiscard]] AlVal xa_be_a64_load_const_reg(auto op, auto reg, auto box_int_p, auto data_map, auto st) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-nil"))) {
    return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{7}, int64_t{0}), st);
  } else if (al_eq(tag, al_sym("imm-t"))) {
    return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, "rt_val_t"), st);
  } else if (al_eq(tag, al_sym("imm-i"))) {
    if (al_truthy(box_int_p)) {
      if (al_truthy(xa_be_a64_fixnum_fits(a1))) {
        return xa_be_a64_emit_imm64(reg, (a1 * int64_t{8}), st);
      } else {
        const auto pair = xa_cmod_intern_big(al_str(a1), al_nth(int64_t{2}, st));
        const auto lbl = xa_obj_sym("xbig_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, lbl), st1);
      }
    } else {
      return xa_be_a64_emit_imm64(reg, a1, st);
    }
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    const auto low = al_string_downcase(a1);
    if (al_equal(low, "t")) {
      return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, "rt_val_t"), st);
    } else {
      const auto pair = xa_cmod_intern_sym(low, al_nth(int64_t{2}, st));
      const auto lbl = xa_obj_sym("xsym_", al_head(pair), al_tail(pair));
      const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
      return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, lbl), st1);
    }
  } else if (al_eq(tag, al_sym("imm-str"))) {
    if (al_len(a1) == int64_t{0}) {
      return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, "rt_val_empty_str"), st);
    } else {
      const auto pair = xa_cmod_intern_str(a1, al_nth(int64_t{2}, st));
      const auto lbl = xa_obj_sym("xstr_", al_head(pair), al_tail(pair));
      const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
      return xa_be_a64_emit(al_list(al_sym("adr-lbl-add"), reg, lbl, int64_t{2}), st1);
    }
  } else if (al_eq(tag, al_sym("imm-f"))) {
    const auto spbits = xa_be_a64_float_special_bits(a1);
    if (!al_is_null(spbits)) {
      if (al_truthy(box_int_p)) {
        return xa_be_a64_emit_static_f64_box(spbits, reg, st);
      } else {
        return xa_be_a64_emit_imm64(reg, spbits, st);
      }
    } else if (al_truthy(xa_air_hex_imm_p(a1))) {
      const auto hbits = xa_be_a64_parse_hex_i64(a1);
      if (al_truthy(box_int_p)) {
        return xa_be_a64_emit_static_f64_box(hbits, reg, st);
      } else {
        return xa_be_a64_emit_imm64(reg, hbits, st);
      }
    } else {
      const auto bits = xa_be_a64_f64_to_bits(al_f64(a1));
      if (al_truthy(box_int_p)) {
        return xa_be_a64_emit_static_f64_box(bits, reg, st);
      } else {
        return xa_be_a64_emit_imm64(reg, bits, st);
      }
    }
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto entry = al_if(al_is_null(data_map), [&]() { return nullptr; }, [&]() { return al_get(data_map, a1); });
    if (al_is_null(entry)) {
      return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{7}, int64_t{0}), st);
    } else {
      const auto kind = al_nth(int64_t{0}, entry);
      const auto payload = al_nth(int64_t{1}, entry);
      if (al_equal(kind, "string")) {
        return xa_be_a64_load_const_reg(
          al_list(al_sym("imm-str"), payload),
          reg,
          box_int_p,
          data_map,
          st
        );
      } else if (al_equal(kind, "bytes")) {
        if (al_is_str(payload)) {
          return xa_be_a64_load_const_reg(
            al_list(al_sym("imm-str"), payload),
            reg,
            box_int_p,
            data_map,
            st
          );
        } else {
          const auto lp = xa_be_a64_new_data_lbl("xba_db_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto bs = xa_be_a64_vec_to_list(payload);
          const auto n = xa_list_len(bs);
          const auto aligned = xa_be_a64_align_up((int64_t{17} + n), int64_t{8});
          const auto hdr = (int64_t{16} + (aligned * int64_t{256}));
          const auto cm0 = [&]() -> AlVal {
            [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
            [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, hdr), _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_cmod_emit_data(al_list(int64_t{46}, n), _x_th_4);
            return xa_be_a64_emit_byte_list_data(bs, _x_th_5);
          }();
          const auto cm1 = al_if((al_mod(n, int64_t{8}) == int64_t{0}), [&]() { return xa_cmod_emit_data(al_list(int64_t{46}, int64_t{0}), cm0); }, [&]() { return cm0; });
          return xa_be_a64_emit(
            al_list(al_sym("adr-lbl-add"), reg, lbl, int64_t{2}),
            al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
          );
        }
      } else if (al_equal(kind, "raw")) {
        if (al_is_int(payload)) {
          return xa_be_a64_emit_imm64(reg, payload, st);
        } else if (al_is_str(payload)) {
          const auto lp = xa_be_a64_new_data_lbl("xba_dr_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto cm1 = xa_be_a64_emit_raw_str_data(lbl, payload, al_nth(int64_t{2}, st1));
          return xa_be_a64_emit(
            al_list(al_sym("adr-lbl"), reg, lbl),
            al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
          );
        } else if (al_is_pair(payload) || al_is_vec(payload)) {
          const auto lp = xa_be_a64_new_data_lbl("xba_dr_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto bs = xa_be_a64_vec_to_list(payload);
          const auto cm1 = xa_be_a64_emit_byte_list_data(
            bs,
            xa_cmod_emit_data(
              al_list(int64_t{0}, lbl),
              xa_cmod_emit_data(al_list(int64_t{50}), al_nth(int64_t{2}, st1))
            )
          );
          return xa_be_a64_emit(
            al_list(al_sym("adr-lbl"), reg, lbl),
            al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
          );
        } else {
          return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{0}, int64_t{0}), st);
        }
      } else if (al_equal(kind, "symbol")) {
        return xa_be_a64_load_const_reg(
          al_list(al_sym("imm-sym"), al_str(payload)),
          reg,
          box_int_p,
          data_map,
          st
        );
      } else if (al_equal(kind, "bigint")) {
        const auto dec = al_if(al_is_str(payload), [&]() { return payload; }, [&]() { return al_str(payload); });
        const auto pair = xa_cmod_intern_big(dec, al_nth(int64_t{2}, st));
        const auto lbl = xa_obj_sym("xbig_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, lbl), st1);
      } else if (al_equal(kind, "f64")) {
        const auto s = al_if(al_is_f64(payload), [&]() { return al_str(payload); }, [&]() { return al_str(payload); });
        if (al_truthy(box_int_p) && al_is_f64(payload) && al_is_null(xa_be_a64_float_special_bits(s))) {
          const auto pair = xa_be_a64_data_quote(kind, a1, payload, al_nth(int64_t{2}, st));
          const auto lbl = xa_obj_sym("xq_", al_head(pair), al_tail(pair));
          const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
          return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, lbl), st1);
        } else {
          return xa_be_a64_load_const_reg(al_list(al_sym("imm-f"), s), reg, box_int_p, data_map, st);
        }
      } else if (al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec")) {
        const auto lp = xa_be_a64_new_data_lbl("xba_dtv_", st);
        const auto lbl = al_head(lp);
        const auto st1 = al_tail(lp);
        const auto xs = al_if(al_is_null(payload), [&]() { return nullptr; }, [&]() { return xa_be_a64_vec_to_list(payload); });
        const auto n = xa_list_len(xs);
        const auto knum = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return int64_t{248};
          } else if (al_equal(kind, "i32-vec")) {
            return int64_t{184};
          } else {
            return int64_t{136};
          }
        }();
        const auto eb = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return int64_t{1};
          } else if (al_equal(kind, "i32-vec")) {
            return int64_t{4};
          } else {
            return int64_t{8};
          }
        }();
        const auto aligned = xa_be_a64_align_up((int64_t{16} + (n * eb)), int64_t{8});
        const auto hdr = (knum + (aligned * int64_t{256}));
        const auto cm1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
          [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, hdr), _x_th_3);
          return xa_cmod_emit_data(al_list(int64_t{46}, n), _x_th_4);
        }();
        [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return xa_be_a64_emit_byte_list_data(xs, cm1);
          } else if (al_equal(kind, "i32-vec")) {
            return xa_be_a64_emit_i32_list_data(xs, cm1);
          } else {
            return xa_be_a64_emit_i64_list_data(xs, cm1);
          }
        }();
        [[maybe_unused]] const auto _x_th_2 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("adr-lbl-add"), reg, lbl, int64_t{5}), _x_th_2);
      } else if (al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map")) {
        const auto cm = al_nth(int64_t{2}, st);
        const auto pair = xa_be_a64_data_quote(kind, a1, payload, cm);
        const auto lbl = xa_obj_sym("xq_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_a64_emit(al_list(al_sym("adr-ldr-x"), reg, lbl), st1);
      } else {
        return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{7}, int64_t{0}), st);
      }
    }
  } else {
    return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{7}, int64_t{0}), st);
  }
}

/// Look up an AIR vreg's concrete AArch64 operand by id, preserving missing-vreg diagnostics.
[[nodiscard]] AlVal xa_be_a64_vreg_loc(auto vname, auto loc_map, auto vmap, auto fr) {
  const auto vid = xa_air_ra_vmap_get(vmap, vname);
  if (al_is_null(vid)) {
    throw std::runtime_error(al_str(al_cat("Unknown AIR vreg: ", vname)));
  } else {
    const auto tbl = al_at_c<25>(fr);
    const auto xloc = al_if(al_is_vec(tbl), [&]() { return al_vec_ref(tbl, vid); }, [&]() { return al_get(tbl, vname); });
    if (!al_is_null(xloc)) {
      return xloc;
    } else {
      const auto loc = xa_be_a64_ra_loc(loc_map, vid);
      if (al_is_null(loc)) {
        throw std::runtime_error(al_str(al_cat("Unallocated AIR vreg: ", vname)));
      } else {
        return xa_be_a64_resolve_loc_typed(
          loc,
          al_equal(xa_air_ra_vrep_get(xa_be_a64_fr_vrep_m(fr), vid), "simd"),
          fr
        );
      }
    }
  }
}

/// Load either a vreg or a constant AIR operand into target GPR `reg`.
[[nodiscard]] AlVal xa_be_a64_load_op_gpr(auto op, auto reg, auto loc_map, auto vmap, auto fr, auto box_int_p, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_a64_load_gpr(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), reg, st);
  } else {
    return xa_be_a64_load_const_reg(op, reg, box_int_p, data_map, st);
  }
}

/// Load a vreg or constant AIR operand into FPR `freg`; f64 immediates take the shortest `movi`/`fmov #imm`/pool form and
/// other constants are staged through `tmp-gpr` (see `xa-be-a64-load-const-fpr`).
[[nodiscard]] AlVal xa_be_a64_load_op_fpr_with_tmp(auto op, auto freg, auto tmp_gpr, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return xa_be_a64_load_fpr(
      xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr),
      freg,
      fr,
      st
    );
  } else {
    return xa_be_a64_load_const_fpr(op, freg, tmp_gpr, data_map, st);
  }
}

/// Load a vreg or constant AIR operand into FPR `freg` using default scratch `x16`.
[[nodiscard]] AlVal xa_be_a64_load_op_fpr(auto op, auto freg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_a64_load_op_fpr_with_tmp(op, freg, int64_t{16}, loc_map, vmap, fr, data_map, st);
}

/// Materialize a constant AIR operand into a GPR or memory destination (routing mem stores through `x16`).
[[nodiscard]] AlVal xa_be_a64_store_const_xloc(auto dst_xloc, auto op, auto box_int_p, auto data_map, auto st) {
  if (al_eq(al_head(dst_xloc), al_sym("gpr"))) {
    return xa_be_a64_load_const_reg(op, al_tail(dst_xloc), box_int_p, data_map, st);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_const_reg(op, int64_t{16}, box_int_p, data_map, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, int64_t{16}, _x_th_2);
  }
}

/// Move any AIR operand (vreg or constant) into any resolved AArch64 destination.
[[nodiscard]] AlVal xa_be_a64_move_op_to_xloc(auto dst_xloc, auto op, auto loc_map, auto vmap, auto fr, auto box_int_p, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto sloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
    return xa_be_a64_mov_xloc(dst_xloc, sloc, fr, st);
  } else if (al_eq(al_head(dst_xloc), al_sym("fpr"))) {
    return xa_be_a64_load_op_fpr(op, al_tail(dst_xloc), loc_map, vmap, fr, data_map, st);
  } else {
    return xa_be_a64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st);
  }
}

/// Classify an AIR-L opcode's fixed AArch64 input register constraint family (0 none, 1 memcpy/memset, 2 l.sys).
[[nodiscard]] AlVal xa_be_a64_mir_use_kind(auto opstr) {
  const auto n = al_len(opstr);
  if ((n < int64_t{5}) || (!(al_at_c<0>(opstr) == int64_t{108}))) {
    return int64_t{0};
  } else {
    const auto xar_case_k = al_at_c<2>(opstr);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{109}:
        {
          if (al_equal(opstr, "l.memcpy") || al_equal(opstr, "l.memset")) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }
        case int64_t{115}:
        {
          if (al_equal(opstr, "l.sys")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }
        default: break;
      }
    }
    return int64_t{0};
  }
}

/// Bundle per-instruction AArch64 RA use-constraint parameters (op name, arg/ret regs, FP regs, call flag).
[[nodiscard]] AlVal xa_be_a64_mir_mk_use_cfg(auto opstr, auto target, auto fixed_call_p, auto ret_p, auto lay) {
  const auto ukind = al_if(al_truthy(fixed_call_p), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_mir_use_kind(opstr); });
  const auto arg_regs = [&]() -> AlVal {
    if (al_truthy(fixed_call_p)) {
      if (al_truthy(ret_p)) {
        return xa_air_ra_tgt_rets(target);
      } else {
        return xa_air_ra_tgt_args(target);
      }
    } else {
      return nullptr;
    }
  }();
  const auto n_targs = al_if(al_is_null(arg_regs), [&]() { return int64_t{0}; }, [&]() { return xa_list_len(arg_regs); });
  const auto tfp = al_if(al_truthy(fixed_call_p), [&]() { return xa_air_ra_tgt_fp(target); }, [&]() { return nullptr; });
  return al_list(ukind, arg_regs, tfp, fixed_call_p, n_targs, lay, ret_p);
}

/// Fast O(1) first-byte check whether a normalized RA representation string is `"f64"`, `"f32"`, or `"simd"`.
[[nodiscard]] AlVal xa_be_a64_rep_fp_simd_p(auto rh) {
  return al_and(
    (!al_is_null(rh)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto c0 = al_at_c<0>(rh);
        return (((c0 == int64_t{102}) && (al_equal(rh, "f64") || al_equal(rh, "f32"))) ||
          ((c0 == int64_t{115}) && al_equal(rh, "simd")));
      }();
    }
  );
}

/// Fast-path operand use builder for integer/val-only functions (no FP/SIMD vregs, skips `vrep-m` lookups).
// local
[[nodiscard]] AlVal xa_be_a64_mir_add_uses_nofixed_int(auto raw_args, auto vmap, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_a64_mir_add_uses_nofixed_int(al_tail(raw_args), vmap, acc);
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_a64_mir_add_uses_nofixed_int(al_tail(raw_args), vmap, acc);
      } else {
        return xa_be_a64_mir_add_uses_nofixed_int(
          al_tail(raw_args),
          vmap,
          al_cons(xa_air_ra_mk_use(vid, al_sym("any")), acc)
        );
      }
    }
  }
}

/// Fast path translating AIR operand uses with no fixed-register constraints into `'any`/`'fp` MIR use descriptors.
[[nodiscard]] AlVal xa_be_a64_mir_add_uses_nofixed(auto raw_args, auto vmap, auto vrep_m, auto acc) {
  if (al_is_null(vrep_m)) {
    return xa_be_a64_mir_add_uses_nofixed_int(raw_args, vmap, acc);
  } else if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_a64_mir_add_uses_nofixed(al_tail(raw_args), vmap, vrep_m, acc);
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_a64_mir_add_uses_nofixed(al_tail(raw_args), vmap, vrep_m, acc);
      } else {
        const auto con = (al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid))) ? al_sym("fp") : al_sym("any"));
        return xa_be_a64_mir_add_uses_nofixed(
          al_tail(raw_args),
          vmap,
          vrep_m,
          al_cons(xa_air_ra_mk_use(vid, con), acc)
        );
      }
    }
  }
}

/// Translate AIR operand uses into AArch64 RA constraints (x0..x7 / d0..d7 for calls/rets,
/// x0..x2 for memcpy/memset, x8+x0..x5 for Linux AArch64 syscalls), relaxing duplicate fixed vreg uses.
[[nodiscard]] AlVal xa_be_a64_mir_add_uses_raw(auto raw_args, auto raw_idx, auto vmap, auto vrep_m, auto ucfg, auto gidx, auto fidx, auto fixed_seen, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_a64_mir_add_uses_raw(
        al_tail(raw_args),
        al_fx_add(raw_idx, int64_t{1}),
        vmap,
        vrep_m,
        ucfg,
        gidx,
        fidx,
        fixed_seen,
        acc
      );
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_a64_mir_add_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          ucfg,
          gidx,
          fidx,
          fixed_seen,
          acc
        );
      } else {
        const auto fp_or_simd = al_and(
          (!al_is_null(vrep_m)),
          [&]() -> AlVal {
            return xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid));
          }
        );
        const auto ukind = al_nth(int64_t{0}, ucfg);
        const auto targs = al_nth(int64_t{1}, ucfg);
        const auto tfp = al_nth(int64_t{2}, ucfg);
        const auto fixed_call_p = al_nth(int64_t{3}, ucfg);
        const auto n_targs = al_nth(int64_t{4}, ucfg);
        const auto con_raw = [&]() -> AlVal {
          if (al_truthy(fixed_call_p)) {
            if (al_truthy(fp_or_simd)) {
              if (al_truthy(al_if(al_truthy(al_nth(int64_t{6}, ucfg)), [&]() { return xa_air_int_fp_ret_reg_p(al_nth(int64_t{5}, ucfg), fidx); }, [&]() { return xa_air_int_fp_arg_reg_p(al_nth(int64_t{5}, ucfg), fidx); }))) {
                return al_list(al_sym("fixed"), al_nth(fidx, tfp));
              } else {
                return al_sym("fp");
              }
            } else {
              if (gidx < n_targs) {
                return al_list(al_sym("fixed"), al_nth(gidx, targs));
              } else {
                return al_sym("any");
              }
            }
          } else if ((ukind == int64_t{1}) && (raw_idx < int64_t{3})) {
            return al_list(al_sym("fixed"), al_nth(raw_idx, sexp("x0", "x1", "x2")));
          } else if ((ukind == int64_t{2}) && (raw_idx < int64_t{7})) {
            return al_list(
              al_sym("fixed"),
              al_nth(raw_idx, sexp("x8", "x0", "x1", "x2", "x3", "x4", "x5"))
            );
          } else if (al_truthy(fp_or_simd)) {
            return al_sym("fp");
          } else {
            return al_sym("any");
          }
        }();
        const auto is_fixed = (al_is_pair(con_raw) && al_eq(al_head(con_raw), al_sym("fixed")));
        const auto dup_fixed = al_and(
          is_fixed,
          [&]() -> AlVal {
            return ((!al_is_null(fixed_seen)) && al_has(fixed_seen, vid));
          }
        );
        const auto con = [&]() -> AlVal {
          if (al_truthy(dup_fixed)) {
            if (al_truthy(fp_or_simd)) {
              return al_sym("fp");
            } else {
              return al_sym("any");
            }
          } else {
            return con_raw;
          }
        }();
        const auto fseen1 = al_if((al_truthy(is_fixed) && (!al_truthy(dup_fixed))), [&]() { return al_put(al_if(al_is_null(fixed_seen), [&]() { return AlMap{}; }, [&]() { return fixed_seen; }), vid, true); }, [&]() { return fixed_seen; });
        const auto gidx1 = al_if((al_truthy(fixed_call_p) && (!al_truthy(fp_or_simd))), [&]() { return al_fx_add(gidx, int64_t{1}); }, [&]() { return gidx; });
        const auto fidx1 = al_if((al_truthy(fixed_call_p) && al_truthy(fp_or_simd)), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
        return xa_be_a64_mir_add_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          ucfg,
          gidx1,
          fidx1,
          fseen1,
          al_cons(xa_air_ra_mk_use(vid, con), acc)
        );
      }
    }
  }
}

/// Attach AArch64 RA definition constraints (x0 for `l.sys`, x0..x7 / d0..d7 for calls/rets) to instruction defs.
[[nodiscard]] AlVal xa_be_a64_mir_build_defs_loop(auto dvids, auto idx, auto vrep_m, auto sys_p, auto trets, auto n_trets, auto tfp, auto call_or_ret, auto gidx, auto fidx, auto acc, auto lay) {
  if (al_is_null(dvids)) {
    return al_reverse(acc);
  } else {
    const auto vid = al_head(dvids);
    const auto fp_or_simd = al_and(
      (!al_is_null(vrep_m)),
      [&]() -> AlVal {
        return xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid));
      }
    );
    const auto con = [&]() -> AlVal {
      if ((idx == int64_t{0}) && al_truthy(sys_p)) {
        return al_list(al_sym("fixed"), "x0");
      } else if (al_truthy(call_or_ret)) {
        if (al_truthy(fp_or_simd)) {
          if (al_truthy(xa_air_int_fp_ret_reg_p(lay, fidx))) {
            return al_list(al_sym("fixed"), al_nth(fidx, tfp));
          } else {
            return al_sym("fp");
          }
        } else {
          if (gidx < n_trets) {
            return al_list(al_sym("fixed"), al_nth(gidx, trets));
          } else {
            return al_sym("any");
          }
        }
      } else if (al_truthy(fp_or_simd)) {
        return al_sym("fp");
      } else {
        return al_sym("any");
      }
    }();
    const auto gidx1 = al_if((al_truthy(call_or_ret) && (!al_truthy(fp_or_simd))), [&]() { return al_fx_add(gidx, int64_t{1}); }, [&]() { return gidx; });
    const auto fidx1 = al_if((al_truthy(call_or_ret) && al_truthy(fp_or_simd)), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
    return xa_be_a64_mir_build_defs_loop(
      al_tail(dvids),
      al_fx_add(idx, int64_t{1}),
      vrep_m,
      sys_p,
      trets,
      n_trets,
      tfp,
      call_or_ret,
      gidx1,
      fidx1,
      al_cons(xa_air_ra_mk_def(vid, con), acc),
      lay
    );
  }
}

/// Build RA MIR definition constraints for an AArch64 instruction using its opcode and call/return ABI registers (the
/// result half of the call's layout `lay`, nil for today's convention).
[[nodiscard]] AlVal xa_be_a64_mir_build_defs(auto dvids, auto idx, auto vrep_m, auto opstr, auto target, auto call_p, auto ret_p, auto gidx, auto fidx, auto acc, auto lay) {
  const auto call_or_ret = al_or(call_p, [&]() -> AlVal { return ret_p; });
  const auto sys_p = ((!al_truthy(call_or_ret)) && al_equal(opstr, "l.sys"));
  const auto trets = al_if(al_truthy(call_or_ret), [&]() { return xa_air_ra_tgt_rets(target); }, [&]() { return nullptr; });
  const auto n_trets = al_if(al_truthy(call_or_ret), [&]() { return xa_list_len(trets); }, [&]() { return int64_t{0}; });
  const auto tfp = al_if(al_truthy(call_or_ret), [&]() { return xa_air_ra_tgt_fp(target); }, [&]() { return nullptr; });
  return xa_be_a64_mir_build_defs_loop(
    dvids,
    idx,
    vrep_m,
    sys_p,
    trets,
    n_trets,
    tfp,
    call_or_ret,
    gidx,
    fidx,
    acc,
    lay
  );
}

/// Check whether any vreg in a function carries an FP or SIMD representation so integer-only functions skip `vrep-m` lookups.
// local
[[nodiscard]] AlVal xa_be_a64_vregs_has_fp_p(auto vregs, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_rep_fp_simd_p(al_at_c<2>(al_vec_ref(vregs, i))))) {
    return true;
  } else {
    return xa_be_a64_vregs_has_fp_p(vregs, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return true when plain `l.alloc` arguments qualify for the constant-size bump-pointer fast path.
[[nodiscard]] AlVal xa_be_a64_alloc_const_fast_p(auto args) {
  if (al_is_null(args) || al_is_null(al_tail(args))) {
    return nullptr;
  } else {
    const auto op_sz = al_nth(int64_t{0}, args);
    const auto op_hdr = al_nth(int64_t{1}, args);
    const auto sz_imm_p = al_and(
      al_eq(xa_air_v_op_tag(op_sz), al_sym("imm-i")),
      [&]() -> AlVal {
        return xa_be_a64_i32_fits(xa_air_v_op_arg1(op_sz));
      }
    );
    const auto imm_raw_sz = al_if(al_truthy(sz_imm_p), [&]() { return xa_air_v_op_arg1(op_sz); }, [&]() { return int64_t{0}; });
    return al_and(
      sz_imm_p,
      [&]() -> AlVal {
        return ((imm_raw_sz > int64_t{0}) &&
          (imm_raw_sz <= int64_t{536870912}) &&
          (al_mod(imm_raw_sz, int64_t{8}) == int64_t{0}) &&
          al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")));
      }
    );
  }
}

/// Lower one AIR instruction into an RA MIR instruction with safepoint/call/arena/catch flags and clobbers.
[[nodiscard]] AlVal xa_be_a64_mir_inst(auto ins, auto vmap, auto vrep_m, auto target, auto all_caller_clobs) {
  const auto opstr = xa_be_a64_op_str(xa_air_inst_op(ins));
  const auto c0 = al_if((al_len(opstr) > int64_t{0}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
  return xa_be_a64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs);
}

/// Build MIR defs for a normal non-call non-syscall instruction without loop allocation on 0/1 integer defs.
// local
[[nodiscard]] AlVal xa_be_a64_mir_plain_defs(auto def_vids, auto vrep_m) {
  if (al_is_null(def_vids)) {
    return nullptr;
  } else if (al_is_null(vrep_m) && al_is_null(al_tail(def_vids))) {
    return al_list(xa_air_ra_mk_def(al_head(def_vids), al_sym("any")));
  } else {
    return xa_be_a64_mir_build_defs_loop(
      def_vids,
      int64_t{0},
      vrep_m,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr
    );
  }
}

/// Lower one AIR instruction using its already-decoded opcode string and leading byte without symbol interning.
// local
[[nodiscard]] AlVal xa_be_a64_mir_inst_op(auto ins, auto opstr, auto c0, auto vmap, auto vrep_m, auto target, auto all_caller_clobs) {
  const auto raw_args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto def_vids = [&]() -> AlVal {
    if (al_is_null(dsts)) {
      return nullptr;
    } else if (al_is_null(al_tail(dsts))) {
      const auto dv = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(al_head(dsts)));
      if (al_is_null(dv)) {
        return nullptr;
      } else {
        return al_list(dv);
      }
    } else {
      return xa_air_ra_bridge_dst_vids(dsts, vmap, nullptr);
    }
  }();
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{99}) && al_equal(opstr, "l.clo.self")) {
      return xa_air_ra_mk_minst(
        opstr,
        xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr),
        nullptr,
        nullptr,
        int64_t{0}
      );
    } else if ((c2 == int64_t{97}) && al_equal(opstr, "l.alloc")) {
      const auto cold_const_p = xa_be_a64_alloc_const_fast_p(raw_args);
      const auto clobbers = al_if(al_truthy(cold_const_p), [&]() { return nullptr; }, [&]() { return sexp("x0", "x1"); });
      const auto uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
      const auto defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m);
      return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, int64_t{257});
    } else if ((c2 == int64_t{97}) && al_equal(opstr, "l.alloc.fill")) {
      const auto uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
      const auto defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m);
      return xa_air_ra_mk_minst(opstr, uses, defs, all_caller_clobs, int64_t{1});
    } else if ((c2 == int64_t{115}) && al_equal(opstr, "l.store.wb")) {
      return xa_air_ra_mk_minst(
        opstr,
        xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr),
        nullptr,
        all_caller_clobs,
        int64_t{0}
      );
    } else if ((c2 == int64_t{109}) && (al_equal(opstr, "l.memcpy") || al_equal(opstr, "l.memset"))) {
      const auto uses = xa_be_a64_mir_add_uses_raw(
        raw_args,
        int64_t{0},
        vmap,
        vrep_m,
        sexp(int64_t{1}, nullptr, nullptr, nullptr, int64_t{0}),
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr
      );
      const auto clobbers = al_if(al_equal(opstr, "l.memset"), [&]() { return all_caller_clobs; }, [&]() { return sexp("x0", "x1", "x2", "x3"); });
      return xa_air_ra_mk_minst(opstr, uses, nullptr, clobbers, int64_t{0});
    } else if ((c2 == int64_t{115}) && al_equal(opstr, "l.sys")) {
      const auto uses = xa_be_a64_mir_add_uses_raw(
        raw_args,
        int64_t{0},
        vmap,
        vrep_m,
        sexp(int64_t{2}, nullptr, nullptr, nullptr, int64_t{0}),
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr
      );
      const auto defs = [&]() -> AlVal {
        if (al_is_null(def_vids)) {
          return nullptr;
        } else {
          return xa_be_a64_mir_build_defs_loop(
            def_vids,
            int64_t{0},
            vrep_m,
            true,
            nullptr,
            int64_t{0},
            nullptr,
            nullptr,
            int64_t{0},
            int64_t{0},
            nullptr,
            nullptr
          );
        }
      }();
      return xa_air_ra_mk_minst(
        opstr,
        uses,
        defs,
        sexp("x0", "x1", "x2", "x3", "x4", "x5", "x8"),
        int64_t{0}
      );
    } else if ((c2 == int64_t{105}) && al_equal(opstr, "l.isa")) {
      const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
      const auto kind = al_if(((!al_is_null(ka)) && al_is_str(al_tail(ka))), [&]() { return al_tail(ka); }, [&]() { return ""; });
      const auto clobbers = [&]() -> AlVal {
        if (al_equal(kind, "a64-hvc0") || al_equal(kind, "a64-smc0")) {
          return al_cons("flags", all_caller_clobs);
        } else if (al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs")) {
          return sexp("flags");
        } else {
          return nullptr;
        }
      }();
      const auto uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
      const auto defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m);
      return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, int64_t{0});
    } else {
      const auto uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
      const auto defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m);
      return xa_air_ra_mk_minst(opstr, uses, defs, nullptr, int64_t{0});
    }
  } else if ((c0 == int64_t{118}) ||
    ((c0 == int64_t{104}) && (al_equal(opstr, "h.const") || al_equal(opstr, "h.refine")))) {
    const auto uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
    const auto defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m);
    return xa_air_ra_mk_minst(opstr, uses, defs, nullptr, int64_t{0});
  } else if ((c0 == int64_t{99}) && al_equal(opstr, "call.ext")) {
    const auto cargs = al_if((al_is_pair(raw_args) && al_is_pair(al_tail(raw_args))), [&]() { return al_tail(al_tail(raw_args)); }, [&]() { return nullptr; });
    const auto uses = xa_be_a64_mir_add_uses_nofixed(cargs, vmap, vrep_m, nullptr);
    const auto defs = [&]() -> AlVal {
      if (al_is_null(def_vids)) {
        return nullptr;
      } else {
        return xa_be_a64_mir_build_defs(
          def_vids,
          int64_t{0},
          vrep_m,
          opstr,
          target,
          true,
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    const auto clobs = xa_append_fast(all_caller_clobs, xa_air_ra_tgt_root(target));
    return xa_air_ra_mk_minst(opstr, uses, defs, clobs, int64_t{3});
  } else if ((c0 == int64_t{99}) && al_equal(opstr, "call.ext.raw")) {
    const auto cargs = al_if((al_is_pair(raw_args) && al_is_pair(al_tail(raw_args))), [&]() { return al_tail(al_tail(raw_args)); }, [&]() { return nullptr; });
    const auto uses = xa_be_a64_mir_add_uses_nofixed(cargs, vmap, vrep_m, nullptr);
    const auto defs = [&]() -> AlVal {
      if (al_is_null(def_vids)) {
        return nullptr;
      } else {
        return xa_be_a64_mir_build_defs(
          def_vids,
          int64_t{0},
          vrep_m,
          opstr,
          target,
          true,
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    return xa_air_ra_mk_minst(opstr, uses, defs, all_caller_clobs, int64_t{2});
  } else {
    const auto attrs = xa_air_inst_attrs(ins);
    const auto call_p = [&]() -> AlVal {
      if (c0 == int64_t{99}) {
        return (al_equal(opstr, "call") ||
          al_equal(opstr, "call.u") ||
          al_equal(opstr, "call.clo") ||
          al_equal(opstr, "call.rt"));
      } else {
        return al_equal(opstr, "h.mv.call");
      }
    }();
    const auto clo_call_p = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
    const auto rt_call_p = ((c0 == int64_t{99}) && al_equal(opstr, "call.rt"));
    const auto rt_callee = al_if((al_truthy(rt_call_p) && al_is_pair(raw_args)), [&]() { return xa_air_v_callee_name(raw_args); }, [&]() { return nullptr; });
    const auto rt_gc_p = (al_is_null(rt_callee) ? true : (!xa_be_a64_rt_nogc_p(rt_callee)));
    const auto nogc_call_p = al_and(
      rt_call_p,
      [&]() -> AlVal {
        return al_and(
          al_or(
            (!al_truthy(rt_gc_p)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(attrs),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto ng_attr = xa_air_v_get_attr(attrs, "nogc");
                    return ((!al_is_null(ng_attr)) &&
                      (!al_is_null(al_tail(ng_attr))) &&
                      ((al_tail(xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr)) & int64_t{28}) == int64_t{0}));
                  }();
                }
              );
            }
          ),
          [&]() -> AlVal {
            return (al_is_null(attrs) || al_is_null(xa_air_v_has_attr_p(attrs, "safepoint")));
          }
        );
      }
    );
    const auto arena_enter_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.arena.enter"));
    const auto arena_exit_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.arena.exit"));
    const auto catch_enter_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.catch.enter"));
    const auto catch_exit_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.catch.exit"));
    const auto clo_new_sp_p = ((c0 == int64_t{104}) &&
      al_equal(opstr, "h.clo.new") &&
      (xa_list_len(raw_args) > int64_t{1}));
    const auto safepoint_p = al_or(
      al_and(call_p, [&]() -> AlVal { return (!al_truthy(nogc_call_p)); }),
      [&]() -> AlVal {
        return al_or(
          arena_exit_p,
          [&]() -> AlVal {
            return al_or(
              catch_enter_p,
              [&]() -> AlVal {
                return al_or(
                  clo_new_sp_p,
                  [&]() -> AlVal {
                    return al_and(
                      (c0 == int64_t{104}),
                      [&]() -> AlVal {
                        return xa_air_ra_bridge_is_h_gc_op_p(opstr);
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
    const auto f0 = (al_truthy(safepoint_p) ? int64_t{1} : int64_t{0});
    const auto f1 = al_if(al_truthy(call_p), [&]() { return (f0 | int64_t{2}); }, [&]() { return f0; });
    const auto f4 = al_if(al_truthy(arena_enter_p), [&]() { return (f1 | int64_t{16}); }, [&]() { return f1; });
    const auto f5 = al_if(al_truthy(arena_exit_p), [&]() { return (f4 | int64_t{32}); }, [&]() { return f4; });
    const auto f6 = al_if(al_truthy(catch_enter_p), [&]() { return (f5 | int64_t{64}); }, [&]() { return f5; });
    const auto flags = al_if(al_truthy(catch_exit_p), [&]() { return (f6 | int64_t{128}); }, [&]() { return f6; });
    const auto clobbers = [&]() -> AlVal {
      if (al_truthy(call_p) ||
        al_truthy(arena_exit_p) ||
        al_truthy(safepoint_p) ||
        al_truthy(arena_enter_p)) {
        return all_caller_clobs;
      } else {
        return nullptr;
      }
    }();
    const auto var_rt_p = al_and(
      rt_call_p,
      [&]() -> AlVal {
        return ((!al_is_null(rt_callee)) && xa_be_a64_rt_variadic_p(rt_callee));
      }
    );
    const auto lay = al_if(al_truthy(call_p), [&]() { return xa_air_int_call_layout(ins, target); }, [&]() { return nullptr; });
    const auto fixed_call_p = al_and(
      call_p,
      [&]() -> AlVal {
        return ((!al_truthy(clo_call_p)) && (!al_truthy(var_rt_p)));
      }
    );
    const auto uses = [&]() -> AlVal {
      if (al_truthy(fixed_call_p)) {
        const auto ucfg = xa_be_a64_mir_mk_use_cfg(opstr, target, true, nullptr, lay);
        return xa_be_a64_mir_add_uses_raw(
          raw_args,
          int64_t{0},
          vmap,
          vrep_m,
          ucfg,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      } else {
        return xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
      }
    }();
    const auto defs = [&]() -> AlVal {
      if (al_is_null(def_vids)) {
        return nullptr;
      } else {
        return xa_be_a64_mir_build_defs(
          def_vids,
          int64_t{0},
          vrep_m,
          opstr,
          target,
          call_p,
          nullptr,
          int64_t{0},
          int64_t{0},
          nullptr,
          lay
        );
      }
    }();
    return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags);
  }
}

/// Collect `l.clo.self` destination vreg ids in one block so closure-self is captured from `x9` at entry.
[[nodiscard]] AlVal xa_be_a64_collect_clo_self_insts(auto insts, auto i, auto n, auto vmap, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_eq(op, al_sym("l.clo.self")) || al_equal(op, "l.clo.self")) {
      const auto dvids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, nullptr);
      return xa_be_a64_collect_clo_self_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vmap,
        xa_rev_prepend(dvids, acc)
      );
    } else {
      return xa_be_a64_collect_clo_self_insts(insts, al_fx_add(i, int64_t{1}), n, vmap, acc);
    }
  }
}

/// Scan all blocks for `l.clo.self` destinations to attach them to the entry block's live parameters.
[[nodiscard]] AlVal xa_be_a64_collect_clo_self_blks(auto blocks, auto i, auto n, auto vmap, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto acc1 = xa_be_a64_collect_clo_self_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), vmap, acc);
    return xa_be_a64_collect_clo_self_blks(blocks, al_fx_add(i, int64_t{1}), n, vmap, acc1);
  }
}

/// Lower a block's AIR instructions into a list of RA MIR instructions.
[[nodiscard]] AlVal xa_be_a64_mir_insts_loop(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_mir_insts_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      vrep_m,
      target,
      all_caller_clobs,
      al_cons(xa_be_a64_mir_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target, all_caller_clobs), acc)
    );
  }
}

/// Lower a block's AIR instructions into reversed RA MIR order while collecting flag bitmask (bit 512 for `h.case`)
/// and `l.clo.self` destination vreg ids in one pass.
// local
[[nodiscard]] AlVal xa_be_a64_mir_insts_rev_cs(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto acc, auto fmask, auto cs_acc) {
  if (i >= n) {
    return al_list(acc, fmask, cs_acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    const auto mi = xa_be_a64_mir_inst_op(ins, op, c0, vmap, vrep_m, target, all_caller_clobs);
    const auto cs1 = [&]() -> AlVal {
      if ((c0 == int64_t{108}) &&
        (al_len(op) > int64_t{2}) &&
        (al_at_c<2>(op) == int64_t{99}) &&
        al_equal(op, "l.clo.self")) {
        return xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, nullptr), cs_acc);
      } else {
        return cs_acc;
      }
    }();
    const auto extra = (((c0 == int64_t{104}) && al_equal(op, "h.case")) ? int64_t{512} : int64_t{0});
    return xa_be_a64_mir_insts_rev_cs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      vrep_m,
      target,
      all_caller_clobs,
      al_cons(mi, acc),
      (fmask | (xa_air_ra_minst_flags(mi) | extra)),
      cs1
    );
  }
}

/// Lower a block's AIR instructions into reversed RA MIR order while OR-ing their safepoint/call/catch flag bitmask.
[[nodiscard]] AlVal xa_be_a64_mir_insts_rev(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto acc, auto fmask) {
  const auto r = xa_be_a64_mir_insts_rev_cs(
    insts,
    i,
    n,
    vmap,
    vrep_m,
    target,
    all_caller_clobs,
    acc,
    fmask,
    nullptr
  );
  return al_cons(al_head(r), al_head(al_tail(r)));
}

/// Lower all AIR blocks and terminators into RA MIR blocks while collecting `l.clo.self` vreg ids,
/// `h.case` hints, frame-retaining tailcall safepoints, and abnormal catch edges in a single pass.
// local
[[nodiscard]] AlVal xa_be_a64_mir_blocks_loop_cs(auto blocks, auto i, auto n, auto bmap, auto bpvids, auto vmap, auto vrep_m, auto abn_edges_m, auto target, auto all_caller_clobs, auto blk_acc, auto sp_p, auto catch_p, auto cs_acc, auto fn_lay) {
  if (i >= n) {
    const auto cs_vids = al_if(al_is_null(cs_acc), [&]() { return nullptr; }, [&]() { return al_reverse(cs_acc); });
    const auto mblks0 = xa_air_list_to_vec(al_reverse(blk_acc));
    const auto mblks = [&]() -> AlVal {
      if (al_is_pair(cs_vids) && (al_len(mblks0) > int64_t{0})) {
        const auto b0 = al_at_c<0>(mblks0);
        return al_put(mblks0, int64_t{0}, al_put(b0, int64_t{3}, xa_append_fast(al_at_c<3>(b0), cs_vids)));
      } else {
        return mblks0;
      }
    }();
    return al_list(mblks, sp_p, catch_p, cs_vids);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto cold_p = al_and(al_is_pair(battrs), [&]() -> AlVal { return xa_air_v_has_attr_p(battrs, "cold"); });
    const auto handler_p = al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "handler");
      }
    );
    const auto params = al_vec_ref(bpvids, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto mi_res = xa_be_a64_mir_insts_rev_cs(
      insts,
      int64_t{0},
      ni,
      vmap,
      vrep_m,
      target,
      all_caller_clobs,
      nullptr,
      int64_t{0},
      cs_acc
    );
    const auto minsts_rev = al_nth(int64_t{0}, mi_res);
    const auto body_fmask = al_nth(int64_t{1}, mi_res);
    const auto cs_acc1 = al_nth(int64_t{2}, mi_res);
    const auto tm = xa_air_blk_term(blk);
    const auto tm_op = xa_be_a64_op_str(xa_air_term_op(tm));
    const auto tm_args = xa_air_term_args(tm);
    const auto tcall_p = xa_air_v_tailcall_op_p(tm_op);
    const auto clo_tcall_p = al_equal(tm_op, "tailcall.clo");
    const auto ret_p = al_equal(tm_op, "ret");
    const auto cret_p = al_equal(tm_op, "h.catch-ret");
    const auto user_trap_p = (al_equal(tm_op, "trap") &&
      al_is_pair(tm_args) &&
      al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(al_head(tm_args))), "user"));
    const auto var_trt_p = (al_equal(tm_op, "tailcall.rt") &&
      al_is_pair(tm_args) &&
      xa_be_a64_rt_variadic_p(xa_air_v_callee_name(tm_args)));
    const auto tm_fixed_call_p = al_and(
      al_or(ret_p, [&]() -> AlVal { return tcall_p; }),
      [&]() -> AlVal {
        return ((!al_truthy(clo_tcall_p)) && (!al_truthy(var_trt_p)));
      }
    );
    const auto tm_uses = [&]() -> AlVal {
      if (al_truthy(tm_fixed_call_p)) {
        const auto tm_ucfg = xa_be_a64_mir_mk_use_cfg(
          tm_op,
          target,
          true,
          ret_p,
          xa_air_int_term_layout(tm, tm_op, fn_lay, target)
        );
        return xa_be_a64_mir_add_uses_raw(
          tm_args,
          int64_t{0},
          vmap,
          vrep_m,
          tm_ucfg,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      } else {
        return xa_be_a64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, nullptr);
      }
    }();
    const auto tm_flags = ((al_truthy(tcall_p) ? int64_t{2} : int64_t{0}) | [&]() -> AlVal {
      if (al_truthy(clo_tcall_p) ||
        al_truthy(var_trt_p) ||
        al_truthy(cret_p) ||
        al_truthy(user_trap_p)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }());
    const auto tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, nullptr, nullptr, tm_flags);
    const auto minsts = al_reverse(al_cons(tm_minst, minsts_rev));
    const auto all_fmask = (body_fmask | tm_flags);
    const auto hcase_refs = [&]() -> AlVal {
      if ((body_fmask & int64_t{512}) == int64_t{0}) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_air_ra_bridge_hcase_refs_insts(
          insts,
          int64_t{0},
          ni,
          bmap,
          bpvids,
          vmap,
          nullptr,
          nullptr
        );
      }
    }();
    const auto trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, nullptr, nullptr);
    const auto abn_succs = al_get(abn_edges_m, i);
    const auto norm_succs = xa_air_ra_iset_from_list(al_if(al_is_null(al_head(hcase_refs)), [&]() { return al_head(trefs); }, [&]() { return xa_append_fast(al_head(hcase_refs), al_head(trefs)); }));
    const auto succs = al_if(al_is_null(abn_succs), [&]() { return norm_succs; }, [&]() { return xa_air_ra_iset_union(abn_succs, norm_succs); });
    const auto ecs = al_if(al_is_null(al_tail(hcase_refs)), [&]() { return al_tail(trefs); }, [&]() { return xa_append_fast(al_tail(hcase_refs), al_tail(trefs)); });
    const auto ce_targets = al_if((!((body_fmask & int64_t{64}) == int64_t{0})), [&]() { return xa_air_ra_bridge_catch_enters_insts(insts, int64_t{0}, ni, bmap, nullptr); }, [&]() { return nullptr; });
    const auto blk_catch = al_or(
      handler_p,
      [&]() -> AlVal {
        return al_or((!((all_fmask & int64_t{192}) == int64_t{0})), [&]() -> AlVal { return cret_p; });
      }
    );
    const auto blk_sp = al_or(blk_catch, [&]() -> AlVal { return (!((all_fmask & int64_t{1}) == int64_t{0})); });
    const auto mblk = [&]() -> AlVal {
      if (al_is_null(abn_succs)) {
        return xa_air_ra_mk_mblk_hc(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets
        );
      } else {
        return xa_air_ra_mk_mblk_hca(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets,
          norm_succs
        );
      }
    }();
    return xa_be_a64_mir_blocks_loop_cs(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      bmap,
      bpvids,
      vmap,
      vrep_m,
      abn_edges_m,
      target,
      all_caller_clobs,
      al_cons(mblk, blk_acc),
      al_or(sp_p, [&]() -> AlVal { return blk_sp; }),
      al_or(catch_p, [&]() -> AlVal { return blk_catch; }),
      cs_acc1,
      fn_lay
    );
  }
}

/// Lower all AIR blocks and terminators into RA MIR blocks, marking frame-retaining tailcalls
/// (`tailcall.clo`, variadic `tailcall.rt`) as safepoints and attaching abnormal catch edges.
[[nodiscard]] AlVal xa_be_a64_mir_blocks_loop(auto blocks, auto i, auto n, auto bmap, auto bpvids, auto vmap, auto vrep_m, auto abn_edges_m, auto target, auto all_caller_clobs, auto clo_self_vids, auto blk_acc, auto sp_p, auto catch_p) {
  const auto res = xa_be_a64_mir_blocks_loop_cs(
    blocks,
    i,
    n,
    bmap,
    bpvids,
    vmap,
    vrep_m,
    abn_edges_m,
    target,
    all_caller_clobs,
    blk_acc,
    sp_p,
    catch_p,
    nullptr,
    nullptr
  );
  const auto mblks0 = al_nth(int64_t{0}, res);
  const auto mblks = [&]() -> AlVal {
    if (al_is_pair(clo_self_vids) &&
      al_is_null(al_nth(int64_t{3}, res)) &&
      (al_len(mblks0) > int64_t{0})) {
      const auto b0 = al_at_c<0>(mblks0);
      return al_put(mblks0, int64_t{0}, al_put(b0, int64_t{3}, xa_append_fast(al_at_c<3>(b0), clo_self_vids)));
    } else {
      return mblks0;
    }
  }();
  return al_list(mblks, al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
}

/// Fast pre-check for any `handler` block so catch-reachability worklist is skipped in non-catching functions.
[[nodiscard]] AlVal xa_be_a64_any_handler_blk_p(auto blocks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler"))) {
    return true;
  } else {
    return xa_be_a64_any_handler_blk_p(blocks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Read vreg use count from either a dense `(vmap . i64-vec)` pair or a legacy HAMT map (nil when 0/absent).
[[nodiscard]] AlVal xa_be_a64_use_cnt_get(auto use_cnt, auto vname) {
  if (al_is_map(use_cnt)) {
    return al_get(use_cnt, vname);
  } else {
    const auto vid = xa_air_ra_vmap_get(al_head(use_cnt), vname);
    if (al_is_null(vid)) {
      return nullptr;
    } else {
      const auto c = al_vec_ref(al_tail(use_cnt), vid);
      if (c > int64_t{0}) {
        return c;
      } else {
        return nullptr;
      }
    }
  }
}

/// Test whether `vname` has at least one recorded use in either a dense `(vmap . i64-vec)` pair or a legacy HAMT map.
[[nodiscard]] AlVal xa_be_a64_use_cnt_has(auto use_cnt, auto vname) {
  if (al_is_map(use_cnt)) {
    return al_has(use_cnt, vname);
  } else {
    const auto vid = xa_air_ra_vmap_get(al_head(use_cnt), vname);
    return ((!al_is_null(vid)) && (al_vec_ref(al_tail(use_cnt), vid) > int64_t{0}));
  }
}

/// Single self-tail-recursive 6-arg scanner counting all vreg uses across all blocks directly into mutable `!i64-vec` `uvec`
/// (`binfo = (vec blks nb vmap)`, `iinfo = (cons insts ni)`). Zero HAMT allocations and zero cross-function `!i64-vec` calls.
// local
// !unique: uvec: !i64-vec
[[nodiscard]] AlVal xa_be_a64_count_fn_uses_loop(auto binfo, auto bi, auto iinfo, auto ii, auto ops, std::vector<int64_t> uvec) {
  if (al_is_pair(ops)) {
    const auto op = al_head(ops);
    const auto rest = al_tail(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      const auto vid = xa_air_ra_vmap_get(al_at_c<2>(binfo), xa_air_v_op_arg1(op));
      return xa_be_a64_count_fn_uses_loop(
        binfo,
        bi,
        iinfo,
        ii,
        rest,
        al_if(al_is_null(vid), [&]() { return uvec; }, [&]() { return al_vec_set(uvec, vid, al_fx_add(al_vec_ref(uvec, vid), int64_t{1})); })
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto ba = xa_air_v_op_arg2(op);
      return xa_be_a64_count_fn_uses_loop(
        binfo,
        bi,
        iinfo,
        ii,
        al_if(al_is_null(ba), [&]() { return rest; }, [&]() { return xa_append_fast(ba, rest); }),
        uvec
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto ba = xa_air_v_op_arg2(xa_air_v_op_arg2(op));
      return xa_be_a64_count_fn_uses_loop(
        binfo,
        bi,
        iinfo,
        ii,
        al_if(al_is_null(ba), [&]() { return rest; }, [&]() { return xa_append_fast(ba, rest); }),
        uvec
      );
    } else {
      return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, rest, uvec);
    }
  } else if ((!al_is_null(iinfo)) && (ii < al_tail(iinfo))) {
    return xa_be_a64_count_fn_uses_loop(
      binfo,
      bi,
      iinfo,
      al_fx_add(ii, int64_t{1}),
      xa_air_inst_args(xa_air_v_inst_at(al_head(iinfo), ii)),
      uvec
    );
  } else if (!al_is_null(iinfo)) {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(al_at_c<0>(binfo), bi));
    return xa_be_a64_count_fn_uses_loop(
      binfo,
      al_fx_add(bi, int64_t{1}),
      nullptr,
      int64_t{0},
      al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); }),
      uvec
    );
  } else if (bi < al_at_c<1>(binfo)) {
    const auto blk = xa_air_v_blk_at(al_at_c<0>(binfo), bi);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    if (ni > int64_t{0}) {
      return xa_be_a64_count_fn_uses_loop(
        binfo,
        bi,
        al_cons(insts, ni),
        int64_t{1},
        xa_air_inst_args(xa_air_v_inst_at(insts, int64_t{0})),
        uvec
      );
    } else {
      const auto tm = xa_air_blk_term(blk);
      return xa_be_a64_count_fn_uses_loop(
        binfo,
        al_fx_add(bi, int64_t{1}),
        nullptr,
        int64_t{0},
        al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); }),
        uvec
      );
    }
  } else {
    return uvec;
  }
}

/// Accumulate per-vreg use counts across all blocks into a dense `!i64-vec` with zero HAMT allocations.
[[nodiscard]] AlVal xa_be_a64_count_fn_uses_v(auto blks, auto nblks, auto vmap, auto n_vregs) {
  return xa_be_a64_count_fn_uses_loop(
    std::vector<AlVal>{blks, nblks, vmap},
    int64_t{0},
    nullptr,
    int64_t{0},
    nullptr,
    al_i64_vec_make(n_vregs, int64_t{0})
  );
}

/// Update fused `(mx hc hfp cmap)` scan tuple for one instruction during MIR lowering (zero allocation on plain ALU/mem ops).
// local
[[nodiscard]] AlVal xa_be_a64_mir_scan_inst(auto ins, auto op, auto c0, auto valtbl, auto fn_lbl_map, auto sc) {
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{97}) && al_equal(op, "l.alloc")) {
      return al_list(
        al_nth(int64_t{0}, sc),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_alloc", int64_t{1})
      );
    } else if ((c2 == int64_t{97}) && al_equal(op, "l.alloc.fill")) {
      return al_list(
        xa_be_a64_max2(al_nth(int64_t{0}, sc), int64_t{1}),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(
          xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_alloc", int64_t{1}),
          "rt_rem_slot",
          int64_t{3}
        )
      );
    } else if ((c2 == int64_t{115}) && al_equal(op, "l.store.wb")) {
      return al_list(
        al_nth(int64_t{0}, sc),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_rem_slot", int64_t{3})
      );
    } else if ((c2 == int64_t{109}) && al_equal(op, "l.memset")) {
      if (al_truthy(al_nth(int64_t{1}, sc))) {
        return sc;
      } else {
        return al_list(al_nth(int64_t{0}, sc), true, al_nth(int64_t{2}, sc), al_nth(int64_t{3}, sc));
      }
    } else if ((c2 == int64_t{102}) && al_equal(op, "l.fp.get")) {
      if (al_truthy(al_nth(int64_t{2}, sc))) {
        return sc;
      } else {
        return al_list(al_nth(int64_t{0}, sc), al_nth(int64_t{1}, sc), true, al_nth(int64_t{3}, sc));
      }
    } else {
      return sc;
    }
  } else if (c0 == int64_t{99}) {
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") || al_equal(op, "call.u")) {
      const auto flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(args), fn_lbl_map);
      return al_list(
        al_nth(int64_t{0}, sc),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(
          al_nth(int64_t{3}, sc),
          flbl,
          xa_be_a64_args_gpr_mask(al_tail(args), valtbl)
        )
      );
    } else if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")) {
      if (al_truthy(al_nth(int64_t{1}, sc))) {
        return sc;
      } else {
        return al_list(al_nth(int64_t{0}, sc), true, al_nth(int64_t{2}, sc), al_nth(int64_t{3}, sc));
      }
    } else if (al_equal(op, "call.rt")) {
      const auto rt_name = xa_air_v_callee_name(args);
      const auto var_p = (al_is_str(rt_name) && xa_be_a64_rt_variadic_p(rt_name));
      const auto need = al_if(al_truthy(var_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1})); }, [&]() { return int64_t{0}; });
      const auto cm1 = [&]() -> AlVal {
        if (al_is_str(rt_name)) {
          return xa_be_a64_call_use_put(
            al_nth(int64_t{3}, sc),
            rt_name,
            al_if(al_truthy(var_p), [&]() { return int64_t{3}; }, [&]() { return xa_be_a64_args_gpr_mask(al_tail(args), valtbl); })
          );
        } else {
          return al_nth(int64_t{3}, sc);
        }
      }();
      return al_list(xa_be_a64_max2(al_nth(int64_t{0}, sc), need), true, al_nth(int64_t{2}, sc), cm1);
    } else if (al_equal(op, "call.clo")) {
      const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      return al_list(
        xa_be_a64_max2(al_nth(int64_t{0}, sc), need),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_call_clo", int64_t{7})
      );
    } else {
      return sc;
    }
  } else if (c0 == int64_t{104}) {
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "h.mv.call")) {
      const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      return al_list(
        xa_be_a64_max2(al_nth(int64_t{0}, sc), need),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_call_clo", int64_t{7})
      );
    } else if (al_equal(op, "h.arena.enter")) {
      return al_list(
        al_nth(int64_t{0}, sc),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_arena_enter", int64_t{0})
      );
    } else if (al_equal(op, "h.arena.exit")) {
      const auto mv_p = (xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1});
      const auto need = al_if(al_truthy(mv_p), [&]() { return xa_list_len(args); }, [&]() { return int64_t{0}; });
      return al_list(
        xa_be_a64_max2(al_nth(int64_t{0}, sc), need),
        true,
        al_nth(int64_t{2}, sc),
        xa_be_a64_call_use_put(
          al_nth(int64_t{3}, sc),
          (al_truthy(mv_p) ? "rt_arena_exit_mv" : "rt_arena_exit"),
          (al_truthy(mv_p) ? int64_t{0} : int64_t{1})
        )
      );
    } else if (al_equal(op, "h.clo.new")) {
      const auto na = xa_list_len(args);
      if (na > int64_t{1}) {
        return al_list(
          xa_be_a64_max2(al_nth(int64_t{0}, sc), na),
          true,
          al_nth(int64_t{2}, sc),
          xa_be_a64_call_use_put(
            xa_be_a64_call_use_put(al_nth(int64_t{3}, sc), "rt_alloc_clo", int64_t{15}),
            "rt_rem_slot",
            int64_t{3}
          )
        );
      } else {
        return sc;
      }
    } else if (al_equal(op, "h.catch.enter")) {
      if (al_truthy(al_nth(int64_t{1}, sc))) {
        return sc;
      } else {
        return al_list(al_nth(int64_t{0}, sc), true, al_nth(int64_t{2}, sc), al_nth(int64_t{3}, sc));
      }
    } else {
      return sc;
    }
  } else {
    return sc;
  }
}

/// Compact 7-arg fused MIR + frame/callee-mask instruction loop
/// (`menv = (vec blocks bmap bpvids vmap vrep-m abn target clobs valtbl fn-lbl-map nhr-m fn-lay csp-ok)`); bit 1024 of
/// the seed `fmask` marks a cold block whose safepoint calls become cold safepoints (xa-be-a64-mir-cold-call).
// local
[[nodiscard]] AlVal xa_be_a64_mir_insts_rev_scan(auto insts, auto i, auto n, auto menv, auto acc, auto fmask, auto cs_sc) {
  if (i >= n) {
    return al_list(acc, fmask, al_head(cs_sc), al_tail(cs_sc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    const auto vmap = al_at_c<3>(menv);
    const auto mi0 = xa_be_a64_nhr_demote_call(
      xa_be_a64_mir_inst_op(
        ins,
        op,
        c0,
        vmap,
        al_at_c<4>(menv),
        al_at_c<6>(menv),
        al_at_c<7>(menv)
      ),
      ins,
      op,
      c0,
      al_at_c<10>(menv)
    );
    const auto mi = al_if(((fmask & int64_t{1024}) == int64_t{0}), [&]() { return mi0; }, [&]() { return xa_be_a64_mir_cold_call(op, mi0); });
    const auto cs0 = al_head(cs_sc);
    const auto sc0 = al_tail(cs_sc);
    const auto cs1 = [&]() -> AlVal {
      if ((c0 == int64_t{108}) &&
        (al_len(op) > int64_t{2}) &&
        (al_at_c<2>(op) == int64_t{99}) &&
        al_equal(op, "l.clo.self")) {
        return xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, nullptr), cs0);
      } else {
        return cs0;
      }
    }();
    const auto sc1 = xa_be_a64_mir_scan_inst(ins, op, c0, al_at_c<8>(menv), al_at_c<9>(menv), sc0);
    const auto extra = (((c0 == int64_t{104}) && al_equal(op, "h.case")) ? int64_t{512} : int64_t{0});
    return xa_be_a64_mir_insts_rev_scan(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      menv,
      al_cons(mi, acc),
      (fmask | (xa_air_ra_minst_flags(mi) | extra)),
      al_if((al_eq(cs1, cs0) && al_eq(sc1, sc0)), [&]() { return cs_sc; }, [&]() { return al_cons(cs1, sc1); })
    );
  }
}

/// Compact 7-arg fused MIR + frame/callee-mask block loop skipping `blk-refs-loop` on non-CFG terminators.
/// `bflags`: bit 0 = `sp-p`, bit 1 = `catch-p`, bit 2 = `has-sw`.
// local
[[nodiscard]] AlVal xa_be_a64_mir_blocks_loop_scan(auto i, auto n, auto menv, auto blk_acc, auto bflags, auto cs_acc, auto sc) {
  if (i >= n) {
    const auto cs_vids = al_if(al_is_null(cs_acc), [&]() { return nullptr; }, [&]() { return al_reverse(cs_acc); });
    const auto mblks0 = xa_air_list_to_vec(al_reverse(blk_acc));
    const auto mblks = [&]() -> AlVal {
      if (al_is_pair(cs_vids) && (al_len(mblks0) > int64_t{0})) {
        const auto b0 = al_at_c<0>(mblks0);
        return al_put(mblks0, int64_t{0}, al_put(b0, int64_t{3}, xa_append_fast(al_at_c<3>(b0), cs_vids)));
      } else {
        return mblks0;
      }
    }();
    return al_list(
      mblks,
      (!((bflags & int64_t{1}) == int64_t{0})),
      (!((bflags & int64_t{2}) == int64_t{0})),
      cs_vids,
      al_list(
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        (!((bflags & int64_t{4}) == int64_t{0})),
        al_nth(int64_t{2}, sc)
      ),
      al_nth(int64_t{3}, sc)
    );
  } else {
    const auto blocks = al_at_c<0>(menv);
    const auto bmap = al_at_c<1>(menv);
    const auto bpvids = al_at_c<2>(menv);
    const auto vmap = al_at_c<3>(menv);
    const auto vrep_m = al_at_c<4>(menv);
    const auto abn_edges_m = al_at_c<5>(menv);
    const auto target = al_at_c<6>(menv);
    const auto valtbl = al_at_c<8>(menv);
    const auto fn_lbl_map = al_at_c<9>(menv);
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto cold_p = al_and(al_is_pair(battrs), [&]() -> AlVal { return xa_air_v_has_attr_p(battrs, "cold"); });
    const auto handler_p = al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "handler");
      }
    );
    const auto params = al_vec_ref(bpvids, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto mi_res = xa_be_a64_mir_insts_rev_scan(
      insts,
      int64_t{0},
      ni,
      menv,
      nullptr,
      ((al_truthy(cold_p) && (al_len(menv) > int64_t{12}) && al_truthy(al_at_c<12>(menv))) ? int64_t{1024} : int64_t{0}),
      al_cons(cs_acc, sc)
    );
    const auto minsts_rev = al_nth(int64_t{0}, mi_res);
    const auto body_fmask = al_nth(int64_t{1}, mi_res);
    const auto cs_acc1 = al_nth(int64_t{2}, mi_res);
    const auto sc1 = al_nth(int64_t{3}, mi_res);
    const auto tm = xa_air_blk_term(blk);
    const auto tm_op = xa_be_a64_op_str(xa_air_term_op(tm));
    const auto tm_args = xa_air_term_args(tm);
    const auto tc0 = al_if((al_len(tm_op) > int64_t{0}), [&]() { return al_at_c<0>(tm_op); }, [&]() { return int64_t{0}; });
    const auto tcall_p = al_and((tc0 == int64_t{116}), [&]() -> AlVal { return xa_air_v_tailcall_op_p(tm_op); });
    const auto clo_tcall_p = al_and(tcall_p, [&]() -> AlVal { return al_equal(tm_op, "tailcall.clo"); });
    const auto ret_p = ((tc0 == int64_t{114}) && al_equal(tm_op, "ret"));
    const auto cret_p = ((tc0 == int64_t{104}) && al_equal(tm_op, "h.catch-ret"));
    const auto user_trap_p = ((tc0 == int64_t{116}) &&
      al_equal(tm_op, "trap") &&
      al_is_pair(tm_args) &&
      al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(al_head(tm_args))), "user"));
    const auto var_trt_p = al_and(
      tcall_p,
      [&]() -> AlVal {
        return (al_equal(tm_op, "tailcall.rt") &&
          al_is_pair(tm_args) &&
          xa_be_a64_rt_variadic_p(xa_air_v_callee_name(tm_args)));
      }
    );
    const auto tm_fixed_call_p = al_and(
      al_or(ret_p, [&]() -> AlVal { return tcall_p; }),
      [&]() -> AlVal {
        return ((!al_truthy(clo_tcall_p)) && (!al_truthy(var_trt_p)));
      }
    );
    const auto tm_uses = [&]() -> AlVal {
      if (al_truthy(tm_fixed_call_p)) {
        const auto tm_ucfg = xa_be_a64_mir_mk_use_cfg(
          tm_op,
          target,
          true,
          ret_p,
          xa_air_int_term_layout(tm, tm_op, al_at_c<11>(menv), target)
        );
        return xa_be_a64_mir_add_uses_raw(
          tm_args,
          int64_t{0},
          vmap,
          vrep_m,
          tm_ucfg,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      } else {
        return xa_be_a64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, nullptr);
      }
    }();
    const auto tm_flags = ((al_truthy(tcall_p) ? int64_t{2} : int64_t{0}) | [&]() -> AlVal {
      if (al_truthy(clo_tcall_p) ||
        al_truthy(var_trt_p) ||
        al_truthy(cret_p) ||
        al_truthy(user_trap_p)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }());
    const auto tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, nullptr, nullptr, tm_flags);
    const auto minsts = al_reverse(al_cons(tm_minst, minsts_rev));
    const auto all_fmask = (body_fmask | tm_flags);
    const auto hcase_refs = [&]() -> AlVal {
      if ((body_fmask & int64_t{512}) == int64_t{0}) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_air_ra_bridge_hcase_refs_insts(
          insts,
          int64_t{0},
          ni,
          bmap,
          bpvids,
          vmap,
          nullptr,
          nullptr
        );
      }
    }();
    const auto has_cfg_p = (((tc0 == int64_t{98}) && al_equal(tm_op, "br")) ||
      ((tc0 == int64_t{106}) && al_equal(tm_op, "jump")) ||
      ((tc0 == int64_t{115}) && al_equal(tm_op, "switch")));
    const auto trefs = al_if(al_truthy(has_cfg_p), [&]() { return xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, nullptr, nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto abn_succs = al_get(abn_edges_m, i);
    const auto norm_succs = xa_air_ra_iset_from_list(al_if(al_is_null(al_head(hcase_refs)), [&]() { return al_head(trefs); }, [&]() { return xa_append_fast(al_head(hcase_refs), al_head(trefs)); }));
    const auto succs = al_if(al_is_null(abn_succs), [&]() { return norm_succs; }, [&]() { return xa_air_ra_iset_union(abn_succs, norm_succs); });
    const auto ecs = al_if(al_is_null(al_tail(hcase_refs)), [&]() { return al_tail(trefs); }, [&]() { return xa_append_fast(al_tail(hcase_refs), al_tail(trefs)); });
    const auto ce_targets = al_if((!((body_fmask & int64_t{64}) == int64_t{0})), [&]() { return xa_air_ra_bridge_catch_enters_insts(insts, int64_t{0}, ni, bmap, nullptr); }, [&]() { return nullptr; });
    const auto blk_catch = al_or(
      handler_p,
      [&]() -> AlVal {
        return al_or((!((all_fmask & int64_t{192}) == int64_t{0})), [&]() -> AlVal { return cret_p; });
      }
    );
    const auto blk_sp = al_or(blk_catch, [&]() -> AlVal { return (!((all_fmask & int64_t{1}) == int64_t{0})); });
    const auto is_sw = ((tc0 == int64_t{115}) && al_equal(tm_op, "switch"));
    const auto bf1 = (bflags | ((al_truthy(blk_sp) ? int64_t{1} : int64_t{0}) | ((al_truthy(blk_catch) ? int64_t{2} : int64_t{0}) | (al_truthy(is_sw) ? int64_t{4} : int64_t{0}))));
    const auto sc2 = [&]() -> AlVal {
      if (al_truthy(tcall_p)) {
        if (al_equal(tm_op, "tailcall") || al_equal(tm_op, "tailcall.u")) {
          const auto flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(tm_args), fn_lbl_map);
          return al_list(
            al_nth(int64_t{0}, sc1),
            al_nth(int64_t{1}, sc1),
            al_nth(int64_t{2}, sc1),
            xa_be_a64_call_use_put(
              al_nth(int64_t{3}, sc1),
              flbl,
              xa_be_a64_args_gpr_mask(al_tail(tm_args), valtbl)
            )
          );
        } else if (al_truthy(clo_tcall_p)) {
          const auto tneed = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(tm_args), int64_t{1}));
          return al_list(
            xa_be_a64_max2(al_nth(int64_t{0}, sc1), tneed),
            true,
            al_nth(int64_t{2}, sc1),
            xa_be_a64_call_use_put(al_nth(int64_t{3}, sc1), "rt_call_clo", int64_t{7})
          );
        } else if (al_equal(tm_op, "tailcall.rt")) {
          const auto rt_name = xa_air_v_callee_name(tm_args);
          const auto tneed = al_if(al_truthy(var_trt_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(tm_args), int64_t{1})); }, [&]() { return int64_t{0}; });
          const auto cm2 = [&]() -> AlVal {
            if (al_is_str(rt_name)) {
              return xa_be_a64_call_use_put(
                al_nth(int64_t{3}, sc1),
                rt_name,
                al_if(al_truthy(var_trt_p), [&]() { return int64_t{3}; }, [&]() { return xa_be_a64_args_gpr_mask(al_tail(tm_args), valtbl); })
              );
            } else {
              return al_nth(int64_t{3}, sc1);
            }
          }();
          return al_list(
            xa_be_a64_max2(al_nth(int64_t{0}, sc1), tneed),
            true,
            al_nth(int64_t{2}, sc1),
            cm2
          );
        } else {
          return sc1;
        }
      } else if (al_truthy(user_trap_p)) {
        const auto tneed = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(tm_args), int64_t{1}));
        return al_list(
          xa_be_a64_max2(al_nth(int64_t{0}, sc1), tneed),
          true,
          al_nth(int64_t{2}, sc1),
          xa_be_a64_call_use_put(al_nth(int64_t{3}, sc1), "rt_b_error", int64_t{3})
        );
      } else if (al_truthy(cret_p)) {
        return al_list(
          al_nth(int64_t{0}, sc1),
          true,
          al_nth(int64_t{2}, sc1),
          xa_be_a64_call_use_put(al_nth(int64_t{3}, sc1), "rt_arena_unwind_to", int64_t{3})
        );
      } else {
        return sc1;
      }
    }();
    const auto mblk = [&]() -> AlVal {
      if (al_is_null(abn_succs)) {
        return xa_air_ra_mk_mblk_hc(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets
        );
      } else {
        return xa_air_ra_mk_mblk_hca(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets,
          norm_succs
        );
      }
    }();
    return xa_be_a64_mir_blocks_loop_scan(
      al_fx_add(i, int64_t{1}),
      n,
      menv,
      al_cons(mblk, blk_acc),
      bf1,
      cs_acc1,
      sc2
    );
  }
}

/// Build AArch64 MIR together with fused frame scan `(max-stage has-call has-sw has-fp)` and `call-use-m` in one pass.
[[nodiscard]] AlVal xa_be_a64_build_mir_with_scan(auto air_fn, auto target, auto fn_lbl_map) {
  return xa_be_a64_build_mir_with_scan_nhr(air_fn, target, fn_lbl_map, nullptr);
}

/// `xa-be-a64-build-mir-with-scan` with an NHR callee map `nhr-m`: direct calls to its members are not GC safepoints.
[[nodiscard]] AlVal xa_be_a64_build_mir_with_scan_nhr(auto air_fn, auto target, auto fn_lbl_map, auto nhr_m) {
  return xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, true);
}

/// `xa-be-a64-build-mir-with-scan-nhr` whose cold-block calls become cold safepoints only when the compile mode admits
/// them (`csp-on`, xa-be-a64-csp-mode-ok-p) and the function passes xa-be-a64-cold-csp-ok-p.
[[nodiscard]] AlVal xa_be_a64_build_mir_with_scan_nhr_csp(auto air_fn, auto target, auto fn_lbl_map, auto nhr_m, auto csp_on) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nblks = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto vars = xa_air_v_ordered_vars(air_fn);
  const auto vr = xa_air_ra_bridge_vregs_v(vars, valtbl);
  const auto vmap = al_nth(int64_t{0}, vr);
  const auto vrep_m = al_nth(int64_t{1}, vr);
  const auto vregs = al_nth(int64_t{2}, vr);
  const auto bmap = xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nblks, AlMap{});
  const auto bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, int64_t{0}, nblks, vmap, nullptr);
  const auto abn_edges_m = [&]() -> AlVal {
    if ((nblks == int64_t{0}) ||
      (!(al_truthy(xa_be_a64_any_handler_blk_p(blocks, int64_t{0}, nblks))))) {
      return AlMap{};
    } else {
      return xa_air_ra_bridge_catch_wl(
        xa_air_ra_q_push(int64_t{0}, al_cons(nullptr, nullptr)),
        al_put(AlMap{}, int64_t{0}, true),
        blocks,
        bmap,
        al_put(AlMap{}, int64_t{0}, nullptr),
        AlMap{}
      );
    }
  }();
  const auto all_caller_clobs = xa_air_ra_tgt_all_caller(target);
  const auto mir_vrep_m = al_if(al_truthy(xa_be_a64_vregs_has_fp_p(vregs, int64_t{0}, al_len(vregs))), [&]() { return vrep_m; }, [&]() { return nullptr; });
  const auto menv = std::vector<AlVal>{
    blocks,
    bmap,
    bpvids,
    vmap,
    mir_vrep_m,
    abn_edges_m,
    target,
    all_caller_clobs,
    valtbl,
    fn_lbl_map,
    nhr_m,
    xa_air_int_fn_layout(air_fn, target),
    al_and(csp_on, [&]() -> AlVal { return xa_be_a64_cold_csp_ok_p(air_fn); }),
  };
  const auto bres = xa_be_a64_mir_blocks_loop_scan(
    int64_t{0},
    nblks,
    menv,
    nullptr,
    int64_t{0},
    nullptr,
    al_list(int64_t{0}, nullptr, nullptr, AlMap{})
  );
  return al_list(
    xa_air_ra_mk_mfn(
      xa_air_fn_name(air_fn),
      vregs,
      al_nth(int64_t{0}, bres),
      al_nth(int64_t{1}, bres),
      al_nth(int64_t{2}, bres),
      xa_air_fn_attrs(air_fn)
    ),
    vmap,
    vrep_m,
    bmap,
    al_nth(int64_t{3}, bres),
    al_nth(int64_t{4}, bres),
    al_nth(int64_t{5}, bres)
  );
}

/// Build the AArch64 MIR function, vreg/block maps, representation map, and closure-self vregs for RA.
[[nodiscard]] AlVal xa_be_a64_build_mir(auto air_fn, auto target) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nblks = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto vars = xa_air_v_ordered_vars(air_fn);
  const auto vr = xa_air_ra_bridge_vregs_v(vars, valtbl);
  const auto vmap = al_nth(int64_t{0}, vr);
  const auto vrep_m = al_nth(int64_t{1}, vr);
  const auto vregs = al_nth(int64_t{2}, vr);
  const auto bmap = xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nblks, AlMap{});
  const auto bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, int64_t{0}, nblks, vmap, nullptr);
  const auto abn_edges_m = [&]() -> AlVal {
    if ((nblks == int64_t{0}) ||
      (!(al_truthy(xa_be_a64_any_handler_blk_p(blocks, int64_t{0}, nblks))))) {
      return AlMap{};
    } else {
      return xa_air_ra_bridge_catch_wl(
        xa_air_ra_q_push(int64_t{0}, al_cons(nullptr, nullptr)),
        al_put(AlMap{}, int64_t{0}, true),
        blocks,
        bmap,
        al_put(AlMap{}, int64_t{0}, nullptr),
        AlMap{}
      );
    }
  }();
  const auto all_caller_clobs = xa_air_ra_tgt_all_caller(target);
  const auto mir_vrep_m = al_if(al_truthy(xa_be_a64_vregs_has_fp_p(vregs, int64_t{0}, al_len(vregs))), [&]() { return vrep_m; }, [&]() { return nullptr; });
  const auto bres = xa_be_a64_mir_blocks_loop_cs(
    blocks,
    int64_t{0},
    nblks,
    bmap,
    bpvids,
    vmap,
    mir_vrep_m,
    abn_edges_m,
    target,
    all_caller_clobs,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    xa_air_int_fn_layout(air_fn, target)
  );
  return al_list(
    xa_air_ra_mk_mfn(
      xa_air_fn_name(air_fn),
      vregs,
      al_nth(int64_t{0}, bres),
      al_nth(int64_t{1}, bres),
      al_nth(int64_t{2}, bres),
      xa_air_fn_attrs(air_fn)
    ),
    vmap,
    vrep_m,
    bmap,
    al_nth(int64_t{3}, bres)
  );
}

/// Lower one AIR `c` instruction (`call`, `call.u`, `call.rt`, `call.ext*`, `call.clo`). A cold-safepoint call (MIR flag
/// 256, bound to its RA save plan by xa-be-a64-csp-call-sites) is wrapped inline on the main stream: saves before the
/// argument staging, then the ordinary call and result capture, then reloads and the GC save-slot nil scrub.
[[nodiscard]] AlVal xa_be_a64_lower_inst_op_c(auto ins, auto ctx, auto st, auto opstr, auto args, auto dsts, auto valtbl) {
  const auto saves = xa_be_a64_csp_site_saves(xa_be_a64_fr_csp_call_sites(al_at_c<4>(ctx)), ins);
  if (al_is_null(saves)) {
    return xa_be_a64_lower_call_core(ins, ctx, st, opstr, args, dsts, valtbl);
  } else {
    const auto fr = al_at_c<4>(ctx);
    const auto st1 = al_list(
      xa_be_a64_emit_csp_saves_cold_onto(saves, fr, al_nth(int64_t{0}, st)),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st)
    );
    const auto st2 = xa_be_a64_lower_call_core(ins, ctx, st1, opstr, args, dsts, valtbl);
    const auto h1 = xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, al_nth(int64_t{0}, st2));
    return al_list(
      xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, nullptr, h1),
      al_nth(int64_t{1}, st2),
      al_nth(int64_t{2}, st2)
    );
  }
}

/// Ordinary lowering of one AIR `c` instruction; direct calls stage arguments and receive results only through the
/// B-owned xa-be-a64-call-stage-args / xa-be-a64-call-recv protocol helpers.
[[nodiscard]] AlVal xa_be_a64_lower_call_core(auto ins, auto ctx, auto st, auto opstr, auto args, auto dsts, auto valtbl) {
  const auto fn_lbl_map = al_at_c<0>(ctx);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
    const auto cname = xa_air_v_callee_name(args);
    const auto flbl = xa_be_a64_fn_lbl(cname, fn_lbl_map);
    const auto use_cnt_m = al_at_c<8>(ctx);
    const auto st0 = al_if(al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, nullptr)), [&]() { return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st); }, [&]() { return st; });
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_call_stage_args(ins, args, valtbl, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("bl"), flbl), _x_th_2);
    }();
    return xa_be_a64_call_recv(ins, dsts, loc_map, vmap, fr, use_cnt_m, st1);
  } else if (al_equal(opstr, "call.rt")) {
    return xa_be_a64_emit_call_rt_ex(
      dsts,
      args,
      loc_map,
      vmap,
      fr,
      valtbl,
      data_map,
      al_at_c<8>(ctx),
      st
    );
  } else if (al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw")) {
    const auto cmod_c = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
    const auto td = al_if(al_is_null(cmod_c), [&]() { return nullptr; }, [&]() { return xa_cmod_target_desc(cmod_c); });
    return xa_be_a64_emit_call_ext(
      al_equal(opstr, "call.ext.raw"),
      dsts,
      args,
      loc_map,
      vmap,
      fr,
      valtbl,
      data_map,
      cmod_c,
      td,
      st
    );
  } else if (al_equal(opstr, "call.clo")) {
    return xa_be_a64_emit_call_clo_ex(
      dsts,
      args,
      loc_map,
      vmap,
      fr,
      valtbl,
      data_map,
      al_at_c<8>(ctx),
      st
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_a64: ", opstr)));
  }
}

/// True for an AIR opcode string A1 may turn into a cold safepoint call.
[[nodiscard]] AlVal xa_be_a64_csp_call_op_p(auto op) {
  return (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"));
}

/// True when instructions [i, n) open no catch or arena region (`h.catch.enter`, `h.arena.enter`, `h.arena.exit`).
[[nodiscard]] AlVal xa_be_a64_csp_insts_ok_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_be_a64_op_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)));
    return (al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit"));
  }())) {
    return nullptr;
  } else {
    return xa_be_a64_csp_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when blocks [i, n) hold no `handler` block and no catch or arena region.
[[nodiscard]] AlVal xa_be_a64_csp_blks_ok_p(auto blocks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ba = xa_air_blk_attrs(xa_air_v_blk_at(blocks, i));
    return al_and(al_is_pair(ba), [&]() -> AlVal { return xa_air_v_has_attr_p(ba, "handler"); });
  }())) {
    return nullptr;
  } else if (!(al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    return xa_be_a64_csp_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts));
  }()))) {
    return nullptr;
  } else {
    return xa_be_a64_csp_blks_ok_p(blocks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Count the instructions of blocks [i, n) that are `eq` to `ins` (shared instruction objects bind ambiguously).
[[nodiscard]] AlVal xa_be_a64_csp_count_eq(auto blocks, auto i, auto n, auto ins, auto k) {
  if (i >= n) {
    return k;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    return xa_be_a64_csp_count_eq(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      ins,
      xa_be_a64_csp_count_eq_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), ins, k)
    );
  }
}

/// Count the instructions of insts[i, n) that are `eq` to `ins`, added to `k`.
[[nodiscard]] AlVal xa_be_a64_csp_count_eq_insts(auto insts, auto i, auto n, auto ins, auto k) {
  if (i >= n) {
    return k;
  } else if (al_eq(xa_air_v_inst_at(insts, i), ins)) {
    return xa_be_a64_csp_count_eq_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ins,
      al_fx_add(k, int64_t{1})
    );
  } else {
    return xa_be_a64_csp_count_eq_insts(insts, al_fx_add(i, int64_t{1}), n, ins, k);
  }
}

/// True when no candidate call in insts[i, n) (a cold block's instructions) is an instruction object shared with another
/// position of `blocks`; the emitter binds a call to its save plan by object identity, so sharing turns conversion off.
[[nodiscard]] AlVal xa_be_a64_csp_cold_unshared_p(auto insts, auto i, auto n, auto blocks, auto nb) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = xa_air_v_inst_at(insts, i);
    return al_and(
      xa_be_a64_csp_call_op_p(xa_be_a64_op_str(xa_air_inst_op(ins))),
      [&]() -> AlVal {
        return (xa_be_a64_csp_count_eq(blocks, int64_t{0}, nb, ins, int64_t{0}) > int64_t{1});
      }
    );
  }())) {
    return nullptr;
  } else {
    return xa_be_a64_csp_cold_unshared_p(insts, al_fx_add(i, int64_t{1}), n, blocks, nb);
  }
}

/// True when every cold block of [i, n) satisfies xa-be-a64-csp-cold-unshared-p.
[[nodiscard]] AlVal xa_be_a64_csp_blks_unshared_p(auto blocks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto blk = xa_air_v_blk_at(blocks, i);
    return al_and(
      al_is_pair(xa_air_blk_attrs(blk)),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
          [&]() -> AlVal {
            return (!(al_truthy(xa_be_a64_csp_cold_unshared_p(
              xa_air_blk_insts(blk),
              int64_t{0},
              xa_air_v_ninsts(xa_air_blk_insts(blk)),
              blocks,
              n
            ))));
          }
        );
      }
    );
  }())) {
    return nullptr;
  } else {
    return xa_be_a64_csp_blks_unshared_p(blocks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Function-level gate of A1 cold-safepoint calls: no handler, catch or arena region, no ISR or preemptive-ACR attribute,
/// and no cold candidate call sharing its instruction object with another position.
[[nodiscard]] AlVal xa_be_a64_cold_csp_ok_p(auto air_fn) {
  const auto attrs = xa_air_fn_attrs(air_fn);
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nb = xa_air_v_nblks(blocks);
  return al_and(
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "isr")))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "acr-preempt")))),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_csp_blks_ok_p(blocks, int64_t{0}, nb),
            [&]() -> AlVal {
              return xa_be_a64_csp_blks_unshared_p(blocks, int64_t{0}, nb);
            }
          );
        }
      );
    }
  );
}

/// Compile-mode gate of A1 cold-safepoint calls: off for the O(N) fast allocator and sandboxed compiles (`fast-ra-p`,
/// the sandbox flag) and for every ACR compile (preemptive by its cflags, cooperative by the ACR builtin closure labels
/// xa-acr-rt-bclo-fn-lbls adds to its function label map), whose cold calls stay ordinary calls.
[[nodiscard]] AlVal xa_be_a64_csp_mode_ok_p(auto cmod, auto fast_ra_p, auto fn_lbl_map) {
  return (!(al_truthy(fast_ra_p) ||
    al_truthy(xa_cmod_sandbox_p(cmod)) ||
    al_truthy(xa_cmod_acr_preempt_p(cmod)) ||
    ((!al_is_null(fn_lbl_map)) &&
      (!al_is_int(fn_lbl_map)) &&
      (!(al_is_null(al_get(fn_lbl_map, "__acr_b_self")))))));
}

/// Turn the MIR of a `call`, `call.u` or `call.rt` in a cold block into a cold safepoint (flag 256, no clobbers) when its
/// safepoint bit `1` survived NHR demotion and its call bit `2` is set; every other instruction is returned unchanged.
[[nodiscard]] AlVal xa_be_a64_mir_cold_call(auto op, auto mi) {
  const auto fl = xa_air_ra_minst_flags(mi);
  if (((fl & int64_t{259}) == int64_t{3}) && al_truthy(xa_be_a64_csp_call_op_p(op))) {
    return xa_air_ra_mk_minst(
      al_at_c<0>(mi),
      al_at_c<1>(mi),
      al_at_c<2>(mi),
      nullptr,
      (fl | int64_t{256})
    );
  } else {
    return mi;
  }
}

/// Save entries bound to the AIR call object `ins` in the frame's cold-safepoint call sites, or nil.
[[nodiscard]] AlVal xa_be_a64_csp_site_saves(auto sites, auto ins) {
  if (al_is_null(sites)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(sites)), ins)) {
    return al_tail(al_head(sites));
  } else {
    return xa_be_a64_csp_site_saves(al_tail(sites), ins);
  }
}

/// Walk insts[i, n) of one block starting at linear position `bstart`: `(sites . bound)` with each call whose position
/// `bstart + 2*(i+1)` holds a plan entry in `pm` consed onto `sites`, and every bound position (call or `l.alloc`)
/// counted in `bound`.
[[nodiscard]] AlVal xa_be_a64_csp_sites_insts(auto insts, auto i, auto n, auto bstart, auto pm, auto sites, auto bound) {
  if (i >= n) {
    return al_cons(sites, bound);
  } else {
    const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto saves = al_get(pm, ipos);
    if (al_is_null(saves)) {
      return xa_be_a64_csp_sites_insts(insts, al_fx_add(i, int64_t{1}), n, bstart, pm, sites, bound);
    } else {
      const auto ins = xa_air_v_inst_at(insts, i);
      const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
      if (al_truthy(xa_be_a64_csp_call_op_p(op))) {
        return xa_be_a64_csp_sites_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bstart,
          pm,
          al_cons(al_cons(ins, saves), sites),
          al_fx_add(bound, int64_t{1})
        );
      } else if (al_equal(op, "l.alloc")) {
        return xa_be_a64_csp_sites_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bstart,
          pm,
          sites,
          al_fx_add(bound, int64_t{1})
        );
      } else {
        return xa_be_a64_csp_sites_insts(insts, al_fx_add(i, int64_t{1}), n, bstart, pm, sites, bound);
      }
    }
  }
}

/// Walk blocks [i, n) with xa-be-a64-csp-sites-insts using the RA block spans `spans`.
[[nodiscard]] AlVal xa_be_a64_csp_sites_blks(auto blocks, auto i, auto n, auto spans, auto pm, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto bs = al_get(spans, i);
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    return xa_be_a64_csp_sites_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      spans,
      pm,
      [&]() -> AlVal {
        if (al_is_null(bs)) {
          return acc;
        } else {
          return xa_be_a64_csp_sites_insts(
            insts,
            int64_t{0},
            xa_air_v_ninsts(insts),
            al_head(bs),
            pm,
            al_head(acc),
            al_tail(acc)
          );
        }
      }()
    );
  }
}

/// Bind every cold-safepoint call of `air-fn` to its RA save entries: `((ins . saves) ...)`, nil without a save plan.
/// Fails the compile when a plan position names no `l.alloc` and no A1 call, so a plan can never be silently dropped.
[[nodiscard]] AlVal xa_be_a64_csp_call_sites(auto air_fn, auto ra_res) {
  const auto plan = xa_air_ra_res_save_plan(ra_res);
  if (al_is_null(plan)) {
    return nullptr;
  } else {
    const auto pm = xa_be_a64_save_plan_map(plan, AlMap{});
    const auto blocks = xa_air_fn_blocks(air_fn);
    const auto r = xa_be_a64_csp_sites_blks(
      blocks,
      int64_t{0},
      xa_air_v_nblks(blocks),
      xa_air_ra_ivinfo_blk_spans(xa_air_ra_res_ivinfo(ra_res)),
      pm,
      al_cons(nullptr, int64_t{0})
    );
    if (al_tail(r) == al_len(pm)) {
      return al_head(r);
    } else {
      throw std::runtime_error(al_str(al_cat("A64 cold safepoint: save plan position bound to no l.alloc or call in ", xa_air_fn_name(air_fn))));
    }
  }
}

/// Collect all rodata pool labels referenced by `adr-lbl`/`adrp`/`add-lo12` in AArch64 MIR `insts`.
[[nodiscard]] AlVal xa_be_a64_t2_collect_ro_lbls(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto lbl = [&]() -> AlVal {
      if ((al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adrp"))) &&
        (xa_list_len(ins) >= int64_t{3}) &&
        al_is_str(al_nth(int64_t{2}, ins))) {
        return al_nth(int64_t{2}, ins);
      } else if (al_eq(op, al_sym("add-lo12")) &&
        (xa_list_len(ins) >= int64_t{4}) &&
        al_is_str(al_nth(int64_t{3}, ins))) {
        return al_nth(int64_t{3}, ins);
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_t2_collect_ro_lbls(
      al_tail(insts),
      al_if(al_is_str(lbl), [&]() { return al_put(acc, lbl, true); }, [&]() { return acc; })
    );
  }
}

/// Scan reversed `xcmdata` for immutable 8B AArch64 pool entries `(50) (0 lbl) (46 bits)` whose `lbl` is in `want`.
[[nodiscard]] AlVal xa_be_a64_t2_rodata_scan(auto xs, auto want, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto d0 = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_is_pair(d0) &&
      al_eq(al_head(d0), int64_t{46}) &&
      al_is_int(al_head(al_tail(d0))) &&
      al_is_pair(r1) &&
      al_is_pair(al_head(r1)) &&
      al_eq(al_head(al_head(r1)), int64_t{0}) &&
      al_is_str(al_head(al_tail(al_head(r1)))) &&
      al_has(want, al_head(al_tail(al_head(r1)))) &&
      (!(al_has(seen, al_head(al_tail(al_head(r1)))))) &&
      al_is_pair(al_tail(r1)) &&
      al_equal(al_head(al_tail(r1)), sexp(int64_t{50}))) {
      const auto lbl = al_head(al_tail(al_head(r1)));
      const auto bits = al_head(al_tail(d0));
      const auto row = al_cat(" (", al_cat(xa_ir_sexp_esc(lbl), al_cat(" ", al_cat(al_str(bits), ")"))));
      return xa_be_a64_t2_rodata_scan(al_tail(r1), want, al_put(seen, lbl, true), al_cat(row, acc));
    } else {
      return xa_be_a64_t2_rodata_scan(r1, want, seen, acc);
    }
  }
}

/// Format optional ` (rodata (LBL BITS) ...)` evidence section for AArch64 rodata constants referenced in `ir-list`.
[[nodiscard]] AlVal xa_be_a64_t2_fmt_rodata(auto ir_list, auto xcmdata) {
  if (al_is_null(xcmdata)) {
    return "";
  } else {
    const auto want = xa_be_a64_t2_collect_ro_lbls(ir_list, AlMap{});
    if (al_len(want) == int64_t{0}) {
      return "";
    } else {
      const auto rows = xa_be_a64_t2_rodata_scan(xcmdata, want, AlMap{}, "");
      if (al_equal(rows, "")) {
        return "";
      } else {
        return al_cat(" (rodata", al_cat(rows, ")"));
      }
    }
  }
}

/// Root symbol of AArch64 MIR dumps: the versioned `xa-air-a64-mir-dump-v2` whose entries carry mandatory evidence.
[[nodiscard]] AlVal xa_be_a64_mir_dump_root() {
  return "xa-air-a64-mir-dump-v2";
}

/// Text appended to one AArch64 dump entry for AIR function `afn`, MIR `ir-list` and `xcmdata`: combines the `csp-v1`
/// section with xa-be-a64-tier2-dump-ev and optional `(rodata ...)` for Tier-2 out-slot pool constants.
[[nodiscard]] AlVal xa_be_a64_mir_dump_ev_data(auto afn, auto ir_list, auto xcmdata) {
  const auto t2 = al_if(al_is_null(afn), [&]() { return ""; }, [&]() { return xa_be_a64_tier2_dump_ev(afn, ir_list); });
  const auto csp = xa_be_a64_csp_ev_text(xa_air_list_to_vec(ir_list));
  const auto ro = al_if(((!(al_equal(t2, ""))) && (xa_be_a64_tier2_out_bytes(afn) > int64_t{0})), [&]() { return xa_be_a64_t2_fmt_rodata(ir_list, xcmdata); }, [&]() { return ""; });
  return al_cat(" (ev 1 ", al_cat(csp, al_if(al_equal(t2, ""), [&]() { return ")"; }, [&]() { return al_cat(" ", al_cat(t2, al_cat(ro, ")"))); })));
}

/// Text appended to one AArch64 dump entry for AIR function `afn` and its final MIR `ir-list` without rodata pool data.
[[nodiscard]] AlVal xa_be_a64_mir_dump_ev(auto afn, auto ir_list) {
  return xa_be_a64_mir_dump_ev_data(afn, ir_list, nullptr);
}

/// Header of a Typed Alien-S AArch64 MIR dump in `mode`: the versioned `-v2` root with no AIR-H and no AIR-L text (the
/// verified module `air-l` is a privileged Layer-0 module, which alien-ir-verify refuses to check as user AIR-L), so its
/// entries carry the AIR-free csp-v1 evidence (empty binding, no site).
[[nodiscard]] AlVal xa_be_a64_mir_dump_head(auto mode, [[maybe_unused]] auto air_h, [[maybe_unused]] auto air_l) {
  return al_cat("(xa-air-a64-mir-dump-v2 \"", al_cat(mode, "\" nil nil\n"));
}

/// True for a machine instruction that ends a straight-line run: a label, branch, call, return or trap.
[[nodiscard]] AlVal xa_be_a64_csp_ev_cut_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Noreturn routine set of the evidence (`bl` of one followed by `brk #0` is a `(rt trap)`): every `rt_err_*` except
/// returning `rt_err_i64_msg`, plus the bounds, divide, stack, fuel, capability, out-of-memory and fatal traps.
[[nodiscard]] AlVal xa_be_a64_csp_ev_noreturn_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(lbl, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return al_or(
            ((al_len(lbl) >= int64_t{7}) && al_string_eq_at(lbl, int64_t{0}, "rt_err_")),
            [&]() -> AlVal {
              return (al_equal(lbl, "rt_prim_oob") ||
                al_equal(lbl, "rt_prim_oob_val") ||
                al_equal(lbl, "rt_div_zero") ||
                al_equal(lbl, "rt_sb_stack_err") ||
                al_equal(lbl, "rt_sandbox_fuel_err") ||
                al_equal(lbl, "rt_sb_cap_err") ||
                al_equal(lbl, "rt_gc_oom") ||
                al_equal(lbl, "rt_fatal_str"));
            }
          );
        }
      );
    }
  );
}

/// Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k) of a prologue region (xzr is 0), or -1
/// when unknown; an `add`/`sub` into `r` forgets it.
[[nodiscard]] AlVal xa_be_a64_csp_ev_const(auto v, auto i, auto k, auto r, auto acc) {
  if (r == int64_t{31}) {
    return int64_t{0};
  } else if (i >= k) {
    return acc;
  } else {
    const auto ins = al_at(v, i);
    return xa_be_a64_csp_ev_const(
      v,
      al_fx_add(i, int64_t{1}),
      k,
      r,
      [&]() -> AlVal {
        if (al_eq(al_head(ins), al_sym("movz")) && al_equal(al_nth(int64_t{1}, ins), r)) {
          return al_shl(al_nth(int64_t{2}, ins), al_fx_mul(int64_t{16}, al_nth(int64_t{3}, ins)));
        } else if (al_eq(al_head(ins), al_sym("movk")) &&
          al_equal(al_nth(int64_t{1}, ins), r) &&
          (acc >= int64_t{0})) {
          return (al_fx_sub(acc, (acc & al_shl(int64_t{65535}, al_fx_mul(int64_t{16}, al_nth(int64_t{3}, ins))))) | al_shl(al_nth(int64_t{2}, ins), al_fx_mul(int64_t{16}, al_nth(int64_t{3}, ins))));
        } else if ((al_eq(al_head(ins), al_sym("add-i")) ||
            al_eq(al_head(ins), al_sym("sub-i")) ||
            al_eq(al_head(ins), al_sym("sub-i12"))) &&
          al_equal(al_nth(int64_t{1}, ins), r)) {
          return int64_t{-1};
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Index of the first `(stp-pre 29 30 31 -2)` frame push in v[i, n), or -1.
[[nodiscard]] AlVal xa_be_a64_csp_ev_push(auto v, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(al_at(v, i), sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
    return i;
  } else {
    return xa_be_a64_csp_ev_push(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// `(base lo . hi)` byte span of a store (stur/str x/d/w/h/b/s/q, stp-off, stp-d-off, stp-q-off), else nil.
[[nodiscard]] AlVal xa_be_a64_csp_ev_st_span(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), al_fx_add(al_nth(int64_t{3}, ins), int64_t{8})));
  } else if (al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), al_fx_add(al_nth(int64_t{3}, ins), int64_t{4})));
  } else if (al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), al_fx_add(al_nth(int64_t{3}, ins), int64_t{2})));
  } else if (al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), al_fx_add(al_nth(int64_t{3}, ins), int64_t{1})));
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), al_fx_add(al_nth(int64_t{3}, ins), int64_t{16})));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off"))) {
    return al_cons(al_nth(int64_t{3}, ins), al_cons(al_fx_mul(int64_t{8}, al_nth(int64_t{4}, ins)), al_fx_add(al_fx_mul(int64_t{8}, al_nth(int64_t{4}, ins)), int64_t{16})));
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return al_cons(al_nth(int64_t{3}, ins), al_cons(al_fx_mul(int64_t{16}, al_nth(int64_t{4}, ins)), al_fx_add(al_fx_mul(int64_t{16}, al_nth(int64_t{4}, ins)), int64_t{32})));
  } else {
    return nullptr;
  }
}

/// Association pair of key `k` in alist `xs`, or nil.
[[nodiscard]] AlVal xa_be_a64_csp_ev_assq(auto k, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(xs)), k)) {
    return al_head(xs);
  } else {
    return xa_be_a64_csp_ev_assq(k, al_tail(xs));
  }
}

/// `(lo . hi)` x29-relative span of store `ins` under the x29-derived address registers `xb`, or nil.
[[nodiscard]] AlVal xa_be_a64_csp_ev_fspan(auto ins, auto xb) {
  const auto sp = xa_be_a64_csp_ev_st_span(ins);
  const auto base = al_if(al_is_pair(sp), [&]() { return al_head(sp); }, [&]() { return int64_t{-1}; });
  const auto hit = xa_be_a64_csp_ev_assq(base, xb);
  const auto adj = [&]() -> AlVal {
    if (al_equal(base, int64_t{29})) {
      return int64_t{0};
    } else if (al_is_pair(hit)) {
      return al_tail(hit);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(adj)) {
    return nullptr;
  } else {
    return al_cons(al_fx_add(adj, al_head(al_tail(sp))), al_fx_add(adj, al_tail(al_tail(sp))));
  }
}

/// `xb` without the entries of register `r` (order kept).
[[nodiscard]] AlVal xa_be_a64_csp_ev_xb_drop(auto r, auto xb) {
  return xa_be_a64_csp_ev_xb_drop_acc(r, xb, nullptr);
}

/// Tail loop of xa-be-a64-csp-ev-xb-drop accumulating the kept entries in reverse on `acc`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_xb_drop_acc(auto r, auto xb, auto acc) {
  if (al_is_null(xb)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(xb)), r)) {
    return xa_be_a64_csp_ev_xb_drop_acc(r, al_tail(xb), acc);
  } else {
    return xa_be_a64_csp_ev_xb_drop_acc(r, al_tail(xb), al_cons(al_head(xb), acc));
  }
}

/// `xb` after a prologue-region instruction: `add-i`/`sub-i`/`add-i12`/`sub-i12 x16|x17, base, #imm` from x29 or a
/// recorded x16/x17 frame address record a frame address (`i12` forms shifted by 12); any other write of x16/x17
/// forgets one. alien-ir-verify tracks the same addresses.
[[nodiscard]] AlVal xa_be_a64_csp_ev_xb_step(auto ins, auto xb) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto sc = ((al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("sub-i12"))) ? int64_t{4096} : int64_t{1});
  const auto b = [&]() -> AlVal {
    if (!(al_is_int(al_nth(int64_t{2}, ins)))) {
      return nullptr;
    } else if (al_nth(int64_t{2}, ins) == int64_t{29}) {
      return int64_t{0};
    } else {
      const auto h = xa_be_a64_csp_ev_assq(al_nth(int64_t{2}, ins), xb);
      if (al_is_pair(h)) {
        return al_tail(h);
      } else {
        return nullptr;
      }
    }
  }();
  if (!(al_equal(d, int64_t{16}) || al_equal(d, int64_t{17}))) {
    return xb;
  } else if ((!al_is_null(b)) && (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12")))) {
    return al_cons(al_cons(d, al_fx_add(b, al_fx_mul(sc, al_nth(int64_t{3}, ins)))), xa_be_a64_csp_ev_xb_drop(d, xb));
  } else if ((!al_is_null(b)) && (al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12")))) {
    return al_cons(al_cons(d, al_fx_sub(b, al_fx_mul(sc, al_nth(int64_t{3}, ins)))), xa_be_a64_csp_ev_xb_drop(d, xb));
  } else if (al_is_pair(xa_be_a64_csp_ev_st_span(ins))) {
    return xb;
  } else {
    return xa_be_a64_csp_ev_xb_drop(d, xb);
  }
}

/// True when vector register `r` holds a nil vector at `j`: its last `v-dup-gpr` in v(p, j] reads a GPR holding 7.
[[nodiscard]] AlVal xa_be_a64_csp_ev_vnil_p(auto v, auto p, auto j, auto r) {
  if (j <= p) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_at(v, j);
    return (al_eq(al_head(ins), al_sym("v-dup-gpr")) && al_equal(al_nth(int64_t{2}, ins), r));
  }())) {
    return (xa_be_a64_csp_ev_const(
      v,
      al_fx_add(p, int64_t{1}),
      j,
      al_nth(int64_t{3}, al_at(v, j)),
      int64_t{-1}
    ) == int64_t{7});
  } else {
    return xa_be_a64_csp_ev_vnil_p(v, p, al_fx_sub(j, int64_t{1}), r);
  }
}

/// True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
/// `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
[[nodiscard]] AlVal xa_be_a64_csp_ev_pro_src_ok(auto v, auto p, auto i, auto r, auto woff) {
  if (!al_is_int(r)) {
    return nullptr;
  } else if ((r == int64_t{31}) || ((r >= int64_t{19}) && (r <= int64_t{25}))) {
    return true;
  } else if ((r == int64_t{16}) || (r == int64_t{17})) {
    const auto c = xa_be_a64_csp_ev_const(v, al_fx_add(p, int64_t{1}), i, r, int64_t{-1});
    if (al_equal(woff, int64_t{-8})) {
      return (c >= int64_t{0});
    } else {
      return (c == int64_t{7});
    }
  } else {
    return nullptr;
  }
}

/// True for a callee-saved FP register `d8..d15`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_fpsave_p(auto r) {
  return (al_is_int(r) && (r >= int64_t{8}) && (r <= int64_t{15}));
}

/// True for a non-store instruction of the frame-setup sequence: frame pointer and stack adjustments, `x16`/`x17`
/// constants and frame addresses, and the nil vector.
[[nodiscard]] AlVal xa_be_a64_csp_ev_pro_op_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    return al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}));
  } else if (al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12"))) {
    return ((al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{31})) ||
      ((al_equal(al_nth(int64_t{1}, ins), int64_t{16}) ||
          al_equal(al_nth(int64_t{1}, ins), int64_t{17})) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{29})));
  } else if (al_equal(xar_case_k, al_sym("add-i"))) {
    return ((al_equal(al_nth(int64_t{1}, ins), int64_t{16}) ||
        al_equal(al_nth(int64_t{1}, ins), int64_t{17})) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("sub-ext"))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}));
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk"))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{16}) ||
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}));
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return (al_equal(al_nth(int64_t{3}, ins), int64_t{16}) ||
      al_equal(al_nth(int64_t{3}, ins), int64_t{17}));
  } else {
    return nullptr;
  }
}

/// True for the instruction at `i` of the prologue region of the push at `p` (`xb`: x29-derived address registers): a
/// frame-setup operation (xa-be-a64-csp-ev-pro-op-p), a frame store of prologue sources (xa-be-a64-csp-ev-pro-src-ok,
/// `d8..d15`, nil vectors) or the uncounted `stp Rt, xzr, [x29, #-16]` raw save. alien-ir-verify recognizes the same
/// region.
[[nodiscard]] AlVal xa_be_a64_csp_ev_pro_p(auto v, auto p, auto i, auto xb) {
  const auto ins = al_at(v, i);
  const auto fs = xa_be_a64_csp_ev_fspan(ins, xb);
  const auto w0 = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
  const auto w1 = al_if(al_is_pair(fs), [&]() { return al_fx_add(al_head(fs), int64_t{8}); }, [&]() { return nullptr; });
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return xa_be_a64_csp_ev_pro_src_ok(v, p, i, al_nth(int64_t{1}, ins), w0);
      }
    );
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return al_or(
          (al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
            al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
            al_equal(al_nth(int64_t{4}, ins), int64_t{-2})),
          [&]() -> AlVal {
            return al_and(
              xa_be_a64_csp_ev_pro_src_ok(v, p, i, al_nth(int64_t{1}, ins), w0),
              [&]() -> AlVal {
                return xa_be_a64_csp_ev_pro_src_ok(v, p, i, al_nth(int64_t{2}, ins), w1);
              }
            );
          }
        );
      }
    );
  } else if (al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return xa_be_a64_csp_ev_fpsave_p(al_nth(int64_t{1}, ins));
      }
    );
  } else if (al_equal(xar_case_k, al_sym("stp-d-off"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return al_and(
          xa_be_a64_csp_ev_fpsave_p(al_nth(int64_t{1}, ins)),
          [&]() -> AlVal {
            return xa_be_a64_csp_ev_fpsave_p(al_nth(int64_t{2}, ins));
          }
        );
      }
    );
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return xa_be_a64_csp_ev_vnil_p(v, p, al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, ins));
      }
    );
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    return al_and(
      al_is_pair(fs),
      [&]() -> AlVal {
        return al_and(
          xa_be_a64_csp_ev_vnil_p(v, p, al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, ins)),
          [&]() -> AlVal {
            return xa_be_a64_csp_ev_vnil_p(v, p, al_fx_sub(i, int64_t{1}), al_nth(int64_t{2}, ins));
          }
        );
      }
    );
  } else {
    return xa_be_a64_csp_ev_pro_op_p(ins);
  }
}

/// First index at or after `i` outside the prologue region of the push at `p`, or n.
[[nodiscard]] AlVal xa_be_a64_csp_ev_pro_end(auto v, auto p, auto i, auto n, auto xb) {
  if (i >= n) {
    return n;
  } else if (al_truthy(xa_be_a64_csp_ev_pro_p(v, p, i, xb))) {
    return xa_be_a64_csp_ev_pro_end(
      v,
      p,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_a64_csp_ev_xb_step(al_at(v, i), xb)
    );
  } else {
    return i;
  }
}

/// Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
[[nodiscard]] AlVal xa_be_a64_csp_ev_hdr(auto v, auto i, auto e, auto xb) {
  if (i >= e) {
    return int64_t{-1};
  } else {
    const auto fs = xa_be_a64_csp_ev_fspan(al_at(v, i), xb);
    if (al_is_pair(fs) && (al_head(fs) < int64_t{0}) && (al_tail(fs) > int64_t{-8})) {
      return i;
    } else {
      return xa_be_a64_csp_ev_hdr(
        v,
        al_fx_add(i, int64_t{1}),
        e,
        xa_be_a64_csp_ev_xb_step(al_at(v, i), xb)
      );
    }
  }
}

/// Index of the last store into `[x29 - 8*(N+1), x29)` in the region v[i, e), at least `last`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_pend(auto v, auto i, auto e, auto nn, auto last, auto xb) {
  if (i >= e) {
    return last;
  } else {
    const auto fs = xa_be_a64_csp_ev_fspan(al_at(v, i), xb);
    return xa_be_a64_csp_ev_pend(
      v,
      al_fx_add(i, int64_t{1}),
      e,
      nn,
      [&]() -> AlVal {
        if (al_is_pair(fs) &&
          (al_head(fs) < int64_t{0}) &&
          (al_tail(fs) > al_fx_mul(int64_t{-8}, al_fx_add(nn, int64_t{1})))) {
          return i;
        } else {
          return last;
        }
      }(),
      xa_be_a64_csp_ev_xb_step(al_at(v, i), xb)
    );
  }
}

/// Slot count written by the header store at `h` (push at `p`): the constant of `Rt2` of `stp Rt1, Rt2, [x29, #-16]`
/// or of `Rt` of `stur Rt, [x29, #-8]`, else 0.
[[nodiscard]] AlVal xa_be_a64_csp_ev_hdr_count(auto v, auto p, auto h) {
  const auto ins = al_at(v, h);
  if (al_eq(al_head(ins), al_sym("stp-off")) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
    al_equal(al_nth(int64_t{4}, ins), int64_t{-2})) {
    return xa_be_a64_csp_ev_const(
      v,
      al_fx_add(p, int64_t{1}),
      h,
      al_nth(int64_t{2}, ins),
      int64_t{-1}
    );
  } else if (al_eq(al_head(ins), al_sym("stur-x")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{-8})) {
    return xa_be_a64_csp_ev_const(
      v,
      al_fx_add(p, int64_t{1}),
      h,
      al_nth(int64_t{1}, ins),
      int64_t{-1}
    );
  } else {
    return int64_t{0};
  }
}

/// `(N . PEND)` of the first counted prologue region of v[i, n) (from a frame push): the slot count its header writes
/// and the index of its last footprint store, or `(0 . -1)` when no region writes a count (frameless, uncounted, bare
/// trap pads).
[[nodiscard]] AlVal xa_be_a64_csp_ev_frame_from(auto v, auto i, auto n) {
  const auto p = xa_be_a64_csp_ev_push(v, i, n);
  const auto e = al_if((p < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_csp_ev_pro_end(v, p, al_fx_add(p, int64_t{1}), n, nullptr); });
  const auto h = al_if((p < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_csp_ev_hdr(v, al_fx_add(p, int64_t{1}), e, nullptr); });
  const auto nn = al_if((h < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_csp_ev_hdr_count(v, p, h); });
  if (p < int64_t{0}) {
    return al_cons(int64_t{0}, int64_t{-1});
  } else if (nn > int64_t{0}) {
    return al_cons(nn, xa_be_a64_csp_ev_pend(v, al_fx_add(p, int64_t{1}), e, nn, h, nullptr));
  } else {
    return xa_be_a64_csp_ev_frame_from(v, al_fx_add(p, int64_t{1}), n);
  }
}

/// `(N . PEND)` of machine vector `v` (xa-be-a64-csp-ev-frame-from over the whole vector).
[[nodiscard]] AlVal xa_be_a64_csp_ev_frame(auto v) {
  return xa_be_a64_csp_ev_frame_from(v, int64_t{0}, al_len(v));
}

/// True when v[i, ...) reaches `ret` through straight-line code, with no label, call, trap or branch.
[[nodiscard]] AlVal xa_be_a64_csp_ev_ret_ahead_p(auto v, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_eq(al_head(al_at(v, i)), al_sym("ret"))) {
    return true;
  } else if (al_truthy(xa_be_a64_csp_ev_cut_p(al_at(v, i)))) {
    return nullptr;
  } else {
    return xa_be_a64_csp_ev_ret_ahead_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when the instructions after the `bl rt_b_error` at `k - 1` are the stage-slot scrub (`movz x16, #7`, X stores
/// of x16 to the frame, single, pair or through the far-offset `sub x17, x29, #k` address) followed by the exact
/// forwarding epilogue of xa-be-a64-emit-mv-fwd-epilogue (`ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker
/// forward, `L:`) and straight-line code to `ret`. alien-ir-verify applies the same rule.
[[nodiscard]] AlVal xa_be_a64_csp_ev_fwd_p(auto v, auto k, auto n) {
  const auto j = xa_be_a64_csp_ev_scrub_end(v, k, n);
  return al_and(
    (al_fx_add(j, int64_t{5}) < n),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_at(v, j), sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224})),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_at(v, al_fx_add(j, int64_t{1})), sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29})),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(al_at(v, al_fx_add(j, int64_t{2}))), al_sym("bcond")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{1}, al_at(v, al_fx_add(j, int64_t{2}))), "ne"),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_at(v, al_fx_add(j, int64_t{3})), sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0})),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_at(v, al_fx_add(j, int64_t{4})), sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224})),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_at(v, al_fx_add(j, int64_t{5})), al_list(al_sym("lbl"), al_nth(int64_t{2}, al_at(v, al_fx_add(j, int64_t{2}))))),
                                [&]() -> AlVal {
                                  return xa_be_a64_csp_ev_ret_ahead_p(v, al_fx_add(j, int64_t{6}), n);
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

/// Index after the stage-slot scrub starting at `k` (xa-be-a64-csp-ev-fwd-p).
[[nodiscard]] AlVal xa_be_a64_csp_ev_scrub_end(auto v, auto k, auto n) {
  if (k >= n) {
    return k;
  } else {
    const auto ins = al_at(v, k);
    if (al_equal(ins, sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}))) {
      return xa_be_a64_csp_ev_scrub_end(v, al_fx_add(k, int64_t{1}), n);
    } else if ((al_eq(al_head(ins), al_sym("stur-x")) || al_eq(al_head(ins), al_sym("str-x"))) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      return xa_be_a64_csp_ev_scrub_end(v, al_fx_add(k, int64_t{1}), n);
    } else if (al_eq(al_head(ins), al_sym("stp-off")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return xa_be_a64_csp_ev_scrub_end(v, al_fx_add(k, int64_t{1}), n);
    } else if ((al_eq(al_head(ins), al_sym("sub-i")) || al_eq(al_head(ins), al_sym("sub-i12"))) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_fx_add(k, int64_t{1}) < n) &&
      al_truthy([&]() -> AlVal {
        const auto nx = al_at(v, al_fx_add(k, int64_t{1}));
        return ((al_eq(al_head(nx), al_sym("stur-x")) || al_eq(al_head(nx), al_sym("str-x"))) &&
          al_equal(al_nth(int64_t{1}, nx), int64_t{16}) &&
          al_equal(al_nth(int64_t{2}, nx), int64_t{17}));
      }())) {
      return xa_be_a64_csp_ev_scrub_end(v, al_fx_add(k, int64_t{2}), n);
    } else {
      return k;
    }
  }
}

/// Origin text of the call at index `k` of `v` (`n` instructions): `(rt trap)`, `(rt trap-user)`, `(rt alloc)`,
/// `(call "sym")` or `(icall)`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_origin(auto v, auto k, auto n) {
  const auto ins = al_at(v, k);
  const auto tgt = al_nth(int64_t{1}, ins);
  if (al_eq(al_head(ins), al_sym("blr"))) {
    return "(icall)";
  } else if (al_truthy(xa_be_a64_csp_ev_noreturn_p(tgt)) &&
    (al_fx_add(k, int64_t{1}) < n) &&
    al_eq(al_head(al_at(v, al_fx_add(k, int64_t{1}))), al_sym("brk"))) {
    return "(rt trap)";
  } else if (al_equal(tgt, "rt_b_error") &&
    al_truthy(xa_be_a64_csp_ev_fwd_p(v, al_fx_add(k, int64_t{1}), n))) {
    return "(rt trap-user)";
  } else if (al_equal(tgt, "rt_alloc")) {
    return "(rt alloc)";
  } else if (al_is_str(tgt)) {
    return al_cat("(call ", al_cat(xa_ir_sexp_esc(tgt), ")"));
  } else {
    return "(icall)";
  }
}

/// Text of the `(calls ...)` records of every `bl` / `blr` in v[i, n), accumulated in reverse on `acc`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_calls(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto op = al_head(al_at(v, i));
    if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      const auto o = xa_be_a64_csp_ev_origin(v, i, n);
      return xa_be_a64_csp_ev_calls(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_cat(" (", al_cat(al_str(i), al_cat(" ", al_cat(o, (al_string_eq_at(o, int64_t{0}, "(rt trap") ? " 0)" : " 1)"))))), acc)
      );
    } else {
      return xa_be_a64_csp_ev_calls(v, al_fx_add(i, int64_t{1}), n, acc);
    }
  }
}

/// True for a caller-saved register `(kind . id)` a save plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
[[nodiscard]] AlVal xa_be_a64_csp_ev_cs_p(auto kind, auto r) {
  return al_and(
    al_is_int(r),
    [&]() -> AlVal {
      return al_and(
        (r >= int64_t{0}),
        [&]() -> AlVal {
          return (al_eq(kind, al_sym("x")) ? (r <= int64_t{15}) : ((r <= int64_t{31}) && ((r <= int64_t{7}) || (r >= int64_t{16}))));
        }
      );
    }
  );
}

/// `xb` (x29-relative address registers) after `ins`: moves and immediate adds and subtracts from x29 or a recorded
/// register record an exact offset (`i12` forms shifted by 12), any other write of a register drops it, labels clear all.
[[nodiscard]] AlVal xa_be_a64_csp_ev_axb(auto ins, auto xb) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto b = [&]() -> AlVal {
    if (al_is_int(al_nth(int64_t{2}, ins))) {
      if (al_nth(int64_t{2}, ins) == int64_t{29}) {
        return int64_t{0};
      } else {
        const auto h = xa_be_a64_csp_ev_assq(al_nth(int64_t{2}, ins), xb);
        if (al_is_pair(h)) {
          return al_tail(h);
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto k = [&]() -> AlVal {
    if (al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("sub-i12"))) {
      return al_fx_mul(al_nth(int64_t{3}, ins), int64_t{4096});
    } else if (al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("sub-i"))) {
      return al_nth(int64_t{3}, ins);
    } else {
      return int64_t{0};
    }
  }();
  if (al_eq(op, al_sym("lbl"))) {
    return nullptr;
  } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    return nullptr;
  } else if (al_is_int(d) &&
    (d < int64_t{29}) &&
    (!al_is_null(b)) &&
    (al_eq(op, al_sym("mov-rr")) || al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12")))) {
    return al_cons(al_cons(d, al_fx_add(b, k)), xa_be_a64_csp_ev_xb_drop(d, xb));
  } else if (al_is_int(d) &&
    (d < int64_t{29}) &&
    (!al_is_null(b)) &&
    (al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12")))) {
    return al_cons(al_cons(d, al_fx_sub(b, k)), xa_be_a64_csp_ev_xb_drop(d, xb));
  } else if (al_is_int(d) &&
    al_is_pair(xa_be_a64_csp_ev_assq(d, xb)) &&
    (!al_is_pair(xa_be_a64_csp_ev_st_span(ins)))) {
    return xa_be_a64_csp_ev_xb_drop(d, xb);
  } else {
    return xb;
  }
}

/// Frame span vectors `(vec stores loads)` of v[j, n): `stores[j] = (lo . hi)` and `loads[j] = (off . width)` for the
/// frame accesses through x29 or an adjacent x29-relative address register (alien-ir-verify recognizes the same spans).
[[nodiscard]] AlVal xa_be_a64_csp_ev_spans(auto v, auto j, auto n, auto xb, auto sa, auto la) {
  if (j >= n) {
    return std::vector<AlVal>{
      xa_air_list_to_vec(al_reverse(sa)),
      xa_air_list_to_vec(al_reverse(la)),
    };
  } else {
    const auto ins = al_at(v, j);
    const auto ss = xa_be_a64_csp_ev_st_span(ins);
    const auto sb = [&]() -> AlVal {
      if (al_is_pair(ss)) {
        if (al_equal(al_head(ss), int64_t{29})) {
          return int64_t{0};
        } else {
          const auto h = xa_be_a64_csp_ev_assq(al_head(ss), xb);
          if (al_is_pair(h)) {
            return al_tail(h);
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    }();
    const auto ls = xa_be_a64_csp_ev_ld_span(ins);
    const auto lb = [&]() -> AlVal {
      if (al_is_pair(ls)) {
        if (al_equal(al_head(ls), int64_t{29})) {
          return int64_t{0};
        } else {
          const auto h = xa_be_a64_csp_ev_assq(al_head(ls), xb);
          if (al_is_pair(h)) {
            return al_tail(h);
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_csp_ev_spans(
      v,
      al_fx_add(j, int64_t{1}),
      n,
      xa_be_a64_csp_ev_axb(ins, xb),
      al_cons(al_if(al_is_null(sb), [&]() { return nullptr; }, [&]() { return al_cons(al_fx_add(sb, al_head(al_tail(ss))), al_fx_add(sb, al_tail(al_tail(ss)))); }), sa),
      al_cons(al_if(al_is_null(lb), [&]() { return nullptr; }, [&]() { return al_cons(al_fx_add(lb, al_head(al_tail(ls))), al_tail(al_tail(ls))); }), la)
    );
  }
}

/// True for a multi-value receiver label or branch to one (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks
/// across.
[[nodiscard]] AlVal xa_be_a64_csp_ev_mv_cut_p(auto ins) {
  const auto l = [&]() -> AlVal {
    if (al_eq(al_head(ins), al_sym("lbl"))) {
      return al_nth(int64_t{1}, ins);
    } else if (al_eq(al_head(ins), al_sym("b")) || al_eq(al_head(ins), al_sym("b-far"))) {
      return al_nth(int64_t{1}, ins);
    } else if (al_eq(al_head(ins), al_sym("bcond")) || al_eq(al_head(ins), al_sym("bcond-far"))) {
      return al_nth(int64_t{2}, ins);
    } else {
      return nullptr;
    }
  }();
  return al_and(
    al_is_str(l),
    [&]() -> AlVal {
      return (al_string_eq_at(l, int64_t{0}, ".Lmvsng_") ||
        al_string_eq_at(l, int64_t{0}, ".Lmvdon_") ||
        al_string_eq_at(l, int64_t{0}, ".Lmv8n_"));
    }
  );
}

/// True for an instruction that ends a site scan (a cut other than a multi-value receiver label or branch).
[[nodiscard]] AlVal xa_be_a64_csp_ev_scut_p(auto ins) {
  return al_and(
    xa_be_a64_csp_ev_cut_p(ins),
    [&]() -> AlVal {
      return (!al_truthy(xa_be_a64_csp_ev_mv_cut_p(ins)));
    }
  );
}

/// Entries `((kind id off) ...)` of the caller-saved registers that the 8-byte frame access at `j` stores (`ld-p` nil)
/// or loads (`ld-p` t), from the span vectors `sp`: X and D singles and pairs.
[[nodiscard]] AlVal xa_be_a64_csp_ev_acc_ents(auto v, auto sp, auto j, auto ld_p) {
  const auto ins = al_at(v, j);
  const auto op = al_head(ins);
  const auto s = al_vec_ref(al_vec_ref(sp, (al_truthy(ld_p) ? int64_t{1} : int64_t{0})), j);
  const auto xs = al_if(al_truthy(ld_p), [&]() { return sexp(al_sym("ldur-x"), al_sym("ldr-x")); }, [&]() { return sexp(al_sym("stur-x"), al_sym("str-x")); });
  const auto ds = al_if(al_truthy(ld_p), [&]() { return sexp(al_sym("ldur-d"), al_sym("ldr-d")); }, [&]() { return sexp(al_sym("stur-d"), al_sym("str-d")); });
  const auto kind = [&]() -> AlVal {
    if (al_truthy(al_member(op, xs))) {
      return al_sym("x");
    } else if (al_truthy(al_member(op, ds))) {
      return al_sym("d");
    } else if (al_eq(op, (al_truthy(ld_p) ? al_sym("ldp-off") : al_sym("stp-off")))) {
      return al_sym("xp");
    } else if (al_eq(op, (al_truthy(ld_p) ? al_sym("ldp-d-off") : al_sym("stp-d-off")))) {
      return al_sym("dp");
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(kind) || (!al_is_pair(s))) {
    return nullptr;
  } else if (al_eq(kind, al_sym("x")) || al_eq(kind, al_sym("d"))) {
    if (al_truthy(xa_be_a64_csp_ev_cs_p(kind, al_nth(int64_t{1}, ins)))) {
      return al_list(al_list(kind, al_nth(int64_t{1}, ins), al_head(s)));
    } else {
      return nullptr;
    }
  } else {
    const auto k = (al_eq(kind, al_sym("xp")) ? al_sym("x") : al_sym("d"));
    const auto e1 = al_if(al_truthy(xa_be_a64_csp_ev_cs_p(k, al_nth(int64_t{1}, ins))), [&]() { return al_list(al_list(k, al_nth(int64_t{1}, ins), al_head(s))); }, [&]() { return nullptr; });
    if (al_truthy(xa_be_a64_csp_ev_cs_p(k, al_nth(int64_t{2}, ins)))) {
      return al_cons(al_list(k, al_nth(int64_t{2}, ins), al_fx_add(al_head(s), int64_t{8})), e1);
    } else {
      return e1;
    }
  }
}

/// Saved entries of v[i, k), accumulated on `acc`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_saves(auto v, auto sp, auto i, auto k, auto acc) {
  if (i >= k) {
    return acc;
  } else {
    return xa_be_a64_csp_ev_saves(
      v,
      sp,
      al_fx_add(i, int64_t{1}),
      k,
      xa_append_fast(xa_be_a64_csp_ev_acc_ents(v, sp, i, nullptr), acc)
    );
  }
}

/// First index of the site scan containing `k` (just after the previous site cut).
[[nodiscard]] AlVal xa_be_a64_csp_ev_run_start(auto v, auto k) {
  if ((k < int64_t{0}) || al_truthy(xa_be_a64_csp_ev_scut_p(al_at(v, k)))) {
    return al_fx_add(k, int64_t{1});
  } else {
    return xa_be_a64_csp_ev_run_start(v, al_fx_sub(k, int64_t{1}));
  }
}

/// True when the span `s` (`(lo . hi)`, or `(off . width)` when `w-p`) overlaps the word `[off, off + 8)`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_sp_hits_p(auto s, auto off, auto w_p) {
  return (al_is_pair(s) &&
    (al_head(s) < al_fx_add(off, int64_t{8})) &&
    (al_if(al_truthy(w_p), [&]() { return al_fx_add(al_head(s), al_tail(s)); }, [&]() { return al_tail(s); }) > off));
}

/// `(base off . width)` of an immediate-offset load (single, pair, acquire), else nil.
[[nodiscard]] AlVal xa_be_a64_csp_ev_ld_span(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), int64_t{8}));
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), int64_t{4}));
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), int64_t{2}));
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), int64_t{1}));
  } else if (al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q"))) {
    return al_cons(al_nth(int64_t{2}, ins), al_cons(al_nth(int64_t{3}, ins), int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
    return al_cons(al_nth(int64_t{3}, ins), al_cons(al_fx_mul(int64_t{8}, al_nth(int64_t{4}, ins)), int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return al_cons(al_nth(int64_t{3}, ins), al_cons(al_fx_mul(int64_t{16}, al_nth(int64_t{4}, ins)), int64_t{32}));
  } else {
    return nullptr;
  }
}

/// Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
[[nodiscard]] AlVal xa_be_a64_csp_ev_word_src(auto v, auto sp, auto j, auto off) {
  const auto ins = al_at(v, j);
  const auto s = al_vec_ref(al_at_c<0>(sp), j);
  if (!al_is_pair(s)) {
    return int64_t{-1};
  } else if ((al_eq(al_head(ins), al_sym("stur-x")) || al_eq(al_head(ins), al_sym("str-x"))) &&
    (al_head(s) == off)) {
    return al_nth(int64_t{1}, ins);
  } else if (al_eq(al_head(ins), al_sym("stp-off")) && (al_head(s) == off)) {
    return al_nth(int64_t{1}, ins);
  } else if (al_eq(al_head(ins), al_sym("stp-off")) && (al_fx_add(al_head(s), int64_t{8}) == off)) {
    return al_nth(int64_t{2}, ins);
  } else {
    return int64_t{-1};
  }
}

/// Index of the last store to the word `off` in v[s, j], or -1.
[[nodiscard]] AlVal xa_be_a64_csp_ev_last_store(auto sp, auto j, auto s, auto off) {
  if (j < s) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(al_at_c<0>(sp), j), off, nullptr))) {
    return j;
  } else {
    return xa_be_a64_csp_ev_last_store(sp, al_fx_sub(j, int64_t{1}), s, off);
  }
}

/// True when no load in v[i, k) reads the word `off`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_no_load_p(auto sp, auto i, auto k, auto off) {
  if (i >= k) {
    return true;
  } else if (al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(al_at_c<1>(sp), i), off, true))) {
    return nullptr;
  } else {
    return xa_be_a64_csp_ev_no_load_p(sp, al_fx_add(i, int64_t{1}), k, off);
  }
}

/// Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
[[nodiscard]] AlVal xa_be_a64_csp_ev_first_touch(auto v, auto sp, auto j, auto n, auto off, auto any_p) {
  if ((j >= n) || al_truthy(xa_be_a64_csp_ev_scut_p(al_at(v, j)))) {
    return int64_t{-1};
  } else if ((al_truthy(any_p) &&
      al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(al_at_c<1>(sp), j), off, true))) ||
    al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(al_at_c<0>(sp), j), off, nullptr))) {
    return j;
  } else {
    return xa_be_a64_csp_ev_first_touch(v, sp, al_fx_add(j, int64_t{1}), n, off, any_p);
  }
}

/// True when entry `e` = `(kind id off)` is a cold-safepoint save of the `bl` at `k` (run start `s`): its word's last
/// store before the call is the save and no load reads it before the call, the first access after the call is the
/// reload, and (GC slot, `gc-p`) the first store after the reload is the nil scrub from `x16` / `x17`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_site_p(auto v, auto sp, auto k, auto s, auto n, auto e, auto gc_p) {
  const auto off = al_nth(int64_t{2}, e);
  const auto si = xa_be_a64_csp_ev_last_store(sp, al_fx_sub(k, int64_t{1}), s, off);
  const auto ri = [&]() -> AlVal {
    if ((si >= int64_t{0}) &&
      al_truthy(al_member(e, xa_be_a64_csp_ev_acc_ents(v, sp, si, nullptr))) &&
      al_truthy(xa_be_a64_csp_ev_no_load_p(sp, al_fx_add(si, int64_t{1}), k, off))) {
      return xa_be_a64_csp_ev_first_touch(v, sp, al_fx_add(k, int64_t{1}), n, off, true);
    } else {
      return int64_t{-1};
    }
  }();
  const auto ok = al_and(
    (ri >= int64_t{0}),
    [&]() -> AlVal {
      return al_member(e, xa_be_a64_csp_ev_acc_ents(v, sp, ri, true));
    }
  );
  const auto sc = al_if((al_truthy(ok) && al_truthy(gc_p)), [&]() { return xa_be_a64_csp_ev_first_touch(v, sp, al_fx_add(ri, int64_t{1}), n, off, nullptr); }, [&]() { return int64_t{0}; });
  if (!al_truthy(ok)) {
    return nullptr;
  } else if (!al_truthy(gc_p)) {
    return true;
  } else if (sc < int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_a64_csp_ev_word_src(v, sp, sc, off);
    return al_and(
      (al_equal(r, int64_t{16}) || al_equal(r, int64_t{17})),
      [&]() -> AlVal {
        return xa_be_a64_csp_ev_nil_src_p(v, al_fx_sub(sc, int64_t{1}), k, r);
      }
    );
  }
}

/// True when GPR `r` holds nil at the scrub store after `lo` (the call): scanning back from `j`, a `(movz r 7 0)` comes before any
/// instruction other than a store or an address computation into another register that names `r` (a syntactic rule
/// alien-ir-verify applies identically).
[[nodiscard]] AlVal xa_be_a64_csp_ev_nil_src_p(auto v, auto j, auto lo, auto r) {
  if (j <= lo) {
    return nullptr;
  } else if (al_equal(al_at(v, j), al_list(al_sym("movz"), r, int64_t{7}, int64_t{0}))) {
    return true;
  } else if (al_is_pair(xa_be_a64_csp_ev_st_span(al_at(v, j)))) {
    return xa_be_a64_csp_ev_nil_src_p(v, al_fx_sub(j, int64_t{1}), lo, r);
  } else if (al_equal(al_nth(int64_t{1}, al_at(v, j)), r)) {
    return nullptr;
  } else {
    return xa_be_a64_csp_ev_nil_src_p(v, al_fx_sub(j, int64_t{1}), lo, r);
  }
}

/// Class of a plan entry `(kind id off)`: `fp` for a D register, `val` for a counted GC slot word, `raw` otherwise.
[[nodiscard]] AlVal xa_be_a64_csp_ev_class(auto e, auto nn) {
  if (al_eq(al_nth(int64_t{0}, e), al_sym("d"))) {
    return "fp";
  } else if ((nn > int64_t{0}) &&
    (al_nth(int64_t{2}, e) <= int64_t{-16}) &&
    (al_nth(int64_t{2}, e) >= al_fx_mul(int64_t{-8}, al_fx_add(nn, int64_t{1})))) {
    return "val";
  } else {
    return "raw";
  }
}

/// Plan entries of the saved entries `ss` of the `bl` at `k` (run start `s`) that are cold-safepoint saves, deduplicated.
[[nodiscard]] AlVal xa_be_a64_csp_ev_plan(auto ss, auto v, auto sp, auto k, auto s, auto n, auto nn, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto e = al_head(ss);
    return xa_be_a64_csp_ev_plan(
      al_tail(ss),
      v,
      sp,
      k,
      s,
      n,
      nn,
      [&]() -> AlVal {
        if ((!(al_truthy(al_member(e, acc)))) &&
          al_truthy(xa_be_a64_csp_ev_site_p(
            v,
            sp,
            k,
            s,
            n,
            e,
            al_equal(xa_be_a64_csp_ev_class(e, nn), "val")
          ))) {
          return al_cons(e, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Text of plan entries `es`, accumulated on `acc`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_plan_text(auto es, auto nn, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_be_a64_csp_ev_plan_text(
      al_tail(es),
      nn,
      al_cons(al_cat(" (\"", al_cat(al_str(al_nth(int64_t{0}, e)), al_cat(al_str(al_nth(int64_t{1}, e)), al_cat("\" ", al_cat(xa_be_a64_csp_ev_class(e, nn), al_cat(" ", al_cat(al_str(al_nth(int64_t{2}, e)), ")"))))))), acc)
    );
  }
}

/// Text of the `(site ...)` records of every `bl` in v[i, n) outside `skip` (the ordinary AIR calls, whose frame
/// stores and loads are spills) with a non-empty recognized save plan, on `acc`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_sites(auto v, auto sp, auto i, auto n, auto nn, auto acc, auto skip) {
  if (i >= n) {
    return acc;
  } else if (al_eq(al_head(al_at(v, i)), al_sym("bl")) && (!(al_has(skip, i)))) {
    const auto s = xa_be_a64_csp_ev_run_start(v, al_fx_sub(i, int64_t{1}));
    const auto pl = xa_be_a64_csp_ev_plan(
      xa_be_a64_csp_ev_saves(v, sp, s, i, nullptr),
      v,
      sp,
      i,
      s,
      n,
      nn,
      nullptr
    );
    return xa_be_a64_csp_ev_sites(
      v,
      sp,
      al_fx_add(i, int64_t{1}),
      n,
      nn,
      al_if(al_is_null(pl), [&]() { return acc; }, [&]() { return al_cons(al_cat(" (site ", al_cat(al_str(i), al_cat(" (plan", al_cat(xa_join_rev(xa_be_a64_csp_ev_plan_text(pl, nn, nullptr)), "))")))), acc); }),
      skip
    );
  } else {
    return xa_be_a64_csp_ev_sites(v, sp, al_fx_add(i, int64_t{1}), n, nn, acc, skip);
  }
}

/// Full `(csp-v1 ...)` section text of one machine vector `v`.
[[nodiscard]] AlVal xa_be_a64_csp_ev_text(auto v) {
  const auto n = al_len(v);
  const auto fp = xa_be_a64_csp_ev_frame(v);
  const auto calls = xa_be_a64_csp_ev_calls(v, int64_t{0}, n, nullptr);
  const auto sites = xa_be_a64_csp_ev_sites(
    v,
    xa_be_a64_csp_ev_spans(v, int64_t{0}, n, nullptr, nullptr, nullptr),
    int64_t{0},
    n,
    al_head(fp),
    nullptr,
    AlMap{}
  );
  return al_cat("(csp-v1 ", al_cat(al_str(al_head(fp)), al_cat(" ", al_cat(al_str(al_tail(fp)), al_cat(" (imap) (def) (use) (calls", al_cat(xa_join_rev(calls), al_cat(")", al_cat(xa_join_rev(sites), ")"))))))));
}

