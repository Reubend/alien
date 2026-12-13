// [Alien pure view (cpp) | 138 fns, 0 structs | 3 effectful]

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
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_be_wasm_gd_match_chk_sub(auto b_sub, auto v, auto err, auto uc);
[[nodiscard]] AlVal xa_be_wasm_gd_match_map_raw(auto insts, auto ni, auto tm, auto bmap, auto uc, auto blks, auto nb);

/// Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`.
// local
[[nodiscard]] AlVal xa_be_wasm_push_unary(auto ins, auto op, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto src = al_if(al_is_null(ty), [&]() { return al_head(args); }, [&]() { return al_nth(int64_t{1}, args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto sty = xa_be_wasm_opty(src, fx);
  return xa_be_wasm_str_case(
    op,
    "l.zext"([&]() -> AlVal {
      if (al_equal(sty, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{127}, nullptr, fx, mc, acc);
        return al_list(al_cons(int64_t{173}, al_head(r)), al_tail(r), int64_t{126});
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        const auto zm = xa_be_wasm_zmask(sty);
        return al_list(
          [&]() -> AlVal {
            if (al_is_null(zm)) {
              return al_head(r);
            } else if (zm == int64_t{4294967295LL}) {
              return al_cons(int64_t{173}, al_cons(int64_t{167}, al_head(r)));
            } else {
              return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r)));
            }
          }(),
          al_tail(r),
          int64_t{126}
        );
      }
    }()),
    "l.sext"([&]() -> AlVal {
      if (al_equal(sty, "b1")) {
        const auto r = xa_be_wasm_op(
          src,
          int64_t{127},
          nullptr,
          fx,
          mc,
          xa_obj_wasm_i64_const(int64_t{0}, acc)
        );
        return al_list(
          al_cons(int64_t{125}, al_cons(int64_t{173}, al_head(r))),
          al_tail(r),
          int64_t{126}
        );
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_list(xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, al_head(r))), al_tail(r), int64_t{126});
      }
    }()),
    "l.trunc"([&]() -> AlVal {
      if (al_equal(dt, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_list(
          al_cons(int64_t{113}, xa_obj_wasm_i32_const(int64_t{1}, al_cons(int64_t{167}, al_head(r)))),
          al_tail(r),
          int64_t{127}
        );
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_list(xa_be_wasm_wrap(dt, al_head(r)), al_tail(r), int64_t{126});
      }
    }()),
    "l.bitcast"([&]() -> AlVal {
      const auto svt = xa_be_wasm_vt(sty);
      const auto dvt = xa_be_wasm_vt(dt);
      if (al_eq(xa_air_v_op_tag(src), al_sym("imm-i")) && (dvt == int64_t{124})) {
        return al_list(xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc), mc, int64_t{124});
      } else if (al_eq(xa_air_v_op_tag(src), al_sym("imm-i")) && (dvt == int64_t{125})) {
        return al_list(xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc), mc, int64_t{125});
      } else {
        const auto r = xa_be_wasm_op(src, svt, nullptr, fx, mc, acc);
        const auto a1 = [&]() -> AlVal {
          if ((svt == int64_t{125}) && (dvt == int64_t{126})) {
            return al_cons(int64_t{172}, al_cons(int64_t{188}, al_head(r)));
          } else if ((svt == int64_t{126}) && (dvt == int64_t{125})) {
            return al_cons(int64_t{190}, al_cons(int64_t{167}, al_head(r)));
          } else {
            return xa_be_wasm_conv(svt, dvt, al_head(r));
          }
        }();
        const auto a2 = al_if(((dvt == int64_t{126}) && al_equal(dt, "i32") && (!(svt == int64_t{125}))), [&]() { return al_cons(int64_t{196}, a1); }, [&]() { return a1; });
        return al_list(a2, al_tail(r), dvt);
      }
    }()),
    "l.not"([&]() -> AlVal {
      if (al_equal(dt, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{127}, nullptr, fx, mc, acc);
        return al_list(al_cons(int64_t{69}, al_head(r)), al_tail(r), int64_t{127});
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_list(
          xa_be_wasm_wrap(
            dt,
            al_cons(int64_t{133}, xa_obj_wasm_i64_const(int64_t{-1}, al_head(r)))
          ),
          al_tail(r),
          int64_t{126}
        );
      }
    }()),
    "l.neg"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(
        src,
        int64_t{126},
        nullptr,
        fx,
        mc,
        xa_obj_wasm_i64_const(int64_t{0}, acc)
      );
      return al_list(
        xa_be_wasm_wrap(dt, al_cons(int64_t{125}, al_head(r))),
        al_tail(r),
        int64_t{126}
      );
    }()),
    "l.clz"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_list(al_cons(int64_t{121}, al_head(r)), al_tail(r), int64_t{126});
    }()),
    "l.ctz"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_list(al_cons(int64_t{122}, al_head(r)), al_tail(r), int64_t{126});
    }()),
    "l.popcnt"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      const auto zm = xa_be_wasm_zmask(dt);
      const auto a1 = al_if(al_is_null(zm), [&]() { return al_head(r); }, [&]() { return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r))); });
      return al_list(al_cons(int64_t{123}, a1), al_tail(r), int64_t{126});
    }()),
    "l.fsqrt"([&]() -> AlVal {
      const auto f32p = al_equal(dt, "f32");
      const auto r = xa_be_wasm_op(
        src,
        (al_truthy(f32p) ? int64_t{125} : int64_t{124}),
        nullptr,
        fx,
        mc,
        acc
      );
      return al_list(
        al_cons((al_truthy(f32p) ? int64_t{145} : int64_t{159}), al_head(r)),
        al_tail(r),
        (al_truthy(f32p) ? int64_t{125} : int64_t{124})
      );
    }()),
    ("l.ffloor"("l.fceil", "l.ftrunc"))([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{124}, nullptr, fx, mc, acc);
      const auto wop = [&]() -> AlVal {
        if (al_equal(op, "l.fceil")) {
          return int64_t{155};
        } else if (al_equal(op, "l.ffloor")) {
          return int64_t{156};
        } else {
          return int64_t{157};
        }
      }();
      return al_list(al_cons(wop, al_head(r)), al_tail(r), int64_t{124});
    }()),
    "l.cvt.f64.i64"([&]() -> AlVal {
      const auto f32p = al_equal(dt, "f32");
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_list(
        al_cons((al_truthy(f32p) ? int64_t{180} : int64_t{185}), al_head(r)),
        al_tail(r),
        (al_truthy(f32p) ? int64_t{125} : int64_t{124})
      );
    }()),
    "l.cvt.f32.f64"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{124}, nullptr, fx, mc, acc);
      return al_list(al_cons(int64_t{182}, al_head(r)), al_tail(r), int64_t{125});
    }()),
    "l.cvt.f64.f32"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{125}, nullptr, fx, mc, acc);
      return al_list(al_cons(int64_t{187}, al_head(r)), al_tail(r), int64_t{124});
    }()),
    else_(al_error(al_cat("xa-be-wasm-push-unary: unexpected op ", op)))
  );
}

/// Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`.
[[nodiscard]] AlVal xa_be_wasm_push_cmp(auto op, auto args, auto invert_p, auto fx, auto mc, auto acc) {
  const auto eff = [&]() -> AlVal {
    if (!al_truthy(invert_p)) {
      return op;
    } else {
      return xa_be_wasm_str_case(
        op,
        "l.eq"("l.ne"),
        "l.ne"("l.eq"),
        "l.lt"("l.ge"),
        "l.ge"("l.lt"),
        "l.le"("l.gt"),
        "l.gt"("l.le"),
        "l.ult"("l.uge"),
        "l.uge"("l.ult"),
        "l.ule"("l.ugt"),
        "l.ugt"("l.ule"),
        else_(op)
      );
    }
  }();
  const auto vt = xa_be_wasm_cmp_vt(args, fx);
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  if (al_equal(eff, "l.eq") &&
    al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a1) == int64_t{0})) {
    const auto r = xa_be_wasm_op(a0, vt, nullptr, fx, mc, acc);
    return al_cons(al_cons(((vt == int64_t{127}) ? int64_t{69} : int64_t{80}), al_head(r)), al_tail(r));
  } else if (al_equal(eff, "l.eq") &&
    al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a0) == int64_t{0})) {
    const auto r = xa_be_wasm_op(a1, vt, nullptr, fx, mc, acc);
    return al_cons(al_cons(((vt == int64_t{127}) ? int64_t{69} : int64_t{80}), al_head(r)), al_tail(r));
  } else {
    const auto r = xa_be_wasm_op2(args, vt, fx, mc, acc);
    const auto o64 = xa_be_wasm_str_case(
      eff,
      "l.eq"(int64_t{81}),
      "l.ne"(int64_t{82}),
      "l.lt"(int64_t{83}),
      "l.le"(int64_t{87}),
      "l.gt"(int64_t{85}),
      "l.ge"(int64_t{89}),
      "l.ult"(int64_t{84}),
      "l.ule"(int64_t{88}),
      "l.ugt"(int64_t{86}),
      else_(int64_t{90})
    );
    const auto o32 = xa_be_wasm_str_case(
      eff,
      "l.eq"(int64_t{70}),
      "l.ne"(int64_t{71}),
      "l.lt"(int64_t{72}),
      "l.le"(int64_t{76}),
      "l.gt"(int64_t{74}),
      "l.ge"(int64_t{78}),
      "l.ult"(int64_t{73}),
      "l.ule"(int64_t{77}),
      "l.ugt"(int64_t{75}),
      else_(int64_t{79})
    );
    return al_cons(al_cons(al_if((vt == int64_t{127}), [&]() { return o32; }, [&]() { return o64; }), al_head(r)), al_tail(r));
  }
}

/// Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly.
[[nodiscard]] AlVal xa_be_wasm_push_br_cond(auto cond_op, auto invert_p, auto fx, auto mc, auto acc) {
  const auto tr = al_if(al_eq(xa_air_v_op_tag(cond_op), al_sym("var")), [&]() { return xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx); }, [&]() { return nullptr; });
  const auto top = al_if(al_is_null(tr), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(tr)); });
  if (al_equal(top, "l.not") &&
    al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(al_head(xa_air_inst_dsts(tr)))), "b1")) {
    return xa_be_wasm_push_br_cond(
      al_head(xa_air_inst_args(tr)),
      (!al_truthy(invert_p)),
      fx,
      mc,
      acc
    );
  } else if (al_equal(top, "l.eq") ||
    al_equal(top, "l.ne") ||
    al_equal(top, "l.lt") ||
    al_equal(top, "l.le") ||
    al_equal(top, "l.gt") ||
    al_equal(top, "l.ge") ||
    al_equal(top, "l.ult") ||
    al_equal(top, "l.ule") ||
    al_equal(top, "l.ugt") ||
    al_equal(top, "l.uge")) {
    return xa_be_wasm_push_cmp(top, xa_air_inst_args(tr), invert_p, fx, mc, acc);
  } else {
    const auto r = xa_be_wasm_op(cond_op, int64_t{127}, nullptr, fx, mc, acc);
    return al_cons(al_if(al_truthy(invert_p), [&]() { return al_cons(int64_t{69}, al_head(r)); }, [&]() { return al_head(r); }), al_tail(r));
  }
}

/// Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`.
[[nodiscard]] AlVal xa_be_wasm_emit_tree(auto ins, auto want, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto res = xa_be_wasm_str_case(
    op,
    "l.add"(xa_be_wasm_push_alu(ins, int64_t{124}, int64_t{106}, fx, mc, acc)),
    "l.sub"(xa_be_wasm_push_alu(ins, int64_t{125}, int64_t{107}, fx, mc, acc)),
    "l.mul"(xa_be_wasm_push_alu(ins, int64_t{126}, int64_t{108}, fx, mc, acc)),
    "l.and"(xa_be_wasm_push_alu(ins, int64_t{131}, int64_t{113}, fx, mc, acc)),
    "l.or"(xa_be_wasm_push_alu(ins, int64_t{132}, int64_t{114}, fx, mc, acc)),
    "l.xor"(xa_be_wasm_push_alu(ins, int64_t{133}, int64_t{115}, fx, mc, acc)),
    ("l.eq"("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))([&]() -> AlVal {
      const auto r = xa_be_wasm_push_cmp(op, args, nullptr, fx, mc, acc);
      return al_list(al_head(r), al_tail(r), int64_t{127});
    }()),
    ("l.shl"("l.shr", "l.sar"))([&]() -> AlVal {
      const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{126}, nullptr, fx, mc, acc);
      const auto zm = xa_be_wasm_zmask(dt);
      const auto a1 = [&]() -> AlVal {
        if (al_equal(op, "l.shr") && (!al_is_null(zm))) {
          if (zm == int64_t{4294967295LL}) {
            return al_cons(int64_t{173}, al_cons(int64_t{167}, al_head(r0)));
          } else {
            return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r0)));
          }
        } else if (al_equal(op, "l.sar") && (!al_is_null(zm))) {
          return xa_be_wasm_wrap(dt, al_head(r0));
        } else {
          return al_head(r0);
        }
      }();
      const auto r1 = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{126}, nullptr, fx, al_tail(r0), a1);
      const auto opc = [&]() -> AlVal {
        if (al_equal(op, "l.shl")) {
          return int64_t{134};
        } else if (al_equal(op, "l.shr")) {
          return int64_t{136};
        } else {
          return int64_t{135};
        }
      }();
      return al_list(xa_be_wasm_wrap(dt, al_cons(opc, al_head(r1))), al_tail(r1), int64_t{126});
    }()),
    ("l.fadd"("l.fsub", "l.fmul", "l.fdiv"))([&]() -> AlVal {
      const auto f32p = al_equal(dt, "f32");
      const auto vt = (al_truthy(f32p) ? int64_t{125} : int64_t{124});
      const auto r = xa_be_wasm_op2(args, vt, fx, mc, acc);
      const auto opc = xa_be_wasm_str_case(
        op,
        "l.fadd"((al_truthy(f32p) ? int64_t{146} : int64_t{160})),
        "l.fsub"((al_truthy(f32p) ? int64_t{147} : int64_t{161})),
        "l.fmul"((al_truthy(f32p) ? int64_t{148} : int64_t{162})),
        else_((al_truthy(f32p) ? int64_t{149} : int64_t{163}))
      );
      return al_list(al_cons(opc, al_head(r)), al_tail(r), vt);
    }()),
    ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))([&]() -> AlVal {
      const auto vt = xa_be_wasm_vt(dt);
      const auto r = xa_be_wasm_op(al_head(args), vt, nullptr, fx, mc, acc);
      return al_list(al_head(r), al_tail(r), vt);
    }()),
    "l.fix.word"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, acc);
      return al_list(
        al_if((!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0")))), [&]() { return al_head(r); }, [&]() { return al_cons(int64_t{131}, xa_obj_wasm_i64_const(int64_t{-8}, al_head(r))); }),
        al_tail(r),
        int64_t{126}
      );
    }()),
    "l.tag"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, acc);
      return al_list(
        al_cons(int64_t{124}, xa_obj_wasm_i64_const(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), al_head(r))),
        al_tail(r),
        int64_t{126}
      );
    }()),
    "l.addr"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, acc);
      return al_list(
        al_cons(int64_t{131}, xa_obj_wasm_i64_const(int64_t{-8}, al_head(r))),
        al_tail(r),
        int64_t{126}
      );
    }()),
    "l.select"([&]() -> AlVal {
      const auto vt = xa_be_wasm_vt(dt);
      const auto r0 = xa_be_wasm_op(al_nth(int64_t{1}, args), vt, nullptr, fx, mc, acc);
      const auto r1 = xa_be_wasm_op(al_nth(int64_t{2}, args), vt, nullptr, fx, al_tail(r0), al_head(r0));
      const auto r2 = xa_be_wasm_op(
        al_nth(int64_t{0}, args),
        int64_t{127},
        nullptr,
        fx,
        al_tail(r1),
        al_head(r1)
      );
      return al_list(xa_obj_wasm_select(al_head(r2)), al_tail(r2), vt);
    }()),
    "l.rotr32"([&]() -> AlVal {
      const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{127}, nullptr, fx, mc, acc);
      const auto r1 = xa_be_wasm_op(
        al_nth(int64_t{1}, args),
        int64_t{127},
        nullptr,
        fx,
        al_tail(r0),
        al_head(r0)
      );
      return al_list(
        al_cons((al_equal(dt, "i32") ? int64_t{172} : int64_t{173}), al_cons(int64_t{120}, al_head(r1))),
        al_tail(r1),
        int64_t{126}
      );
    }()),
    "l.alloca"([&]() -> AlVal {
      const auto off = al_get(al_get(fx, "alloca"), dn);
      return al_list(
        [&]() -> AlVal {
          if (off == int64_t{0}) {
            return xa_be_wasm_asm(acc, lget(al_get(fx, "tlow")), op(int64_t{173}));
          } else {
            return xa_be_wasm_asm(
              acc,
              lget(al_get(fx, "tlow")),
              op(int64_t{173}),
              i64(off),
              op(int64_t{124})
            );
          }
        }(),
        mc,
        int64_t{126}
      );
    }()),
    "l.sym.addr"([&]() -> AlVal {
      const auto lbl = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto fnm = xa_be_wasm_code_lbl_name(lbl, mc);
      return al_list(
        al_if(al_is_null(fnm), [&]() { return xa_be_wasm_addr64(lbl, int64_t{0}, acc); }, [&]() { return al_cons(al_list(al_sym("tslot"), fnm), acc); }),
        mc,
        int64_t{126}
      );
    }()),
    ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))([&]() -> AlVal {
      const auto r = xa_be_wasm_push_vbin(ins, op, fx, mc, acc);
      return al_list(al_head(r), al_tail(r), int64_t{123});
    }()),
    "v.sqrt"([&]() -> AlVal {
      const auto r = xa_be_wasm_push_vsqrt(ins, fx, mc, acc);
      return al_list(al_head(r), al_tail(r), int64_t{123});
    }()),
    else_(xa_be_wasm_push_unary(ins, op, fx, mc, acc))
  );
  return al_cons(xa_be_wasm_conv(al_nth(int64_t{2}, res), want, al_nth(int64_t{0}, res)), al_nth(int64_t{1}, res));
}

/// Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_count(auto xs, auto gc, auto sc, auto tc) {
  if (al_is_null(xs)) {
    return al_list(gc, sc, tc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_peep_count(al_tail(xs), gc, sc, tc);
  } else if (al_head(xs) == int64_t{32}) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r);
    const auto c = al_get(gc, idx);
    return xa_be_wasm_peep_count(
      al_tail(r),
      al_put(gc, idx, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
      sc,
      tc
    );
  } else if (al_head(xs) == int64_t{33}) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r);
    const auto c = al_get(sc, idx);
    return xa_be_wasm_peep_count(
      al_tail(r),
      gc,
      al_put(sc, idx, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
      tc
    );
  } else if (al_head(xs) == int64_t{34}) {
    const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto idx = al_head(r);
    const auto c = al_get(tc, idx);
    return xa_be_wasm_peep_count(
      al_tail(r),
      gc,
      sc,
      al_put(tc, idx, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
    );
  } else {
    return xa_be_wasm_peep_count(
      al_head(xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr)),
      gc,
      sc,
      tc
    );
  }
}

/// Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls).
[[nodiscard]] AlVal xa_be_wasm_diet_stub_specs() {
  return al_list(
    al_list("__wasm_pro_nat", al_list("i32"), nullptr, al_list(int64_t{127}), nullptr),
    al_list("__wasm_pro_nat_ng", al_list("i32"), nullptr, al_list(int64_t{127}), nullptr),
    al_list("__wasm_epi_ssp", al_list("i32"), nullptr, al_list(int64_t{127}), nullptr),
    al_list("__wasm_pro_ssp384", nullptr, nullptr, nullptr, nullptr),
    al_list("__wasm_pro_ssp384_ng", nullptr, nullptr, nullptr, nullptr),
    al_list("__wasm_epi_ssp384", nullptr, nullptr, nullptr, nullptr),
    al_list(
      "__wasm_ld32",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld32_o",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st32",
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_st32_o",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_ld64_x8",
      al_list("i64", "i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st64_x8",
      al_list("i64", "i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_ld64_x8_11",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st64_x8_11",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_ld32_x4",
      al_list("i64", "i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st32_x4",
      al_list("i64", "i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_ld32_x4_11",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st32_x4_11",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_ld8u",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8u_o",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8_x1_14",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8u_x1_14",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8_x1_11",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_ld8u_x1_11",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_st8_x1_11",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_st8_x1_19",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_tag1_ne",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_tag1_eq",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_tag5_ne",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_tag5_eq",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_tag2_ne",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_tag2_eq",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_vec_wr",
      al_list("i64"),
      al_list("i64"),
      al_list(int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_shl3_ovf",
      al_list("i64"),
      al_list("i32", "i64"),
      al_list(int64_t{126}),
      al_list(int64_t{127}, int64_t{126})
    ),
    al_list(
      "__wasm_shl3_ok",
      al_list("i64"),
      al_list("i32", "i64"),
      al_list(int64_t{126}),
      al_list(int64_t{127}, int64_t{126})
    ),
    al_list(
      "__wasm_sdiv",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_udiv",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_srem",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_urem",
      al_list("i64", "i64"),
      al_list("i64"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_f64_to_i64",
      al_list("f64"),
      al_list("i64"),
      al_list(int64_t{124}),
      al_list(int64_t{126})
    ),
    al_list(
      "__wasm_memcpy",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_memset",
      al_list("i64", "i32", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{127}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_chk32",
      al_list("i64"),
      al_list("i32"),
      al_list(int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "__wasm_chk32_off",
      al_list("i64", "i64"),
      al_list("i32"),
      al_list(int64_t{126}, int64_t{126}),
      al_list(int64_t{127})
    ),
    al_list(
      "rt_wasm_qs_unpack",
      al_list("i32", "i32", "i32", "i32", "i32", "i32"),
      nullptr,
      al_list(
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127},
        int64_t{127}
      ),
      nullptr
    ),
    al_list("__wasm_r0", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r1", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r2", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r3", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r4", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r5", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r6", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r7", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r8", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r9", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r10", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r11", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r12", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r13", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r14", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_r15", nullptr, al_list("i64"), nullptr, al_list(int64_t{126})),
    al_list("__wasm_w0", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w1", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w2", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w3", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w4", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w5", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w6", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w7", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w8", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w9", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w10", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w11", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w12", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w13", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w14", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list("__wasm_w15", al_list("i64"), nullptr, al_list(int64_t{126}), nullptr),
    al_list(
      "__wasm_r01",
      nullptr,
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126})
    ),
    al_list(
      "__wasm_r012",
      nullptr,
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126})
    ),
    al_list(
      "__wasm_r23",
      nullptr,
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126})
    ),
    al_list(
      "__wasm_w01",
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_w012",
      al_list("i64", "i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}, int64_t{126}),
      nullptr
    ),
    al_list(
      "__wasm_w23",
      al_list("i64", "i64"),
      nullptr,
      al_list(int64_t{126}, int64_t{126}),
      nullptr
    )
  );
}

/// Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`.
// local
[[nodiscard]] AlVal xa_be_wasm_rslot_body(auto k) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, k))
    )
  );
}

/// Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`.
// local
[[nodiscard]] AlVal xa_be_wasm_wslot_body(auto k) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_tsb()),
      lget(int64_t{0}),
      mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, k))
    )
  );
}

/// Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`).
[[nodiscard]] AlVal xa_be_wasm_slot_fidx_map(auto pfx, auto k, auto lim, auto mc, auto m) {
  if (k >= lim) {
    return m;
  } else {
    const auto info = xa_be_wasm_fn_info(al_cat(pfx, al_str(k)), mc);
    return xa_be_wasm_slot_fidx_map(
      pfx,
      al_fx_add(k, int64_t{1}),
      lim,
      mc,
      al_if(al_is_null(info), [&]() { return m; }, [&]() { return al_put(m, k, al_nth(int64_t{0}, info)); })
    );
  }
}

/// Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns.
// local
[[nodiscard]] AlVal xa_be_wasm_pro_nat_body(auto ng, auto mc) {
  const auto lim = al_if(al_truthy(ng), [&]() { return xa_be_wasm_shadow_lo_mc(mc); }, [&]() { return xa_be_wasm_shadow_soft_mc(mc); });
  const auto err = ((al_truthy(ng) || al_is_null(xa_be_wasm_fn_info("rt_sb_stack_err", mc))) ? "rt_wasm_stack_trap" : "rt_sb_stack_err");
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_ssp()),
      lget(int64_t{0}),
      op(int64_t{173}),
      op(int64_t{125}),
      ltee(int64_t{1}),
      i64(lim),
      op(int64_t{83}),
      trap_if(err, mc),
      lget(int64_t{1}),
      gset(xa_be_wasm_g_ssp())
    )
  );
}

/// Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns.
// local
[[nodiscard]] AlVal xa_be_wasm_pro_ssp384_body(auto ng, auto mc) {
  const auto lim = al_if(al_truthy(ng), [&]() { return xa_be_wasm_shadow_lo_mc(mc); }, [&]() { return xa_be_wasm_shadow_soft_mc(mc); });
  const auto err = ((al_truthy(ng) || al_is_null(xa_be_wasm_fn_info("rt_sb_stack_err", mc))) ? "rt_wasm_stack_trap" : "rt_sb_stack_err");
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      gget(xa_be_wasm_g_ssp()),
      i64(int64_t{384}),
      op(int64_t{125}),
      ltee(int64_t{0}),
      i64(lim),
      op(int64_t{83}),
      trap_if(err, mc),
      lget(int64_t{0}),
      gset(xa_be_wasm_g_ssp())
    )
  );
}

/// Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`).
[[nodiscard]] AlVal xa_be_wasm_diet_stub_body(auto nm, auto mc) {
  return xa_be_wasm_str_case(
    nm,
    "rt_wasm_qs_unpack"(xa_be_wasm_qs_unpack_body()),
    "__wasm_r0"(xa_be_wasm_rslot_body(int64_t{0})),
    "__wasm_r1"(xa_be_wasm_rslot_body(int64_t{1})),
    "__wasm_r2"(xa_be_wasm_rslot_body(int64_t{2})),
    "__wasm_r3"(xa_be_wasm_rslot_body(int64_t{3})),
    "__wasm_r4"(xa_be_wasm_rslot_body(int64_t{4})),
    "__wasm_r5"(xa_be_wasm_rslot_body(int64_t{5})),
    "__wasm_r6"(xa_be_wasm_rslot_body(int64_t{6})),
    "__wasm_r7"(xa_be_wasm_rslot_body(int64_t{7})),
    "__wasm_r8"(xa_be_wasm_rslot_body(int64_t{8})),
    "__wasm_r9"(xa_be_wasm_rslot_body(int64_t{9})),
    "__wasm_r10"(xa_be_wasm_rslot_body(int64_t{10})),
    "__wasm_r11"(xa_be_wasm_rslot_body(int64_t{11})),
    "__wasm_r12"(xa_be_wasm_rslot_body(int64_t{12})),
    "__wasm_r13"(xa_be_wasm_rslot_body(int64_t{13})),
    "__wasm_r14"(xa_be_wasm_rslot_body(int64_t{14})),
    "__wasm_r15"(xa_be_wasm_rslot_body(int64_t{15})),
    "__wasm_w0"(xa_be_wasm_wslot_body(int64_t{0})),
    "__wasm_w1"(xa_be_wasm_wslot_body(int64_t{1})),
    "__wasm_w2"(xa_be_wasm_wslot_body(int64_t{2})),
    "__wasm_w3"(xa_be_wasm_wslot_body(int64_t{3})),
    "__wasm_w4"(xa_be_wasm_wslot_body(int64_t{4})),
    "__wasm_w5"(xa_be_wasm_wslot_body(int64_t{5})),
    "__wasm_w6"(xa_be_wasm_wslot_body(int64_t{6})),
    "__wasm_w7"(xa_be_wasm_wslot_body(int64_t{7})),
    "__wasm_w8"(xa_be_wasm_wslot_body(int64_t{8})),
    "__wasm_w9"(xa_be_wasm_wslot_body(int64_t{9})),
    "__wasm_w10"(xa_be_wasm_wslot_body(int64_t{10})),
    "__wasm_w11"(xa_be_wasm_wslot_body(int64_t{11})),
    "__wasm_w12"(xa_be_wasm_wslot_body(int64_t{12})),
    "__wasm_w13"(xa_be_wasm_wslot_body(int64_t{13})),
    "__wasm_w14"(xa_be_wasm_wslot_body(int64_t{14})),
    "__wasm_w15"(xa_be_wasm_wslot_body(int64_t{15})),
    "__wasm_r01"(xa_be_wasm_rslot2_body(int64_t{0}, int64_t{1})),
    "__wasm_r012"(xa_be_wasm_rslot3_body(int64_t{0}, int64_t{1}, int64_t{2})),
    "__wasm_r23"(xa_be_wasm_rslot2_body(int64_t{2}, int64_t{3})),
    "__wasm_w01"(xa_be_wasm_wslot2_body(int64_t{0}, int64_t{1})),
    "__wasm_w012"(xa_be_wasm_wslot3_body(int64_t{0}, int64_t{1}, int64_t{2})),
    "__wasm_w23"(xa_be_wasm_wslot2_body(int64_t{2}, int64_t{3})),
    "__wasm_pro_nat"(xa_be_wasm_pro_nat_body(nullptr, mc)),
    "__wasm_pro_nat_ng"(xa_be_wasm_pro_nat_body(true, mc)),
    "__wasm_epi_ssp"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        gget(xa_be_wasm_g_ssp()),
        lget(int64_t{0}),
        op(int64_t{173}),
        op(int64_t{124}),
        gset(xa_be_wasm_g_ssp())
      )
    )),
    "__wasm_pro_ssp384"(xa_be_wasm_pro_ssp384_body(nullptr, mc)),
    "__wasm_pro_ssp384_ng"(xa_be_wasm_pro_ssp384_body(true, mc)),
    "__wasm_epi_ssp384"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        gget(xa_be_wasm_g_ssp()),
        i64(int64_t{384}),
        op(int64_t{124}),
        gset(xa_be_wasm_g_ssp())
      )
    )),
    "__wasm_ld32"(xa_be_wasm_ld_k_body(int64_t{0}, int64_t{4}, int64_t{52}, int64_t{2}, mc)),
    "__wasm_ld32_o"(xa_be_wasm_ld_o_body(int64_t{4}, int64_t{52}, int64_t{2}, mc)),
    "__wasm_st32"(xa_be_wasm_st_k_body(int64_t{0}, int64_t{4}, int64_t{62}, int64_t{2}, mc)),
    "__wasm_st32_o"(xa_be_wasm_st_o_body(int64_t{4}, int64_t{62}, int64_t{2}, mc)),
    "__wasm_ld64_x8"(xa_be_wasm_ldx_o_body(int64_t{3}, int64_t{8}, int64_t{41}, int64_t{3}, mc)),
    "__wasm_st64_x8"(xa_be_wasm_stx_o_body(int64_t{3}, int64_t{8}, int64_t{55}, int64_t{3}, mc)),
    "__wasm_ld64_x8_11"(xa_be_wasm_ldx_k_body(int64_t{3}, int64_t{11}, int64_t{8}, int64_t{41}, int64_t{3}, mc)),
    "__wasm_st64_x8_11"(xa_be_wasm_stx_k_body(int64_t{3}, int64_t{11}, int64_t{8}, int64_t{55}, int64_t{3}, mc)),
    "__wasm_ld32_x4"(xa_be_wasm_ldx_o_body(int64_t{2}, int64_t{4}, int64_t{52}, int64_t{2}, mc)),
    "__wasm_st32_x4"(xa_be_wasm_stx_o_body(int64_t{2}, int64_t{4}, int64_t{62}, int64_t{2}, mc)),
    "__wasm_ld32_x4_11"(xa_be_wasm_ldx_k_body(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{52}, int64_t{2}, mc)),
    "__wasm_st32_x4_11"(xa_be_wasm_stx_k_body(int64_t{2}, int64_t{11}, int64_t{4}, int64_t{62}, int64_t{2}, mc)),
    "__wasm_ld8u"(xa_be_wasm_ld_k_body(int64_t{0}, int64_t{1}, int64_t{49}, int64_t{0}, mc)),
    "__wasm_ld8u_o"(xa_be_wasm_ld_o_body(int64_t{1}, int64_t{49}, int64_t{0}, mc)),
    "__wasm_ld8_x1_14"(xa_be_wasm_ldx_k_body(int64_t{0}, int64_t{14}, int64_t{1}, int64_t{48}, int64_t{0}, mc)),
    "__wasm_ld8u_x1_14"(xa_be_wasm_ldx_k_body(int64_t{0}, int64_t{14}, int64_t{1}, int64_t{49}, int64_t{0}, mc)),
    "__wasm_ld8_x1_11"(xa_be_wasm_ldx_k_body(int64_t{0}, int64_t{11}, int64_t{1}, int64_t{48}, int64_t{0}, mc)),
    "__wasm_ld8u_x1_11"(xa_be_wasm_ldx_k_body(int64_t{0}, int64_t{11}, int64_t{1}, int64_t{49}, int64_t{0}, mc)),
    "__wasm_st8_x1_11"(xa_be_wasm_stx_k_body(int64_t{0}, int64_t{11}, int64_t{1}, int64_t{60}, int64_t{0}, mc)),
    "__wasm_st8_x1_19"(xa_be_wasm_stx_k_body(int64_t{0}, int64_t{19}, int64_t{1}, int64_t{60}, int64_t{0}, mc)),
    "__wasm_tag1_ne"(xa_be_wasm_tag_chk_body(int64_t{1}, int64_t{82})),
    "__wasm_tag1_eq"(xa_be_wasm_tag_chk_body(int64_t{1}, int64_t{81})),
    "__wasm_tag5_ne"(xa_be_wasm_tag_chk_body(int64_t{5}, int64_t{82})),
    "__wasm_tag5_eq"(xa_be_wasm_tag_chk_body(int64_t{5}, int64_t{81})),
    "__wasm_tag2_ne"(xa_be_wasm_tag_chk_body(int64_t{2}, int64_t{82})),
    "__wasm_tag2_eq"(xa_be_wasm_tag_chk_body(int64_t{2}, int64_t{81})),
    "__wasm_vec_wr"(xa_be_wasm_vec_wr_body(mc)),
    "__wasm_shl3_ovf"(xa_be_wasm_shl3_chk_body(int64_t{82})),
    "__wasm_shl3_ok"(xa_be_wasm_shl3_chk_body(int64_t{81})),
    "__wasm_udiv"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{1}),
        op(int64_t{80}),
        trap_if("rt_div_zero", mc),
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{128})
      )
    )),
    "__wasm_urem"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{1}),
        op(int64_t{80}),
        trap_if("rt_div_zero", mc),
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{130})
      )
    )),
    "__wasm_sdiv"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{1}),
        op(int64_t{80}),
        trap_if("rt_div_zero", mc),
        lget(int64_t{1}),
        i64(int64_t{-1}),
        op(int64_t{81}),
        if_(int64_t{126}),
        i64(int64_t{0}),
        lget(int64_t{0}),
        op(int64_t{125}),
        else_(),
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{127}),
        end()
      )
    )),
    "__wasm_srem"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{1}),
        op(int64_t{80}),
        trap_if("rt_div_zero", mc),
        lget(int64_t{1}),
        i64(int64_t{-1}),
        op(int64_t{81}),
        if_(int64_t{126}),
        i64(int64_t{0}),
        else_(),
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{129}),
        end()
      )
    )),
    "__wasm_f64_to_i64"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        lget(int64_t{0}),
        op(int64_t{97}),
        lget(int64_t{0}),
        f64b(int64_t{-4332462841530417152LL}),
        op(int64_t{102}),
        op(int64_t{113}),
        lget(int64_t{0}),
        f64b(int64_t{4890909195324358656LL}),
        op(int64_t{99}),
        op(int64_t{113}),
        if_(int64_t{126}),
        lget(int64_t{0}),
        op(int64_t{176}),
        else_(),
        i64(int64_t{-9223372036854775807LL-1}),
        end()
      )
    )),
    "__wasm_memcpy"(al_list(
      al_list(int64_t{126}),
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{2}),
        i64(int64_t{0}),
        op(int64_t{85}),
        if_(int64_t{64}),
        lget(int64_t{2}),
        gget(xa_be_wasm_g_memlim()),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        gget(xa_be_wasm_g_memlim()),
        lget(int64_t{2}),
        op(int64_t{125}),
        ltee(int64_t{3}),
        lget(int64_t{0}),
        i64(int64_t{4096}),
        op(int64_t{125}),
        op(int64_t{84}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{1}),
        i64(int64_t{4096}),
        op(int64_t{125}),
        lget(int64_t{3}),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        op(int64_t{167}),
        lget(int64_t{1}),
        op(int64_t{167}),
        lget(int64_t{2}),
        op(int64_t{167}),
        mcopy(),
        end()
      )
    )),
    "__wasm_memset"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{2}),
        i64(int64_t{0}),
        op(int64_t{85}),
        if_(int64_t{64}),
        lget(int64_t{2}),
        gget(xa_be_wasm_g_memlim()),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        i64(int64_t{4096}),
        op(int64_t{125}),
        gget(xa_be_wasm_g_memlim()),
        lget(int64_t{2}),
        op(int64_t{125}),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        op(int64_t{167}),
        lget(int64_t{1}),
        lget(int64_t{2}),
        op(int64_t{167}),
        mfill(),
        end()
      )
    )),
    "__wasm_chk32"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        i64(int64_t{4096}),
        op(int64_t{125}),
        gget(xa_be_wasm_g_lim(int64_t{16})),
        i64(int64_t{16}),
        op(int64_t{125}),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        op(int64_t{167})
      )
    )),
    "__wasm_chk32_off"(al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        lget(int64_t{1}),
        op(int64_t{125}),
        gget(xa_be_wasm_g_lim(int64_t{16})),
        i64(int64_t{16}),
        op(int64_t{125}),
        op(int64_t{86}),
        trap_if("rt_wasm_oob_trap", mc),
        lget(int64_t{0}),
        op(int64_t{167})
      )
    )),
    else_(al_error(al_cat("xa-be-wasm: no stub body for ", nm)))
  );
}

/// Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`.
[[nodiscard]] AlVal xa_be_wasm_divrem_norm(auto unsigned_, auto dt, auto zm, auto acc) {
  if (al_truthy(unsigned_) && al_truthy(zm)) {
    if (zm == int64_t{4294967295LL}) {
      return al_cons(int64_t{173}, al_cons(int64_t{167}, acc));
    } else {
      return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, acc));
    }
  } else if ((!al_truthy(unsigned_)) && al_truthy(zm)) {
    return xa_be_wasm_wrap(dt, acc);
  } else {
    return acc;
  }
}

/// Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub.
[[nodiscard]] AlVal xa_be_wasm_divrem_diet(auto ins, auto kind, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto zm = xa_be_wasm_zmask(dt);
  const auto unsigned_ = (al_equal(kind, "udiv") || al_equal(kind, "urem"));
  const auto bop = al_nth(int64_t{1}, args);
  const auto imm_k0 = al_if(al_eq(xa_air_v_op_tag(bop), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(bop); }, [&]() { return nullptr; });
  const auto imm_k = [&]() -> AlVal {
    if (!al_is_int(imm_k0)) {
      return nullptr;
    } else if (al_truthy(unsigned_) && al_truthy(zm)) {
      return al_mod(imm_k0, (zm + int64_t{1}));
    } else if (al_truthy(unsigned_)) {
      return al_mod(imm_k0, al_big_int("18446744073709551616"));
    } else {
      return xa_be_wasm_pconst_wrap(imm_k0, dt);
    }
  }();
  const auto safe_imm = al_and(
    al_is_int(imm_k),
    [&]() -> AlVal {
      return al_and(
        (!(imm_k == int64_t{0})),
        [&]() -> AlVal {
          return al_or(unsigned_, [&]() -> AlVal { return (!(imm_k == int64_t{-1})); });
        }
      );
    }
  );
  const auto stub_nm = al_cat("__wasm_", kind);
  const auto stub_info = xa_be_wasm_fn_info(stub_nm, mc);
  const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{126}, nullptr, fx, mc, acc);
  const auto a0 = xa_be_wasm_divrem_norm(unsigned_, dt, zm, al_head(r0));
  if (al_truthy(safe_imm)) {
    const auto opc = xa_be_wasm_str_case(
      kind,
      "sdiv"(int64_t{127}),
      "udiv"(int64_t{128}),
      "srem"(int64_t{129}),
      else_(int64_t{130})
    );
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(d),
      int64_t{126},
      fx,
      xa_be_wasm_wrap(dt, al_cons(opc, xa_obj_wasm_i64_const(imm_k, a0)))
    ), al_tail(r0));
  } else if (!al_is_null(stub_info)) {
    const auto r1 = xa_be_wasm_op(bop, int64_t{126}, nullptr, fx, al_tail(r0), a0);
    const auto a1 = xa_be_wasm_divrem_norm(unsigned_, dt, zm, al_head(r1));
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(d),
      int64_t{126},
      fx,
      xa_be_wasm_wrap(dt, xa_obj_wasm_call(al_nth(int64_t{0}, stub_info), a1))
    ), al_tail(r1));
  } else {
    return xa_be_wasm_divrem_fallback(ins, kind, fx, mc, acc);
  }
}

/// Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general).
[[nodiscard]] AlVal xa_be_wasm_emit_loadx_diet(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto dsk = xa_be_wasm_slot_of(dn, fx);
  const auto a0 = xa_be_wasm_slot_pre(dsk, fx, acc);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
  const auto scale = al_nth(int64_t{2}, rest);
  const auto off = al_if((xa_list_len(rest) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto ok = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(off); }, [&]() { return nullptr; });
  const auto spec = xa_be_wasm_ldx_spec_stub(mty, sk, ok, mc);
  const auto stub = al_if((!al_is_null(spec)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_ldx_gen_stub(mty, sk, mc); });
  if (!al_is_null(spec)) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, a0);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{1}, rest),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      al_head(r0)
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      dsk,
      int64_t{126},
      fx,
      xa_obj_wasm_call(al_nth(int64_t{0}, spec), al_head(r1))
    ), al_tail(r1));
  } else if (!al_is_null(stub)) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, a0);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{1}, rest),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      al_head(r0)
    );
    const auto r2 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
    return al_cons(xa_be_wasm_set_pre(
      dn,
      dsk,
      int64_t{126},
      fx,
      xa_obj_wasm_call(al_nth(int64_t{0}, stub), al_head(r2))
    ), al_tail(r2));
  } else if (!(al_is_null(xa_be_wasm_fn_info("__wasm_chk8", mc)))) {
    const auto r = xa_be_wasm_addrx(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      scale,
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      a0
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      dsk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty(mty, al_head(r))
    ), al_tail(r));
  } else {
    const auto r = xa_be_wasm_addrx_b(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      scale,
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      a0
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      dsk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), al_head(r))
    ), al_tail(r));
  }
}

/// Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`.
[[nodiscard]] AlVal xa_be_wasm_fcmp_diet(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto has_pred = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
  const auto p0 = al_if(al_truthy(has_pred), [&]() { return al_string_downcase(xa_air_v_op_arg1(al_head(args))); }, [&]() { return "eq"; });
  const auto pred = xa_be_wasm_str_case(
    p0,
    "=="("eq"),
    "!="("une"),
    "<"("olt"),
    "<="("ole"),
    ">"("ogt"),
    ">="("oge"),
    else_(p0)
  );
  const auto rem = al_if(al_truthy(has_pred), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto f32p = (al_equal(xa_be_wasm_opty(al_nth(int64_t{0}, rem), fx), "f32") ||
    al_equal(xa_be_wasm_opty(al_nth(int64_t{1}, rem), fx), "f32"));
  const auto vt = (al_truthy(f32p) ? int64_t{125} : int64_t{124});
  const auto o = (al_truthy(f32p) ? int64_t{-6} : int64_t{0});
  const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  if (al_equal(pred, "eq") ||
    al_equal(pred, "oeq") ||
    al_equal(pred, "ne") ||
    al_equal(pred, "une") ||
    al_equal(pred, "lt") ||
    al_equal(pred, "olt") ||
    al_equal(pred, "gt") ||
    al_equal(pred, "ogt") ||
    al_equal(pred, "le") ||
    al_equal(pred, "ole") ||
    al_equal(pred, "ge") ||
    al_equal(pred, "oge") ||
    al_equal(pred, "ult") ||
    al_equal(pred, "ule") ||
    al_equal(pred, "ugt") ||
    al_equal(pred, "uge")) {
    const auto r = xa_be_wasm_op2(rem, vt, fx, mc, acc);
    const auto a2 = xa_be_wasm_str_case(
      pred,
      "eq"("oeq")(al_cons((int64_t{97} + o), al_head(r))),
      "ne"("une")(al_cons((int64_t{98} + o), al_head(r))),
      "lt"("olt")(al_cons((int64_t{99} + o), al_head(r))),
      "gt"("ogt")(al_cons((int64_t{100} + o), al_head(r))),
      "le"("ole")(al_cons((int64_t{101} + o), al_head(r))),
      "ge"("oge")(al_cons((int64_t{102} + o), al_head(r))),
      "ult"(al_cons(int64_t{69}, al_cons((int64_t{102} + o), al_head(r)))),
      "ule"(al_cons(int64_t{69}, al_cons((int64_t{100} + o), al_head(r)))),
      "ugt"(al_cons(int64_t{69}, al_cons((int64_t{101} + o), al_head(r)))),
      else_(al_cons(int64_t{69}, al_cons((int64_t{99} + o), al_head(r))))
    );
    return al_cons(xa_be_wasm_set(dn, int64_t{127}, fx, a2), al_tail(r));
  } else if ((al_equal(pred, "ord") || al_equal(pred, "uno")) &&
    al_equal(al_nth(int64_t{0}, rem), al_nth(int64_t{1}, rem))) {
    const auto tf = al_if(al_truthy(f32p), [&]() { return al_get(fx, "tg"); }, [&]() { return al_get(fx, "tf"); });
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rem), vt, nullptr, fx, mc, acc);
    const auto a1 = xa_be_wasm_asm(
      al_head(r0),
      ltee(tf),
      lget(tf),
      cons(((al_equal(pred, "ord") ? int64_t{97} : int64_t{98}) + o))
    );
    return al_cons(xa_be_wasm_set(dn, int64_t{127}, fx, a1), al_tail(r0));
  } else {
    const auto tf = al_if(al_truthy(f32p), [&]() { return al_get(fx, "tg"); }, [&]() { return al_get(fx, "tf"); });
    const auto tf2 = al_if(al_truthy(f32p), [&]() { return al_get(fx, "tg2"); }, [&]() { return al_get(fx, "tf2"); });
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rem), vt, nullptr, fx, mc, acc);
    const auto a0 = xa_obj_wasm_local_set(tf, al_head(r0));
    const auto r1 = xa_be_wasm_op(al_nth(int64_t{1}, rem), vt, nullptr, fx, al_tail(r0), a0);
    const auto a1 = xa_obj_wasm_local_set(tf2, al_head(r1));
    const auto ord = xa_be_wasm_asm(
      nullptr,
      lget(tf),
      lget(tf),
      cons((int64_t{97} + o)),
      lget(tf2),
      lget(tf2),
      cons((int64_t{97} + o)),
      cons(int64_t{113})
    );
    const auto one = xa_be_wasm_asm(
      nullptr,
      lget(tf),
      lget(tf2),
      cons((int64_t{99} + o)),
      lget(tf),
      lget(tf2),
      cons((int64_t{100} + o)),
      cons(int64_t{114})
    );
    const auto a2 = xa_be_wasm_str_case(
      pred,
      "ord"(xa_be_wasm_acc_append(ord, a1)),
      "uno"(xa_be_wasm_acc_append(al_cons(int64_t{69}, ord), a1)),
      "one"(xa_be_wasm_acc_append(one, a1)),
      "ueq"(xa_be_wasm_acc_append(al_cons(int64_t{69}, one), a1)),
      else_(al_error(al_cat("unsupported on wasm32: fcmp predicate ", pred)))
    );
    return al_cons(xa_be_wasm_set(dn, int64_t{127}, fx, a2), al_tail(r1));
  }
}

/// Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general).
[[nodiscard]] AlVal xa_be_wasm_emit_storex_diet(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto n = xa_list_len(rest);
  const auto vop = al_nth(al_fx_sub(n, int64_t{1}), rest);
  const auto scale = al_nth(int64_t{2}, rest);
  const auto off = al_if((n >= int64_t{5}), [&]() { return al_nth(int64_t{3}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_opty(vop, fx); }, [&]() { return ty; });
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto ok = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(off); }, [&]() { return nullptr; });
  const auto spec = xa_be_wasm_stx_spec_stub(mty, sk, ok, mc);
  const auto stub = al_if((!al_is_null(spec)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_stx_gen_stub(mty, sk, mc); });
  if (!al_is_null(spec)) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{1}, rest),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      al_head(r0)
    );
    const auto r2 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
    return al_cons(xa_obj_wasm_call(al_nth(int64_t{0}, spec), al_head(r2)), al_tail(r2));
  } else if (!al_is_null(stub)) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{1}, rest),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      al_head(r0)
    );
    const auto r2 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
    const auto r3 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r2), al_head(r2));
    return al_cons(xa_obj_wasm_call(al_nth(int64_t{0}, stub), al_head(r3)), al_tail(r3));
  } else if (!(al_is_null(xa_be_wasm_fn_info("__wasm_chk8", mc)))) {
    const auto r0 = xa_be_wasm_addrx(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      scale,
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      acc
    );
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty(mty, al_head(r1)), al_tail(r1));
  } else {
    const auto r0 = xa_be_wasm_addrx_b(
      al_nth(int64_t{0}, rest),
      al_nth(int64_t{1}, rest),
      scale,
      off,
      xa_be_wasm_mem_width(mty),
      fx,
      mc,
      acc
    );
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), al_head(r1)), al_tail(r1));
  }
}

/// True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting.
// local
[[nodiscard]] AlVal xa_be_wasm_w256_inst_ok_p(auto ins, auto valtbl, auto mc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto d0 = al_if(al_is_pair(ds), [&]() { return al_head(ds); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_type(d0); });
  const auto has_w = al_or(
    xa_be_a64_v_wide_ty_p(dty),
    [&]() -> AlVal {
      return xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl);
    }
  );
  if (!al_truthy(has_w)) {
    return true;
  } else if (al_equal(op, "v.div") || al_equal(op, "v.sqrt")) {
    return al_and(
      al_is_pair(dty),
      [&]() -> AlVal {
        return xa_be_wasm_vfl_p(al_str(al_nth(int64_t{1}, dty)));
      }
    );
  } else if (al_equal(op, "v.fma")) {
    if (al_is_pair(dty) && al_truthy(xa_be_wasm_vfl_p(al_str(al_nth(int64_t{1}, dty))))) {
      return (!(al_is_null(xa_be_wasm_fn_info(
        xa_be_wasm_fma_helper(al_equal(al_str(al_nth(int64_t{1}, dty)), "f32"), nullptr),
        mc
      ))));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block.
// local
[[nodiscard]] AlVal xa_be_wasm_w256_insts_ok_p(auto insts, auto i, auto n, auto valtbl, auto mc) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_be_wasm_w256_inst_ok_p(xa_air_v_inst_at(insts, i), valtbl, mc))) {
    return xa_be_wasm_w256_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, valtbl, mc);
  } else {
    return nullptr;
  }
}

/// Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization.
// local
[[nodiscard]] AlVal xa_be_wasm_w256_blks_ok_p(auto blks, auto b, auto nb, auto valtbl, auto mc) {
  if (b >= nb) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, b));
    if (al_truthy(xa_be_wasm_w256_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts), valtbl, mc))) {
      return xa_be_wasm_w256_blks_ok_p(blks, al_fx_add(b, int64_t{1}), nb, valtbl, mc);
    } else {
      return nullptr;
    }
  }
}

/// Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
/// failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
[[nodiscard]] AlVal xa_be_wasm_w256_fn(auto fn, auto mc) {
  if (!al_truthy(xa_air_opt_lv_avx2_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    if (al_truthy(xa_be_wasm_w256_blks_ok_p(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      xa_air_fn_valtbl(fn),
      mc
    ))) {
      return xa_be_a64_neon_w256_fn(fn);
    } else {
      return xa_air_opt_lv_avx2_strip_fn(fn);
    }
  }
}

/// True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_i64_op_p(auto op, auto lvt) {
  const auto tg = xa_air_v_op_tag(op);
  return al_or(
    al_eq(tg, al_sym("imm-i")),
    [&]() -> AlVal {
      return al_and(
        al_eq(tg, al_sym("var")),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto v = al_get(lvt, xa_air_v_op_arg1(op));
            return (al_is_null(v) || (v == int64_t{126}));
          }();
        }
      );
    }
  );
}

/// Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`).
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_blk_add16(auto insts, auto i, auto n, auto lvt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto m1 = [&]() -> AlVal {
      if (al_equal(op, "l.add") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(al_head(ds))), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto a0 = al_nth(int64_t{0}, args);
        const auto a1 = al_nth(int64_t{1}, args);
        const auto dn = xa_air_v_dst_name(al_head(ds));
        if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(a1) == int64_t{16}) &&
          al_truthy(xa_be_wasm_vpair_i64_op_p(a0, lvt))) {
          return al_put(m, dn, a0);
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(a0) == int64_t{16}) &&
          al_truthy(xa_be_wasm_vpair_i64_op_p(a1, lvt))) {
          return al_put(m, dn, a1);
        } else {
          return m;
        }
      } else {
        return m;
      }
    }();
    return xa_be_wasm_vpair_blk_add16(insts, al_fx_add(i, int64_t{1}), n, lvt, m1);
  }
}

/// True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_off16_p(auto off0, auto off1, auto add16) {
  if (al_eq(xa_air_v_op_tag(off0), al_sym("imm-i")) &&
    al_eq(xa_air_v_op_tag(off1), al_sym("imm-i"))) {
    const auto k0 = xa_air_v_op_arg1(off0);
    const auto k1 = xa_air_v_op_arg1(off1);
    return ((k0 >= int64_t{-9223372036854775807LL-1}) &&
      (k0 <= int64_t{9223372036854775791LL}) &&
      (k1 == (k0 + int64_t{16})));
  } else if (al_eq(xa_air_v_op_tag(off1), al_sym("var"))) {
    const auto src = al_get(add16, xa_air_v_op_arg1(off1));
    return ((!al_is_null(src)) && al_equal(src, off0));
  } else {
    return nullptr;
  }
}

/// True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_match_p(auto ins0, auto ins1, auto add16, auto valtbl) {
  const auto op0 = al_str(xa_air_inst_op(ins0));
  const auto op1 = al_str(xa_air_inst_op(ins1));
  const auto a0 = xa_air_inst_args(ins0);
  const auto a1 = xa_air_inst_args(ins1);
  if (al_equal(op0, "v.load") && al_equal(op1, "v.load")) {
    const auto d0 = al_head(xa_air_inst_dsts(ins0));
    const auto d1 = al_head(xa_air_inst_dsts(ins1));
    return al_and(
      al_equal(al_nth(int64_t{1}, a0), al_nth(int64_t{1}, a1)),
      [&]() -> AlVal {
        return al_and(
          xa_be_wasm_vpair_off16_p(al_nth(int64_t{2}, a0), al_nth(int64_t{2}, a1), add16),
          [&]() -> AlVal {
            return al_and(
              xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d0)),
              [&]() -> AlVal {
                return al_and(
                  xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d1)),
                  [&]() -> AlVal {
                    return (!(al_equal(xa_air_v_dst_name(d0), xa_air_v_dst_name(d1))));
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op0, "v.store") && al_equal(op1, "v.store")) {
    return al_and(
      al_equal(al_nth(int64_t{1}, a0), al_nth(int64_t{1}, a1)),
      [&]() -> AlVal {
        return al_and(
          xa_be_wasm_vpair_off16_p(al_nth(int64_t{2}, a0), al_nth(int64_t{2}, a1), add16),
          [&]() -> AlVal {
            return al_and(
              xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(int64_t{3}, a0), valtbl)),
              [&]() -> AlVal {
                return xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(int64_t{3}, a1), valtbl));
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_scan_insts(auto insts, auto i, auto n, auto bi, auto add16, auto valtbl, auto ppos, auto fused) {
  if (i >= n) {
    return al_cons(ppos, fused);
  } else if ((al_fx_add(i, int64_t{1}) < n) &&
    al_truthy(xa_be_wasm_vpair_match_p(
      xa_air_v_inst_at(insts, i),
      xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})),
      add16,
      valtbl
    ))) {
    const auto off1 = al_nth(int64_t{2}, xa_air_inst_args(xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}))));
    const auto v1 = al_if(al_eq(xa_air_v_op_tag(off1), al_sym("var")), [&]() { return xa_air_v_op_arg1(off1); }, [&]() { return nullptr; });
    const auto fused1 = [&]() -> AlVal {
      if ((!al_is_null(v1)) && (!(al_is_null(al_get(add16, v1))))) {
        const auto c = al_get(fused, v1);
        return al_put(fused, v1, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
      } else {
        return fused;
      }
    }();
    return xa_be_wasm_vpair_scan_insts(
      insts,
      al_fx_add(i, int64_t{2}),
      n,
      bi,
      add16,
      valtbl,
      al_put(ppos, al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), i), true),
      fused1
    );
  } else {
    return xa_be_wasm_vpair_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bi,
      add16,
      valtbl,
      ppos,
      fused
    );
  }
}

/// Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_scan_blks(auto blks, auto bi, auto nb, auto lvt, auto valtbl, auto ppos, auto fused) {
  if (bi >= nb) {
    return al_cons(ppos, fused);
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto n = xa_air_v_ninsts(insts);
    const auto add16 = xa_be_wasm_vpair_blk_add16(insts, int64_t{0}, n, lvt, AlMap{});
    const auto r = xa_be_wasm_vpair_scan_insts(insts, int64_t{0}, n, bi, add16, valtbl, ppos, fused);
    return xa_be_wasm_vpair_scan_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      lvt,
      valtbl,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_dead(auto ks, auto fused, auto uses, auto srm, auto slots, auto dead) {
  if (al_is_null(ks)) {
    return dead;
  } else {
    const auto k = al_head(ks);
    const auto ok = (al_equal(al_get(fused, k), al_get(uses, k)) &&
      al_is_null(al_get(srm, k)) &&
      al_is_null(al_get(slots, k)));
    return xa_be_wasm_vpair_dead(
      al_tail(ks),
      fused,
      uses,
      srm,
      slots,
      al_if(al_truthy(ok), [&]() { return al_put(dead, k, true); }, [&]() { return dead; })
    );
  }
}

/// Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`.
[[nodiscard]] AlVal xa_be_wasm_vpair_plan(auto blks, auto nb, auto lvt, auto valtbl, auto uses, auto srm, auto slots) {
  const auto r = xa_be_wasm_vpair_scan_blks(blks, int64_t{0}, nb, lvt, valtbl, AlMap{}, AlMap{});
  const auto fused = al_tail(r);
  return al_cons(al_head(r), xa_be_wasm_vpair_dead(al_map_keys(fused), fused, uses, srm, slots, AlMap{}));
}

/// Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets.
// local
[[nodiscard]] AlVal xa_be_wasm_vmem_addr32(auto base, auto off, auto fx, auto mc, auto acc) {
  const auto k = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(off); }, [&]() { return int64_t{0}; });
  const auto ioff = xa_be_wasm_fn_info("__wasm_chk32_off", mc);
  const auto ichk = xa_be_wasm_fn_info("__wasm_chk32", mc);
  if ((!al_is_null(ioff)) && (int64_t{1} <= k) && (k <= int64_t{4080})) {
    const auto r = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(
      xa_obj_wasm_call(
        al_nth(int64_t{0}, ioff),
        xa_obj_wasm_i64_const((int64_t{4096} - k), al_head(r))
      ),
      al_tail(r),
      k
    );
  } else {
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
        return r0;
      } else {
        const auto r = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
        return al_cons(al_cons(int64_t{124}, al_head(r)), al_tail(r));
      }
    }();
    const auto a = al_if((!al_is_null(ichk)), [&]() { return xa_obj_wasm_call(al_nth(int64_t{0}, ichk), al_head(r1)); }, [&]() { return xa_be_wasm_chk_addr(int64_t{32}, fx, al_tail(r1), al_head(r1)); });
    return al_list(a, al_tail(r1), int64_t{0});
  }
}

/// True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader.
// local
[[nodiscard]] AlVal xa_be_wasm_vpair_skip_p(auto k0, auto fx) {
  const auto vp1 = al_get(fx, "vp-skip");
  const auto sp = al_get(fx, "mchk-span");
  const auto vp2 = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return al_get(sp, "vp-skip"); });
  return (((!al_is_null(vp1)) && (!(al_is_null(al_get(vp1, k0))))) ||
    ((!al_is_null(vp2)) && (!(al_is_null(al_get(vp2, k0))))));
}

/// Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer.
[[nodiscard]] AlVal xa_be_wasm_emit_vpair(auto ins0, auto ins1, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins0));
  const auto a0 = xa_air_inst_args(ins0);
  const auto a1 = xa_air_inst_args(ins1);
  const auto ti = al_get(fx, "ti");
  const auto bop = al_nth(int64_t{1}, a0);
  const auto oop = al_nth(int64_t{2}, a0);
  const auto skip = al_get(fx, "mchk-skip");
  const auto k0 = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  const auto unck = ((!al_is_null(skip)) &&
    (!(al_is_null(al_get(skip, k0)))) &&
    (!(al_is_null(al_get(skip, al_fx_add(k0, int64_t{1}))))));
  const auto r0 = [&]() -> AlVal {
    if (al_truthy(xa_be_wasm_vpair_skip_p(k0, fx))) {
      const auto rb = xa_be_wasm_op(bop, int64_t{126}, nullptr, fx, mc, acc);
      const auto ro = xa_be_wasm_op(
        oop,
        int64_t{126},
        nullptr,
        fx,
        al_tail(rb),
        xa_obj_wasm_op(int64_t{167}, al_head(rb))
      );
      return al_list(
        xa_obj_wasm_op(int64_t{106}, xa_obj_wasm_op(int64_t{167}, al_head(ro))),
        al_tail(ro),
        int64_t{0}
      );
    } else if (al_truthy(unck)) {
      return xa_be_wasm_vmem_addr_unck(bop, oop, int64_t{4080}, fx, mc, acc);
    } else {
      return xa_be_wasm_vmem_addr32(bop, oop, fx, mc, acc);
    }
  }();
  const auto mo = al_nth(int64_t{2}, r0);
  if (al_equal(op, "v.load")) {
    const auto d0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins0)));
    const auto d1 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins1)));
    const auto a = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{0}, r0);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(ti, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_load_ty_o("vec", mo, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_set(d0, int64_t{123}, fx, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_get(ti, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_load_ty_o("vec", al_fx_add(mo, int64_t{16}), _x_th_5);
      return xa_be_wasm_set(d1, int64_t{123}, fx, _x_th_6);
    }();
    return al_cons(a, al_nth(int64_t{1}, r0));
  } else {
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{3}, a0),
      int64_t{123},
      nullptr,
      fx,
      al_nth(int64_t{1}, r0),
      xa_obj_wasm_local_tee(ti, al_nth(int64_t{0}, r0))
    );
    const auto a_st0 = xa_obj_wasm_local_get(ti, xa_be_wasm_store_ty_o("vec", mo, al_head(r1)));
    const auto r2 = xa_be_wasm_op(al_nth(int64_t{3}, a1), int64_t{123}, nullptr, fx, al_tail(r1), a_st0);
    return al_cons(xa_be_wasm_store_ty_o("vec", al_fx_add(mo, int64_t{16}), al_head(r2)), al_tail(r2));
  }
}

/// True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`.
// local
[[nodiscard]] AlVal xa_be_wasm_nloop_preds_ok_p(auto ps, auto h, auto b) {
  if (al_is_null(ps)) {
    return true;
  } else if ((al_head(ps) < h) || (al_head(ps) == b)) {
    return xa_be_wasm_nloop_preds_ok_p(al_tail(ps), h, b);
  } else {
    return nullptr;
  }
}

/// Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`.
// local
[[nodiscard]] AlVal xa_be_wasm_nloops_scan(auto blks, auto bidx, auto preds, auto h, auto nb, auto hdrs, auto bodies) {
  if (al_fx_add(h, int64_t{1}) >= nb) {
    return al_cons(hdrs, bodies);
  } else {
    const auto b = al_fx_add(h, int64_t{1});
    const auto bh = xa_air_v_blk_at(blks, h);
    const auto bb = xa_air_v_blk_at(blks, b);
    const auto th = xa_air_blk_term(bh);
    const auto tb = xa_air_blk_term(bb);
    const auto ok_t = al_and(
      (!al_is_null(th)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(th)), "br"),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_blk_params(bb)),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(tb)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(xa_air_term_op(tb)), "jump"),
                      [&]() -> AlVal {
                        return al_and(
                          (al_get(bidx, xa_air_v_op_arg1(al_head(xa_air_term_args(tb)))) == h),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_get(preds, b), al_list(h)),
                              [&]() -> AlVal {
                                return xa_be_wasm_nloop_preds_ok_p(al_get(preds, h), h, b);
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
    if (!al_truthy(ok_t)) {
      return xa_be_wasm_nloops_scan(blks, bidx, preds, al_fx_add(h, int64_t{1}), nb, hdrs, bodies);
    } else {
      const auto targs = xa_air_term_args(th);
      const auto bt = al_nth(int64_t{1}, targs);
      const auto bf = al_nth(int64_t{2}, targs);
      const auto ti = al_get(bidx, xa_air_v_op_arg1(bt));
      const auto fi = al_get(bidx, xa_air_v_op_arg1(bf));
      const auto is_t = ((ti == b) && al_is_null(xa_air_v_op_arg2(bt)) && ((fi < h) || (fi > b)));
      const auto is_f = ((fi == b) && al_is_null(xa_air_v_op_arg2(bf)) && ((ti < h) || (ti > b)));
      if (al_truthy(is_t) || al_truthy(is_f)) {
        return xa_be_wasm_nloops_scan(
          blks,
          bidx,
          preds,
          al_fx_add(h, int64_t{2}),
          nb,
          al_put(hdrs, h, al_cons(b, is_t)),
          al_put(bodies, b, h)
        );
      } else {
        return xa_be_wasm_nloops_scan(blks, bidx, preds, al_fx_add(h, int64_t{1}), nb, hdrs, bodies);
      }
    }
  }
}

/// Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`.
[[nodiscard]] AlVal xa_be_wasm_nloops(auto blks, auto infos, auto bidx, auto nb) {
  return xa_be_wasm_nloops_scan(
    blks,
    bidx,
    xa_be_wasm_ssync_preds(infos, int64_t{0}, nb, AlMap{}),
    int64_t{0},
    nb,
    AlMap{},
    AlMap{}
  );
}

/// Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`.
[[nodiscard]] AlVal xa_be_wasm_emit_nloop_br(auto tm, auto bi, auto fx, auto mc, auto acc) {
  const auto args = xa_air_term_args(tm);
  const auto c0 = al_nth(int64_t{0}, args);
  const auto bt = al_nth(int64_t{1}, args);
  const auto bf = al_nth(int64_t{2}, args);
  const auto body_is_t = al_tail(al_get(al_get(fx, "nloop-hdr"), bi));
  const auto ex = al_if(al_truthy(body_is_t), [&]() { return bf; }, [&]() { return bt; });
  const auto j = xa_be_wasm_edge_idx(ex, fx);
  if ((j > bi) && al_is_null(xa_air_v_op_arg2(ex))) {
    const auto r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc);
    return al_cons(xa_be_wasm_brif(ex, bi, int64_t{1}, fx, al_head(r0)), al_tail(r0));
  } else {
    const auto r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc);
    const auto r1 = xa_be_wasm_edge(
      ex,
      bi,
      int64_t{2},
      fx,
      al_tail(r0),
      xa_obj_wasm_if(int64_t{64}, al_head(r0))
    );
    return al_cons(xa_obj_wasm_end(al_head(r1)), al_tail(r1));
  }
}

/// Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`).
[[nodiscard]] AlVal xa_be_wasm_emit_nloop_back(auto tm, auto h, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_edge_copy(al_head(xa_air_term_args(tm)), h, fx, mc, acc);
  return al_cons(xa_obj_wasm_br(int64_t{0}, al_head(r)), al_tail(r));
}

/// True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`.
// local
[[nodiscard]] AlVal xa_be_wasm_bytes_has4_p(auto bs, auto b0, auto b1, auto b2, auto b3) {
  if (al_is_null(bs) ||
    al_is_null(al_tail(bs)) ||
    al_is_null(al_tail(al_tail(bs))) ||
    al_is_null(al_tail(al_tail(al_tail(bs))))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, bs), b0) &&
    al_equal(al_nth(int64_t{1}, bs), b1) &&
    al_equal(al_nth(int64_t{2}, bs), b2) &&
    al_equal(al_nth(int64_t{3}, bs), b3)) {
    return true;
  } else {
    return xa_be_wasm_bytes_has4_p(al_tail(bs), b0, b1, b2, b3);
  }
}

/// True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`.
// local
[[nodiscard]] AlVal xa_be_wasm_bytes_has3_p(auto bs, auto b0, auto b1, auto b2) {
  if (al_is_null(bs) || al_is_null(al_tail(bs)) || al_is_null(al_tail(al_tail(bs)))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, bs), b0) &&
    al_equal(al_nth(int64_t{1}, bs), b1) &&
    al_equal(al_nth(int64_t{2}, bs), b2)) {
    return true;
  } else {
    return xa_be_wasm_bytes_has3_p(al_tail(bs), b0, b1, b2);
  }
}

/// Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission.
// local
[[nodiscard]] AlVal xa_be_wasm_f32_divsqrt_src() {
  return al_cat("(air-module wasm_f32_ds\n", "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n", "    (attrs (effects read write) loop-opt)\n", "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n", "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n", "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n", "      (= (vs (vec f32 4)) (v.sqrt va))\n", "      (= (vr (vec f32 4)) (v.div vs vb))\n", "      (v.store (type (vec f32 4)) d (i 11) vr)\n", "      (ret d))))\n");
}

/// Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`.
// local
[[nodiscard]] AlVal xa_be_wasm_w256_st_src() {
  return al_cat("(air-module wasm_w256\n", "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n", "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n", "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))))\n");
}

/// Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip.
// local
[[nodiscard]] AlVal xa_be_wasm_w256_bad_src() {
  return al_cat("(air-module wasm_w256_bad\n", "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))\n", "    (block done2 ((iy i64)) (ret a))))\n");
}

/// Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt.
[[nodiscard]] AlVal xa_be_wasm_w256_selftest() {
  const auto infos = al_put(al_put(al_put(al_put(AlMap{}, "rt_wasm_oob_trap", sexp(int64_t{0})), "__wasm_chk16", sexp(int64_t{1})), "__wasm_chk32", sexp(int64_t{2})), "__wasm_chk32_off", sexp(int64_t{3}));
  const auto mc = al_put(al_put(AlMap{}, "nogc", AlMap{}), "fns", infos);
  const auto pr = xa_air_parse_str(xa_be_wasm_w256_st_src());
  const auto fn0 = al_if(al_truthy(al_head(pr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(pr))); }, [&]() { return nullptr; });
  const auto fn1 = al_if(al_is_null(fn0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_w256_fn(fn0, mc); });
  const auto rec = al_if(al_is_null(fn1), [&]() { return nullptr; }, [&]() { return al_head(xa_be_wasm_compile_fn(fn0, nullptr, nullptr, nullptr, mc)); });
  const auto body = al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return al_reverse(al_nth(int64_t{4}, rec)); });
  const auto has_ld16 = xa_be_wasm_bytes_has4_p(body, int64_t{253}, int64_t{0}, int64_t{4}, int64_t{16});
  const auto has_st16 = xa_be_wasm_bytes_has4_p(body, int64_t{253}, int64_t{11}, int64_t{4}, int64_t{16});
  const auto has_nloop = xa_be_wasm_bytes_has3_p(body, int64_t{12}, int64_t{0}, int64_t{11});
  const auto bpr = xa_air_parse_str(xa_be_wasm_w256_bad_src());
  const auto bfn0 = al_if(al_truthy(al_head(bpr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(bpr))); }, [&]() { return nullptr; });
  const auto bfn1 = al_if(al_is_null(bfn0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_w256_fn(bfn0, mc); });
  const auto bad_ok = ((!al_is_null(bfn1)) &&
    (!al_truthy(xa_air_opt_lv_avx2_p(bfn1))) &&
    al_is_null(al_get(xa_air_fn_blkidx(bfn1), "h4")));
  const auto dpr = xa_air_parse_str(xa_be_wasm_f32_divsqrt_src());
  const auto dfn0 = al_if(al_truthy(al_head(dpr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(dpr))); }, [&]() { return nullptr; });
  const auto drec = al_if(al_is_null(dfn0), [&]() { return nullptr; }, [&]() { return al_head(xa_be_wasm_compile_fn(dfn0, nullptr, nullptr, nullptr, mc)); });
  const auto dbody = al_if(al_is_null(drec), [&]() { return nullptr; }, [&]() { return al_reverse(al_nth(int64_t{4}, drec)); });
  const auto has_f32_sqrt = xa_be_wasm_bytes_has3_p(dbody, int64_t{253}, int64_t{227}, int64_t{1});
  const auto has_f32_div = xa_be_wasm_bytes_has3_p(dbody, int64_t{253}, int64_t{231}, int64_t{1});
  const auto ok = al_and(
    (!al_is_null(fn1)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_opt_lv_avx2_p(fn1))),
        [&]() -> AlVal {
          return al_and(
            has_ld16,
            [&]() -> AlVal {
              return al_and(
                has_st16,
                [&]() -> AlVal {
                  return al_and(
                    has_nloop,
                    [&]() -> AlVal {
                      return al_and(
                        bad_ok,
                        [&]() -> AlVal {
                          return al_and(has_f32_sqrt, [&]() -> AlVal { return has_f32_div; });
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
  if (al_truthy(ok)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("wasm-w256 selftest: ", al_format_sexp(al_list(
  al_sym("ld16"),
  has_ld16,
  al_sym("st16"),
  has_st16,
  al_sym("nloop"),
  has_nloop,
  al_sym("bad"),
  bad_ok,
  al_sym("f32-sqrt"),
  has_f32_sqrt,
  al_sym("f32-div"),
  has_f32_div
)))));
  }
}

/// CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`).
// effects: !io
[[nodiscard]] AlVal xa_be_wasm_w256_selftest_cli() {
  (void)(xa_be_wasm_w256_selftest());
  (void)(al_print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt"));
  return int64_t{0};
}

/// Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_use_ops(auto stk, auto uc) {
  if (!al_is_pair(stk)) {
    return uc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_be_wasm_gd_use_ops(rem, uc);
    } else if (al_eq(al_head(x), al_sym("var"))) {
      const auto vn = al_nth(int64_t{1}, x);
      const auto c = al_get(uc, vn);
      return xa_be_wasm_gd_use_ops(
        rem,
        al_put(uc, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_eq(al_head(x), al_sym("blk-ref"))) {
      return xa_be_wasm_gd_use_ops(al_cons(al_nth(int64_t{2}, x), rem), uc);
    } else if (al_is_sym(al_head(x))) {
      return xa_be_wasm_gd_use_ops(al_cons(al_tail(x), rem), uc);
    } else {
      return xa_be_wasm_gd_use_ops(al_cons(al_head(x), al_cons(al_tail(x), rem)), uc);
    }
  }
}

/// Count SSA var uses across instructions `i..n-1` into map `uc`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_use_insts(auto insts, auto i, auto n, auto uc) {
  if (i >= n) {
    return uc;
  } else {
    return xa_be_wasm_gd_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_wasm_gd_use_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uc)
    );
  }
}

/// Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`.
[[nodiscard]] AlVal xa_be_wasm_gd_scan_blks(auto blks, auto bi, auto nb, auto bmap, auto uc) {
  if (bi >= nb) {
    return al_cons(bmap, uc);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto uc1 = xa_be_wasm_gd_use_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), uc);
    const auto tm = xa_air_blk_term(b);
    const auto uc2 = al_if(al_is_null(tm), [&]() { return uc1; }, [&]() { return xa_be_wasm_gd_use_ops(xa_air_term_args(tm), uc1); });
    return xa_be_wasm_gd_scan_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_put(bmap, xa_air_blk_name(b), b),
      uc2
    );
  }
}

/// Return single destination var name of instruction `ins`, or nil.
[[nodiscard]] AlVal xa_be_wasm_gd_dst(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_is_rtype_err_p(auto dlbl, auto dm) {
  const auto e = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, dlbl); });
  return (al_is_pair(e) &&
    al_equal(al_nth(int64_t{0}, e), "string") &&
    al_equal(al_nth(int64_t{1}, e), "Runtime type error\n"));
}

/// Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil.
[[nodiscard]] AlVal xa_be_wasm_gd_tag_tail(auto insts, auto ni) {
  if (ni < int64_t{3}) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{3}));
    const auto i1 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
    const auto i2 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
    const auto bv = xa_be_wasm_gd_dst(i0);
    const auto av = xa_be_wasm_gd_dst(i1);
    const auto cv = xa_be_wasm_gd_dst(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    if (al_truthy(bv) &&
      al_truthy(av) &&
      al_truthy(cv) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
      al_is_pair(a0) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), bv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{7}) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), av) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i"))) {
      return al_list(
        xa_air_v_op_arg1(al_head(a0)),
        bv,
        av,
        cv,
        xa_air_v_op_arg1(al_nth(int64_t{1}, a2))
      );
    } else {
      return nullptr;
    }
  }
}

/// Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil.
[[nodiscard]] AlVal xa_be_wasm_gd_err_str(auto eb) {
  if (al_is_null(eb) ||
    al_is_pair(xa_air_blk_params(eb)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(eb);
    const auto tm = xa_air_blk_term(eb);
    if ((xa_air_v_ninsts(is) == int64_t{1}) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "trap")) {
      const auto i0 = xa_air_v_inst_at(is, int64_t{0});
      const auto dn = xa_be_wasm_gd_dst(i0);
      const auto a0 = xa_air_inst_args(i0);
      const auto ta = xa_air_term_args(tm);
      if (al_truthy(dn) &&
        al_equal(al_str(xa_air_inst_op(i0)), "h.const") &&
        al_is_pair(a0) &&
        al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("imm-data")) &&
        (xa_list_len(ta) == int64_t{2}) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, ta))), "user_str") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ta)), dn)) {
        return xa_air_v_op_arg1(al_head(a0));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_jump_only_p(auto blk, auto tgt) {
  return al_and(
    (!al_is_null(blk)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_air_blk_params(blk)),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
            [&]() -> AlVal {
              return al_and(
                (xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{0}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto tm = xa_air_blk_term(blk);
                    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
                    return ((xa_list_len(ta) == int64_t{1}) &&
                      al_eq(al_head(al_head(ta)), al_sym("blk-ref")) &&
                      al_equal(al_nth(int64_t{1}, al_head(ta)), tgt) &&
                      al_is_null(al_nth(int64_t{2}, al_head(ta))));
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

/// Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
/// `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_sub104(auto b_sub, auto v, auto err, auto bmap, auto uc) {
  if (al_is_null(b_sub) ||
    al_is_pair(xa_air_blk_params(b_sub)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(b_sub)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b_sub);
    const auto tm = xa_air_blk_term(b_sub);
    const auto i0 = xa_air_v_inst_at(is, int64_t{0});
    const auto i1 = xa_air_v_inst_at(is, int64_t{1});
    const auto i2 = xa_air_v_inst_at(is, int64_t{2});
    const auto hv = xa_be_wasm_gd_dst(i0);
    const auto sv = xa_be_wasm_gd_dst(i1);
    const auto c1 = xa_be_wasm_gd_dst(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto svu = al_if(al_is_null(sv), [&]() { return int64_t{0}; }, [&]() { return al_get(uc, sv); });
    if (al_truthy(hv) &&
      al_truthy(sv) &&
      al_truthy(c1) &&
      al_equal(al_get(uc, hv), int64_t{1}) &&
      al_equal(al_get(uc, c1), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
      (xa_list_len(a0) == int64_t{3}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), v) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{-5}) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), hv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{248}) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), sv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{104}) &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c1) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
      const auto ok_nm = al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
      const auto f1 = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
      if (al_equal(svu, int64_t{1}) &&
        (al_equal(f1, err) || al_truthy(xa_be_wasm_gd_jump_only_p(al_get(bmap, f1), err)))) {
        return ok_nm;
      } else if (al_equal(svu, int64_t{2}) || al_equal(svu, int64_t{3})) {
        const auto b120 = al_get(bmap, f1);
        if ((!al_is_null(b120)) &&
          al_is_null(xa_air_blk_params(b120)) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b120), "handler")))) &&
          (xa_air_v_ninsts(xa_air_blk_insts(b120)) == int64_t{1}) &&
          (!al_is_null(xa_air_blk_term(b120)))) {
          const auto j0 = xa_air_v_inst_at(xa_air_blk_insts(b120), int64_t{0});
          const auto c2 = xa_be_wasm_gd_dst(j0);
          const auto ja = xa_air_inst_args(j0);
          const auto jtm = xa_air_blk_term(b120);
          const auto jop = al_str(xa_air_term_op(jtm));
          const auto jta = xa_air_term_args(jtm);
          const auto eq120 = al_and(
            c2,
            [&]() -> AlVal {
              return (al_equal(al_str(xa_air_inst_op(j0)), "l.eq") &&
                (xa_list_len(ja) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ja)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ja)), sv) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ja)), al_sym("imm-i")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ja)), int64_t{120}));
            }
          );
          const auto jmp_err = al_and(
            eq120,
            [&]() -> AlVal {
              return (al_equal(svu, int64_t{2}) &&
                al_is_null(al_get(uc, c2)) &&
                al_equal(jop, "jump") &&
                (xa_list_len(jta) == int64_t{1}) &&
                al_eq(al_head(al_head(jta)), al_sym("blk-ref")) &&
                al_equal(al_nth(int64_t{1}, al_head(jta)), err) &&
                al_is_null(al_nth(int64_t{2}, al_head(jta))));
            }
          );
          const auto f2 = [&]() -> AlVal {
            if (al_truthy(eq120) &&
              al_equal(al_get(uc, c2), int64_t{1}) &&
              al_equal(jop, "br") &&
              (xa_list_len(jta) == int64_t{3}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, jta)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, jta)), c2) &&
              al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, jta)), err) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, jta))) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, jta)))) {
              return al_nth(int64_t{1}, al_nth(int64_t{2}, jta));
            } else {
              return nullptr;
            }
          }();
          if (al_truthy(jmp_err)) {
            return ok_nm;
          } else if (al_is_null(f2)) {
            return nullptr;
          } else if (al_equal(svu, int64_t{2})) {
            if (al_equal(f2, err) || al_truthy(xa_be_wasm_gd_jump_only_p(al_get(bmap, f2), err))) {
              return ok_nm;
            } else {
              return nullptr;
            }
          } else {
            const auto b152 = al_get(bmap, f2);
            if ((!al_is_null(b152)) &&
              al_is_null(xa_air_blk_params(b152)) &&
              (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b152), "handler")))) &&
              (xa_air_v_ninsts(xa_air_blk_insts(b152)) == int64_t{1}) &&
              al_equal(al_str(xa_air_term_op(xa_air_blk_term(b152))), "br")) {
              const auto k0 = xa_air_v_inst_at(xa_air_blk_insts(b152), int64_t{0});
              const auto c3 = xa_be_wasm_gd_dst(k0);
              const auto ka = xa_air_inst_args(k0);
              const auto kta = xa_air_term_args(xa_air_blk_term(b152));
              if (al_truthy(c3) &&
                al_equal(al_get(uc, c3), int64_t{1}) &&
                al_equal(al_str(xa_air_inst_op(k0)), "l.eq") &&
                (xa_list_len(ka) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ka)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ka)), sv) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ka)), al_sym("imm-i")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ka)), int64_t{152}) &&
                (xa_list_len(kta) == int64_t{3}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, kta)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, kta)), c3) &&
                al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, kta)), err) &&
                al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, kta))) &&
                al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, kta)), err) &&
                al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, kta)))) {
                return ok_nm;
              } else {
                return nullptr;
              }
            } else {
              return nullptr;
            }
          }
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
}

/// Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
/// strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_struct(auto b_len, auto v, auto err, auto bmap, auto uc) {
  const auto ni = [&]() -> AlVal {
    if (al_is_null(b_len) ||
      al_is_pair(xa_air_blk_params(b_len)) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler"))) {
      return int64_t{-1};
    } else {
      return xa_air_v_ninsts(xa_air_blk_insts(b_len));
    }
  }();
  if ((!(ni == int64_t{3})) && (!(ni == int64_t{2}))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b_len);
    const auto tm = xa_air_blk_term(b_len);
    const auto i0 = xa_air_v_inst_at(is, int64_t{0});
    const auto a0 = xa_air_inst_args(i0);
    const auto lv = xa_be_wasm_gd_dst(i0);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto len_fx = [&]() -> AlVal {
      if (al_truthy(lv) &&
        al_equal(al_get(uc, lv), int64_t{1}) &&
        al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
        (xa_list_len(a0) == int64_t{3}) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), v) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{3}) &&
        (xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), err) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
        if (ni == int64_t{3}) {
          const auto i1 = xa_air_v_inst_at(is, int64_t{1});
          const auto i2 = xa_air_v_inst_at(is, int64_t{2});
          const auto lfx = xa_be_wasm_gd_dst(i1);
          const auto cl = xa_be_wasm_gd_dst(i2);
          const auto a1 = xa_air_inst_args(i1);
          const auto a2 = xa_air_inst_args(i2);
          if (al_truthy(lfx) &&
            al_truthy(cl) &&
            al_equal(al_get(uc, lfx), int64_t{1}) &&
            al_equal(al_get(uc, cl), int64_t{1}) &&
            al_equal(al_str(xa_air_inst_op(i1)), "l.shl") &&
            (xa_list_len(a1) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lv) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{3}) &&
            al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
            (xa_list_len(a2) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), lfx) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), cl)) {
            const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, a2));
            if (al_is_int(c) && (!al_is_f64(c))) {
              return c;
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        } else {
          const auto i1 = xa_air_v_inst_at(is, int64_t{1});
          const auto cl = xa_be_wasm_gd_dst(i1);
          const auto a1 = xa_air_inst_args(i1);
          const auto rl = al_if((xa_list_len(a1) == int64_t{2}), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, a1)); }, [&]() { return nullptr; });
          if (al_truthy(cl) &&
            al_equal(al_get(uc, cl), int64_t{1}) &&
            al_equal(al_str(xa_air_inst_op(i1)), "l.eq") &&
            (xa_list_len(a1) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lv) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
            al_is_int(rl) &&
            (!al_is_f64(rl)) &&
            (rl >= int64_t{0}) &&
            (rl <= int64_t{144115188075855871LL}) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), cl)) {
            return al_shl(rl, int64_t{3});
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(len_fx)) {
      const auto bt = al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, ta)));
      if ((!al_is_null(bt)) &&
        al_is_null(xa_air_blk_params(bt)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler")))) &&
        (xa_air_v_ninsts(xa_air_blk_insts(bt)) == int64_t{5}) &&
        al_equal(al_str(xa_air_term_op(xa_air_blk_term(bt))), "br")) {
        const auto tis = xa_air_blk_insts(bt);
        const auto tta = xa_air_term_args(xa_air_blk_term(bt));
        const auto t0 = xa_air_v_inst_at(tis, int64_t{0});
        const auto t1 = xa_air_v_inst_at(tis, int64_t{1});
        const auto t2 = xa_air_v_inst_at(tis, int64_t{2});
        const auto t3 = xa_air_v_inst_at(tis, int64_t{3});
        const auto t4 = xa_air_v_inst_at(tis, int64_t{4});
        const auto tv = xa_be_wasm_gd_dst(t0);
        const auto sv = xa_be_wasm_gd_dst(t1);
        const auto tb = xa_be_wasm_gd_dst(t2);
        const auto sb = xa_be_wasm_gd_dst(t3);
        const auto ct = xa_be_wasm_gd_dst(t4);
        if (al_truthy(tv) &&
          al_truthy(sv) &&
          al_truthy(tb) &&
          al_truthy(sb) &&
          al_truthy(ct) &&
          al_equal(al_get(uc, tv), int64_t{1}) &&
          al_equal(al_get(uc, sv), int64_t{1}) &&
          al_equal(al_get(uc, tb), int64_t{1}) &&
          al_equal(al_get(uc, sb), int64_t{1}) &&
          al_equal(al_get(uc, ct), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(t0)), "l.load") &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(t0))), "val") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(t0))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(t0))), v) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(t0))), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_inst_args(t0))), int64_t{11}) &&
          al_equal(al_str(xa_air_inst_op(t1)), "h.const") &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(t1))), al_sym("imm-sym")) &&
          al_equal(al_str(xa_air_inst_op(t2)), "l.val.bits") &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(t2))), tv) &&
          al_equal(al_str(xa_air_inst_op(t3)), "l.val.bits") &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(t3))), sv) &&
          al_equal(al_str(xa_air_inst_op(t4)), "l.eq") &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(t4))), tb) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(t4))), sb) &&
          (xa_list_len(tta) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tta)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tta)), ct) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tta))) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, tta)), err) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tta)))) {
          return al_list(
            len_fx,
            xa_air_v_op_arg1(al_head(xa_air_inst_args(t1))),
            al_nth(int64_t{1}, al_nth(int64_t{1}, tta))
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
}

/// Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
/// and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_adt(auto b_len, auto v, auto err, auto bmap, auto uc) {
  const auto ni = [&]() -> AlVal {
    if (al_is_null(b_len) ||
      al_is_pair(xa_air_blk_params(b_len)) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler"))) {
      return int64_t{-1};
    } else {
      return xa_air_v_ninsts(xa_air_blk_insts(b_len));
    }
  }();
  if ((!(ni == int64_t{3})) && (!(ni == int64_t{2}))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b_len);
    const auto tm = xa_air_blk_term(b_len);
    const auto i0 = xa_air_v_inst_at(is, int64_t{0});
    const auto a0 = xa_air_inst_args(i0);
    const auto lv = xa_be_wasm_gd_dst(i0);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto len_ok = al_and(
      lv,
      [&]() -> AlVal {
        return (al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
          (xa_list_len(a0) == int64_t{3}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), v) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{3}) &&
          (xa_list_len(ta) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), err) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))));
      }
    );
    const auto lv_u = al_if(al_truthy(lv), [&]() { return al_get(uc, lv); }, [&]() { return int64_t{0}; });
    const auto lfx_res = [&]() -> AlVal {
      if (!al_truthy(len_ok)) {
        return nullptr;
      } else if (ni == int64_t{3}) {
        const auto i1 = xa_air_v_inst_at(is, int64_t{1});
        const auto i2 = xa_air_v_inst_at(is, int64_t{2});
        const auto lfx = xa_be_wasm_gd_dst(i1);
        const auto cl = xa_be_wasm_gd_dst(i2);
        const auto a1 = xa_air_inst_args(i1);
        const auto a2 = xa_air_inst_args(i2);
        if (al_truthy(lfx) &&
          al_truthy(cl) &&
          al_equal(al_get(uc, cl), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(i1)), "l.shl") &&
          (xa_list_len(a1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lv) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{3}) &&
          al_equal(al_str(xa_air_inst_op(i2)), "l.ge") &&
          (xa_list_len(a2) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), cl)) {
          if (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), lfx) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{8}) &&
            (lv_u >= int64_t{1})) {
            return al_cons(lfx, al_if((lv_u > int64_t{1}), [&]() { return lv; }, [&]() { return nullptr; }));
          } else if (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), lv) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{1}) &&
            (lv_u >= int64_t{2})) {
            return al_cons(lfx, al_if((lv_u > int64_t{2}), [&]() { return lv; }, [&]() { return nullptr; }));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        const auto i1 = xa_air_v_inst_at(is, int64_t{1});
        const auto cl = xa_be_wasm_gd_dst(i1);
        const auto a1 = xa_air_inst_args(i1);
        if (al_truthy(cl) &&
          (lv_u >= int64_t{1}) &&
          al_equal(al_get(uc, cl), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(i1)), "l.ge") &&
          (xa_list_len(a1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lv) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{1}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), cl)) {
          return al_cons(nullptr, al_if((lv_u > int64_t{1}), [&]() { return lv; }, [&]() { return nullptr; }));
        } else {
          return nullptr;
        }
      }
    }();
    if (!al_is_null(lfx_res)) {
      const auto lfx = al_head(lfx_res);
      const auto live_lv = al_tail(lfx_res);
      const auto bt0 = al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, ta)));
      if ((!al_is_null(bt0)) &&
        al_is_null(xa_air_blk_params(bt0)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt0), "handler")))) &&
        (xa_air_v_ninsts(xa_air_blk_insts(bt0)) == int64_t{4}) &&
        al_equal(al_str(xa_air_term_op(xa_air_blk_term(bt0))), "br")) {
        const auto tis = xa_air_blk_insts(bt0);
        const auto tta = xa_air_term_args(xa_air_blk_term(bt0));
        const auto t0 = xa_air_v_inst_at(tis, int64_t{0});
        const auto t1 = xa_air_v_inst_at(tis, int64_t{1});
        const auto t2 = xa_air_v_inst_at(tis, int64_t{2});
        const auto t3 = xa_air_v_inst_at(tis, int64_t{3});
        const auto tv = xa_be_wasm_gd_dst(t0);
        const auto tb = xa_be_wasm_gd_dst(t1);
        const auto ta_v = xa_be_wasm_gd_dst(t2);
        const auto ct0 = xa_be_wasm_gd_dst(t3);
        const auto cse_ct = al_and(ct0, [&]() -> AlVal { return al_equal(al_get(uc, ct0), int64_t{4}); });
        const auto lb1_ct = al_and(ct0, [&]() -> AlVal { return al_equal(al_get(uc, ct0), int64_t{1}); });
        const auto blo = [&]() -> AlVal {
          if (al_truthy(tv) &&
            al_truthy(tb) &&
            al_truthy(ta_v) &&
            al_truthy(ct0) &&
            al_equal(al_get(uc, tv), int64_t{4}) &&
            al_equal(al_get(uc, tb), int64_t{4}) &&
            ((al_truthy(cse_ct) && al_equal(al_get(uc, ta_v), int64_t{2})) ||
              (al_truthy(lb1_ct) &&
                (al_equal(al_get(uc, ta_v), int64_t{3}) || al_equal(al_get(uc, ta_v), int64_t{4})))) &&
            al_equal(al_str(xa_air_inst_op(t0)), "l.load") &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(t0))), "val") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(t0))), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(t0))), v) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(t0))), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_inst_args(t0))), int64_t{11}) &&
            al_equal(al_str(xa_air_inst_op(t1)), "l.val.bits") &&
            al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(t1))), tv) &&
            al_equal(al_str(xa_air_inst_op(t2)), "l.and") &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(t2))), tb) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(t2))), int64_t{7}) &&
            al_equal(al_str(xa_air_inst_op(t3)), "l.eq") &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(t3))), ta_v) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(t3))), int64_t{0}) &&
            (xa_list_len(tta) == int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tta)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tta)), ct0) &&
            al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tta))) &&
            al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tta)))) {
            return al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, tta)));
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(blo)) &&
          al_is_null(xa_air_blk_params(blo)) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blo), "handler")))) &&
          (xa_air_v_ninsts(xa_air_blk_insts(blo)) == int64_t{1}) &&
          al_equal(al_str(xa_air_term_op(xa_air_blk_term(blo))), "br")) {
          const auto lo0 = xa_air_v_inst_at(xa_air_blk_insts(blo), int64_t{0});
          const auto clo = xa_be_wasm_gd_dst(lo0);
          const auto lota = xa_air_term_args(xa_air_blk_term(blo));
          const auto lo_w = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(lo0)));
          const auto lo_fa = al_if((xa_list_len(lota) == int64_t{3}), [&]() { return al_nth(int64_t{2}, al_nth(int64_t{2}, lota)); }, [&]() { return nullptr; });
          const auto bhi = [&]() -> AlVal {
            if (al_truthy(clo) &&
              al_equal(al_get(uc, clo), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(lo0)), "l.ge") &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(lo0))), tb) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(lo0))), al_sym("imm-i")) &&
              al_is_int(lo_w) &&
              (!al_is_f64(lo_w)) &&
              (lo_w >= int64_t{0}) &&
              (lo_w <= int64_t{1152921504606846975LL}) &&
              ((lo_w & int64_t{7}) == int64_t{0}) &&
              (xa_list_len(lota) == int64_t{3}) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, lota)), clo) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, lota))) &&
              al_truthy([&]() -> AlVal {
                if (al_truthy(cse_ct)) {
                  return ((xa_list_len(lo_fa) == int64_t{1}) &&
                    al_eq(xa_air_v_op_tag(al_head(lo_fa)), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(al_head(lo_fa)), ct0));
                } else {
                  return al_is_null(lo_fa);
                }
              }())) {
              return al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, lota)));
            } else {
              return nullptr;
            }
          }();
          if ((!al_is_null(bhi)) &&
            al_is_null(xa_air_blk_params(bhi)) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bhi), "handler")))) &&
            (xa_air_v_ninsts(xa_air_blk_insts(bhi)) == int64_t{1}) &&
            al_equal(al_str(xa_air_term_op(xa_air_blk_term(bhi))), "br")) {
            const auto hi0 = xa_air_v_inst_at(xa_air_blk_insts(bhi), int64_t{0});
            const auto chi = xa_be_wasm_gd_dst(hi0);
            const auto hita = xa_air_term_args(xa_air_blk_term(bhi));
            const auto hi_w = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(hi0)));
            const auto hi_fa = al_if((xa_list_len(hita) == int64_t{3}), [&]() { return al_nth(int64_t{2}, al_nth(int64_t{2}, hita)); }, [&]() { return nullptr; });
            const auto ok = al_if((xa_list_len(hita) == int64_t{3}), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, hita)); }, [&]() { return nullptr; });
            const auto bj_nm = al_if((xa_list_len(hita) == int64_t{3}), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, hita)); }, [&]() { return nullptr; });
            if (al_truthy(chi) &&
              al_equal(al_get(uc, chi), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(hi0)), "l.lt") &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(hi0))), tb) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(hi0))), al_sym("imm-i")) &&
              al_is_int(hi_w) &&
              (!al_is_f64(hi_w)) &&
              (hi_w >= lo_w) &&
              (hi_w <= int64_t{1152921504606846975LL}) &&
              ((hi_w & int64_t{7}) == int64_t{0}) &&
              (xa_list_len(hita) == int64_t{3}) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, hita)), chi) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, hita))) &&
              al_equal(bj_nm, al_nth(int64_t{1}, al_nth(int64_t{2}, lota))) &&
              al_truthy([&]() -> AlVal {
                if (al_truthy(cse_ct)) {
                  return ((xa_list_len(hi_fa) == int64_t{1}) &&
                    al_eq(xa_air_v_op_tag(al_head(hi_fa)), al_sym("var")) &&
                    al_equal(xa_air_v_op_arg1(al_head(hi_fa)), ct0));
                } else {
                  return al_is_null(hi_fa);
                }
              }()) &&
              al_truthy(xa_be_wasm_gd_adt_slow_ok_p(
                al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{2}, tta))),
                al_get(bmap, bj_nm),
                bj_nm,
                tv,
                tb,
                ta_v,
                ct0,
                lo_w,
                hi_w,
                ok,
                err,
                bmap,
                uc
              ))) {
              return al_list(lfx, lo_w, hi_w, ok, live_lv);
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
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
}

/// Copy `insts[0..end-1]` into a reversed list `acc`.
[[nodiscard]] AlVal xa_be_wasm_gd_prefix_rev(auto insts, auto i, auto end, auto acc) {
  if (i >= end) {
    return acc;
  } else {
    return xa_be_wasm_gd_prefix_rev(
      insts,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure.
[[nodiscard]] AlVal xa_be_wasm_gd_keep_tail(auto insts, auto ni, auto bv, auto av, auto cv, auto uc, auto acc) {
  const auto kcv = ([&]() -> AlVal {
    const auto c = al_get(uc, cv);
    if (al_is_null(c)) {
      return int64_t{0};
    } else {
      return c;
    }
  }() > int64_t{1});
  const auto kav = al_or(
    kcv,
    [&]() -> AlVal {
      return ([&]() -> AlVal {
        const auto c = al_get(uc, av);
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }() > int64_t{1});
    }
  );
  const auto kbv = al_or(
    kav,
    [&]() -> AlVal {
      return ([&]() -> AlVal {
        const auto c = al_get(uc, bv);
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }() > int64_t{1});
    }
  );
  const auto a0 = al_if(al_truthy(kbv), [&]() { return al_cons(xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{3})), acc); }, [&]() { return acc; });
  const auto a1 = al_if(al_truthy(kav), [&]() { return al_cons(xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})), a0); }, [&]() { return a0; });
  if (al_truthy(kcv)) {
    return al_cons(xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})), a1);
  } else {
    return a1;
  }
}

/// Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
/// Returns `(cons vals-list t)` on match, else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_vstores(auto insts, auto idx, auto k, auto p, auto off, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, idx);
    const auto args = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.store") &&
      (xa_list_len(args) == int64_t{4}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), "val") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), p) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), off) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("var"))) {
      return xa_be_wasm_gd_match_vstores(
        insts,
        al_fx_add(idx, int64_t{1}),
        al_fx_sub(k, int64_t{1}),
        p,
        al_fx_add(off, int64_t{8}),
        al_cons(al_nth(int64_t{3}, args), acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_vec_rt_name(auto k) {
  if (k == int64_t{1}) {
    return "rt_alloc_vec1_wasm";
  } else if (k == int64_t{2}) {
    return "rt_alloc_vec2_wasm";
  } else if (k == int64_t{3}) {
    return "rt_alloc_vec3_wasm";
  } else if (k == int64_t{4}) {
    return "rt_alloc_vec4_wasm";
  } else if (k == int64_t{5}) {
    return "rt_alloc_vec5_wasm";
  } else if (k == int64_t{6}) {
    return "rt_alloc_vec6_wasm";
  } else if (k == int64_t{7}) {
    return "rt_alloc_vec7_wasm";
  } else {
    return "rt_alloc_vec8_wasm";
  }
}

/// Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_alloc_insts(auto insts, auto i, auto n, auto uc, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto i0 = xa_air_v_inst_at(insts, i);
    const auto op0 = al_str(xa_air_inst_op(i0));
    const auto p = al_if(al_equal(op0, "l.alloc"), [&]() { return xa_be_wasm_gd_dst(i0); }, [&]() { return nullptr; });
    const auto a0 = al_if(al_is_null(p), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(i0); });
    const auto sz = [&]() -> AlVal {
      if ((xa_list_len(a0) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, a0));
      } else {
        return int64_t{-1};
      }
    }();
    const auto hdr = al_if((sz >= int64_t{0}), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, a0)); }, [&]() { return int64_t{-1}; });
    if ((sz == int64_t{24}) &&
      (hdr == int64_t{6152}) &&
      (al_fx_add(i, int64_t{4}) <= n) &&
      al_equal(al_get(uc, p), int64_t{3})) {
      const auto vs = xa_be_wasm_gd_match_vstores(
        insts,
        al_fx_add(i, int64_t{1}),
        int64_t{2},
        p,
        int64_t{8},
        nullptr
      );
      const auto it = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{3}));
      const auto ta = xa_air_inst_args(it);
      if ((!al_is_null(vs)) &&
        al_equal(al_str(xa_air_inst_op(it)), "l.tag") &&
        (xa_list_len(ta) == int64_t{2}) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), p) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ta)), int64_t{1})) {
        return xa_be_wasm_gd_alloc_insts(
          insts,
          al_fx_add(i, int64_t{4}),
          n,
          uc,
          al_cons(xa_air_mk_inst(
            xa_air_inst_dsts(it),
            "call.rt",
            al_cons(al_list(al_sym("imm-sym"), "rt_b_cons"), vs),
            xa_air_inst_facts(it),
            xa_air_inst_src(it),
            xa_air_inst_attrs(it)
          ), acc)
        );
      } else {
        return xa_be_wasm_gd_alloc_insts(insts, al_fx_add(i, int64_t{1}), n, uc, al_cons(i0, acc));
      }
    } else if ((sz >= int64_t{24}) &&
      (sz <= int64_t{80}) &&
      ((sz & int64_t{7}) == int64_t{0}) &&
      (hdr == (al_shl(sz, int64_t{8}) | int64_t{104}))) {
      const auto k = al_shr(al_fx_sub(sz, int64_t{16}), int64_t{3});
      const auto end = al_fx_add(i, al_fx_add(k, int64_t{3}));
      if ((end <= n) && al_equal(al_get(uc, p), al_fx_add(k, int64_t{2}))) {
        const auto i1 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}));
        const auto a1 = xa_air_inst_args(i1);
        const auto vs = [&]() -> AlVal {
          if (al_equal(al_str(xa_air_inst_op(i1)), "l.store") &&
            (xa_list_len(a1) == int64_t{4}) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), "i64") &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), p) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a1)), int64_t{8}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, a1)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, a1)), k)) {
            return xa_be_wasm_gd_match_vstores(insts, al_fx_add(i, int64_t{2}), k, p, int64_t{16}, nullptr);
          } else {
            return nullptr;
          }
        }();
        const auto it = xa_air_v_inst_at(insts, al_fx_sub(end, int64_t{1}));
        const auto ta = xa_air_inst_args(it);
        if ((!al_is_null(vs)) &&
          al_equal(al_str(xa_air_inst_op(it)), "l.tag") &&
          (xa_list_len(ta) == int64_t{2}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), p) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ta)), int64_t{5})) {
          return xa_be_wasm_gd_alloc_insts(
            insts,
            end,
            n,
            uc,
            al_cons(xa_air_mk_inst(
              xa_air_inst_dsts(it),
              "call.rt",
              al_cons(al_list(al_sym("imm-sym"), xa_be_wasm_gd_vec_rt_name(k)), vs),
              xa_air_inst_facts(it),
              xa_air_inst_src(it),
              xa_air_inst_attrs(it)
            ), acc)
          );
        } else {
          return xa_be_wasm_gd_alloc_insts(insts, al_fx_add(i, int64_t{1}), n, uc, al_cons(i0, acc));
        }
      } else {
        return xa_be_wasm_gd_alloc_insts(insts, al_fx_add(i, int64_t{1}), n, uc, al_cons(i0, acc));
      }
    } else {
      return xa_be_wasm_gd_alloc_insts(insts, al_fx_add(i, int64_t{1}), n, uc, al_cons(i0, acc));
    }
  }
}

/// First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`.
[[nodiscard]] AlVal xa_be_wasm_gd_fresh(auto pfx, auto vt, auto uc, auto nid) {
  const auto nm = al_cat(pfx, al_str(nid));
  if ((!(al_is_null(al_get(vt, nm)))) || (!(al_is_null(al_get(uc, nm))))) {
    return xa_be_wasm_gd_fresh(pfx, vt, uc, al_fx_add(nid, int64_t{1}));
  } else {
    return al_cons(nm, al_fx_add(nid, int64_t{1}));
  }
}

/// Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_outline_blks(auto blks, auto bi, auto nb, auto bmap, auto uc, auto dm, auto vt, auto nid, auto acc) {
  if (bi >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), vt, nid);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto insts0 = xa_air_blk_insts(b);
    const auto insts = xa_be_wasm_gd_alloc_insts(insts0, int64_t{0}, xa_air_v_ninsts(insts0), uc, nullptr);
    const auto ni = xa_air_v_ninsts(insts);
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tsrc = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_src(tm); });
    const auto tt = [&]() -> AlVal {
      if (al_equal(top, "br") &&
        (xa_list_len(ta) == int64_t{3}) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
        return xa_be_wasm_gd_tag_tail(insts, ni);
      } else {
        return nullptr;
      }
    }();
    if (al_equal(top, "br") &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ta), al_nth(int64_t{2}, ta))) {
      return xa_be_wasm_gd_outline_blks(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        dm,
        vt,
        nid,
        al_cons(xa_air_mk_blk(
          xa_air_blk_id(b),
          bn,
          xa_air_blk_params(b),
          insts,
          xa_air_mk_term("jump", al_list(al_nth(int64_t{1}, ta)), tsrc, xa_air_term_attrs(tm)),
          xa_air_blk_attrs(b)
        ), acc)
      );
    } else if ((!al_is_null(tt)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), al_nth(int64_t{3}, tt))) {
      const auto v = al_nth(int64_t{0}, tt);
      const auto bv = al_nth(int64_t{1}, tt);
      const auto av = al_nth(int64_t{2}, tt);
      const auto cv = al_nth(int64_t{3}, tt);
      const auto k = al_nth(int64_t{4}, tt);
      const auto ok = al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
      const auto err = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
      const auto eb = al_get(bmap, err);
      const auto estr = xa_be_wasm_gd_err_str(eb);
      const auto rtype_p = al_and(
        (!al_is_null(estr)),
        [&]() -> AlVal {
          return xa_be_wasm_gd_is_rtype_err_p(estr, dm);
        }
      );
      const auto sub_len = al_if(((k == int64_t{5}) && al_truthy(rtype_p)), [&]() { return xa_be_wasm_gd_match_sub104(al_get(bmap, ok), v, err, bmap, uc); }, [&]() { return nullptr; });
      const auto st_m = al_if(al_is_null(sub_len), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_match_struct(al_get(bmap, sub_len), v, err, bmap, uc); });
      const auto adt_m = al_if((al_is_null(sub_len) || (!al_is_null(st_m))), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_match_adt(al_get(bmap, sub_len), v, err, bmap, uc); });
      const auto etrap = [&]() -> AlVal {
        if ((!al_is_null(eb)) &&
          al_is_null(xa_air_blk_params(eb)) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler")))) &&
          (xa_air_v_ninsts(xa_air_blk_insts(eb)) == int64_t{0}) &&
          (!al_is_null(xa_air_blk_term(eb))) &&
          al_equal(al_str(xa_air_term_op(xa_air_blk_term(eb))), "trap")) {
          return xa_air_term_args(xa_air_blk_term(eb));
        } else {
          return nullptr;
        }
      }();
      const auto ekind = al_if(al_is_pair(etrap), [&]() { return al_str(xa_air_v_op_arg1(al_head(etrap))); }, [&]() { return ""; });
      if (!al_is_null(st_m)) {
        const auto fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid);
        const auto svar = al_head(fr);
        const auto p0 = xa_be_wasm_gd_keep_tail(
          insts,
          ni,
          bv,
          av,
          cv,
          uc,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
        );
        const auto p1 = al_cons(xa_air_mk_inst(
          nullptr,
          "call.rt",
          al_list(
            al_list(al_sym("imm-sym"), "rt_wasm_chk_struct"),
            al_list(al_sym("var"), v),
            al_list(al_sym("imm-i"), al_nth(int64_t{0}, st_m)),
            al_list(al_sym("var"), svar)
          ),
          nullptr,
          tsrc,
          nullptr
        ), al_cons(xa_air_mk_inst(
          al_list(al_list(svar, "val")),
          "h.const",
          al_list(al_list(al_sym("imm-sym"), al_nth(int64_t{1}, st_m))),
          nullptr,
          tsrc,
          nullptr
        ), p0));
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          al_put(vt, svar, al_list(svar, "val", nullptr)),
          al_tail(fr),
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p1)),
            xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{2}, st_m), nullptr)),
              tsrc,
              nullptr
            ),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else if (!al_is_null(adt_m)) {
        const auto lfx0 = al_nth(int64_t{0}, adt_m);
        const auto live_lv = al_nth(int64_t{4}, adt_m);
        const auto fr = al_if(al_is_null(lfx0), [&]() { return xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid); }, [&]() { return al_cons(lfx0, nid); });
        const auto dvar = al_head(fr);
        const auto vt1 = al_if(al_is_null(lfx0), [&]() { return al_put(vt, dvar, al_list(dvar, "i64", nullptr)); }, [&]() { return vt; });
        const auto nid1 = al_tail(fr);
        const auto p0 = xa_be_wasm_gd_keep_tail(
          insts,
          ni,
          bv,
          av,
          cv,
          uc,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
        );
        const auto p1 = al_cons(xa_air_mk_inst(
          al_list(al_list(dvar, "i64")),
          "call.rt",
          al_list(
            al_list(al_sym("imm-sym"), "rt_wasm_chk_adt"),
            al_list(al_sym("var"), v),
            al_list(al_sym("imm-i"), al_nth(int64_t{1}, adt_m)),
            al_list(al_sym("imm-i"), al_nth(int64_t{2}, adt_m))
          ),
          nullptr,
          tsrc,
          nullptr
        ), p0);
        const auto p2 = [&]() -> AlVal {
          if (al_is_null(live_lv)) {
            return p1;
          } else {
            return al_cons(xa_air_mk_inst(
              al_list(al_list(live_lv, "i64")),
              "l.load",
              al_list(
                al_list(al_sym("imm-type"), "i64"),
                al_list(al_sym("var"), v),
                al_list(al_sym("imm-i"), int64_t{3})
              ),
              nullptr,
              tsrc,
              nullptr
            ), p1);
          }
        }();
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt1,
          nid1,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p2)),
            xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), al_nth(int64_t{3}, adt_m), nullptr)),
              tsrc,
              nullptr
            ),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else if (((k == int64_t{2}) && al_equal(ekind, "type") && (xa_list_len(etrap) == int64_t{1})) ||
        ((k == int64_t{1}) && al_equal(ekind, "pair") && (xa_list_len(etrap) == int64_t{1})) ||
        ((k == int64_t{0}) && al_equal(ekind, "int") && (xa_list_len(etrap) == int64_t{1})) ||
        ((k == int64_t{0}) &&
          al_equal(ekind, "i64") &&
          (xa_list_len(etrap) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, etrap)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, etrap)), v))) {
        const auto rnm = [&]() -> AlVal {
          if (k == int64_t{2}) {
            return "rt_wasm_chk_tag2";
          } else if (k == int64_t{1}) {
            return "rt_wasm_chk_pair";
          } else if (al_equal(ekind, "i64")) {
            return "rt_wasm_chk_i64";
          } else {
            return "rt_wasm_chk_int";
          }
        }();
        const auto p0 = xa_be_wasm_gd_keep_tail(
          insts,
          ni,
          bv,
          av,
          cv,
          uc,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
        );
        const auto p1 = al_cons(xa_air_mk_inst(
          nullptr,
          "call.rt",
          al_list(al_list(al_sym("imm-sym"), rnm), al_list(al_sym("var"), v)),
          nullptr,
          tsrc,
          nullptr
        ), p0);
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt,
          nid,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p1)),
            xa_air_mk_term("jump", al_list(al_list(al_sym("blk-ref"), ok, nullptr)), tsrc, nullptr),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else if ((k == int64_t{5}) &&
        al_equal(ekind, "type") &&
        (xa_list_len(etrap) == int64_t{1}) &&
        (!(al_is_null(xa_be_wasm_gd_match_chk_sub(al_get(bmap, ok), v, err, uc))))) {
        const auto sm = xa_be_wasm_gd_match_chk_sub(al_get(bmap, ok), v, err, uc);
        const auto p0 = xa_be_wasm_gd_keep_tail(
          insts,
          ni,
          bv,
          av,
          cv,
          uc,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
        );
        const auto p1 = al_cons(xa_air_mk_inst(
          nullptr,
          "call.rt",
          al_list(
            al_list(al_sym("imm-sym"), "rt_wasm_chk_sub"),
            al_list(al_sym("var"), v),
            al_list(al_sym("imm-i"), al_head(sm))
          ),
          nullptr,
          tsrc,
          nullptr
        ), p0);
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt,
          nid,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p1)),
            xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), al_tail(sm), nullptr)),
              tsrc,
              nullptr
            ),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else if ((!al_is_null(estr)) && (!(k == int64_t{5}))) {
        const auto fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid);
        const auto mvar = al_head(fr);
        const auto p0 = xa_be_wasm_gd_keep_tail(
          insts,
          ni,
          bv,
          av,
          cv,
          uc,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
        );
        const auto p1 = al_cons(xa_air_mk_inst(
          nullptr,
          "call.rt",
          al_list(
            al_list(al_sym("imm-sym"), "rt_wasm_chk_tag_msg"),
            al_list(al_sym("var"), v),
            al_list(al_sym("imm-i"), k),
            al_list(al_sym("var"), mvar)
          ),
          nullptr,
          tsrc,
          nullptr
        ), al_cons(xa_air_mk_inst(
          al_list(al_list(mvar, "val")),
          "h.const",
          al_list(al_list(al_sym("imm-data"), estr)),
          nullptr,
          tsrc,
          nullptr
        ), p0));
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          al_put(vt, mvar, al_list(mvar, "val", nullptr)),
          al_tail(fr),
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p1)),
            xa_air_mk_term("jump", al_list(al_list(al_sym("blk-ref"), ok, nullptr)), tsrc, nullptr),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else {
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt,
          nid,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            insts,
            tm,
            xa_air_blk_attrs(b)
          ), acc)
        );
      }
    } else {
      const auto mg = xa_be_wasm_gd_match_map_raw(insts, ni, tm, bmap, uc, blks, nb);
      if (!al_is_null(mg)) {
        const auto p0 = xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr);
        const auto p1 = al_cons(al_nth(int64_t{0}, mg), p0);
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt,
          nid,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            xa_air_list_to_vec(al_reverse(p1)),
            xa_air_mk_term(
              "jump",
              al_list(
                al_list(
                  al_sym("blk-ref"),
                  al_nth(int64_t{1}, mg),
                  al_list(al_list(al_sym("var"), al_nth(int64_t{2}, mg)))
                )
              ),
              tsrc,
              nullptr
            ),
            xa_air_blk_attrs(b)
          ), acc)
        );
      } else {
        return xa_be_wasm_gd_outline_blks(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          bmap,
          uc,
          dm,
          vt,
          nid,
          al_cons(xa_air_mk_blk(
            xa_air_blk_id(b),
            bn,
            xa_air_blk_params(b),
            insts,
            tm,
            xa_air_blk_attrs(b)
          ), acc)
        );
      }
    }
  }
}

/// Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_chk_sub(auto b_sub, auto v, auto err, auto uc) {
  const auto ni = [&]() -> AlVal {
    if (al_is_null(b_sub) ||
      al_is_pair(xa_air_blk_params(b_sub)) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler"))) {
      return int64_t{-1};
    } else {
      return xa_air_v_ninsts(xa_air_blk_insts(b_sub));
    }
  }();
  if ((!(ni == int64_t{3})) && (!(ni == int64_t{4}))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b_sub);
    const auto tm = xa_air_blk_term(b_sub);
    const auto o = al_fx_sub(ni, int64_t{3});
    const auto rf = al_if((ni == int64_t{4}), [&]() { return xa_air_v_inst_at(is, int64_t{0}); }, [&]() { return nullptr; });
    const auto rfd = al_if(al_is_null(rf), [&]() { return v; }, [&]() { return xa_be_wasm_gd_dst(rf); });
    const auto rf_ok = al_or(
      al_is_null(rf),
      [&]() -> AlVal {
        return al_and(
          rfd,
          [&]() -> AlVal {
            return (al_equal(al_get(uc, rfd), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(rf)), "h.refine") &&
              al_is_pair(xa_air_inst_args(rf)) &&
              al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(rf))), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(rf))), v));
          }
        );
      }
    );
    const auto i0 = xa_air_v_inst_at(is, o);
    const auto i1 = xa_air_v_inst_at(is, al_fx_add(o, int64_t{1}));
    const auto i2 = xa_air_v_inst_at(is, al_fx_add(o, int64_t{2}));
    const auto hv = xa_be_wasm_gd_dst(i0);
    const auto sv = xa_be_wasm_gd_dst(i1);
    const auto c1 = xa_be_wasm_gd_dst(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    if (al_truthy(rf_ok) &&
      al_truthy(hv) &&
      al_truthy(sv) &&
      al_truthy(c1) &&
      al_equal(al_get(uc, hv), int64_t{1}) &&
      al_equal(al_get(uc, sv), int64_t{1}) &&
      al_equal(al_get(uc, c1), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
      (xa_list_len(a0) == int64_t{3}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), rfd) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{-5}) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), hv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{248}) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), sv) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c1) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), err) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), al_nth(int64_t{1}, al_nth(int64_t{1}, ta)));
    } else {
      return nullptr;
    }
  }
}

/// Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_lp_field(auto tag, auto payload) {
  const auto s = al_str(payload);
  return al_cat(tag, al_cat(":", al_cat(al_str(al_len(s)), al_cat(":", al_cat(s, ";")))));
}

/// Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_const_op_key(auto op) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    return xa_be_wasm_gd_lp_field("i", xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-data"))) {
    return xa_be_wasm_gd_lp_field("d", xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-sym"))) {
    return xa_be_wasm_gd_lp_field("s", xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-nil"))) {
    return "nil:0:;";
  } else if (al_eq(tg, al_sym("imm-t"))) {
    return "t:0:;";
  } else {
    return nullptr;
  }
}

/// Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_collect_hconsts(auto insts, auto i, auto end, auto cm) {
  if (i >= end) {
    return cm;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto dn = xa_be_wasm_gd_dst(ins);
    const auto a = xa_air_inst_args(ins);
    const auto k = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
        (xa_list_len(a) == int64_t{1})) {
        return xa_be_wasm_gd_const_op_key(al_head(a));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(k)) {
      return nullptr;
    } else {
      return xa_be_wasm_gd_collect_hconsts(insts, al_fx_add(i, int64_t{1}), end, al_put(cm, dn, k));
    }
  }
}

/// Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_join_const_args(auto ops, auto cm, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto k = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return al_get(cm, xa_air_v_op_arg1(op)); }, [&]() { return nullptr; });
    if (al_is_null(k)) {
      return nullptr;
    } else {
      return xa_be_wasm_gd_join_const_args(al_tail(ops), cm, al_cat(acc, k));
    }
  }
}

/// Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_const_ret_key(auto b) {
  const auto tm = xa_air_blk_term(b);
  const auto is = xa_air_blk_insts(b);
  const auto ni = xa_air_v_ninsts(is);
  const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "ret")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
  const auto rv = al_if(((xa_list_len(ta) == int64_t{1}) && al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var"))), [&]() { return xa_air_v_op_arg1(al_head(ta)); }, [&]() { return nullptr; });
  if (al_is_null(rv) || (ni <= int64_t{0}) || (ni > int64_t{9})) {
    return nullptr;
  } else if (ni == int64_t{1}) {
    const auto cm = xa_be_wasm_gd_collect_hconsts(is, int64_t{0}, int64_t{1}, AlMap{});
    if ((!al_is_null(cm)) && (!(al_is_null(al_get(cm, rv))))) {
      return al_cat("cret:", al_get(cm, rv));
    } else {
      return nullptr;
    }
  } else {
    const auto cm = xa_be_wasm_gd_collect_hconsts(is, int64_t{0}, al_fx_sub(ni, int64_t{1}), AlMap{});
    const auto last = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return xa_air_v_inst_at(is, al_fx_sub(ni, int64_t{1})); });
    const auto la = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(last); });
    const auto rnm = [&]() -> AlVal {
      if ((!al_is_null(last)) &&
        al_equal(xa_be_wasm_gd_dst(last), rv) &&
        al_equal(al_str(xa_air_inst_op(last)), "call.rt") &&
        al_is_pair(la) &&
        al_eq(xa_air_v_op_tag(al_head(la)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(la)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rnm) ||
      ((!(al_equal(rnm, "rt_b_cons"))) && (!(al_string_eq_at(rnm, int64_t{0}, "rt_alloc_vec"))))) {
      return nullptr;
    } else {
      const auto ak = xa_be_wasm_gd_join_const_args(al_tail(la), cm, "");
      if (al_is_null(ak)) {
        return nullptr;
      } else {
        return al_cat(xa_be_wasm_gd_lp_field("calret", rnm), ak);
      }
    }
  }
}

/// Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
/// Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_trap_key(auto b, auto dbg_p) {
  if (al_is_pair(xa_air_blk_params(b)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler"))) {
    return nullptr;
  } else {
    const auto es = xa_be_wasm_gd_err_str(b);
    if (!al_is_null(es)) {
      return xa_be_wasm_gd_lp_field("ustr", es);
    } else {
      const auto tm = xa_air_blk_term(b);
      if ((xa_air_v_ninsts(xa_air_blk_insts(b)) == int64_t{0}) &&
        (!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "trap") &&
        (xa_list_len(xa_air_term_args(tm)) == int64_t{1})) {
        return xa_be_wasm_gd_lp_field("trap", xa_air_v_op_arg1(al_head(xa_air_term_args(tm))));
      } else if (al_truthy(dbg_p)) {
        return nullptr;
      } else {
        return xa_be_wasm_gd_const_ret_key(b);
      }
    }
  }
}

/// Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_trap_redir(auto blks, auto bi, auto entry, auto dbg_p, auto seen, auto redir) {
  if (bi < int64_t{0}) {
    return redir;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto k = al_if(al_equal(bn, entry), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_trap_key(b, dbg_p); });
    if (al_is_null(k)) {
      return xa_be_wasm_gd_trap_redir(blks, al_fx_sub(bi, int64_t{1}), entry, dbg_p, seen, redir);
    } else {
      const auto c = al_get(seen, k);
      if (al_is_null(c)) {
        return xa_be_wasm_gd_trap_redir(
          blks,
          al_fx_sub(bi, int64_t{1}),
          entry,
          dbg_p,
          al_put(seen, k, bn),
          redir
        );
      } else {
        return xa_be_wasm_gd_trap_redir(
          blks,
          al_fx_sub(bi, int64_t{1}),
          entry,
          dbg_p,
          seen,
          al_put(redir, bn, c)
        );
      }
    }
  }
}

/// Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_rew_ops(auto ops, auto redir, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(ops);
    return xa_be_wasm_gd_rew_ops(
      al_tail(ops),
      redir,
      al_cons([&]() -> AlVal {
        if (al_is_pair(x) && al_eq(al_head(x), al_sym("blk-ref"))) {
          const auto r = al_get(redir, al_nth(int64_t{1}, x));
          if (al_is_null(r)) {
            return x;
          } else {
            return al_list(al_sym("blk-ref"), r, al_nth(int64_t{2}, x));
          }
        } else {
          return x;
        }
      }(), acc)
    );
  }
}

/// Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_apply_redir(auto blks, auto bi, auto nb, auto redir, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    return xa_be_wasm_gd_apply_redir(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      redir,
      al_cons([&]() -> AlVal {
        if (al_is_null(tm)) {
          return b;
        } else {
          return xa_air_mk_blk(
            xa_air_blk_id(b),
            xa_air_blk_name(b),
            xa_air_blk_params(b),
            xa_air_blk_insts(b),
            xa_air_mk_term(
              xa_air_term_op(tm),
              xa_be_wasm_gd_rew_ops(xa_air_term_args(tm), redir, nullptr),
              xa_air_term_src(tm),
              xa_air_term_attrs(tm)
            ),
            xa_air_blk_attrs(b)
          );
        }
      }(), acc)
    );
  }
}

/// Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_pred_of_ops(auto args, auto tgt, int64_t c) {
  if ((!al_is_pair(args)) || (c >= int64_t{2})) {
    return c;
  } else if (al_is_pair(al_head(args)) &&
    al_eq(al_head(al_head(args)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(args)), tgt)) {
    return xa_be_wasm_gd_pred_of_ops(al_tail(args), tgt, al_fx_add(c, int64_t{1}));
  } else if (al_is_pair(al_head(args)) &&
    al_eq(al_head(al_head(args)), al_sym("sw-arm")) &&
    al_is_pair(al_nth(int64_t{2}, al_head(args))) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, al_head(args))), tgt)) {
    return xa_be_wasm_gd_pred_of_ops(al_tail(args), tgt, al_fx_add(c, int64_t{1}));
  } else {
    return xa_be_wasm_gd_pred_of_ops(al_tail(args), tgt, c);
  }
}

/// Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_pred_of(auto blks, int64_t i, int64_t nb, auto tgt, int64_t c) {
  if ((i >= nb) || (c >= int64_t{2})) {
    return c;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto c1 = al_if(al_is_null(tm), [&]() { return c; }, [&]() { return xa_be_wasm_gd_pred_of_ops(xa_air_term_args(tm), tgt, c); });
    return xa_be_wasm_gd_pred_of(blks, al_fx_add(i, int64_t{1}), nb, tgt, c1);
  }
}

/// Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
/// strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
/// Returns `(list call-inst join-blk res-var)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match_map_raw(auto insts, auto ni, auto tm, auto bmap, auto uc, auto blks, auto nb) {
  if ((ni < int64_t{3}) || al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto ta = xa_air_term_args(tm);
    const auto i0 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{3}));
    const auto i1 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
    const auto i2 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
    const auto r0 = xa_be_wasm_gd_dst(i0);
    const auto r1 = xa_be_wasm_gd_dst(i1);
    const auto r2 = xa_be_wasm_gd_dst(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    if (al_truthy(r0) &&
      al_truthy(r1) &&
      al_truthy(r2) &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), r2) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))) &&
      al_equal(al_get(uc, r0), int64_t{1}) &&
      al_equal(al_get(uc, r1), int64_t{1}) &&
      al_equal(al_get(uc, r2), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
      (xa_list_len(a0) == int64_t{3}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "val") &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{11}) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.val.bits") &&
      (xa_list_len(a1) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), r0) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), r1) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{7})) {
      const auto eb_nm = al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
      const auto sb_nm = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
      const auto eb = al_get(bmap, eb_nm);
      const auto sb = al_get(bmap, sb_nm);
      if ((!al_is_null(eb)) &&
        (!al_is_null(sb)) &&
        (!(al_equal(eb_nm, sb_nm))) &&
        (xa_be_wasm_gd_pred_of(blks, int64_t{0}, al_narrow<int64_t>(nb), eb_nm, int64_t{0}) == int64_t{1}) &&
        (xa_be_wasm_gd_pred_of(blks, int64_t{0}, al_narrow<int64_t>(nb), sb_nm, int64_t{0}) == int64_t{1}) &&
        al_is_null(xa_air_blk_params(eb)) &&
        al_is_null(xa_air_blk_params(sb)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(sb), "handler")))) &&
        (xa_air_v_ninsts(xa_air_blk_insts(sb)) == int64_t{1}) &&
        (!al_is_null(xa_air_blk_term(eb))) &&
        al_equal(al_str(xa_air_term_op(xa_air_blk_term(eb))), "jump") &&
        (!al_is_null(xa_air_blk_term(sb))) &&
        al_equal(al_str(xa_air_term_op(xa_air_blk_term(sb))), "jump")) {
        const auto ea = xa_air_term_args(xa_air_blk_term(eb));
        const auto sa = xa_air_term_args(xa_air_blk_term(sb));
        const auto ej = al_nth(int64_t{1}, al_head(ea));
        const auto sj = al_nth(int64_t{1}, al_head(sa));
        const auto eops = al_nth(int64_t{2}, al_head(ea));
        const auto sops = al_nth(int64_t{2}, al_head(sa));
        const auto sc = xa_air_v_inst_at(xa_air_blk_insts(sb), int64_t{0});
        const auto scn = al_if(al_equal(al_str(xa_air_inst_op(sc)), "call.rt"), [&]() { return xa_air_v_callee_name(xa_air_inst_args(sc)); }, [&]() { return nullptr; });
        const auto sdst = xa_be_wasm_gd_dst(sc);
        const auto eni = xa_air_v_ninsts(xa_air_blk_insts(eb));
        const auto e_nil_p = [&]() -> AlVal {
          if ((eni == int64_t{0}) &&
            (xa_list_len(eops) == int64_t{1}) &&
            al_eq(xa_air_v_op_tag(al_head(eops)), al_sym("imm-nil"))) {
            return true;
          } else if ((eni == int64_t{1}) &&
            (xa_list_len(eops) == int64_t{1}) &&
            al_eq(xa_air_v_op_tag(al_head(eops)), al_sym("var"))) {
            const auto ei0 = xa_air_v_inst_at(xa_air_blk_insts(eb), int64_t{0});
            return (al_equal(al_str(xa_air_inst_op(ei0)), "h.const") &&
              al_equal(xa_be_wasm_gd_dst(ei0), xa_air_v_op_arg1(al_head(eops))) &&
              al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ei0))), al_sym("imm-nil")));
          } else {
            return nullptr;
          }
        }();
        if (al_truthy(e_nil_p) &&
          al_equal(ej, sj) &&
          al_truthy(sdst) &&
          (al_equal(scn, "rt_b_map_get_raw") || al_equal(scn, "rt_b_map_has_raw")) &&
          (xa_list_len(xa_air_inst_args(sc)) == int64_t{3}) &&
          al_equal(al_nth(int64_t{1}, xa_air_inst_args(sc)), al_nth(int64_t{1}, a0)) &&
          (xa_list_len(sops) == int64_t{1}) &&
          al_eq(xa_air_v_op_tag(al_head(sops)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(sops)), sdst)) {
          return al_list(sc, sj, sdst);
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
}

/// Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
/// `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_sget_blks(auto fn, auto blks) {
  if ((!(xa_air_v_nblks(blks) == int64_t{1})) ||
    (!(xa_list_len(xa_air_fn_params(fn)) == int64_t{1})) ||
    (!(xa_list_len(xa_air_fn_rets(fn)) == int64_t{1})) ||
    (!(al_equal(al_head(xa_air_fn_rets(fn)), "val")))) {
    return blks;
  } else {
    const auto b = xa_air_v_blk_at(blks, int64_t{0});
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto tm = xa_air_blk_term(b);
    if (((!(ni == int64_t{3})) && (!(ni == int64_t{4}))) ||
      al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "ret"))) ||
      (!(xa_list_len(xa_air_term_args(tm)) == int64_t{1})) ||
      (!(al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("var"))))) {
      return blks;
    } else {
      const auto p0 = xa_air_v_param_name(al_head(xa_air_fn_params(fn)));
      const auto rv = xa_air_v_op_arg1(al_head(xa_air_term_args(tm)));
      const auto i0 = xa_air_v_inst_at(insts, int64_t{0});
      const auto i1 = xa_air_v_inst_at(insts, int64_t{1});
      const auto i2 = xa_air_v_inst_at(insts, int64_t{2});
      const auto svar = xa_be_wasm_gd_dst(i0);
      const auto a1 = xa_air_inst_args(i1);
      const auto a2 = xa_air_inst_args(i2);
      const auto fv = xa_be_wasm_gd_dst(i2);
      const auto ok0 = al_and(
        svar,
        [&]() -> AlVal {
          return al_and(
            fv,
            [&]() -> AlVal {
              return (al_equal(fv, rv) &&
                al_equal(al_str(xa_air_inst_op(i0)), "h.const") &&
                al_equal(al_str(xa_air_inst_op(i1)), "call.rt") &&
                al_equal(xa_air_v_callee_name(a1), "rt_wasm_chk_struct") &&
                (xa_list_len(a1) == int64_t{4}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), p0) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a1)), al_sym("imm-i")) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, a1)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, a1)), svar) &&
                al_equal(al_str(xa_air_inst_op(i2)), "l.load") &&
                (xa_list_len(a2) == int64_t{3}) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), "val") &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), p0) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a2)), al_sym("imm-i")));
            }
          );
        }
      );
      if (!al_truthy(ok0)) {
        return blks;
      } else {
        const auto base_args = al_list(
          al_list(al_sym("var"), p0),
          al_nth(int64_t{2}, a1),
          al_list(al_sym("var"), svar),
          al_nth(int64_t{2}, a2)
        );
        const auto tcall = [&]() -> AlVal {
          if (ni == int64_t{3}) {
            return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_any"), base_args);
          } else {
            const auto i3 = xa_air_v_inst_at(insts, int64_t{3});
            const auto a3 = xa_air_inst_args(i3);
            const auto c3 = al_if(al_equal(al_str(xa_air_inst_op(i3)), "call.rt"), [&]() { return xa_air_v_callee_name(a3); }, [&]() { return nullptr; });
            if (al_equal(c3, "rt_wasm_chk_i64") &&
              (xa_list_len(a3) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), fv)) {
              return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_i64"), base_args);
            } else if (al_equal(c3, "rt_wasm_chk_int") &&
              (xa_list_len(a3) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), fv)) {
              return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_int"), base_args);
            } else if (al_equal(c3, "rt_wasm_chk_tag2") &&
              (xa_list_len(a3) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), fv)) {
              return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_tag2"), base_args);
            } else if (al_equal(c3, "rt_wasm_chk_pair") &&
              (xa_list_len(a3) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), fv)) {
              return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_pair"), base_args);
            } else if (al_equal(c3, "rt_wasm_chk_sub") &&
              (xa_list_len(a3) == int64_t{3}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), fv) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a3)), al_sym("imm-i"))) {
              return al_cons(al_list(al_sym("imm-sym"), "rt_wasm_sget_sub"), xa_append_fast(base_args, al_list(al_nth(int64_t{2}, a3))));
            } else {
              return nullptr;
            }
          }
        }();
        if (al_is_null(tcall)) {
          return blks;
        } else {
          return xa_air_list_to_vec(
            al_list(
              xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_list_to_vec(al_list(i0)),
                xa_air_mk_term("tailcall.rt", tcall, xa_air_term_src(tm), nullptr),
                xa_air_blk_attrs(b)
              )
            )
          );
        }
      }
    }
  }
}

/// Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_guards_fn(auto fn, auto dm, auto dbg_p) {
  const auto blks0 = xa_air_fn_blocks(fn);
  const auto nb0 = xa_air_v_nblks(blks0);
  if (nb0 <= int64_t{0}) {
    return fn;
  } else {
    const auto sc = xa_be_wasm_gd_scan_blks(blks0, int64_t{0}, nb0, AlMap{}, AlMap{});
    const auto vt0 = [&]() -> AlVal {
      const auto v = xa_air_fn_valtbl(fn);
      if (al_is_null(v)) {
        return AlMap{};
      } else {
        return v;
      }
    }();
    const auto ol = xa_be_wasm_gd_outline_blks(
      blks0,
      int64_t{0},
      nb0,
      al_head(sc),
      al_tail(sc),
      dm,
      vt0,
      int64_t{0},
      nullptr
    );
    const auto blks1 = al_nth(int64_t{0}, ol);
    const auto vt1 = al_nth(int64_t{1}, ol);
    const auto entry = xa_air_blk_name(xa_air_v_blk_at(blks1, int64_t{0}));
    const auto redir = xa_be_wasm_gd_trap_redir(
      blks1,
      al_fx_sub(nb0, int64_t{1}),
      entry,
      dbg_p,
      AlMap{},
      AlMap{}
    );
    const auto blks2 = al_if((al_len(redir) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_be_wasm_gd_apply_redir(blks1, int64_t{0}, nb0, redir, nullptr); });
    const auto st = xa_be_wasm_sf_blks(blks2, int64_t{0}, nb0, nullptr, AlMap{}, AlMap{}, AlMap{}, AlMap{});
    const auto reach = xa_be_wasm_cfg_reach(al_list(entry), AlMap{}, al_nth(int64_t{3}, st));
    const auto rcfg = xa_be_wasm_build_reach_cfg(
      blks2,
      int64_t{0},
      nb0,
      reach,
      al_nth(int64_t{3}, st),
      AlMap{},
      AlMap{},
      AlMap{}
    );
    const auto blks3 = xa_be_wasm_gd_prune_merge(
      blks2,
      int64_t{0},
      nb0,
      entry,
      reach,
      al_nth(int64_t{2}, st),
      al_nth(int64_t{0}, rcfg),
      AlMap{},
      AlMap{},
      nullptr
    );
    const auto nb3 = xa_air_v_nblks(blks3);
    const auto sc3 = xa_be_wasm_gd_scan_blks(blks3, int64_t{0}, nb3, AlMap{}, AlMap{});
    const auto in3 = xa_be_wasm_gd_pred_counts(blks3, int64_t{0}, nb3, AlMap{});
    const auto m2r = xa_be_wasm_gd_match2_blks(
      blks3,
      int64_t{0},
      nb3,
      entry,
      al_head(sc3),
      al_tail(sc3),
      in3,
      vt1,
      int64_t{0},
      nullptr
    );
    const auto blks4 = al_nth(int64_t{0}, m2r);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      if (al_nth(int64_t{2}, m2r) == int64_t{0}) {
        return blks4;
      } else {
        const auto st4 = xa_be_wasm_sf_blks(blks4, int64_t{0}, nb3, nullptr, AlMap{}, AlMap{}, AlMap{}, AlMap{});
        const auto r4 = xa_be_wasm_cfg_reach(al_list(entry), AlMap{}, al_nth(int64_t{3}, st4));
        const auto rc4 = xa_be_wasm_build_reach_cfg(
          blks4,
          int64_t{0},
          nb3,
          r4,
          al_nth(int64_t{3}, st4),
          AlMap{},
          AlMap{},
          AlMap{}
        );
        return xa_be_wasm_gd_prune_merge(
          blks4,
          int64_t{0},
          nb3,
          entry,
          r4,
          al_nth(int64_t{2}, st4),
          al_nth(int64_t{0}, rc4),
          AlMap{},
          AlMap{},
          nullptr
        );
      }
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_gd_sget_blks(fn, _x_th_1);
    return xa_air_opt_rebuild_fn(fn, _x_th_2);
  }
}

/// Map `xa-be-wasm-diet-guards-fn` over function list `fns`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_guards_fns(auto fns, auto dm, auto dbg_p, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_diet_guards_fns(
      al_tail(fns),
      dm,
      dbg_p,
      al_cons(xa_be_wasm_diet_guards_fn(al_head(fns), dm, dbg_p), acc)
    );
  }
}

/// Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting.
[[nodiscard]] AlVal xa_be_wasm_diet_guards_mod(auto lmod, auto dm, auto dbg_p) {
  const auto fns1 = xa_be_wasm_diet_guards_fns(xa_air_mod_funcs(lmod), dm, dbg_p, nullptr);
  const auto eng = AlMap{};
  const auto if1 = xa_be_wasm_imm_ret_round(fns1, AlMap{}, AlMap{}, eng);
  const auto if2 = xa_be_wasm_imm_ret_round(fns1, if1, if1, eng);
  const auto fns2 = xa_be_wasm_stamp_imm_fns(fns1, if2, eng, nullptr);
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    fns2,
    xa_air_mod_attrs(lmod)
  );
}

/// Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown).
// local
[[nodiscard]] AlVal xa_be_wasm_v_sec_rank(auto id) {
  if (id == int64_t{0}) {
    return int64_t{0};
  } else if ((id >= int64_t{1}) && (id <= int64_t{5})) {
    return id;
  } else if (id == int64_t{13}) {
    return int64_t{6};
  } else if ((id >= int64_t{6}) && (id <= int64_t{9})) {
    return al_fx_add(id, int64_t{1});
  } else if (id == int64_t{12}) {
    return int64_t{11};
  } else if (id == int64_t{10}) {
    return int64_t{12};
  } else if (id == int64_t{11}) {
    return int64_t{13};
  } else {
    return int64_t{-1};
  }
}

/// Read integer counter `k` from binary-verifier state map `st` (defaulting to 0).
// local
[[nodiscard]] AlVal xa_be_wasm_v_sget(auto st, auto k) {
  const auto v = al_get(st, k);
  if (al_is_null(v)) {
    return int64_t{0};
  } else {
    return v;
  }
}

/// True when Wasm options map `wo` enables flag `k`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_wo(auto wo, auto k) {
  return ((!al_is_null(wo)) && (!(al_is_null(al_get(wo, k)))));
}

/// Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_uleb(auto bv, auto pos, auto end, auto sh, auto acc) {
  if (pos >= end) {
    return "truncated ULEB128";
  } else if (sh > int64_t{28}) {
    return "overlong ULEB128 (>5 bytes)";
  } else {
    const auto b = al_vec_ref(bv, pos);
    const auto lo = (b & int64_t{127});
    const auto v = (acc | al_shl(lo, sh));
    if ((sh == int64_t{28}) && (lo >= int64_t{16})) {
      return "ULEB128 exceeds u32";
    } else if ((b & int64_t{128}) == int64_t{0}) {
      return al_cons(v, al_fx_add(pos, int64_t{1}));
    } else {
      return xa_be_wasm_v_uleb(bv, al_fx_add(pos, int64_t{1}), end, al_fx_add(sh, int64_t{7}), v);
    }
  }
}

/// Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_sleb32(auto bv, auto pos, auto end, auto sh, auto acc) {
  if (pos >= end) {
    return "truncated SLEB128";
  } else if (sh > int64_t{28}) {
    return "overlong SLEB128 (>5 bytes)";
  } else {
    const auto b = al_vec_ref(bv, pos);
    const auto lo = (b & int64_t{127});
    const auto v = (acc | al_shl(lo, sh));
    if ((sh == int64_t{28}) && (!((b & int64_t{128}) == int64_t{0}))) {
      return "overlong SLEB128 (>5 bytes)";
    } else if ((sh == int64_t{28}) &&
      (!(((b & int64_t{120}) == int64_t{0}) || ((b & int64_t{120}) == int64_t{120})))) {
      return "SLEB128 5th byte has invalid sign extension bits";
    } else if ((b & int64_t{128}) == int64_t{0}) {
      const auto ns = al_fx_add(sh, int64_t{7});
      const auto sv = [&]() -> AlVal {
        if (sh == int64_t{28}) {
          const auto u32 = (v & int64_t{4294967295LL});
          if (!((b & int64_t{8}) == int64_t{0})) {
            return (u32 - int64_t{4294967296LL});
          } else {
            return u32;
          }
        } else if ((ns < int64_t{32}) && (!((b & int64_t{64}) == int64_t{0}))) {
          return al_fx_sub(v, al_shl(int64_t{1}, ns));
        } else {
          return v;
        }
      }();
      return al_cons(sv, al_fx_add(pos, int64_t{1}));
    } else {
      return xa_be_wasm_v_sleb32(bv, al_fx_add(pos, int64_t{1}), end, al_fx_add(sh, int64_t{7}), v);
    }
  }
}

/// Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_skip_sleb64(auto bv, auto pos, auto end, auto k) {
  if (pos >= end) {
    return "truncated SLEB64";
  } else if (k >= int64_t{10}) {
    return "overlong SLEB64 (>10 bytes)";
  } else {
    const auto b = al_vec_ref(bv, pos);
    if ((k == int64_t{9}) && (!((b & int64_t{128}) == int64_t{0}))) {
      return "overlong SLEB64 (>10 bytes)";
    } else if ((k == int64_t{9}) && (!((b == int64_t{0}) || (b == int64_t{127})))) {
      return "SLEB64 10th byte has invalid sign extension bits";
    } else if ((b & int64_t{128}) == int64_t{0}) {
      return al_fx_add(pos, int64_t{1});
    } else {
      return xa_be_wasm_v_skip_sleb64(bv, al_fx_add(pos, int64_t{1}), end, al_fx_add(k, int64_t{1}));
    }
  }
}

/// True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref).
// local
[[nodiscard]] AlVal xa_be_wasm_v_valtype_p(auto vt) {
  return ((vt == int64_t{127}) ||
    (vt == int64_t{126}) ||
    (vt == int64_t{125}) ||
    (vt == int64_t{124}) ||
    (vt == int64_t{123}) ||
    (vt == int64_t{112}) ||
    (vt == int64_t{111}));
}

/// True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`).
// local
[[nodiscard]] AlVal xa_be_wasm_v_valtype_ok_p(auto vt, auto wo) {
  return al_and(
    xa_be_wasm_v_valtype_p(vt),
    [&]() -> AlVal {
      return ((!(vt == int64_t{123})) || (!(al_truthy(xa_be_wasm_v_wo(wo, "no-simd")))));
    }
  );
}

/// True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F).
// local
[[nodiscard]] AlVal xa_be_wasm_v_reftype_p(auto rt) {
  return ((rt == int64_t{112}) || (rt == int64_t{111}));
}

/// Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_valtypes(auto bv, auto pos, auto end, auto rem, auto wo) {
  if (rem <= int64_t{0}) {
    return pos;
  } else if (pos >= end) {
    return "truncated valtype vector";
  } else if (!(al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo)))) {
    return al_cat("invalid or forbidden valtype byte ", al_str(al_vec_ref(bv, pos)));
  } else {
    return xa_be_wasm_v_valtypes(
      bv,
      al_fx_add(pos, int64_t{1}),
      end,
      al_fx_sub(rem, int64_t{1}),
      wo
    );
  }
}

/// Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_types(auto bv, auto pos, auto end, auto rem, auto wo) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Type section";
    }
  } else if (pos >= end) {
    return "truncated Type section entry";
  } else if (!(al_vec_ref(bv, pos) == int64_t{96})) {
    return al_cat("invalid Type section form byte ", al_str(al_vec_ref(bv, pos)));
  } else {
    const auto pr = xa_be_wasm_v_uleb(bv, al_fx_add(pos, int64_t{1}), end, int64_t{0}, int64_t{0});
    if (al_is_str(pr)) {
      return al_cat("Type params: ", pr);
    } else {
      const auto p1 = xa_be_wasm_v_valtypes(bv, al_tail(pr), end, al_head(pr), wo);
      if (al_is_str(p1)) {
        return al_cat("Type params: ", p1);
      } else {
        const auto rr = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
        if (al_is_str(rr)) {
          return al_cat("Type results: ", rr);
        } else {
          const auto p2 = xa_be_wasm_v_valtypes(bv, al_tail(rr), end, al_head(rr), wo);
          if (al_is_str(p2)) {
            return al_cat("Type results: ", p2);
          } else {
            return xa_be_wasm_v_types(bv, p2, end, al_fx_sub(rem, int64_t{1}), wo);
          }
        }
      }
    }
  }
}

/// Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap.
// local
[[nodiscard]] AlVal xa_be_wasm_v_skip_locals(auto bv, auto pos, auto end, auto rem, auto tot, auto wo) {
  if (rem <= int64_t{0}) {
    return pos;
  } else {
    const auto cr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(cr)) {
      return cr;
    } else {
      const auto p1 = al_tail(cr);
      const auto ntot = (tot + al_head(cr));
      if (ntot > int64_t{4294967295LL}) {
        return "local count sum exceeds u32 in Code body";
      } else if (p1 >= end) {
        return "truncated local valtype in Code body";
      } else if (!(al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p1), wo)))) {
        return al_cat("invalid or forbidden local valtype byte ", al_str(al_vec_ref(bv, p1)));
      } else {
        return xa_be_wasm_v_skip_locals(
          bv,
          al_fx_add(p1, int64_t{1}),
          end,
          al_fx_sub(rem, int64_t{1}),
          ntot,
          wo
        );
      }
    }
  }
}

/// Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary.
// local
[[nodiscard]] AlVal xa_be_wasm_v_func_sec(auto bv, auto pos, auto end, auto rem, auto ntypes) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Function section";
    }
  } else {
    const auto tr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(tr)) {
      return al_cat("Function section type index: ", tr);
    } else if (al_head(tr) >= ntypes) {
      return al_cat("Function section type index ", al_cat(al_str(al_head(tr)), al_cat(" out of bounds (ntypes=", al_cat(al_str(ntypes), ")"))));
    } else {
      return xa_be_wasm_v_func_sec(bv, al_tail(tr), end, al_fx_sub(rem, int64_t{1}), ntypes);
    }
  }
}

/// Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_limits(auto bv, auto pos, auto end, auto allow_shared, auto max_lim) {
  if (pos >= end) {
    return "truncated limits flag";
  } else {
    const auto fl = al_vec_ref(bv, pos);
    const auto has_max = al_or(
      (fl == int64_t{1}),
      [&]() -> AlVal {
        return al_and(allow_shared, [&]() -> AlVal { return (fl == int64_t{3}); });
      }
    );
    const auto ok_fl = al_or(
      (fl == int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          (fl == int64_t{1}),
          [&]() -> AlVal {
            return al_and(allow_shared, [&]() -> AlVal { return (fl == int64_t{3}); });
          }
        );
      }
    );
    if (!al_truthy(ok_fl)) {
      return al_cat("invalid limits flag ", al_str(fl));
    } else {
      const auto rmin = xa_be_wasm_v_uleb(bv, al_fx_add(pos, int64_t{1}), end, int64_t{0}, int64_t{0});
      if (al_is_str(rmin)) {
        return al_cat("limits min: ", rmin);
      } else if (al_head(rmin) > max_lim) {
        return al_cat("limits min exceeds ", al_str(max_lim));
      } else if (!al_truthy(has_max)) {
        return al_cons(al_head(rmin), al_tail(rmin));
      } else {
        const auto rmax = xa_be_wasm_v_uleb(bv, al_tail(rmin), end, int64_t{0}, int64_t{0});
        if (al_is_str(rmax)) {
          return al_cat("limits max: ", rmax);
        } else if (al_head(rmax) > max_lim) {
          return al_cat("limits max exceeds ", al_str(max_lim));
        } else if (al_head(rmin) > al_head(rmax)) {
          return "limits min exceeds max";
        } else {
          return al_cons(al_head(rmin), al_tail(rmax));
        }
      }
    }
  }
}

/// Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_skip_name(auto bv, auto pos, auto end) {
  const auto lr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
  if (al_is_str(lr)) {
    return al_cat("name: ", lr);
  } else {
    const auto p1 = al_fx_add(al_tail(lr), al_head(lr));
    if (p1 > end) {
      return "name overruns section";
    } else {
      return p1;
    }
  }
}

/// Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication.
// local
[[nodiscard]] AlVal xa_be_wasm_v_slice_bs(auto bv, auto pos, auto end, auto acc) {
  if (pos >= end) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_v_slice_bs(
      bv,
      al_fx_add(pos, int64_t{1}),
      end,
      al_cons(al_vec_ref(bv, pos), acc)
    );
  }
}

/// Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission.
// local
[[nodiscard]] AlVal xa_be_wasm_v_custom(auto bv, auto p0, auto p1, auto wo) {
  const auto lr = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
  if (al_is_str(lr)) {
    return al_cat("Custom section name: ", lr);
  } else {
    const auto nlen = al_head(lr);
    const auto ns = al_tail(lr);
    const auto ne = al_fx_add(ns, nlen);
    if (ne > p1) {
      return "Custom section name overruns section";
    } else if (al_truthy(xa_be_wasm_v_wo(wo, "strip")) &&
      (nlen == int64_t{4}) &&
      (al_vec_ref(bv, ns) == int64_t{110}) &&
      (al_vec_ref(bv, al_fx_add(ns, int64_t{1})) == int64_t{97}) &&
      (al_vec_ref(bv, al_fx_add(ns, int64_t{2})) == int64_t{109}) &&
      (al_vec_ref(bv, al_fx_add(ns, int64_t{3})) == int64_t{101})) {
      return "Custom \"name\" section emitted under --wasm-strip";
    } else {
      return nullptr;
    }
  }
}

/// Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness.
// local
[[nodiscard]] AlVal xa_be_wasm_v_imports(auto bv, auto pos, auto end, auto rem, auto st, auto wo) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return st;
    } else {
      return "trailing bytes in Import section";
    }
  } else {
    const auto p1 = xa_be_wasm_v_skip_name(bv, pos, end);
    if (al_is_str(p1)) {
      return al_cat("import module ", p1);
    } else {
      const auto p2 = xa_be_wasm_v_skip_name(bv, p1, end);
      if (al_is_str(p2)) {
        return al_cat("import field ", p2);
      } else if (p2 >= end) {
        return "truncated import descriptor";
      } else {
        const auto kind = al_vec_ref(bv, p2);
        const auto p3 = al_fx_add(p2, int64_t{1});
        const auto ntypes = xa_be_wasm_v_sget(st, "ntypes");
        if (kind == int64_t{0}) {
          const auto tr = xa_be_wasm_v_uleb(bv, p3, end, int64_t{0}, int64_t{0});
          if (al_is_str(tr)) {
            return tr;
          } else if (al_head(tr) >= ntypes) {
            return "function import type index out of bounds";
          } else {
            return xa_be_wasm_v_imports(
              bv,
              al_tail(tr),
              end,
              al_fx_sub(rem, int64_t{1}),
              al_put(st, "nimp-fn", al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), int64_t{1})),
              wo
            );
          }
        } else if (kind == int64_t{1}) {
          if (p3 >= end) {
            return "truncated table import";
          } else if (!(al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p3))))) {
            return "invalid table import reftype";
          } else {
            const auto lr = xa_be_wasm_v_limits(bv, al_fx_add(p3, int64_t{1}), end, nullptr, int64_t{4294967295LL});
            if (al_is_str(lr)) {
              return lr;
            } else {
              return xa_be_wasm_v_imports(
                bv,
                al_tail(lr),
                end,
                al_fx_sub(rem, int64_t{1}),
                al_put(st, "nimp-tab", al_fx_add(xa_be_wasm_v_sget(st, "nimp-tab"), int64_t{1})),
                wo
              );
            }
          }
        } else if (kind == int64_t{2}) {
          if (xa_be_wasm_v_sget(st, "nmem") > int64_t{0}) {
            return "multiple linear memories declared/imported";
          } else {
            const auto lr = xa_be_wasm_v_limits(bv, p3, end, true, int64_t{65536});
            if (al_is_str(lr)) {
              return lr;
            } else {
              return xa_be_wasm_v_imports(
                bv,
                al_tail(lr),
                end,
                al_fx_sub(rem, int64_t{1}),
                al_put(al_put(st, "nmem", int64_t{1}), "min-pages", al_head(lr)),
                wo
              );
            }
          }
        } else if (kind == int64_t{3}) {
          if (al_fx_add(p3, int64_t{2}) > end) {
            return "truncated global import";
          } else if (!(al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p3), wo)))) {
            return "invalid or forbidden global import valtype";
          } else if ((!(al_vec_ref(bv, al_fx_add(p3, int64_t{1})) == int64_t{0})) &&
            (!(al_vec_ref(bv, al_fx_add(p3, int64_t{1})) == int64_t{1}))) {
            return "invalid global import mutability flag";
          } else {
            return xa_be_wasm_v_imports(
              bv,
              al_fx_add(p3, int64_t{2}),
              end,
              al_fx_sub(rem, int64_t{1}),
              al_put(st, "nimp-glob", al_fx_add(xa_be_wasm_v_sget(st, "nimp-glob"), int64_t{1})),
              wo
            );
          }
        } else if (kind == int64_t{4}) {
          if (al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
            return "tag import emitted under --wasm-no-eh";
          } else if (p3 >= end) {
            return "truncated tag import";
          } else if (!(al_vec_ref(bv, p3) == int64_t{0})) {
            return "invalid tag import attribute byte";
          } else {
            const auto tr = xa_be_wasm_v_uleb(bv, al_fx_add(p3, int64_t{1}), end, int64_t{0}, int64_t{0});
            if (al_is_str(tr)) {
              return tr;
            } else if (al_head(tr) >= ntypes) {
              return "tag import type index out of bounds";
            } else {
              return xa_be_wasm_v_imports(
                bv,
                al_tail(tr),
                end,
                al_fx_sub(rem, int64_t{1}),
                al_put(st, "ntag", al_fx_add(xa_be_wasm_v_sget(st, "ntag"), int64_t{1})),
                wo
              );
            }
          }
        } else {
          return al_cat("unknown import kind ", al_str(kind));
        }
      }
    }
  }
}

/// Verify `rem` Table section (`id == 4`) entries; returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_tables(auto bv, auto pos, auto end, auto rem) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Table section";
    }
  } else if (pos >= end) {
    return "truncated Table entry";
  } else if (!(al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, pos))))) {
    return "invalid Table reftype byte";
  } else {
    const auto lr = xa_be_wasm_v_limits(bv, al_fx_add(pos, int64_t{1}), end, nullptr, int64_t{4294967295LL});
    if (al_is_str(lr)) {
      return al_cat("Table limits: ", lr);
    } else {
      return xa_be_wasm_v_tables(bv, al_tail(lr), end, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_tags(auto bv, auto pos, auto end, auto rem, auto ntypes, auto wo) {
  if (al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
    return "Tag section emitted under --wasm-no-eh";
  } else if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Tag section";
    }
  } else if (pos >= end) {
    return "truncated Tag entry";
  } else if (!(al_vec_ref(bv, pos) == int64_t{0})) {
    return "invalid Tag attribute byte";
  } else {
    const auto tr = xa_be_wasm_v_uleb(bv, al_fx_add(pos, int64_t{1}), end, int64_t{0}, int64_t{0});
    if (al_is_str(tr)) {
      return al_cat("Tag type index: ", tr);
    } else if (al_head(tr) >= ntypes) {
      return "Tag type index out of bounds";
    } else {
      return xa_be_wasm_v_tags(bv, al_tail(tr), end, al_fx_sub(rem, int64_t{1}), ntypes, wo);
    }
  }
}

/// Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_const_expr(auto bv, auto pos, auto end, auto st, auto wo) {
  if (pos >= end) {
    return "truncated constant expression";
  } else {
    const auto op = al_vec_ref(bv, pos);
    const auto p1 = al_fx_add(pos, int64_t{1});
    if (op == int64_t{11}) {
      return p1;
    } else if (op == int64_t{65}) {
      const auto r = xa_be_wasm_v_sleb32(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r)) {
        return r;
      } else {
        return xa_be_wasm_v_const_expr(bv, al_tail(r), end, st, wo);
      }
    } else if (op == int64_t{66}) {
      const auto p2 = xa_be_wasm_v_skip_sleb64(bv, p1, end, int64_t{0});
      if (al_is_str(p2)) {
        return p2;
      } else {
        return xa_be_wasm_v_const_expr(bv, p2, end, st, wo);
      }
    } else if (op == int64_t{67}) {
      if (al_fx_add(p1, int64_t{4}) > end) {
        return "truncated f32.const";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_fx_add(p1, int64_t{4}), end, st, wo);
      }
    } else if (op == int64_t{68}) {
      if (al_fx_add(p1, int64_t{8}) > end) {
        return "truncated f64.const";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_fx_add(p1, int64_t{8}), end, st, wo);
      }
    } else if (op == int64_t{35}) {
      const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r)) {
        return r;
      } else if (al_head(r) >= xa_be_wasm_v_sget(st, "nimp-glob")) {
        return "const expr global.get out of imported-global bounds";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_tail(r), end, st, wo);
      }
    } else if (op == int64_t{208}) {
      if ((p1 >= end) || (!(al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1)))))) {
        return "invalid ref.null reftype in const expr";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_fx_add(p1, int64_t{1}), end, st, wo);
      }
    } else if (op == int64_t{210}) {
      const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      const auto nf = al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), xa_be_wasm_v_sget(st, "nfunc"));
      if (al_is_str(r)) {
        return r;
      } else if (al_head(r) >= nf) {
        return "const expr ref.func index out of bounds";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_tail(r), end, st, wo);
      }
    } else if (op == int64_t{253}) {
      if (al_truthy(xa_be_wasm_v_wo(wo, "no-simd"))) {
        return "SIMD v128.const emitted under --wasm-no-simd";
      } else if ((p1 >= end) ||
        (!(al_vec_ref(bv, p1) == int64_t{12})) ||
        (al_fx_add(p1, int64_t{17}) > end)) {
        return "invalid or truncated SIMD const expr";
      } else {
        return xa_be_wasm_v_const_expr(bv, al_fx_add(p1, int64_t{17}), end, st, wo);
      }
    } else {
      return al_cat("invalid opcode ", al_cat(al_str(op), " in constant expression"));
    }
  }
}

/// Verify `rem` Global section (`id == 6`) entries; returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_globals(auto bv, auto pos, auto end, auto rem, auto st, auto wo) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Global section";
    }
  } else if (al_fx_add(pos, int64_t{2}) > end) {
    return "truncated Global entry";
  } else if (!(al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo)))) {
    return "invalid or forbidden Global valtype";
  } else if ((!(al_vec_ref(bv, al_fx_add(pos, int64_t{1})) == int64_t{0})) &&
    (!(al_vec_ref(bv, al_fx_add(pos, int64_t{1})) == int64_t{1}))) {
    return "invalid Global mutability flag";
  } else {
    const auto p2 = xa_be_wasm_v_const_expr(bv, al_fx_add(pos, int64_t{2}), end, st, wo);
    if (al_is_str(p2)) {
      return al_cat("Global init: ", p2);
    } else {
      return xa_be_wasm_v_globals(bv, p2, end, al_fx_sub(rem, int64_t{1}), st, wo);
    }
  }
}

/// Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index.
// local
[[nodiscard]] AlVal xa_be_wasm_v_exports(auto bv, auto pos, auto end, auto rem, auto st, auto seen) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Export section";
    }
  } else {
    const auto lr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(lr)) {
      return al_cat("Export name: ", lr);
    } else {
      const auto ns = al_tail(lr);
      const auto ne = al_fx_add(ns, al_head(lr));
      if (ne > end) {
        return "Export name overruns section";
      } else if (ne >= end) {
        return "truncated Export descriptor";
      } else {
        const auto nk = al_format_sexp(xa_be_wasm_v_slice_bs(bv, ns, ne, nullptr));
        const auto kind = al_vec_ref(bv, ne);
        const auto ir = xa_be_wasm_v_uleb(bv, al_fx_add(ne, int64_t{1}), end, int64_t{0}, int64_t{0});
        if (!(al_is_null(al_get(seen, nk)))) {
          return "duplicate Export name";
        } else if (al_is_str(ir)) {
          return al_cat("Export index: ", ir);
        } else {
          const auto idx = al_head(ir);
          const auto lim = [&]() -> AlVal {
            if (kind == int64_t{0}) {
              return al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), xa_be_wasm_v_sget(st, "nfunc"));
            } else if (kind == int64_t{1}) {
              return al_fx_add(xa_be_wasm_v_sget(st, "nimp-tab"), xa_be_wasm_v_sget(st, "ntab"));
            } else if (kind == int64_t{2}) {
              return xa_be_wasm_v_sget(st, "nmem");
            } else if (kind == int64_t{3}) {
              return al_fx_add(xa_be_wasm_v_sget(st, "nimp-glob"), xa_be_wasm_v_sget(st, "nglob"));
            } else if (kind == int64_t{4}) {
              return xa_be_wasm_v_sget(st, "ntag");
            } else {
              return int64_t{-1};
            }
          }();
          if (lim < int64_t{0}) {
            return al_cat("unknown Export kind ", al_str(kind));
          } else if (idx >= lim) {
            return al_cat("Export index ", al_cat(al_str(idx), al_cat(" out of bounds for kind ", al_str(kind))));
          } else {
            return xa_be_wasm_v_exports(
              bv,
              al_tail(ir),
              end,
              al_fx_sub(rem, int64_t{1}),
              st,
              al_put(seen, nk, true)
            );
          }
        }
      }
    }
  }
}

/// Verify `rem` function indices in an Element segment against total function count `nf`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_elem_fidxs(auto bv, auto pos, auto end, auto rem, auto nf) {
  if (rem <= int64_t{0}) {
    return pos;
  } else {
    const auto fr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(fr)) {
      return al_cat("Element func index: ", fr);
    } else if (al_head(fr) >= nf) {
      return "Element func index out of bounds";
    } else {
      return xa_be_wasm_v_elem_fidxs(bv, al_tail(fr), end, al_fx_sub(rem, int64_t{1}), nf);
    }
  }
}

/// Verify `rem` active Element segments (`id == 9`); returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_elems(auto bv, auto pos, auto end, auto rem, auto st) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Element section";
    }
  } else if (al_fx_add(xa_be_wasm_v_sget(st, "nimp-tab"), xa_be_wasm_v_sget(st, "ntab")) <= int64_t{0}) {
    return "Element segment present without table";
  } else {
    const auto fr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(fr)) {
      return al_cat("Element flag: ", fr);
    } else if (!(al_head(fr) == int64_t{0})) {
      return "unsupported non-active Element segment flag";
    } else if ((al_tail(fr) >= end) || (!(al_vec_ref(bv, al_tail(fr)) == int64_t{65}))) {
      return "Element segment expected i32.const offset";
    } else {
      const auto or1 = xa_be_wasm_v_sleb32(bv, al_fx_add(al_tail(fr), int64_t{1}), end, int64_t{0}, int64_t{0});
      if (al_is_str(or1)) {
        return al_cat("Element offset: ", or1);
      } else if ((al_tail(or1) >= end) || (!(al_vec_ref(bv, al_tail(or1)) == int64_t{11}))) {
        return "Element offset missing 0x0B end";
      } else {
        const auto nr = xa_be_wasm_v_uleb(bv, al_fx_add(al_tail(or1), int64_t{1}), end, int64_t{0}, int64_t{0});
        if (al_is_str(nr)) {
          return al_cat("Element func count: ", nr);
        } else {
          const auto p2 = xa_be_wasm_v_elem_fidxs(
            bv,
            al_tail(nr),
            end,
            al_head(nr),
            al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), xa_be_wasm_v_sget(st, "nfunc"))
          );
          if (al_is_str(p2)) {
            return p2;
          } else {
            return xa_be_wasm_v_elems(bv, p2, end, al_fx_sub(rem, int64_t{1}), st);
          }
        }
      }
    }
  }
}

/// Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_br_tbl(auto bv, auto pos, auto end, auto rem, auto depth) {
  if (rem <= int64_t{0}) {
    return pos;
  } else {
    const auto lr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(lr)) {
      return al_cat("br_table label: ", lr);
    } else if (al_head(lr) >= depth) {
      return "br_table label exceeds block nesting depth";
    } else {
      return xa_be_wasm_v_br_tbl(bv, al_tail(lr), end, al_fx_sub(rem, int64_t{1}), depth);
    }
  }
}

/// Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_shuf_lanes(auto bv, auto pos, auto end, auto k) {
  if (k >= int64_t{16}) {
    return pos;
  } else if (pos >= end) {
    return "truncated i8x16.shuffle lane mask";
  } else if (al_vec_ref(bv, pos) >= int64_t{32}) {
    return "i8x16.shuffle lane index >= 32";
  } else {
    return xa_be_wasm_v_shuf_lanes(bv, al_fx_add(pos, int64_t{1}), end, al_fx_add(k, int64_t{1}));
  }
}

/// Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op.
// local
[[nodiscard]] AlVal xa_be_wasm_v_simd_lane_max(auto sub) {
  if (((sub >= int64_t{21}) && (sub <= int64_t{23})) ||
    (sub == int64_t{84}) ||
    (sub == int64_t{88})) {
    return int64_t{16};
  } else if (((sub >= int64_t{24}) && (sub <= int64_t{26})) ||
    (sub == int64_t{85}) ||
    (sub == int64_t{89})) {
    return int64_t{8};
  } else if (((sub >= int64_t{27}) && (sub <= int64_t{28})) ||
    ((sub >= int64_t{31}) && (sub <= int64_t{32})) ||
    (sub == int64_t{86}) ||
    (sub == int64_t{90})) {
    return int64_t{4};
  } else if (((sub >= int64_t{29}) && (sub <= int64_t{30})) ||
    ((sub >= int64_t{33}) && (sub <= int64_t{34})) ||
    (sub == int64_t{87}) ||
    (sub == int64_t{91})) {
    return int64_t{2};
  } else {
    return int64_t{0};
  }
}

/// Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_inst_simd(auto bv, auto pos, auto end, auto st, auto wo) {
  if (al_truthy(xa_be_wasm_v_wo(wo, "no-simd"))) {
    return "SIMD128 opcode emitted under --wasm-no-simd";
  } else {
    const auto sr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(sr)) {
      return al_cat("SIMD sub-opcode: ", sr);
    } else {
      const auto sub = al_head(sr);
      const auto p = al_tail(sr);
      const auto nmem = xa_be_wasm_v_sget(st, "nmem");
      if ((sub <= int64_t{11}) || (sub == int64_t{92}) || (sub == int64_t{93})) {
        if (nmem <= int64_t{0}) {
          return "SIMD memory op without linear memory";
        } else {
          const auto r1 = xa_be_wasm_v_uleb(bv, p, end, int64_t{0}, int64_t{0});
          if (al_is_str(r1)) {
            return r1;
          } else {
            const auto r2 = xa_be_wasm_v_uleb(bv, al_tail(r1), end, int64_t{0}, int64_t{0});
            if (al_is_str(r2)) {
              return r2;
            } else {
              return al_tail(r2);
            }
          }
        }
      } else if (sub == int64_t{12}) {
        if (al_fx_add(p, int64_t{16}) > end) {
          return "truncated v128.const";
        } else {
          return al_fx_add(p, int64_t{16});
        }
      } else if (sub == int64_t{13}) {
        return xa_be_wasm_v_shuf_lanes(bv, p, end, int64_t{0});
      } else if ((sub >= int64_t{21}) && (sub <= int64_t{34})) {
        if (p >= end) {
          return "truncated SIMD lane immediate";
        } else if (al_vec_ref(bv, p) >= xa_be_wasm_v_simd_lane_max(sub)) {
          return "SIMD lane index out of range";
        } else {
          return al_fx_add(p, int64_t{1});
        }
      } else if ((sub >= int64_t{84}) && (sub <= int64_t{91})) {
        if (nmem <= int64_t{0}) {
          return "SIMD lane memory op without linear memory";
        } else {
          const auto r1 = xa_be_wasm_v_uleb(bv, p, end, int64_t{0}, int64_t{0});
          if (al_is_str(r1)) {
            return r1;
          } else {
            const auto r2 = xa_be_wasm_v_uleb(bv, al_tail(r1), end, int64_t{0}, int64_t{0});
            if (al_is_str(r2)) {
              return r2;
            } else if (al_tail(r2) >= end) {
              return "truncated SIMD memory lane byte";
            } else if (al_vec_ref(bv, al_tail(r2)) >= xa_be_wasm_v_simd_lane_max(sub)) {
              return "SIMD memory lane out of range";
            } else {
              return al_fx_add(al_tail(r2), int64_t{1});
            }
          }
        }
      } else if (sub <= int64_t{255}) {
        return p;
      } else {
        return al_cat("unknown SIMD128 sub-opcode ", al_str(sub));
      }
    }
  }
}

/// Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_inst_fc(auto bv, auto pos, auto end, auto st) {
  const auto sr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
  if (al_is_str(sr)) {
    return al_cat("0xFC sub-opcode: ", sr);
  } else {
    const auto sub = al_head(sr);
    const auto p = al_tail(sr);
    const auto nmem = xa_be_wasm_v_sget(st, "nmem");
    if (sub <= int64_t{7}) {
      return p;
    } else if (sub == int64_t{8}) {
      if (nmem <= int64_t{0}) {
        return "memory.init without linear memory";
      } else {
        const auto r1 = xa_be_wasm_v_uleb(bv, p, end, int64_t{0}, int64_t{0});
        if (al_is_str(r1)) {
          return r1;
        } else if ((al_tail(r1) >= end) || (!(al_vec_ref(bv, al_tail(r1)) == int64_t{0}))) {
          return "bad memory.init memidx";
        } else {
          return al_fx_add(al_tail(r1), int64_t{1});
        }
      }
    } else if (sub == int64_t{9}) {
      const auto r1 = xa_be_wasm_v_uleb(bv, p, end, int64_t{0}, int64_t{0});
      if (al_is_str(r1)) {
        return r1;
      } else {
        return al_tail(r1);
      }
    } else if (sub == int64_t{10}) {
      if (nmem <= int64_t{0}) {
        return "memory.copy without linear memory";
      } else if ((al_fx_add(p, int64_t{2}) > end) ||
        (!(al_vec_ref(bv, p) == int64_t{0})) ||
        (!(al_vec_ref(bv, al_fx_add(p, int64_t{1})) == int64_t{0}))) {
        return "bad memory.copy memidx";
      } else {
        return al_fx_add(p, int64_t{2});
      }
    } else if (sub == int64_t{11}) {
      if (nmem <= int64_t{0}) {
        return "memory.fill without linear memory";
      } else if ((p >= end) || (!(al_vec_ref(bv, p) == int64_t{0}))) {
        return "bad memory.fill memidx";
      } else {
        return al_fx_add(p, int64_t{1});
      }
    } else {
      return al_cat("unknown 0xFC sub-opcode ", al_str(sub));
    }
  }
}

/// Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_blocktype(auto bv, auto pos, auto end, auto st, auto wo) {
  if (pos >= end) {
    return "truncated blocktype";
  } else {
    const auto b = al_vec_ref(bv, pos);
    if ((b == int64_t{64}) || al_truthy(xa_be_wasm_v_valtype_ok_p(b, wo))) {
      return al_fx_add(pos, int64_t{1});
    } else if (b == int64_t{123}) {
      return "v128 blocktype emitted under --wasm-no-simd";
    } else {
      const auto sr = xa_be_wasm_v_sleb32(bv, pos, end, int64_t{0}, int64_t{0});
      if (al_is_str(sr)) {
        return al_cat("blocktype: ", sr);
      } else if ((al_head(sr) < int64_t{0}) || (al_head(sr) >= xa_be_wasm_v_sget(st, "ntypes"))) {
        return "blocktype type index out of bounds";
      } else {
        return al_tail(sr);
      }
    }
  }
}

/// Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_inst_step(auto op, auto bv, auto p1, auto end, auto depth, auto st, auto wo) {
  const auto nf = al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), xa_be_wasm_v_sget(st, "nfunc"));
  const auto ntab = al_fx_add(xa_be_wasm_v_sget(st, "nimp-tab"), xa_be_wasm_v_sget(st, "ntab"));
  const auto nglob = al_fx_add(xa_be_wasm_v_sget(st, "nimp-glob"), xa_be_wasm_v_sget(st, "nglob"));
  const auto ntypes = xa_be_wasm_v_sget(st, "ntypes");
  const auto ntag = xa_be_wasm_v_sget(st, "ntag");
  if ((op <= int64_t{1}) ||
    (op == int64_t{15}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{209}) ||
    ((op >= int64_t{69}) && (op <= int64_t{196}))) {
    return p1;
  } else if (op == int64_t{28}) {
    const auto cr = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(cr)) {
      return cr;
    } else {
      return xa_be_wasm_v_valtypes(bv, al_tail(cr), end, al_head(cr), wo);
    }
  } else if ((op == int64_t{12}) || (op == int64_t{13}) || (op == int64_t{9})) {
    if ((op == int64_t{9}) && al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
      return "rethrow emitted under --wasm-no-eh";
    } else {
      const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r)) {
        return r;
      } else if (al_head(r) >= depth) {
        return "branch label exceeds nesting depth";
      } else {
        return al_tail(r);
      }
    }
  } else if (op == int64_t{14}) {
    const auto cr = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(cr)) {
      return cr;
    } else {
      return xa_be_wasm_v_br_tbl(bv, al_tail(cr), end, al_fx_add(al_head(cr), int64_t{1}), depth);
    }
  } else if (op == int64_t{8}) {
    if (al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
      return "throw emitted under --wasm-no-eh";
    } else {
      const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r)) {
        return r;
      } else if (al_head(r) >= ntag) {
        return "throw tag index out of bounds";
      } else {
        return al_tail(r);
      }
    }
  } else if ((op == int64_t{16}) || (op == int64_t{18}) || (op == int64_t{210})) {
    if ((op == int64_t{18}) && al_truthy(xa_be_wasm_v_wo(wo, "no-tail-call"))) {
      return "return_call emitted under --wasm-no-tail-call";
    } else {
      const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r)) {
        return r;
      } else if (al_head(r) >= nf) {
        return "call/ref.func function index out of bounds";
      } else {
        return al_tail(r);
      }
    }
  } else if ((op == int64_t{17}) || (op == int64_t{19})) {
    if ((op == int64_t{19}) && al_truthy(xa_be_wasm_v_wo(wo, "no-tail-call"))) {
      return "return_call_indirect emitted under --wasm-no-tail-call";
    } else {
      const auto r1 = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r1)) {
        return r1;
      } else if (al_head(r1) >= ntypes) {
        return "call_indirect type index out of bounds";
      } else {
        const auto r2 = xa_be_wasm_v_uleb(bv, al_tail(r1), end, int64_t{0}, int64_t{0});
        if (al_is_str(r2)) {
          return r2;
        } else if (al_head(r2) >= ntab) {
          return "call_indirect table index out of bounds";
        } else {
          return al_tail(r2);
        }
      }
    }
  } else if ((op >= int64_t{32}) && (op <= int64_t{34})) {
    const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return r;
    } else {
      return al_tail(r);
    }
  } else if ((op == int64_t{35}) || (op == int64_t{36})) {
    const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return r;
    } else if (al_head(r) >= nglob) {
      return "global.get/set index out of bounds";
    } else {
      return al_tail(r);
    }
  } else if ((op == int64_t{37}) || (op == int64_t{38})) {
    const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return r;
    } else if (al_head(r) >= ntab) {
      return "table.get/set index out of bounds";
    } else {
      return al_tail(r);
    }
  } else if ((op >= int64_t{40}) && (op <= int64_t{62})) {
    if (xa_be_wasm_v_sget(st, "nmem") <= int64_t{0}) {
      return "memory load/store without linear memory";
    } else {
      const auto r1 = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
      if (al_is_str(r1)) {
        return r1;
      } else {
        const auto r2 = xa_be_wasm_v_uleb(bv, al_tail(r1), end, int64_t{0}, int64_t{0});
        if (al_is_str(r2)) {
          return r2;
        } else {
          return al_tail(r2);
        }
      }
    }
  } else if ((op == int64_t{63}) || (op == int64_t{64})) {
    if (xa_be_wasm_v_sget(st, "nmem") <= int64_t{0}) {
      return "memory.size/grow without linear memory";
    } else if ((p1 >= end) || (!(al_vec_ref(bv, p1) == int64_t{0}))) {
      return "invalid memory.size/grow index";
    } else {
      return al_fx_add(p1, int64_t{1});
    }
  } else if (op == int64_t{65}) {
    const auto r = xa_be_wasm_v_sleb32(bv, p1, end, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return r;
    } else {
      return al_tail(r);
    }
  } else if (op == int64_t{66}) {
    return xa_be_wasm_v_skip_sleb64(bv, p1, end, int64_t{0});
  } else if (op == int64_t{67}) {
    if (al_fx_add(p1, int64_t{4}) > end) {
      return "truncated f32.const";
    } else {
      return al_fx_add(p1, int64_t{4});
    }
  } else if (op == int64_t{68}) {
    if (al_fx_add(p1, int64_t{8}) > end) {
      return "truncated f64.const";
    } else {
      return al_fx_add(p1, int64_t{8});
    }
  } else if (op == int64_t{208}) {
    if ((p1 >= end) || (!(al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1)))))) {
      return "invalid ref.null";
    } else {
      return al_fx_add(p1, int64_t{1});
    }
  } else if (op == int64_t{252}) {
    return xa_be_wasm_v_inst_fc(bv, p1, end, st);
  } else if (op == int64_t{253}) {
    return xa_be_wasm_v_inst_simd(bv, p1, end, st, wo);
  } else {
    return al_cat("unknown Wasm opcode ", al_str(op));
  }
}

/// Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
/// control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
// local
[[nodiscard]] AlVal xa_be_wasm_v_code_insts(auto bv, auto pos, auto end, auto depth, auto st, auto wo) {
  if (pos >= end) {
    return "unterminated Wasm function body (missing end opcode)";
  } else {
    const auto op = al_vec_ref(bv, pos);
    const auto p1 = al_fx_add(pos, int64_t{1});
    if ((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{4}) || (op == int64_t{6})) {
      if ((op == int64_t{6}) && al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
        return "try opcode emitted under --wasm-no-eh";
      } else {
        const auto p2 = xa_be_wasm_v_blocktype(bv, p1, end, st, wo);
        if (al_is_str(p2)) {
          return p2;
        } else {
          return xa_be_wasm_v_code_insts(bv, p2, end, al_fx_add(depth, int64_t{1}), st, wo);
        }
      }
    } else if ((op == int64_t{5}) || (op == int64_t{25})) {
      if ((op == int64_t{25}) && al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
        return "catch_all emitted under --wasm-no-eh";
      } else if (depth < int64_t{2}) {
        return "else/catch_all outside structured block";
      } else {
        return xa_be_wasm_v_code_insts(bv, p1, end, depth, st, wo);
      }
    } else if (op == int64_t{7}) {
      if (al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
        return "catch emitted under --wasm-no-eh";
      } else if (depth < int64_t{2}) {
        return "catch outside try block";
      } else {
        const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
        if (al_is_str(r)) {
          return r;
        } else if (al_head(r) >= xa_be_wasm_v_sget(st, "ntag")) {
          return "catch tag index out of bounds";
        } else {
          return xa_be_wasm_v_code_insts(bv, al_tail(r), end, depth, st, wo);
        }
      }
    } else if (op == int64_t{24}) {
      if (al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))) {
        return "delegate emitted under --wasm-no-eh";
      } else if (depth < int64_t{2}) {
        return "delegate outside try block";
      } else {
        const auto r = xa_be_wasm_v_uleb(bv, p1, end, int64_t{0}, int64_t{0});
        if (al_is_str(r)) {
          return r;
        } else if (al_head(r) >= al_fx_sub(depth, int64_t{1})) {
          return "delegate depth out of bounds";
        } else {
          return xa_be_wasm_v_code_insts(bv, al_tail(r), end, al_fx_sub(depth, int64_t{1}), st, wo);
        }
      }
    } else if (op == int64_t{11}) {
      const auto nd = al_fx_sub(depth, int64_t{1});
      if (nd == int64_t{0}) {
        if (p1 == end) {
          return nullptr;
        } else {
          return "trailing bytes after function body end";
        }
      } else {
        return xa_be_wasm_v_code_insts(bv, p1, end, nd, st, wo);
      }
    } else {
      const auto p2 = xa_be_wasm_v_inst_step(op, bv, p1, end, depth, st, wo);
      if (al_is_str(p2)) {
        return p2;
      } else {
        return xa_be_wasm_v_code_insts(bv, p2, end, depth, st, wo);
      }
    }
  }
}

/// Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk.
// local
[[nodiscard]] AlVal xa_be_wasm_v_code_bodies(auto bv, auto pos, auto end, auto rem, auto idx, auto st, auto wo) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Wasm Code section";
    }
  } else {
    const auto sr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(sr)) {
      return al_cat("Code body ", al_cat(al_str(idx), al_cat(": ", sr)));
    } else {
      const auto bsz = al_head(sr);
      const auto bstart = al_tail(sr);
      const auto bend = al_fx_add(bstart, bsz);
      if ((bsz <= int64_t{0}) || (bend > end)) {
        return al_cat("Code body ", al_cat(al_str(idx), " size out of section bounds"));
      } else if (!(al_vec_ref(bv, al_fx_sub(bend, int64_t{1})) == int64_t{11})) {
        return al_cat("Code body ", al_cat(al_str(idx), " missing trailing 0x0B end opcode"));
      } else {
        const auto lr = xa_be_wasm_v_uleb(bv, bstart, bend, int64_t{0}, int64_t{0});
        if (al_is_str(lr)) {
          return al_cat("Code body ", al_cat(al_str(idx), al_cat(" locals: ", lr)));
        } else {
          const auto pcode = xa_be_wasm_v_skip_locals(bv, al_tail(lr), bend, al_head(lr), int64_t{0}, wo);
          if (al_is_str(pcode)) {
            return al_cat("Code body ", al_cat(al_str(idx), al_cat(": ", pcode)));
          } else if (pcode >= bend) {
            return al_cat("Code body ", al_cat(al_str(idx), " has empty instruction stream"));
          } else {
            const auto ierr = xa_be_wasm_v_code_insts(bv, pcode, bend, int64_t{1}, st, wo);
            if (!al_is_null(ierr)) {
              return al_cat("Code body ", al_cat(al_str(idx), al_cat(": ", ierr)));
            } else {
              return xa_be_wasm_v_code_bodies(
                bv,
                bend,
                end,
                al_fx_sub(rem, int64_t{1}),
                al_fx_add(idx, int64_t{1}),
                st,
                wo
              );
            }
          }
        }
      }
    }
  }
}

/// Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants.
// local
[[nodiscard]] AlVal xa_be_wasm_v_memory(auto bv, auto pos, auto end, auto st, auto wo) {
  if (al_truthy(xa_be_wasm_v_wo(wo, "import-memory"))) {
    return "Memory section emitted under --wasm-import-memory";
  } else if (xa_be_wasm_v_sget(st, "nmem") > int64_t{0}) {
    return "Memory section present alongside imported linear memory";
  } else {
    const auto cr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(cr)) {
      return al_cat("Memory section: ", cr);
    } else if (!(al_head(cr) == int64_t{1})) {
      return "Memory section must declare exactly 1 memory";
    } else {
      const auto lr = xa_be_wasm_v_limits(bv, al_tail(cr), end, true, int64_t{65536});
      if (al_is_str(lr)) {
        return al_cat("Memory section: ", lr);
      } else if (!(al_tail(lr) == end)) {
        return "trailing bytes in Memory section";
      } else {
        return al_put(al_put(st, "nmem", int64_t{1}), "min-pages", al_head(lr));
      }
    }
  }
}

/// Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_datas(auto bv, auto pos, auto end, auto rem, auto min_bytes, auto idx) {
  if (rem <= int64_t{0}) {
    if (pos == end) {
      return nullptr;
    } else {
      return "trailing bytes in Data section";
    }
  } else {
    const auto fr = xa_be_wasm_v_uleb(bv, pos, end, int64_t{0}, int64_t{0});
    if (al_is_str(fr)) {
      return al_cat("Data segment ", al_cat(al_str(idx), al_cat(": ", fr)));
    } else if (!(al_head(fr) == int64_t{0})) {
      return al_cat("Data segment ", al_cat(al_str(idx), " unsupported non-active flag"));
    } else if (min_bytes < int64_t{0}) {
      return al_cat("Data segment ", al_cat(al_str(idx), " active segment without declared/imported memory"));
    } else if ((al_tail(fr) >= end) || (!(al_vec_ref(bv, al_tail(fr)) == int64_t{65}))) {
      return al_cat("Data segment ", al_cat(al_str(idx), " expected i32.const offset expression"));
    } else {
      const auto or1 = xa_be_wasm_v_sleb32(bv, al_fx_add(al_tail(fr), int64_t{1}), end, int64_t{0}, int64_t{0});
      if (al_is_str(or1)) {
        return al_cat("Data segment ", al_cat(al_str(idx), al_cat(" offset: ", or1)));
      } else if ((al_tail(or1) >= end) || (!(al_vec_ref(bv, al_tail(or1)) == int64_t{11}))) {
        return al_cat("Data segment ", al_cat(al_str(idx), " offset expr missing 0x0B end"));
      } else {
        const auto lr = xa_be_wasm_v_uleb(bv, al_fx_add(al_tail(or1), int64_t{1}), end, int64_t{0}, int64_t{0});
        if (al_is_str(lr)) {
          return al_cat("Data segment ", al_cat(al_str(idx), al_cat(" len: ", lr)));
        } else {
          const auto off = al_head(or1);
          const auto dlen = al_head(lr);
          const auto dend = al_fx_add(al_tail(lr), dlen);
          if (off < int64_t{0}) {
            return al_cat("Data segment ", al_cat(al_str(idx), " has negative i32 offset"));
          } else if (dend > end) {
            return al_cat("Data segment ", al_cat(al_str(idx), " payload out of section bounds"));
          } else if ((off + dlen) > min_bytes) {
            return al_cat("Data segment ", al_cat(al_str(idx), " exceeds initial memory min-pages limit"));
          } else {
            return xa_be_wasm_v_datas(
              bv,
              dend,
              end,
              al_fx_sub(rem, int64_t{1}),
              min_bytes,
              al_fx_add(idx, int64_t{1})
            );
          }
        }
      }
    }
  }
}

/// Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string.
// local
[[nodiscard]] AlVal xa_be_wasm_v_sec_body(auto id, auto bv, auto p0, auto p1, auto st, auto wo) {
  if (id == int64_t{0}) {
    const auto e = xa_be_wasm_v_custom(bv, p0, p1, wo);
    if (al_is_null(e)) {
      return st;
    } else {
      return e;
    }
  } else if (id == int64_t{1}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Type section: ", r);
    } else {
      const auto e = xa_be_wasm_v_types(bv, al_tail(r), p1, al_head(r), wo);
      if (al_is_null(e)) {
        return al_put(st, "ntypes", al_head(r));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{2}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Import section: ", r);
    } else {
      return xa_be_wasm_v_imports(bv, al_tail(r), p1, al_head(r), st, wo);
    }
  } else if (id == int64_t{3}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Function section: ", r);
    } else {
      const auto e = xa_be_wasm_v_func_sec(bv, al_tail(r), p1, al_head(r), xa_be_wasm_v_sget(st, "ntypes"));
      if (al_is_null(e)) {
        return al_put(st, "nfunc", al_head(r));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{4}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Table section: ", r);
    } else {
      const auto e = xa_be_wasm_v_tables(bv, al_tail(r), p1, al_head(r));
      if (al_is_null(e)) {
        return al_put(st, "ntab", al_head(r));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{5}) {
    return xa_be_wasm_v_memory(bv, p0, p1, st, wo);
  } else if (id == int64_t{13}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Tag section: ", r);
    } else {
      const auto e = xa_be_wasm_v_tags(bv, al_tail(r), p1, al_head(r), xa_be_wasm_v_sget(st, "ntypes"), wo);
      if (al_is_null(e)) {
        return al_put(st, "ntag", al_fx_add(xa_be_wasm_v_sget(st, "ntag"), al_head(r)));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{6}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Global section: ", r);
    } else {
      const auto e = xa_be_wasm_v_globals(bv, al_tail(r), p1, al_head(r), st, wo);
      if (al_is_null(e)) {
        return al_put(st, "nglob", al_head(r));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{7}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Export section: ", r);
    } else {
      const auto e = xa_be_wasm_v_exports(bv, al_tail(r), p1, al_head(r), st, AlMap{});
      if (al_is_null(e)) {
        return st;
      } else {
        return e;
      }
    }
  } else if (id == int64_t{8}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    const auto nf = al_fx_add(xa_be_wasm_v_sget(st, "nimp-fn"), xa_be_wasm_v_sget(st, "nfunc"));
    if (al_is_str(r)) {
      return al_cat("Start section: ", r);
    } else if (!(al_tail(r) == p1)) {
      return "trailing bytes in Start section";
    } else if (al_head(r) >= nf) {
      return "Start section function index out of bounds";
    } else {
      return st;
    }
  } else if (id == int64_t{9}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Element section: ", r);
    } else {
      const auto e = xa_be_wasm_v_elems(bv, al_tail(r), p1, al_head(r), st);
      if (al_is_null(e)) {
        return st;
      } else {
        return e;
      }
    }
  } else if (id == int64_t{12}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("DataCount section: ", r);
    } else if (!(al_tail(r) == p1)) {
      return "trailing bytes in DataCount section";
    } else {
      return al_put(st, "ndcnt", al_head(r));
    }
  } else if (id == int64_t{10}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    if (al_is_str(r)) {
      return al_cat("Code section: ", r);
    } else {
      const auto e = xa_be_wasm_v_code_bodies(bv, al_tail(r), p1, al_head(r), int64_t{0}, st, wo);
      if (al_is_null(e)) {
        return al_put(st, "ncode", al_head(r));
      } else {
        return e;
      }
    }
  } else if (id == int64_t{11}) {
    const auto r = xa_be_wasm_v_uleb(bv, p0, p1, int64_t{0}, int64_t{0});
    const auto ndcnt = al_get(st, "ndcnt");
    if (al_is_str(r)) {
      return al_cat("Data section: ", r);
    } else if ((!al_is_null(ndcnt)) && (!(al_head(r) == ndcnt))) {
      return "DataCount section count != Data section count";
    } else {
      const auto nmem = xa_be_wasm_v_sget(st, "nmem");
      const auto mb = al_if((nmem > int64_t{0}), [&]() { return (xa_be_wasm_v_sget(st, "min-pages") * int64_t{65536}); }, [&]() { return int64_t{-1}; });
      const auto e = xa_be_wasm_v_datas(bv, al_tail(r), p1, al_head(r), mb, int64_t{0});
      if (al_is_null(e)) {
        return al_put(st, "ndata", al_head(r));
      } else {
        return e;
      }
    }
  } else {
    return st;
  }
}

/// Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options.
// local
[[nodiscard]] AlVal xa_be_wasm_v_secs(auto bv, auto pos, auto n, auto prev_rk, auto st, auto wo) {
  if (pos == n) {
    const auto nfunc = xa_be_wasm_v_sget(st, "nfunc");
    const auto ncode = xa_be_wasm_v_sget(st, "ncode");
    const auto ndcnt = al_get(st, "ndcnt");
    const auto ndata = xa_be_wasm_v_sget(st, "ndata");
    if (!(nfunc == ncode)) {
      return al_cat("Function section count (", al_cat(al_str(nfunc), al_cat(") != Code section count (", al_cat(al_str(ncode), ")"))));
    } else if ((!al_is_null(ndcnt)) && (!(ndcnt == ndata))) {
      return "DataCount section count != Data section count";
    } else if (al_truthy(xa_be_wasm_v_wo(wo, "import-memory")) &&
      (xa_be_wasm_v_sget(st, "nmem") <= int64_t{0})) {
      return "--wasm-import-memory enabled but no imported linear memory found";
    } else {
      return nullptr;
    }
  } else {
    const auto id = al_vec_ref(bv, pos);
    const auto rk = xa_be_wasm_v_sec_rank(id);
    const auto sr = xa_be_wasm_v_uleb(bv, al_fx_add(pos, int64_t{1}), n, int64_t{0}, int64_t{0});
    if (rk < int64_t{0}) {
      return al_cat("unknown Wasm section id ", al_str(id));
    } else if ((rk > int64_t{0}) && (rk <= prev_rk)) {
      return al_cat("Wasm section id ", al_cat(al_str(id), " violates canonical section order"));
    } else if (al_is_str(sr)) {
      return al_cat("section ", al_cat(al_str(id), al_cat(" size: ", sr)));
    } else {
      const auto p0 = al_tail(sr);
      const auto p1 = al_fx_add(p0, al_head(sr));
      const auto nrk = al_if((rk > int64_t{0}), [&]() { return rk; }, [&]() { return prev_rk; });
      if (p1 > n) {
        return al_cat("section ", al_cat(al_str(id), " overruns EOF"));
      } else {
        const auto st1 = xa_be_wasm_v_sec_body(id, bv, p0, p1, st, wo);
        if (al_is_str(st1)) {
          return st1;
        } else {
          return xa_be_wasm_v_secs(bv, p1, n, nrk, st1, wo);
        }
      }
    }
  }
}

/// Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_str_to_vec(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_wasm_v_str_to_vec(s, al_fx_add(i, int64_t{1}), n, al_cons(al_at(s, i), acc));
  }
}

/// Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string.
[[nodiscard]] AlVal xa_be_wasm_verify_bin_opts(auto bytes, auto wo) {
  const auto bv = [&]() -> AlVal {
    if (al_is_str(bytes)) {
      const auto n = al_len(bytes);
      return xa_be_wasm_v_str_to_vec(bytes, int64_t{0}, n, nullptr);
    } else {
      return xa_air_list_to_vec(bytes);
    }
  }();
  const auto n = al_len(bv);
  if (n < int64_t{8}) {
    return "Wasm binary shorter than 8-byte header";
  } else if (!((al_at_c<0>(bv) == int64_t{0}) &&
    (al_at_c<1>(bv) == int64_t{97}) &&
    (al_at_c<2>(bv) == int64_t{115}) &&
    (al_at_c<3>(bv) == int64_t{109}) &&
    (al_at_c<4>(bv) == int64_t{1}) &&
    (al_at_c<5>(bv) == int64_t{0}) &&
    (al_at_c<6>(bv) == int64_t{0}) &&
    (al_at_c<7>(bv) == int64_t{0}))) {
    return "invalid Wasm magic/version header";
  } else {
    return xa_be_wasm_v_secs(bv, int64_t{8}, n, int64_t{0}, AlMap{}, wo);
  }
}

/// Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string.
[[nodiscard]] AlVal xa_be_wasm_verify_bin(auto bytes) {
  return xa_be_wasm_verify_bin_opts(bytes, nullptr);
}

/// Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_count_vals(auto ks, auto vt, auto n) {
  if (al_is_null(ks)) {
    return n;
  } else if (al_truthy(xa_be_wasm_val_p(al_head(ks), vt))) {
    return xa_be_wasm_v_count_vals(al_tail(ks), vt, al_fx_add(n, int64_t{1}));
  } else {
    return xa_be_wasm_v_count_vals(al_tail(ks), vt, n);
  }
}

/// Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_shadow_one(auto f, auto max_slots, auto avail_bytes, auto mc) {
  const auto vt = xa_air_fn_valtbl(f);
  const auto nv = xa_be_wasm_v_count_vals(al_map_keys(vt), vt, int64_t{0});
  const auto blks = xa_air_fn_blocks(f);
  const auto nb = xa_air_v_nblks(blks);
  const auto nogc = [&]() -> AlVal {
    if (al_is_null(mc)) {
      return AlMap{};
    } else {
      const auto g = al_get(mc, "nogc");
      if (al_is_null(g)) {
        return AlMap{};
      } else {
        return g;
      }
    }
  }();
  const auto fn_res = [&]() -> AlVal {
    const auto info = al_if((al_is_null(mc) || al_is_null(al_get(mc, "fns"))), [&]() { return nullptr; }, [&]() { return xa_be_wasm_fn_info(xa_air_fn_name(f), mc); });
    if (al_is_null(info)) {
      return xa_be_wasm_res_vts(xa_air_fn_rets(f));
    } else {
      return xa_be_wasm_info_rvts(info);
    }
  }();
  const auto scan = [&]() -> AlVal {
    if (avail_bytes <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_wasm_scan_fn(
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
    }
  }();
  const auto s = al_if(al_is_null(scan), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, scan); });
  const auto r = al_if(al_is_null(scan), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, scan); });
  const auto has_call = al_if(al_is_null(scan), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, scan); });
  const auto nat = [&]() -> AlVal {
    if (!al_truthy(has_call)) {
      return int64_t{0};
    } else {
      const auto fps = xa_air_fn_params(f);
      const auto np = xa_list_len(fps);
      const auto eps = al_if((nb > int64_t{0}), [&]() { return xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0})); }, [&]() { return nullptr; });
      const auto sp = xa_be_wasm_seed_params(fps, eps, int64_t{0}, AlMap{}, AlMap{});
      const auto al = xa_be_wasm_assign_locals(blks, int64_t{0}, nb, al_head(sp), al_tail(sp), np, nullptr);
      const auto ntemp = [&]() -> AlVal {
        if (al_truthy(xa_be_wasm_has_v128_local_p(al_nth(int64_t{3}, al))) ||
          al_truthy(xa_be_wasm_fn_has_sdot_p(blks, int64_t{0}, nb)) ||
          al_truthy(xa_be_wasm_fn_has_f64_loadx_p(blks, int64_t{0}, nb))) {
          return int64_t{21};
        } else {
          return int64_t{17};
        }
      }();
      return xa_be_wasm_native_reserve(al_fx_add(np, al_fx_add(ntemp, xa_list_len(al_nth(int64_t{3}, al)))));
    }
  }();
  const auto rb = al_fx_add(xa_be_wasm_align(r, int64_t{16}), nat);
  const auto worst_tot = al_fx_add(al_fx_mul(int64_t{8}, al_fx_add(al_fx_add(nv, s), int64_t{2})), rb);
  if ((nv <= max_slots) && ((avail_bytes <= int64_t{0}) || (worst_tot <= avail_bytes))) {
    return nullptr;
  } else {
    const auto cfg = xa_be_wasm_cfg_info(blks, vt);
    const auto livein = xa_be_wasm_live_fix(al_nth(int64_t{2}, cfg), AlMap{}, nb);
    const auto across = xa_be_wasm_across_all(
      blks,
      al_nth(int64_t{2}, cfg),
      livein,
      int64_t{0},
      nb,
      vt,
      nogc,
      AlMap{}
    );
    const auto k = al_tail(xa_be_wasm_assign_slots(al_map_keys(across), across, AlMap{}, int64_t{0}));
    const auto tot = al_fx_add(al_fx_mul(int64_t{8}, al_fx_add(al_fx_add(k, s), int64_t{2})), rb);
    if (k > max_slots) {
      return al_cat("function ", al_cat(al_str(xa_air_fn_name(f)), al_cat(" requires ", al_cat(al_str(k), al_cat(" shadow slots exceeding target cap ", al_str(max_slots))))));
    } else if ((avail_bytes > int64_t{0}) && (tot > avail_bytes)) {
      return al_cat("function ", al_cat(al_str(xa_air_fn_name(f)), al_cat(" requires ", al_cat(al_str(tot), al_cat(" shadow-frame bytes exceeding target cap ", al_str(avail_bytes))))));
    } else {
      return nullptr;
    }
  }
}

/// Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits.
// local
[[nodiscard]] AlVal xa_be_wasm_v_shadow_fns_mc(auto fns, auto max_slots, auto avail_bytes, auto mc) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto err = xa_be_wasm_v_shadow_one(al_head(fns), max_slots, avail_bytes, mc);
    if (!al_is_null(err)) {
      return err;
    } else {
      return xa_be_wasm_v_shadow_fns_mc(al_tail(fns), max_slots, avail_bytes, mc);
    }
  }
}

/// Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`.
// local
[[nodiscard]] AlVal xa_be_wasm_v_shadow_fns(auto fns, auto max_slots) {
  return xa_be_wasm_v_shadow_fns_mc(fns, max_slots, int64_t{0}, nullptr);
}

/// Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534).
[[nodiscard]] AlVal xa_be_wasm_v_max_slots(auto mc) {
  return al_fx_sub(al_shr(al_fx_sub(xa_be_wasm_shadow_hi(mc), xa_be_wasm_shadow_soft_mc(mc)), int64_t{4}), int64_t{2});
}

/// Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`).
[[nodiscard]] AlVal xa_be_wasm_v_avail_bytes(auto mc) {
  return al_fx_sub(al_fx_sub(xa_be_wasm_shadow_hi(mc), xa_be_wasm_shadow_soft_mc(mc)), int64_t{16384});
}

/// Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
/// alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
/// sections, instruction streams, index bounds, and `--wasm-*` feature gates.
[[nodiscard]] AlVal xa_be_wasm_verify_ir_mod(auto ufns, auto wasm_bytes, auto mc) {
  const auto max_slots = xa_be_wasm_v_max_slots(mc);
  const auto avail_bytes = xa_be_wasm_v_avail_bytes(mc);
  const auto serr = xa_be_wasm_v_shadow_fns_mc(ufns, max_slots, avail_bytes, mc);
  const auto berr = al_if(al_is_null(serr), [&]() { return xa_be_wasm_verify_bin_opts(wasm_bytes, al_get(mc, "wo")); }, [&]() { return serr; });
  if (!al_is_null(berr)) {
    throw std::runtime_error(al_str(al_cat("Wasm --verify-ir failed: ", berr)));
  } else {
    return true;
  }
}

/// Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates).
// local
[[nodiscard]] AlVal xa_be_wasm_v_selftest_extra() {
  const auto bad_dnomem = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{11},
    int64_t{7},
    int64_t{1},
    int64_t{0},
    int64_t{65},
    int64_t{16},
    int64_t{11},
    int64_t{1},
    int64_t{42}
  );
  const auto bad_dupmem = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{2},
    int64_t{10},
    int64_t{1},
    int64_t{3},
    int64_t{101},
    int64_t{110},
    int64_t{118},
    int64_t{1},
    int64_t{109},
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{1}
  );
  const auto bad_tidx = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{5},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11}
  );
  const auto bad_tform = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{97},
    int64_t{0},
    int64_t{0}
  );
  const auto bad_tval = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{5},
    int64_t{1},
    int64_t{96},
    int64_t{1},
    int64_t{153},
    int64_t{0}
  );
  const auto bad_opc = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{5},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{255},
    int64_t{11}
  );
  const auto bad_unbal = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{6},
    int64_t{1},
    int64_t{4},
    int64_t{0},
    int64_t{2},
    int64_t{64},
    int64_t{11}
  );
  const auto bad_dupexp = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{7},
    int64_t{9},
    int64_t{2},
    int64_t{1},
    int64_t{102},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{102},
    int64_t{0},
    int64_t{0},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11}
  );
  const auto bad_oobexp = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{7},
    int64_t{5},
    int64_t{1},
    int64_t{1},
    int64_t{102},
    int64_t{0},
    int64_t{99},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11}
  );
  const auto bad_cust = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{10}
  );
  const auto bad_oobcall = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{6},
    int64_t{1},
    int64_t{4},
    int64_t{0},
    int64_t{16},
    int64_t{99},
    int64_t{11}
  );
  const auto bad_loovf = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{12},
    int64_t{1},
    int64_t{10},
    int64_t{2},
    int64_t{255},
    int64_t{255},
    int64_t{255},
    int64_t{255},
    int64_t{15},
    int64_t{127},
    int64_t{1},
    int64_t{127},
    int64_t{11}
  );
  const auto bad_dcnt = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{12},
    int64_t{1},
    int64_t{2},
    int64_t{11},
    int64_t{7},
    int64_t{1},
    int64_t{0},
    int64_t{65},
    int64_t{16},
    int64_t{11},
    int64_t{1},
    int64_t{42}
  );
  const auto has_rcall = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{6},
    int64_t{1},
    int64_t{4},
    int64_t{0},
    int64_t{18},
    int64_t{0},
    int64_t{11}
  );
  const auto has_simd = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{23},
    int64_t{1},
    int64_t{21},
    int64_t{0},
    int64_t{253},
    int64_t{12},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{26},
    int64_t{11}
  );
  const auto has_tag = sexp(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{13},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{0}
  );
  const auto pr_alloca = xa_air_parse_mod(
    sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("big_a"),
        nullptr,
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), sexp(al_sym("effects"))),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("p"), al_sym("ptr")),
            sexp(al_sym("l.alloca"), sexp(al_sym("i"), int64_t{200000}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("x"), al_sym("i64")),
            sexp(al_sym("l.ptr.to.i64"), al_sym("p"))
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    )
  );
  const auto fns_a = al_if(al_truthy(xa_air_err_p(pr_alloca)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(pr_alloca)); });
  const auto mc_cmp = al_put(AlMap{}, "wo", al_put(AlMap{}, "compact", true));
  const auto alloca_rej = [&]() -> AlVal {
    if (al_is_null(fns_a)) {
      return nullptr;
    } else {
      return xa_be_wasm_v_shadow_fns_mc(
        fns_a,
        xa_be_wasm_v_max_slots(mc_cmp),
        xa_be_wasm_v_avail_bytes(mc_cmp),
        mc_cmp
      );
    }
  }();
  return (al_is_str(xa_be_wasm_verify_bin(bad_dnomem)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_dupmem)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_tidx)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_tform)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_tval)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_opc)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_unbal)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_dupexp)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_oobexp)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_cust)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_oobcall)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_loovf)) &&
    al_is_str(xa_be_wasm_verify_bin(bad_dcnt)) &&
    al_is_null(xa_be_wasm_verify_bin_opts(has_rcall, nullptr)) &&
    al_is_str(xa_be_wasm_verify_bin_opts(has_rcall, al_put(AlMap{}, "no-tail-call", true))) &&
    al_is_null(xa_be_wasm_verify_bin_opts(has_simd, nullptr)) &&
    al_is_str(xa_be_wasm_verify_bin_opts(has_simd, al_put(AlMap{}, "no-simd", true))) &&
    al_is_null(xa_be_wasm_verify_bin_opts(has_tag, nullptr)) &&
    al_is_str(xa_be_wasm_verify_bin_opts(has_tag, al_put(AlMap{}, "no-eh", true))) &&
    al_is_str(alloca_rej) &&
    (al_string_find(alloca_rej, "shadow-frame bytes exceeding target cap", int64_t{0}) >= int64_t{0}));
}

/// CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement.
// effects: (!io !try)
[[nodiscard]] AlVal xa_be_wasm_verify_bin_selftest_cli() {
  const auto valid = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{5},
    int64_t{4},
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{4},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11},
    int64_t{11},
    int64_t{7},
    int64_t{1},
    int64_t{0},
    int64_t{65},
    int64_t{16},
    int64_t{11},
    int64_t{1},
    int64_t{42}
  );
  const auto bad_magic = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{108},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  const auto bad_trunc = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{10},
    int64_t{1},
    int64_t{96}
  );
  const auto bad_order = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0}
  );
  const auto bad_count = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{3},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11}
  );
  const auto bad_end = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{1}
  );
  const auto bad_mem = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{4},
    int64_t{1},
    int64_t{1},
    int64_t{8},
    int64_t{4}
  );
  const auto bad_sleb5 = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{4},
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{4},
    int64_t{11},
    int64_t{11},
    int64_t{1},
    int64_t{0},
    int64_t{65},
    int64_t{255},
    int64_t{255},
    int64_t{255},
    int64_t{255},
    int64_t{64},
    int64_t{11},
    int64_t{1},
    int64_t{42}
  );
  const auto bad_dmin = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{4},
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{4},
    int64_t{11},
    int64_t{9},
    int64_t{1},
    int64_t{0},
    int64_t{65},
    int64_t{128},
    int64_t{128},
    int64_t{4},
    int64_t{11},
    int64_t{1},
    int64_t{42}
  );
  const auto bad_ftrail = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{3},
    int64_t{1},
    int64_t{0},
    int64_t{99},
    int64_t{10},
    int64_t{4},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{11}
  );
  const auto bad_ltype = al_list(
    int64_t{0},
    int64_t{97},
    int64_t{115},
    int64_t{109},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{96},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{10},
    int64_t{6},
    int64_t{1},
    int64_t{4},
    int64_t{1},
    int64_t{1},
    int64_t{99},
    int64_t{11}
  );
  const auto cap_def = xa_be_wasm_v_max_slots(al_put(AlMap{}, "wo", AlMap{}));
  const auto cap_cmp = xa_be_wasm_v_max_slots(al_put(AlMap{}, "wo", al_put(AlMap{}, "compact", true)));
  const auto pr_sh = xa_air_parse_mod(
    sexp(
      al_sym("air-module"),
      al_sym("m"),
      sexp(
        al_sym("func"),
        al_sym("live4"),
        sexp(
          sexp(al_sym("a"), al_sym("val")),
          sexp(al_sym("b"), al_sym("val")),
          sexp(al_sym("c"), al_sym("val")),
          sexp(al_sym("d"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("alloc"))),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), al_sym("val")),
            sexp(al_sym("b"), al_sym("val")),
            sexp(al_sym("c"), al_sym("val")),
            sexp(al_sym("d"), al_sym("val"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("b")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r2"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("r"),
              al_sym("c")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r3"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("r2"),
              al_sym("d")
            )
          ),
          sexp(al_sym("ret"), al_sym("r3"))
        )
      )
    )
  );
  const auto fns_sh = al_if(al_truthy(xa_air_err_p(pr_sh)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(pr_sh)); });
  const auto sh_rej = al_if(al_is_null(fns_sh), [&]() { return nullptr; }, [&]() { return xa_be_wasm_v_shadow_fns(fns_sh, int64_t{1}); });
  const auto sh_ok = al_if(al_is_null(fns_sh), [&]() { return "parse-err"; }, [&]() { return xa_be_wasm_v_shadow_fns(fns_sh, int64_t{2}); });
  const auto irv_bad = al_try([=]() -> AlVal {
    return xa_be_wasm_verify_ir_mod(nullptr, bad_end, al_put(AlMap{}, "wo", AlMap{}));
  });
  const auto extra_ok = xa_be_wasm_v_selftest_extra();
  const auto ok = al_and(
    al_is_null(xa_be_wasm_verify_bin(valid)),
    [&]() -> AlVal {
      return al_and(
        al_is_str(xa_be_wasm_verify_bin(bad_magic)),
        [&]() -> AlVal {
          return al_and(
            al_is_str(xa_be_wasm_verify_bin(bad_trunc)),
            [&]() -> AlVal {
              return al_and(
                al_is_str(xa_be_wasm_verify_bin(bad_order)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_str(xa_be_wasm_verify_bin(bad_count)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_str(xa_be_wasm_verify_bin(bad_end)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_str(xa_be_wasm_verify_bin(bad_mem)),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_str(xa_be_wasm_verify_bin(bad_sleb5)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_str(xa_be_wasm_verify_bin(bad_dmin)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_str(xa_be_wasm_verify_bin(bad_ftrail)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_str(xa_be_wasm_verify_bin(bad_ltype)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (cap_cmp < cap_def),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_is_str(sh_rej),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (al_string_find(sh_rej, "shadow slots exceeding target cap", int64_t{0}) >= int64_t{0}),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(sh_ok),
                                                            [&]() -> AlVal {
                                                              return al_and(al_eq(al_at_c<0>(irv_bad), al_sym("err")), [&]() -> AlVal { return extra_ok; });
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
  if (al_truthy(ok)) {
    (void)(al_print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback"));
    return int64_t{0};
  } else {
    (void)(al_print(al_cat("[FAIL] xa-be-wasm-verify-bin self-test failed: ", al_format_sexp(al_list(
      al_sym("v"),
      xa_be_wasm_verify_bin(valid),
      al_sym("dmin"),
      xa_be_wasm_verify_bin(bad_dmin),
      al_sym("sleb"),
      xa_be_wasm_verify_bin(bad_sleb5),
      al_sym("ft"),
      xa_be_wasm_verify_bin(bad_ftrail),
      al_sym("lt"),
      xa_be_wasm_verify_bin(bad_ltype),
      al_sym("pr"),
      al_head(pr_sh),
      al_sym("rej"),
      sh_rej,
      al_sym("ok"),
      sh_ok,
      al_sym("irv"),
      irv_bad,
      al_sym("extra"),
      extra_ok
    )))));
    return int64_t{1};
  }
}

/// Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`.
[[nodiscard]] AlVal xa_be_wasm_adj_peers(auto u, auto xs, auto s) {
  if (al_is_null(xs)) {
    return s;
  } else if (al_equal(al_head(xs), u)) {
    return xa_be_wasm_adj_peers(u, al_tail(xs), s);
  } else {
    return xa_be_wasm_adj_peers(u, al_tail(xs), al_put(s, al_head(xs), true));
  }
}

/// Record pairwise interference among every `val` name in one safepoint `across` set `xs`.
[[nodiscard]] AlVal xa_be_wasm_adj_set(auto rem, auto xs, auto adj) {
  if (al_is_null(rem)) {
    return adj;
  } else {
    const auto u = al_head(rem);
    const auto cur = [&]() -> AlVal {
      const auto v = al_get(adj, u);
      if (al_is_null(v)) {
        return AlMap{};
      } else {
        return v;
      }
    }();
    return xa_be_wasm_adj_set(al_tail(rem), xs, al_put(adj, u, xa_be_wasm_adj_peers(u, xs, cur)));
  }
}

/// Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets.
[[nodiscard]] AlVal xa_be_wasm_build_adj(auto keys, auto across, auto adj) {
  if (al_is_null(keys)) {
    return adj;
  } else {
    const auto xs = al_get(across, al_head(keys));
    return xa_be_wasm_build_adj(al_tail(keys), across, xa_be_wasm_adj_set(xs, xs, adj));
  }
}

/// Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`.
[[nodiscard]] AlVal xa_be_wasm_used_colors(auto nbrs, auto m, auto used) {
  if (al_is_null(nbrs)) {
    return used;
  } else {
    const auto c = al_get(m, al_head(nbrs));
    return xa_be_wasm_used_colors(
      al_tail(nbrs),
      m,
      al_if(al_is_null(c), [&]() { return used; }, [&]() { return al_put(used, c, true); })
    );
  }
}

/// Find the smallest non-negative shadow slot index absent from `used`.
[[nodiscard]] AlVal xa_be_wasm_first_free_color(auto c, auto used) {
  if (al_is_null(al_get(used, c))) {
    return c;
  } else {
    return xa_be_wasm_first_free_color(al_fx_add(c, int64_t{1}), used);
  }
}

/// Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`.
[[nodiscard]] AlVal xa_be_wasm_color_loop(auto names, auto adj, auto m, auto base, auto k) {
  if (al_is_null(names)) {
    return al_cons(m, k);
  } else if (!(al_is_null(al_get(m, al_head(names))))) {
    return xa_be_wasm_color_loop(al_tail(names), adj, m, base, k);
  } else {
    const auto u = al_head(names);
    const auto nbrs = [&]() -> AlVal {
      const auto v = al_get(adj, u);
      if (al_is_null(v)) {
        return nullptr;
      } else {
        return al_map_keys(v);
      }
    }();
    const auto used = xa_be_wasm_used_colors(nbrs, m, AlMap{});
    const auto c = xa_be_wasm_first_free_color(base, used);
    const auto k1 = al_if((c >= k), [&]() { return al_fx_add(c, int64_t{1}); }, [&]() { return k; });
    return xa_be_wasm_color_loop(al_tail(names), adj, al_put(m, u, c), base, k1);
  }
}

/// Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`.
[[nodiscard]] AlVal xa_be_wasm_ssync_owners(auto xs, auto slots, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto sl = al_get(slots, al_head(xs));
    return xa_be_wasm_ssync_owners(
      al_tail(xs),
      slots,
      al_if(al_is_null(sl), [&]() { return m; }, [&]() { return al_put(m, sl, al_head(xs)); })
    );
  }
}

/// Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`.
[[nodiscard]] AlVal xa_be_wasm_ssync_kill_clob(auto ks, auto s, auto slots, auto owners) {
  if (al_is_null(ks)) {
    return s;
  } else {
    const auto u = al_head(ks);
    const auto sl = al_get(slots, u);
    const auto ow = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_get(owners, sl); });
    return xa_be_wasm_ssync_kill_clob(
      al_tail(ks),
      al_if(((!al_is_null(ow)) && (!(al_equal(ow, u)))), [&]() { return al_del(s, u); }, [&]() { return s; }),
      slots,
      owners
    );
  }
}

/// CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
/// same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
// effects: !io
[[nodiscard]] AlVal xa_be_wasm_slot_compact_selftest_cli() {
  const auto seq_ac = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput(int64_t{1}, al_list("v0"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput(int64_t{2}, al_list("v1"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_mput(int64_t{3}, al_list("v2"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_mput(int64_t{4}, al_list("v3"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_mput(int64_t{5}, al_list("v4"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_mput(int64_t{6}, al_list("v5"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_mput(int64_t{7}, al_list("v6"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_mput(int64_t{8}, al_list("v7"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_mput(int64_t{9}, al_list("v8"), _x_th_9);
    return xa_be_wasm_mput(int64_t{10}, al_list("v9"), _x_th_10);
  }();
  const auto r_seq = xa_be_wasm_assign_slots(al_map_keys(seq_ac), seq_ac, AlMap{}, int64_t{0});
  const auto sim_ac = al_put(al_put(AlMap{}, int64_t{1}, al_list("a", "b", "c", "d")), int64_t{2}, al_list("b", "e"));
  const auto r_sim = xa_be_wasm_assign_slots(al_map_keys(sim_ac), sim_ac, AlMap{}, int64_t{0});
  const auto sl_sim = al_head(r_sim);
  const auto sl_sh = al_put(al_put(al_put(AlMap{}, "v0", int64_t{0}), "v1", int64_t{0}), "v2", int64_t{1});
  const auto s_init = al_put(al_put(AlMap{}, "v0", true), "v2", true);
  const auto ac_sp = al_put(AlMap{}, int64_t{5}, al_list("v1"));
  const auto fake_call = xa_air_mk_inst(
    nullptr,
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), "rt_b_cons")),
    nullptr,
    nullptr,
    nullptr
  );
  const auto fake_alloc = xa_air_mk_inst(
    nullptr,
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), int64_t{16})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto s_after_call = xa_be_wasm_ssync_step(fake_call, int64_t{5}, s_init, ac_sp, sl_sh);
  const auto s_after_alloc = xa_be_wasm_ssync_step(fake_alloc, int64_t{5}, s_init, ac_sp, sl_sh);
  const auto hi_512 = xa_be_wasm_shadow_hi(al_put(AlMap{}, "wo", al_put(AlMap{}, "stack-kib", int64_t{512})));
  const auto hi_2048 = xa_be_wasm_shadow_hi(al_put(AlMap{}, "wo", al_put(AlMap{}, "stack-kib", int64_t{2048})));
  const auto obj = "0000000000000000000000000000000000000000000000000000000000000000";
  const auto e_v2 = xa_xif_abi_entry_mk(
    "k10",
    "m1",
    "raw-f64-v2",
    al_list(
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64")
    ),
    al_list(al_sym("f64")),
    nullptr,
    "x86_64-linux",
    "o2",
    obj
  );
  const auto e_mv = xa_xif_abi_entry_mk(
    "pair2",
    "m1",
    "raw-mv",
    al_list(al_sym("i64"), al_sym("i64")),
    al_list(al_sym("i64"), al_sym("i64")),
    nullptr,
    "aarch64-linux",
    "o2",
    obj
  );
  const auto e_bad = xa_xif_abi_entry_mk(
    "badk",
    "m1",
    "bogus-abi",
    al_list(al_sym("val")),
    al_list(al_sym("val")),
    nullptr,
    "x86_64-linux",
    "o2",
    obj
  );
  const auto e_bad_mv = xa_xif_abi_entry_mk(
    "badmv",
    "m1",
    "raw-mv",
    al_list(al_sym("i64")),
    al_list(al_sym("i64")),
    nullptr,
    "aarch64-linux",
    "o2",
    obj
  );
  const auto e_bad_v2 = xa_xif_abi_entry_mk(
    "badv2",
    "m1",
    "raw-f64-v2",
    al_list(al_sym("val"), al_sym("val")),
    al_list(al_sym("val")),
    nullptr,
    "x86_64-linux",
    "o2",
    obj
  );
  const auto ok = al_and(
    (al_tail(r_seq) == int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        (al_tail(r_sim) == int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            (!(al_get(sl_sim, "a") == al_get(sl_sim, "b"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_get(sl_sim, "b") == al_get(sl_sim, "e"))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_get(s_after_call, "v0")),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_is_null(al_get(s_after_call, "v1")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_is_null(al_get(s_after_call, "v2")))),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_null(al_get(s_after_alloc, "v0")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(al_get(s_after_alloc, "v1")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_is_null(al_get(s_after_alloc, "v2")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (hi_512 == al_fx_add(xa_be_wasm_shadow_lo(), al_fx_mul(int64_t{512}, int64_t{1024}))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (hi_2048 == al_fx_add(xa_be_wasm_shadow_lo(), al_fx_mul(int64_t{2048}, int64_t{1024}))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_xif_abi_entry_valid_p(e_v2),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_xif_abi_entry_valid_p(e_mv),
                                                        [&]() -> AlVal {
                                                          return ((!al_truthy(xa_xif_abi_entry_valid_p(e_bad))) &&
                                                            (!al_truthy(xa_xif_abi_entry_valid_p(e_bad_mv))) &&
                                                            (!al_truthy(xa_xif_abi_entry_valid_p(e_bad_v2))));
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
  if (al_truthy(ok)) {
    (void)(al_print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv"));
    return int64_t{0};
  } else {
    (void)(al_print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed"));
    return int64_t{1};
  }
}

