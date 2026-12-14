// [Alien pure view (cpp) | 84 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }

[[nodiscard]] AlVal xca_wrap64(auto u);
[[nodiscard]] AlVal xca_ubfx(auto a, int64_t w);
[[nodiscard]] AlVal xca_sext(auto a, int64_t immr, int64_t imms);
[[nodiscard]] AlVal xca_vshift_k(auto op, auto a, int64_t k);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_ccmp(XaiCfgMap c, auto st, auto ins, auto a, auto b, bool same, bool fs);
[[nodiscard]] int64_t xca_nzcv_decide(std::string cc, int64_t nz);
[[nodiscard]] std::tuple<AlVal, AlVal> xca_ld_pair(XaiCfgMap c, auto st, int64_t idx, int64_t k1, int64_t k2, int64_t b, int64_t off, int64_t w);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_op(XaiCfgMap c, auto st, auto ins, int64_t idx);
[[nodiscard]] bool xca_nop_p(auto op);
[[nodiscard]] bool xca_alu_op_p(auto op);
[[nodiscard]] bool xca_addi_op_p(auto op);
[[nodiscard]] bool xca_mul_op_p(auto op);
[[nodiscard]] bool xca_cmp_op_p(auto op);
[[nodiscard]] bool xca_mem_op_p(auto op);
[[nodiscard]] bool xca_simd_op_p(auto op);
[[nodiscard]] XctAmap xca_entry_pub_loop(int64_t k, XctAmap m);

/// True when r is an encodable AArch64 register index in 0..31.
[[nodiscard]] bool xca_reg_ok_p(auto r) {
  return (al_truthy(fixnump(r)) && (r >= int64_t{0}) && (r <= int64_t{31}));
}

/// True when k is a fixnum in [lo, hi].
[[nodiscard]] bool xca_imm_ok_p(auto k, int64_t lo, int64_t hi) {
  return (al_truthy(fixnump(k)) && (k >= lo) && (k <= hi));
}

/// Value of operand register r where 31 encodes xzr.
[[nodiscard]] AlVal xca_rz(auto st, int64_t r) {
  if (r == int64_t{31}) {
    return xct_const(int64_t{0});
  } else {
    return xcb_reg(st, r);
  }
}

/// Write register r (31 = xzr, discarded) with a value number.
[[nodiscard]] AlVal xca_wz(auto st, int64_t r, auto av, auto vn) {
  if (r == int64_t{31}) {
    return st;
  } else {
    return xcb_set_vn(st, r, av, vn);
  }
}

/// Current sp offset relative to the entry sp, or nil when untracked.
[[nodiscard]] AlVal xca_sp(auto st) {
  return xct_so(xcb_reg(st, int64_t{31}));
}

/// Key of vector register n.
[[nodiscard]] int64_t xca_v(int64_t n) {
  return al_fx_add(int64_t{32}, n);
}

/// Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it).
[[nodiscard]] AlVal xca_tc_av() {
  return xct_with_po(
    xct_mk(
      nullptr,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      al_put(AlMap{}, "tcb", true),
      nullptr
    ),
    int64_t{0}
  );
}

/// Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer.
[[nodiscard]] AlVal xca_tc_off(auto b, int64_t disp) {
  const auto rs = xct_rs(b);
  if ((!al_is_null(rs)) &&
    al_has(rs, "tcb") &&
    (xav_list_len(al_map_keys(rs)) == int64_t{1}) &&
    al_is_int(xct_po(b)) &&
    al_is_null(xct_so(b))) {
    return xcb_fx_add(xct_po(b), disp);
  } else {
    return nullptr;
  }
}

/// Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al").
[[nodiscard]] std::string xca_cc(std::string cc) {
  if (al_equal(cc, "eq")) {
    return "e";
  } else if (al_equal(cc, "cs") || al_equal(cc, "hs")) {
    return "ae";
  } else if (al_equal(cc, "cc") || al_equal(cc, "lo")) {
    return "b";
  } else if (al_equal(cc, "mi")) {
    return "s";
  } else if (al_equal(cc, "pl")) {
    return "ns";
  } else if (al_equal(cc, "vs")) {
    return "o";
  } else if (al_equal(cc, "vc")) {
    return "no";
  } else if (al_equal(cc, "hi")) {
    return "a";
  } else if (al_equal(cc, "ls")) {
    return "be";
  } else if (al_equal(cc, "lt")) {
    return "l";
  } else if (al_equal(cc, "gt")) {
    return "g";
  } else {
    return cc;
  }
}

/// Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent.
[[nodiscard]] int64_t xca_decide(std::string cc, auto src) {
  const auto k = xca_cc(cc);
  if (al_equal(k, "al") || al_equal(k, "nv")) {
    return int64_t{1};
  } else if (al_is_pair(src) && al_equal(al_head(src), "nzcv")) {
    return xca_nzcv_decide(cc, al_nth(int64_t{1}, src));
  } else {
    return xcb_decide(k, src);
  }
}

/// Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided).
[[nodiscard]] AlVal xca_logic_src(auto r) {
  if (al_truthy(xct_known_p(r)) && (xct_ko(r) == int64_t{0})) {
    return al_list("zf", int64_t{1});
  } else if (!(xct_ko(r) == int64_t{0})) {
    return al_list("zf", int64_t{0});
  } else {
    return nullptr;
  }
}

/// Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms.
[[nodiscard]] int64_t xca_bm_esize(int64_t n, int64_t imms) {
  if (n == int64_t{1}) {
    return int64_t{64};
  } else if ((imms & int64_t{32}) == int64_t{0}) {
    return int64_t{32};
  } else if ((imms & int64_t{16}) == int64_t{0}) {
    return int64_t{16};
  } else if ((imms & int64_t{8}) == int64_t{0}) {
    return int64_t{8};
  } else if ((imms & int64_t{4}) == int64_t{0}) {
    return int64_t{4};
  } else {
    return int64_t{2};
  }
}

/// Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R.
[[nodiscard]] bool xca_bm_bit(int64_t n, int64_t immr, int64_t imms, int64_t i) {
  const auto e = xca_bm_esize(n, imms);
  const auto m = al_fx_sub(e, int64_t{1});
  const auto j = (i & m);
  return ((al_fx_add(j, (immr & m)) & m) <= (imms & m));
}

/// Low-16-bit pattern of the logical immediate from bit i (accumulated into acc).
[[nodiscard]] int64_t xca_bm_lo(int64_t n, int64_t immr, int64_t imms, int64_t i, int64_t acc) {
  if (i >= int64_t{16}) {
    return acc;
  } else {
    return xca_bm_lo(
      n,
      immr,
      imms,
      al_fx_add(i, int64_t{1}),
      al_if(xca_bm_bit(n, immr, imms, i), [&]() { return (acc | al_shl(int64_t{1}, i)); }, [&]() { return acc; })
    );
  }
}

/// True when any bit i..hi of the logical immediate is set.
[[nodiscard]] bool xca_bm_any(int64_t n, int64_t immr, int64_t imms, int64_t i, int64_t hi) {
  if (i > hi) {
    return false;
  } else if (xca_bm_bit(n, immr, imms, i)) {
    return true;
  } else {
    return xca_bm_any(n, immr, imms, al_fx_add(i, int64_t{1}), hi);
  }
}

/// Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
/// 60..63 agree, nn when bit 63 is clear.
[[nodiscard]] AlVal xca_bm_av(int64_t n, int64_t immr, int64_t imms) {
  const auto lo = xca_bm_lo(n, immr, imms, int64_t{0}, int64_t{0});
  const auto hz = (!(xca_bm_any(n, immr, imms, int64_t{16}, int64_t{63})));
  const auto top = xca_bm_bit(n, immr, imms, int64_t{63});
  const auto fx = al_or(
    hz,
    [&]() -> AlVal {
      return (al_eq(top, xca_bm_bit(n, immr, imms, int64_t{62})) &&
        al_eq(top, xca_bm_bit(n, immr, imms, int64_t{61})) &&
        al_eq(top, xca_bm_bit(n, immr, imms, int64_t{60})));
    }
  );
  const auto v = xct_mk(nullptr, (lo ^ int64_t{65535}), lo, hz, fx, nullptr, nullptr);
  if (al_truthy(hz) || (!(xca_bm_bit(n, immr, imms, int64_t{63})))) {
    return xct_with_nn(v);
  } else {
    return v;
  }
}

/// 2^(16*hw) for a wide-move halfword index.
[[nodiscard]] int64_t xca_pow16(int64_t hw) {
  if (hw == int64_t{0}) {
    return int64_t{1};
  } else if (hw == int64_t{1}) {
    return int64_t{65536};
  } else if (hw == int64_t{2}) {
    return int64_t{4294967296LL};
  } else {
    return int64_t{281474976710656LL};
  }
}

/// movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
/// the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
/// is clear.
[[nodiscard]] AlVal xca_movk_top(auto old, int64_t imm) {
  const auto r = xct_mk(
    xct_s(old),
    xct_kz(old),
    xct_ko(old),
    nullptr,
    ((imm <= int64_t{4095}) || (imm >= int64_t{61440})),
    nullptr,
    nullptr
  );
  if (imm <= int64_t{32767}) {
    return xct_with_nn(r);
  } else {
    return r;
  }
}

/// Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
/// that value is a fixnum, else only its low 16 bits lo.
[[nodiscard]] AlVal xca_wide_av(auto u, int64_t lo) {
  const auto w = xca_wrap64(u);
  if (al_truthy(xct_fix_p(w))) {
    return xct_const(w);
  } else {
    return xct_mk(nullptr, (lo ^ int64_t{65535}), lo, nullptr, nullptr, nullptr, nullptr);
  }
}

/// The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)).
[[nodiscard]] AlVal xca_wrap64(auto u) {
  const auto m = al_mod(u, al_big_int("18446744073709551616"));
  if (m >= al_big_int("9223372036854775808")) {
    return (m - al_big_int("18446744073709551616"));
  } else {
    return m;
  }
}

/// Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
/// lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
[[nodiscard]] AlVal xca_keep_rs(auto r, auto a) {
  const auto rs = xct_mem_rs(a);
  if (al_is_null(rs)) {
    return r;
  } else {
    return xct_with_po(xct_with_rs(r, rs, nullptr), nullptr);
  }
}

/// movz / movn / movk rd, imm, lsl #16*hw.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_movw(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto imm = al_nth(int64_t{2}, ins);
  const auto hw = al_nth(int64_t{3}, ins);
  if (!((xav_list_len(ins) == int64_t{4}) &&
    xca_reg_ok_p(d) &&
    xca_imm_ok_p(imm, int64_t{0}, int64_t{65535}) &&
    xca_imm_ok_p(hw, int64_t{0}, int64_t{3}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 register or wide-move operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto u = (imm * xca_pow16(hw));
    const auto old = xca_rz(st, d);
    const auto r = [&]() -> AlVal {
      if (al_eq(op, al_sym("movz"))) {
        return xca_wide_av(
          u,
          al_if((hw == int64_t{0}), [&]() { return imm; }, [&]() { return int64_t{0}; })
        );
      } else if (al_eq(op, al_sym("movn"))) {
        return xca_wide_av(
          (int64_t{-1} - u),
          al_if((hw == int64_t{0}), [&]() { return (imm ^ int64_t{65535}); }, [&]() { return int64_t{65535}; })
        );
      } else if ((hw == int64_t{0}) && al_truthy(xct_hz(old))) {
        return xca_keep_rs(xct_const(imm), old);
      } else if (hw == int64_t{0}) {
        return xca_keep_rs(
          xct_mk(xct_s(old), (imm ^ int64_t{65535}), imm, nullptr, nullptr, nullptr, nullptr),
          old
        );
      } else if (al_truthy(xct_known_p(old))) {
        return xca_keep_rs(xca_wide_av((xct_ko(old) + u), xct_ko(old)), old);
      } else if (hw == int64_t{3}) {
        return xca_keep_rs(xca_movk_top(old, imm), old);
      } else {
        return xca_keep_rs(
          xct_mk(xct_s(old), xct_kz(old), xct_ko(old), nullptr, nullptr, nullptr, nullptr),
          old
        );
      }
    }();
    return std::make_tuple(c, xca_wz(st, d, r, xcb_fresh(idx)), int64_t{0}, nullptr);
  }
}

/// Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
/// shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
[[nodiscard]] AlVal xca_shift_av(auto av, std::string kind, int64_t k) {
  if (k == int64_t{0}) {
    return av;
  } else if (al_truthy(xct_known_p(av)) &&
    al_equal(kind, "lsl") &&
    (al_fx_add(k, int64_t{16}) < int64_t{60})) {
    return xct_with_rs(xct_const(al_shl(xct_ko(av), k)), xct_mem_rs(av), nullptr);
  } else if (al_truthy(xct_known_p(av)) && (!(al_equal(kind, "lsl")))) {
    return xct_with_rs(xct_const(al_shr(xct_ko(av), k)), xct_mem_rs(av), nullptr);
  } else if (al_equal(kind, "lsl")) {
    return xct_shl_k(av, k);
  } else if (al_equal(kind, "lsr")) {
    return xct_with_nn(xct_shr_k(av, k, nullptr));
  } else {
    return xct_shr_k(av, k, true);
  }
}

/// Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form.
[[nodiscard]] AlVal xca_sh_kind(auto op) {
  const auto s = al_str(op);
  if (al_truthy(xav_str_ends_with_p(s, "-lsl"))) {
    return "lsl";
  } else if (al_truthy(xav_str_ends_with_p(s, "-lsr"))) {
    return "lsr";
  } else if (al_truthy(xav_str_ends_with_p(s, "-asr"))) {
    return "asr";
  } else {
    return nullptr;
  }
}

/// Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b.
[[nodiscard]] AlVal xca_alu2(std::string fam, auto a, auto b) {
  if (al_equal(fam, "add")) {
    return xct_addsub(a, b, nullptr);
  } else if (al_equal(fam, "sub")) {
    return xct_addsub(a, b, true);
  } else if (al_equal(fam, "and")) {
    return xct_and(a, b);
  } else if (al_equal(fam, "bic")) {
    return xct_and(a, xct_not(b));
  } else if (al_equal(fam, "orr")) {
    return xct_or(a, b);
  } else if (al_equal(fam, "orn")) {
    return xct_or(a, xct_not(b));
  } else {
    return xct_xor(a, b);
  }
}

/// Operation family of a register ALU mnemonic.
[[nodiscard]] std::string xca_alu_fam(auto op) {
  const auto s = al_str(op);
  if (al_truthy(xav_str_starts_with_p(s, "adds"))) {
    return "add";
  } else if (al_truthy(xav_str_starts_with_p(s, "add"))) {
    return "add";
  } else if (al_truthy(xav_str_starts_with_p(s, "subs"))) {
    return "sub";
  } else if (al_truthy(xav_str_starts_with_p(s, "sub"))) {
    return "sub";
  } else if (al_truthy(xav_str_starts_with_p(s, "and"))) {
    return "and";
  } else if (al_truthy(xav_str_starts_with_p(s, "bic"))) {
    return "bic";
  } else if (al_truthy(xav_str_starts_with_p(s, "orr"))) {
    return "orr";
  } else if (al_truthy(xav_str_starts_with_p(s, "orn"))) {
    return "orn";
  } else {
    return "eor";
  }
}

/// Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
/// x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_alu(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto unary = (al_eq(op, al_sym("mvn-r")) || al_eq(op, al_sym("neg-r")));
  const auto ext = (al_eq(op, al_sym("add-ext")) || al_eq(op, al_sym("sub-ext")));
  const auto n = al_if(al_truthy(unary), [&]() { return int64_t{31}; }, [&]() { return al_nth(int64_t{2}, ins); });
  const auto m = al_if(al_truthy(unary), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); });
  const auto kind = xca_sh_kind(op);
  const auto ok = al_and(
    (xav_list_len(ins) == [&]() -> AlVal {
      if (al_truthy(unary)) {
        return int64_t{3};
      } else if (!al_is_null(kind)) {
        return int64_t{5};
      } else {
        return int64_t{4};
      }
    }()),
    [&]() -> AlVal {
      return al_and(
        xca_reg_ok_p(d),
        [&]() -> AlVal {
          return al_and(
            xca_reg_ok_p(n),
            [&]() -> AlVal {
              return al_and(
                xca_reg_ok_p(m),
                [&]() -> AlVal {
                  return (al_is_null(kind) || xca_imm_ok_p(al_nth(int64_t{4}, ins), int64_t{0}, int64_t{63}));
                }
              );
            }
          );
        }
      );
    }
  );
  if (!al_truthy(ok)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 register or shift operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto fam = [&]() -> AlVal {
      if (al_eq(op, al_sym("mvn-r"))) {
        return "orn";
      } else if (al_eq(op, al_sym("neg-r"))) {
        return "sub";
      } else {
        return xca_alu_fam(op);
      }
    }();
    const auto a = al_if(al_truthy(ext), [&]() { return xcb_reg(st, n); }, [&]() { return xca_rz(st, n); });
    const auto b = al_if(al_is_null(kind), [&]() { return xca_rz(st, m); }, [&]() { return xca_shift_av(xca_rz(st, m), kind, al_nth(int64_t{4}, ins)); });
    const auto same = (al_is_null(kind) &&
      (!al_truthy(ext)) &&
      (!al_truthy(unary)) &&
      (n == m) &&
      (!(n == int64_t{31})) &&
      (al_equal(fam, "sub") || al_equal(fam, "eor")));
    const auto r = al_if(al_truthy(same), [&]() { return xct_const(int64_t{0}); }, [&]() { return xca_alu2(fam, a, b); });
    const auto st1 = al_if((al_truthy(ext) && (d == int64_t{31})), [&]() { return xcb_set(st, int64_t{31}, r); }, [&]() { return xca_wz(st, d, r, xcb_fresh(idx)); });
    if (al_eq(op, al_sym("subs-r"))) {
      const auto va0 = al_if(((n == int64_t{31}) || (d == n)), [&]() { return nullptr; }, [&]() { return xcb_vn(st, n); });
      const auto need_vn = ((!(n == int64_t{31})) && (!(d == n)) && al_is_null(va0));
      const auto va = al_if(al_truthy(need_vn), [&]() { return al_cat("n", al_str(idx)); }, [&]() { return va0; });
      const auto st2 = al_if(al_truthy(need_vn), [&]() { return xcb_set_vn(st1, n, a, va); }, [&]() { return st1; });
      return std::make_tuple(c, xcb_set_flags_xk(
        st2,
        al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
        xcb_cmp_src(a, b, same),
        al_if(al_is_null(va), [&]() { return nullptr; }, [&]() { return al_cons(va, xcb_bnd(b)); }),
        xcb_small_k(b)
      ), int64_t{0}, nullptr);
    } else if (al_eq(op, al_sym("adds-r"))) {
      return std::make_tuple(c, xcb_set_flags(
        st1,
        al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); }),
        xcb_arith_src(r)
      ), int64_t{0}, nullptr);
    } else {
      return std::make_tuple(c, st1, int64_t{0}, nullptr);
    }
  }
}

/// Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
/// and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_addi(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto s = al_str(op);
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto imm = al_nth(int64_t{3}, ins);
  if (!((xav_list_len(ins) == int64_t{4}) &&
    xca_reg_ok_p(d) &&
    xca_reg_ok_p(rn) &&
    xca_imm_ok_p(imm, int64_t{0}, int64_t{4095}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register or imm12 out of AArch64 0..4095 range in ", s, " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto fl = (al_eq(op, al_sym("adds-i")) ||
      al_eq(op, al_sym("adds-i12")) ||
      al_eq(op, al_sym("subs-i")) ||
      al_eq(op, al_sym("subs-i12")));
    const auto sub_p = xav_str_starts_with_p(s, "sub");
    const auto k0 = al_if(al_truthy(xav_str_ends_with_p(s, "12")), [&]() { return al_fx_mul(imm, int64_t{4096}); }, [&]() { return imm; });
    const auto k = al_if(al_truthy(sub_p), [&]() { return al_fx_sub(int64_t{0}, k0); }, [&]() { return k0; });
    const auto a = xcb_reg(st, rn);
    const auto b = xct_const(k0);
    const auto iv = al_get(c, "iv");
    const auto nx = al_if((al_fx_add(idx, int64_t{1}) < al_len(iv)), [&]() { return al_at(iv, al_fx_add(idx, int64_t{1})); }, [&]() { return nullptr; });
    const auto defer_al = al_and(
      xav_str_ends_with_p(s, "12"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(nx),
          [&]() -> AlVal {
            return al_and(
              (xav_list_len(nx) == int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    al_and(sub_p, [&]() -> AlVal { return al_eq(al_head(nx), al_sym("sub-i")); }),
                    [&]() -> AlVal {
                      return ((!al_truthy(sub_p)) && al_eq(al_head(nx), al_sym("add-i")));
                    }
                  ),
                  [&]() -> AlVal {
                    return (al_equal(al_nth(int64_t{1}, nx), d) && al_equal(al_nth(int64_t{2}, nx), d));
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto [c2, alv] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(fl) || (d == int64_t{31}) || al_truthy(defer_al)) {
        return std::make_tuple(c, nullptr);
      } else {
        return xcb_try_alloca_mat(c, a, k);
      }
    }();
    if (!al_is_null(alv)) {
      return std::make_tuple(c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), int64_t{0}, nullptr);
    } else {
      const auto r = xcb_so_imm(xct_addsub(a, b, sub_p), a, k);
      if ((!al_truthy(fl)) &&
        (d == int64_t{31}) &&
        (!al_is_null(xct_so(a))) &&
        al_is_null(xct_so(r))) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": sp arithmetic offset overflow (fail closed)")), st, int64_t{3}, nullptr);
      } else {
        const auto st1 = [&]() -> AlVal {
          if (al_truthy(fl)) {
            return xca_wz(st, d, r, xcb_fresh(idx));
          } else if (d == int64_t{31}) {
            return xcb_set(st, int64_t{31}, r);
          } else {
            return xcb_off_vn(
              xcb_set_vn(st, d, r, xcb_fresh(idx)),
              al_if((rn == int64_t{31}), [&]() { return nullptr; }, [&]() { return xcb_vn(st, rn); }),
              k,
              idx
            );
          }
        }();
        if (al_truthy(fl)) {
          const auto va0 = al_if(((rn == int64_t{31}) || (d == rn)), [&]() { return nullptr; }, [&]() { return xcb_vn(st, rn); });
          const auto need_vn = al_and(
            sub_p,
            [&]() -> AlVal {
              return ((!(rn == int64_t{31})) && (!(d == rn)) && al_is_null(va0));
            }
          );
          const auto va = al_if(al_truthy(need_vn), [&]() { return al_cat("n", al_str(idx)); }, [&]() { return va0; });
          const auto st2 = al_if(al_truthy(need_vn), [&]() { return xcb_set_vn(st1, rn, a, va); }, [&]() { return st1; });
          return std::make_tuple(c, xcb_set_flags_xk(
            st2,
            xct_s(a),
            al_if(al_truthy(sub_p), [&]() { return xcb_cmp_src(a, b, nullptr); }, [&]() { return xcb_arith_src(r); }),
            al_if((al_truthy(sub_p) && (!al_is_null(va))), [&]() { return al_cons(va, xcb_bnd(b)); }, [&]() { return nullptr; }),
            al_if(al_truthy(sub_p), [&]() { return xcb_small_k(b); }, [&]() { return nullptr; })
          ), int64_t{0}, nullptr);
        } else {
          return std::make_tuple(c, st1, int64_t{0}, nullptr);
        }
      }
    }
  }
}

/// Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
/// write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_bm(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto s = al_str(op);
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto immr = al_nth(int64_t{3}, ins);
  const auto imms = al_nth(int64_t{4}, ins);
  if (!((xav_list_len(ins) == int64_t{5}) &&
    xca_reg_ok_p(d) &&
    xca_reg_ok_p(rn) &&
    xca_imm_ok_p(immr, int64_t{0}, int64_t{63}) &&
    xca_imm_ok_p(imms, int64_t{0}, int64_t{63}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 logical bitmask operand in ", s, " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto n = (al_truthy(xav_str_ends_with_p(s, "0")) ? int64_t{0} : int64_t{1});
    const auto mask = xca_bm_av(n, immr, imms);
    const auto a = xca_rz(st, rn);
    const auto r = [&]() -> AlVal {
      if (al_truthy(xav_str_starts_with_p(s, "and"))) {
        return xct_and(a, mask);
      } else if (al_truthy(xav_str_starts_with_p(s, "orr"))) {
        return xct_or(a, mask);
      } else {
        return xct_xor(a, mask);
      }
    }();
    return std::make_tuple(c, al_if((d == int64_t{31}), [&]() { return xcb_set(st, int64_t{31}, xct_with_rs(r, xct_rs(r), nullptr)); }, [&]() { return xcb_set_vn(st, d, r, xcb_fresh(idx)); }), int64_t{0}, nullptr);
  }
}

/// ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
/// non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
/// shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_bfm(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto sg = al_eq(al_head(ins), al_sym("sbfm"));
  const auto d = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  const auto immr = al_nth(int64_t{3}, ins);
  const auto imms = al_nth(int64_t{4}, ins);
  if (!((xav_list_len(ins) == int64_t{5}) &&
    xca_reg_ok_p(d) &&
    xca_reg_ok_p(s) &&
    xca_imm_ok_p(immr, int64_t{0}, int64_t{63}) &&
    xca_imm_ok_p(imms, int64_t{0}, int64_t{63}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 bitfield operand in ", al_str(al_head(ins)), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto a = xca_rz(st, s);
    const auto vn0 = al_if((s == int64_t{31}), [&]() { return nullptr; }, [&]() { return xcb_vn(st, s); });
    const auto lsl_k = al_if(((!al_truthy(sg)) && (imms < int64_t{63}) && (al_fx_add(imms, int64_t{1}) == immr)), [&]() { return al_fx_sub(int64_t{64}, immr); }, [&]() { return int64_t{-1}; });
    const auto mint = al_and(
      (lsl_k == int64_t{3}),
      [&]() -> AlVal {
        return al_and(
          al_is_null(vn0),
          [&]() -> AlVal {
            return al_and(
              (!(s == int64_t{31})),
              [&]() -> AlVal {
                return al_and(
                  (!(d == int64_t{31})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(d == s)),
                      [&]() -> AlVal {
                        return al_and(
                          xct_nn(a),
                          [&]() -> AlVal {
                            return al_and(
                              xct_fx(a),
                              [&]() -> AlVal {
                                return al_and((!al_truthy(xct_s(a))), [&]() -> AlVal { return xct_scalar_p(a); });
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
    const auto vn = al_if(al_truthy(mint), [&]() { return al_cat("s", al_str(idx)); }, [&]() { return vn0; });
    const auto st0 = al_if(al_truthy(mint), [&]() { return xcb_set_vn(st, s, a, vn); }, [&]() { return st; });
    const auto orig = al_if((al_truthy(sg) && (imms == int64_t{63}) && (immr == int64_t{3}) && (!al_is_null(vn))), [&]() { return al_get(al_at_c<3>(st0), al_cat("h", al_str(vn))); }, [&]() { return nullptr; });
    const auto nvn = al_if(al_is_null(orig), [&]() { return xcb_fresh(idx); }, [&]() { return orig; });
    const auto r = [&]() -> AlVal {
      if ((imms == int64_t{63}) && al_truthy(sg)) {
        return xct_shr_k(a, immr, true);
      } else if (imms == int64_t{63}) {
        return xca_shift_av(a, "lsr", immr);
      } else if (lsl_k >= int64_t{0}) {
        return xct_shl_k(a, lsl_k);
      } else if (al_truthy(sg)) {
        return xca_sext(a, immr, imms);
      } else if (imms >= immr) {
        return xca_ubfx(xca_shift_av(a, "lsr", immr), al_fx_add(al_fx_sub(imms, immr), int64_t{1}));
      } else {
        return xct_shl_k(xca_ubfx(a, al_fx_add(imms, int64_t{1})), al_fx_sub(int64_t{64}, immr));
      }
    }();
    const auto st1 = xca_wz(st0, d, r, nvn);
    return std::make_tuple(c, [&]() -> AlVal {
      if ((lsl_k == int64_t{3}) &&
        al_truthy(xct_fx(a)) &&
        (!al_is_null(vn)) &&
        (!(d == int64_t{31}))) {
        return xcb_set_sh3(st1, nvn, vn);
      } else {
        return st1;
      }
    }(), int64_t{0}, nullptr);
  }
}

/// Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
/// loses its offset (xct-mem-rs).
[[nodiscard]] AlVal xca_ubfx(auto a, int64_t w) {
  const auto r = [&]() -> AlVal {
    if (w <= int64_t{16}) {
      return xct_and(a, xct_const(al_fx_sub(al_shl(int64_t{1}, w), int64_t{1})));
    } else {
      return xct_mk(
        xct_s(a),
        xct_kz(a),
        xct_ko(a),
        nullptr,
        (w <= int64_t{60}),
        xct_mem_rs(a),
        nullptr
      );
    }
  }();
  return xct_with_nn(r);
}

/// Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
/// than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
[[nodiscard]] AlVal xca_sext(auto a, int64_t immr, int64_t imms) {
  const auto w = al_fx_add(al_fx_sub(imms, immr), int64_t{1});
  const auto fx = ((imms >= immr) && (w <= int64_t{61}));
  if (immr == int64_t{0}) {
    const auto m = al_if((w >= int64_t{16}), [&]() { return int64_t{65535}; }, [&]() { return al_fx_sub(al_shl(int64_t{1}, w), int64_t{1}); });
    return xca_keep_rs(
      xct_mk(xct_s(a), (xct_kz(a) & m), (xct_ko(a) & m), nullptr, fx, nullptr, nullptr),
      a
    );
  } else {
    return xca_keep_rs(xct_mk(xct_s(a), int64_t{0}, int64_t{0}, nullptr, fx, nullptr, nullptr), a);
  }
}

/// Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_bits(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  const auto rot = (al_eq(op, al_sym("ror-i32")) || al_eq(op, al_sym("ror-i64")));
  const auto lim = (al_eq(op, al_sym("ror-i32")) ? int64_t{31} : int64_t{63});
  if (!(xca_reg_ok_p(d) &&
    xca_reg_ok_p(s) &&
    al_truthy([&]() -> AlVal {
      if (al_truthy(rot)) {
        return ((xav_list_len(ins) == int64_t{4}) &&
          xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, lim));
      } else {
        return (xav_list_len(ins) == int64_t{3});
      }
    }()))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 register or rotate operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto a = xca_rz(st, s);
    const auto r = [&]() -> AlVal {
      if (al_eq(op, al_sym("clz"))) {
        return xct_mk(xct_s(a), int64_t{65408}, int64_t{0}, true, true, nullptr, nullptr);
      } else if (al_eq(op, al_sym("ror-i32")) || al_eq(op, al_sym("rev32"))) {
        return xct_zext(xct_data(al_list(a)), int64_t{32});
      } else {
        return xct_data(al_list(a));
      }
    }();
    return std::make_tuple(c, xca_wz(st, d, r, xcb_fresh(idx)), int64_t{0}, nullptr);
  }
}

/// Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow.
[[nodiscard]] AlVal xca_mul_fix_tag(auto st, int64_t rn, auto a, int64_t rm, auto b) {
  const auto vn = al_if((rn == int64_t{31}), [&]() { return nullptr; }, [&]() { return xcb_vn(st, rn); });
  const auto vm = al_if((rm == int64_t{31}), [&]() { return nullptr; }, [&]() { return xcb_vn(st, rm); });
  if ((!al_is_null(vn)) && al_truthy(xct_fix_mul_no_ovf_p(a, b))) {
    return al_list(vn, xct_ko(b));
  } else if ((!al_is_null(vm)) && al_truthy(xct_fix_mul_no_ovf_p(b, a))) {
    return al_list(vm, xct_ko(a));
  } else {
    return nullptr;
  }
}

/// Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
/// shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_mul(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto rn = al_nth(int64_t{2}, ins);
  const auto rm = al_nth(int64_t{3}, ins);
  const auto m4 = (al_eq(op, al_sym("madd")) || al_eq(op, al_sym("msub")));
  if (!(xca_reg_ok_p(d) &&
    xca_reg_ok_p(rn) &&
    xca_reg_ok_p(rm) &&
    al_truthy(al_if(al_truthy(m4), [&]() { return ((xav_list_len(ins) == int64_t{5}) && xca_reg_ok_p(al_nth(int64_t{4}, ins))); }, [&]() { return (xav_list_len(ins) == int64_t{4}); })))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 register operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto a = xca_rz(st, rn);
    const auto b = xca_rz(st, rm);
    const auto acc = al_if(al_truthy(m4), [&]() { return xca_rz(st, al_nth(int64_t{4}, ins)); }, [&]() { return nullptr; });
    const auto div = (al_eq(op, al_sym("sdiv")) || al_eq(op, al_sym("udiv")) || al_eq(op, al_sym("udiv32")));
    const auto vsh = (al_eq(op, al_sym("lslv")) ||
      al_eq(op, al_sym("lsrv")) ||
      al_eq(op, al_sym("asrv")) ||
      al_eq(op, al_sym("rorv")) ||
      al_eq(op, al_sym("rorv32")));
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(div) && (al_truthy(xct_s(a)) || al_truthy(xct_s(b)))) {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": secret operand to variable-latency ", al_str(op))
        );
      } else if (al_truthy(vsh) && al_truthy(xct_s(b))) {
        return xct_viol(c, al_cat(xcb_where(c, idx), ": secret variable shift count in ", al_str(op)));
      } else {
        return c;
      }
    }();
    const auto ftag = al_if((al_eq(op, al_sym("mul")) || al_eq(op, al_sym("smulh"))), [&]() { return xca_mul_fix_tag(st, rn, a, rm, b); }, [&]() { return nullptr; });
    const auto r = [&]() -> AlVal {
      if (al_eq(op, al_sym("mul"))) {
        if (al_truthy(xct_known_p(b)) && (xct_ko(b) == int64_t{8})) {
          return xct_shl_k(a, int64_t{3});
        } else if (al_truthy(xct_known_p(a)) && (xct_ko(a) == int64_t{8})) {
          return xct_shl_k(b, int64_t{3});
        } else {
          return xct_mul(a, b);
        }
      } else if (al_eq(op, al_sym("madd"))) {
        return xct_addsub(acc, xct_mul(a, b), nullptr);
      } else if (al_eq(op, al_sym("msub"))) {
        return xct_addsub(acc, xct_mul(a, b), true);
      } else if (al_truthy(vsh) && al_truthy(xct_known_p(b))) {
        return xca_vshift_k(
          op,
          a,
          (xct_ko(b) & (al_eq(op, al_sym("rorv32")) ? int64_t{31} : int64_t{63}))
        );
      } else if (al_eq(op, al_sym("asrv")) && al_truthy(xct_fx(a))) {
        return al_put(xct_data(al_list(a, b)), int64_t{4}, true);
      } else if (al_eq(op, al_sym("udiv32")) ||
        al_eq(op, al_sym("rorv32")) ||
        al_truthy(xav_str_starts_with_p(al_str(op), "crc32c"))) {
        return xct_zext(xct_data(al_list(a, b)), int64_t{32});
      } else {
        return xct_data(al_list(a, b));
      }
    }();
    const auto nvn = xcb_fresh(idx);
    const auto st1 = xca_wz(st, d, r, nvn);
    const auto st2 = [&]() -> AlVal {
      if ((!al_is_null(ftag)) && (!(d == int64_t{31}))) {
        return std::vector<AlVal>{
          al_at_c<0>(st1),
          al_at_c<1>(st1),
          al_at_c<2>(st1),
          al_put(al_at_c<3>(st1), al_cat((al_eq(op, al_sym("smulh")) ? "mh" : "ml"), al_str(nvn)), ftag),
        };
      } else {
        return st1;
      }
    }();
    return std::make_tuple(c1, st2, int64_t{0}, nullptr);
  }
}

/// A variable shift whose count is a known constant k.
[[nodiscard]] AlVal xca_vshift_k(auto op, auto a, int64_t k) {
  if (al_eq(op, al_sym("lslv"))) {
    return xca_shift_av(a, "lsl", k);
  } else if (al_eq(op, al_sym("lsrv"))) {
    return xca_shift_av(a, "lsr", k);
  } else if (al_eq(op, al_sym("asrv"))) {
    return xca_shift_av(a, "asr", k);
  } else if (al_eq(op, al_sym("rorv32"))) {
    return xct_zext(xct_data(al_list(a)), int64_t{32});
  } else {
    return xct_data(al_list(a));
  }
}

/// Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_mov(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  if (!((xav_list_len(ins) == int64_t{3}) && xca_reg_ok_p(d) && xca_reg_ok_p(s))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 register operand in mov-rr (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (d == int64_t{31}) {
    return std::make_tuple(c, xcb_set(st, int64_t{31}, xcb_reg(st, s)), int64_t{0}, nullptr);
  } else if ((s == int64_t{27}) && al_truthy(xct_hp_reg_p(xcb_reg(st, int64_t{27})))) {
    const auto [c2, st2] = xcb_hp_copy(c, st, d, int64_t{27}, idx);
    return std::make_tuple(c2, st2, int64_t{0}, nullptr);
  } else {
    const auto v = xcb_reg(st, s);
    const auto vn0 = xcb_vn(st, s);
    const auto mint = al_and(
      al_is_null(vn0),
      [&]() -> AlVal {
        return al_and(
          (!(d == s)),
          [&]() -> AlVal {
            return al_and(
              (!(s == int64_t{31})),
              [&]() -> AlVal {
                return al_and(
                  (!al_truthy(xct_hp_reg_p(v))),
                  [&]() -> AlVal {
                    return al_and((!al_truthy(xct_s(v))), [&]() -> AlVal { return xct_scalar_p(v); });
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto vn = al_if(al_truthy(mint), [&]() { return xcb_fresh(idx); }, [&]() { return vn0; });
    const auto st0 = al_if(al_truthy(mint), [&]() { return xcb_set_vn(st, s, v, vn); }, [&]() { return st; });
    return std::make_tuple(c, xcb_set_vn(st0, d, v, vn), int64_t{0}, nullptr);
  }
}

/// Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix.
[[nodiscard]] std::optional<std::string> xca_cmp_op_err(auto op, std::vector<AlVal> ins) {
  const auto al = xav_list_len(ins);
  const auto n = al_nth(int64_t{1}, ins);
  const auto kind = xca_sh_kind(op);
  if (!xca_reg_ok_p(n)) {
    return "invalid AArch64 register in compare (fail closed)";
  } else if (al_eq(op, al_sym("cmp-i")) ||
    al_eq(op, al_sym("cmp-i12")) ||
    al_eq(op, al_sym("cmn-i")) ||
    al_eq(op, al_sym("cmn-i12"))) {
    if ((al == int64_t{3}) && xca_imm_ok_p(al_nth(int64_t{2}, ins), int64_t{0}, int64_t{4095})) {
      return std::nullopt;
    } else {
      return "compare immediate out of AArch64 0..4095 range (fail closed)";
    }
  } else if (al_eq(op, al_sym("ccmp-i"))) {
    if ((al == int64_t{5}) &&
      xca_imm_ok_p(al_nth(int64_t{2}, ins), int64_t{0}, int64_t{31}) &&
      xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, int64_t{15}) &&
      al_is_str(al_nth(int64_t{4}, ins))) {
      return std::nullopt;
    } else {
      return "invalid AArch64 ccmp-i operand (fail closed)";
    }
  } else if (al_eq(op, al_sym("tst-bm")) || al_eq(op, al_sym("tst-bm0"))) {
    if ((al == int64_t{4}) &&
      xca_imm_ok_p(al_nth(int64_t{2}, ins), int64_t{0}, int64_t{63}) &&
      xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, int64_t{63})) {
      return std::nullopt;
    } else {
      return "invalid AArch64 tst-bm operand (fail closed)";
    }
  } else if (!al_is_null(kind)) {
    if ((al == int64_t{4}) &&
      xca_reg_ok_p(al_nth(int64_t{2}, ins)) &&
      xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, int64_t{63})) {
      return std::nullopt;
    } else {
      return "invalid AArch64 shifted compare operand (fail closed)";
    }
  } else if (!((al == int64_t{3}) && xca_reg_ok_p(al_nth(int64_t{2}, ins)))) {
    return "invalid AArch64 register in compare (fail closed)";
  } else {
    return std::nullopt;
  }
}

/// cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
/// == x of a fixnum range check is decided through the block-local identity map.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_cmp(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto cerr = xca_cmp_op_err(op, al_narrow<std::vector<AlVal>>(ins));
  if (!al_is_null(cerr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", cerr)), st, int64_t{3}, nullptr);
  } else {
    const auto s = al_str(op);
    const auto imm_p = (al_eq(op, al_sym("cmp-i")) ||
      al_eq(op, al_sym("cmp-i12")) ||
      al_eq(op, al_sym("cmn-i")) ||
      al_eq(op, al_sym("cmn-i12")) ||
      al_eq(op, al_sym("ccmp-i")));
    const auto bm_p = (al_eq(op, al_sym("tst-bm")) || al_eq(op, al_sym("tst-bm0")));
    const auto n = al_nth(int64_t{1}, ins);
    const auto sp_n = al_and(
      al_or(imm_p, [&]() -> AlVal { return al_eq(op, al_sym("cmp-sp")); }),
      [&]() -> AlVal {
        return (!(al_eq(op, al_sym("ccmp-i"))));
      }
    );
    const auto a = al_if(al_truthy(sp_n), [&]() { return xcb_reg(st, n); }, [&]() { return xca_rz(st, n); });
    const auto kind = [&]() -> AlVal {
      if (al_eq(op, al_sym("cmp-r-asr63"))) {
        return "asr";
      } else {
        return xca_sh_kind(op);
      }
    }();
    const auto k = [&]() -> AlVal {
      if (al_eq(op, al_sym("cmp-r-asr63"))) {
        return int64_t{63};
      } else if (al_is_null(kind)) {
        return int64_t{0};
      } else {
        return al_nth(int64_t{3}, ins);
      }
    }();
    const auto b = [&]() -> AlVal {
      if (al_truthy(xav_str_ends_with_p(s, "12"))) {
        return xct_const(al_fx_mul(al_nth(int64_t{2}, ins), int64_t{4096}));
      } else if (al_truthy(imm_p)) {
        return xct_const(al_nth(int64_t{2}, ins));
      } else if (al_truthy(bm_p)) {
        return xca_bm_av(
          (al_eq(op, al_sym("tst-bm0")) ? int64_t{0} : int64_t{1}),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      } else {
        return xca_shift_av(
          xca_rz(st, al_nth(int64_t{2}, ins)),
          (al_is_null(kind) ? al_str("lsl") : al_str(kind)),
          k
        );
      }
    }();
    const auto va = al_if(((n == int64_t{31}) && (!al_truthy(sp_n))), [&]() { return nullptr; }, [&]() { return xcb_vn(st, n); });
    const auto vm = al_if((al_truthy(imm_p) || al_truthy(bm_p) || (al_nth(int64_t{2}, ins) == int64_t{31})), [&]() { return nullptr; }, [&]() { return xcb_vn(st, al_nth(int64_t{2}, ins)); });
    const auto sh3 = (al_equal(kind, "asr") &&
      (k == int64_t{3}) &&
      (!al_is_null(vm)) &&
      (!al_is_null(va)) &&
      al_equal(al_get(al_at_c<3>(st), al_cat("h", al_str(vm))), va));
    const auto mh = al_if((al_eq(op, al_sym("cmp-r-asr63")) && (!al_is_null(va))), [&]() { return al_get(al_at_c<3>(st), al_cat("mh", al_str(va))); }, [&]() { return nullptr; });
    const auto ml = al_if((al_eq(op, al_sym("cmp-r-asr63")) && (!al_is_null(vm))), [&]() { return al_get(al_at_c<3>(st), al_cat("ml", al_str(vm))); }, [&]() { return nullptr; });
    const auto movf = ((!al_is_null(mh)) && al_equal(mh, ml));
    const auto same = al_or(
      sh3,
      [&]() -> AlVal {
        return al_or(
          movf,
          [&]() -> AlVal {
            return (((!al_truthy(imm_p)) &&
                (!al_truthy(bm_p)) &&
                al_is_null(kind) &&
                (n == al_nth(int64_t{2}, ins)) &&
                (!(n == int64_t{31}))) ||
              (al_is_null(kind) && (!al_is_null(va)) && al_equal(va, vm)));
          }
        );
      }
    );
    const auto fs = al_or(xct_s(a), [&]() -> AlVal { return xct_s(b); });
    if (al_eq(op, al_sym("ccmp-i"))) {
      return xca_step_ccmp(c, st, ins, a, b, al_truthy(same), al_truthy(fs));
    } else if (al_eq(op, al_sym("cmn-i")) || al_eq(op, al_sym("cmn-i12"))) {
      return std::make_tuple(c, xcb_set_flags(st, fs, xcb_arith_src(xct_addsub(a, b, nullptr))), int64_t{0}, nullptr);
    } else if (al_truthy(xav_str_starts_with_p(s, "tst"))) {
      return std::make_tuple(c, xcb_set_flags(
        st,
        fs,
        xca_logic_src(al_if(al_truthy(same), [&]() { return a; }, [&]() { return xct_and(a, b); }))
      ), int64_t{0}, nullptr);
    } else {
      const auto need_vn = (al_is_null(va) && (!(n == int64_t{31})));
      const auto va1 = al_if(al_truthy(need_vn), [&]() { return xcb_fresh(idx); }, [&]() { return va; });
      const auto st1 = al_if(al_truthy(need_vn), [&]() { return xcb_set_vn(st, n, a, va1); }, [&]() { return st; });
      return std::make_tuple(c, xcb_set_flags_xk(
        st1,
        fs,
        xcb_cmp_src(a, b, same),
        al_if(al_is_null(va1), [&]() { return nullptr; }, [&]() { return al_cons(va1, xcb_bnd(b)); }),
        xcb_small_k(b)
      ), int64_t{0}, nullptr);
    }
  }
}

/// ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
/// imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_ccmp(XaiCfgMap c, auto st, auto ins, auto a, auto b, bool same, bool fs) {
  const auto fl = xcb_flags(st);
  const auto dec = xca_decide(al_nth(int64_t{4}, ins), al_at_c<1>(fl));
  if (dec == int64_t{1}) {
    return std::make_tuple(c, xcb_set_flags(st, fs, xcb_cmp_src(a, b, same)), int64_t{0}, nullptr);
  } else if (dec == int64_t{0}) {
    return std::make_tuple(c, xcb_set_flags(st, nullptr, al_list("nzcv", al_nth(int64_t{3}, ins))), int64_t{0}, nullptr);
  } else {
    return std::make_tuple(c, xcb_set_flags(st, al_or(fs, [&]() -> AlVal { return al_at_c<0>(fl); }), nullptr), int64_t{0}, nullptr);
  }
}

/// Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
/// cc is not a condition name.
[[nodiscard]] int64_t xca_nzcv_decide(std::string cc, int64_t nz) {
  const auto n = ((nz & int64_t{8}) == int64_t{8});
  const auto z = ((nz & int64_t{4}) == int64_t{4});
  const auto cf = ((nz & int64_t{2}) == int64_t{2});
  const auto v = ((nz & int64_t{1}) == int64_t{1});
  const auto r = [&]() -> AlVal {
    if (al_equal(cc, "eq")) {
      return z;
    } else if (al_equal(cc, "ne")) {
      return (!al_truthy(z));
    } else if (al_equal(cc, "cs") || al_equal(cc, "hs")) {
      return cf;
    } else if (al_equal(cc, "cc") || al_equal(cc, "lo")) {
      return (!al_truthy(cf));
    } else if (al_equal(cc, "mi")) {
      return n;
    } else if (al_equal(cc, "pl")) {
      return (!al_truthy(n));
    } else if (al_equal(cc, "vs")) {
      return v;
    } else if (al_equal(cc, "vc")) {
      return (!al_truthy(v));
    } else if (al_equal(cc, "hi")) {
      return al_and(cf, [&]() -> AlVal { return (!al_truthy(z)); });
    } else if (al_equal(cc, "ls")) {
      return al_or((!al_truthy(cf)), [&]() -> AlVal { return z; });
    } else if (al_equal(cc, "ge")) {
      return al_eq(n, v);
    } else if (al_equal(cc, "lt")) {
      return (!(al_eq(n, v)));
    } else if (al_equal(cc, "gt")) {
      return ((!al_truthy(z)) && al_eq(n, v));
    } else if (al_equal(cc, "le")) {
      return al_or(z, [&]() -> AlVal { return (!(al_eq(n, v))); });
    } else if (al_equal(cc, "al") || al_equal(cc, "nv")) {
      return true;
    } else {
      return al_sym("unk");
    }
  }();
  if (al_eq(r, al_sym("unk"))) {
    return int64_t{-1};
  } else if (al_truthy(r)) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_csel(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto cset_p = al_eq(op, al_sym("cset"));
  const auto cc = al_if(al_truthy(cset_p), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{4}, ins); });
  const auto ok = al_and(
    xca_reg_ok_p(d),
    [&]() -> AlVal {
      return al_and(
        al_is_str(cc),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_truthy(cset_p)) {
              return (xav_list_len(ins) == int64_t{3});
            } else {
              return ((xav_list_len(ins) == int64_t{5}) &&
                xca_reg_ok_p(al_nth(int64_t{2}, ins)) &&
                xca_reg_ok_p(al_nth(int64_t{3}, ins)));
            }
          }();
        }
      );
    }
  );
  if (!al_truthy(ok)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 select operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto fl = xcb_flags(st);
    const auto fs = al_at_c<0>(fl);
    const auto dec = xca_decide(cc, al_at_c<1>(fl));
    const auto a = al_if(al_truthy(cset_p), [&]() { return xct_const(int64_t{1}); }, [&]() { return xca_rz(st, al_nth(int64_t{2}, ins)); });
    const auto m = al_if(al_truthy(cset_p), [&]() { return xct_const(int64_t{0}); }, [&]() { return xca_rz(st, al_nth(int64_t{3}, ins)); });
    const auto b = [&]() -> AlVal {
      if (al_eq(op, al_sym("csinc"))) {
        return xct_addsub(m, xct_const(int64_t{1}), nullptr);
      } else if (al_eq(op, al_sym("csinv"))) {
        return xct_not(m);
      } else if (al_eq(op, al_sym("csneg"))) {
        return xct_addsub(xct_const(int64_t{0}), m, true);
      } else {
        return m;
      }
    }();
    const auto r = [&]() -> AlVal {
      if (dec == int64_t{1}) {
        return a;
      } else if (dec == int64_t{0}) {
        return b;
      } else if (al_truthy(cset_p)) {
        return xct_mk(fs, int64_t{65534}, int64_t{0}, true, true, nullptr, nullptr);
      } else {
        const auto j = xct_join(a, b);
        return xct_with_s(j, al_or(xct_s(j), [&]() -> AlVal { return fs; }));
      }
    }();
    return std::make_tuple(c, xca_wz(st, d, r, xcb_fresh(idx)), int64_t{0}, nullptr);
  }
}

/// Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil.
[[nodiscard]] AlVal xca_mem_shape(auto op) {
  const auto s = al_str(op);
  if (al_truthy(xav_str_ends_with_p(s, "sw-x")) || al_truthy(xav_str_ends_with_p(s, "sw-rx"))) {
    return al_list(int64_t{4}, true, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "sh-x")) || al_truthy(xav_str_ends_with_p(s, "sh-rx"))) {
    return al_list(int64_t{2}, true, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "sb-x")) || al_truthy(xav_str_ends_with_p(s, "sb-rx"))) {
    return al_list(int64_t{1}, true, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "-x")) || al_truthy(xav_str_ends_with_p(s, "-rx"))) {
    return al_list(int64_t{8}, nullptr, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "-w")) || al_truthy(xav_str_ends_with_p(s, "-rw"))) {
    return al_list(int64_t{4}, nullptr, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "-h")) || al_truthy(xav_str_ends_with_p(s, "-rh"))) {
    return al_list(int64_t{2}, nullptr, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "-b")) || al_truthy(xav_str_ends_with_p(s, "-rb"))) {
    return al_list(int64_t{1}, nullptr, nullptr);
  } else if (al_truthy(xav_str_ends_with_p(s, "-d")) || al_truthy(xav_str_ends_with_p(s, "-rd"))) {
    return al_list(int64_t{8}, nullptr, true);
  } else if (al_truthy(xav_str_ends_with_p(s, "-s")) || al_truthy(xav_str_ends_with_p(s, "-rs"))) {
    return al_list(int64_t{4}, nullptr, true);
  } else if (al_truthy(xav_str_ends_with_p(s, "-q")) || al_truthy(xav_str_ends_with_p(s, "-rq"))) {
    return al_list(int64_t{16}, nullptr, true);
  } else {
    return nullptr;
  }
}

/// Register key of transfer register rt for a GPR (31 = xzr) or vector access.
[[nodiscard]] int64_t xca_rt_key(int64_t rt, bool vec_p) {
  if (vec_p) {
    return xca_v(rt);
  } else {
    return rt;
  }
}

/// Value stored from transfer register rt.
[[nodiscard]] AlVal xca_st_val(auto st, int64_t rt, bool vec_p) {
  if (vec_p) {
    return xcb_reg(st, xca_v(rt));
  } else {
    return xca_rz(st, rt);
  }
}

/// Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
/// accesses to the TCB map.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_ld(XaiCfgMap c, auto st, int64_t idx, int64_t dst, int64_t b, int64_t ix, int64_t sc, int64_t disp, int64_t w, bool signed_p, std::string vn) {
  const auto tco = al_if((ix < int64_t{0}), [&]() { return xca_tc_off(xcb_reg(st, b), disp); }, [&]() { return nullptr; });
  if (!al_is_null(tco)) {
    const auto [c1, v] = xcb_tc_load_w(c, st, tco, w, signed_p, xcb_where(c, idx));
    return std::make_tuple(xcb_addr_check(c1, st, b, ix, idx), al_if((dst == int64_t{31}), [&]() { return st; }, [&]() { return xcb_set_vn(st, dst, v, vn); }), int64_t{0}, nullptr);
  } else {
    const auto [c2, av] = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
    return std::make_tuple(c2, [&]() -> AlVal {
      if (dst == int64_t{31}) {
        return st;
      } else if (dst < int64_t{31}) {
        return xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, vn);
      } else {
        return xcb_set_vn(st, dst, av, vn);
      }
    }(), int64_t{0}, nullptr);
  }
}

/// An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
/// (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
/// stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
[[nodiscard]] AlVal xca_tc_region_join(XaiCfgMap c, auto v) {
  const auto r = al_get(al_get(c, "store"), "tcb");
  if (al_truthy(al_get(c, "unkst")) ||
    ((!al_is_null(r)) &&
      (!(al_is_null(al_or(al_at_c<0>(r), [&]() -> AlVal { return al_at_c<1>(r); })))))) {
    return xct_join(v, xct_mk(true, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, nullptr));
  } else {
    return v;
  }
}

/// True when base value b may point into the thread control block.
[[nodiscard]] bool xca_tc_p(auto b) {
  const auto rs = xct_rs(b);
  return ((!al_is_null(rs)) && al_has(rs, "tcb"));
}

/// Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
/// (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
/// secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
/// value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
/// as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
/// and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_st(XaiCfgMap c, auto st, int64_t idx, int64_t b, int64_t ix, int64_t sc, int64_t disp, int64_t w, auto v) {
  const auto base = xcb_reg(st, b);
  const auto tco = al_if((ix < int64_t{0}), [&]() { return xca_tc_off(base, disp); }, [&]() { return nullptr; });
  const auto tc_p = al_or(
    xca_tc_p(base),
    [&]() -> AlVal {
      return ((ix >= int64_t{0}) && xca_tc_p(xcb_reg(st, ix)));
    }
  );
  const auto c1 = al_if(al_truthy(tc_p), [&]() { return xcb_tc_store_check(c, tco, w, v, xcb_where(c, idx)); }, [&]() { return c; });
  if (!al_is_null(tco)) {
    const auto c2 = xcb_addr_check(c1, st, b, ix, idx);
    return std::make_tuple(xcb_tc_gs_store(c2, tco, w, v), xcb_tc_store_path(st, tco, w, v), int64_t{0}, nullptr);
  } else {
    const auto [c2, st2] = xcb_store_sc(c1, st, b, ix, sc, disp, w, v, idx);
    return std::make_tuple(c2, al_if(al_truthy(tc_p), [&]() { return xcb_drop_tc(st2); }, [&]() { return st2; }), int64_t{0}, nullptr);
  }
}

/// True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*).
[[nodiscard]] bool xca_reg_mem_p(std::string s) {
  return (al_truthy(xav_str_ends_with_p(s, "-rx")) ||
    al_truthy(xav_str_ends_with_p(s, "-rw")) ||
    al_truthy(xav_str_ends_with_p(s, "-rh")) ||
    al_truthy(xav_str_ends_with_p(s, "-rb")) ||
    al_truthy(xav_str_ends_with_p(s, "-rd")) ||
    al_truthy(xav_str_ends_with_p(s, "-rs")) ||
    al_truthy(xav_str_ends_with_p(s, "-rq")));
}

/// Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix.
[[nodiscard]] std::optional<std::string> xca_mem_op_err(std::string s, int64_t w, std::vector<AlVal> ins) {
  const auto al = xav_list_len(ins);
  const auto rt = al_nth(int64_t{1}, ins);
  const auto b = al_nth(int64_t{2}, ins);
  const auto reg_p = xca_reg_mem_p(s);
  const auto acq = al_or(
    xav_str_starts_with_p(s, "ldar"),
    [&]() -> AlVal {
      return xav_str_starts_with_p(s, "stlr");
    }
  );
  const auto unsc = al_or(
    xav_str_starts_with_p(s, "ldur"),
    [&]() -> AlVal {
      return xav_str_starts_with_p(s, "stur");
    }
  );
  if ((!xca_reg_ok_p(rt)) || (!xca_reg_ok_p(b))) {
    return "invalid AArch64 register in memory operand (fail closed)";
  } else if (al_truthy(acq)) {
    if (al == int64_t{3}) {
      return std::nullopt;
    } else {
      return "malformed AArch64 acquire/release memory operand (fail closed)";
    }
  } else if (al_truthy(reg_p)) {
    if ((al == int64_t{5}) &&
      xca_reg_ok_p(al_nth(int64_t{3}, ins)) &&
      xca_imm_ok_p(al_nth(int64_t{4}, ins), int64_t{0}, int64_t{1})) {
      return std::nullopt;
    } else {
      return "invalid AArch64 register-offset memory operand (fail closed)";
    }
  } else if (al_truthy(unsc)) {
    if ((al == int64_t{4}) && xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{-256}, int64_t{255})) {
      return std::nullopt;
    } else {
      return "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)";
    }
  } else if (!((al == int64_t{4}) &&
    xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, al_fx_mul(int64_t{4095}, w)) &&
    (al_mod(al_nth(int64_t{3}, ins), w) == int64_t{0}))) {
    return "scaled memory offset out of AArch64 range or unaligned (fail closed)";
  } else {
    return std::nullopt;
  }
}

/// Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
/// (ldr-r*/str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_mem(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto s = al_str(op);
  const auto sh = xca_mem_shape(op);
  const auto w = al_nth(int64_t{0}, sh);
  const auto merr = xca_mem_op_err(s, w, al_narrow<std::vector<AlVal>>(ins));
  if (!al_is_null(merr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", merr)), xcb_drop_sv(st), int64_t{3}, nullptr);
  } else {
    const auto vec_p = al_nth(int64_t{2}, sh);
    const auto rt = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto reg_p = xca_reg_mem_p(s);
    const auto acq = al_or(
      xav_str_starts_with_p(s, "ldar"),
      [&]() -> AlVal {
        return xav_str_starts_with_p(s, "stlr");
      }
    );
    const auto ix = al_if((al_truthy(reg_p) && (!(al_nth(int64_t{3}, ins) == int64_t{31}))), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return int64_t{-1}; });
    const auto sc = al_if((al_truthy(reg_p) && (ix >= int64_t{0}) && (al_nth(int64_t{4}, ins) == int64_t{1})), [&]() { return w; }, [&]() { return int64_t{1}; });
    const auto disp = [&]() -> AlVal {
      if (al_truthy(reg_p)) {
        return int64_t{0};
      } else if (al_truthy(acq)) {
        return int64_t{0};
      } else {
        return al_nth(int64_t{3}, ins);
      }
    }();
    const auto load_p = xav_str_starts_with_p(s, "ld");
    if (al_truthy(load_p)) {
      const auto jtlbl = [&]() -> AlVal {
        if (al_eq(op, al_sym("ldr-rx")) &&
          (sc == int64_t{8}) &&
          (ix >= int64_t{0}) &&
          (!(rt == int64_t{31}))) {
          return xcb_jtbl_load_lbl(c, st, b, ix);
        } else {
          return nullptr;
        }
      }();
      const auto [c2, st2, ctl, tgt] = xca_ld(
        c,
        st,
        idx,
        xca_rt_key(rt, al_truthy(vec_p)),
        b,
        ix,
        sc,
        disp,
        w,
        al_truthy(al_nth(int64_t{1}, sh)),
        xcb_fresh(idx)
      );
      return std::make_tuple(c2, al_if(al_is_null(jtlbl), [&]() { return st2; }, [&]() { return xcb_mark_jtt(st2, rt, jtlbl); }), ctl, tgt);
    } else {
      return xca_st(c, st, idx, b, ix, sc, disp, w, xca_st_val(st, rt, al_truthy(vec_p)));
    }
  }
}

/// Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_pair(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto s = al_str(op);
  const auto w = [&]() -> AlVal {
    if (al_truthy(xav_str_starts_with_p(s, "ldp-q"))) {
      return int64_t{16};
    } else if (al_truthy(xav_str_starts_with_p(s, "stp-q"))) {
      return int64_t{16};
    } else {
      return int64_t{8};
    }
  }();
  const auto vec_p = al_or(
    xav_str_ends_with_p(s, "-d-off"),
    [&]() -> AlVal {
      return xav_str_ends_with_p(s, "-q-off");
    }
  );
  const auto r1 = al_nth(int64_t{1}, ins);
  const auto r2 = al_nth(int64_t{2}, ins);
  const auto b = al_nth(int64_t{3}, ins);
  const auto imm7 = al_nth(int64_t{4}, ins);
  const auto ldp_p = xav_str_starts_with_p(s, "ldp");
  if (!((xav_list_len(ins) == int64_t{5}) &&
    xca_reg_ok_p(r1) &&
    xca_reg_ok_p(r2) &&
    xca_reg_ok_p(b) &&
    xca_imm_ok_p(imm7, int64_t{-64}, int64_t{63}))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid register or imm7 out of AArch64 -64..63 range in ", s, " (fail closed)")
    ), xcb_drop_sv(st), int64_t{3}, nullptr);
  } else if (al_truthy(ldp_p) && (r1 == r2)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": AArch64 ldp destination registers must differ (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (al_eq(op, al_sym("ldp-post")) && (!(b == int64_t{31})) && ((r1 == b) || (r2 == b))) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": AArch64 ldp-post writeback base cannot alias destination (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto off = al_fx_mul(imm7, w);
    if (al_eq(op, al_sym("stp-pre"))) {
      const auto bv = xcb_reg(st, b);
      const auto nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), nullptr), bv, off);
      if ((!al_is_null(xct_so(bv))) && al_is_null(xct_so(nbv))) {
        return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": stp-pre stack offset overflow (fail closed)")), xcb_drop_sv(st), int64_t{3}, nullptr);
      } else {
        const auto st1 = xcb_set(st, b, nbv);
        const auto [c1, st2, k1, t1] = xca_st(c, st1, idx, b, int64_t{-1}, int64_t{1}, int64_t{0}, int64_t{8}, xca_rz(st, r1));
        return xca_st(c1, st2, idx, b, int64_t{-1}, int64_t{1}, int64_t{8}, int64_t{8}, xca_rz(st, r2));
      }
    } else if (al_eq(op, al_sym("ldp-post"))) {
      const auto [c1, st1] = xca_ld_pair(c, st, idx, r1, r2, b, int64_t{0}, int64_t{8});
      const auto bv = xcb_reg(st1, b);
      const auto nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), nullptr), bv, off);
      if ((!al_is_null(xct_so(bv))) && al_is_null(xct_so(nbv))) {
        return std::make_tuple(xct_viol(
          c1,
          al_cat(xcb_where(c, idx), ": ldp-post stack offset overflow (fail closed)")
        ), xcb_drop_sv(st1), int64_t{3}, nullptr);
      } else {
        return std::make_tuple(c1, xcb_set(st1, b, nbv), int64_t{0}, nullptr);
      }
    } else if (al_truthy(xav_str_starts_with_p(s, "stp"))) {
      const auto [c1, st1, k1, t1] = xca_st(
        c,
        st,
        idx,
        b,
        int64_t{-1},
        int64_t{1},
        off,
        w,
        xca_st_val(st, r1, al_truthy(vec_p))
      );
      return xca_st(
        c1,
        st1,
        idx,
        b,
        int64_t{-1},
        int64_t{1},
        al_fx_add(off, w),
        w,
        xca_st_val(st, r2, al_truthy(vec_p))
      );
    } else {
      const auto [c1, st1] = xca_ld_pair(
        c,
        st,
        idx,
        xca_rt_key(r1, al_truthy(vec_p)),
        xca_rt_key(r2, al_truthy(vec_p)),
        b,
        off,
        w
      );
      return std::make_tuple(c1, st1, int64_t{0}, nullptr);
    }
  }
}

/// Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
/// writes it, with distinct value numbers for the two loaded words: (values c st).
[[nodiscard]] std::tuple<AlVal, AlVal> xca_ld_pair(XaiCfgMap c, auto st, int64_t idx, int64_t k1, int64_t k2, int64_t b, int64_t off, int64_t w) {
  const auto [c1, st1, x1, y1] = xca_ld(c, st, idx, k1, b, int64_t{-1}, int64_t{1}, off, w, false, xcb_fresh(idx));
  const auto [c2, st2, x2, y2] = xca_ld(
    c1,
    st,
    idx,
    k2,
    b,
    int64_t{-1},
    int64_t{1},
    al_fx_add(off, w),
    w,
    false,
    al_cat(xcb_fresh(idx), "p")
  );
  return std::make_tuple(c2, al_if((k1 == int64_t{31}), [&]() { return st2; }, [&]() { return xcb_set_vn(st2, k1, xcb_reg(st1, k1), xcb_vn(st1, k1)); }));
}

/// PC-relative address materialization and literal-pool style global loads/stores.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_adr(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto al = xav_list_len(ins);
  const auto r1 = al_nth(int64_t{1}, ins);
  const auto lbl = al_nth(int64_t{2}, ins);
  const auto ok = [&]() -> AlVal {
    if (al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-ldr-x"))) {
      return ((al == int64_t{3}) && xca_reg_ok_p(r1) && (!al_is_null(lbl)));
    } else if (al_eq(op, al_sym("adr-lbl-add"))) {
      return ((al == int64_t{4}) &&
        xca_reg_ok_p(r1) &&
        (!al_is_null(lbl)) &&
        xca_imm_ok_p(al_nth(int64_t{3}, ins), int64_t{0}, int64_t{7}));
    } else {
      return ((al == int64_t{4}) &&
        xca_reg_ok_p(r1) &&
        xca_reg_ok_p(al_nth(int64_t{2}, ins)) &&
        (!(al_is_null(al_nth(int64_t{3}, ins)))));
    }
  }();
  if (!al_truthy(ok)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto code_p = al_or(xav_a64_local_lbl_p(lbl), [&]() -> AlVal { return (!al_is_str(lbl)); });
    const auto p = al_if(al_truthy(code_p), [&]() { return xct_pub(); }, [&]() { return xct_ptr_av(al_cat("g:", al_str(lbl)), "obj"); });
    if (al_eq(op, al_sym("adr-lbl"))) {
      const auto st1 = xca_wz(st, r1, p, xcb_fresh(idx));
      return std::make_tuple(c, al_if(((!(r1 == int64_t{31})) && al_truthy(xcb_fn_has_jtbl_p(c, lbl))), [&]() { return xcb_mark_jtb(st1, r1, lbl); }, [&]() { return st1; }), int64_t{0}, nullptr);
    } else if (al_eq(op, al_sym("adr-lbl-add"))) {
      return std::make_tuple(c, xca_wz(
        st,
        r1,
        xct_addsub(p, xct_const(al_nth(int64_t{3}, ins)), nullptr),
        xcb_fresh(idx)
      ), int64_t{0}, nullptr);
    } else if (al_eq(op, al_sym("adr-ldr-x"))) {
      return std::make_tuple(c, xca_wz(st, r1, xct_cell_load_av(c, lbl), xcb_fresh(idx)), int64_t{0}, nullptr);
    } else {
      const auto lbl3 = al_nth(int64_t{3}, ins);
      return std::make_tuple(xct_rg_write_loop(
        c,
        al_list(al_cat("g:", al_str(lbl3))),
        nullptr,
        xct_store_taint(c, xca_rz(st, r1)),
        nullptr
      ), xca_wz(
        st,
        al_nth(int64_t{2}, ins),
        xct_ptr_av(al_cat("g:", al_str(lbl3)), "obj"),
        nullptr
      ), int64_t{0}, nullptr);
    }
  }
}

/// Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets).
[[nodiscard]] bool xca_float_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-faddp-d"))) {
    return true;
  } else {
    return false;
  }
}

/// True when arr is an encodable AArch64 NEON arrangement for opcode op.
[[nodiscard]] bool xca_v_arr_p(auto op, auto arr) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-fmls"))) {
    return (al_eq(arr, al_sym("s4")) || al_eq(arr, al_sym("d2")));
  } else if (al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt"))) {
    return (al_eq(arr, al_sym("s2")) || al_eq(arr, al_sym("s4")) || al_eq(arr, al_sym("d2")));
  } else if (al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax"))) {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s2")) ||
      al_eq(arr, al_sym("s4")));
  } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv"))) {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s4")));
  } else if (al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    return (al_eq(arr, al_sym("b8")) || al_eq(arr, al_sym("b16")));
  } else {
    return (al_eq(arr, al_sym("b8")) ||
      al_eq(arr, al_sym("b16")) ||
      al_eq(arr, al_sym("h4")) ||
      al_eq(arr, al_sym("h8")) ||
      al_eq(arr, al_sym("s2")) ||
      al_eq(arr, al_sym("s4")) ||
      al_eq(arr, al_sym("d2")));
  }
}

/// Element bit-width of a NEON arrangement symbol, or 0 if invalid.
[[nodiscard]] int64_t xca_v_ebits(auto arr) {
  const auto xar_case_k = arr;
  if (al_equal(xar_case_k, al_sym("b8")) || al_equal(xar_case_k, al_sym("b16"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("h4")) || al_equal(xar_case_k, al_sym("h8"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("s2")) || al_equal(xar_case_k, al_sym("s4"))) {
    return int64_t{32};
  } else if (al_equal(xar_case_k, al_sym("d2"))) {
    return int64_t{64};
  } else {
    return int64_t{0};
  }
}

/// True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register.
[[nodiscard]] bool xca_v_lane_p(int64_t ebits, auto idx) {
  return xca_imm_ok_p(
    idx,
    int64_t{0},
    [&]() -> AlVal {
      const auto xar_case_k = ebits;
      switch (al_int(xar_case_k)) {
        case int64_t{8}:
        {
          return int64_t{15};
        }
        case int64_t{16}:
        {
          return int64_t{7};
        }
        case int64_t{32}:
        {
          return int64_t{3};
        }
        case int64_t{64}:
        {
          return int64_t{1};
        }
        default: {
          return int64_t{-1};
        }
      }
    }()
  );
}

/// Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op.
[[nodiscard]] std::optional<std::string> xca_simd_op_err(auto op, std::vector<AlVal> ins) {
  const auto al = xav_list_len(ins);
  const auto a1 = al_nth(int64_t{1}, ins);
  const auto a2 = al_nth(int64_t{2}, ins);
  const auto a3 = al_nth(int64_t{3}, ins);
  const auto a4 = al_nth(int64_t{4}, ins);
  const auto ok = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("v-movi0"))) {
      return ((al == int64_t{2}) && xca_reg_ok_p(a1));
    } else if (al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
      return ((al == int64_t{3}) && xca_reg_ok_p(a1) && xca_reg_ok_p(a2));
    } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d"))) {
      return ((al == int64_t{4}) && xca_reg_ok_p(a1) && xca_reg_ok_p(a2) && xca_reg_ok_p(a3));
    } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
      return ((al == int64_t{5}) &&
        xca_reg_ok_p(a1) &&
        xca_reg_ok_p(a2) &&
        xca_reg_ok_p(a3) &&
        xca_reg_ok_p(a4));
    } else if (al_equal(xar_case_k, al_sym("v-eor"))) {
      return al_or(
        ((al == int64_t{4}) && xca_reg_ok_p(a1) && xca_reg_ok_p(a2) && xca_reg_ok_p(a3)),
        [&]() -> AlVal {
          return ((al == int64_t{5}) &&
            xca_v_arr_p(op, a1) &&
            xca_reg_ok_p(a2) &&
            xca_reg_ok_p(a3) &&
            xca_reg_ok_p(a4));
        }
      );
    } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt"))) {
      return ((al == int64_t{5}) &&
        xca_v_arr_p(op, a1) &&
        xca_reg_ok_p(a2) &&
        xca_reg_ok_p(a3) &&
        xca_reg_ok_p(a4));
    } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
      return ((al == int64_t{4}) && xca_v_arr_p(op, a1) && xca_reg_ok_p(a2) && xca_reg_ok_p(a3));
    } else if (al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra"))) {
      return ((al == int64_t{5}) &&
        xca_v_arr_p(op, a1) &&
        xca_reg_ok_p(a2) &&
        xca_reg_ok_p(a3) &&
        xca_imm_ok_p(a4, int64_t{1}, xca_v_ebits(a1)));
    } else if (al_equal(xar_case_k, al_sym("v-dup-elt"))) {
      return ((al == int64_t{5}) &&
        xca_v_arr_p(op, a1) &&
        xca_reg_ok_p(a2) &&
        xca_reg_ok_p(a3) &&
        xca_v_lane_p(xca_v_ebits(a1), a4));
    } else if (al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
      const auto eb = [&]() -> AlVal {
        const auto xar_case_k_2 = op;
        if (al_equal(xar_case_k_2, al_sym("v-umov-b")) || al_equal(xar_case_k_2, al_sym("v-smov-b"))) {
          return int64_t{8};
        } else if (al_equal(xar_case_k_2, al_sym("v-umov-h")) || al_equal(xar_case_k_2, al_sym("v-smov-h"))) {
          return int64_t{16};
        } else if (al_equal(xar_case_k_2, al_sym("v-dup-s")) || al_equal(xar_case_k_2, al_sym("v-umov-s")) || al_equal(xar_case_k_2, al_sym("v-smov-s"))) {
          return int64_t{32};
        } else {
          return int64_t{64};
        }
      }();
      return ((al == int64_t{4}) && xca_reg_ok_p(a1) && xca_reg_ok_p(a2) && xca_v_lane_p(eb, a3));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(ok)) {
    return std::nullopt;
  } else {
    return al_cat("invalid AArch64 FP/SIMD operand in ", al_str(op), " (fail closed)");
  }
}

/// Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
/// inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
[[nodiscard]] std::vector<AlVal> xca_simd_srcs(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-eor"))) {
    if (xav_list_len(ins) == int64_t{4}) {
      return std::vector<AlVal>{xca_v(al_nth(int64_t{2}, ins)), xca_v(al_nth(int64_t{3}, ins))};
    } else {
      return std::vector<AlVal>{xca_v(al_nth(int64_t{3}, ins)), xca_v(al_nth(int64_t{4}, ins))};
    }
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{3}, ins)), xca_v(al_nth(int64_t{4}, ins))};
  } else if (al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    return std::vector<AlVal>{
      xca_v(al_nth(int64_t{2}, ins)),
      xca_v(al_nth(int64_t{3}, ins)),
      xca_v(al_nth(int64_t{4}, ins)),
    };
  } else if (al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{3}, ins))};
  } else if (al_equal(xar_case_k, al_sym("v-usra"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{2}, ins)), xca_v(al_nth(int64_t{3}, ins))};
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return std::vector<AlVal>{al_nth(int64_t{3}, ins)};
  } else if (al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-sdot-s4"))) {
    return std::vector<AlVal>{
      xca_v(al_nth(int64_t{1}, ins)),
      xca_v(al_nth(int64_t{2}, ins)),
      xca_v(al_nth(int64_t{3}, ins)),
    };
  } else if (al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{1}, ins)), xca_v(al_nth(int64_t{2}, ins))};
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{2}, ins)), xca_v(al_nth(int64_t{3}, ins))};
  } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
    return std::vector<AlVal>{
      xca_v(al_nth(int64_t{2}, ins)),
      xca_v(al_nth(int64_t{3}, ins)),
      xca_v(al_nth(int64_t{4}, ins)),
    };
  } else if (al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s"))) {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{1}, ins)), xca_v(al_nth(int64_t{2}, ins))};
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return std::vector<AlVal>{al_nth(int64_t{2}, ins)};
  } else if (al_equal(xar_case_k, al_sym("v-movi0"))) {
    return {};
  } else {
    return std::vector<AlVal>{xca_v(al_nth(int64_t{2}, ins))};
  }
}

/// Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp.
[[nodiscard]] int64_t xca_simd_dst(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("v-eor"))) {
    return xca_v(al_nth(((xav_list_len(ins) == int64_t{4}) ? int64_t{1} : int64_t{2}), ins));
  } else if (al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s"))) {
    return int64_t{-1};
  } else if (al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return al_nth(int64_t{1}, ins);
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    return xca_v(al_nth(int64_t{2}, ins));
  } else {
    return xca_v(al_nth(int64_t{1}, ins));
  }
}

/// FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
/// floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_simd(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto serr = xca_simd_op_err(op, al_narrow<std::vector<AlVal>>(ins));
  if (!al_is_null(serr)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ", serr)), st, int64_t{3}, nullptr);
  } else {
    const auto avs = xav_list_fold(
      [=](std::vector<AlVal> acc, int64_t k) -> std::vector<AlVal> {
        return al_cons(al_if((k < int64_t{32}), [&]() { return xca_rz(st, k); }, [&]() { return xcb_reg(st, k); }), acc);
      },
      nullptr,
      xca_simd_srcs(al_narrow<std::vector<AlVal>>(ins))
    );
    const auto r0 = al_if(al_is_null(avs), [&]() { return xct_const(int64_t{0}); }, [&]() { return xct_data(avs); });
    const auto r = [&]() -> AlVal {
      if (al_eq(op, al_sym("v-mov")) ||
        al_eq(op, al_sym("fmov-dd")) ||
        al_eq(op, al_sym("fmov-dx")) ||
        al_eq(op, al_sym("fmov-xd"))) {
        if (al_is_null(avs)) {
          return r0;
        } else {
          return al_head(avs);
        }
      } else if (al_eq(op, al_sym("fmov-xs")) ||
        al_eq(op, al_sym("v-umov-b")) ||
        al_eq(op, al_sym("v-umov-h")) ||
        al_eq(op, al_sym("v-umov-s"))) {
        return xct_zext(r0, int64_t{32});
      } else {
        return r0;
      }
    }();
    const auto c1 = [&]() -> AlVal {
      if (xca_float_op_p(op) && al_truthy(xct_s(r0))) {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode ", al_str(op))
        );
      } else {
        return c;
      }
    }();
    const auto d = xca_simd_dst(al_narrow<std::vector<AlVal>>(ins));
    if (d < int64_t{0}) {
      return std::make_tuple(c1, xcb_set_flags(st, xct_s(r0), nullptr), int64_t{0}, nullptr);
    } else {
      return std::make_tuple(c1, xca_wz(st, d, r, xcb_fresh(idx)), int64_t{0}, nullptr);
    }
  }
}

/// Argument registers of the AArch64 runtime helper ABI (x0..x7).
[[nodiscard]] std::vector<AlVal> xca_arg_avs(auto st) {
  return std::vector<AlVal>{
    xcb_reg(st, int64_t{0}),
    xcb_reg(st, int64_t{1}),
    xcb_reg(st, int64_t{2}),
    xcb_reg(st, int64_t{3}),
    xcb_reg(st, int64_t{4}),
    xcb_reg(st, int64_t{5}),
    xcb_reg(st, int64_t{6}),
    xcb_reg(st, int64_t{7}),
  };
}

/// State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top.
[[nodiscard]] AlVal xca_clobber(auto st, int64_t k) {
  if (k >= int64_t{64}) {
    return st;
  } else if ((k <= int64_t{17}) || (k == int64_t{30}) || (k >= int64_t{32})) {
    return xca_clobber(xcb_set(st, k, xct_top()), al_fx_add(k, int64_t{1}));
  } else {
    return xca_clobber(st, al_fx_add(k, int64_t{1}));
  }
}

/// Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist).
[[nodiscard]] std::tuple<AlVal, AlVal> xca_rt_call(XaiCfgMap c, auto st, std::string name, int64_t idx) {
  const auto where = xcb_where(c, idx);
  const auto base_args = xca_arg_avs(st);
  const auto site = al_cat(al_get(c, "fn"), "@", al_str(idx));
  const auto [c1, args] = [&]() -> std::tuple<AlVal, AlVal> {
    const auto nex = xcb_rt_extra_arg_n(name, "a64");
    if (nex > int64_t{0}) {
      return xcb_rt_load_extra(c, st, int64_t{0}, nex, where, base_args);
    } else {
      return std::make_tuple(c, base_args);
    }
  }();
  const auto [c2, r, handled] = xct_rt_apply(c1, name, args, site, where);
  if (!al_truthy(handled)) {
    return std::make_tuple(xct_viol(
      c2,
      al_cat(where, ": call to unaudited runtime helper ", name, " (fail closed)")
    ), nullptr);
  } else if (al_is_null(r)) {
    return std::make_tuple(c2, nullptr);
  } else {
    const auto [c3, st3] = xcb_rt_unk_write(c2, xca_clobber(st, int64_t{0}), name, args, where);
    const auto [c4, st4, r4] = xcb_rt_consume(c3, st3, name, args, r, site, where);
    return std::make_tuple(c4, xcb_drop_sv(
      xcb_kill_below_sp(
        xcb_drop_tc_words(
          xcb_set_flags(
            xcb_set(xcb_set(st4, int64_t{0}, r4), int64_t{30}, xct_pub()),
            true,
            nullptr
          )
        ),
        xca_sp(st4)
      )
    ));
  }
}

/// bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_call(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto tgt = al_nth(int64_t{1}, ins);
  const auto sp = xca_sp(st);
  if (al_is_null(sp)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": call with untracked stack pointer")), st, int64_t{3}, nullptr);
  } else if (sp > int64_t{0}) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": call with stack pointer above entry frame (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else if (al_is_str(tgt) && al_has(al_get(c, "mfns"), tgt)) {
    const auto [c2, st2] = xcb_user_call(c, xcb_set(st, int64_t{30}, xct_pub()), tgt, sp, nullptr, idx);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, xcb_set(st2, int64_t{30}, xct_pub()), int64_t{0}, nullptr);
    }
  } else if (al_is_str(tgt) && al_truthy(xcb_rt_target_p(c, tgt))) {
    const auto [c2, st2] = xca_rt_call(c, st, tgt, idx);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    }
  } else if (al_is_str(tgt) &&
    al_truthy(al_get(c, "rt-mode")) &&
    (al_equal(tgt, "getenv") || al_equal(tgt, "getauxval"))) {
    const auto [c2, st2] = xcb_rt_ext_call(c, st, tgt, idx, true);
    if (al_is_null(st2)) {
      return std::make_tuple(c2, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(c2, st2, int64_t{0}, nullptr);
    }
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": call to unknown target ", al_str(tgt), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
/// exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
/// (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
/// secret, or above-entry stack pointer.
[[nodiscard]] AlVal xca_tail(XaiCfgMap c, auto st, std::string tgt, int64_t idx) {
  const auto spv = xcb_reg(st, int64_t{31});
  const auto sp = xct_so(spv);
  const auto mfn_p = al_has(al_get(c, "mfns"), tgt);
  const auto abort_p = xcb_rt_abort_tgt_p(c, tgt);
  if (al_is_null(sp) || al_truthy(xct_s(spv))) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)")
    );
  } else if (sp > int64_t{0}) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)")
    );
  } else if ((!al_truthy(abort_p)) && (!(sp == int64_t{0}))) {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)")
    );
  } else if ((!al_truthy(abort_p)) && al_truthy(xct_s(xca_rz(st, int64_t{30})))) {
    return xct_viol(c, al_cat(xcb_where(c, idx), ": tail transfer on secret link register x30"));
  } else if (al_truthy(mfn_p)) {
    const auto [c2, ex] = xcb_user_call(c, st, tgt, sp, true, idx);
    return xcb_add_exit(c2, ex);
  } else if (al_truthy(xcb_rt_target_p(c, tgt))) {
    const auto [c2, st2] = xca_rt_call(c, st, tgt, idx);
    return xcb_add_exit(c2, st2);
  } else {
    return xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": jump to unknown target ", al_str(tgt), " (fail closed)")
    );
  }
}

/// True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
/// data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
[[nodiscard]] bool xca_pure_tail_p(XaiCfgMap c, int64_t i, int64_t n) {
  const auto iv = al_get(c, "iv");
  const auto ins = al_if((i < al_len(iv)), [&]() { return al_at(iv, i); }, [&]() { return nullptr; });
  const auto al = al_if(al_is_null(ins), [&]() { return int64_t{-1}; }, [&]() { return xav_list_len(ins); });
  const auto op = al_if((al >= int64_t{1}), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (al_is_null(ins) || (al < int64_t{1}) || (n > int64_t{32})) {
    return false;
  } else if (al_eq(op, al_sym("ret"))) {
    return (al == int64_t{1});
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if ((al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) &&
    (al == int64_t{4}) &&
    (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}))) {
    return xca_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if (al_eq(op, al_sym("ldp-off")) &&
    (al == int64_t{5}) &&
    (al_equal(al_nth(int64_t{3}, ins), int64_t{29}) ||
      al_equal(al_nth(int64_t{3}, ins), int64_t{31}))) {
    return xca_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if (al_eq(op, al_sym("str-x")) &&
    (al == int64_t{4}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{28})) {
    return xca_pure_tail_p(c, al_fx_add(i, int64_t{1}), al_fx_add(n, int64_t{1}));
  } else if (al_eq(op, al_sym("b")) &&
    (al == int64_t{2}) &&
    al_truthy(xcb_local_tgt_p(c, al_nth(int64_t{1}, ins)))) {
    return xca_pure_tail_p(
      c,
      al_narrow<int64_t>(al_get(al_get(c, "lmap"), al_nth(int64_t{1}, ins))),
      al_fx_add(n, int64_t{1})
    );
  } else {
    return false;
  }
}

/// Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_cond_out(XaiCfgMap c, auto sts, int64_t idx, int64_t dec, auto tgt) {
  const auto local = xcb_local_tgt_p(c, tgt);
  const auto st = al_head(sts);
  if (dec == int64_t{0}) {
    return std::make_tuple(c, st, int64_t{0}, nullptr);
  } else if (al_truthy(local) && (dec == int64_t{1})) {
    return std::make_tuple(c, al_tail(sts), int64_t{2}, al_get(al_get(c, "lmap"), tgt));
  } else if (al_truthy(local)) {
    return std::make_tuple(xcb_propagate(c, al_get(al_get(c, "lmap"), tgt), al_tail(sts)), st, int64_t{0}, nullptr);
  } else if (al_is_str(tgt)) {
    return std::make_tuple(xca_tail(c, al_tail(sts), al_narrow<std::string>(tgt), idx), st, ((dec == int64_t{1}) ? int64_t{3} : int64_t{0}), nullptr);
  } else {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": branch to unknown label ", al_str(tgt))), st, int64_t{3}, nullptr);
  }
}

/// Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown.
[[nodiscard]] int64_t xca_test_decide(auto op, auto v, int64_t bit) {
  const auto z = [&]() -> AlVal {
    if (al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
      if (al_truthy(xct_known_p(v)) && (xct_ko(v) == int64_t{0})) {
        return int64_t{1};
      } else if (!(xct_ko(v) == int64_t{0})) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    } else if (bit < int64_t{16}) {
      if ((al_shr(xct_kz(v), bit) & int64_t{1}) == int64_t{1}) {
        return int64_t{1};
      } else if ((al_shr(xct_ko(v), bit) & int64_t{1}) == int64_t{1}) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    } else if (al_truthy(xct_hz(v))) {
      return int64_t{1};
    } else {
      return int64_t{-1};
    }
  }();
  if (z < int64_t{0}) {
    return int64_t{-1};
  } else if (al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("tbz"))) {
    return z;
  } else {
    return al_fx_sub(int64_t{1}, z);
  }
}

/// Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
/// is a sink unless the function result is declassified and both successors are pure result-selection tails.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_cond(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto al = xav_list_len(ins);
  const auto bc = al_eq(op, al_sym("bcond"));
  const auto tb = (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz")));
  const auto ok = [&]() -> AlVal {
    if (al_truthy(bc)) {
      return ((al == int64_t{3}) &&
        al_is_str(al_nth(int64_t{1}, ins)) &&
        (!(al_is_null(al_nth(int64_t{2}, ins)))));
    } else if (al_truthy(tb)) {
      return ((al == int64_t{4}) &&
        xca_reg_ok_p(al_nth(int64_t{1}, ins)) &&
        xca_imm_ok_p(al_nth(int64_t{2}, ins), int64_t{0}, int64_t{63}) &&
        (!(al_is_null(al_nth(int64_t{3}, ins)))));
    } else {
      return ((al == int64_t{3}) &&
        xca_reg_ok_p(al_nth(int64_t{1}, ins)) &&
        (!(al_is_null(al_nth(int64_t{2}, ins)))));
    }
  }();
  if (!al_truthy(ok)) {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": invalid AArch64 branch operand in ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  } else {
    const auto fl = xcb_flags(st);
    const auto v = al_if(al_truthy(bc), [&]() { return nullptr; }, [&]() { return xca_rz(st, al_nth(int64_t{1}, ins)); });
    const auto dec = [&]() -> AlVal {
      if (al_truthy(bc)) {
        return xca_decide(al_nth(int64_t{1}, ins), al_at_c<1>(fl));
      } else {
        return xca_test_decide(
          op,
          v,
          al_if(al_truthy(tb), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return int64_t{0}; })
        );
      }
    }();
    const auto tgt = al_nth((al_truthy(tb) ? int64_t{3} : int64_t{2}), ins);
    const auto secret = al_if(al_truthy(bc), [&]() { return al_at_c<0>(fl); }, [&]() { return xct_s(v); });
    const auto local = xcb_local_tgt_p(c, tgt);
    const auto sel = al_and(
      local,
      [&]() -> AlVal {
        return al_and(
          xct_declass_p(c, al_get(c, "fnname")),
          [&]() -> AlVal {
            return (xca_pure_tail_p(c, al_narrow<int64_t>(al_get(al_get(c, "lmap"), tgt)), int64_t{0}) &&
              xca_pure_tail_p(c, al_fx_add(idx, int64_t{1}), int64_t{0}));
          }
        );
      }
    );
    const auto c1 = [&]() -> AlVal {
      if ((dec >= int64_t{0}) || (!al_truthy(secret)) || al_truthy(sel)) {
        return c;
      } else if (al_truthy(bc)) {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": b.", al_str(al_nth(int64_t{1}, ins)), " on secret NZCV flags (secret branch)")
        );
      } else {
        return xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": ", al_str(op), " on secret register x", al_str(al_nth(int64_t{1}, ins)), " (secret branch)")
        );
      }
    }();
    const auto sg = al_and(
      (!al_truthy(secret)),
      [&]() -> AlVal {
        return al_and(
          tb,
          [&]() -> AlVal {
            return ((al_nth(int64_t{2}, ins) == int64_t{63}) &&
              (!(al_is_null(xcb_vn(st, al_nth(int64_t{1}, ins))))));
          }
        );
      }
    );
    const auto sp = xca_sp(st);
    const auto sts = [&]() -> AlVal {
      if (al_truthy(bc)) {
        return xcb_edge_states(st, sp, xca_cc(al_nth(int64_t{1}, ins)), fl);
      } else if (al_truthy(sg) && al_eq(op, al_sym("tbnz"))) {
        return al_cons(xcb_sgn_refine(st, sp, xcb_vn(st, al_nth(int64_t{1}, ins))), st);
      } else if (al_truthy(sg)) {
        return al_cons(st, xcb_sgn_refine(st, sp, xcb_vn(st, al_nth(int64_t{1}, ins))));
      } else {
        return al_cons(st, st);
      }
    }();
    return xca_cond_out(c1, sts, idx, dec, tgt);
  }
}

/// Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
/// target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_jmp(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_head(ins);
  const auto al = xav_list_len(ins);
  if (al_eq(op, al_sym("ret"))) {
    if (!(al == int64_t{1})) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed AArch64 ret instruction (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (al_truthy(xct_s(xca_rz(st, int64_t{30})))) {
      return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": ret on secret link register x30")), st, int64_t{3}, nullptr);
    } else if ((!al_is_null(xca_sp(st))) && (xca_sp(st) == int64_t{0})) {
      return std::make_tuple(xcb_add_exit(c, st), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": ret with unbalanced or untracked stack (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if (al_eq(op, al_sym("b"))) {
    const auto tgt = al_nth(int64_t{1}, ins);
    if (!((al == int64_t{2}) && (!al_is_null(tgt)))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed AArch64 b instruction (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (al_truthy(xcb_local_tgt_p(c, tgt))) {
      return std::make_tuple(c, st, int64_t{2}, al_get(al_get(c, "lmap"), tgt));
    } else if (al_is_str(tgt)) {
      return std::make_tuple(xca_tail(c, st, tgt, idx), st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": jump to unknown target ", al_str(tgt), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if (al_eq(op, al_sym("brk"))) {
    if ((al == int64_t{2}) && xca_imm_ok_p(al_nth(int64_t{1}, ins), int64_t{0}, int64_t{65535})) {
      return std::make_tuple(c, st, int64_t{3}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": malformed AArch64 brk instruction (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if (al_eq(op, al_sym("br")) || al_eq(op, al_sym("blr"))) {
    if (!((al == int64_t{2}) && xca_reg_ok_p(al_nth(int64_t{1}, ins)))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid AArch64 target register in ", al_str(op), " (fail closed)")
      ), st, int64_t{3}, nullptr);
    } else if (al_truthy(xct_s(xca_rz(st, al_nth(int64_t{1}, ins))))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": indirect ", al_str(op), " on secret target register")
      ), st, int64_t{3}, nullptr);
    } else if (al_eq(op, al_sym("blr"))) {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": indirect blr (unaudited control transfer, fail closed)")
      ), st, int64_t{3}, nullptr);
    } else {
      const auto tlbl = xcb_jtt_of(st, al_nth(int64_t{1}, ins));
      const auto js = [&]() -> AlVal {
        if (al_is_null(tlbl) ||
          al_truthy(al_get(c, "unkwr")) ||
          al_has(al_get(c, "store"), al_cat("g:", tlbl))) {
          return nullptr;
        } else {
          return xcb_jtbl_idxs_for(c, tlbl);
        }
      }();
      if (al_eq(js, al_sym("bad")) || al_is_null(js)) {
        return std::make_tuple(xct_viol(
          c,
          al_cat(xcb_where(c, idx), ": indirect br without audited jump table (fail closed)")
        ), st, int64_t{3}, nullptr);
      } else {
        return std::make_tuple(xav_list_fold(
          [=](XaiCfgMap acc, int64_t j) -> XaiCfgMap {
            return xcb_propagate(acc, j, st);
          },
          c,
          js
        ), st, int64_t{3}, nullptr);
      }
    }
  } else {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed branch")), st, int64_t{3}, nullptr);
  }
}

/// Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
/// does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
/// writes it), so a helper called after a rewrite would read and write thread state the model never sees.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto [c2, st2, ctl, tgt] = xca_step_op(c, st, ins, idx);
  if (al_is_null(st2) ||
    al_truthy(xct_same_p(xcb_reg(st, int64_t{28}), xcb_reg(st2, int64_t{28})))) {
    return std::make_tuple(c2, st2, ctl, tgt);
  } else {
    return std::make_tuple(xct_viol(c2, al_cat(xcb_where(c, idx), ": write to the TCB register x28 (fail closed)")), st2, ctl, tgt);
  }
}

/// Per-opcode dispatch of xca-step.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xca_step_op(XaiCfgMap c, auto st, auto ins, int64_t idx) {
  const auto op = al_if((xav_list_len(ins) >= int64_t{1}), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_sym(op)) {
    return std::make_tuple(xct_viol(c, al_cat(xcb_where(c, idx), ": malformed AArch64 MIR instruction")), st, int64_t{3}, nullptr);
  } else if (al_eq(op, al_sym("align32"))) {
    if ((idx == int64_t{0}) && (xav_list_len(ins) == int64_t{1})) {
      return std::make_tuple(c, st, int64_t{0}, nullptr);
    } else {
      return std::make_tuple(xct_viol(
        c,
        al_cat(xcb_where(c, idx), ": invalid AArch64 align32 placement or arity (fail closed)")
      ), st, int64_t{3}, nullptr);
    }
  } else if (xca_nop_p(op)) {
    return std::make_tuple(c, st, int64_t{0}, nullptr);
  } else if (xca_alu_op_p(op)) {
    return xca_step_alu(c, st, ins, idx);
  } else if (xca_addi_op_p(op)) {
    return xca_step_addi(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_bm(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_movw(c, st, ins, idx);
  } else if (al_eq(op, al_sym("mov-rr"))) {
    return xca_step_mov(c, st, ins, idx);
  } else if (al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) {
    return xca_step_bfm(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_bits(c, st, ins, idx);
  } else if (xca_mul_op_p(op)) {
    return xca_step_mul(c, st, ins, idx);
  } else if (xca_cmp_op_p(op)) {
    return xca_step_cmp(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("cset"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_csel(c, st, ins, idx);
  } else if (xca_mem_op_p(op)) {
    return xca_step_mem(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_pair(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_adr(c, st, ins, idx);
  } else if (al_eq(op, al_sym("bl"))) {
    return xca_step_call(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_cond(c, st, ins, idx);
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("brk"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return xca_step_jmp(c, st, ins, idx);
  } else if (xca_simd_op_p(op)) {
    return xca_step_simd(c, st, ins, idx);
  } else {
    return std::make_tuple(xct_viol(
      c,
      al_cat(xcb_where(c, idx), ": unmodeled AArch64 MIR opcode ", al_str(op), " (fail closed)")
    ), st, int64_t{3}, nullptr);
  }
}

/// Barriers, hints, entry alignment and labels: no data or control effect on the taint state.
[[nodiscard]] bool xca_nop_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex"))) {
    return true;
  } else {
    return false;
  }
}

/// Register ALU mnemonics handled by xca-step-alu.
[[nodiscard]] bool xca_alu_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
    return true;
  } else {
    return false;
  }
}

/// Immediate add/sub mnemonics handled by xca-step-addi.
[[nodiscard]] bool xca_addi_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    return true;
  } else {
    return false;
  }
}

/// Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul.
[[nodiscard]] bool xca_mul_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx"))) {
    return true;
  } else {
    return false;
  }
}

/// Compare/test mnemonics handled by xca-step-cmp.
[[nodiscard]] bool xca_cmp_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("ccmp-i"))) {
    return true;
  } else {
    return false;
  }
}

/// Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled).
[[nodiscard]] bool xca_mem_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return true;
  } else {
    return false;
  }
}

/// FP/SIMD mnemonics handled by xca-step-simd.
[[nodiscard]] bool xca_simd_op_p(auto op) {
  return (xca_float_op_p(op) ||
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d"))) {
        return true;
      } else {
        return nullptr;
      }
    }()));
}

/// Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
/// parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
/// NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
[[nodiscard]] AlVal xca_entry_state(std::vector<AlVal> avs, auto ps) {
  const auto regs = xca_entry_pub_loop(int64_t{0}, AlMap{});
  const auto regs2 = xcb_bind_typed_args(
    regs,
    al_list(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7}
    ),
    al_list(
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{37},
      int64_t{38},
      int64_t{39}
    ),
    ps,
    avs
  );
  return std::vector<AlVal>{
    al_put(al_put(al_put(al_put(al_put(regs2, int64_t{27}, xct_hp_entry_av()), int64_t{28}, xca_tc_av()), int64_t{31}, xct_mk(nullptr, int64_t{0}, int64_t{0}, nullptr, nullptr, nullptr, int64_t{0})), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
    std::vector<AlVal>{true, nullptr, nullptr},
    AlMap{},
    AlMap{},
  };
}

/// Public values for register keys k..63.
[[nodiscard]] XctAmap xca_entry_pub_loop(int64_t k, XctAmap m) {
  if (k >= int64_t{64}) {
    return m;
  } else {
    return xca_entry_pub_loop(al_fx_add(k, int64_t{1}), al_put(m, k, xct_pub()));
  }
}

