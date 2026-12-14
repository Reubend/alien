// [Alien pure view (cpp) | 46 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_be_x64_wide_abi_blks(auto blks, auto b, auto nb, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_wide_abi_insts(auto insts, auto i, auto n, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op(auto ins, auto ipos, auto air_fn, std::vector<AlVal> ctx, auto st, auto opstr, auto c0, auto c2);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lr(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lb(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lc(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lf(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lm(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lx(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lz(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lu(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lp(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ln(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lt(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ls(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_la(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ll(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_v(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_h(auto ins, auto ipos, auto air_fn, auto ctx, auto st, auto opstr, auto c0, auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, auto has_d0, auto d0, auto d0_ty, auto d0_xloc);
[[nodiscard]] AlVal xa_be_x64_st_512_seq(int64_t start, int64_t cnt, auto acc);

/// Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value).
[[nodiscard]] AlVal xa_be_x64_wide_ty_p(auto ty) {
  return (xa_be_x64_v_bytes(ty) > int64_t{16});
}

/// Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one.
[[nodiscard]] AlVal xa_be_x64_wide_ops_p(auto ops, auto valtbl) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(ops);
    return al_and(
      al_is_pair(op),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_eq(xa_air_v_op_tag(op), al_sym("imm-type")),
            [&]() -> AlVal {
              return xa_be_x64_wide_ty_p(xa_air_v_op_arg1(op));
            }
          ),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(op), al_sym("var")),
              [&]() -> AlVal {
                return xa_be_x64_wide_ty_p(xa_air_v_op_type(op, valtbl));
              }
            );
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_x64_wide_ops_p(al_tail(ops), valtbl);
  }
}

/// Whether any parameter entry has a 256-bit vector type.
[[nodiscard]] AlVal xa_be_x64_wide_params_p(auto ps) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_ty_p(xa_air_v_param_type(al_head(ps))))) {
    return true;
  } else {
    return xa_be_x64_wide_params_p(al_tail(ps));
  }
}

/// Whether any type of a list is a 256-bit vector.
[[nodiscard]] AlVal xa_be_x64_wide_tys_p(auto ts) {
  if (!al_is_pair(ts)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_ty_p(al_head(ts)))) {
    return true;
  } else {
    return xa_be_x64_wide_tys_p(al_tail(ts));
  }
}

/// Whether any (name type) destination has a 256-bit vector type.
[[nodiscard]] AlVal xa_be_x64_wide_dsts_p(auto ds) {
  if (!al_is_pair(ds)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_ty_p(xa_air_v_dst_type(al_head(ds))))) {
    return true;
  } else {
    return xa_be_x64_wide_dsts_p(al_tail(ds));
  }
}

/// Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]).
[[nodiscard]] AlVal xa_be_x64_call_op_p(auto opstr) {
  return (al_equal(opstr, "call") ||
    al_equal(opstr, "call.u") ||
    al_equal(opstr, "call.rt") ||
    al_equal(opstr, "call.clo") ||
    al_equal(opstr, "call.ext") ||
    al_equal(opstr, "call.ext.raw") ||
    al_equal(opstr, "h.mv.call"));
}

/// Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
/// type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
/// overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
/// leaf-local: register-resident inside one function, crossing only block edges).
[[nodiscard]] AlVal xa_be_x64_wide_abi_site(auto air_fn) {
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto blks = xa_air_fn_blocks(air_fn);
  if (al_truthy(xa_be_x64_wide_params_p(xa_air_fn_params(air_fn)))) {
    return "a parameter";
  } else if (al_truthy(xa_be_x64_wide_tys_p(xa_air_fn_rets(air_fn)))) {
    return "a return value";
  } else {
    return xa_be_x64_wide_abi_blks(blks, int64_t{0}, xa_air_v_nblks(blks), valtbl);
  }
}

/// Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description.
[[nodiscard]] AlVal xa_be_x64_wide_abi_blks(auto blks, auto b, auto nb, auto valtbl) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto hit = xa_be_x64_wide_abi_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), valtbl);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if((!al_is_null(tm)), [&]() { return al_str(xa_air_term_op(tm)); }, [&]() { return ""; });
    if (!al_is_null(hit)) {
      return hit;
    } else if ((al_equal(top, "ret") || al_truthy(xa_air_v_tailcall_op_p(top))) &&
      al_truthy(xa_be_x64_wide_ops_p(xa_air_term_args(tm), valtbl))) {
      return al_cat("a ", al_cat(top, " operand"));
    } else {
      return xa_be_x64_wide_abi_blks(blks, al_fx_add(b, int64_t{1}), nb, valtbl);
    }
  }
}

/// Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description.
[[nodiscard]] AlVal xa_be_x64_wide_abi_insts(auto insts, auto i, auto n, auto valtbl) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    if (al_truthy(xa_be_x64_call_op_p(opstr)) &&
      (al_truthy(xa_be_x64_wide_dsts_p(xa_air_inst_dsts(ins))) ||
        al_truthy(xa_be_x64_wide_ops_p(xa_air_inst_args(ins), valtbl)))) {
      return al_cat("a ", al_cat(opstr, " argument or result"));
    } else {
      return xa_be_x64_wide_abi_insts(insts, al_fx_add(i, int64_t{1}), n, valtbl);
    }
  }
}

/// Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit).
[[nodiscard]] AlVal xa_be_x64_cas64_p(auto ins) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto mty = [&]() -> AlVal {
    if (al_truthy(has_ty)) {
      return al_str(xa_air_v_op_arg1(al_head(args)));
    } else if (al_is_pair(dsts)) {
      return al_str(xa_air_v_dst_type(al_head(dsts)));
    } else {
      return "i64";
    }
  }();
  return (!(al_equal(mty, "b1") ||
    al_equal(mty, "i8") ||
    al_equal(mty, "i16") ||
    al_equal(mty, "i32") ||
    al_equal(mty, "f32")));
}

/// Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
/// Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
[[nodiscard]] AlVal xa_be_x64_emit_cas64_core(auto d0_xloc, auto op_base, auto op_off, auto op_old, auto op_new, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto off_imm = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i")) &&
      al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off)))) {
      return xa_air_v_op_arg1(op_off);
    } else {
      return nullptr;
    }
  }();
  const auto ng = al_if(al_eq(xa_air_v_op_tag(op_new), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_new), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto direct_base_p = ((bg >= int64_t{0}) &&
    (!(bg == int64_t{0})) &&
    (!(bg == int64_t{4})) &&
    (!(bg == int64_t{5})) &&
    (!(bg == int64_t{11})) &&
    (!(bg == int64_t{12})) &&
    (!(bg == int64_t{13})) &&
    (!al_is_null(off_imm)));
  const auto direct_new_p = ((ng >= int64_t{0}) && (!(ng == int64_t{0})) && (!(ng == int64_t{11})));
  if (al_truthy(direct_base_p) && al_truthy(direct_new_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_old, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{74}, bg, off_imm, ng), _x_th_2);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_3);
  } else if (al_truthy(direct_base_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      op_new,
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_old, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{74}, bg, off_imm, int64_t{11}), _x_th_3);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_4);
  } else if (al_truthy(direct_new_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_addr_add(
      int64_t{11},
      op_base,
      op_off,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_old, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{74}, int64_t{11}, int64_t{0}, ng), _x_th_3);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_4);
  } else {
    const auto og = al_if(al_eq(xa_air_v_op_tag(op_old), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto t0 = xa_be_x64_pick_gpr_temp(al_if((og >= int64_t{0}), [&]() { return al_list(int64_t{0}, og); }, [&]() { return al_list(int64_t{0}); }));
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit_addr_add(
      int64_t{11},
      op_base,
      op_off,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(op_new, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_load_op_gpr(op_old, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{74}, int64_t{11}, int64_t{0}, t0), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp0), _x_th_6);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_7);
  }
}

/// Lower a single instruction for callers that do not already have its decoded opcode.
[[nodiscard]] AlVal xa_be_x64_lower_inst(auto ins, auto ipos, auto air_fn, auto ctx, auto st) {
  const auto op0 = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto n = al_len(opstr);
  const auto c0 = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
  const auto c2 = al_if((n > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
  return xa_be_x64_lower_inst_op(
    ins,
    ipos,
    air_fn,
    al_narrow<std::vector<AlVal>>(ctx),
    st,
    opstr,
    c0,
    c2
  );
}

/// Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op(auto ins, auto ipos, auto air_fn, std::vector<AlVal> ctx, auto st, auto opstr, auto c0, auto c2) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto data_map = al_at_c<1>(ctx);
  const auto loc_map = al_at_c<2>(ctx);
  const auto vmap = al_at_c<3>(ctx);
  const auto fr = al_at_c<4>(ctx);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto has_d0 = al_is_pair(dsts);
  const auto d0 = al_if(al_truthy(has_d0), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
  const auto d0_ty = al_if(al_truthy(has_d0), [&]() { return xa_air_v_dst_type(d0); }, [&]() { return "val"; });
  const auto d0_xloc = al_if(al_truthy(has_d0), [&]() { return xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr); }, [&]() { return nullptr; });
  if (c0 == int64_t{99}) {
    return xa_be_x64_lower_inst_op_c(
      ins,
      ipos,
      air_fn,
      ctx,
      st,
      opstr,
      c0,
      c2,
      args,
      dsts,
      data_map,
      loc_map,
      vmap,
      fr,
      valtbl,
      has_d0,
      d0,
      d0_ty,
      d0_xloc
    );
  } else if (c0 == int64_t{104}) {
    return xa_be_x64_lower_inst_op_h(
      ins,
      ipos,
      air_fn,
      ctx,
      st,
      opstr,
      c0,
      c2,
      args,
      dsts,
      data_map,
      loc_map,
      vmap,
      fr,
      valtbl,
      has_d0,
      d0,
      d0_ty,
      d0_xloc
    );
  } else if (c0 == int64_t{118}) {
    return xa_be_x64_lower_inst_op_v(
      ins,
      ipos,
      air_fn,
      ctx,
      st,
      opstr,
      c0,
      c2,
      args,
      dsts,
      data_map,
      loc_map,
      vmap,
      fr,
      valtbl,
      has_d0,
      d0,
      d0_ty,
      d0_xloc
    );
  } else if (c0 == int64_t{108}) {
    const auto xar_case_k = c2;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{108}:
        {
          return xa_be_x64_lower_inst_op_ll(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{97}:
        {
          return xa_be_x64_lower_inst_op_la(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{115}:
        {
          return xa_be_x64_lower_inst_op_ls(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{118}:
        {
          if (al_equal(opstr, "l.val.bits") || al_equal(opstr, "l.val.from.i64")) {
            return xa_be_x64_move_op_to_xloc(
              d0_xloc,
              al_head(args),
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              st
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{116}:
        {
          return xa_be_x64_lower_inst_op_lt(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{101}:
        {
          if (al_equal(opstr, "l.eq")) {
            return xa_be_x64_emit_cmp_b1(
              "e",
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{110}:
        {
          return xa_be_x64_lower_inst_op_ln(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{112}:
        {
          return xa_be_x64_lower_inst_op_lp(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{103}:
        {
          if (al_equal(opstr, "l.gt")) {
            return xa_be_x64_emit_cmp_b1(
              "g",
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
          } else if (al_equal(opstr, "l.ge")) {
            return xa_be_x64_emit_cmp_b1(
              "ge",
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{117}:
        {
          return xa_be_x64_lower_inst_op_lu(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{122}:
        {
          return xa_be_x64_lower_inst_op_lz(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{111}:
        {
          if (al_equal(opstr, "l.or")) {
            return xa_be_x64_emit_alu_gpr(
              int64_t{25},
              int64_t{32},
              d0_xloc,
              al_nth(int64_t{0}, args),
              al_nth(int64_t{1}, args),
              al_str(d0_ty),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{120}:
        {
          return xa_be_x64_lower_inst_op_lx(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{109}:
        {
          return xa_be_x64_lower_inst_op_lm(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{102}:
        {
          return xa_be_x64_lower_inst_op_lf(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{99}:
        {
          return xa_be_x64_lower_inst_op_lc(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{104}:
        {
          if (al_equal(opstr, "l.hp.get")) {
            return xa_be_x64_store_gpr(d0_xloc, int64_t{12}, st);
          } else if (al_equal(opstr, "l.hp.set")) {
            return xa_be_x64_load_op_gpr(
              al_head(args),
              int64_t{12},
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              st
            );
          } else if (al_equal(opstr, "l.hl.get")) {
            return xa_be_x64_store_gpr(d0_xloc, int64_t{13}, st);
          } else if (al_equal(opstr, "l.hl.set")) {
            return xa_be_x64_load_op_gpr(
              al_head(args),
              int64_t{13},
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              st
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{105}:
        {
          if (al_equal(opstr, "l.i64.to.ptr")) {
            return xa_be_x64_move_op_to_xloc(
              d0_xloc,
              al_head(args),
              loc_map,
              vmap,
              fr,
              nullptr,
              data_map,
              st
            );
          } else if (al_equal(opstr, "l.icache.flush")) {
            return st;
          } else if (al_equal(opstr, "l.isa")) {
            return xa_be_x64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st);
          } else {
            throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
          }
        }
        case int64_t{98}:
        {
          return xa_be_x64_lower_inst_op_lb(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        case int64_t{114}:
        {
          return xa_be_x64_lower_inst_op_lr(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
          );
        }
        default: break;
      }
    }
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number.
[[nodiscard]] AlVal xa_be_x64_sys_num(auto sname) {
  if (al_equal(sname, "read")) {
    return int64_t{0};
  } else if (al_equal(sname, "write")) {
    return int64_t{1};
  } else if (al_equal(sname, "open")) {
    return int64_t{2};
  } else if (al_equal(sname, "close")) {
    return int64_t{3};
  } else if (al_equal(sname, "stat")) {
    return int64_t{4};
  } else if (al_equal(sname, "fstat")) {
    return int64_t{5};
  } else if (al_equal(sname, "lstat")) {
    return int64_t{6};
  } else if (al_equal(sname, "poll")) {
    return int64_t{7};
  } else if (al_equal(sname, "lseek")) {
    return int64_t{8};
  } else if (al_equal(sname, "mmap")) {
    return int64_t{9};
  } else if (al_equal(sname, "mprotect")) {
    return int64_t{10};
  } else if (al_equal(sname, "munmap")) {
    return int64_t{11};
  } else if (al_equal(sname, "madvise")) {
    return int64_t{28};
  } else if (al_equal(sname, "mlock")) {
    return int64_t{149};
  } else if (al_equal(sname, "brk")) {
    return int64_t{12};
  } else if (al_equal(sname, "rt_sigaction")) {
    return int64_t{13};
  } else if (al_equal(sname, "ioctl")) {
    return int64_t{16};
  } else if (al_equal(sname, "pread64")) {
    return int64_t{17};
  } else if (al_equal(sname, "pwrite64")) {
    return int64_t{18};
  } else if (al_equal(sname, "pipe")) {
    return int64_t{22};
  } else if (al_equal(sname, "sched_yield")) {
    return int64_t{24};
  } else if (al_equal(sname, "dup")) {
    return int64_t{32};
  } else if (al_equal(sname, "dup2")) {
    return int64_t{33};
  } else if (al_equal(sname, "nanosleep")) {
    return int64_t{35};
  } else if (al_equal(sname, "getpid")) {
    return int64_t{39};
  } else if (al_equal(sname, "socket")) {
    return int64_t{41};
  } else if (al_equal(sname, "connect")) {
    return int64_t{42};
  } else if (al_equal(sname, "accept")) {
    return int64_t{43};
  } else if (al_equal(sname, "sendto")) {
    return int64_t{44};
  } else if (al_equal(sname, "recvfrom")) {
    return int64_t{45};
  } else if (al_equal(sname, "shutdown")) {
    return int64_t{48};
  } else if (al_equal(sname, "bind")) {
    return int64_t{49};
  } else if (al_equal(sname, "listen")) {
    return int64_t{50};
  } else if (al_equal(sname, "setsockopt")) {
    return int64_t{54};
  } else if (al_equal(sname, "getsockopt")) {
    return int64_t{55};
  } else if (al_equal(sname, "clone")) {
    return int64_t{56};
  } else if (al_equal(sname, "fork")) {
    return int64_t{57};
  } else if (al_equal(sname, "execve")) {
    return int64_t{59};
  } else if (al_equal(sname, "exit")) {
    return int64_t{60};
  } else if (al_equal(sname, "wait4")) {
    return int64_t{61};
  } else if (al_equal(sname, "kill")) {
    return int64_t{62};
  } else if (al_equal(sname, "fcntl")) {
    return int64_t{72};
  } else if (al_equal(sname, "flock")) {
    return int64_t{73};
  } else if (al_equal(sname, "fsync")) {
    return int64_t{74};
  } else if (al_equal(sname, "fdatasync")) {
    return int64_t{75};
  } else if (al_equal(sname, "io_uring_setup")) {
    return int64_t{425};
  } else if (al_equal(sname, "io_uring_enter")) {
    return int64_t{426};
  } else if (al_equal(sname, "ftruncate")) {
    return int64_t{77};
  } else if (al_equal(sname, "fallocate")) {
    return int64_t{285};
  } else if (al_equal(sname, "getcwd")) {
    return int64_t{79};
  } else if (al_equal(sname, "chdir")) {
    return int64_t{80};
  } else if (al_equal(sname, "rename")) {
    return int64_t{82};
  } else if (al_equal(sname, "mkdir")) {
    return int64_t{83};
  } else if (al_equal(sname, "rmdir")) {
    return int64_t{84};
  } else if (al_equal(sname, "unlink")) {
    return int64_t{87};
  } else if (al_equal(sname, "readlink")) {
    return int64_t{89};
  } else if (al_equal(sname, "chmod")) {
    return int64_t{90};
  } else if (al_equal(sname, "fchmod")) {
    return int64_t{91};
  } else if (al_equal(sname, "umask")) {
    return int64_t{95};
  } else if (al_equal(sname, "getrlimit")) {
    return int64_t{97};
  } else if (al_equal(sname, "getuid")) {
    return int64_t{102};
  } else if (al_equal(sname, "getgid")) {
    return int64_t{104};
  } else if (al_equal(sname, "geteuid")) {
    return int64_t{107};
  } else if (al_equal(sname, "getegid")) {
    return int64_t{108};
  } else if (al_equal(sname, "setpgid")) {
    return int64_t{109};
  } else if (al_equal(sname, "waitid")) {
    return int64_t{247};
  } else if (al_equal(sname, "getppid")) {
    return int64_t{110};
  } else if (al_equal(sname, "prctl")) {
    return int64_t{157};
  } else if (al_equal(sname, "arch_prctl")) {
    return int64_t{158};
  } else if (al_equal(sname, "gettid")) {
    return int64_t{186};
  } else if (al_equal(sname, "futex")) {
    return int64_t{202};
  } else if (al_equal(sname, "getdents64")) {
    return int64_t{217};
  } else if (al_equal(sname, "clock_gettime")) {
    return int64_t{228};
  } else if (al_equal(sname, "exit_group")) {
    return int64_t{231};
  } else if (al_equal(sname, "openat")) {
    return int64_t{257};
  } else if (al_equal(sname, "mkdirat")) {
    return int64_t{258};
  } else if (al_equal(sname, "newfstatat")) {
    return int64_t{262};
  } else if (al_equal(sname, "unlinkat")) {
    return int64_t{263};
  } else if (al_equal(sname, "renameat")) {
    return int64_t{264};
  } else if (al_equal(sname, "readlinkat")) {
    return int64_t{267};
  } else if (al_equal(sname, "fchmodat")) {
    return int64_t{268};
  } else if (al_equal(sname, "ppoll")) {
    return int64_t{271};
  } else if (al_equal(sname, "accept4")) {
    return int64_t{288};
  } else if (al_equal(sname, "dup3")) {
    return int64_t{292};
  } else if (al_equal(sname, "pipe2")) {
    return int64_t{293};
  } else if (al_equal(sname, "prlimit64")) {
    return int64_t{302};
  } else if (al_equal(sname, "renameat2")) {
    return int64_t{316};
  } else if (al_equal(sname, "seccomp")) {
    return int64_t{317};
  } else if (al_equal(sname, "getrandom")) {
    return int64_t{318};
  } else if (al_equal(sname, "statx")) {
    return int64_t{332};
  } else if (al_equal(sname, "close_range")) {
    return int64_t{436};
  } else {
    return nullptr;
  }
}

/// `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lr([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.rotr32")) {
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    const auto r_d = al_if(((dg >= int64_t{0}) && (!(dg == int64_t{1}))), [&]() { return dg; }, [&]() { return int64_t{11}; });
    const auto dty = al_str(d0_ty);
    const auto wrap_ty = (al_equal(dty, "i32") ? "i32" : "i64");
    if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto ri = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        al_nth(int64_t{0}, args),
        ri,
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
        al_list(
          int64_t{137},
          ri,
          al_mod(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{32})
        ),
        _x_th_2
      );
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_wrap_reg_width(ri, wrap_ty, true, _x_th_3);
      return xa_be_x64_store_gpr(d0_xloc, ri, _x_th_4);
    } else {
      const auto a_xloc = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), loc_map, vmap, fr); }, [&]() { return nullptr; });
      const auto b_xloc = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), loc_map, vmap, fr); }, [&]() { return nullptr; });
      const auto ag = al_if(al_is_null(a_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_gpr_id(a_xloc); });
      const auto bg = al_if(al_is_null(b_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_gpr_id(b_xloc); });
      const auto f0 = al_if((bg >= int64_t{0}), [&]() { return al_list(r_d, int64_t{1}, bg); }, [&]() { return al_list(r_d, int64_t{1}); });
      const auto forb = al_if((ag >= int64_t{0}), [&]() { return al_cons(ag, f0); }, [&]() { return f0; });
      const auto t0 = xa_be_x64_pick_gpr_temp(forb);
      const auto tmp0 = xa_be_x64_fr_tmp0(fr);
      const auto tmp1 = xa_be_x64_fr_tmp1(fr);
      const auto need_save_rcx = (!(dg == int64_t{1}));
      const auto s0 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), st);
      const auto s1 = al_if(al_truthy(need_save_rcx), [&]() { return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp1, int64_t{1}), s0); }, [&]() { return s0; });
      const auto s2 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
          al_nth(int64_t{0}, args),
          t0,
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{56}, t0, t0), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_load_op_gpr(
          al_nth(int64_t{1}, args),
          int64_t{1},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          _x_th_3
        );
        [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{1}, int64_t{31}), _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{1}, r_d, t0), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{58}, r_d), _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{61}, int64_t{1}), _x_th_7);
        [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{1}, int64_t{32}), _x_th_8);
        [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{1}, int64_t{31}), _x_th_9);
        [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{57}, t0), _x_th_10);
        [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{56}, t0, t0), _x_th_11);
        [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{25}, r_d, t0), _x_th_12);
        return xa_be_x64_wrap_reg_width(r_d, wrap_ty, true, _x_th_13);
      }();
      const auto s3 = al_if(al_truthy(need_save_rcx), [&]() { return xa_be_x64_emit(al_list(int64_t{2}, int64_t{1}, int64_t{5}, tmp1), s2); }, [&]() { return s2; });
      [[maybe_unused]] const auto _x_th_1 = s3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp0), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lb([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.bitcast")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto dty = al_str(d0_ty);
    if (al_equal(dty, "f64") &&
      (xa_be_x64_op_xmm_id(d0_xloc) >= int64_t{0}) &&
      (al_eq(xa_air_v_op_tag(src_op), al_sym("imm-i")) ||
        al_eq(xa_air_v_op_tag(src_op), al_sym("imm-f")))) {
      const auto a1 = xa_air_v_op_arg1(src_op);
      const auto bits = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("imm-f")), [&]() { return xa_be_a64_imm_f_bits(a1); }, [&]() { return a1; });
      return xa_be_x64_emit_f64_bits_xmm(bits, xa_be_x64_op_xmm_id(d0_xloc), st);
    } else if (al_equal(dty, "f32") && al_eq(xa_air_v_op_tag(src_op), al_sym("imm-f"))) {
      const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
      const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
      const auto tmp0 = xa_be_x64_fr_tmp0(fr);
      const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
      const auto s1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, _x_th_1);
        return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_2);
      }();
      if (dx < int64_t{0}) {
        return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s1);
      } else {
        return s1;
      }
    } else if (al_equal(dty, "i32")) {
      const auto s1 = xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, nullptr, data_map, st);
      const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
      if (dg >= int64_t{0}) {
        return xa_be_x64_wrap_reg_width(dg, "i32", true, s1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(d0_xloc, int64_t{11}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_wrap_reg_width(int64_t{11}, "i32", true, _x_th_2);
        return xa_be_x64_store_gpr(d0_xloc, int64_t{11}, _x_th_3);
      }
    } else {
      return xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, nullptr, data_map, st);
    }
  } else if (al_equal(opstr, "l.bswap")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    const auto dty = al_str(d0_ty);
    if (al_equal(dty, "i8")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_wrap_reg_width(r_d, "i8", true, _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
    } else if (al_equal(dty, "i16")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{138}, r_d), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{35}, r_d, int64_t{16}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_wrap_reg_width(r_d, "i16", true, _x_th_4);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_5);
    } else if (al_equal(dty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{138}, r_d), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_wrap_reg_width(r_d, "i32", true, _x_th_3);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_4);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{207}, r_d), _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lc([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.clo.self")) {
    return st;
  } else if (al_equal(opstr, "l.ctz")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    const auto op_a = al_head(args);
    const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto src_r = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{11}; });
    const auto lzero_r = xa_be_x64_new_lbl(".Lctz0_", st);
    const auto lzero = al_head(lzero_r);
    const auto ldn_r = xa_be_x64_new_lbl(".Lctzd_", al_tail(lzero_r));
    const auto ldn = al_head(ldn_r);
    const auto st0 = [&]() -> AlVal {
      if (src_r == ag) {
        return al_tail(ldn_r);
      } else {
        return xa_be_x64_load_op_gpr(
          op_a,
          int64_t{11},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          al_tail(ldn_r)
        );
      }
    }();
    if (al_truthy(xa_be_x64_nz_ctz_p(ctx, d0))) {
      [[maybe_unused]] const auto _x_th_1 = al_if((r_d == src_r), [&]() { return st0; }, [&]() { return xa_be_x64_emit(al_list(int64_t{163}, r_d, r_d), st0); });
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{189}, r_d, src_r), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    } else if ((!(r_d == int64_t{11})) && (!(src_r == int64_t{11}))) {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{11}, int64_t{64}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{78}, r_d, src_r), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{76}, "e", r_d, int64_t{11}), _x_th_3);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_4);
    } else if (!(r_d == int64_t{11})) {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, r_d, int64_t{64}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{78}, int64_t{11}, int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{76}, "ne", r_d, int64_t{11}), _x_th_3);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_4);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{28}, src_r, src_r), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "e", lzero), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{78}, r_d, src_r), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{0}, lzero), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{4}, r_d, int64_t{64}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_7);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_8);
    }
  } else if (al_equal(opstr, "l.clz")) {
    return xa_be_x64_emit_clz_clean(d0_xloc, al_head(args), loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.cvt.i64.f64")) {
    const auto dx = xa_be_x64_op_gpr_id(d0_xloc);
    const auto r_d = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{11}; });
    const auto sx = xa_be_x64_v_op_xid(al_head(args), loc_map, vmap, fr);
    const auto tx = xa_be_x64_pick_xmm_temp(fr, nullptr);
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = [&]() -> AlVal {
      if (sx >= int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{93}, r_d, sx), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_xmm(al_head(args), tx, loc_map, vmap, fr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{93}, r_d, tx), _x_th_3);
        return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, _x_th_4);
      }
    }();
    return xa_be_x64_store_gpr(d0_xloc, r_d, s0);
  } else if (al_equal(opstr, "l.cvt.f64.i64")) {
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
        al_head(args),
        int64_t{11},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{92}, tx, int64_t{11}), _x_th_2);
      return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
    }();
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cvt.f32.f64")) {
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(al_head(args), tx, loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{117}, tx, tx), _x_th_2);
      return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
    }();
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cvt.f64.f32")) {
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(al_head(args), tx, loc_map, vmap, fr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{116}, tx, tx), _x_th_2);
      return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
    }();
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cas")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return al_str(d0_ty); });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    if (al_equal(mty, "b1") ||
      al_equal(mty, "i8") ||
      al_equal(mty, "i16") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "f32")) {
      return xa_be_x64_emit_sub64_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st);
    } else {
      const auto s1 = xa_be_x64_emit_cas64_core(
        d0_xloc,
        al_nth(int64_t{0}, rem),
        al_nth(int64_t{1}, rem),
        al_nth(int64_t{2}, rem),
        al_nth(int64_t{3}, rem),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
      if (xa_list_len(dsts) >= int64_t{2}) {
        const auto d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
        const auto d1g = xa_be_x64_op_gpr_id(d1_xloc);
        if (d1g >= int64_t{0}) {
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{140}, "e", d1g), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{141}, d1g), _x_th_2);
        } else {
          const auto t0 = xa_be_x64_pick_gpr_temp(al_list(int64_t{0}));
          const auto tmp0 = xa_be_x64_fr_tmp0(fr);
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{140}, "e", t0), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{141}, t0), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_be_x64_store_gpr(d1_xloc, t0, _x_th_4);
          return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp0), _x_th_5);
        }
      } else {
        return s1;
      }
    }
  } else if (al_equal(opstr, "l.cycles")) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{68}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{2}, int64_t{32}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{0}, int64_t{2}), _x_th_3);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_4);
  } else if (al_equal(opstr, "l.cpu.has")) {
    return xa_be_x64_emit_cpu_has(d0_xloc, args, fr, st);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lf(auto ins, [[maybe_unused]] auto ipos, auto air_fn, auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.fix.word")) {
    if (al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")) ||
      al_truthy(xa_be_x64_op_shl3_p(al_head(args), air_fn))) {
      return xa_be_x64_move_op_to_xloc(
        d0_xloc,
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      );
    } else {
      const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, r_d, int64_t{-8}), _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
    }
  } else if (al_equal(opstr, "l.fp.get")) {
    return xa_be_x64_store_gpr(d0_xloc, int64_t{5}, st);
  } else if (al_equal(opstr, "l.fadd")) {
    const auto f32_p = al_equal(al_str(d0_ty), "f32");
    return xa_be_x64_emit_xmm_binop_ex(
      (al_truthy(f32_p) ? int64_t{118} : int64_t{86}),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      (al_truthy(f32_p) ? "f32" : "f64"),
      nullptr,
      nullptr
    );
  } else if (al_equal(opstr, "l.fsub")) {
    const auto f32_p = al_equal(al_str(d0_ty), "f32");
    return xa_be_x64_emit_xmm_binop_ex(
      int64_t{87},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      (al_truthy(f32_p) ? "f32" : "f64"),
      f32_p,
      nullptr
    );
  } else if (al_equal(opstr, "l.fmul")) {
    const auto f32_p = al_equal(al_str(d0_ty), "f32");
    return xa_be_x64_emit_xmm_binop_ex(
      (al_truthy(f32_p) ? int64_t{119} : int64_t{88}),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      (al_truthy(f32_p) ? "f32" : "f64"),
      nullptr,
      nullptr
    );
  } else if (al_equal(opstr, "l.fdiv")) {
    const auto f32_p = al_equal(al_str(d0_ty), "f32");
    return xa_be_x64_emit_xmm_binop_ex(
      int64_t{89},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      (al_truthy(f32_p) ? "f32" : "f64"),
      f32_p,
      nullptr
    );
  } else if (al_equal(opstr, "l.fsqrt")) {
    const auto f32_p = al_equal(al_str(d0_ty), "f32");
    const auto ety = (al_truthy(f32_p) ? "f32" : "f64");
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
    const auto s1 = xa_be_x64_load_op_xmm_typed(al_head(args), ety, tx, loc_map, vmap, fr, data_map, s0);
    const auto s2 = al_if(al_truthy(f32_p), [&]() { return xa_be_x64_emit(al_list(int64_t{116}, tx, tx), s1); }, [&]() { return s1; });
    const auto s3 = xa_be_x64_emit(al_list(int64_t{90}, tx, tx), s2);
    const auto s4 = al_if(al_truthy(f32_p), [&]() { return xa_be_x64_emit(al_list(int64_t{117}, tx, tx), s3); }, [&]() { return s3; });
    const auto s5 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s4);
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s5);
    } else {
      return s5;
    }
  } else if (al_equal(opstr, "l.ffloor") || al_equal(opstr, "l.fceil") || al_equal(opstr, "l.ftrunc")) {
    [[maybe_unused]] const auto _req = xa_be_x64_fpx_require(ins, "sse41");
    const auto imm = [&]() -> AlVal {
      if (al_equal(opstr, "l.ffloor")) {
        return int64_t{9};
      } else if (al_equal(opstr, "l.fceil")) {
        return int64_t{10};
      } else {
        return int64_t{11};
      }
    }();
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, st); }, [&]() { return st; });
    const auto s1 = xa_be_x64_load_op_xmm_typed(al_head(args), "f64", tx, loc_map, vmap, fr, data_map, s0);
    const auto s2 = xa_be_x64_emit(al_list(int64_t{262}, tx, tx, imm), s1);
    const auto s3 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s2);
    if (dx < int64_t{0}) {
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, s3);
    } else {
      return s3;
    }
  } else if (al_equal(opstr, "l.fma") || al_equal(opstr, "l.fmsub")) {
    return xa_be_x64_lower_fma_op(ins, opstr, ctx, st);
  } else if (al_equal(opstr, "l.f16.widen") || al_equal(opstr, "l.f16.narrow")) {
    return xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.fcmp")) {
    return xa_be_x64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.fmin") || al_equal(opstr, "l.fmax")) {
    return xa_be_x64_emit_fminmax(opstr, d0_xloc, args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.fence")) {
    return xa_be_x64_emit_fence(ins, args, fr, st);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lm([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.mul")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{37},
      int64_t{77},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_str(d0_ty),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.mul.ovf")) {
    const auto d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
    return xa_be_x64_emit_alu_ovf(
      int64_t{37},
      "o",
      d0_xloc,
      d1_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.mulh")) {
    return xa_be_x64_emit_mul_wide(
      int64_t{64},
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      nullptr,
      d0_xloc,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.memcpy")) {
    const auto len_op = al_nth(int64_t{2}, args);
    const auto imm_len_p = al_eq(xa_air_v_op_tag(len_op), al_sym("imm-i"));
    const auto imm_n = al_if(al_truthy(imm_len_p), [&]() { return xa_air_v_op_arg1(len_op); }, [&]() { return int64_t{0}; });
    if (al_truthy(imm_len_p) && (imm_n <= int64_t{0})) {
      return st;
    } else if (al_truthy(imm_len_p) && (imm_n <= int64_t{64})) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
        al_list(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)),
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit_memcpy_imm(int64_t{0}, imm_n, _x_th_2);
    } else {
      const auto lq_r = xa_be_x64_new_lbl(".Lmcpq_", st);
      const auto lq = al_head(lq_r);
      const auto lb_r = xa_be_x64_new_lbl(".Lmcpb_", al_tail(lq_r));
      const auto lb = al_head(lb_r);
      const auto lbt_r = xa_be_x64_new_lbl(".Lmcpt_", al_tail(lb_r));
      const auto lbt = al_head(lbt_r);
      const auto lrep_r = xa_be_x64_new_lbl(".Lmcpr_", al_tail(lbt_r));
      const auto lrep = al_head(lrep_r);
      const auto ldn_r = xa_be_x64_new_lbl(".Lmcdn_", al_tail(lrep_r));
      const auto ldn = al_head(ldn_r);
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
        args,
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{2}, int64_t{2}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "le", ldn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{2}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{1}, int64_t{64}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lrep), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{35}, int64_t{1}, int64_t{3}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{5}, "e", lbt), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{0}, lq), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{0}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{11}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{6}, int64_t{8}), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{7}, int64_t{8}), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{1}, int64_t{1}), _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lq), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{0}, lbt), _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{2}, int64_t{7}), _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit(al_list(int64_t{5}, "e", ldn), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = xa_be_x64_emit(al_list(int64_t{0}, lb), _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = xa_be_x64_emit(al_list(int64_t{38}, int64_t{11}, int64_t{6}, int64_t{0}), _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, int64_t{0}, int64_t{11}), _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{6}, int64_t{1}), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{7}, int64_t{1}), _x_th_23);
      [[maybe_unused]] const auto _x_th_25 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{2}, int64_t{1}), _x_th_24);
      [[maybe_unused]] const auto _x_th_26 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lb), _x_th_25);
      [[maybe_unused]] const auto _x_th_27 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_26);
      [[maybe_unused]] const auto _x_th_28 = xa_be_x64_emit(al_list(int64_t{0}, lrep), _x_th_27);
      [[maybe_unused]] const auto _x_th_29 = xa_be_x64_emit(al_list(int64_t{35}, int64_t{1}, int64_t{3}), _x_th_28);
      [[maybe_unused]] const auto _x_th_30 = xa_be_x64_emit(al_list(int64_t{55}), _x_th_29);
      [[maybe_unused]] const auto _x_th_31 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{2}, int64_t{7}), _x_th_30);
      [[maybe_unused]] const auto _x_th_32 = xa_be_x64_emit(al_list(int64_t{5}, "e", ldn), _x_th_31);
      [[maybe_unused]] const auto _x_th_33 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{2}), _x_th_32);
      [[maybe_unused]] const auto _x_th_34 = xa_be_x64_emit(al_list(int64_t{54}), _x_th_33);
      return xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_34);
    }
  } else if (al_equal(opstr, "l.memset")) {
    const auto lqw_r = xa_be_x64_new_lbl(".Lmsqw_", st);
    const auto lqw = al_head(lqw_r);
    const auto ltl_r = xa_be_x64_new_lbl(".Lmstl_", al_tail(lqw_r));
    const auto ltl = al_head(ltl_r);
    const auto lb_r = xa_be_x64_new_lbl(".Lmset_", al_tail(ltl_r));
    const auto lb = al_head(lb_r);
    const auto lrep_r = xa_be_x64_new_lbl(".Lmsr_", al_tail(lb_r));
    const auto lrep = al_head(lrep_r);
    const auto ldn_r = xa_be_x64_new_lbl(".Lmsdn_", al_tail(lrep_r));
    const auto ldn = al_head(ldn_r);
    [[maybe_unused]] const auto _x_th_1 = al_tail(ldn_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
      args,
      nullptr,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{2}, int64_t{2}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{5}, "le", ldn), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{2}, int64_t{8}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{5}, "l", ltl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{6}, int64_t{255}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{4}, int64_t{0}, int64_t{72340172838076673LL}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{37}, int64_t{0}, int64_t{6}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{2}, int64_t{64}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{5}, "ae", lrep), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{0}, lqw), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{7}, int64_t{8}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{2}, int64_t{8}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{2}, int64_t{8}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{5}, "ge", lqw), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_x64_emit(al_list(int64_t{0}, ltl), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = xa_be_x64_emit(al_list(int64_t{28}, int64_t{2}, int64_t{2}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = xa_be_x64_emit(al_list(int64_t{5}, "e", ldn), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = xa_be_x64_emit(al_list(int64_t{0}, lb), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = xa_be_x64_emit(al_list(int64_t{39}, int64_t{7}, int64_t{0}, int64_t{6}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = xa_be_x64_emit(al_list(int64_t{11}, int64_t{7}, int64_t{1}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{2}, int64_t{1}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lb), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = xa_be_x64_emit(al_list(int64_t{0}, lrep), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = xa_be_x64_emit(al_list(int64_t{35}, int64_t{1}, int64_t{3}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = xa_be_x64_emit(al_list(int64_t{244}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{2}, int64_t{7}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = xa_be_x64_emit(al_list(int64_t{5}, "e", ldn), _x_th_31);
    [[maybe_unused]] const auto _x_th_33 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{2}), _x_th_32);
    [[maybe_unused]] const auto _x_th_34 = xa_be_x64_emit(al_list(int64_t{243}), _x_th_33);
    return xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_34);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lx([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.xor")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{27},
      int64_t{33},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_str(d0_ty),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return al_str(d0_ty); });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    if (al_equal(mty, "b1") ||
      al_equal(mty, "i8") ||
      al_equal(mty, "i16") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "f32")) {
      return xa_be_x64_emit_sub64_atomic(
        (al_equal(opstr, "l.xchg") ? "xchg" : "xadd"),
        mty,
        dsts,
        rem,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      const auto op_base = al_nth(int64_t{0}, rem);
      const auto op_off = al_nth(int64_t{1}, rem);
      const auto op_val = al_nth(int64_t{2}, rem);
      const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
      const auto t0 = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return xa_be_x64_pick_gpr_temp(nullptr); });
      const auto tmp0 = xa_be_x64_fr_tmp0(fr);
      const auto lck_op = (al_equal(opstr, "l.xchg") ? int64_t{73} : int64_t{72});
      const auto s0 = al_if((dg < int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, tmp0, t0), st); }, [&]() { return st; });
      const auto s1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_addr_add(
          int64_t{11},
          op_base,
          op_off,
          loc_map,
          vmap,
          fr,
          data_map,
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(lck_op, int64_t{11}, int64_t{0}, t0), _x_th_3);
        return xa_be_x64_store_gpr(d0_xloc, t0, _x_th_4);
      }();
      if (dg < int64_t{0}) {
        return xa_be_x64_emit(al_list(int64_t{2}, t0, int64_t{5}, tmp0), s1);
      } else {
        return s1;
      }
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lz([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.zext")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto sty = al_str(xa_air_v_op_type(src_op, valtbl));
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    const auto st1 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, st);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (!(al_equal(sty, "b1"))) {
        return xa_be_x64_wrap_reg_width(r_d, sty, nullptr, st1);
      } else if (al_truthy(xa_air_opt_l_cmp_result_p(src_op, valtbl))) {
        return st1;
      } else {
        return xa_be_x64_emit(al_list(int64_t{31}, r_d, int64_t{1}), st1);
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_1);
    return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lu(auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.ult")) {
    return xa_be_x64_emit_cmp_b1(
      "b",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.ule")) {
    return xa_be_x64_emit_cmp_b1(
      "be",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.ugt")) {
    return xa_be_x64_emit_cmp_b1(
      "a",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.uge")) {
    return xa_be_x64_emit_cmp_b1(
      "ae",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem")) {
    return xa_be_x64_leaf_tag_div(
      data_map,
      d0,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      st,
      xa_be_x64_emit_divrem(
        opstr,
        d0_ty,
        d0_xloc,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        xa_air_inst_attrs(ins),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      )
    );
  } else if (al_equal(opstr, "l.umulh")) {
    return xa_be_x64_emit_mul_wide(
      int64_t{63},
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      nullptr,
      d0_xloc,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate).
[[nodiscard]] AlVal xa_be_x64_emit_divrem_signed(auto rem_p, auto wty, auto dst_xloc, auto op_a, auto st1) {
  const auto res_r = (al_truthy(rem_p) ? int64_t{2} : int64_t{0});
  const auto no_min_ovf = (al_equal(wty, "i64") &&
    al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(op_a)) &&
    (!al_is_f64(xa_air_v_op_arg1(op_a))) &&
    (!(xa_air_opt_kb_wrap(xa_air_v_op_arg1(op_a)) == int64_t{-9223372036854775807LL-1})));
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(no_min_ovf)) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{52}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{66}, int64_t{11}), _x_th_2);
      return xa_be_x64_wrap_reg_width(res_r, wty, true, _x_th_3);
    } else {
      const auto l1 = xa_be_x64_new_lbl(".Ldivok_", st1);
      const auto lok = al_head(l1);
      const auto l2 = xa_be_x64_new_lbl(".Ldivdn_", al_tail(l1));
      const auto ldn = al_head(l2);
      [[maybe_unused]] const auto _x_th_1 = al_tail(l2);
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{10}, int64_t{11}, int64_t{-1}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lok), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_list(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, int64_t{2}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{5}, "ne", lok), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(
        al_list(
          int64_t{4},
          res_r,
          (al_truthy(rem_p) ? int64_t{0} : int64_t{-9223372036854775807LL-1})
        ),
        _x_th_6
      );
      [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{7}, ldn), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{0}, lok), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{52}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{66}, int64_t{11}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = xa_be_x64_emit(al_list(int64_t{0}, ldn), _x_th_11);
      return xa_be_x64_wrap_reg_width(res_r, wty, true, _x_th_12);
    }
  }();
  return xa_be_x64_store_gpr(dst_xloc, res_r, st2);
}

/// `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lp([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.ptr.add")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{23},
      int64_t{11},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      "i64",
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.ptr.to.i64")) {
    return xa_be_x64_move_op_to_xloc(
      d0_xloc,
      al_head(args),
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.popcnt")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    const auto dty = al_str(d0_ty);
    const auto op_a = al_head(args);
    const auto ag = al_if((al_truthy(xa_be_x64_w64_p(dty)) && al_eq(xa_air_v_op_tag(op_a), al_sym("var"))), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    if (ag >= int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{69}, r_d, ag), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    } else {
      const auto s0 = xa_be_x64_load_op_gpr(op_a, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, st);
      const auto s1 = [&]() -> AlVal {
        if (al_equal(dty, "i8")) {
          return xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{255}), s0);
        } else if (al_equal(dty, "i16")) {
          return xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{65535}), s0);
        } else if (al_equal(dty, "i32")) {
          return xa_be_x64_emit(al_list(int64_t{56}, int64_t{11}, int64_t{11}), s0);
        } else {
          return s0;
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{69}, r_d, int64_t{11}), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ln([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.ne")) {
    return xa_be_x64_emit_cmp_b1(
      "ne",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.not")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{62}, r_d), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_3);
    return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_4);
  } else if (al_equal(opstr, "l.neg")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(al_head(args), r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{61}, r_d), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_3);
    return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_4);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_lt([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.tag")) {
    const auto op_a = al_nth(int64_t{0}, args);
    const auto tg = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
    const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    if (tg == int64_t{0}) {
      return xa_be_x64_move_op_to_xloc(d0_xloc, op_a, loc_map, vmap, fr, nullptr, data_map, st);
    } else if ((ag >= int64_t{0}) && (!(r_d == ag)) && al_truthy(xa_be_x64_i32_fits(tg))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{14}, r_d, ag, tg), _x_th_1);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{11}, r_d, tg), _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
    }
  } else if (al_equal(opstr, "l.tc.load")) {
    return xa_be_x64_emit_tc_load(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.tc.store")) {
    return xa_be_x64_emit_tc_store(args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.trunc")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    if (al_eq(xa_air_v_op_tag(src_op), al_sym("imm-i"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
        al_list(
          int64_t{4},
          r_d,
          xa_be_x64_fold_trunc_imm(xa_air_v_op_arg1(src_op), al_str(d0_ty))
        ),
        _x_th_1
      );
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_wrap_reg_width(r_d, al_str(d0_ty), true, _x_th_2);
      return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ls(auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.store") || al_equal(opstr, "l.store.vol")) {
    return xa_be_x64_emit_store(args, nullptr, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.sub")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{24},
      int64_t{12},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_str(d0_ty),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.shl")) {
    return xa_be_x64_emit_shift(
      int64_t{34},
      int64_t{57},
      "shl",
      al_str(d0_ty),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.shr")) {
    return xa_be_x64_emit_shift(
      int64_t{35},
      int64_t{58},
      "shr",
      al_str(d0_ty),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.sar")) {
    return xa_be_x64_emit_shift(
      int64_t{36},
      int64_t{67},
      "sar",
      al_str(d0_ty),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.storex")) {
    return xa_be_x64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.store.wb")) {
    return xa_be_x64_emit_store_wb(args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.select")) {
    return xa_be_x64_emit_select(
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.sym.addr")) {
    const auto lbl = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, r_d, lbl), _x_th_1);
    return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
  } else if (al_equal(opstr, "l.sext")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto sty = al_str(xa_air_v_op_type(src_op, valtbl));
    const auto w = [&]() -> AlVal {
      if (al_equal(sty, "i8")) {
        return int64_t{8};
      } else if (al_equal(sty, "i16")) {
        return int64_t{16};
      } else if (al_equal(sty, "i32")) {
        return int64_t{32};
      } else {
        return int64_t{0};
      }
    }();
    const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
    const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
    const auto sg = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    if (w > int64_t{0}) {
      if (sg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{145}, w, r_d, sg), _x_th_1);
        return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{145}, w, r_d, r_d), _x_th_2);
        return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
      }
    } else {
      return xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, nullptr, data_map, st);
    }
  } else if (al_equal(opstr, "l.sub.ovf") || al_equal(opstr, "l.sub.c")) {
    const auto d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
    return xa_be_x64_emit_alu_ovf(
      int64_t{24},
      (al_equal(opstr, "l.sub.c") ? "b" : "o"),
      d0_xloc,
      d1_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem")) {
    return xa_be_x64_leaf_tag_div(
      data_map,
      d0,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      st,
      xa_be_x64_emit_divrem(
        opstr,
        d0_ty,
        d0_xloc,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        xa_air_inst_attrs(ins),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      )
    );
  } else if (al_equal(opstr, "l.store.rel") || al_equal(opstr, "l.store.sc")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "i64"; });
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    if (al_equal(mty, "i16")) {
      return xa_be_x64_emit_sub64_atomic(
        "store",
        "i16",
        nullptr,
        rem,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    } else {
      return xa_be_x64_emit_store(
        args,
        al_equal(opstr, "l.store.sc"),
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    }
  } else if (al_equal(opstr, "l.sys")) {
    const auto sys_regs = sexp("rax", "rdi", "rsi", "rdx", "r10", "r8", "r9");
    const auto a0 = al_head(args);
    const auto sys_args = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))) {
        const auto sname = al_string_downcase(xa_air_v_op_arg1(a0));
        const auto snum = xa_be_x64_sys_num(sname);
        if (al_is_null(snum)) {
          throw std::runtime_error(al_str(al_cat("Unknown Linux x86-64 syscall name in l.sys: ", sname)));
        } else {
          return al_cons(al_list(al_sym("imm-i"), snum), al_tail(args));
        }
      } else {
        return args;
      }
    }();
    const auto sp = xa_be_x64_mv_reg_pairs_typed(
      sys_args,
      sys_regs,
      nullptr,
      loc_map,
      vmap,
      nullptr,
      nullptr
    );
    const auto movs = al_if(al_is_null(al_head(sp)), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(al_head(sp), "r11"); });
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("Syscall parcopy error: ", al_nth(int64_t{1}, movs))));
      } else {
        return xa_be_x64_emit_parcopy_movs(movs, fr, st);
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_imm_typed_args(al_tail(sp), loc_map, vmap, fr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{53}), _x_th_2);
    return xa_be_x64_store_gpr(d0_xloc, int64_t{0}, _x_th_3);
  } else if (al_equal(opstr, "l.spin-hint")) {
    return xa_be_x64_emit(al_list(int64_t{75}), st);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_la(auto ins, auto ipos, [[maybe_unused]] auto air_fn, auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.add")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{23},
      int64_t{11},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_str(d0_ty),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.and")) {
    return xa_be_x64_emit_alu_gpr(
      int64_t{26},
      int64_t{31},
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      al_str(d0_ty),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.alloc")) {
    return xa_be_x64_emit_alloc(
      d0_xloc,
      args,
      xa_air_inst_attrs(ins),
      nullptr,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      xa_be_x64_csp_saves(ctx, ipos),
      st
    );
  } else if (al_equal(opstr, "l.addr")) {
    const auto r_d = al_if((xa_be_x64_op_gpr_id(d0_xloc) >= int64_t{0}), [&]() { return xa_be_x64_op_gpr_id(d0_xloc); }, [&]() { return int64_t{11}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      r_d,
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, r_d, int64_t{-8}), _x_th_2);
    return xa_be_x64_store_gpr(d0_xloc, r_d, _x_th_3);
  } else if (al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.add.c")) {
    const auto d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(int64_t{1}, dsts)), loc_map, vmap, fr);
    return xa_be_x64_emit_alu_ovf(
      int64_t{23},
      (al_equal(opstr, "l.add.c") ? "b" : "o"),
      d0_xloc,
      d1_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.alloc.fill")) {
    return xa_be_x64_emit_alloc(
      d0_xloc,
      args,
      xa_air_inst_attrs(ins),
      true,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      nullptr,
      st
    );
  } else if (al_equal(opstr, "l.alloca")) {
    const auto dname = al_str(xa_air_v_dst_name(d0));
    const auto aoff = al_get(xa_be_x64_fr_alloca_map(fr), dname);
    if (al_is_null(aoff)) {
      throw std::runtime_error(al_str(al_cat("Missing alloca frame slot for: ", dname)));
    } else {
      const auto eff_off = (xa_be_x64_fr_alloca_base(fr) + aoff);
      const auto dg = xa_be_x64_op_gpr_id(d0_xloc);
      const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{11}; });
      const auto st1 = [&]() -> AlVal {
        if (al_truthy(xa_be_x64_i32_fits(eff_off))) {
          return xa_be_x64_emit(al_list(int64_t{14}, r_d, int64_t{5}, eff_off), st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{4}, r_d, eff_off), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{23}, r_d, int64_t{5}), _x_th_2);
        }
      }();
      return xa_be_x64_store_gpr(d0_xloc, r_d, st1);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_ll([[maybe_unused]] auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "l.load") || al_equal(opstr, "l.load.imm")) {
    return xa_be_x64_emit_load(d0_xloc, args, d0_ty, nullptr, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.loadx")) {
    return xa_be_x64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "l.lt")) {
    return xa_be_x64_emit_cmp_b1(
      "l",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.le")) {
    return xa_be_x64_emit_cmp_b1(
      "le",
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc")) {
    return xa_be_x64_emit_load(
      d0_xloc,
      args,
      d0_ty,
      (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_v(auto ins, [[maybe_unused]] auto ipos, [[maybe_unused]] auto air_fn, [[maybe_unused]] auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, [[maybe_unused]] auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, auto d0_ty, auto d0_xloc) {
  const auto fast = xa_be_x64_emit_v_fast(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st);
  if (!al_is_null(fast)) {
    return fast;
  } else if (al_equal(opstr, "v.pack") && al_truthy(xa_be_x64_wide_ty_p(d0_ty))) {
    const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto ax = al_if(al_is_pair(rem), [&]() { return xa_be_x64_v_op_xid(al_nth(int64_t{0}, rem), loc_map, vmap, fr); }, [&]() { return int64_t{-1}; });
    const auto bx = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_be_x64_v_op_xid(al_nth(int64_t{1}, rem), loc_map, vmap, fr); }, [&]() { return int64_t{-1}; });
    if ((dx >= int64_t{0}) && (ax >= int64_t{0}) && (bx >= int64_t{0})) {
      return xa_be_x64_emit(al_list(int64_t{257}, dx, ax, bx, int64_t{1}), st);
    } else {
      throw std::runtime_error(al_str(al_cat("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst ", al_format_sexp(d0_xloc))));
    }
  } else if (al_equal(opstr, "v.extract") &&
    al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl)) &&
    al_is_pair(d0_ty) &&
    al_eq(al_head(d0_ty), al_sym("vec")) &&
    (xa_be_x64_v_bytes(d0_ty) == int64_t{16}) &&
    al_truthy([&]() -> AlVal {
      const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
      const auto sx = al_if(al_is_pair(rem), [&]() { return xa_be_x64_v_op_xid(al_nth(int64_t{0}, rem), loc_map, vmap, fr); }, [&]() { return int64_t{-1}; });
      const auto k = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, rem)); }, [&]() { return int64_t{-1}; });
      return ((sx >= int64_t{0}) && ((k == int64_t{0}) || (k == int64_t{1})));
    }())) {
    const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto sx = xa_be_x64_v_op_xid(al_nth(int64_t{0}, rem), loc_map, vmap, fr);
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, rem));
    if (k == int64_t{0}) {
      return xa_be_x64_store_xmm(d0_xloc, sx, fr, st);
    } else {
      const auto tx = xa_be_x64_pick_xmm_temp(fr, al_list(sx));
      const auto tmp0 = xa_be_x64_fr_tmp0(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, tx, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{112}, tx, sx, int64_t{1}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
      return xa_be_x64_emit_xmm_tmp_rest(fr, tx, int64_t{5}, tmp0, _x_th_4);
    }
  } else if (al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl))) {
    throw std::runtime_error(al_str(al_cat("x64 SIMD: 256-bit ", al_cat(opstr, al_cat(" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst ", al_cat(al_format_sexp(d0_xloc), al_cat(" args ", al_format_sexp(args))))))));
  } else if (al_equal(opstr, "v.load")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    return xa_be_x64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.store")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto vty = al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); });
    return xa_be_x64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.div")) {
    return xa_be_x64_emit_v_binop(opstr, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.sqrt")) {
    return xa_be_x64_emit_v_sqrt_mem(d0_xloc, al_head(args), loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.sdot")) {
    return xa_be_x64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.f16.widen") || al_equal(opstr, "v.f16.narrow")) {
    return xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.fma")) {
    return xa_be_x64_emit_v_fma(ins, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.movemask")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    return xa_be_x64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh")) {
    const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
    return xa_be_x64_emit_xmm_binop_ex(
      (al_equal(opstr, "v.packh") ? int64_t{102} : int64_t{101}),
      d0_xloc,
      al_nth(int64_t{0}, rem),
      al_nth(int64_t{1}, rem),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      "f64",
      nullptr,
      true
    );
  } else if (al_equal(opstr, "v.broadcast")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    return xa_be_x64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.reduce")) {
    return xa_be_x64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.or") || al_equal(opstr, "v.and") || al_equal(opstr, "v.xor")) {
    return xa_be_x64_emit_xmm_binop_ex(
      [&]() -> AlVal {
        if (al_equal(opstr, "v.or")) {
          return int64_t{83};
        } else if (al_equal(opstr, "v.and")) {
          return int64_t{195};
        } else {
          return int64_t{168};
        }
      }(),
      d0_xloc,
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      loc_map,
      vmap,
      fr,
      data_map,
      st,
      "i64",
      nullptr,
      true
    );
  } else if (al_equal(opstr, "v.widen")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src_op = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    return xa_be_x64_emit_v_widen_mem(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "v.extract")) {
    const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto src_op = al_nth(int64_t{0}, rem);
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, rem));
    const auto s_xloc = al_if(al_eq(xa_air_v_op_tag(src_op), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr); }, [&]() { return nullptr; });
    const auto sx = al_if(al_is_null(s_xloc), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_op_xmm_id(s_xloc); });
    const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
    const auto f64_p = (al_equal(al_str(d0_ty), "f64") && ((k == int64_t{0}) || (k == int64_t{1})));
    if (al_truthy(f64_p) && (k == int64_t{0}) && (sx >= int64_t{0})) {
      return xa_be_x64_store_xmm(d0_xloc, sx, fr, st);
    } else if (al_truthy(f64_p) &&
      al_is_pair(s_xloc) &&
      (al_eq(al_head(s_xloc), al_sym("mem")) || al_eq(al_head(s_xloc), al_sym("mem-simd"))) &&
      al_is_int(al_tail(s_xloc)) &&
      (dx >= int64_t{0})) {
      return xa_be_x64_emit(
        al_list(
          int64_t{95},
          dx,
          int64_t{5},
          al_fx_add(al_tail(s_xloc), al_fx_mul(k, int64_t{8}))
        ),
        st
      );
    } else if (al_truthy(f64_p) &&
      al_is_pair(s_xloc) &&
      (al_eq(al_head(s_xloc), al_sym("mem")) || al_eq(al_head(s_xloc), al_sym("mem-simd"))) &&
      al_is_int(al_tail(s_xloc)) &&
      al_truthy(xa_be_x64_xmm_free_p(fr, int64_t{15}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
        al_list(
          int64_t{95},
          int64_t{15},
          int64_t{5},
          al_fx_add(al_tail(s_xloc), al_fx_mul(k, int64_t{8}))
        ),
        _x_th_1
      );
      return xa_be_x64_store_xmm(d0_xloc, int64_t{15}, fr, _x_th_2);
    } else if (al_truthy(f64_p) &&
      (k == int64_t{1}) &&
      (sx >= int64_t{0}) &&
      (dx < int64_t{0}) &&
      al_truthy(xa_be_x64_xmm_free_p(fr, int64_t{15}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, int64_t{15}, sx), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{102}, int64_t{15}, int64_t{15}), _x_th_2);
      return xa_be_x64_store_xmm(d0_xloc, int64_t{15}, fr, _x_th_3);
    } else {
      return xa_be_x64_emit_v_extract_mem(
        src_op,
        k,
        d0_xloc,
        d0_ty,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        st
      );
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_lower_inst_op_h([[maybe_unused]] auto ins, auto ipos, [[maybe_unused]] auto air_fn, auto ctx, auto st, auto opstr, [[maybe_unused]] auto c0, [[maybe_unused]] auto c2, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl, [[maybe_unused]] auto has_d0, [[maybe_unused]] auto d0, [[maybe_unused]] auto d0_ty, auto d0_xloc) {
  if (al_equal(opstr, "h.const")) {
    return xa_be_x64_store_const_xloc(d0_xloc, al_head(args), true, data_map, st);
  } else if (al_equal(opstr, "h.refine")) {
    return xa_be_x64_move_op_to_xloc(
      d0_xloc,
      al_head(args),
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "h.clo.new")) {
    return xa_be_x64_emit_clo_new(d0_xloc, args, al_at_c<0>(ctx), loc_map, vmap, fr, data_map, st);
  } else if (al_equal(opstr, "h.mv.call")) {
    return xa_be_x64_emit_call_clo(dsts, args, loc_map, vmap, fr, valtbl, data_map, st);
  } else if (al_equal(opstr, "h.arena.enter")) {
    return xa_be_x64_emit(al_list(int64_t{9}, "rt_arena_enter"), st);
  } else if (al_equal(opstr, "h.arena.exit")) {
    return xa_be_x64_emit_arena_exit(
      dsts,
      args,
      ipos,
      al_at_c<5>(ctx),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_equal(opstr, "h.catch.enter")) {
    return xa_be_x64_emit_catch_enter(args, al_at_c<6>(ctx), al_at_c<7>(ctx), st);
  } else if (al_equal(opstr, "h.catch.exit")) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{70}, int64_t{11}, int64_t{208}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{71}, int64_t{208}, int64_t{11}), _x_th_3);
    return xa_be_x64_emit(al_list(int64_t{163}, int64_t{11}, int64_t{11}), _x_th_4);
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`.
[[nodiscard]] AlVal xa_be_x64_scrub_unused_mv_regs(auto xlocs, auto lives, auto mask, auto st) {
  if (al_is_null(xlocs)) {
    const auto st1 = al_if(((mask & int64_t{2}) == int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{163}, int64_t{1}, int64_t{1}), st); }, [&]() { return st; });
    const auto st2 = al_if(((mask & int64_t{4}) == int64_t{0}), [&]() { return xa_be_x64_emit(al_list(int64_t{163}, int64_t{2}, int64_t{2}), st1); }, [&]() { return st1; });
    if ((mask & int64_t{256}) == int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{163}, int64_t{8}, int64_t{8}), st2);
    } else {
      return st2;
    }
  } else {
    const auto g = al_if(al_truthy(al_head(lives)), [&]() { return xa_be_x64_op_gpr_id(al_head(xlocs)); }, [&]() { return int64_t{-1}; });
    return xa_be_x64_scrub_unused_mv_regs(
      al_tail(xlocs),
      al_tail(lives),
      al_if((g >= int64_t{0}), [&]() { return (mask | al_shl(int64_t{1}, g)); }, [&]() { return mask; }),
      st
    );
  }
}

/// `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
/// `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
[[nodiscard]] AlVal xa_be_x64_lower_call_op(auto ins, auto ctx, auto st, auto opstr, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl) {
  const auto rdsts = xa_be_x64_mv_live_dsts(dsts, al_at_c<8>(ctx));
  if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
    const auto cname = xa_air_v_callee_name(args);
    const auto flbl = xa_be_x64_fn_lbl(cname, al_at_c<0>(ctx));
    const auto exact_p = ((xa_list_len(rdsts) > int64_t{1}) &&
      (!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")))));
    const auto st0 = al_if(((xa_list_len(rdsts) > int64_t{1}) && (!al_truthy(exact_p))), [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st); }, [&]() { return st; });
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_fixed_args_setup(
        al_tail(args),
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_x64_emit(al_list(int64_t{9}, flbl), _x_th_2);
    }();
    if (al_truthy(exact_p)) {
      return xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1);
    } else {
      return xa_be_x64_mv_post_clear(
        dsts,
        rdsts,
        xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1)
      );
    }
  } else if (al_equal(opstr, "call.rt")) {
    return xa_be_x64_mv_post_clear(
      dsts,
      rdsts,
      xa_be_x64_emit_call_rt(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    );
  } else if (al_equal(opstr, "call.ext")) {
    const auto td = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
    return xa_be_x64_emit_call_ext_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st);
  } else if (al_equal(opstr, "call.ext.raw")) {
    const auto td = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
    return xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st);
  } else if (al_equal(opstr, "call.clo")) {
    return xa_be_x64_mv_post_clear(
      dsts,
      rdsts,
      xa_be_x64_emit_call_clo(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Unsupported AIR-L instruction in xa_be_x64: ", opstr)));
  }
}

/// Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`).
[[nodiscard]] int64_t xa_be_x64_lf_prep_mul_cnt(auto tdag, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto nd = al_vec_ref(tdag, i);
    return xa_be_x64_lf_prep_mul_cnt(
      tdag,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_eq(al_head(nd), al_sym("bin")) && al_eq(al_nth(int64_t{1}, nd), al_sym("mul"))), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_sc32_lanes(auto dst, auto base, auto u_idx, auto disp, auto lane0, int64_t j, auto acc) {
  if (j >= int64_t{4}) {
    return acc;
  } else {
    return xa_be_x64_lf_sc32_lanes(
      dst,
      base,
      u_idx,
      disp,
      lane0,
      al_fx_add(j, int64_t{1}),
      xa_rev_prepend(
        lane0,
        al_cons(al_list(int64_t{187}, dst, base, u_idx, (disp + al_fx_mul(int64_t{8}, j))), acc)
      )
    );
  }
}

/// Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
/// Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
[[nodiscard]] AlVal xa_be_x64_lf_build_sc32(auto lh, auto lf, auto u_idx, auto exit_live, auto orig_rev, auto cmod) {
  const auto kind = al_nth(int64_t{0}, lf);
  const auto cnt = al_nth(int64_t{1}, lf);
  const auto lim = al_nth(int64_t{2}, lf);
  const auto idx_r = al_nth(int64_t{3}, lf);
  const auto step = al_nth(int64_t{4}, lf);
  const auto base = al_nth(int64_t{5}, lf);
  const auto disp = al_nth(int64_t{6}, lf);
  const auto dst = al_nth(int64_t{15}, lf);
  const auto lane0 = al_nth(int64_t{16}, lf);
  const auto jlr_p = al_eq(kind, al_sym("jl-r"));
  const auto al = xa_be_x64_avx_alloc_lbls((al_truthy(jlr_p) ? int64_t{3} : int64_t{1}), cmod, nullptr);
  const auto ls = al_head(al);
  const auto cm1 = al_tail(al);
  const auto l_lp = al_nth(int64_t{0}, ls);
  const auto l_orig = al_if(al_truthy(jlr_p), [&]() { return al_nth(int64_t{1}, ls); }, [&]() { return nullptr; });
  const auto l_done = al_if(al_truthy(jlr_p), [&]() { return al_nth(int64_t{2}, ls); }, [&]() { return nullptr; });
  const auto p0 = al_list(al_list(int64_t{0}, lh));
  const auto p1 = al_if(al_truthy(jlr_p), [&]() { return al_cons(al_list(int64_t{5}, "o", l_orig), al_cons(al_list(int64_t{11}, u_idx, step), al_cons(al_list(int64_t{1}, u_idx, lim), p0))); }, [&]() { return p0; });
  const auto p2 = al_if((step == int64_t{256}), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p1)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p1); });
  const auto b0 = al_cons(al_list(int64_t{0}, l_lp), al_cons(sexp(int64_t{191}), p2));
  const auto b1 = xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, int64_t{0}, b0);
  const auto b2 = al_cons(al_list(int64_t{5}, "l", l_lp), al_cons(al_if(al_truthy(jlr_p), [&]() { return al_list(int64_t{22}, cnt, lim); }, [&]() { return al_list(int64_t{10}, cnt, lim); }), al_cons(al_list(int64_t{11}, cnt, step), al_cons(al_list(int64_t{11}, u_idx, int64_t{32}), b1))));
  const auto e1 = [&]() -> AlVal {
    if ((idx_r >= int64_t{0}) &&
      (step == int64_t{256}) &&
      (!((exit_live & al_shl(int64_t{1}, idx_r)) == int64_t{0}))) {
      return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), b2));
    } else {
      return b2;
    }
  }();
  if (!al_truthy(jlr_p)) {
    return al_cons(al_reverse(e1), cm1);
  } else {
    const auto sc = al_cons(al_list(int64_t{0}, l_orig), xa_append_fast(
      xa_be_x64_avx_retarget_sc(orig_rev, l_orig),
      al_list(al_list(int64_t{0}, l_done))
    ));
    return al_cons(xa_rev_prepend(al_cons(al_list(int64_t{7}, l_done), e1), sc), cm1);
  }
}

/// Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
/// Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_scan_fops(auto fops, auto ex, auto oy, auto zy) {
  if (al_is_null(fops)) {
    return al_list(al_reverse(ex), oy, zy);
  } else {
    const auto f = al_head(fops);
    const auto op = al_nth(int64_t{0}, f);
    const auto arg = al_nth(int64_t{1}, f);
    if (al_eq(op, al_sym("not"))) {
      return xa_be_x64_st_512_scan_fops(al_tail(fops), ex, true, zy);
    } else if (al_eq(op, al_sym("neg"))) {
      return xa_be_x64_st_512_scan_fops(al_tail(fops), ex, oy, true);
    } else if (al_eq(op, al_sym("shl")) || al_eq(op, al_sym("shr")) || al_eq(op, al_sym("ror"))) {
      if (al_is_int(arg) && (!al_is_f64(arg)) && (arg >= int64_t{0}) && (arg <= int64_t{63})) {
        return xa_be_x64_st_512_scan_fops(al_tail(fops), ex, oy, zy);
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("add")) ||
      al_eq(op, al_sym("sub")) ||
      al_eq(op, al_sym("xor")) ||
      al_eq(op, al_sym("and")) ||
      al_eq(op, al_sym("or")) ||
      al_eq(op, al_sym("mul"))) {
      if (al_eq(arg, al_sym("k"))) {
        return xa_be_x64_st_512_scan_fops(al_tail(fops), ex, oy, zy);
      } else if (al_is_pair(arg) &&
        (al_eq(al_head(arg), al_sym("reg")) || al_eq(al_head(arg), al_sym("imm")))) {
        return xa_be_x64_st_512_scan_fops(
          al_tail(fops),
          al_if(al_truthy(al_member(arg, ex)), [&]() { return ex; }, [&]() { return al_cons(arg, ex); }),
          oy,
          zy
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`).
// local
[[nodiscard]] AlVal xa_be_x64_st_512_bin(auto op, auto d, auto s1, auto s2) {
  if (al_eq(op, al_sym("mul"))) {
    return al_list(int64_t{264}, d, s1, s2);
  } else {
    return xa_be_x64_avx_v256_bin(op, d, s1, s2);
  }
}

/// Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_dec(auto cid, auto keep_y, auto tdag, auto rem, auto loc, auto free) {
  const auto r1 = al_fx_sub(al_vec_ref(rem, cid), int64_t{1});
  const auto rem1 = al_vec_set(rem, cid, r1);
  const auto tag = al_head(al_vec_ref(tdag, cid));
  if ((!(al_eq(tag, al_sym("inv")))) &&
    (!(al_eq(tag, al_sym("iv")))) &&
    (!(al_eq(tag, al_sym("acc")))) &&
    (r1 == int64_t{0}) &&
    (!(al_vec_ref(loc, cid) == keep_y))) {
    return al_cons(rem1, al_cons(al_vec_ref(loc, cid), free));
  } else {
    return al_cons(rem1, free);
  }
}

/// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_dies_p(auto cid, auto tdag, auto rem) {
  const auto tag = al_head(al_vec_ref(tdag, cid));
  return ((!(al_eq(tag, al_sym("inv")))) &&
    (!(al_eq(tag, al_sym("iv")))) &&
    (!(al_eq(tag, al_sym("acc")))) &&
    (al_vec_ref(rem, cid) == int64_t{1}));
}

/// Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_dag(int64_t i, int64_t n, auto tdag, auto rem, auto loc, auto inv_ys, int64_t oy, int64_t zy, auto free, auto acc) {
  if (i >= n) {
    return al_list(loc, free, acc);
  } else {
    const auto nd = al_vec_ref(tdag, i);
    const auto tag = al_head(nd);
    if (al_eq(tag, al_sym("inv"))) {
      return xa_be_x64_st_512_dag(
        al_fx_add(i, int64_t{1}),
        n,
        tdag,
        rem,
        al_vec_set(loc, i, al_vec_ref(inv_ys, al_nth(int64_t{1}, nd))),
        inv_ys,
        oy,
        zy,
        free,
        acc
      );
    } else if (al_eq(tag, al_sym("un"))) {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto ra = al_vec_ref(loc, a);
      const auto ru = xa_be_x64_st_512_dies_p(a, tdag, rem);
      if ((!al_truthy(ru)) && al_is_null(free)) {
        return nullptr;
      } else {
        const auto d = al_if(al_truthy(ru), [&]() { return ra; }, [&]() { return al_head(free); });
        const auto f1 = al_if(al_truthy(ru), [&]() { return free; }, [&]() { return al_tail(free); });
        const auto ins = al_if(al_eq(op, al_sym("not")), [&]() { return al_list(int64_t{113}, d, ra, oy); }, [&]() { return al_list(int64_t{249}, d, zy, ra); });
        const auto dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
        return xa_be_x64_st_512_dag(
          al_fx_add(i, int64_t{1}),
          n,
          tdag,
          al_head(dr),
          al_vec_set(loc, i, d),
          inv_ys,
          oy,
          zy,
          al_tail(dr),
          al_cons(ins, acc)
        );
      }
    } else if (al_eq(tag, al_sym("sh"))) {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto k = al_nth(int64_t{3}, nd);
      const auto ra = al_vec_ref(loc, a);
      const auto ru = xa_be_x64_st_512_dies_p(a, tdag, rem);
      if ((k < int64_t{0}) || (k > int64_t{63}) || ((!al_truthy(ru)) && al_is_null(free))) {
        return nullptr;
      } else {
        const auto d = al_if(al_truthy(ru), [&]() { return ra; }, [&]() { return al_head(free); });
        const auto f1 = al_if(al_truthy(ru), [&]() { return free; }, [&]() { return al_tail(free); });
        const auto a1 = [&]() -> AlVal {
          if (al_eq(op, al_sym("ror")) && (k == int64_t{0})) {
            if (d == ra) {
              return acc;
            } else {
              return al_cons(al_list(int64_t{174}, d, ra, ra), acc);
            }
          } else if (al_eq(op, al_sym("ror"))) {
            return al_cons(al_list(int64_t{265}, d, ra, al_fx_sub(int64_t{64}, k)), acc);
          } else if (al_eq(op, al_sym("shr"))) {
            return al_cons(al_list(int64_t{253}, d, ra, k), acc);
          } else {
            return al_cons(al_list(int64_t{254}, d, ra, k), acc);
          }
        }();
        const auto dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
        return xa_be_x64_st_512_dag(
          al_fx_add(i, int64_t{1}),
          n,
          tdag,
          al_head(dr),
          al_vec_set(loc, i, d),
          inv_ys,
          oy,
          zy,
          al_tail(dr),
          a1
        );
      }
    } else if (al_eq(tag, al_sym("bin"))) {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto b = al_nth(int64_t{3}, nd);
      const auto ra = al_vec_ref(loc, a);
      const auto rb = al_vec_ref(loc, b);
      const auto ra_ok = xa_be_x64_st_512_dies_p(a, tdag, rem);
      const auto rb_ok = al_and(
        (!al_truthy(ra_ok)),
        [&]() -> AlVal {
          return xa_be_x64_st_512_dies_p(b, tdag, rem);
        }
      );
      const auto ru = al_or(ra_ok, [&]() -> AlVal { return rb_ok; });
      if ((!al_truthy(ru)) && al_is_null(free)) {
        return nullptr;
      } else {
        const auto d = [&]() -> AlVal {
          if (al_truthy(ra_ok)) {
            return ra;
          } else if (al_truthy(rb_ok)) {
            return rb;
          } else {
            return al_head(free);
          }
        }();
        const auto f1 = al_if(al_truthy(ru), [&]() { return free; }, [&]() { return al_tail(free); });
        const auto a1 = al_cons(xa_be_x64_st_512_bin(op, d, ra, rb), acc);
        const auto d1 = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
        const auto d2 = xa_be_x64_st_512_dec(b, d, tdag, al_head(d1), loc, al_tail(d1));
        return xa_be_x64_st_512_dag(
          al_fx_add(i, int64_t{1}),
          n,
          tdag,
          al_head(d2),
          al_vec_set(loc, i, d),
          inv_ys,
          oy,
          zy,
          al_tail(d2),
          a1
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_fops(auto fops, int64_t ymm_v, int64_t res_y, int64_t oy, int64_t zy, auto fm, auto acc) {
  if (al_is_null(fops)) {
    return acc;
  } else {
    const auto f = al_head(fops);
    const auto op = al_nth(int64_t{0}, f);
    const auto arg = al_nth(int64_t{1}, f);
    const auto a1 = [&]() -> AlVal {
      if (al_eq(op, al_sym("not"))) {
        return al_cons(al_list(int64_t{113}, ymm_v, ymm_v, oy), acc);
      } else if (al_eq(op, al_sym("neg"))) {
        return al_cons(al_list(int64_t{249}, ymm_v, zy, ymm_v), acc);
      } else if (al_eq(op, al_sym("shl"))) {
        return al_cons(al_list(int64_t{254}, ymm_v, ymm_v, arg), acc);
      } else if (al_eq(op, al_sym("shr"))) {
        return al_cons(al_list(int64_t{253}, ymm_v, ymm_v, arg), acc);
      } else if (al_eq(op, al_sym("ror"))) {
        if (arg == int64_t{0}) {
          return acc;
        } else {
          return al_cons(al_list(int64_t{265}, ymm_v, ymm_v, al_fx_sub(int64_t{64}, arg)), acc);
        }
      } else if (al_eq(arg, al_sym("k"))) {
        return al_cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, res_y), acc);
      } else {
        return al_cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, al_get(fm, arg)), acc);
      }
    }();
    return xa_be_x64_st_512_fops(al_tail(fops), ymm_v, res_y, oy, zy, fm, a1);
  }
}

/// Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_bcast_ex(auto ex, int64_t y, auto tmp, auto fm, auto acc) {
  if (al_is_null(ex)) {
    return al_list(fm, acc, y);
  } else {
    const auto ic = al_head(ex);
    const auto a1 = al_if(al_eq(al_head(ic), al_sym("reg")), [&]() { return al_cons(al_list(int64_t{256}, y, y), al_cons(al_list(int64_t{259}, y, al_tail(ic)), acc)); }, [&]() { return al_cons(al_list(int64_t{256}, y, y), al_cons(al_list(int64_t{259}, y, tmp), al_cons(al_list(int64_t{4}, tmp, al_tail(ic)), acc))); });
    return xa_be_x64_st_512_bcast_ex(
      al_tail(ex),
      al_fx_add(y, int64_t{1}),
      tmp,
      al_put(fm, ic, y),
      a1
    );
  }
}

/// Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_stripes(auto base, auto u_idx, auto disp, int64_t ns, auto dag_rev, int64_t ymm_v, int64_t res_y, int64_t oy, int64_t zy, auto fm, auto fops, auto acc) {
  const auto a0 = xa_append_fast(
    dag_rev,
    al_cons(al_list(int64_t{210}, int64_t{0}, base, u_idx, disp, int64_t{0}, int64_t{3}), acc)
  );
  const auto a1 = xa_be_x64_st_512_fops(fops, ymm_v, res_y, oy, zy, fm, a0);
  if (ns <= int64_t{1}) {
    return a1;
  } else {
    return xa_be_x64_st_512_stripes(
      base,
      u_idx,
      (disp + int64_t{32}),
      al_fx_sub(ns, int64_t{1}),
      dag_rev,
      ymm_v,
      res_y,
      oy,
      zy,
      fm,
      fops,
      a1
    );
  }
}

/// Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
/// using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
[[nodiscard]] AlVal xa_be_x64_st_try_avx512(auto lh, auto st, auto exit_live, auto pp, auto g_tmp, auto u_idx, auto tdag, auto invs, auto rtid, auto u1, auto need_oy0, auto need_zy0, auto fops) {
  const auto sf = xa_be_x64_st_512_scan_fops(fops, nullptr, need_oy0, need_zy0);
  if (al_is_null(sf) || al_is_null(pp)) {
    return pp;
  } else {
    const auto ex = al_nth(int64_t{0}, sf);
    const auto need_oy = al_nth(int64_t{1}, sf);
    const auto need_zy = al_nth(int64_t{2}, sf);
    const auto kind = al_nth(int64_t{0}, st);
    const auto cnt = al_nth(int64_t{1}, st);
    const auto lim = al_nth(int64_t{2}, st);
    const auto idx_r = al_nth(int64_t{3}, st);
    const auto copy_r = al_nth(int64_t{4}, st);
    const auto step = al_nth(int64_t{5}, st);
    const auto tgd = al_nth(int64_t{6}, st);
    const auto ns = al_nth(int64_t{7}, st);
    const auto base = al_nth(int64_t{8}, st);
    const auto disp = al_nth(int64_t{9}, st);
    const auto vs = al_nth(int64_t{10}, st);
    const auto lim_r = [&]() -> AlVal {
      if (al_eq(kind, al_sym("jl-r"))) {
        return lim;
      } else if (al_eq(kind, al_sym("jl-m"))) {
        return al_tail(lim);
      } else {
        return int64_t{-1};
      }
    }();
    const auto ninv = xa_list_len(invs);
    const auto nex = xa_list_len(ex);
    const auto y_ex = al_fx_add(int64_t{2}, ninv);
    const auto y_oy = al_fx_add(y_ex, nex);
    const auto oy = al_if(al_truthy(need_oy), [&]() { return y_oy; }, [&]() { return int64_t{-1}; });
    const auto y_zy = al_if(al_truthy(need_oy), [&]() { return al_fx_add(y_oy, int64_t{1}); }, [&]() { return y_oy; });
    const auto zy = al_if(al_truthy(need_zy), [&]() { return y_zy; }, [&]() { return int64_t{-1}; });
    const auto ymm_v = al_if(al_truthy(need_zy), [&]() { return al_fx_add(y_zy, int64_t{1}); }, [&]() { return y_zy; });
    if ((ymm_v > int64_t{13}) ||
      (!(al_truthy(xa_be_x64_i32_fits((disp + al_fx_mul(int64_t{32}, al_fx_sub(ns, int64_t{1})))))))) {
      return pp;
    } else {
      const auto inv_ys = xa_air_list_to_vec(xa_be_x64_st_512_seq(int64_t{2}, ninv, nullptr));
      const auto fys = al_tail(xa_be_x64_avx_free_list(al_fx_add(ymm_v, int64_t{1}), nullptr));
      const auto loc0 = al_vec_set(al_i64_vec_make(al_len(tdag), int64_t{-1}), int64_t{0}, int64_t{0});
      const auto dr = xa_be_x64_st_512_dag(
        int64_t{1},
        al_len(tdag),
        tdag,
        u1,
        loc0,
        inv_ys,
        oy,
        zy,
        fys,
        nullptr
      );
      if (al_is_null(dr)) {
        return pp;
      } else {
        const auto res_y = al_vec_ref(al_nth(int64_t{0}, dr), rtid);
        const auto dag_rev = al_nth(int64_t{2}, dr);
        const auto al = xa_be_x64_avx_alloc_lbls(int64_t{3}, al_tail(pp), nullptr);
        const auto ls = al_head(al);
        const auto cm1 = al_tail(al);
        const auto l_512 = al_nth(int64_t{0}, ls);
        const auto l_avx2 = al_nth(int64_t{1}, ls);
        const auto l_done = al_nth(int64_t{2}, ls);
        const auto a0 = al_list(al_list(int64_t{0}, lh));
        const auto a1 = [&]() -> AlVal {
          if (al_eq(kind, al_sym("jl-m"))) {
            return al_cons(al_list(int64_t{5}, "o", l_avx2), al_cons(al_list(int64_t{11}, g_tmp, step), al_cons(al_list(int64_t{5}, "ge", l_avx2), al_cons(al_list(int64_t{22}, cnt, g_tmp), al_cons(al_list(int64_t{2}, g_tmp, int64_t{5}, al_head(lim)), a0)))));
          } else if (al_eq(kind, al_sym("jl-r"))) {
            return al_cons(al_list(int64_t{5}, "o", l_avx2), al_cons(al_list(int64_t{11}, g_tmp, step), al_cons(al_list(int64_t{1}, g_tmp, lim), al_cons(al_list(int64_t{5}, "ge", l_avx2), al_cons(al_list(int64_t{22}, cnt, lim), a0)))));
          } else {
            return al_cons(al_list(int64_t{5}, "ge", l_avx2), al_cons(al_list(int64_t{10}, cnt, lim), a0));
          }
        }();
        const auto a2 = al_cons(al_list(int64_t{5}, "l", l_avx2), al_cons(al_list(int64_t{10}, g_tmp, al_fx_mul(int64_t{4}, step)), al_cons(al_list(int64_t{5}, "o", l_avx2), al_cons(al_list(int64_t{24}, g_tmp, cnt), al_cons([&]() -> AlVal {
          if (al_eq(kind, al_sym("jl-m"))) {
            return al_list(int64_t{2}, g_tmp, int64_t{5}, al_head(lim));
          } else if (al_eq(kind, al_sym("jl-r"))) {
            return al_list(int64_t{1}, g_tmp, lim);
          } else {
            return al_list(int64_t{4}, g_tmp, lim);
          }
        }(), a1)))));
        const auto p0 = al_cons(al_list(int64_t{5}, "e", l_avx2), al_cons(al_list(int64_t{28}, g_tmp, g_tmp), al_cons(al_list(int64_t{16}, g_tmp, "rt_has_avx512vl_dq"), a2)));
        const auto p1 = xa_be_x64_avx_emit_consts(invs, int64_t{0}, inv_ys, AlMap{}, u_idx, p0);
        const auto exr = xa_be_x64_st_512_bcast_ex(ex, y_ex, u_idx, AlMap{}, p1);
        const auto fm = al_nth(int64_t{0}, exr);
        const auto p2 = xa_be_x64_avx_emit_v256_masks(
          std::vector<AlVal>{
            nullptr,
            nullptr,
            oy,
            zy,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
          },
          al_nth(int64_t{1}, exr)
        );
        const auto p3 = al_cons(al_list(int64_t{257}, ymm_v, ymm_v, int64_t{0}, int64_t{1}), al_cons(al_list(int64_t{252}, int64_t{0}, int64_t{0}, int64_t{1}), al_cons(al_list(int64_t{259}, int64_t{1}, al_nth(int64_t{3}, vs)), al_cons(al_list(int64_t{259}, int64_t{0}, al_nth(int64_t{2}, vs)), al_cons(al_list(int64_t{252}, ymm_v, ymm_v, int64_t{0}), al_cons(al_list(int64_t{259}, int64_t{0}, al_nth(int64_t{1}, vs)), al_cons(al_list(int64_t{259}, ymm_v, al_nth(int64_t{0}, vs)), p2)))))));
        const auto p4 = al_if(al_eq(kind, al_sym("jl-m")), [&]() { return al_cons(al_list(int64_t{2}, lim_r, int64_t{5}, al_head(lim)), p3); }, [&]() { return p3; });
        const auto p5 = al_if(al_truthy(tgd), [&]() { return al_cons(al_list(int64_t{36}, u_idx, int64_t{3}), al_cons(al_list(int64_t{1}, u_idx, cnt), p4)); }, [&]() { return al_cons(al_list(int64_t{1}, u_idx, cnt), p4); });
        const auto b0 = al_cons(al_list(int64_t{0}, l_512), al_cons(sexp(int64_t{191}), p5));
        const auto b1 = xa_be_x64_st_512_stripes(
          base,
          u_idx,
          disp,
          ns,
          dag_rev,
          ymm_v,
          res_y,
          oy,
          zy,
          fm,
          fops,
          b0
        );
        const auto b2 = al_cons(al_list(int64_t{5}, "l", l_512), al_cons(al_if(al_eq(kind, al_sym("jl-i")), [&]() { return al_list(int64_t{10}, cnt, lim); }, [&]() { return al_list(int64_t{22}, cnt, lim_r); }), al_cons(al_list(int64_t{11}, cnt, step), al_cons(al_list(int64_t{11}, u_idx, al_fx_mul(int64_t{32}, ns)), b1))));
        const auto e0 = al_cons(al_list(int64_t{260}, al_nth(int64_t{3}, vs), int64_t{1}), al_cons(al_list(int64_t{255}, int64_t{1}, int64_t{0}, int64_t{238}), al_cons(al_list(int64_t{260}, al_nth(int64_t{2}, vs), int64_t{0}), al_cons(al_list(int64_t{260}, al_nth(int64_t{1}, vs), int64_t{1}), al_cons(al_list(int64_t{255}, int64_t{1}, ymm_v, int64_t{238}), al_cons(al_list(int64_t{260}, al_nth(int64_t{0}, vs), ymm_v), al_cons(al_list(int64_t{258}, int64_t{0}, ymm_v, int64_t{1}), b2)))))));
        const auto e1 = al_cons(sexp(int64_t{105}), e0);
        const auto e2 = al_if(((copy_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, copy_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{1}, copy_r, cnt), e1); }, [&]() { return e1; });
        const auto e3 = al_if(((idx_r >= int64_t{0}) && (!((exit_live & al_shl(int64_t{1}, idx_r)) == int64_t{0}))), [&]() { return al_cons(al_list(int64_t{36}, idx_r, int64_t{3}), al_cons(al_list(int64_t{1}, idx_r, cnt), e2)); }, [&]() { return e2; });
        const auto fb = al_cons(al_list(int64_t{0}, l_avx2), xa_append_fast(al_tail(al_head(pp)), al_list(al_list(int64_t{0}, l_done))));
        return al_cons(xa_rev_prepend(al_cons(al_list(int64_t{7}, l_done), e3), fb), cm1);
      }
    }
  }
}

/// Build sequential integer list `[start, start + cnt)` in forward order.
// local
[[nodiscard]] AlVal xa_be_x64_st_512_seq(int64_t start, int64_t cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_st_512_seq(
      al_fx_add(start, int64_t{1}),
      al_fx_sub(cnt, int64_t{1}),
      al_cons(start, acc)
    );
  }
}

