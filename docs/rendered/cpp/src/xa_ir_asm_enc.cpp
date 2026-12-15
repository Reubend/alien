// [Alien pure view (cpp) | 247 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_pushi_size(auto imm);
[[nodiscard]] AlVal xa_movri_size(auto dst, auto imm);
[[nodiscard]] AlVal xa_testri_size(auto dst, auto imm);
[[nodiscard]] AlVal xa_testri8_size(auto dst);
[[nodiscard]] AlVal xa_imm8_or32_size(auto imm);
[[nodiscard]] AlVal xa_aluri_size(auto dst, auto imm);
[[nodiscard]] AlVal xa_shiftri_size(auto cnt);
[[nodiscard]] AlVal xa_enc_fence_raw(auto k, auto acc);
[[nodiscard]] AlVal xa_enc_avx2_int_raw(auto op, auto ins, auto acc);
[[nodiscard]] AlVal xa_enc_gsbase_raw(auto ext, auto r, auto acc);
[[nodiscard]] AlVal xa_enc_jmps_raw_to(auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_jccs_raw(auto cc, auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_rel5_raw(auto opc, auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_jcc_raw(auto cc, auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_movrr32_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_xorrr32_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_chk_reg16(auto r, auto what);
[[nodiscard]] AlVal xa_enc_ror32_raw(auto dst, auto cnt, auto acc);
[[nodiscard]] AlVal xa_enc_ror64_raw(auto dst, auto cnt, auto acc);
[[nodiscard]] AlVal xa_enc_bswap32_raw(auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_bswap64_raw(auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_memop32_raw(auto opc, auto r, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_memop32_nr(auto opc, auto r, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_chk_shift(auto n);
[[nodiscard]] AlVal xa_enc_shiftcl_raw(auto ext, auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_pushpop_raw(auto baseop, auto r, auto acc);
[[nodiscard]] AlVal xa_enc_pushi_raw(auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_regff_raw(auto ext, auto r, auto acc);
[[nodiscard]] AlVal xa_enc_cmovcc_raw(auto cc, auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_imulrri_raw(auto dst, auto src, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_bsf_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_tzcnt_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_bsr_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_pfx_rexw_xr_raw(auto pfx, auto opc2, auto xmm, auto gpr, auto acc);
[[nodiscard]] AlVal xa_enc_pfx_xmem_raw(auto pfx, auto opc2, auto xmm, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_movdquxm_raw(auto xmm, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_xx_raw(auto pfx, auto opc2, auto xdst, auto xsrc, auto acc);
[[nodiscard]] AlVal xa_chk_u8(auto n, auto what);
[[nodiscard]] AlVal xa_enc_xxi_raw(auto pfx, auto opc2, auto xdst, auto xsrc, auto imm8, auto acc);
[[nodiscard]] AlVal xa_enc_pfx_0f38_xx_raw(auto pfx, auto opc3, auto xdst, auto xsrc, auto acc);
[[nodiscard]] AlVal xa_enc_pfx_0f3a_xxi_raw(auto pfx, auto opc3, auto xdst, auto xsrc, auto imm8, auto acc);
[[nodiscard]] AlVal xa_enc_0f38_xx_raw(auto opc3, auto xdst, auto xsrc, auto acc);
[[nodiscard]] AlVal xa_enc_0f3a_xxi_raw(auto opc3, auto xdst, auto xsrc, auto imm8, auto acc);
[[nodiscard]] AlVal xa_enc_0f_xx_raw(auto opc2, auto xdst, auto xsrc, auto acc);
[[nodiscard]] AlVal xa_enc_pmovmskb_raw(auto gpr, auto xsrc, auto acc);
[[nodiscard]] AlVal xa_enc_cvttsd2si_raw(auto gpr, auto xmm, auto acc);
[[nodiscard]] AlVal xa_vex_b1(auto r, auto b, auto m5);
[[nodiscard]] AlVal xa_vex_b2_pp(auto w, auto vreg, auto l, auto pp);
[[nodiscard]] AlVal xa_enc_vex_rrr_pp_raw(auto m5, auto pp, auto w, auto l, auto opc, auto dst, auto src1, auto src2, auto acc);
[[nodiscard]] AlVal xa_enc_vex_yyy_pp_raw(auto m5, auto pp, auto w, auto opc, auto ydst, auto ysrc1, auto ysrc2, auto acc);
[[nodiscard]] AlVal xa_enc_vex_yyy_raw(auto m5, auto w, auto opc, auto ydst, auto ysrc1, auto ysrc2, auto acc);
[[nodiscard]] AlVal xa_enc_vex_ymem_pp_raw(auto m5, auto pp, auto opc, auto yreg, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_vex_ymem_raw(auto m5, auto opc, auto yreg, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_vex_yy_pp_raw(auto m5, auto pp, auto opc, auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_fpx_raw(auto op, auto ins, auto acc);
[[nodiscard]] AlVal xa_enc_vextractf128_raw(auto xdst, auto ysrc, auto imm8, auto acc);
[[nodiscard]] AlVal xa_enc_alurr_raw(auto ins, auto op, auto acc);
[[nodiscard]] AlVal xa_enc_ripop_raw(auto opc, auto r, auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_movdqu_xrip_raw(auto xmm, auto lbl, auto vaddr, auto lbls, auto acc);
[[nodiscard]] AlVal xa_enc_movri_raw(auto dst, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_movri_u32(auto hi, auto dlo, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_memop_raw(auto w, auto opc, auto r, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_mem0_raw(auto rex, auto opc, auto mrm, auto hassib, auto acc);
[[nodiscard]] AlVal xa_enc_mem8_raw(auto rex, auto opc, auto mrm, auto hassib, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_mem32_raw(auto rex, auto opc, auto mrm, auto hassib, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_popcnt_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_gsop_raw(auto opc, auto r, auto off, auto acc);
[[nodiscard]] AlVal xa_enc_mem_tail_raw(auto rl, auto bl, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_lock0f_raw(auto opc2, auto r, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_lockxchg_raw(auto r, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_movx_rm_raw(auto opc2, auto rd, auto base, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_movzx_idx_disp_raw(auto opc2, auto r, auto base, auto idx, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_idxop_disp_raw(auto w, auto opc, auto r, auto base, auto idx, auto sc, auto disp, auto acc);
[[nodiscard]] AlVal xa_xidx_size(auto ins);
[[nodiscard]] AlVal xa_enc_pfx_xidx_raw(auto pfx, auto opc2, auto xmm, auto base, auto idx, auto sc, auto disp, auto acc);
[[nodiscard]] AlVal xa_chk_sib_idx(auto idx, auto sc);
[[nodiscard]] AlVal xa_enc_sib_tail_raw(auto rl, auto b, auto i, auto sc, auto disp, auto acc);
[[nodiscard]] AlVal xa_enc_vsib_raw(auto ins, auto acc);
[[nodiscard]] AlVal xa_enc_setcc_raw(auto cc, auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_movzx_rb_raw(auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_mov_mi64_raw(auto base, auto disp, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_mov_mr16_raw(auto base, auto disp, auto rs, auto acc);
[[nodiscard]] AlVal xa_enc_movsx_rr_raw(auto wty, auto rd, auto rs, auto acc);
[[nodiscard]] AlVal xa_enc_mov_gsi64_raw(auto off, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_imulrr_raw(auto dst, auto src, auto acc);
[[nodiscard]] AlVal xa_enc_shiftr_raw(auto op, auto dst, auto cnt, auto acc);
[[nodiscard]] AlVal xa_enc_unary_raw(auto op, auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_div32_raw(auto dst, auto acc);
[[nodiscard]] AlVal xa_enc_testri_raw(auto dst, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_testri8_raw(auto dst, auto imm, auto acc);
[[nodiscard]] AlVal xa_enc_aluri_raw(auto op, auto dst, auto imm, auto acc);
[[nodiscard]] AlVal xa_relax_p1_align16(auto ins, auto rem, auto oldp, auto newp, auto vbase, auto acnt, auto tbla, auto tbl1, auto acc);
[[nodiscard]] AlVal xa_relax_p1_align8(auto ins, auto rem, auto oldp, auto newp, auto vbase, auto acnt, auto tbla, auto tbl1, auto acc);
[[nodiscard]] AlVal xa_stream_pass1_align_cursor(auto insts, auto pos, auto origin, auto evts, auto meta);
[[nodiscard]] AlVal xa_stream_add_fn_ir(auto insts, auto vbase, auto sst);
[[nodiscard]] AlVal xa_stream_resolve_loop(auto revacc, auto tbl, auto out);
[[nodiscard]] AlVal xa_stream_finish_elf_parts(auto sst, auto rtdata, auto udata, auto bsssize, auto note_desc);
[[nodiscard]] AlVal xa_obj_x64_unw_drop_allocs(auto fn, auto ops, auto k);
[[nodiscard]] AlVal xa_obj_x64_unw_chk_tail_pushes(auto fn, auto insts);
[[nodiscard]] AlVal xa_obj_x64_unw_prolog_op_p(auto ins);

/// Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free.
// local
[[nodiscard]] AlVal xa_chk_i32_lbl(int64_t n, auto lbl) {
  if ((n >= int64_t{-2147483648}) && (n <= int64_t{2147483647})) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("32-bit immediate/disp/rel out of range: ", xa_gas_lbl(lbl))));
  }
}

/// Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail.
[[nodiscard]] int64_t xa_mem_tail_len(int64_t base, int64_t disp) {
  const auto bl = (base & int64_t{7});
  const auto sib = ((bl == int64_t{4}) ? int64_t{1} : int64_t{0});
  if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
    return al_fx_add(int64_t{1}, sib);
  } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
    return al_fx_add(int64_t{2}, sib);
  } else {
    return al_fx_add(int64_t{5}, sib);
  }
}

/// Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0).
[[nodiscard]] int64_t xa_idx_disp(std::vector<AlVal> ins) {
  const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
  if (al_is_pair(t4)) {
    return al_head(t4);
  } else {
    return int64_t{0};
  }
}

/// Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0).
[[nodiscard]] int64_t xa_idx_disp_tail_len(int64_t base, int64_t disp) {
  const auto bl = (base & int64_t{7});
  if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
    return int64_t{2};
  } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
    return int64_t{3};
  } else {
    return int64_t{6};
  }
}

/// Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary.
[[nodiscard]] int64_t xa_align8_pad(int64_t n) {
  return (al_fx_sub(int64_t{0}, n) & int64_t{7});
}

/// Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary.
[[nodiscard]] int64_t xa_align16_pad(int64_t n) {
  return (al_fx_sub(int64_t{0}, n) & int64_t{15});
}

/// Compute bytes (0..31) needed to align an offset up to a 32-byte boundary.
[[nodiscard]] int64_t xa_align32_pad(int64_t n) {
  return (al_fx_sub(int64_t{0}, n) & int64_t{31});
}

/// Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary.
[[nodiscard]] int64_t xa_align64_pad(int64_t n) {
  return (al_fx_sub(int64_t{0}, n) & int64_t{63});
}

/// Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos.
[[nodiscard]] int64_t xa_align_op_pad(auto ins, int64_t pos, int64_t mask) {
  if (al_is_pair(al_tail(ins))) {
    return al_nth(int64_t{1}, ins);
  } else {
    return (al_fx_sub(int64_t{0}, pos) & mask);
  }
}

/// Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw).
[[nodiscard]] AlVal xa_inst_size(auto ins, auto pos) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return int64_t{0};
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{261}:
      {
        return al_fx_add(int64_t{2}, xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
      }
      case int64_t{3}:
      case int64_t{39}:
      {
        return al_fx_add(int64_t{2}, xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{135}:
      {
        return al_fx_add((((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) ? int64_t{2} : int64_t{1}), xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
      }
      case int64_t{136}:
      {
        return al_fx_add((((al_nth(int64_t{3}, ins) >= int64_t{8}) || (al_nth(int64_t{1}, ins) >= int64_t{8})) ? int64_t{2} : int64_t{1}), xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{137}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{8}) {
          return int64_t{4};
        } else {
          return int64_t{3};
        }
      }
      case int64_t{183}:
      case int64_t{263}:
      {
        return int64_t{4};
      }
      case int64_t{138}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{8}) {
          return int64_t{3};
        } else {
          return int64_t{2};
        }
      }
      case int64_t{207}:
      {
        return int64_t{3};
      }
      case int64_t{4}:
      {
        return xa_movri_size(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{5}:
      {
        return int64_t{6};
      }
      case int64_t{6}:
      case int64_t{8}:
      case int64_t{52}:
      case int64_t{53}:
      case int64_t{54}:
      case int64_t{68}:
      case int64_t{75}:
      case int64_t{228}:
      case int64_t{231}:
      case int64_t{233}:
      case int64_t{234}:
      case int64_t{243}:
      {
        return int64_t{2};
      }
      case int64_t{7}:
      case int64_t{9}:
      case int64_t{69}:
      case int64_t{79}:
      case int64_t{80}:
      case int64_t{92}:
      case int64_t{93}:
      {
        return int64_t{5};
      }
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      {
        return xa_aluri_size(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{266}:
      {
        return xa_add32ri_size(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{13}:
      {
        return xa_testri_size(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{17}:
      {
        return int64_t{7};
      }
      case int64_t{18}:
      case int64_t{19}:
      {
        return al_fx_add(int64_t{1}, xa_reg_hi(al_nth(int64_t{1}, ins)));
      }
      case int64_t{20}:
      {
        return xa_pushi_size(al_nth(int64_t{1}, ins));
      }
      case int64_t{21}:
      case int64_t{227}:
      case int64_t{229}:
      case int64_t{230}:
      case int64_t{232}:
      case int64_t{237}:
      {
        return int64_t{1};
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        return xa_shiftri_size(al_nth(int64_t{2}, ins));
      }
      case int64_t{37}:
      case int64_t{76}:
      case int64_t{78}:
      case int64_t{139}:
      case int64_t{235}:
      case int64_t{236}:
      {
        return int64_t{4};
      }
      case int64_t{189}:
      {
        return int64_t{5};
      }
      case int64_t{38}:
      case int64_t{143}:
      case int64_t{245}:
      {
        return al_fx_add(int64_t{3}, xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
      }
      case int64_t{40}:
      case int64_t{246}:
      {
        return al_fx_add(int64_t{3}, xa_idx_disp_tail_len(
          al_nth(int64_t{2}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins))
        ));
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return al_fx_add(int64_t{2}, xa_idx_disp_tail_len(
          al_nth(int64_t{1}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins))
        ));
      }
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{247}:
      {
        return al_fx_add(int64_t{2}, xa_idx_disp_tail_len(
          al_nth(int64_t{2}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins))
        ));
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      case int64_t{211}:
      {
        return xa_xidx_size(ins);
      }
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{225}:
      {
        return int64_t{5};
      }
      case int64_t{226}:
      {
        return int64_t{6};
      }
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{222}:
      case int64_t{224}:
      case int64_t{221}:
      case int64_t{223}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{5};
        } else {
          return int64_t{4};
        }
      }
      case int64_t{220}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{8}) {
          return int64_t{6};
        } else {
          return int64_t{5};
        }
      }
      case int64_t{46}:
      case int64_t{47}:
      {
        return int64_t{8};
      }
      case int64_t{48}:
      {
        return al_len(al_nth(int64_t{1}, ins));
      }
      case int64_t{49}:
      {
        return al_nth(int64_t{1}, ins);
      }
      case int64_t{50}:
      {
        return xa_align8_pad(al_narrow<int64_t>(pos));
      }
      case int64_t{51}:
      {
        return xa_align16_pad(al_narrow<int64_t>(pos));
      }
      case int64_t{191}:
      {
        return xa_align_op_pad(ins, al_narrow<int64_t>(pos), int64_t{31});
      }
      case int64_t{267}:
      {
        return xa_align_op_pad(ins, al_narrow<int64_t>(pos), int64_t{63});
      }
      case int64_t{59}:
      case int64_t{60}:
      {
        return al_fx_add(int64_t{2}, xa_reg_hi(al_nth(int64_t{1}, ins)));
      }
      case int64_t{70}:
      case int64_t{71}:
      {
        return int64_t{9};
      }
      case int64_t{72}:
      case int64_t{74}:
      {
        return al_fx_add(int64_t{4}, xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{73}:
      {
        return al_fx_add(int64_t{3}, xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{77}:
      {
        return xa_imm8_or32_size(al_nth(int64_t{3}, ins));
      }
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{84}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{168}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{5};
        } else {
          return int64_t{4};
        }
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{114}:
      {
        const auto tl = xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return al_fx_add(int64_t{4}, tl);
        } else {
          return al_fx_add(int64_t{3}, tl);
        }
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{115}:
      case int64_t{151}:
      {
        const auto tl = xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{3}, ins) >= int64_t{8})) {
          return al_fx_add(int64_t{4}, tl);
        } else {
          return al_fx_add(int64_t{3}, tl);
        }
      }
      case int64_t{103}:
      {
        return int64_t{2};
      }
      case int64_t{104}:
      case int64_t{105}:
      case int64_t{186}:
      {
        return int64_t{3};
      }
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      {
        return al_fx_add(int64_t{4}, xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
      }
      case int64_t{107}:
      case int64_t{122}:
      case int64_t{128}:
      {
        return al_fx_add(int64_t{4}, xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{113}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{132}:
      case int64_t{133}:
      case int64_t{161}:
      case int64_t{162}:
      {
        return int64_t{5};
      }
      case int64_t{112}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{257}:
      case int64_t{258}:
      case int64_t{264}:
      case int64_t{270}:
      {
        return int64_t{6};
      }
      case int64_t{265}:
      {
        return int64_t{7};
      }
      case int64_t{120}:
      {
        return al_fx_add(int64_t{2}, xa_idx_disp_tail_len(
          al_nth(int64_t{2}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins))
        ));
      }
      case int64_t{140}:
      {
        if (al_nth(int64_t{2}, ins) >= int64_t{4}) {
          return int64_t{4};
        } else {
          return int64_t{3};
        }
      }
      case int64_t{141}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{4}) {
          return int64_t{4};
        } else {
          return int64_t{3};
        }
      }
      case int64_t{142}:
      {
        return al_fx_add(int64_t{6}, xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{144}:
      {
        return al_fx_add((((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{3}, ins) >= int64_t{8})) ? int64_t{3} : int64_t{2}), xa_mem_tail_len(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)));
      }
      case int64_t{145}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{32}) {
          return int64_t{3};
        } else {
          return int64_t{4};
        }
      }
      case int64_t{148}:
      {
        return al_fx_add(int64_t{2}, xa_idx_disp_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{5}, ins)));
      }
      case int64_t{150}:
      {
        return int64_t{13};
      }
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{179}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{199}:
      case int64_t{201}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{5};
        } else {
          return int64_t{4};
        }
      }
      case int64_t{180}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{8}) {
          return int64_t{9};
        } else {
          return int64_t{8};
        }
      }
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{177}:
      case int64_t{178}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{256}:
      case int64_t{259}:
      case int64_t{260}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{271}:
      case int64_t{272}:
      {
        return int64_t{5};
      }
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{198}:
      case int64_t{200}:
      case int64_t{202}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{4};
        } else {
          return int64_t{3};
        }
      }
      case int64_t{171}:
      {
        return al_fx_add(int64_t{4}, xa_mem_tail_len(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)));
      }
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{239}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{6};
        } else {
          return int64_t{5};
        }
      }
      case int64_t{157}:
      case int64_t{262}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{7};
        } else {
          return int64_t{6};
        }
      }
      case int64_t{163}:
      {
        if ((al_nth(int64_t{1}, ins) >= int64_t{8}) || (al_nth(int64_t{2}, ins) >= int64_t{8})) {
          return int64_t{3};
        } else {
          return int64_t{2};
        }
      }
      case int64_t{238}:
      {
        if (al_nth(int64_t{1}, ins) >= int64_t{8}) {
          return int64_t{3};
        } else {
          return int64_t{2};
        }
      }
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{55}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{67}:
      case int64_t{182}:
      case int64_t{244}:
      {
        return int64_t{3};
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(al_head(ins));
}

/// Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32).
[[nodiscard]] AlVal xa_pushi_size(auto imm) {
  if (al_truthy(xa_i8_fits(imm))) {
    return int64_t{2};
  } else {
    return int64_t{5};
  }
}

/// Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64).
[[nodiscard]] AlVal xa_movri_size(auto dst, auto imm) {
  if (al_truthy(xa_u32_fits(imm))) {
    return al_fx_add(int64_t{5}, xa_reg_hi(dst));
  } else if (al_truthy(xa_i32_fits(imm))) {
    return int64_t{7};
  } else {
    return int64_t{10};
  }
}

/// Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32.
[[nodiscard]] AlVal xa_testri_size(auto dst, auto imm) {
  if ((imm >= int64_t{0}) && (imm <= int64_t{127})) {
    return xa_testri8_size(dst);
  } else {
    return int64_t{7};
  }
}

/// Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX).
[[nodiscard]] AlVal xa_testri8_size(auto dst) {
  if (dst == int64_t{0}) {
    return int64_t{2};
  } else if (dst <= int64_t{3}) {
    return int64_t{3};
  } else {
    return int64_t{4};
  }
}

/// Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32.
[[nodiscard]] AlVal xa_imm8_or32_size(auto imm) {
  if (al_truthy(xa_i8_fits(imm))) {
    return int64_t{4};
  } else {
    return int64_t{7};
  }
}

/// Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte.
[[nodiscard]] AlVal xa_aluri_size(auto dst, auto imm) {
  if (al_truthy(xa_i8_fits(imm))) {
    return int64_t{4};
  } else if (dst == int64_t{0}) {
    return int64_t{6};
  } else {
    return int64_t{7};
  }
}

/// x86 has an implicit-one immediate shift encoding that omits the count byte.
[[nodiscard]] AlVal xa_shiftri_size(auto cnt) {
  if (cnt == int64_t{1}) {
    return int64_t{3};
  } else {
    return int64_t{4};
  }
}

/// Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte.
[[nodiscard]] AlVal xa_alu_rr_opcode(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{23}:
      {
        return int64_t{1};
      }
      case int64_t{25}:
      {
        return int64_t{9};
      }
      case int64_t{29}:
      {
        return int64_t{17};
      }
      case int64_t{30}:
      {
        return int64_t{25};
      }
      case int64_t{26}:
      {
        return int64_t{33};
      }
      case int64_t{24}:
      {
        return int64_t{41};
      }
      case int64_t{27}:
      {
        return int64_t{49};
      }
      case int64_t{22}:
      {
        return int64_t{57};
      }
      case int64_t{28}:
      {
        return int64_t{133};
      }
      default: break;
    }
  }
  return int64_t{137};
}

/// Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7).
[[nodiscard]] AlVal xa_alu_ri_ext(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{11}:
      {
        return int64_t{0};
      }
      case int64_t{32}:
      {
        return int64_t{1};
      }
      case int64_t{31}:
      {
        return int64_t{4};
      }
      case int64_t{12}:
      {
        return int64_t{5};
      }
      case int64_t{33}:
      {
        return int64_t{6};
      }
      default: break;
    }
  }
  return int64_t{7};
}

/// Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7).
[[nodiscard]] AlVal xa_unary_ext(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{62}:
      {
        return int64_t{2};
      }
      case int64_t{61}:
      {
        return int64_t{3};
      }
      case int64_t{63}:
      {
        return int64_t{4};
      }
      case int64_t{64}:
      {
        return int64_t{5};
      }
      case int64_t{65}:
      {
        return int64_t{6};
      }
      default: break;
    }
  }
  return int64_t{7};
}

/// Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7).
[[nodiscard]] AlVal xa_shift_ext(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{34}:
      {
        return int64_t{4};
      }
      case int64_t{35}:
      {
        return int64_t{5};
      }
      default: break;
    }
  }
  return int64_t{7};
}

/// Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation.
[[nodiscard]] AlVal xa_alist_get_val(auto k, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto e = al_head(xs);
    if (al_equal(al_head(e), k)) {
      return al_tail(e);
    } else {
      return xa_alist_get_val(k, al_tail(xs));
    }
  }
}

/// Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`.
[[nodiscard]] AlVal xa_lbl_get_val(auto lbl, auto tbl) {
  if (al_is_null(tbl)) {
    return nullptr;
  } else if (al_is_pair(tbl)) {
    return xa_alist_get_val(lbl, tbl);
  } else {
    return al_get(tbl, lbl);
  }
}

/// Resolve a label's virtual address from the symbol table or abort on an undefined label.
[[nodiscard]] AlVal xa_lookup_label(auto lbl, auto tbl) {
  const auto dst = xa_lbl_get_val(lbl, tbl);
  if (al_is_null(dst)) {
    throw std::runtime_error(al_str(al_cat("Unknown x86 label: ", xa_gas_lbl(lbl))));
  } else {
    return dst;
  }
}

/// Represent cnt zero-padding bytes compactly as a negative integer run-length chunk.
[[nodiscard]] AlVal xa_push_zeros_raw(auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    return al_cons(al_fx_sub(int64_t{0}, cnt), acc);
  }
}

/// Push a non-empty raw byte string directly onto the packed machine-code chunk list.
[[nodiscard]] AlVal xa_push_ascii_raw(auto s, auto acc) {
  if (al_len(s) == int64_t{0}) {
    return acc;
  } else {
    return al_cons(s, acc);
  }
}

/// Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately.
[[nodiscard]] int64_t xa_enc_rr_word(int64_t opc, int64_t dst, int64_t src) {
  return (int64_t{216172782126366792LL} | (((src >= int64_t{8}) ? int64_t{4} : int64_t{0}) | (((dst >= int64_t{8}) ? int64_t{1} : int64_t{0}) | (al_shl(opc, int64_t{8}) | (al_shl((src & int64_t{7}), int64_t{19}) | al_shl((dst & int64_t{7}), int64_t{16}))))));
}

/// Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk.
[[nodiscard]] AlVal xa_enc_movrr_raw(auto dst, auto src, auto acc) {
  return al_cons(xa_enc_rr_word(int64_t{137}, al_narrow<int64_t>(dst), al_narrow<int64_t>(src)), acc);
}

/// Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks.
// local
[[nodiscard]] AlVal xa_enc_inst_raw_low(auto ins, auto vaddr, auto lbls, auto acc) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return acc;
      }
      case int64_t{1}:
      {
        return xa_enc_movrr_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{2}:
      {
        return xa_enc_memop_raw(
          int64_t{1},
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{3}:
      {
        return xa_enc_memop_raw(
          int64_t{1},
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{4}:
      {
        return xa_enc_movri_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{5}:
      {
        return xa_enc_jcc_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), vaddr, lbls, acc);
      }
      case int64_t{6}:
      {
        return xa_enc_jccs_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), vaddr, lbls, acc);
      }
      case int64_t{7}:
      {
        return xa_enc_rel5_raw(int64_t{233}, al_nth(int64_t{1}, ins), vaddr, lbls, acc);
      }
      case int64_t{8}:
      {
        return xa_enc_jmps_raw_to(al_nth(int64_t{1}, ins), vaddr, lbls, acc);
      }
      case int64_t{9}:
      {
        return xa_enc_rel5_raw(int64_t{232}, al_nth(int64_t{1}, ins), vaddr, lbls, acc);
      }
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      {
        return xa_enc_aluri_raw(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{13}:
      {
        return xa_enc_testri_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{14}:
      {
        return xa_enc_memop_raw(
          int64_t{1},
          int64_t{141},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{15}:
      {
        return xa_enc_ripop_raw(
          int64_t{141},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          vaddr,
          lbls,
          acc
        );
      }
      case int64_t{16}:
      {
        return xa_enc_ripop_raw(
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          vaddr,
          lbls,
          acc
        );
      }
      case int64_t{17}:
      {
        return xa_enc_ripop_raw(
          int64_t{137},
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{1}, ins),
          vaddr,
          lbls,
          acc
        );
      }
      case int64_t{18}:
      {
        return xa_enc_pushpop_raw(int64_t{80}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{19}:
      {
        return xa_enc_pushpop_raw(int64_t{88}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{20}:
      {
        return xa_enc_pushi_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{21}:
      {
        return al_cons(xa_pk1(int64_t{195}), acc);
      }
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{29}:
      case int64_t{30}:
      {
        return xa_enc_alurr_raw(ins, op, acc);
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        return xa_enc_shiftr_raw(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{37}:
      {
        return xa_enc_imulrr_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{38}:
      {
        return xa_enc_movx_rm_raw(
          int64_t{182},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{39}:
      {
        return xa_enc_memop_raw(
          int64_t{0},
          int64_t{136},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{40}:
      {
        return xa_enc_movzx_idx_disp_raw(
          int64_t{182},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{41}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{0},
          int64_t{136},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{42}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{0},
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{2},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{43}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{0},
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{2},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{44}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{3},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{45}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{3},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{46}:
      {
        return xa_push_u64_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{47}:
      {
        return xa_push_u64_raw(xa_lookup_label(al_nth(int64_t{1}, ins), lbls), acc);
      }
      case int64_t{48}:
      {
        return xa_push_ascii_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{49}:
      {
        return xa_push_zeros_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{50}:
      {
        return xa_push_zeros_raw(xa_align8_pad(al_narrow<int64_t>(vaddr)), acc);
      }
      case int64_t{51}:
      {
        return xa_push_nops_raw(xa_align16_pad(al_narrow<int64_t>(vaddr)), acc);
      }
      case int64_t{52}:
      {
        return al_cons(xa_pk2(int64_t{72}, int64_t{153}), acc);
      }
      case int64_t{53}:
      {
        return al_cons(xa_pk2(int64_t{15}, int64_t{5}), acc);
      }
      case int64_t{54}:
      {
        return al_cons(xa_pk2(int64_t{243}, int64_t{164}), acc);
      }
      case int64_t{55}:
      {
        return al_cons(xa_pk3(int64_t{243}, int64_t{72}, int64_t{165}), acc);
      }
      case int64_t{56}:
      {
        return xa_enc_movrr32_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{57}:
      {
        return xa_enc_shiftcl_raw(int64_t{4}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{58}:
      {
        return xa_enc_shiftcl_raw(int64_t{5}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{59}:
      {
        return xa_enc_regff_raw(int64_t{2}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{60}:
      {
        return xa_enc_regff_raw(int64_t{4}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{67}:
      {
        return xa_enc_shiftcl_raw(int64_t{7}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{68}:
      {
        return al_cons(xa_pk2(int64_t{15}, int64_t{49}), acc);
      }
      case int64_t{69}:
      {
        return xa_enc_popcnt_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{70}:
      {
        return xa_enc_gsop_raw(int64_t{139}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{71}:
      {
        return xa_enc_gsop_raw(int64_t{137}, al_nth(int64_t{2}, ins), al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{72}:
      {
        return xa_enc_lock0f_raw(
          int64_t{193},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{73}:
      {
        return xa_enc_lockxchg_raw(
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{74}:
      {
        return xa_enc_lock0f_raw(
          int64_t{177},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{75}:
      {
        return al_cons(xa_pk2(int64_t{243}, int64_t{144}), acc);
      }
      case int64_t{76}:
      {
        return xa_enc_cmovcc_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{77}:
      {
        return xa_enc_imulrri_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{78}:
      {
        return xa_enc_bsf_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{79}:
      {
        return xa_enc_pfx_rexw_xr_raw(
          int64_t{102},
          int64_t{110},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      {
        return xa_enc_unary_raw(op, al_nth(int64_t{1}, ins), acc);
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks.
// local
[[nodiscard]] AlVal xa_enc_inst_raw_mid(auto ins, [[maybe_unused]] auto vaddr, [[maybe_unused]] auto lbls, auto acc) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{80}:
      {
        return xa_enc_pfx_rexw_xr_raw(
          int64_t{102},
          int64_t{126},
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{1}, ins),
          acc
        );
      }
      case int64_t{81}:
      {
        return xa_enc_movdquxm_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{91}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      {
        return xa_enc_xx_raw(
          int64_t{102},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{82}:
                {
                  return int64_t{116};
                }
                case int64_t{83}:
                {
                  return int64_t{235};
                }
                case int64_t{85}:
                {
                  return int64_t{108};
                }
                case int64_t{91}:
                {
                  return int64_t{46};
                }
                case int64_t{99}:
                {
                  return int64_t{88};
                }
                case int64_t{100}:
                {
                  return int64_t{89};
                }
                case int64_t{101}:
                {
                  return int64_t{20};
                }
                default: break;
              }
            }
            return int64_t{21};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{84}:
      {
        return xa_enc_pmovmskb_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{94}:
      case int64_t{117}:
      {
        return xa_enc_xx_raw(
          int64_t{242},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{86}:
                {
                  return int64_t{88};
                }
                case int64_t{87}:
                {
                  return int64_t{92};
                }
                case int64_t{88}:
                {
                  return int64_t{89};
                }
                case int64_t{89}:
                {
                  return int64_t{94};
                }
                case int64_t{90}:
                {
                  return int64_t{81};
                }
                case int64_t{94}:
                {
                  return int64_t{16};
                }
                default: break;
              }
            }
            return int64_t{90};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{92}:
      {
        return xa_enc_pfx_rexw_xr_raw(
          int64_t{242},
          int64_t{42},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{93}:
      {
        return xa_enc_cvttsd2si_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{114}:
      {
        return xa_enc_pfx_xmem_raw(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{95}:
                {
                  return int64_t{242};
                }
                case int64_t{97}:
                {
                  return int64_t{102};
                }
                default: break;
              }
            }
            return int64_t{243};
          }(),
          int64_t{16},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{115}:
      {
        return xa_enc_pfx_xmem_raw(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{96}:
                {
                  return int64_t{242};
                }
                case int64_t{98}:
                {
                  return int64_t{102};
                }
                default: break;
              }
            }
            return int64_t{243};
          }(),
          int64_t{17},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{103}:
      {
        return al_cons(xa_pk2(int64_t{15}, int64_t{162}), acc);
      }
      case int64_t{104}:
      {
        return al_cons(xa_pk3(int64_t{15}, int64_t{1}, int64_t{208}), acc);
      }
      case int64_t{105}:
      {
        return al_cons(xa_pk3(int64_t{197}, int64_t{248}, int64_t{119}), acc);
      }
      case int64_t{106}:
      {
        return xa_enc_vex_ymem_raw(
          int64_t{1},
          int64_t{16},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{107}:
      {
        return xa_enc_vex_ymem_raw(
          int64_t{1},
          int64_t{17},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{113}:
      {
        return xa_enc_vex_yyy_raw(
          int64_t{1},
          int64_t{0},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{108}:
                {
                  return int64_t{88};
                }
                case int64_t{109}:
                {
                  return int64_t{89};
                }
                default: break;
              }
            }
            return int64_t{239};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{110}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{1},
          (al_equal(al_nth(int64_t{4}, ins), int64_t{0}) ? int64_t{0} : int64_t{1}),
          int64_t{184},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{111}:
      {
        return xa_enc_vex_ymem_raw(
          int64_t{2},
          int64_t{25},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{112}:
      {
        return xa_enc_vextractf128_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{116}:
      case int64_t{118}:
      case int64_t{119}:
      {
        return xa_enc_xx_raw(
          int64_t{243},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{116}:
                {
                  return int64_t{90};
                }
                case int64_t{118}:
                {
                  return int64_t{88};
                }
                default: break;
              }
            }
            return int64_t{89};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{120}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{99},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{2},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{121}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{16},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{122}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{17},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{123}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{88},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{124}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{89},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{125}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{0},
          (al_equal(al_nth(int64_t{4}, ins), int64_t{0}) ? int64_t{0} : int64_t{1}),
          int64_t{184},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{126}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{24},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{127}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{1},
          int64_t{2},
          int64_t{111},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{128}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{1},
          int64_t{2},
          int64_t{127},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{129}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{254},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks.
// local
[[nodiscard]] AlVal xa_enc_inst_raw_high(auto ins, auto vaddr, auto lbls, auto acc) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{135}:
      {
        return xa_enc_memop32_raw(
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{261}:
      {
        return xa_enc_memop_raw(
          int64_t{1},
          int64_t{99},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{263}:
      {
        const auto b = al_nth(int64_t{1}, ins);
        const auto k = al_nth(int64_t{2}, ins);
        return al_cons(xa_pk4(
          xa_rex(int64_t{1}, xa_reg_hi(k), int64_t{0}, xa_reg_hi(b)),
          int64_t{15},
          int64_t{163},
          xa_modrm(int64_t{3}, xa_reg_lo(k), xa_reg_lo(b))
        ), acc);
      }
      case int64_t{266}:
      {
        return xa_enc_add32ri_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{136}:
      {
        return xa_enc_memop32_raw(
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{137}:
      {
        return xa_enc_ror32_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{183}:
      {
        return xa_enc_ror64_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{182}:
      {
        throw std::runtime_error(al_str("xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object"));
      }
      case int64_t{138}:
      {
        return xa_enc_bswap32_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{207}:
      {
        return xa_enc_bswap64_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{139}:
      {
        return xa_enc_bsr_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{134}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{90},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{130}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{0},
          int64_t{64},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{131}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{116},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{132}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{215},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{133}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{120},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{140}:
      {
        return xa_enc_setcc_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{141}:
      {
        return xa_enc_movzx_rb_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{142}:
      {
        return xa_enc_mov_mi64_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{143}:
      {
        return xa_enc_movx_rm_raw(
          int64_t{191},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{144}:
      {
        return xa_enc_mov_mr16_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{145}:
      {
        return xa_enc_movsx_rr_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{148}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{141},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins),
          acc
        );
      }
      case int64_t{150}:
      {
        return xa_enc_mov_gsi64_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{151}:
      {
        return xa_enc_pfx_xmem_raw(
          int64_t{243},
          int64_t{127},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{168}:
      case int64_t{179}:
      case int64_t{181}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{199}:
      case int64_t{201}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      {
        return xa_enc_xx_raw(
          int64_t{102},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{152}:
                {
                  return int64_t{111};
                }
                case int64_t{153}:
                {
                  return int64_t{109};
                }
                case int64_t{154}:
                {
                  return int64_t{254};
                }
                case int64_t{168}:
                {
                  return int64_t{239};
                }
                case int64_t{179}:
                {
                  return int64_t{252};
                }
                case int64_t{181}:
                {
                  return int64_t{100};
                }
                case int64_t{192}:
                {
                  return int64_t{212};
                }
                case int64_t{193}:
                {
                  return int64_t{251};
                }
                case int64_t{194}:
                {
                  return int64_t{92};
                }
                case int64_t{195}:
                {
                  return int64_t{219};
                }
                case int64_t{199}:
                {
                  return int64_t{250};
                }
                case int64_t{201}:
                {
                  return int64_t{93};
                }
                case int64_t{203}:
                {
                  return int64_t{95};
                }
                case int64_t{204}:
                {
                  return int64_t{102};
                }
                case int64_t{205}:
                {
                  return int64_t{244};
                }
                case int64_t{206}:
                {
                  return int64_t{98};
                }
                case int64_t{208}:
                {
                  return int64_t{94};
                }
                default: break;
              }
            }
            return int64_t{81};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{198}:
      case int64_t{200}:
      case int64_t{202}:
      {
        return xa_enc_0f_xx_raw(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{169}:
                {
                  return int64_t{88};
                }
                case int64_t{170}:
                {
                  return int64_t{89};
                }
                case int64_t{198}:
                {
                  return int64_t{92};
                }
                case int64_t{200}:
                {
                  return int64_t{93};
                }
                default: break;
              }
            }
            return int64_t{95};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      {
        return xa_enc_0f38_xx_raw(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{158}:
                {
                  return int64_t{203};
                }
                case int64_t{159}:
                {
                  return int64_t{204};
                }
                case int64_t{160}:
                {
                  return int64_t{205};
                }
                case int64_t{240}:
                {
                  return int64_t{200};
                }
                case int64_t{241}:
                {
                  return int64_t{201};
                }
                default: break;
              }
            }
            return int64_t{202};
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{155}:
      {
        return xa_enc_xxi_raw(
          int64_t{102},
          int64_t{112},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{156}:
      {
        return xa_enc_pfx_0f38_xx_raw(
          int64_t{102},
          int64_t{0},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{157}:
      {
        return xa_enc_pfx_0f3a_xxi_raw(
          int64_t{102},
          int64_t{15},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{262}:
      {
        return xa_enc_pfx_0f3a_xxi_raw(
          int64_t{102},
          int64_t{11},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{239}:
      {
        return xa_enc_0f3a_xxi_raw(
          int64_t{204},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{243}:
      {
        return al_cons(xa_pk2(int64_t{243}, int64_t{170}), acc);
      }
      case int64_t{244}:
      {
        return al_cons(xa_pk3(int64_t{243}, int64_t{72}, int64_t{171}), acc);
      }
      case int64_t{245}:
      {
        return xa_enc_movx_rm_raw(
          int64_t{183},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{246}:
      {
        return xa_enc_movzx_idx_disp_raw(
          int64_t{183},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{247}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{0},
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{0},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{248}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{0},
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{161}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{185},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{162}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{185},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{163}:
      {
        return xa_enc_xorrr32_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{164}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{40},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{165}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{25},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{166}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{24},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{167}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{1},
          int64_t{0},
          int64_t{90},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{171}:
      {
        return xa_enc_vex_ymem_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{37},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{172}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{212},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{173}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{37},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{174}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{235},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{175}:
      {
        return xa_enc_vex_yyy_raw(
          int64_t{2},
          int64_t{1},
          int64_t{168},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{176}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{0},
          int64_t{168},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{177}:
      {
        return xa_enc_gsbase_raw(int64_t{1}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{178}:
      {
        return xa_enc_gsbase_raw(int64_t{3}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{180}:
      {
        return xa_enc_movdqu_xrip_raw(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          vaddr,
          lbls,
          acc
        );
      }
      case int64_t{184}:
      {
        return xa_enc_xx_raw(
          int64_t{242},
          int64_t{93},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{185}:
      {
        return xa_enc_xx_raw(
          int64_t{242},
          int64_t{95},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{212}:
      {
        return xa_enc_vex_yyy_raw(
          int64_t{1},
          int64_t{0},
          int64_t{92},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{213}:
      {
        return xa_enc_vex_yyy_raw(
          int64_t{1},
          int64_t{0},
          int64_t{94},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{214}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{81},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{186}:
      {
        return xa_enc_fence_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{187}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{139},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{0},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{188}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          int64_t{137},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          xa_idx_disp(al_narrow<std::vector<AlVal>>(ins)),
          acc
        );
      }
      case int64_t{196}:
      {
        return xa_enc_pfx_xidx_raw(
          int64_t{242},
          int64_t{16},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{5}, ins),
          al_nth(int64_t{4}, ins),
          acc
        );
      }
      case int64_t{197}:
      {
        return xa_enc_pfx_xidx_raw(
          int64_t{243},
          int64_t{16},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{5}, ins),
          al_nth(int64_t{4}, ins),
          acc
        );
      }
      case int64_t{210}:
      case int64_t{211}:
      {
        return xa_enc_vsib_raw(ins, acc);
      }
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      {
        return xa_enc_fpx_raw(op, ins, acc);
      }
      case int64_t{227}:
      case int64_t{229}:
      case int64_t{230}:
      case int64_t{232}:
      case int64_t{237}:
      {
        return al_cons(xa_pk1(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{227}:
                {
                  return int64_t{236};
                }
                case int64_t{229}:
                {
                  return int64_t{237};
                }
                case int64_t{230}:
                {
                  return int64_t{238};
                }
                case int64_t{232}:
                {
                  return int64_t{239};
                }
                default: break;
              }
            }
            return int64_t{244};
          }()
        ), acc);
      }
      case int64_t{228}:
      case int64_t{231}:
      case int64_t{233}:
      case int64_t{234}:
      {
        return al_cons([&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_is_int(xar_case_k_2)) {
            switch (al_int(xar_case_k_2)) {
              case int64_t{228}:
              {
                return xa_pk2(int64_t{102}, int64_t{237});
              }
              case int64_t{231}:
              {
                return xa_pk2(int64_t{102}, int64_t{239});
              }
              case int64_t{233}:
              {
                return xa_pk2(int64_t{15}, int64_t{50});
              }
              default: break;
            }
          }
          return xa_pk2(int64_t{15}, int64_t{48});
        }(), acc);
      }
      case int64_t{235}:
      {
        const auto r = xa_chk_reg16(al_nth(int64_t{1}, ins), "rdrand");
        return al_cons(xa_pk4(
          (int64_t{72} | xa_reg_hi(r)),
          int64_t{15},
          int64_t{199},
          (int64_t{240} | (r & int64_t{7}))
        ), acc);
      }
      case int64_t{236}:
      {
        const auto r = xa_chk_reg16(al_nth(int64_t{1}, ins), "rdseed");
        return al_cons(xa_pk4(
          (int64_t{72} | xa_reg_hi(r)),
          int64_t{15},
          int64_t{199},
          (int64_t{248} | (r & int64_t{7}))
        ), acc);
      }
      case int64_t{238}:
      {
        return xa_enc_div32_raw(al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{189}:
      {
        return xa_enc_tzcnt_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{191}:
      {
        return xa_push_nops_raw(xa_align_op_pad(ins, al_narrow<int64_t>(vaddr), int64_t{31}), acc);
      }
      case int64_t{267}:
      {
        return xa_push_nops_raw(xa_align_op_pad(ins, al_narrow<int64_t>(vaddr), int64_t{63}), acc);
      }
      case int64_t{190}:
      {
        return xa_enc_idxop_disp_raw(
          int64_t{1},
          xa_alu_rr_opcode(al_nth(int64_t{5}, ins)),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          al_nth(int64_t{4}, ins),
          acc
        );
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
/// Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
[[nodiscard]] AlVal xa_enc_fence_raw(auto k, auto acc) {
  if (k == int64_t{0}) {
    return al_cons(xa_pk3(int64_t{15}, int64_t{174}, int64_t{232}), acc);
  } else if (k == int64_t{1}) {
    return al_cons(xa_pk3(int64_t{15}, int64_t{174}, int64_t{248}), acc);
  } else if (k == int64_t{2}) {
    return al_cons(xa_pk3(int64_t{15}, int64_t{174}, int64_t{240}), acc);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): ", al_str(k))));
  }
}

/// Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks.
[[nodiscard]] AlVal xa_enc_inst_raw(auto ins, auto vaddr, auto lbls, auto acc) {
  const auto op = al_head(ins);
  if (op < int64_t{80}) {
    return xa_enc_inst_raw_low(ins, vaddr, lbls, acc);
  } else if (op < int64_t{130}) {
    return xa_enc_inst_raw_mid(ins, vaddr, lbls, acc);
  } else if (((op >= int64_t{249}) && (op <= int64_t{260})) ||
    (op == int64_t{264}) ||
    (op == int64_t{265}) ||
    ((op >= int64_t{268}) && (op <= int64_t{272}))) {
    return xa_enc_avx2_int_raw(op, ins, acc);
  } else {
    return xa_enc_inst_raw_high(ins, vaddr, lbls, acc);
  }
}

/// Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1).
// local
[[nodiscard]] AlVal xa_chk_u1(auto n, auto what) {
  if (al_is_int(n) && (!al_is_f64(n)) && ((n == int64_t{0}) || (n == int64_t{1}))) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid 0..1 lane immediate in ", what, ": ", al_str(n))));
  }
}

/// Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272.
[[nodiscard]] AlVal xa_enc_avx2_int_raw(auto op, auto ins, auto acc) {
  const auto d = xa_chk_reg16(al_nth(int64_t{1}, ins), "avx2-int");
  const auto s = xa_chk_reg16(al_nth(int64_t{2}, ins), "avx2-int");
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{268}:
      case int64_t{269}:
      {
        return xa_enc_vex_yyy_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{0},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{249}:
                {
                  return int64_t{251};
                }
                case int64_t{250}:
                {
                  return int64_t{219};
                }
                case int64_t{251}:
                {
                  return int64_t{244};
                }
                case int64_t{268}:
                {
                  return int64_t{100};
                }
                case int64_t{269}:
                {
                  return int64_t{102};
                }
                default: break;
              }
            }
            return int64_t{108};
          }(),
          d,
          s,
          xa_chk_reg16(al_nth(int64_t{3}, ins), "avx2-int"),
          acc
        );
      }
      case int64_t{253}:
      case int64_t{254}:
      {
        const auto b1 = xa_vex_b1(int64_t{0}, xa_reg_hi(s), int64_t{1});
        const auto b2 = xa_vex_b2_pp(int64_t{0}, d, int64_t{1}, int64_t{1});
        const auto mrm = xa_modrm(int64_t{3}, ((op == int64_t{253}) ? int64_t{2} : int64_t{6}), xa_reg_lo(s));
        const auto ib = xa_chk_u8(al_nth(int64_t{3}, ins), "vpsrlq/vpsllq");
        return al_cons(xa_pk6(int64_t{196}, b1, b2, int64_t{115}, mrm, ib), acc);
      }
      case int64_t{255}:
      {
        const auto b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s), int64_t{1});
        const auto b2 = xa_vex_b2_pp(int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1});
        const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
        const auto ib = xa_chk_u8(al_nth(int64_t{3}, ins), "vpshufd");
        return al_cons(xa_pk6(int64_t{196}, b1, b2, int64_t{112}, mrm, ib), acc);
      }
      case int64_t{256}:
      {
        return xa_enc_vex_yy_pp_raw(int64_t{2}, int64_t{1}, int64_t{89}, d, s, acc);
      }
      case int64_t{257}:
      {
        const auto s2 = xa_chk_reg16(al_nth(int64_t{3}, ins), "vinserti128");
        const auto ib = xa_chk_u1(al_nth(int64_t{4}, ins), "vinserti128");
        const auto b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), int64_t{3});
        const auto b2 = xa_vex_b2_pp(int64_t{0}, s, int64_t{1}, int64_t{1});
        const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s2));
        return al_cons(xa_pk6(int64_t{196}, b1, b2, int64_t{56}, mrm, ib), acc);
      }
      case int64_t{258}:
      {
        const auto ib = xa_chk_u1(al_nth(int64_t{3}, ins), "vextracti128");
        const auto b1 = xa_vex_b1(xa_reg_hi(s), xa_reg_hi(d), int64_t{3});
        const auto b2 = xa_vex_b2_pp(int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1});
        const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(s), xa_reg_lo(d));
        return al_cons(xa_pk6(int64_t{196}, b1, b2, int64_t{57}, mrm, ib), acc);
      }
      case int64_t{259}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{110},
          d,
          int64_t{0},
          s,
          acc
        );
      }
      case int64_t{260}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{126},
          s,
          int64_t{0},
          d,
          acc
        );
      }
      case int64_t{264}:
      {
        const auto s2 = xa_chk_reg16(al_nth(int64_t{3}, ins), "vpmullq");
        const auto b1 = (int64_t{82} | (al_shl(al_fx_sub(int64_t{1}, xa_reg_hi(d)), int64_t{7}) | al_shl(al_fx_sub(int64_t{1}, xa_reg_hi(s2)), int64_t{5})));
        return al_cons(xa_pk6(
          int64_t{98},
          b1,
          (int64_t{133} | al_shl(al_fx_sub(int64_t{15}, s), int64_t{3})),
          int64_t{40},
          int64_t{64},
          xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s2))
        ), acc);
      }
      case int64_t{265}:
      {
        const auto ib = xa_chk_u8(al_nth(int64_t{3}, ins), "vprolq");
        const auto b1 = (int64_t{209} | al_shl(al_fx_sub(int64_t{1}, xa_reg_hi(s)), int64_t{5}));
        return al_cons(xa_pk1(ib), al_cons(xa_pk6(
          int64_t{98},
          b1,
          (int64_t{133} | al_shl(al_fx_sub(int64_t{15}, d), int64_t{3})),
          int64_t{40},
          int64_t{114},
          xa_modrm(int64_t{3}, int64_t{1}, xa_reg_lo(s))
        ), acc));
      }
      case int64_t{270}:
      {
        const auto s2 = xa_chk_reg16(al_nth(int64_t{3}, ins), "vcmppd");
        const auto ib = al_nth(int64_t{4}, ins);
        if (al_is_int(ib) && (!al_is_f64(ib)) && (ib >= int64_t{0}) && (ib <= int64_t{31})) {
          return al_cons(xa_pk6(
            int64_t{196},
            xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), int64_t{1}),
            xa_vex_b2_pp(int64_t{0}, s, int64_t{1}, int64_t{1}),
            int64_t{194},
            xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s2)),
            ib
          ), acc);
        } else {
          throw std::runtime_error(al_str(al_cat("vcmppd: predicate imm8 out of range 0..31: ", al_str(ib))));
        }
      }
      case int64_t{271}:
      case int64_t{272}:
      {
        return xa_enc_vex_yy_pp_raw(
          int64_t{1},
          ((op == int64_t{271}) ? int64_t{0} : int64_t{1}),
          int64_t{80},
          d,
          s,
          acc
        );
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_avx2_int(auto op, auto ins) {
  const auto d = xa_chk_reg16(al_nth(int64_t{1}, ins), "avx2-int");
  const auto s = xa_chk_reg16(al_nth(int64_t{2}, ins), "avx2-int");
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{264}:
      case int64_t{268}:
      case int64_t{269}:
      {
        return xa_gas_yyy(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{249}:
                {
                  return "  vpsubq ";
                }
                case int64_t{250}:
                {
                  return "  vpand ";
                }
                case int64_t{251}:
                {
                  return "  vpmuludq ";
                }
                case int64_t{264}:
                {
                  return "  vpmullq ";
                }
                case int64_t{268}:
                {
                  return "  vpcmpgtb ";
                }
                case int64_t{269}:
                {
                  return "  vpcmpgtd ";
                }
                default: break;
              }
            }
            return "  vpunpcklqdq ";
          }(),
          d,
          s,
          xa_chk_reg16(al_nth(int64_t{3}, ins), "avx2-int")
        );
      }
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{265}:
      {
        return xa_cat5(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{253}:
                {
                  return "  vpsrlq ";
                }
                case int64_t{254}:
                {
                  return "  vpsllq ";
                }
                case int64_t{265}:
                {
                  return "  vprolq ";
                }
                default: break;
              }
            }
            return "  vpshufd ";
          }(),
          xa_ymm_name(d),
          ", ",
          xa_ymm_name(s),
          xa_cat3(", ", al_str(xa_chk_u8(al_nth(int64_t{3}, ins), "avx2-int")), "\n")
        );
      }
      case int64_t{256}:
      {
        return xa_cat5("  vpbroadcastq ", xa_ymm_name(d), ", ", xa_xmm_name(s), "\n");
      }
      case int64_t{257}:
      {
        return xa_cat5(
          "  vinserti128 ",
          xa_ymm_name(d),
          ", ",
          xa_ymm_name(s),
          xa_cat5(
            ", ",
            xa_xmm_name(xa_chk_reg16(al_nth(int64_t{3}, ins), "vinserti128")),
            ", ",
            al_str(xa_chk_u1(al_nth(int64_t{4}, ins), "vinserti128")),
            "\n"
          )
        );
      }
      case int64_t{258}:
      {
        return xa_cat5(
          "  vextracti128 ",
          xa_xmm_name(d),
          ", ",
          xa_ymm_name(s),
          xa_cat3(", ", al_str(xa_chk_u1(al_nth(int64_t{3}, ins), "vextracti128")), "\n")
        );
      }
      case int64_t{259}:
      {
        return xa_cat5("  vmovq ", xa_xmm_name(d), ", ", xa_reg_name(s), "\n");
      }
      case int64_t{260}:
      {
        return xa_cat5("  vmovq ", xa_reg_name(d), ", ", xa_xmm_name(s), "\n");
      }
      case int64_t{270}:
      {
        const auto ib = al_nth(int64_t{4}, ins);
        if (al_is_int(ib) && (!al_is_f64(ib)) && (ib >= int64_t{0}) && (ib <= int64_t{31})) {
          return xa_cat5(
            "  vcmppd ",
            xa_ymm_name(d),
            ", ",
            xa_ymm_name(s),
            xa_cat5(
              ", ",
              xa_ymm_name(xa_chk_reg16(al_nth(int64_t{3}, ins), "vcmppd")),
              ", ",
              al_str(ib),
              "\n"
            )
          );
        } else {
          throw std::runtime_error(al_str(al_cat("vcmppd: predicate imm8 out of range 0..31: ", al_str(ib))));
        }
      }
      case int64_t{271}:
      case int64_t{272}:
      {
        return xa_cat5(
          ((op == int64_t{271}) ? "  vmovmskps " : "  vmovmskpd "),
          xa_reg32_name(d),
          ", ",
          xa_ymm_name(s),
          "\n"
        );
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r.
[[nodiscard]] AlVal xa_enc_gsbase_raw(auto ext, auto r, auto acc) {
  return al_cons(xa_pk5(
    int64_t{243},
    xa_rex_b(xa_reg_hi(r)),
    int64_t{15},
    int64_t{174},
    xa_modrm(int64_t{3}, ext, xa_reg_lo(r))
  ), acc);
}

/// Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8.
[[nodiscard]] AlVal xa_enc_jmps_raw_to(auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto dst = xa_lookup_label(lbl, lbls);
  const auto nxt = al_fx_add(vaddr, int64_t{2});
  const auto rel = al_fx_sub(dst, nxt);
  if (al_is_null(xa_i8_fits(rel))) {
    throw std::runtime_error(al_str(al_cat("Short jmp out of range: ", xa_gas_lbl(lbl))));
  } else {
    return al_cons(xa_pk2(int64_t{235}, rel), acc);
  }
}

/// Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8.
[[nodiscard]] AlVal xa_enc_jccs_raw(auto cc, auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto ccnum = xa_cc_code(cc);
  const auto dst = xa_lookup_label(lbl, lbls);
  const auto nxt = al_fx_add(vaddr, int64_t{2});
  const auto rel = al_fx_sub(dst, nxt);
  if (al_is_null(xa_i8_fits(rel))) {
    throw std::runtime_error(al_str(al_cat("Short jcc out of range: ", xa_gas_lbl(lbl))));
  } else {
    const auto opc = al_fx_add(int64_t{112}, ccnum);
    return al_cons(xa_pk2(opc, rel), acc);
  }
}

/// Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address.
[[nodiscard]] AlVal xa_enc_rel5_dst(auto opc, auto lbl, auto dst, auto vaddr, auto acc) {
  const auto nxt = al_fx_add(vaddr, int64_t{5});
  const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, nxt), lbl);
  return al_cons((int64_t{360287970189639680LL} | (opc | al_shl((rel & int64_t{4294967295LL}), int64_t{8}))), acc);
}

/// Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr.
[[nodiscard]] AlVal xa_enc_rel5_raw(auto opc, auto lbl, auto vaddr, auto lbls, auto acc) {
  return xa_enc_rel5_dst(opc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc);
}

/// Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address.
[[nodiscard]] AlVal xa_enc_jcc_dst(auto cc, auto lbl, auto dst, auto vaddr, auto acc) {
  const auto ccnum = xa_cc_code(cc);
  const auto nxt = al_fx_add(vaddr, int64_t{6});
  const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, nxt), lbl);
  return al_cons((int64_t{432345564227567631LL} | (al_shl(al_fx_add(int64_t{128}, ccnum), int64_t{8}) | al_shl((rel & int64_t{4294967295LL}), int64_t{16}))), acc);
}

/// Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr.
[[nodiscard]] AlVal xa_enc_jcc_raw(auto cc, auto lbl, auto vaddr, auto lbls, auto acc) {
  return xa_enc_jcc_dst(cc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc);
}

/// Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM).
[[nodiscard]] AlVal xa_enc_movrr32_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{0}, xa_reg_hi(src), int64_t{0}, xa_reg_hi(dst));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(src), xa_reg_lo(dst));
  return al_cons(xa_pk3(rex, int64_t{137}, mrm), acc);
}

/// Emit a 32-bit XOR with only the REX bits needed to address extended registers.
[[nodiscard]] AlVal xa_enc_xorrr32_raw(auto dst, auto src, auto acc) {
  const auto r = xa_reg_hi(src);
  const auto b = xa_reg_hi(dst);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(src), xa_reg_lo(dst));
  if ((r | b) == int64_t{0}) {
    return al_cons(xa_pk2(int64_t{49}, mrm), acc);
  } else {
    return al_cons(xa_pk3(xa_rex(int64_t{0}, r, int64_t{0}, b), int64_t{49}, mrm), acc);
  }
}

/// Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits.
[[nodiscard]] AlVal xa_chk_reg16(auto r, auto what) {
  if (al_is_int(r) && (!al_is_f64(r)) && (r >= int64_t{0}) && (r <= int64_t{15})) {
    return r;
  } else {
    throw std::runtime_error(al_str(al_cat(what, ": register out of range 0..15: ", al_str(r))));
  }
}

/// 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
/// Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
[[nodiscard]] AlVal xa_enc_ror32_raw(auto dst, auto cnt, auto acc) {
  const auto d = xa_chk_reg16(dst, "ror-ri32");
  const auto mrm = xa_modrm(int64_t{3}, int64_t{1}, xa_reg_lo(d));
  const auto c = xa_chk_shift(cnt);
  if (xa_reg_hi(d) == int64_t{1}) {
    return al_cons(xa_pk4(int64_t{65}, int64_t{193}, mrm, c), acc);
  } else {
    return al_cons(xa_pk3(int64_t{193}, mrm, c), acc);
  }
}

/// Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom.
[[nodiscard]] AlVal xa_enc_ror64_raw(auto dst, auto cnt, auto acc) {
  const auto d = xa_chk_reg16(dst, "ror-ri64");
  const auto mrm = xa_modrm(int64_t{3}, int64_t{1}, xa_reg_lo(d));
  if ((cnt >= int64_t{0}) && (cnt <= int64_t{63})) {
    return al_cons(xa_pk4(xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(d)), int64_t{193}, mrm, cnt), acc);
  } else {
    throw std::runtime_error(al_str(al_cat("ror-ri64: rotate count out of range 0..63: ", al_str(cnt))));
  }
}

/// Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions.
[[nodiscard]] AlVal xa_enc_bswap32_raw(auto dst, auto acc) {
  const auto d = xa_chk_reg16(dst, "bswap32");
  if (xa_reg_hi(d) == int64_t{1}) {
    return al_cons(xa_pk3(int64_t{65}, int64_t{15}, al_fx_add(int64_t{200}, xa_reg_lo(d))), acc);
  } else {
    return al_cons(xa_pk2(int64_t{15}, al_fx_add(int64_t{200}, xa_reg_lo(d))), acc);
  }
}

/// Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions.
[[nodiscard]] AlVal xa_enc_bswap64_raw(auto dst, auto acc) {
  const auto d = xa_chk_reg16(dst, "bswap64");
  return al_cons(xa_pk3(
    al_fx_add(int64_t{72}, xa_reg_hi(d)),
    int64_t{15},
    al_fx_add(int64_t{200}, xa_reg_lo(d))
  ), acc);
}

/// mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15
[[nodiscard]] AlVal xa_enc_memop32_raw(auto opc, auto r, auto base, auto disp, auto acc) {
  const auto rr = xa_chk_reg16(r, "mov r32,[m]");
  const auto bb = xa_chk_reg16(base, "mov r32,[m]");
  if ((xa_reg_hi(rr) == int64_t{0}) && (xa_reg_hi(bb) == int64_t{0})) {
    return xa_enc_memop32_nr(opc, rr, bb, disp, acc);
  } else {
    return xa_enc_memop_raw(int64_t{0}, opc, rr, bb, disp, acc);
  }
}

/// Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi.
[[nodiscard]] AlVal xa_enc_memop32_nr(auto opc, auto r, auto base, auto disp, auto acc) {
  const auto rl = xa_reg_lo(r);
  const auto bl = xa_reg_lo(base);
  const auto hassib = al_equal(bl, int64_t{4});
  if (al_equal(disp, int64_t{0}) && (!(al_equal(bl, int64_t{5})))) {
    if (al_truthy(hassib)) {
      return al_cons(xa_pk3(opc, xa_modrm(int64_t{0}, rl, bl), int64_t{36}), acc);
    } else {
      return al_cons(xa_pk2(opc, xa_modrm(int64_t{0}, rl, bl)), acc);
    }
  } else if (al_truthy(xa_i8_fits(disp))) {
    if (al_truthy(hassib)) {
      return al_cons(xa_pk4(opc, xa_modrm(int64_t{1}, rl, bl), int64_t{36}, disp), acc);
    } else {
      return al_cons(xa_pk3(opc, xa_modrm(int64_t{1}, rl, bl), disp), acc);
    }
  } else {
    const auto d32 = xa_chk_i32(disp, "mem32");
    if (al_truthy(hassib)) {
      return al_cons(xa_pk1_u32(int64_t{36}, d32), al_cons(xa_pk2(opc, xa_modrm(int64_t{2}, rl, bl)), acc));
    } else {
      return al_cons(xa_pk2_u32(opc, xa_modrm(int64_t{2}, rl, bl), d32), acc);
    }
  }
}

/// Validate that a 32-bit rotate immediate lies in 0..31 before encoding.
[[nodiscard]] AlVal xa_chk_shift(auto n) {
  if ((n >= int64_t{0}) && (n <= int64_t{31})) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("ror-ri32: rotate count out of range 0..31: ", al_str(n))));
  }
}

/// Encode 64-bit variable shift by cl (REX.W 0xD3 /ext).
[[nodiscard]] AlVal xa_enc_shiftcl_raw(auto ext, auto dst, auto acc) {
  const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(dst));
  const auto mrm = xa_modrm(int64_t{3}, ext, xa_reg_lo(dst));
  return al_cons(xa_pk3(rex, int64_t{211}, mrm), acc);
}

/// Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15.
[[nodiscard]] AlVal xa_enc_pushpop_raw(auto baseop, auto r, auto acc) {
  const auto opb = al_fx_add(baseop, xa_reg_lo(r));
  if (xa_reg_hi(r) == int64_t{1}) {
    return al_cons(xa_pk2(int64_t{65}, opb), acc);
  } else {
    return al_cons(xa_pk1(opb), acc);
  }
}

/// Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32.
[[nodiscard]] AlVal xa_enc_pushi_raw(auto imm, auto acc) {
  if (al_truthy(xa_i8_fits(imm))) {
    return al_cons(xa_pk2(int64_t{106}, imm), acc);
  } else {
    return al_cons(xa_pk1_u32(int64_t{104}, xa_chk_i32(imm, "push-i")), acc);
  }
}

/// Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15.
[[nodiscard]] AlVal xa_enc_regff_raw(auto ext, auto r, auto acc) {
  const auto mrm = xa_modrm(int64_t{3}, ext, xa_reg_lo(r));
  if (xa_reg_hi(r) == int64_t{1}) {
    return al_cons(xa_pk3(int64_t{65}, int64_t{255}, mrm), acc);
  } else {
    return al_cons(xa_pk2(int64_t{255}, mrm), acc);
  }
}

/// Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM).
[[nodiscard]] AlVal xa_enc_cmovcc_raw(auto cc, auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto opc2 = (int64_t{64} + xa_cc_code(cc));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk4(rex, int64_t{15}, opc2, mrm), acc);
}

/// Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32).
[[nodiscard]] AlVal xa_enc_imulrri_raw(auto dst, auto src, auto imm, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  if (al_truthy(xa_i8_fits(imm))) {
    return al_cons(xa_pk4(rex, int64_t{107}, mrm, imm), acc);
  } else {
    return al_cons(xa_pk3_u32(rex, int64_t{105}, mrm, xa_chk_i32(imm, "imul-rri")), acc);
  }
}

/// Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts.
[[nodiscard]] AlVal xa_enc_bsf_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk4(rex, int64_t{15}, int64_t{188}, mrm), acc);
}

/// Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
/// so the backend only selects it for an `l.ctz` operand proven nonzero.
[[nodiscard]] AlVal xa_enc_tzcnt_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk5(int64_t{243}, rex, int64_t{15}, int64_t{188}, mrm), acc);
}

/// Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ.
[[nodiscard]] AlVal xa_enc_bsr_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk4(rex, int64_t{15}, int64_t{189}, mrm), acc);
}

/// Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd).
[[nodiscard]] AlVal xa_enc_pfx_rexw_xr_raw(auto pfx, auto opc2, auto xmm, auto gpr, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(xmm), int64_t{0}, xa_reg_hi(gpr));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(xmm), xa_reg_lo(gpr));
  return al_cons(xa_pk5(pfx, rex, int64_t{15}, opc2, mrm), acc);
}

/// Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX.
[[nodiscard]] AlVal xa_enc_pfx_xmem_raw(auto pfx, auto opc2, auto xmm, auto base, auto disp, auto acc) {
  const auto x = xa_chk_reg16(xmm, "pfx-xmem");
  const auto b = xa_chk_reg16(base, "pfx-xmem");
  const auto xhi = xa_reg_hi(x);
  const auto bhi = xa_reg_hi(b);
  const auto xlo = xa_reg_lo(x);
  const auto blo = xa_reg_lo(b);
  const auto a1 = al_if(((xhi == int64_t{1}) || (bhi == int64_t{1})), [&]() { return al_cons(xa_pk4(pfx, xa_rex(int64_t{0}, xhi, int64_t{0}, bhi), int64_t{15}, opc2), acc); }, [&]() { return al_cons(xa_pk3(pfx, int64_t{15}, opc2), acc); });
  return xa_enc_mem_tail_raw(xlo, blo, disp, a1);
}

/// Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]).
[[nodiscard]] AlVal xa_enc_movdquxm_raw(auto xmm, auto base, auto disp, auto acc) {
  return xa_enc_pfx_xmem_raw(int64_t{243}, int64_t{111}, xmm, base, disp, acc);
}

/// Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX.
[[nodiscard]] AlVal xa_enc_xx_raw(auto pfx, auto opc2, auto xdst, auto xsrc, auto acc) {
  const auto d = xa_chk_reg16(xdst, "xx");
  const auto s = xa_chk_reg16(xsrc, "xx");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk5(pfx, xa_rex(int64_t{0}, dhi, int64_t{0}, shi), int64_t{15}, opc2, mrm), acc);
  } else {
    return al_cons(xa_pk4(pfx, int64_t{15}, opc2, mrm), acc);
  }
}

/// Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions.
[[nodiscard]] AlVal xa_chk_u8(auto n, auto what) {
  if (al_is_int(n) && (!al_is_f64(n)) && (n >= int64_t{0}) && (n <= int64_t{255})) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid u8 immediate in ", what, ": ", al_str(n))));
  }
}

/// Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8).
[[nodiscard]] AlVal xa_enc_xxi_raw(auto pfx, auto opc2, auto xdst, auto xsrc, auto imm8, auto acc) {
  const auto d = xa_chk_reg16(xdst, "xxi");
  const auto s = xa_chk_reg16(xsrc, "xxi");
  const auto ib = xa_chk_u8(imm8, "xxi");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk6(pfx, xa_rex(int64_t{0}, dhi, int64_t{0}, shi), int64_t{15}, opc2, mrm, ib), acc);
  } else {
    return al_cons(xa_pk5(pfx, int64_t{15}, opc2, mrm, ib), acc);
  }
}

/// Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM).
[[nodiscard]] AlVal xa_enc_pfx_0f38_xx_raw(auto pfx, auto opc3, auto xdst, auto xsrc, auto acc) {
  const auto d = xa_chk_reg16(xdst, "pfx-0f38");
  const auto s = xa_chk_reg16(xsrc, "pfx-0f38");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk6(
      pfx,
      xa_rex(int64_t{0}, dhi, int64_t{0}, shi),
      int64_t{15},
      int64_t{56},
      opc3,
      mrm
    ), acc);
  } else {
    return al_cons(xa_pk5(pfx, int64_t{15}, int64_t{56}, opc3, mrm), acc);
  }
}

/// Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8).
[[nodiscard]] AlVal xa_enc_pfx_0f3a_xxi_raw(auto pfx, auto opc3, auto xdst, auto xsrc, auto imm8, auto acc) {
  const auto d = xa_chk_reg16(xdst, "pfx-0f3a");
  const auto s = xa_chk_reg16(xsrc, "pfx-0f3a");
  const auto ib = xa_chk_u8(imm8, "pfx-0f3a");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk1(ib), al_cons(xa_pk6(
      pfx,
      xa_rex(int64_t{0}, dhi, int64_t{0}, shi),
      int64_t{15},
      int64_t{58},
      opc3,
      mrm
    ), acc));
  } else {
    return al_cons(xa_pk6(pfx, int64_t{15}, int64_t{58}, opc3, mrm, ib), acc);
  }
}

/// Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
[[nodiscard]] AlVal xa_enc_0f38_xx_raw(auto opc3, auto xdst, auto xsrc, auto acc) {
  const auto d = xa_chk_reg16(xdst, "0f38-xx");
  const auto s = xa_chk_reg16(xsrc, "0f38-xx");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk5(xa_rex(int64_t{0}, dhi, int64_t{0}, shi), int64_t{15}, int64_t{56}, opc3, mrm), acc);
  } else {
    return al_cons(xa_pk4(int64_t{15}, int64_t{56}, opc3, mrm), acc);
  }
}

/// Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4).
[[nodiscard]] AlVal xa_enc_0f3a_xxi_raw(auto opc3, auto xdst, auto xsrc, auto imm8, auto acc) {
  const auto d = xa_chk_reg16(xdst, "0f3a-xxi");
  const auto s = xa_chk_reg16(xsrc, "0f3a-xxi");
  const auto ib = xa_chk_u8(imm8, "0f3a-xxi");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk6(
      xa_rex(int64_t{0}, dhi, int64_t{0}, shi),
      int64_t{15},
      int64_t{58},
      opc3,
      mrm,
      ib
    ), acc);
  } else {
    return al_cons(xa_pk5(int64_t{15}, int64_t{58}, opc3, mrm, ib), acc);
  }
}

/// Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps).
[[nodiscard]] AlVal xa_enc_0f_xx_raw(auto opc2, auto xdst, auto xsrc, auto acc) {
  const auto d = xa_chk_reg16(xdst, "0f-xx");
  const auto s = xa_chk_reg16(xsrc, "0f-xx");
  const auto dhi = xa_reg_hi(d);
  const auto shi = xa_reg_hi(s);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(s));
  if ((dhi == int64_t{1}) || (shi == int64_t{1})) {
    return al_cons(xa_pk4(xa_rex(int64_t{0}, dhi, int64_t{0}, shi), int64_t{15}, opc2, mrm), acc);
  } else {
    return al_cons(xa_pk3(int64_t{15}, opc2, mrm), acc);
  }
}

/// Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits.
[[nodiscard]] AlVal xa_enc_pmovmskb_raw(auto gpr, auto xsrc, auto acc) {
  const auto ghi = xa_reg_hi(gpr);
  const auto xhi = xa_reg_hi(xsrc);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(gpr), xa_reg_lo(xsrc));
  if ((ghi == int64_t{1}) || (xhi == int64_t{1})) {
    return al_cons(xa_pk5(
      int64_t{102},
      xa_rex(int64_t{0}, ghi, int64_t{0}, xhi),
      int64_t{15},
      int64_t{215},
      mrm
    ), acc);
  } else {
    return al_cons(xa_pk4(int64_t{102}, int64_t{15}, int64_t{215}, mrm), acc);
  }
}

/// Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM).
[[nodiscard]] AlVal xa_enc_cvttsd2si_raw(auto gpr, auto xmm, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(gpr), int64_t{0}, xa_reg_hi(xmm));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(gpr), xa_reg_lo(xmm));
  return al_cons(xa_pk5(int64_t{242}, rex, int64_t{15}, int64_t{44}, mrm), acc);
}

/// Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension.
[[nodiscard]] AlVal xa_vex_b1(auto r, auto b, auto m5) {
  return ((al_shl(al_fx_sub(int64_t{1}, r), int64_t{7}) | int64_t{64}) | (al_shl(al_fx_sub(int64_t{1}, b), int64_t{5}) | m5));
}

/// Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA.
[[nodiscard]] AlVal xa_vex_b2_pp(auto w, auto vreg, auto l, auto pp) {
  return (al_shl(w, int64_t{7}) | (al_shl(al_fx_sub(int64_t{15}, (vreg & int64_t{15})), int64_t{3}) | (al_shl(l, int64_t{2}) | pp)));
}

/// Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops.
[[nodiscard]] AlVal xa_vex_b2(auto w, auto vreg) {
  return xa_vex_b2_pp(w, vreg, int64_t{1}, int64_t{1});
}

/// Encode a 3-operand VEX register instruction with the selected vector length.
[[nodiscard]] AlVal xa_enc_vex_rrr_pp_raw(auto m5, auto pp, auto w, auto l, auto opc, auto dst, auto src1, auto src2, auto acc) {
  const auto b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src2), m5);
  const auto b2 = xa_vex_b2_pp(w, src1, l, pp);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src2));
  return al_cons(xa_pk5(int64_t{196}, b1, b2, opc, mrm), acc);
}

/// Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM).
[[nodiscard]] AlVal xa_enc_vex_yyy_pp_raw(auto m5, auto pp, auto w, auto opc, auto ydst, auto ysrc1, auto ysrc2, auto acc) {
  return xa_enc_vex_rrr_pp_raw(m5, pp, w, int64_t{1}, opc, ydst, ysrc1, ysrc2, acc);
}

/// Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1).
[[nodiscard]] AlVal xa_enc_vex_yyy_raw(auto m5, auto w, auto opc, auto ydst, auto ysrc1, auto ysrc2, auto acc) {
  return xa_enc_vex_yyy_pp_raw(m5, int64_t{1}, w, opc, ydst, ysrc1, ysrc2, acc);
}

/// Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail.
[[nodiscard]] AlVal xa_enc_vex_ymem_pp_raw(auto m5, auto pp, auto opc, auto yreg, auto base, auto disp, auto acc) {
  const auto b1 = xa_vex_b1(xa_reg_hi(yreg), xa_reg_hi(base), m5);
  const auto b2 = xa_vex_b2_pp(int64_t{0}, int64_t{0}, int64_t{1}, pp);
  const auto a1 = al_cons(xa_pk4(int64_t{196}, b1, b2, opc), acc);
  return xa_enc_mem_tail_raw(xa_reg_lo(yreg), xa_reg_lo(base), disp, a1);
}

/// Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1).
[[nodiscard]] AlVal xa_enc_vex_ymem_raw(auto m5, auto opc, auto yreg, auto base, auto disp, auto acc) {
  return xa_enc_vex_ymem_pp_raw(m5, int64_t{1}, opc, yreg, base, disp, acc);
}

/// Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0.
[[nodiscard]] AlVal xa_enc_vex_yy_pp_raw(auto m5, auto pp, auto opc, auto dst, auto src, auto acc) {
  const auto b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src), m5);
  const auto b2 = xa_vex_b2_pp(int64_t{0}, int64_t{0}, int64_t{1}, pp);
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk5(int64_t{196}, b1, b2, opc, mrm), acc);
}

/// Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands.
[[nodiscard]] AlVal xa_enc_fpx_raw(auto op, auto ins, auto acc) {
  const auto d = xa_chk_reg16(al_nth(int64_t{1}, ins), "fpx");
  const auto s = al_nth(int64_t{2}, ins);
  const auto u = al_nth(int64_t{3}, ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{215}:
      case int64_t{216}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          ((op == int64_t{215}) ? int64_t{1} : int64_t{0}),
          int64_t{0},
          int64_t{189},
          d,
          xa_chk_reg16(s, "vfnmadd231"),
          xa_chk_reg16(u, "vfnmadd231"),
          acc
        );
      }
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{222}:
      case int64_t{224}:
      {
        return xa_enc_xx_raw(
          int64_t{102},
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{217}:
                {
                  return int64_t{245};
                }
                case int64_t{218}:
                {
                  return int64_t{96};
                }
                case int64_t{219}:
                {
                  return int64_t{104};
                }
                case int64_t{222}:
                {
                  return int64_t{107};
                }
                default: break;
              }
            }
            return int64_t{223};
          }(),
          d,
          s,
          acc
        );
      }
      case int64_t{220}:
      {
        const auto imm = xa_chk_u8(s, "psraw");
        const auto m = xa_modrm(int64_t{3}, int64_t{4}, xa_reg_lo(d));
        if (d >= int64_t{8}) {
          return al_cons(xa_pk6(int64_t{102}, int64_t{65}, int64_t{15}, int64_t{113}, m, imm), acc);
        } else {
          return al_cons(xa_pk5(int64_t{102}, int64_t{15}, int64_t{113}, m, imm), acc);
        }
      }
      case int64_t{221}:
      case int64_t{223}:
      {
        const auto r = xa_chk_reg16(s, "shufps/cmpps");
        const auto imm = xa_chk_u8(u, "shufps/cmpps");
        const auto opc = ((op == int64_t{221}) ? int64_t{198} : int64_t{194});
        const auto m = xa_modrm(int64_t{3}, xa_reg_lo(d), xa_reg_lo(r));
        if ((d >= int64_t{8}) || (r >= int64_t{8})) {
          return al_cons(xa_pk5(
            xa_rex(int64_t{0}, xa_reg_hi(d), int64_t{0}, xa_reg_hi(r)),
            int64_t{15},
            opc,
            m,
            imm
          ), acc);
        } else {
          return al_cons(xa_pk4(int64_t{15}, opc, m, imm), acc);
        }
      }
      case int64_t{225}:
      {
        return xa_enc_vex_rrr_pp_raw(
          int64_t{2},
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{19},
          d,
          int64_t{0},
          xa_chk_reg16(s, "vcvtph2ps"),
          acc
        );
      }
      default: break;
    }
  }
  const auto r = xa_chk_reg16(s, "vcvtps2ph");
  const auto b1 = xa_vex_b1(xa_reg_hi(r), xa_reg_hi(d), int64_t{3});
  const auto m = xa_modrm(int64_t{3}, xa_reg_lo(r), xa_reg_lo(d));
  if (al_equal(u, int64_t{0})) {
    return al_cons(xa_pk6(int64_t{196}, b1, int64_t{121}, int64_t{29}, m, int64_t{0}), acc);
  } else {
    throw std::runtime_error(al_str("vcvtps2ph requires the RNE immediate 0"));
  }
}

/// Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19).
[[nodiscard]] AlVal xa_enc_vextractf128_raw(auto xdst, auto ysrc, auto imm8, auto acc) {
  const auto b1 = xa_vex_b1(xa_reg_hi(ysrc), xa_reg_hi(xdst), int64_t{3});
  const auto b2 = xa_vex_b2(int64_t{0}, int64_t{0});
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(ysrc), xa_reg_lo(xdst));
  return al_cons(xa_pk6(int64_t{196}, b1, b2, int64_t{25}, mrm, (imm8 & int64_t{255})), acc);
}

/// Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields.
[[nodiscard]] AlVal xa_enc_alurr_raw(auto ins, auto op, auto acc) {
  const auto operands = al_tail(ins);
  return al_cons(xa_enc_rr_word(xa_alu_rr_opcode(op), al_head(operands), al_head(al_tail(operands))), acc);
}

/// Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address.
[[nodiscard]] AlVal xa_enc_ripop_dst(auto opc, auto r, auto lbl, auto dst, auto vaddr, auto acc) {
  const auto rex = xa_rex_w1(xa_reg_hi(r), int64_t{0});
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{5});
  const auto nxt = al_fx_add(vaddr, int64_t{7});
  const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, nxt), lbl);
  return al_cons((int64_t{504403158265495552LL} | (rex | (al_shl(opc, int64_t{8}) | (al_shl(mrm, int64_t{16}) | al_shl((rel & int64_t{4294967295LL}), int64_t{24}))))), acc);
}

/// Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32).
[[nodiscard]] AlVal xa_enc_ripop_raw(auto opc, auto r, auto lbl, auto vaddr, auto lbls, auto acc) {
  return xa_enc_ripop_dst(opc, r, lbl, xa_lookup_label(lbl, lbls), vaddr, acc);
}

/// Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target.
[[nodiscard]] AlVal xa_enc_movdqu_xrip_dst(auto xmm, auto lbl, auto dst, auto vaddr, auto acc) {
  const auto x = xa_chk_reg16(xmm, "movdqu-xrip");
  const auto hi = xa_reg_hi(x);
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(x), int64_t{5});
  const auto sz = ((hi == int64_t{1}) ? int64_t{9} : int64_t{8});
  const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, al_fx_add(vaddr, sz)), lbl);
  const auto pfx = al_if((hi == int64_t{1}), [&]() { return xa_pk5(int64_t{243}, int64_t{68}, int64_t{15}, int64_t{111}, mrm); }, [&]() { return xa_pk4(int64_t{243}, int64_t{15}, int64_t{111}, mrm); });
  return al_cons(xa_pk_u32(rel), al_cons(pfx, acc));
}

/// Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`).
[[nodiscard]] AlVal xa_enc_movdqu_xrip_raw(auto xmm, auto lbl, auto vaddr, auto lbls, auto acc) {
  return xa_enc_movdqu_xrip_dst(xmm, lbl, xa_lookup_label(lbl, lbls), vaddr, acc);
}

/// Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15).
[[nodiscard]] AlVal xa_enc_movdqu_xrip_ext(auto xmm, auto acc) {
  const auto x = xa_chk_reg16(xmm, "movdqu-xrip");
  const auto hi = xa_reg_hi(x);
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(x), int64_t{5});
  const auto pfx = al_if((hi == int64_t{1}), [&]() { return xa_pk5(int64_t{243}, int64_t{68}, int64_t{15}, int64_t{111}, mrm); }, [&]() { return xa_pk4(int64_t{243}, int64_t{15}, int64_t{111}, mrm); });
  return al_cons(xa_pk_u32(int64_t{0}), al_cons(pfx, acc));
}

/// Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs.
[[nodiscard]] AlVal xa_enc_movri_raw(auto dst, auto imm, auto acc) {
  const auto hi = xa_reg_hi(dst);
  const auto dlo = xa_reg_lo(dst);
  if (al_truthy(xa_u32_fits(imm))) {
    return xa_enc_movri_u32(hi, dlo, imm, acc);
  } else {
    const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, hi);
    if (al_truthy(xa_i32_fits(imm))) {
      return al_cons(xa_pk3_u32(rex, int64_t{199}, xa_modrm(int64_t{3}, int64_t{0}, dlo), imm), acc);
    } else {
      const auto opb = (int64_t{184} + dlo);
      const auto a1 = al_cons(xa_pk2(rex, opb), acc);
      return xa_push_u64_raw(imm, a1);
    }
  }
}

/// Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR.
[[nodiscard]] AlVal xa_enc_movri_u32(auto hi, auto dlo, auto imm, auto acc) {
  const auto opb = (int64_t{184} + dlo);
  if (al_equal(hi, int64_t{1})) {
    return al_cons(xa_pk2_u32(int64_t{65}, opb, imm), acc);
  } else {
    return al_cons(xa_pk1_u32(opb, imm), acc);
  }
}

/// Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling.
[[nodiscard]] AlVal xa_enc_memop_raw(auto w, auto opc, auto r, auto base, auto disp, auto acc) {
  const auto rex = xa_rex(w, xa_reg_hi(r), int64_t{0}, xa_reg_hi(base));
  const auto rl = xa_reg_lo(r);
  const auto bl = xa_reg_lo(base);
  const auto hassib = al_equal(bl, int64_t{4});
  if (al_equal(disp, int64_t{0}) && (!(al_equal(bl, int64_t{5})))) {
    return xa_enc_mem0_raw(rex, opc, xa_modrm(int64_t{0}, rl, bl), hassib, acc);
  } else if (al_truthy(xa_i8_fits(disp))) {
    return xa_enc_mem8_raw(rex, opc, xa_modrm(int64_t{1}, rl, bl), hassib, disp, acc);
  } else {
    return xa_enc_mem32_raw(rex, opc, xa_modrm(int64_t{2}, rl, bl), hassib, disp, acc);
  }
}

/// Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12.
[[nodiscard]] AlVal xa_enc_mem0_raw(auto rex, auto opc, auto mrm, auto hassib, auto acc) {
  if (al_truthy(hassib)) {
    return al_cons(xa_pk4(rex, opc, mrm, int64_t{36}), acc);
  } else {
    return al_cons(xa_pk3(rex, opc, mrm), acc);
  }
}

/// Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte.
[[nodiscard]] AlVal xa_enc_mem8_raw(auto rex, auto opc, auto mrm, auto hassib, auto disp, auto acc) {
  if (al_truthy(hassib)) {
    return al_cons(xa_pk5(rex, opc, mrm, int64_t{36}, disp), acc);
  } else {
    return al_cons(xa_pk4(rex, opc, mrm, disp), acc);
  }
}

/// Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte.
[[nodiscard]] AlVal xa_enc_mem32_raw(auto rex, auto opc, auto mrm, auto hassib, auto disp, auto acc) {
  const auto d32 = xa_chk_i32(disp, "mem32");
  if (al_truthy(hassib)) {
    return al_cons(xa_pk1_u32(int64_t{36}, d32), al_cons(xa_pk3(rex, opc, mrm), acc));
  } else {
    return al_cons(xa_pk3_u32(rex, opc, mrm, d32), acc);
  }
}

/// Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM).
[[nodiscard]] AlVal xa_enc_popcnt_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk5(int64_t{243}, rex, int64_t{15}, int64_t{184}, mrm), acc);
}

/// Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32).
[[nodiscard]] AlVal xa_enc_gsop_raw(auto opc, auto r, auto off, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, int64_t{0});
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{4});
  const auto a1 = al_cons(xa_pk5(int64_t{101}, rex, opc, mrm, int64_t{37}), acc);
  return al_cons(xa_pk_u32(xa_chk_i32(off, "gs-offset")), a1);
}

/// Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode.
[[nodiscard]] AlVal xa_enc_mem_tail0_raw(auto rl, auto bl, auto hassib, auto acc) {
  const auto mrm = xa_modrm(int64_t{0}, rl, bl);
  if (al_truthy(hassib)) {
    return al_cons(xa_pk2(mrm, int64_t{36}), acc);
  } else {
    return al_cons(xa_pk1(mrm), acc);
  }
}

/// Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode.
[[nodiscard]] AlVal xa_enc_mem_tail8_raw(auto rl, auto bl, auto hassib, auto disp, auto acc) {
  const auto mrm = xa_modrm(int64_t{1}, rl, bl);
  if (al_truthy(hassib)) {
    return al_cons(xa_pk3(mrm, int64_t{36}, disp), acc);
  } else {
    return al_cons(xa_pk2(mrm, disp), acc);
  }
}

/// Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode.
[[nodiscard]] AlVal xa_enc_mem_tail32_raw(auto rl, auto bl, auto hassib, auto disp, auto acc) {
  const auto d32 = xa_chk_i32(disp, "mem-tail32");
  const auto mrm = xa_modrm(int64_t{2}, rl, bl);
  if (al_truthy(hassib)) {
    return al_cons(xa_pk2_u32(mrm, int64_t{36}, d32), acc);
  } else {
    return al_cons(xa_pk1_u32(mrm, d32), acc);
  }
}

/// Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops.
[[nodiscard]] AlVal xa_enc_mem_tail_raw(auto rl, auto bl, auto disp, auto acc) {
  const auto hassib = al_equal(bl, int64_t{4});
  if (al_equal(disp, int64_t{0}) && (!(al_equal(bl, int64_t{5})))) {
    return xa_enc_mem_tail0_raw(rl, bl, hassib, acc);
  } else if (al_truthy(xa_i8_fits(disp))) {
    return xa_enc_mem_tail8_raw(rl, bl, hassib, disp, acc);
  } else {
    return xa_enc_mem_tail32_raw(rl, bl, hassib, disp, acc);
  }
}

/// Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1).
[[nodiscard]] AlVal xa_enc_lock0f_raw(auto opc2, auto r, auto base, auto disp, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, xa_reg_hi(base));
  const auto rl = xa_reg_lo(r);
  const auto bl = xa_reg_lo(base);
  const auto a1 = al_cons(xa_pk4(int64_t{240}, rex, int64_t{15}, opc2), acc);
  return xa_enc_mem_tail_raw(rl, bl, disp, a1);
}

/// Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail).
[[nodiscard]] AlVal xa_enc_lockxchg_raw(auto r, auto base, auto disp, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, xa_reg_hi(base));
  const auto rl = xa_reg_lo(r);
  const auto bl = xa_reg_lo(base);
  const auto a1 = al_cons(xa_pk3(int64_t{240}, rex, int64_t{135}), acc);
  return xa_enc_mem_tail_raw(rl, bl, disp, a1);
}

/// Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq.
[[nodiscard]] AlVal xa_enc_movx_rm_raw(auto opc2, auto rd, auto base, auto disp, auto acc) {
  const auto r = xa_chk_reg16(rd, "movx-rm");
  const auto b = xa_chk_reg16(base, "movx-rm");
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, xa_reg_hi(b));
  const auto a1 = al_cons(xa_pk3(rex, int64_t{15}, opc2), acc);
  return xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1);
}

/// Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index.
[[nodiscard]] AlVal xa_enc_movzx_idx_disp_raw(auto opc2, auto r, auto base, auto idx, auto disp, auto acc) {
  if (al_equal(idx, int64_t{4})) {
    throw std::runtime_error(al_str("x86-64 SIB index cannot be rsp (reg 4)"));
  } else {
    const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base));
    const auto rl = xa_reg_lo(r);
    const auto bl = xa_reg_lo(base);
    const auto il = xa_reg_lo(idx);
    const auto sib = ((il * int64_t{8}) + bl);
    if (al_equal(disp, int64_t{0}) && (!(al_equal(bl, int64_t{5})))) {
      return al_cons(xa_pk5(rex, int64_t{15}, opc2, xa_modrm(int64_t{0}, rl, int64_t{4}), sib), acc);
    } else if (al_truthy(xa_i8_fits(disp))) {
      return al_cons(xa_pk3(xa_modrm(int64_t{1}, rl, int64_t{4}), sib, disp), al_cons(xa_pk3(rex, int64_t{15}, opc2), acc));
    } else {
      const auto d32 = xa_chk_i32(disp, "mz-idx32");
      return al_cons(xa_pk_u32(d32), al_cons(xa_pk5(rex, int64_t{15}, opc2, xa_modrm(int64_t{2}, rl, int64_t{4}), sib), acc));
    }
  }
}

/// Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3.
[[nodiscard]] AlVal xa_enc_idxop_disp_raw(auto w, auto opc, auto r, auto base, auto idx, auto sc, auto disp, auto acc) {
  if (al_equal(idx, int64_t{4})) {
    throw std::runtime_error(al_str("x86-64 SIB index cannot be rsp (reg 4)"));
  } else {
    [[maybe_unused]] const auto _sc = [&]() -> AlVal {
      if ((sc >= int64_t{0}) && (sc <= int64_t{3})) {
        return sc;
      } else {
        throw std::runtime_error(al_str(al_cat("Invalid SIB scale log2: ", al_str(sc))));
      }
    }();
    const auto rex = xa_rex(w, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base));
    const auto rl = xa_reg_lo(r);
    const auto bl = xa_reg_lo(base);
    const auto il = xa_reg_lo(idx);
    const auto sib = (((_sc * int64_t{64}) + (il * int64_t{8})) + bl);
    if (al_equal(disp, int64_t{0}) && (!(al_equal(bl, int64_t{5})))) {
      return al_cons(xa_pk4(rex, opc, xa_modrm(int64_t{0}, rl, int64_t{4}), sib), acc);
    } else if (al_truthy(xa_i8_fits(disp))) {
      return al_cons(xa_pk5(rex, opc, xa_modrm(int64_t{1}, rl, int64_t{4}), sib, disp), acc);
    } else {
      const auto d32 = xa_chk_i32(disp, "idxop-disp32");
      return al_cons(xa_pk_u32(d32), al_cons(xa_pk4(rex, opc, xa_modrm(int64_t{2}, rl, int64_t{4}), sib), acc));
    }
  }
}

/// Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
/// store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
/// a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
[[nodiscard]] AlVal xa_xidx_size(auto ins) {
  return al_fx_add([&]() -> AlVal {
    if (((al_head(ins) >= int64_t{210}) && (al_nth(int64_t{6}, ins) >= int64_t{2})) ||
      (al_nth(int64_t{1}, ins) >= int64_t{8}) ||
      (al_nth(int64_t{2}, ins) >= int64_t{8}) ||
      (al_nth(int64_t{3}, ins) >= int64_t{8})) {
      return int64_t{4};
    } else {
      return int64_t{3};
    }
  }(), xa_idx_disp_tail_len(
    al_if((al_head(ins) == int64_t{211}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); }),
    al_nth(int64_t{4}, ins)
  ));
}

/// Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
/// 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
/// rsp index is rejected and r12 is a legal index.
[[nodiscard]] AlVal xa_enc_pfx_xidx_raw(auto pfx, auto opc2, auto xmm, auto base, auto idx, auto sc, auto disp, auto acc) {
  const auto x = xa_chk_reg16(xmm, "pfx-xidx");
  const auto b = xa_chk_reg16(base, "pfx-xidx");
  const auto i = xa_chk_sib_idx(idx, sc);
  const auto rex = xa_rex(int64_t{0}, xa_reg_hi(x), xa_reg_hi(i), xa_reg_hi(b));
  return xa_enc_sib_tail_raw(
    xa_reg_lo(x),
    b,
    i,
    sc,
    disp,
    al_if((rex == int64_t{64}), [&]() { return al_cons(xa_pk3(pfx, int64_t{15}, opc2), acc); }, [&]() { return al_cons(xa_pk4(pfx, rex, int64_t{15}, opc2), acc); })
  );
}

/// Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3.
[[nodiscard]] AlVal xa_chk_sib_idx(auto idx, auto sc) {
  const auto i = xa_chk_reg16(idx, "sib-index");
  if (i == int64_t{4}) {
    throw std::runtime_error(al_str("x86-64 SIB index cannot be rsp (reg 4)"));
  } else if ((sc >= int64_t{0}) && (sc <= int64_t{3})) {
    return i;
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid SIB scale log2: ", al_str(sc))));
  }
}

/// Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
/// rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
[[nodiscard]] AlVal xa_enc_sib_tail_raw(auto rl, auto b, auto i, auto sc, auto disp, auto acc) {
  const auto bl = xa_reg_lo(b);
  const auto sib = al_fx_add(al_fx_add(al_fx_mul(sc, int64_t{64}), al_fx_mul(xa_reg_lo(i), int64_t{8})), xa_reg_lo(b));
  if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
    return al_cons(xa_pk2(xa_modrm(int64_t{0}, rl, int64_t{4}), sib), acc);
  } else if (al_truthy(xa_i8_fits(disp))) {
    return al_cons(xa_pk3(xa_modrm(int64_t{1}, rl, int64_t{4}), sib, disp), acc);
  } else {
    return al_cons(xa_pk_u32(xa_chk_i32(disp, "sib-disp32")), al_cons(xa_pk2(xa_modrm(int64_t{2}, rl, int64_t{4}), sib), acc));
  }
}

/// Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
/// movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
/// ~R, ~X and ~B; vvvv unused).
[[nodiscard]] AlVal xa_enc_vsib_raw(auto ins, auto acc) {
  const auto st_p = (al_head(ins) == int64_t{211});
  const auto x = al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
  const auto b = al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
  const auto i = al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); });
  const auto k = al_nth(int64_t{6}, ins);
  const auto opc = [&]() -> AlVal {
    if ((k & int64_t{1}) == int64_t{0}) {
      if (al_truthy(st_p)) {
        return int64_t{17};
      } else {
        return int64_t{16};
      }
    } else if (al_truthy(st_p)) {
      return int64_t{127};
    } else {
      return int64_t{111};
    }
  }();
  if (!((k >= int64_t{0}) && (k <= int64_t{3}))) {
    throw std::runtime_error(al_str(al_cat("Invalid SIB vector move kind (0..3): ", al_str(k))));
  } else if (k < int64_t{2}) {
    return xa_enc_pfx_xidx_raw(
      ((k == int64_t{0}) ? int64_t{102} : int64_t{243}),
      opc,
      x,
      b,
      i,
      al_nth(int64_t{5}, ins),
      al_nth(int64_t{4}, ins),
      acc
    );
  } else {
    const auto xc = xa_chk_reg16(x, "vsib");
    const auto bc = xa_chk_reg16(b, "vsib");
    const auto ic = xa_chk_sib_idx(i, al_nth(int64_t{5}, ins));
    return xa_enc_sib_tail_raw(
      xa_reg_lo(xc),
      bc,
      ic,
      al_nth(int64_t{5}, ins),
      al_nth(int64_t{4}, ins),
      al_cons(xa_pk4(
        int64_t{196},
        (xa_vex_b1(xa_reg_hi(xc), xa_reg_hi(bc), int64_t{1}) ^ al_shl(xa_reg_hi(ic), int64_t{6})),
        xa_vex_b2_pp(int64_t{0}, int64_t{0}, int64_t{1}, al_fx_sub(k, int64_t{1})),
        opc
      ), acc)
    );
  }
}

/// Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b.
[[nodiscard]] AlVal xa_enc_setcc_raw(auto cc, auto dst, auto acc) {
  const auto d = xa_chk_reg16(dst, "setcc");
  const auto opc2 = al_fx_add(int64_t{144}, xa_cc_code(cc));
  const auto mrm = xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(d));
  if (d <= int64_t{3}) {
    return al_cons(xa_pk3(int64_t{15}, opc2, mrm), acc);
  } else if (d <= int64_t{7}) {
    return al_cons(xa_pk4(int64_t{64}, int64_t{15}, opc2, mrm), acc);
  } else {
    return al_cons(xa_pk4(int64_t{65}, int64_t{15}, opc2, mrm), acc);
  }
}

/// Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15.
[[nodiscard]] AlVal xa_enc_movzx_rb_raw(auto dst, auto acc) {
  const auto d = xa_chk_reg16(dst, "movzx-rb");
  const auto dl = xa_reg_lo(d);
  const auto mrm = xa_modrm(int64_t{3}, dl, dl);
  if (d <= int64_t{3}) {
    return al_cons(xa_pk3(int64_t{15}, int64_t{182}, mrm), acc);
  } else if (d <= int64_t{7}) {
    return al_cons(xa_pk4(int64_t{64}, int64_t{15}, int64_t{182}, mrm), acc);
  } else {
    return al_cons(xa_pk4(int64_t{69}, int64_t{15}, int64_t{182}, mrm), acc);
  }
}

/// Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32).
[[nodiscard]] AlVal xa_enc_mov_mi64_raw(auto base, auto disp, auto imm, auto acc) {
  const auto b = xa_chk_reg16(base, "mov-mi64");
  const auto i32 = xa_chk_i32(imm, "mov-mi64");
  const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(b));
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk2(rex, int64_t{199}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_enc_mem_tail_raw(int64_t{0}, xa_reg_lo(b), disp, _x_th_2);
  return al_cons(xa_pk_u32(i32), _x_th_3);
}

/// Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16).
[[nodiscard]] AlVal xa_enc_mov_mr16_raw(auto base, auto disp, auto rs, auto acc) {
  const auto b = xa_chk_reg16(base, "mov-mr16");
  const auto r = xa_chk_reg16(rs, "mov-mr16");
  const auto rhi = xa_reg_hi(r);
  const auto bhi = xa_reg_hi(b);
  const auto a1 = al_if(((rhi == int64_t{1}) || (bhi == int64_t{1})), [&]() { return al_cons(xa_pk3(int64_t{102}, xa_rex(int64_t{0}, rhi, int64_t{0}, bhi), int64_t{137}), acc); }, [&]() { return al_cons(xa_pk2(int64_t{102}, int64_t{137}), acc); });
  return xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1);
}

/// Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63).
[[nodiscard]] AlVal xa_enc_movsx_rr_raw(auto wty, auto rd, auto rs, auto acc) {
  const auto r = xa_chk_reg16(rd, "movsx-rr");
  const auto s = xa_chk_reg16(rs, "movsx-rr");
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, xa_reg_hi(s));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(r), xa_reg_lo(s));
  const auto xar_case_k = wty;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{32}:
      {
        return al_cons(xa_pk3(rex, int64_t{99}, mrm), acc);
      }
      case int64_t{16}:
      {
        return al_cons(xa_pk4(rex, int64_t{15}, int64_t{191}, mrm), acc);
      }
      case int64_t{8}:
      {
        return al_cons(xa_pk4(rex, int64_t{15}, int64_t{190}, mrm), acc);
      }
      default: break;
    }
  }
  throw std::runtime_error(al_str(al_cat("movsx-rr: invalid width: ", al_str(wty))));
}

/// Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32).
[[nodiscard]] AlVal xa_enc_mov_gsi64_raw(auto off, auto imm, auto acc) {
  const auto o32 = xa_chk_i32(off, "mov-gsi64-off");
  const auto i32 = xa_chk_i32(imm, "mov-gsi64-imm");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk5(int64_t{101}, int64_t{72}, int64_t{199}, int64_t{4}, int64_t{37}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk_u32(o32), _x_th_2);
  return al_cons(xa_pk_u32(i32), _x_th_3);
}

/// Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM).
[[nodiscard]] AlVal xa_enc_imulrr_raw(auto dst, auto src, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(dst), int64_t{0}, xa_reg_hi(src));
  const auto mrm = xa_modrm(int64_t{3}, xa_reg_lo(dst), xa_reg_lo(src));
  return al_cons(xa_pk4(rex, int64_t{15}, int64_t{175}, mrm), acc);
}

/// Encode 64-bit immediate shift, using 0xD1 with an implicit count of one.
[[nodiscard]] AlVal xa_enc_shiftr_raw(auto op, auto dst, auto cnt, auto acc) {
  const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(dst));
  const auto mrm = xa_modrm(int64_t{3}, xa_shift_ext(op), xa_reg_lo(dst));
  if (cnt == int64_t{1}) {
    return al_cons(xa_pk3(rex, int64_t{209}, mrm), acc);
  } else {
    return al_cons(xa_pk4(rex, int64_t{193}, mrm, cnt), acc);
  }
}

/// Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv).
[[nodiscard]] AlVal xa_enc_unary_raw(auto op, auto dst, auto acc) {
  const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(dst));
  const auto mrm = xa_modrm(int64_t{3}, xa_unary_ext(op), xa_reg_lo(dst));
  return al_cons(xa_pk3(rex, int64_t{247}, mrm), acc);
}

/// Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX.
[[nodiscard]] AlVal xa_enc_div32_raw(auto dst, auto acc) {
  const auto mrm = xa_modrm(int64_t{3}, int64_t{6}, xa_reg_lo(dst));
  if (dst >= int64_t{8}) {
    return al_cons(xa_pk3(int64_t{65}, int64_t{247}, mrm), acc);
  } else {
    return al_cons(xa_pk2(int64_t{247}, mrm), acc);
  }
}

/// Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise.
[[nodiscard]] AlVal xa_enc_testri_raw(auto dst, auto imm, auto acc) {
  if ((imm >= int64_t{0}) && (imm <= int64_t{127})) {
    return xa_enc_testri8_raw(dst, imm, acc);
  } else {
    const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(dst));
    const auto mrm = xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(dst));
    return al_cons(xa_pk3_u32(rex, int64_t{247}, mrm, xa_chk_i32(imm, "test-ri")), acc);
  }
}

/// Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b).
[[nodiscard]] AlVal xa_enc_testri8_raw(auto dst, auto imm, auto acc) {
  if (dst == int64_t{0}) {
    return al_cons(xa_pk2(int64_t{168}, imm), acc);
  } else if (dst <= int64_t{3}) {
    return al_cons(xa_pk3(int64_t{246}, xa_modrm(int64_t{3}, int64_t{0}, dst), imm), acc);
  } else if (dst <= int64_t{7}) {
    return al_cons(xa_pk4(int64_t{64}, int64_t{246}, xa_modrm(int64_t{3}, int64_t{0}, dst), imm), acc);
  } else {
    return al_cons(xa_pk4(int64_t{65}, int64_t{246}, xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(dst)), imm), acc);
  }
}

/// Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available.
[[nodiscard]] AlVal xa_enc_aluri_raw(auto op, auto dst, auto imm, auto acc) {
  const auto rex = xa_rex(int64_t{1}, int64_t{0}, int64_t{0}, xa_reg_hi(dst));
  const auto ext = xa_alu_ri_ext(op);
  const auto mrm = xa_modrm(int64_t{3}, ext, xa_reg_lo(dst));
  if (al_truthy(xa_i8_fits(imm))) {
    return al_cons(xa_pk4(rex, int64_t{131}, mrm, imm), acc);
  } else if (dst == int64_t{0}) {
    return al_cons(xa_pk2_u32(
      rex,
      al_fx_add(int64_t{5}, al_shl(ext, int64_t{3})),
      xa_chk_i32(imm, "alu-ri")
    ), acc);
  } else {
    return al_cons(xa_pk3_u32(rex, int64_t{129}, mrm, xa_chk_i32(imm, "alu-ri")), acc);
  }
}

/// Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
/// Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
[[nodiscard]] AlVal xa_pass1_loop(auto insts, auto pos, auto vbase, auto tbl) {
  if (al_is_null(insts)) {
    return al_cons(pos, tbl);
  } else {
    const auto ins = al_head(insts);
    const auto rest = al_tail(insts);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_pass1_loop(
            rest,
            pos,
            vbase,
            xa_lbl_put(al_head(al_tail(ins)), al_fx_add(vbase, pos), tbl)
          );
        }
        case int64_t{46}:
        case int64_t{47}:
        {
          return xa_pass1_loop(rest, al_fx_add(pos, int64_t{8}), vbase, tbl);
        }
        case int64_t{48}:
        {
          return xa_pass1_loop(rest, al_fx_add(pos, al_len(al_head(al_tail(ins)))), vbase, tbl);
        }
        case int64_t{49}:
        {
          return xa_pass1_loop(rest, al_fx_add(pos, al_head(al_tail(ins))), vbase, tbl);
        }
        case int64_t{50}:
        {
          return xa_pass1_loop(rest, al_fx_add(pos, xa_align8_pad(al_narrow<int64_t>(pos))), vbase, tbl);
        }
        default: break;
      }
    }
    if (al_is_int(op)) {
      return xa_pass1_loop(rest, al_fx_add(pos, xa_inst_size(ins, pos)), vbase, tbl);
    } else {
      return nullptr;
    }
  }
}

/// Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
/// position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
/// sizes its data the same way, so a per-module XAO build must link it.
[[nodiscard]] AlVal xa_pass1_data(auto insts, auto pos, auto vbase, auto tbl) {
  const auto p1 = xa_pass1_loop(insts, pos, vbase, tbl);
  if (al_is_null(p1)) {
    const auto norm = xa_norm_insts_loop(insts, nullptr);
    return al_cons(norm, xa_pass1_loop(norm, pos, vbase, tbl));
  } else {
    return al_cons(insts, p1);
  }
}

/// Use one chunk for common data words. The generic encoder handles arbitrary-precision integers.
[[nodiscard]] AlVal xa_push_data_u64_raw(auto n, auto acc) {
  if (al_eq(n, int64_t{0})) {
    return al_cons(int64_t{-8}, acc);
  } else if ((n >= int64_t{-1152921504606846976LL}) && (n <= int64_t{1152921504606846975LL})) {
    return al_cons(al_bytes_u64(n), acc);
  } else {
    return xa_push_u64_raw(n, acc);
  }
}

/// Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word.
[[nodiscard]] AlVal xa_pass2_raw_loop(auto insts, auto pos, auto vbase, auto lbls, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto rest = al_tail(insts);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_pass2_raw_loop(rest, pos, vbase, lbls, acc);
        }
        case int64_t{46}:
        {
          return xa_pass2_raw_loop(
            rest,
            al_fx_add(pos, int64_t{8}),
            vbase,
            lbls,
            xa_push_data_u64_raw(al_head(al_tail(ins)), acc)
          );
        }
        case int64_t{47}:
        {
          return xa_pass2_raw_loop(
            rest,
            al_fx_add(pos, int64_t{8}),
            vbase,
            lbls,
            xa_push_data_u64_raw(xa_lookup_label(al_head(al_tail(ins)), lbls), acc)
          );
        }
        case int64_t{48}:
        {
          const auto s = al_head(al_tail(ins));
          const auto n = al_len(s);
          return xa_pass2_raw_loop(
            rest,
            al_fx_add(pos, n),
            vbase,
            lbls,
            al_if((n == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(s, acc); })
          );
        }
        case int64_t{49}:
        {
          const auto n = al_head(al_tail(ins));
          return xa_pass2_raw_loop(rest, al_fx_add(pos, n), vbase, lbls, xa_push_zeros_raw(n, acc));
        }
        case int64_t{50}:
        {
          const auto pad = xa_align8_pad(al_narrow<int64_t>(pos));
          return xa_pass2_raw_loop(
            rest,
            al_fx_add(pos, pad),
            vbase,
            lbls,
            xa_push_zeros_raw(xa_align8_pad(al_fx_add(vbase, pos)), acc)
          );
        }
        default: break;
      }
    }
    const auto sz = xa_inst_size(ins, pos);
    const auto va = al_fx_add(vbase, pos);
    const auto nacc = xa_enc_inst_raw(ins, va, lbls, acc);
    return xa_pass2_raw_loop(rest, al_fx_add(pos, sz), vbase, lbls, nacc);
  }
}

/// Round a byte offset up to the next 4096-byte Linux ELF page boundary.
[[nodiscard]] AlVal xa_page_align(auto n) {
  const auto rem = al_mod(n, int64_t{4096});
  if (al_equal(rem, int64_t{0})) {
    return n;
  } else {
    const auto diff = (int64_t{4096} - rem);
    return (n + diff);
  }
}

/// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64.
[[nodiscard]] AlVal xa_push_elf_ehdr_phnum_raw(auto entry, auto phnum, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk4(int64_t{127}, int64_t{69}, int64_t{76}, int64_t{70}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk4(int64_t{2}, int64_t{1}, int64_t{1}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(int64_t{-8}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(xa_pk4(int64_t{2}, int64_t{0}, int64_t{62}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(xa_pk4(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_push_u64_raw(entry, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_push_u64_raw(int64_t{64}, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(int64_t{-12}, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(xa_pk4(int64_t{64}, int64_t{0}, int64_t{56}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(xa_pk_u32(phnum), _x_th_10);
  return al_cons(int64_t{-4}, _x_th_11);
}

/// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs).
[[nodiscard]] AlVal xa_push_elf_ehdr_raw(auto entry, auto acc) {
  return xa_push_elf_ehdr_phnum_raw(entry, int64_t{2}, acc);
}

/// First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0).
[[nodiscard]] AlVal xa_elf_code_off() {
  return int64_t{192};
}

/// First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
/// padded to a 32-byte boundary (288B = 0x120).
[[nodiscard]] AlVal xa_elf_air_jit_code_off() {
  return int64_t{288};
}

/// Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count.
[[nodiscard]] AlVal xa_elf_hdr_pad(auto code_off, auto hdr_bytes) {
  const auto pad = (code_off - hdr_bytes);
  if ((!((code_off & int64_t{31}) == int64_t{0})) || (pad < int64_t{0})) {
    throw std::runtime_error(al_str(al_cat("ELF code-off not 32-byte aligned or < headers: ", al_str(code_off))));
  } else {
    return pad;
  }
}

/// Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
/// (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
/// AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
[[nodiscard]] AlVal xa_push_air_jit_note_raw(auto vbase, auto desc, auto acc) {
  if (!(al_is_str(desc) && (al_len(desc) == int64_t{15}))) {
    throw std::runtime_error(al_str("AIR JIT ELF note descriptor must be a 15-byte string"));
  } else {
    const auto nva = (vbase + int64_t{232});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk_u32(int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk_u32(int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_push_u64_raw(int64_t{232}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_push_u64_raw(nva, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_push_u64_raw(nva, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_push_u64_raw(int64_t{40}, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_push_u64_raw(int64_t{40}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_push_u64_raw(int64_t{4}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(xa_pk_u32(int64_t{12}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(xa_pk_u32(int64_t{16}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(xa_pk_u32(int64_t{1095324161}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_cat("ALIEN_", "AIR_1"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(int64_t{-1}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(desc, _x_th_14);
    return al_cons(int64_t{-1}, _x_th_15);
  }
}

/// Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment.
[[nodiscard]] AlVal xa_push_elf_phdr_raw(auto flags, auto off, auto vaddr, auto filesz, auto memsz, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk_u32(int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(xa_pk_u32(flags), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_push_u64_raw(off, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_push_u64_raw(vaddr, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_push_u64_raw(vaddr, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_push_u64_raw(filesz, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_push_u64_raw(memsz, _x_th_7);
  return xa_push_u64_raw(int64_t{4096}, _x_th_8);
}

/// Return the non-negative magnitude of an integer for branch-relaxation distance bounds.
[[nodiscard]] AlVal xa_abs_val(auto n) {
  if (n < int64_t{0}) {
    return (int64_t{0} - n);
  } else {
    return n;
  }
}

/// Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count.
[[nodiscard]] AlVal xa_pass1_align_loop(auto insts, auto pos, auto vbase, auto acnt, auto tbl) {
  if (al_is_null(insts)) {
    return al_cons(pos, tbl);
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return xa_pass1_align_loop(
        al_tail(insts),
        pos,
        vbase,
        acnt,
        xa_lbl_put(al_nth(int64_t{1}, ins), al_cons(al_fx_add(vbase, pos), acnt), tbl)
      );
    } else {
      const auto sz = xa_inst_size(ins, pos);
      if ((op == int64_t{51}) || (op == int64_t{50})) {
        return xa_pass1_align_loop(
          al_tail(insts),
          al_fx_add(pos, sz),
          vbase,
          al_fx_add(acnt, int64_t{1}),
          tbl
        );
      } else if (((op == int64_t{191}) || (op == int64_t{267})) && al_is_null(al_tail(ins))) {
        return xa_pass1_align_loop(
          al_tail(insts),
          al_fx_add(pos, sz),
          vbase,
          al_fx_add(acnt, ((op == int64_t{267}) ? int64_t{5} : int64_t{3})),
          tbl
        );
      } else {
        return xa_pass1_align_loop(al_tail(insts), al_fx_add(pos, sz), vbase, acnt, tbl);
      }
    }
  }
}

/// Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
/// Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
// local
[[nodiscard]] AlVal xa_rel8_span_p(auto dst, auto pos, auto aligns, auto near_size) {
  const auto gap = al_fx_sub(dst, pos);
  const auto pad = al_fx_mul(xa_abs_val(aligns), int64_t{15});
  if (gap > int64_t{0}) {
    return (al_fx_add(al_fx_sub(gap, near_size), pad) <= int64_t{127});
  } else {
    return (al_fx_add(al_fx_sub(int64_t{2}, gap), pad) <= int64_t{128});
  }
}

/// Test a branch's short displacement against the pre-relaxation label table.
[[nodiscard]] AlVal xa_can_short_br_p(auto lbl, auto va, auto acnt, auto tbl, auto near_size) {
  const auto info = xa_sb_get_val(lbl, tbl);
  return al_and(
    (!al_is_null(info)),
    [&]() -> AlVal {
      return xa_rel8_span_p(al_head(info), va, al_fx_sub(al_tail(info), acnt), near_size);
    }
  );
}

/// Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs.
[[nodiscard]] AlVal xa_relax_pass1_loop(auto insts, auto oldp, auto newp, auto vbase, auto acnt, auto tbla, auto tbl1, auto acc) {
  if (al_is_null(insts)) {
    return al_list(newp, tbl1, al_reverse(acc));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return xa_relax_pass1_loop(
        al_tail(insts),
        oldp,
        newp,
        vbase,
        acnt,
        tbla,
        xa_lbl_put(al_nth(int64_t{1}, ins), al_fx_add(vbase, newp), tbl1),
        al_cons(ins, acc)
      );
    } else if (op == int64_t{51}) {
      return xa_relax_p1_align16(ins, al_tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc);
    } else if (op == int64_t{50}) {
      return xa_relax_p1_align8(ins, al_tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc);
    } else if (((op == int64_t{191}) || (op == int64_t{267})) && al_is_null(al_tail(ins))) {
      const auto m = ((op == int64_t{267}) ? int64_t{63} : int64_t{31});
      const auto osz = (al_fx_sub(int64_t{0}, oldp) & m);
      const auto nsz = (al_fx_sub(int64_t{0}, newp) & m);
      return xa_relax_pass1_loop(
        al_tail(insts),
        al_fx_add(oldp, osz),
        al_fx_add(newp, nsz),
        vbase,
        al_fx_add(acnt, ((op == int64_t{267}) ? int64_t{5} : int64_t{3})),
        tbla,
        tbl1,
        al_cons(al_list(op, nsz), acc)
      );
    } else {
      const auto va = al_fx_add(vbase, oldp);
      if ((op == int64_t{5}) &&
        al_truthy(xa_can_short_br_p(al_nth(int64_t{2}, ins), va, acnt, tbla, int64_t{6}))) {
        return xa_relax_pass1_loop(
          al_tail(insts),
          al_fx_add(oldp, int64_t{6}),
          al_fx_add(newp, int64_t{2}),
          vbase,
          acnt,
          tbla,
          tbl1,
          al_cons(al_list(int64_t{6}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc)
        );
      } else if ((op == int64_t{7}) &&
        al_truthy(xa_can_short_br_p(al_nth(int64_t{1}, ins), va, acnt, tbla, int64_t{5}))) {
        return xa_relax_pass1_loop(
          al_tail(insts),
          al_fx_add(oldp, int64_t{5}),
          al_fx_add(newp, int64_t{2}),
          vbase,
          acnt,
          tbla,
          tbl1,
          al_cons(al_list(int64_t{8}, al_nth(int64_t{1}, ins)), acc)
        );
      } else {
        const auto sz = xa_inst_size(ins, oldp);
        return xa_relax_pass1_loop(
          al_tail(insts),
          al_fx_add(oldp, sz),
          al_fx_add(newp, sz),
          vbase,
          acnt,
          tbla,
          tbl1,
          al_cons(ins, acc)
        );
      }
    }
  }
}

/// Track old vs relaxed 16-byte alignment padding deltas during branch relaxation.
[[nodiscard]] AlVal xa_relax_p1_align16(auto ins, auto rem, auto oldp, auto newp, auto vbase, auto acnt, auto tbla, auto tbl1, auto acc) {
  const auto osz = xa_align16_pad(al_narrow<int64_t>(oldp));
  const auto nsz = xa_align16_pad(al_narrow<int64_t>(newp));
  return xa_relax_pass1_loop(
    rem,
    al_fx_add(oldp, osz),
    al_fx_add(newp, nsz),
    vbase,
    al_fx_add(acnt, int64_t{1}),
    tbla,
    tbl1,
    al_cons(ins, acc)
  );
}

/// Track old vs relaxed 8-byte alignment padding deltas during branch relaxation.
[[nodiscard]] AlVal xa_relax_p1_align8(auto ins, auto rem, auto oldp, auto newp, auto vbase, auto acnt, auto tbla, auto tbl1, auto acc) {
  const auto osz = xa_align8_pad(al_narrow<int64_t>(oldp));
  const auto nsz = xa_align8_pad(al_narrow<int64_t>(newp));
  return xa_relax_pass1_loop(
    rem,
    al_fx_add(oldp, osz),
    al_fx_add(newp, nsz),
    vbase,
    al_fx_add(acnt, int64_t{1}),
    tbla,
    tbl1,
    al_cons(ins, acc)
  );
}

/// A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
/// Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
// local
[[nodiscard]] AlVal xa_x64_tc_store_src(auto prev, auto ins) {
  const auto imm = al_nth(int64_t{2}, ins);
  const auto op = al_head(prev);
  if (al_eq(op, int64_t{4}) &&
    al_equal(al_nth(int64_t{2}, prev), imm) &&
    al_truthy(xa_i32_fits(imm))) {
    return al_head(al_tail(prev));
  } else if ((al_eq(op, int64_t{27}) || al_eq(op, int64_t{163})) &&
    al_eq(imm, int64_t{0}) &&
    al_eq(al_head(al_tail(prev)), al_nth(int64_t{2}, prev))) {
    return al_head(al_tail(prev));
  } else {
    return nullptr;
  }
}

/// Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR.
[[nodiscard]] AlVal xa_x64_compact_tc_prefix(auto xs, auto end, auto acc) {
  if (al_eq(xs, end)) {
    return acc;
  } else {
    return xa_x64_compact_tc_prefix(al_tail(xs), end, al_cons(al_head(xs), acc));
  }
}

/// Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers.
// local
[[nodiscard]] AlVal xa_x64_compact_tc_loop(auto xs, auto prev, auto start, auto acc) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(acc, start);
  } else if (al_eq(al_head(al_head(xs)), int64_t{150})) {
    const auto reg = xa_x64_tc_store_src(prev, al_head(xs));
    if (al_is_null(reg)) {
      return xa_x64_compact_tc_loop(al_tail(xs), al_head(xs), start, acc);
    } else {
      return xa_x64_compact_tc_loop(
        al_tail(xs),
        al_head(xs),
        al_tail(xs),
        al_cons(al_list(int64_t{71}, al_head(al_tail(al_head(xs))), reg), xa_x64_compact_tc_prefix(start, xs, acc))
      );
    }
  } else {
    return xa_x64_compact_tc_loop(al_tail(xs), al_head(xs), start, acc);
  }
}

/// Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations.
[[nodiscard]] AlVal xa_x64_compact_tc_stores(auto insts) {
  return xa_x64_compact_tc_loop(insts, nullptr, insts, nullptr);
}

/// Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR.
[[nodiscard]] AlVal xa_relax_code_chunk(auto insts, auto startpos, auto vbase, auto seedtbl) {
  const auto ninsts = xa_x64_compact_tc_stores(xa_norm_insts(insts));
  const auto p1a = xa_pass1_align_loop(ninsts, startpos, vbase, int64_t{0}, nullptr);
  return xa_relax_pass1_loop(
    ninsts,
    startpos,
    startpos,
    vbase,
    int64_t{0},
    al_tail(p1a),
    seedtbl,
    nullptr
  );
}

/// Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000.
[[nodiscard]] AlVal xa_emit_elf_core(auto codeinsts, auto datainsts, auto bsssize) {
  const auto vbase = int64_t{4194304};
  const auto codeoff = xa_elf_code_off();
  const auto rel = xa_relax_code_chunk(codeinsts, codeoff, vbase, nullptr);
  const auto codeend = al_head(rel);
  const auto tbl1 = al_nth(int64_t{1}, rel);
  const auto rcode = al_nth(int64_t{2}, rel);
  const auto dnorm = xa_norm_insts(datainsts);
  const auto dataoff = xa_page_align(codeend);
  const auto datavaddr = (vbase + dataoff);
  const auto p1d = xa_pass1_loop(dnorm, int64_t{0}, datavaddr, tbl1);
  const auto datasz = al_head(p1d);
  const auto tbl2 = al_tail(p1d);
  const auto bsspad = xa_align8_pad(datasz);
  const auto bssvaddr = ((datavaddr + datasz) + bsspad);
  const auto tbl3 = xa_lbl_put("xa_bss_base", bssvaddr, tbl2);
  const auto entry = xa_lookup_label("_start", tbl3);
  const auto dmemsz = ((datasz + bsspad) + bsssize);
  const auto r0 = xa_push_elf_ehdr_raw(entry, nullptr);
  const auto r1 = xa_push_elf_phdr_raw(int64_t{5}, int64_t{0}, vbase, codeend, codeend, r0);
  const auto r2 = xa_push_elf_phdr_raw(int64_t{6}, dataoff, datavaddr, datasz, dmemsz, r1);
  const auto r2p = xa_push_zeros_raw(xa_elf_hdr_pad(codeoff, int64_t{176}), r2);
  const auto r3 = xa_pass2_raw_loop(rcode, codeoff, vbase, tbl3, r2p);
  const auto padlen = (dataoff - codeend);
  const auto r4 = xa_push_zeros_raw(padlen, r3);
  const auto r5 = xa_pass2_raw_loop(dnorm, int64_t{0}, datavaddr, tbl3, r4);
  const auto chunks = al_reverse(r5);
  const auto totbytes = (dataoff + datasz);
  const auto codesz = (codeend - codeoff);
  return al_list(chunks, totbytes, codesz, datasz, tbl3);
}

/// Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output.
[[nodiscard]] AlVal xa_emit_elf_packed(auto codeinsts, auto datainsts, auto bsssize) {
  const auto core = xa_emit_elf_core(codeinsts, datainsts, bsssize);
  return al_cons(al_nth(int64_t{1}, core), al_head(core));
}

/// Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc).
[[nodiscard]] AlVal xa_stream_new(auto startpos, auto seedtbl) {
  return al_list(startpos, seedtbl, nullptr);
}

/// Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder.
[[nodiscard]] AlVal xa_stream_push_rel5(auto opc, auto lbl, auto vaddr, auto acc) {
  const auto pfx = xa_pk1(opc);
  const auto a1 = al_cons(pfx, acc);
  const auto nxt = al_fx_add(vaddr, int64_t{5});
  const auto ref = al_cons(lbl, nxt);
  return al_cons(ref, a1);
}

/// Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref.
[[nodiscard]] AlVal xa_stream_enc_rel5(auto opc, auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto dst = xa_lbl_get_val(lbl, lbls);
  if (al_is_null(dst)) {
    return xa_stream_push_rel5(opc, lbl, vaddr, acc);
  } else {
    return xa_enc_rel5_dst(opc, lbl, dst, vaddr, acc);
  }
}

/// Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder.
[[nodiscard]] AlVal xa_stream_push_jcc(auto cc, auto lbl, auto vaddr, auto acc) {
  const auto ccnum = xa_cc_code(cc);
  const auto opc2 = al_fx_add(int64_t{128}, ccnum);
  const auto pfx = xa_pk2(int64_t{15}, opc2);
  const auto a1 = al_cons(pfx, acc);
  const auto nxt = al_fx_add(vaddr, int64_t{6});
  const auto ref = al_cons(lbl, nxt);
  return al_cons(ref, a1);
}

/// Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref.
[[nodiscard]] AlVal xa_stream_enc_jcc(auto cc, auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto dst = xa_lbl_get_val(lbl, lbls);
  if (al_is_null(dst)) {
    return xa_stream_push_jcc(cc, lbl, vaddr, acc);
  } else {
    return xa_enc_jcc_dst(cc, lbl, dst, vaddr, acc);
  }
}

/// Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder.
[[nodiscard]] AlVal xa_stream_push_ripop(auto opc, auto r, auto lbl, auto vaddr, auto acc) {
  const auto rex = xa_rex_w1(xa_reg_hi(r), int64_t{0});
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{5});
  const auto pfx = (int64_t{216172782113783808LL} | (rex | (al_shl(opc, int64_t{8}) | al_shl(mrm, int64_t{16}))));
  const auto a1 = al_cons(pfx, acc);
  const auto nxt = al_fx_add(vaddr, int64_t{7});
  const auto ref = al_cons(lbl, nxt);
  return al_cons(ref, a1);
}

/// Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref.
[[nodiscard]] AlVal xa_stream_enc_ripop(auto opc, auto r, auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto dst = xa_lbl_get_val(lbl, lbls);
  if (al_is_null(dst)) {
    return xa_stream_push_ripop(opc, r, lbl, vaddr, acc);
  } else {
    return xa_enc_ripop_dst(opc, r, lbl, dst, vaddr, acc);
  }
}

/// Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref.
[[nodiscard]] AlVal xa_stream_enc_movdqu_xrip(auto xmm, auto lbl, auto vaddr, auto lbls, auto acc) {
  const auto dst = xa_lbl_get_val(lbl, lbls);
  if (al_is_null(dst)) {
    const auto x = xa_chk_reg16(xmm, "movdqu-xrip");
    const auto hi = xa_reg_hi(x);
    const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(x), int64_t{5});
    const auto sz = ((hi == int64_t{1}) ? int64_t{9} : int64_t{8});
    const auto pfx = al_if((hi == int64_t{1}), [&]() { return xa_pk5(int64_t{243}, int64_t{68}, int64_t{15}, int64_t{111}, mrm); }, [&]() { return xa_pk4(int64_t{243}, int64_t{15}, int64_t{111}, mrm); });
    return al_cons(al_cons(lbl, al_fx_add(vaddr, sz)), al_cons(pfx, acc));
  } else {
    return xa_enc_movdqu_xrip_dst(xmm, lbl, dst, vaddr, acc);
  }
}

/// Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
/// cons pair) for allocation-free short-branch checks.
[[nodiscard]] AlVal xa_pack_pos_acnt(auto pos, auto acnt) {
  if ((pos >= int64_t{0}) &&
    (pos < int64_t{1099511627776LL}) &&
    (acnt >= int64_t{0}) &&
    (acnt < int64_t{1048576})) {
    return (al_shl(pos, int64_t{20}) | acnt);
  } else {
    return al_cons(pos, acnt);
  }
}

/// Apply the same rel8 bound to the compact streaming label table.
[[nodiscard]] AlVal xa_can_short_br_pos_p(auto lbl, auto pos, auto acnt, auto tbl, auto near_size) {
  const auto info = xa_lbl_get_val(lbl, tbl);
  if (al_is_null(info)) {
    return nullptr;
  } else {
    const auto dstp = al_if(al_is_pair(info), [&]() { return al_head(info); }, [&]() { return al_shr(info, int64_t{20}); });
    const auto dstac = al_if(al_is_pair(info), [&]() { return al_tail(info); }, [&]() { return (info & int64_t{1048575}); });
    return xa_rel8_span_p(dstp, pos, al_fx_sub(dstac, acnt), near_size);
  }
}

/// Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
/// the inner loop keeps the run's origin fixed and only computes its length when it records an event.
[[nodiscard]] AlVal xa_stream_pass1_align_fn(auto insts, auto pos, auto run, auto evts, auto meta) {
  return xa_stream_pass1_align_cursor(insts, pos, al_fx_sub(pos, run), evts, meta);
}

/// Sizes instructions and records compact label, branch and alignment events. `meta` packs
/// hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
// local
[[nodiscard]] AlVal xa_stream_pass1_align_cursor(auto insts, auto pos, auto origin, auto evts, auto meta) {
  if (al_is_null(insts)) {
    return al_list(
      pos,
      al_fx_sub(pos, origin),
      evts,
      al_shr(meta, int64_t{21}),
      (!((meta & int64_t{1}) == int64_t{0}))
    );
  } else {
    const auto ins = al_head(insts);
    const auto rest = al_tail(insts);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto lbl = al_head(al_tail(ins));
          const auto pa = xa_pack_pos_acnt(pos, (al_shr(meta, int64_t{1}) & int64_t{1048575}));
          return xa_stream_pass1_align_cursor(
            rest,
            pos,
            pos,
            al_cons(al_cons(al_shl(al_fx_sub(pos, origin), int64_t{6}), al_cons(pa, lbl)), evts),
            al_fx_add(meta, int64_t{2097152})
          );
        }
        case int64_t{1}:
        case int64_t{22}:
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{28}:
        case int64_t{29}:
        case int64_t{30}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{3}), origin, evts, meta);
        }
        case int64_t{2}:
        case int64_t{14}:
        {
          const auto t1 = al_tail(ins);
          const auto t2 = al_tail(t1);
          const auto bl = (al_head(t2) & int64_t{7});
          const auto disp = al_head(al_tail(t2));
          const auto sib = ((bl == int64_t{4}) ? int64_t{1} : int64_t{0});
          const auto sz = [&]() -> AlVal {
            if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
              return al_fx_add(int64_t{3}, sib);
            } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
              return al_fx_add(int64_t{4}, sib);
            } else {
              return al_fx_add(int64_t{7}, sib);
            }
          }();
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{3}:
        case int64_t{39}:
        {
          const auto t1 = al_tail(ins);
          const auto bl = (al_head(t1) & int64_t{7});
          const auto disp = al_head(al_tail(t1));
          const auto sib = ((bl == int64_t{4}) ? int64_t{1} : int64_t{0});
          const auto sz = [&]() -> AlVal {
            if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
              return al_fx_add(int64_t{3}, sib);
            } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
              return al_fx_add(int64_t{4}, sib);
            } else {
              return al_fx_add(int64_t{7}, sib);
            }
          }();
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{4}:
        {
          const auto t1 = al_tail(ins);
          const auto sz = xa_movri_size(al_head(t1), al_head(al_tail(t1)));
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{5}:
        {
          const auto lbl = al_head(al_tail(al_tail(ins)));
          const auto pa = xa_pack_pos_acnt(pos, (al_shr(meta, int64_t{1}) & int64_t{1048575}));
          const auto next = al_fx_add(pos, int64_t{6});
          return xa_stream_pass1_align_cursor(
            rest,
            next,
            next,
            al_cons(al_cons((al_shl(al_fx_sub(pos, origin), int64_t{6}) | int64_t{5}), al_cons(pa, lbl)), evts),
            (meta | int64_t{1})
          );
        }
        case int64_t{6}:
        case int64_t{8}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{2}), origin, evts, meta);
        }
        case int64_t{7}:
        {
          const auto lbl = al_head(al_tail(ins));
          const auto pa = xa_pack_pos_acnt(pos, (al_shr(meta, int64_t{1}) & int64_t{1048575}));
          const auto next = al_fx_add(pos, int64_t{5});
          return xa_stream_pass1_align_cursor(
            rest,
            next,
            next,
            al_cons(al_cons((al_shl(al_fx_sub(pos, origin), int64_t{6}) | int64_t{7}), al_cons(pa, lbl)), evts),
            (meta | int64_t{1})
          );
        }
        case int64_t{9}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{5}), origin, evts, meta);
        }
        case int64_t{10}:
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{266}:
        {
          const auto args = al_tail(ins);
          const auto sz = al_if((op == int64_t{266}), [&]() { return xa_add32ri_size(al_head(args), al_head(al_tail(args))); }, [&]() { return xa_aluri_size(al_head(args), al_head(al_tail(args))); });
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{13}:
        {
          const auto t1 = al_tail(ins);
          const auto sz = xa_testri_size(al_head(t1), al_head(al_tail(t1)));
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{7}), origin, evts, meta);
        }
        case int64_t{18}:
        case int64_t{19}:
        {
          const auto sz = ((al_head(al_tail(ins)) >= int64_t{8}) ? int64_t{2} : int64_t{1});
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, sz), origin, evts, meta);
        }
        case int64_t{21}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{1}), origin, evts, meta);
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          return xa_stream_pass1_align_cursor(
            rest,
            al_fx_add(pos, xa_shiftri_size(al_nth(int64_t{2}, ins))),
            origin,
            evts,
            meta
          );
        }
        case int64_t{37}:
        {
          return xa_stream_pass1_align_cursor(rest, al_fx_add(pos, int64_t{4}), origin, evts, meta);
        }
        case int64_t{50}:
        case int64_t{51}:
        {
          const auto next = al_fx_add(pos, al_if((op == int64_t{51}), [&]() { return xa_align16_pad(al_narrow<int64_t>(pos)); }, [&]() { return xa_align8_pad(al_narrow<int64_t>(pos)); }));
          return xa_stream_pass1_align_cursor(
            rest,
            next,
            next,
            al_cons((al_shl(al_fx_sub(pos, origin), int64_t{6}) | op), evts),
            al_fx_add(meta, int64_t{2})
          );
        }
        default: break;
      }
    }
    if (((op == int64_t{191}) || (op == int64_t{267})) && al_is_null(al_tail(ins))) {
      const auto m = ((op == int64_t{267}) ? int64_t{63} : int64_t{31});
      const auto next = al_fx_add(pos, (al_fx_sub(int64_t{0}, pos) & m));
      return xa_stream_pass1_align_cursor(
        rest,
        next,
        next,
        al_cons((al_shl(al_fx_sub(pos, origin), int64_t{6}) | m), evts),
        al_fx_add(meta, ((op == int64_t{267}) ? int64_t{10} : int64_t{6}))
      );
    } else if (al_is_int(op)) {
      return xa_stream_pass1_align_cursor(
        rest,
        al_fx_add(pos, xa_inst_size(ins, pos)),
        origin,
        evts,
        meta
      );
    } else {
      return nullptr;
    }
  }
}

/// Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels).
[[nodiscard]] AlVal xa_build_tbla_map(auto fevts, auto tbl) {
  if (al_is_null(fevts)) {
    return tbl;
  } else {
    const auto ev = al_head(fevts);
    if (al_is_pair(ev) && ((al_head(ev) & int64_t{63}) == int64_t{0})) {
      const auto pl = al_tail(ev);
      return xa_build_tbla_map(al_tail(fevts), al_put(tbl, al_tail(pl), al_head(pl)));
    } else {
      return xa_build_tbla_map(al_tail(fevts), tbl);
    }
  }
}

/// Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels).
[[nodiscard]] AlVal xa_build_tbla_alist(auto fevts, auto tbl) {
  if (al_is_null(fevts)) {
    return tbl;
  } else {
    const auto ev = al_head(fevts);
    if (al_is_pair(ev) && ((al_head(ev) & int64_t{63}) == int64_t{0})) {
      const auto pl = al_tail(ev);
      return xa_build_tbla_alist(al_tail(fevts), al_cons(al_cons(al_tail(pl), al_head(pl)), tbl));
    } else {
      return xa_build_tbla_alist(al_tail(fevts), tbl);
    }
  }
}

/// Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches.
[[nodiscard]] AlVal xa_apply_evts_nobr(auto fevts, auto vbase, auto usemap, auto gtbl, auto ltbl) {
  if (al_is_null(fevts)) {
    return al_cons(gtbl, ltbl);
  } else {
    const auto ev = al_head(fevts);
    if (al_is_pair(ev) && ((al_head(ev) & int64_t{63}) == int64_t{0})) {
      const auto pl = al_tail(ev);
      const auto pa = al_head(pl);
      const auto lbl = al_tail(pl);
      const auto pos = al_if(al_is_pair(pa), [&]() { return al_head(pa); }, [&]() { return al_shr(pa, int64_t{20}); });
      const auto addr = al_fx_add(vbase, pos);
      if (al_is_int(lbl)) {
        return xa_apply_evts_nobr(
          al_tail(fevts),
          vbase,
          usemap,
          gtbl,
          al_if(al_truthy(usemap), [&]() { return al_put(ltbl, lbl, addr); }, [&]() { return al_cons(al_cons(lbl, addr), ltbl); })
        );
      } else {
        return xa_apply_evts_nobr(
          al_tail(fevts),
          vbase,
          usemap,
          al_put(al_if(al_is_null(gtbl), [&]() { return AlMap{}; }, [&]() { return gtbl; }), lbl, addr),
          ltbl
        );
      }
    } else {
      return xa_apply_evts_nobr(al_tail(fevts), vbase, usemap, gtbl, ltbl);
    }
  }
}

/// Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator.
[[nodiscard]] AlVal xa_stream_add_ir(auto insts, auto vbase, auto sst) {
  return xa_stream_add_fn_ir(insts, vbase, sst);
}

/// Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
/// align padding and label addresses, and record per-branch short flags.
[[nodiscard]] AlVal xa_relax_fn_events(auto evts, auto newp, auto vbase, auto tbla, auto usemap, auto gtbl, auto ltbl, auto brflags) {
  if (al_is_null(evts)) {
    return al_list(newp, gtbl, ltbl, al_reverse(brflags));
  } else {
    const auto ev = al_head(evts);
    const auto rest = al_tail(evts);
    if (al_is_pair(ev)) {
      const auto hdr = al_head(ev);
      const auto op = (hdr & int64_t{63});
      const auto p0 = al_fx_add(newp, al_shr(hdr, int64_t{6}));
      const auto pl = al_tail(ev);
      const auto pa = al_head(pl);
      const auto lbl = al_tail(pl);
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            const auto addr = al_fx_add(vbase, p0);
            if (al_is_int(lbl)) {
              return xa_relax_fn_events(
                rest,
                p0,
                vbase,
                tbla,
                usemap,
                gtbl,
                al_if(al_truthy(usemap), [&]() { return al_put(ltbl, lbl, addr); }, [&]() { return al_cons(al_cons(lbl, addr), ltbl); }),
                brflags
              );
            } else {
              return xa_relax_fn_events(
                rest,
                p0,
                vbase,
                tbla,
                usemap,
                al_put(al_if(al_is_null(gtbl), [&]() { return AlMap{}; }, [&]() { return gtbl; }), lbl, addr),
                ltbl,
                brflags
              );
            }
          }
          case int64_t{5}:
          {
            const auto oldp = al_if(al_is_pair(pa), [&]() { return al_head(pa); }, [&]() { return al_shr(pa, int64_t{20}); });
            const auto acnt = al_if(al_is_pair(pa), [&]() { return al_tail(pa); }, [&]() { return (pa & int64_t{1048575}); });
            if (al_truthy(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, int64_t{6}))) {
              return xa_relax_fn_events(
                rest,
                al_fx_add(p0, int64_t{2}),
                vbase,
                tbla,
                usemap,
                gtbl,
                ltbl,
                al_cons(true, brflags)
              );
            } else {
              return xa_relax_fn_events(
                rest,
                al_fx_add(p0, int64_t{6}),
                vbase,
                tbla,
                usemap,
                gtbl,
                ltbl,
                al_cons(nullptr, brflags)
              );
            }
          }
          default: break;
        }
      }
      const auto oldp = al_if(al_is_pair(pa), [&]() { return al_head(pa); }, [&]() { return al_shr(pa, int64_t{20}); });
      const auto acnt = al_if(al_is_pair(pa), [&]() { return al_tail(pa); }, [&]() { return (pa & int64_t{1048575}); });
      if (al_truthy(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, int64_t{5}))) {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, int64_t{2}),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          al_cons(true, brflags)
        );
      } else {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, int64_t{5}),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          al_cons(nullptr, brflags)
        );
      }
    } else {
      const auto op = (ev & int64_t{63});
      const auto p0 = al_fx_add(newp, al_shr(ev, int64_t{6}));
      if (op == int64_t{51}) {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, xa_align16_pad(p0)),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          brflags
        );
      } else if (op == int64_t{31}) {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, xa_align32_pad(p0)),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          brflags
        );
      } else if (op == int64_t{63}) {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, xa_align64_pad(p0)),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          brflags
        );
      } else {
        return xa_relax_fn_events(
          rest,
          al_fx_add(p0, xa_align8_pad(p0)),
          vbase,
          tbla,
          usemap,
          gtbl,
          ltbl,
          brflags
        );
      }
    }
  }
}

/// Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl.
[[nodiscard]] AlVal xa_stream_fn_enc_inst(auto ins, auto vaddr, auto gtbl, auto ltbl, auto acc) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{7}:
      {
        const auto lbl = al_nth(int64_t{1}, ins);
        return xa_stream_enc_rel5(
          int64_t{233},
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{9}:
      {
        const auto lbl = al_nth(int64_t{1}, ins);
        return xa_stream_enc_rel5(
          int64_t{232},
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{5}:
      {
        const auto lbl = al_nth(int64_t{2}, ins);
        return xa_stream_enc_jcc(
          al_nth(int64_t{1}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{15}:
      {
        const auto lbl = al_nth(int64_t{2}, ins);
        return xa_stream_enc_ripop(
          int64_t{141},
          al_nth(int64_t{1}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{16}:
      {
        const auto lbl = al_nth(int64_t{2}, ins);
        return xa_stream_enc_ripop(
          int64_t{139},
          al_nth(int64_t{1}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{17}:
      {
        const auto lbl = al_nth(int64_t{1}, ins);
        return xa_stream_enc_ripop(
          int64_t{137},
          al_nth(int64_t{2}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{180}:
      {
        const auto lbl = al_nth(int64_t{2}, ins);
        return xa_stream_enc_movdqu_xrip(
          al_nth(int64_t{1}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{6}:
      {
        const auto lbl = al_nth(int64_t{2}, ins);
        return xa_enc_jccs_raw(
          al_nth(int64_t{1}, ins),
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{8}:
      {
        const auto lbl = al_nth(int64_t{1}, ins);
        return xa_enc_jmps_raw_to(
          lbl,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      case int64_t{47}:
      {
        const auto lbl = al_nth(int64_t{1}, ins);
        return xa_enc_inst_raw(
          ins,
          vaddr,
          al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
          acc
        );
      }
      default: break;
    }
  }
  return xa_enc_inst_raw(ins, vaddr, gtbl, acc);
}

/// 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
/// Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
[[nodiscard]] AlVal xa_stream_fn_pass2_loop(auto insts, auto va, auto gtbl, auto ltbl, auto brflags, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto rest = al_tail(insts);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_stream_fn_pass2_loop(rest, va, gtbl, ltbl, brflags, acc);
        }
        case int64_t{1}:
        {
          const auto fields = al_tail(ins);
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{3}),
            gtbl,
            ltbl,
            brflags,
            al_cons(xa_enc_rr_word(int64_t{137}, al_head(fields), al_head(al_tail(fields))), acc)
          );
        }
        case int64_t{2}:
        case int64_t{14}:
        {
          const auto t1 = al_tail(ins);
          const auto t2 = al_tail(t1);
          const auto r = al_head(t1);
          const auto base = al_head(t2);
          const auto disp = al_head(al_tail(t2));
          const auto opc8 = ((op == int64_t{2}) ? int64_t{35584} : int64_t{36096});
          const auto bl = (base & int64_t{7});
          const auto hassib = (bl == int64_t{4});
          const auto rex = (((r >= int64_t{8}) ? int64_t{76} : int64_t{72}) | ((base >= int64_t{8}) ? int64_t{1} : int64_t{0}));
          const auto hdr = ((rex | opc8) | al_shl((al_shl((r & int64_t{7}), int64_t{3}) | bl), int64_t{16}));
          if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376755691520LL} | hdr), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{3}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{216172782113783808LL} | hdr), acc)
              );
            }
          } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
            const auto h3 = (hdr | int64_t{4194304});
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{5}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{360287970793619456LL} | (h3 | al_shl((disp & int64_t{255}), int64_t{32}))), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376151711744LL} | (h3 | al_shl((disp & int64_t{255}), int64_t{24}))), acc)
              );
            }
          } else {
            const auto d32 = (xa_chk_i32(disp, "mem32") & int64_t{4294967295LL});
            const auto h3 = (hdr | int64_t{8388608});
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{8}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{360287970189639716LL} | al_shl(d32, int64_t{8})), al_cons((int64_t{216172782113783808LL} | h3), acc))
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{7}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{504403158265495552LL} | (h3 | al_shl(d32, int64_t{24}))), acc)
              );
            }
          }
        }
        case int64_t{3}:
        case int64_t{39}:
        {
          const auto t1 = al_tail(ins);
          const auto t2 = al_tail(t1);
          const auto base = al_head(t1);
          const auto disp = al_head(t2);
          const auto r = al_head(al_tail(t2));
          const auto is3 = (op == int64_t{3});
          const auto opc8 = (al_truthy(is3) ? int64_t{35072} : int64_t{34816});
          const auto bl = (base & int64_t{7});
          const auto hassib = (bl == int64_t{4});
          const auto rex = ((al_truthy(is3) ? int64_t{72} : int64_t{64}) | (((r >= int64_t{8}) ? int64_t{4} : int64_t{0}) | ((base >= int64_t{8}) ? int64_t{1} : int64_t{0})));
          const auto hdr = ((rex | opc8) | al_shl((al_shl((r & int64_t{7}), int64_t{3}) | bl), int64_t{16}));
          if ((disp == int64_t{0}) && (!(bl == int64_t{5}))) {
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376755691520LL} | hdr), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{3}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{216172782113783808LL} | hdr), acc)
              );
            }
          } else if ((disp >= int64_t{-128}) && (disp <= int64_t{127})) {
            const auto h3 = (hdr | int64_t{4194304});
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{5}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{360287970793619456LL} | (h3 | al_shl((disp & int64_t{255}), int64_t{32}))), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376151711744LL} | (h3 | al_shl((disp & int64_t{255}), int64_t{24}))), acc)
              );
            }
          } else {
            const auto d32 = (xa_chk_i32(disp, "mem32") & int64_t{4294967295LL});
            const auto h3 = (hdr | int64_t{8388608});
            if (al_truthy(hassib)) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{8}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{360287970189639716LL} | al_shl(d32, int64_t{8})), al_cons((int64_t{216172782113783808LL} | h3), acc))
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{7}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{504403158265495552LL} | (h3 | al_shl(d32, int64_t{24}))), acc)
              );
            }
          }
        }
        case int64_t{4}:
        {
          const auto t1 = al_tail(ins);
          const auto dst = al_head(t1);
          const auto imm = al_head(al_tail(t1));
          const auto hi = xa_reg_hi(dst);
          const auto dlo = xa_reg_lo(dst);
          if (al_truthy(xa_u32_fits(imm))) {
            const auto opb = al_fx_add(int64_t{184}, dlo);
            if (hi == int64_t{1}) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{6}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{432345564227567681LL} | (al_shl(opb, int64_t{8}) | al_shl(imm, int64_t{16}))), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{5}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{360287970189639680LL} | (opb | al_shl(imm, int64_t{8}))), acc)
              );
            }
          } else {
            const auto rex = xa_rex_b(hi);
            if (al_truthy(xa_i32_fits(imm))) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{7}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{504403158265546496LL} | (rex | (al_shl(xa_modrm(int64_t{3}, int64_t{0}, dlo), int64_t{16}) | al_shl((imm & int64_t{4294967295LL}), int64_t{24})))), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{10}),
                gtbl,
                ltbl,
                brflags,
                xa_push_u64_raw(imm, al_cons(xa_pk2(rex, al_fx_add(int64_t{184}, dlo)), acc))
              );
            }
          }
        }
        case int64_t{5}:
        {
          const auto t1 = al_tail(ins);
          const auto cc = al_head(t1);
          const auto lbl = al_head(al_tail(t1));
          const auto issh = al_and(al_is_pair(brflags), [&]() -> AlVal { return al_head(brflags); });
          const auto nbr = al_if(al_is_pair(brflags), [&]() { return al_tail(brflags); }, [&]() { return nullptr; });
          if (al_truthy(issh)) {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{2}),
              gtbl,
              ltbl,
              nbr,
              xa_enc_jccs_raw(
                cc,
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          } else {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{6}),
              gtbl,
              ltbl,
              nbr,
              xa_stream_enc_jcc(
                cc,
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          }
        }
        case int64_t{6}:
        {
          const auto t1 = al_tail(ins);
          const auto cc = al_head(t1);
          const auto lbl = al_head(al_tail(t1));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{2}),
            gtbl,
            ltbl,
            brflags,
            xa_enc_jccs_raw(
              cc,
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{7}:
        {
          const auto lbl = al_head(al_tail(ins));
          const auto issh = al_and(al_is_pair(brflags), [&]() -> AlVal { return al_head(brflags); });
          const auto nbr = al_if(al_is_pair(brflags), [&]() { return al_tail(brflags); }, [&]() { return nullptr; });
          if (al_truthy(issh)) {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{2}),
              gtbl,
              ltbl,
              nbr,
              xa_enc_jmps_raw_to(
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          } else {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{5}),
              gtbl,
              ltbl,
              nbr,
              xa_stream_enc_rel5(
                int64_t{233},
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          }
        }
        case int64_t{8}:
        {
          const auto lbl = al_head(al_tail(ins));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{2}),
            gtbl,
            ltbl,
            brflags,
            xa_enc_jmps_raw_to(
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{9}:
        {
          const auto lbl = al_head(al_tail(ins));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{5}),
            gtbl,
            ltbl,
            brflags,
            xa_stream_enc_rel5(
              int64_t{232},
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{10}:
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{266}:
        {
          const auto args = al_tail(ins);
          const auto dst = al_head(args);
          const auto imm = al_head(al_tail(args));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, al_if((op == int64_t{266}), [&]() { return xa_add32ri_size(dst, imm); }, [&]() { return xa_aluri_size(dst, imm); })),
            gtbl,
            ltbl,
            brflags,
            al_if((op == int64_t{266}), [&]() { return xa_enc_add32ri_raw(dst, imm, acc); }, [&]() { return xa_enc_aluri_raw(op, dst, imm, acc); })
          );
        }
        case int64_t{13}:
        {
          const auto t1 = al_tail(ins);
          const auto dst = al_head(t1);
          const auto imm = al_head(al_tail(t1));
          if ((imm >= int64_t{0}) && (imm <= int64_t{127})) {
            if (dst == int64_t{0}) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{2}),
                gtbl,
                ltbl,
                brflags,
                al_cons(xa_pk2(int64_t{168}, imm), acc)
              );
            } else if (dst <= int64_t{3}) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{3}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{216172782113784054LL} | (al_shl(xa_modrm(int64_t{3}, int64_t{0}, dst), int64_t{8}) | al_shl(imm, int64_t{16}))), acc)
              );
            } else if (dst <= int64_t{7}) {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376151774784LL} | (al_shl(xa_modrm(int64_t{3}, int64_t{0}, dst), int64_t{16}) | al_shl(imm, int64_t{24}))), acc)
              );
            } else {
              return xa_stream_fn_pass2_loop(
                rest,
                al_fx_add(va, int64_t{4}),
                gtbl,
                ltbl,
                brflags,
                al_cons((int64_t{288230376151774785LL} | (al_shl(xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(dst)), int64_t{16}) | al_shl(imm, int64_t{24}))), acc)
              );
            }
          } else {
            const auto rex = xa_rex_b(xa_reg_hi(dst));
            const auto mrm = xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(dst));
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{7}),
              gtbl,
              ltbl,
              brflags,
              al_cons((int64_t{504403158265558784LL} | (rex | (al_shl(mrm, int64_t{16}) | al_shl((xa_chk_i32(imm, "test-ri") & int64_t{4294967295LL}), int64_t{24})))), acc)
            );
          }
        }
        case int64_t{15}:
        {
          const auto t1 = al_tail(ins);
          const auto r = al_head(t1);
          const auto lbl = al_head(al_tail(t1));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{7}),
            gtbl,
            ltbl,
            brflags,
            xa_stream_enc_ripop(
              int64_t{141},
              r,
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{16}:
        {
          const auto t1 = al_tail(ins);
          const auto r = al_head(t1);
          const auto lbl = al_head(al_tail(t1));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{7}),
            gtbl,
            ltbl,
            brflags,
            xa_stream_enc_ripop(
              int64_t{139},
              r,
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{17}:
        {
          const auto t1 = al_tail(ins);
          const auto lbl = al_head(t1);
          const auto r = al_head(al_tail(t1));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{7}),
            gtbl,
            ltbl,
            brflags,
            xa_stream_enc_ripop(
              int64_t{137},
              r,
              lbl,
              va,
              al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
              acc
            )
          );
        }
        case int64_t{18}:
        {
          const auto r = al_head(al_tail(ins));
          const auto hi = xa_reg_hi(r);
          const auto opb = al_fx_add(int64_t{80}, xa_reg_lo(r));
          if (hi == int64_t{1}) {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{2}),
              gtbl,
              ltbl,
              brflags,
              al_cons((int64_t{144115188075855937LL} | al_shl(opb, int64_t{8})), acc)
            );
          } else {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{1}),
              gtbl,
              ltbl,
              brflags,
              al_cons((int64_t{72057594037927936LL} | opb), acc)
            );
          }
        }
        case int64_t{19}:
        {
          const auto r = al_head(al_tail(ins));
          const auto hi = xa_reg_hi(r);
          const auto opb = al_fx_add(int64_t{88}, xa_reg_lo(r));
          if (hi == int64_t{1}) {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{2}),
              gtbl,
              ltbl,
              brflags,
              al_cons((int64_t{144115188075855937LL} | al_shl(opb, int64_t{8})), acc)
            );
          } else {
            return xa_stream_fn_pass2_loop(
              rest,
              al_fx_add(va, int64_t{1}),
              gtbl,
              ltbl,
              brflags,
              al_cons((int64_t{72057594037927936LL} | opb), acc)
            );
          }
        }
        case int64_t{21}:
        {
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{1}),
            gtbl,
            ltbl,
            brflags,
            al_cons(int64_t{72057594037928131LL}, acc)
          );
        }
        case int64_t{22}:
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{28}:
        case int64_t{29}:
        case int64_t{30}:
        {
          const auto fields = al_tail(ins);
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{3}),
            gtbl,
            ltbl,
            brflags,
            al_cons(xa_enc_rr_word(xa_alu_rr_opcode(op), al_head(fields), al_head(al_tail(fields))), acc)
          );
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          const auto args = al_tail(ins);
          const auto dst = al_head(args);
          const auto cnt = al_head(al_tail(args));
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, xa_shiftri_size(cnt)),
            gtbl,
            ltbl,
            brflags,
            xa_enc_shiftr_raw(op, dst, cnt, acc)
          );
        }
        case int64_t{37}:
        {
          const auto t1 = al_tail(ins);
          return xa_stream_fn_pass2_loop(
            rest,
            al_fx_add(va, int64_t{4}),
            gtbl,
            ltbl,
            brflags,
            xa_enc_imulrr_raw(al_head(t1), al_head(al_tail(t1)), acc)
          );
        }
        default: break;
      }
    }
    const auto sz = xa_inst_size(ins, va);
    const auto nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc);
    return xa_stream_fn_pass2_loop(rest, al_fx_add(va, sz), gtbl, ltbl, brflags, nacc);
  }
}

/// Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`.
[[nodiscard]] AlVal xa_stream_fn_pass2_unaligned(auto insts, auto pos, auto vbase, auto gtbl, auto ltbl, auto brflags, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto rest = al_tail(insts);
    const auto op = al_head(ins);
    const auto va = al_fx_add(vbase, pos);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{50}:
        {
          const auto pad = xa_align8_pad(al_narrow<int64_t>(pos));
          return xa_stream_fn_pass2_unaligned(
            rest,
            al_fx_add(pos, pad),
            vbase,
            gtbl,
            ltbl,
            brflags,
            xa_push_zeros_raw(pad, acc)
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        case int64_t{267}:
        {
          const auto pad = [&]() -> AlVal {
            if (op == int64_t{51}) {
              return xa_align16_pad(al_narrow<int64_t>(pos));
            } else {
              return xa_align_op_pad(
                ins,
                al_narrow<int64_t>(pos),
                ((op == int64_t{267}) ? int64_t{63} : int64_t{31})
              );
            }
          }();
          return xa_stream_fn_pass2_unaligned(
            rest,
            al_fx_add(pos, pad),
            vbase,
            gtbl,
            ltbl,
            brflags,
            xa_push_nops_raw(pad, acc)
          );
        }
        case int64_t{5}:
        {
          const auto t1 = al_tail(ins);
          const auto cc = al_head(t1);
          const auto lbl = al_head(al_tail(t1));
          const auto issh = al_and(al_is_pair(brflags), [&]() -> AlVal { return al_head(brflags); });
          const auto nbr = al_if(al_is_pair(brflags), [&]() { return al_tail(brflags); }, [&]() { return nullptr; });
          if (al_truthy(issh)) {
            return xa_stream_fn_pass2_unaligned(
              rest,
              al_fx_add(pos, int64_t{2}),
              vbase,
              gtbl,
              ltbl,
              nbr,
              xa_enc_jccs_raw(
                cc,
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          } else {
            return xa_stream_fn_pass2_unaligned(
              rest,
              al_fx_add(pos, int64_t{6}),
              vbase,
              gtbl,
              ltbl,
              nbr,
              xa_stream_enc_jcc(
                cc,
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          }
        }
        case int64_t{7}:
        {
          const auto lbl = al_head(al_tail(ins));
          const auto issh = al_and(al_is_pair(brflags), [&]() -> AlVal { return al_head(brflags); });
          const auto nbr = al_if(al_is_pair(brflags), [&]() { return al_tail(brflags); }, [&]() { return nullptr; });
          if (al_truthy(issh)) {
            return xa_stream_fn_pass2_unaligned(
              rest,
              al_fx_add(pos, int64_t{2}),
              vbase,
              gtbl,
              ltbl,
              nbr,
              xa_enc_jmps_raw_to(
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          } else {
            return xa_stream_fn_pass2_unaligned(
              rest,
              al_fx_add(pos, int64_t{5}),
              vbase,
              gtbl,
              ltbl,
              nbr,
              xa_stream_enc_rel5(
                int64_t{233},
                lbl,
                va,
                al_if(al_is_int(lbl), [&]() { return ltbl; }, [&]() { return gtbl; }),
                acc
              )
            );
          }
        }
        default: break;
      }
    }
    const auto sz = xa_inst_size(ins, pos);
    const auto nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc);
    return xa_stream_fn_pass2_unaligned(rest, al_fx_add(pos, sz), vbase, gtbl, ltbl, brflags, nacc);
  }
}

/// Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path.
[[nodiscard]] int64_t xa_align_req_mask(auto insts, int64_t m) {
  if (al_is_null(insts)) {
    return m;
  } else {
    const auto op = al_head(al_head(insts));
    if (op == int64_t{267}) {
      return int64_t{63};
    } else if (op == int64_t{191}) {
      return xa_align_req_mask(al_tail(insts), int64_t{31});
    } else {
      return xa_align_req_mask(al_tail(insts), m);
    }
  }
}

/// Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback.
[[nodiscard]] AlVal xa_stream_fn_pass2(auto insts, auto pos, auto vbase, auto gtbl, auto ltbl, auto brflags, auto acc) {
  if (((vbase & int64_t{63}) == int64_t{0}) ||
    ((vbase & xa_align_req_mask(insts, int64_t{15})) == int64_t{0})) {
    return xa_stream_fn_pass2_loop(insts, al_fx_add(vbase, pos), gtbl, ltbl, brflags, acc);
  } else {
    return xa_stream_fn_pass2_unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc);
  }
}

/// Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
/// or relaxed label layout, and encodes pass-2 bytes.
[[nodiscard]] AlVal xa_stream_add_fn_ir_norm(auto ninsts, auto pos, auto vbase, auto gtbl, auto acc) {
  const auto p1 = xa_stream_pass1_align_fn(ninsts, pos, int64_t{0}, nullptr, int64_t{0});
  if (al_is_null(p1)) {
    return xa_stream_add_fn_ir_norm(xa_norm_insts_loop(ninsts, nullptr), pos, vbase, gtbl, acc);
  } else {
    const auto endpos = al_nth(int64_t{0}, p1);
    const auto tailrun = al_nth(int64_t{1}, p1);
    const auto evts = al_nth(int64_t{2}, p1);
    const auto nlbls = al_nth(int64_t{3}, p1);
    const auto hasbr = al_nth(int64_t{4}, p1);
    if (nlbls == int64_t{0}) {
      return al_list(
        endpos,
        gtbl,
        xa_stream_fn_pass2(ninsts, pos, vbase, gtbl, nullptr, nullptr, acc)
      );
    } else if (al_is_null(hasbr)) {
      const auto fevts = al_reverse(evts);
      const auto usemap = (nlbls > int64_t{8});
      const auto tp = xa_apply_evts_nobr(
        fevts,
        vbase,
        usemap,
        gtbl,
        al_if(al_truthy(usemap), [&]() { return AlMap{}; }, [&]() { return nullptr; })
      );
      const auto gtbl1 = al_head(tp);
      const auto ltbl1 = al_tail(tp);
      const auto nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, nullptr, acc);
      return al_list(endpos, gtbl1, nacc);
    } else {
      const auto fevts = al_reverse(evts);
      const auto usemap = (nlbls > int64_t{8});
      const auto tbla = al_if(al_truthy(usemap), [&]() { return xa_build_tbla_map(fevts, AlMap{}); }, [&]() { return xa_build_tbla_alist(fevts, nullptr); });
      const auto rel = xa_relax_fn_events(
        fevts,
        pos,
        vbase,
        tbla,
        usemap,
        gtbl,
        al_if(al_truthy(usemap), [&]() { return AlMap{}; }, [&]() { return nullptr; }),
        nullptr
      );
      const auto newpos = al_fx_add(al_head(rel), tailrun);
      const auto gtbl1 = al_nth(int64_t{1}, rel);
      const auto ltbl1 = al_nth(int64_t{2}, rel);
      const auto brflags = al_nth(int64_t{3}, rel);
      const auto nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, brflags, acc);
      return al_list(newpos, gtbl1, nacc);
    }
  }
}

/// Relax and stream-encode one function's IR without polluting the global label table with numeric local labels.
[[nodiscard]] AlVal xa_stream_add_fn_ir(auto insts, auto vbase, auto sst) {
  return xa_stream_add_fn_ir_norm(
    xa_x64_compact_tc_stores(xa_norm_insts(insts)),
    al_head(sst),
    vbase,
    al_nth(int64_t{1}, sst),
    al_nth(int64_t{2}, sst)
  );
}

/// Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
/// `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
[[nodiscard]] AlVal xa_stream_resolve_rels_rev(auto rrels, auto last, auto cvbase, auto tbl, auto acc) {
  if (al_is_null(rrels)) {
    return al_i64_vec_from_list(acc);
  } else {
    const auto rent = al_head(rrels);
    const auto fwd_idx = al_fx_sub(last, al_head(rent));
    const auto el = al_tail(rent);
    const auto lbl = al_head(el);
    const auto dst = al_get(tbl, lbl);
    if (al_is_null(dst)) {
      throw std::runtime_error(al_str(al_cat("Unknown x86 label: ", xa_gas_lbl(lbl))));
    } else {
      const auto nxt = al_fx_add(cvbase, al_tail(el));
      const auto rel = al_fx_sub(dst, nxt);
      if ((rel >= int64_t{-2147483648}) && (rel <= int64_t{2147483647})) {
        const auto pk = (int64_t{288230376151711744LL} | (rel & int64_t{4294967295LL}));
        return xa_stream_resolve_rels_rev(
          al_tail(rrels),
          last,
          cvbase,
          tbl,
          al_cons(fwd_idx, al_cons(pk, acc))
        );
      } else {
        throw std::runtime_error(al_str(al_cat("32-bit immediate/disp/rel out of range: ", xa_gas_lbl(lbl))));
      }
    }
  }
}

/// Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches.
[[nodiscard]] AlVal xa_stream_resolve_rels(auto rels, auto last, auto cvbase, auto tbl, [[maybe_unused]] auto acc) {
  if (al_is_null(rels)) {
    return al_i64_vec_from_list(nullptr);
  } else if (al_is_null(tbl)) {
    throw std::runtime_error(al_str(al_cat("Unknown x86 label: ", xa_gas_lbl(al_head(al_tail(al_head(rels)))))));
  } else {
    return xa_stream_resolve_rels_rev(al_reverse(rels), last, cvbase, tbl, nullptr);
  }
}

/// Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map.
[[nodiscard]] AlVal xa_stream_resolve_chunk(auto el, auto tbl) {
  const auto pvec = al_at_c<0>(el);
  const auto plen = al_at_c<1>(el);
  const auto rels = al_at_c<2>(el);
  const auto cvbase = al_at_c<3>(el);
  const auto rvec = xa_stream_resolve_rels(rels, al_fx_sub(plen, int64_t{1}), cvbase, tbl, nullptr);
  return std::vector<AlVal>{pvec, rvec};
}

/// Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk.
[[nodiscard]] AlVal xa_stream_resolve_ref(auto el, auto rem, auto tbl, auto out) {
  const auto lbl = al_head(el);
  const auto dst = xa_lookup_label(lbl, tbl);
  const auto nxt = al_tail(el);
  const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, nxt), lbl);
  const auto pk = xa_pk_u32(rel);
  return xa_stream_resolve_loop(rem, tbl, al_cons(pk, out));
}

/// Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
/// `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
[[nodiscard]] AlVal xa_stream_resolve_chunk_task(auto task) {
  const auto el = al_head(task);
  return xa_stream_resolve_rels(
    al_at_c<2>(el),
    al_fx_sub(al_at_c<1>(el), int64_t{1}),
    al_at_c<3>(el),
    al_tail(task),
    nullptr
  );
}

/// Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution.
[[nodiscard]] AlVal xa_stream_collect_vec_tasks(auto revacc, auto tbl, auto cnt, auto acc) {
  if (al_is_null(revacc)) {
    return al_cons(cnt, acc);
  } else {
    const auto el = al_head(revacc);
    if (al_is_vec(el)) {
      return xa_stream_collect_vec_tasks(
        al_tail(revacc),
        tbl,
        al_fx_add(cnt, int64_t{1}),
        al_cons(al_cons(el, tbl), acc)
      );
    } else {
      return xa_stream_collect_vec_tasks(al_tail(revacc), tbl, cnt, acc);
    }
  }
}

/// Convert a list of tasks into a vector for `pmap-vec`.
[[nodiscard]] AlVal xa_stream_tasks_to_vec(auto xs) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{};
  } else {
    return al_vec_from_list(xs);
  }
}

/// Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
/// patching scalar rel32 refs.
[[nodiscard]] AlVal xa_stream_resolve_par_loop(auto revacc, auto tbl, auto res_vec, auto vidx, auto out) {
  if (al_is_null(revacc)) {
    return out;
  } else {
    const auto el = al_head(revacc);
    if (al_is_pair(el)) {
      const auto lbl = al_head(el);
      const auto dst = xa_lookup_label(lbl, tbl);
      const auto nxt = al_tail(el);
      const auto rel = xa_chk_i32_lbl(al_fx_sub(dst, nxt), lbl);
      const auto pk = xa_pk_u32(rel);
      return xa_stream_resolve_par_loop(al_tail(revacc), tbl, res_vec, vidx, al_cons(pk, out));
    } else if (al_is_vec(el)) {
      return xa_stream_resolve_par_loop(
        al_tail(revacc),
        tbl,
        res_vec,
        al_fx_add(vidx, int64_t{1}),
        al_cons(std::vector<AlVal>{al_at_c<0>(el), al_at(res_vec, vidx)}, out)
      );
    } else {
      return xa_stream_resolve_par_loop(al_tail(revacc), tbl, res_vec, vidx, al_cons(el, out));
    }
  }
}

/// Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist.
[[nodiscard]] AlVal xa_stream_resolve_all(auto revacc, auto tbl, auto out) {
  const auto vc = xa_stream_collect_vec_tasks(revacc, tbl, int64_t{0}, nullptr);
  const auto cnt = al_head(vc);
  if (cnt >= int64_t{4}) {
    const auto tasks = xa_stream_tasks_to_vec(al_reverse(al_tail(vc)));
    const auto res_vec = al_pmap(xa_stream_resolve_chunk_task, tasks);
    return xa_stream_resolve_par_loop(revacc, tbl, res_vec, int64_t{0}, out);
  } else {
    return xa_stream_resolve_loop(revacc, tbl, out);
  }
}

/// Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector.
[[nodiscard]] AlVal xa_stream_resolve_loop(auto revacc, auto tbl, auto out) {
  if (al_is_null(revacc)) {
    return out;
  } else {
    const auto el = al_head(revacc);
    if (al_is_pair(el)) {
      return xa_stream_resolve_ref(el, al_tail(revacc), tbl, out);
    } else if (al_is_vec(el)) {
      return xa_stream_resolve_loop(
        al_tail(revacc),
        tbl,
        al_cons(xa_stream_resolve_chunk(el, tbl), out)
      );
    } else {
      return xa_stream_resolve_loop(al_tail(revacc), tbl, al_cons(el, out));
    }
  }
}

/// Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
/// initialized records, or members of a range traversed through start/end labels.
[[nodiscard]] AlVal xa_rt_bss_buffer_p(auto lbl) {
  return (al_equal(lbl, "rt_actor_buckets") ||
    al_equal(lbl, "rt_pool_l0_inline_job") ||
    al_equal(lbl, "rt_pool_l1_inline_job") ||
    al_equal(lbl, "rt_peer_buckets") ||
    al_equal(lbl, "rt_conn_pend") ||
    al_equal(lbl, "rt_hs_slots") ||
    al_equal(lbl, "rt_unix_fd_tab") ||
    al_equal(lbl, "rt_shm_tab") ||
    al_equal(lbl, "rt_proc_tab") ||
    al_equal(lbl, "rt_mmap_tab") ||
    al_equal(lbl, "rt_uring_tab") ||
    al_equal(lbl, "rt_pal_futex_table") ||
    al_equal(lbl, "rt_lib_init_errbuf") ||
    al_equal(lbl, "rt_lib_pool_thr") ||
    al_equal(lbl, "rt_slab_pool") ||
    al_equal(lbl, "xa_qs_cells"));
}

/// Recognize an optional alignment before the next object in either target's data IR.
// local
[[nodiscard]] AlVal xa_rt_bss_next_label_p(auto forms, auto label_op) {
  const auto op = al_head(al_head(forms));
  return (al_is_null(forms) ||
    al_eq(op, label_op) ||
    ((al_eq(op, int64_t{50}) ||
        al_eq(op, int64_t{51}) ||
        al_eq(op, al_sym("align8")) ||
        al_eq(op, al_sym("align16"))) &&
      al_eq(al_head(al_head(al_tail(forms))), label_op)));
}

/// Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
/// so every remaining directive sees the same offset modulo the strongest data alignment (16).
// local
[[nodiscard]] AlVal xa_rt_bss_split_loop(auto forms, auto label_op, auto zero_op, auto acc, auto size, auto labels) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(acc), al_cons(size, al_reverse(labels)));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto z = al_head(rem);
    const auto n = al_if((al_eq(al_head(f), label_op) && al_eq(al_head(z), zero_op)), [&]() { return al_nth(int64_t{1}, z); }, [&]() { return int64_t{0}; });
    if ((n > int64_t{0}) &&
      ((n & int64_t{15}) == int64_t{0}) &&
      al_truthy(xa_rt_bss_buffer_p(al_nth(int64_t{1}, f))) &&
      (!(al_eq(al_head(al_head(acc)), label_op))) &&
      al_truthy(xa_rt_bss_next_label_p(al_tail(rem), label_op))) {
      return xa_rt_bss_split_loop(
        al_tail(rem),
        label_op,
        zero_op,
        acc,
        al_fx_add(size, n),
        al_cons(al_cons(al_nth(int64_t{1}, f), size), labels)
      );
    } else {
      return xa_rt_bss_split_loop(rem, label_op, zero_op, al_cons(f, acc), size, labels);
    }
  }
}

/// Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets).
[[nodiscard]] AlVal xa_rt_bss_split(auto forms, auto label_op, auto zero_op) {
  return xa_rt_bss_split_loop(forms, label_op, zero_op, nullptr, int64_t{0}, nullptr);
}

/// Bind the relocated zero-buffer labels in a static address table or an object offset map.
[[nodiscard]] AlVal xa_rt_bss_bind_labels(auto labels, auto base, auto tbl) {
  if (al_is_null(labels)) {
    return tbl;
  } else {
    const auto lbl_off = al_head(labels);
    return xa_rt_bss_bind_labels(
      al_tail(labels),
      base,
      xa_lbl_put(al_head(lbl_off), al_fx_add(base, al_tail(lbl_off)), tbl)
    );
  }
}

/// Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
/// `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
[[nodiscard]] AlVal xa_stream_finish_elf_opts(auto sst, auto rtdata, auto udata, auto bsssize, auto note_desc) {
  return al_at_c<0>(xa_stream_finish_elf_parts(sst, rtdata, udata, bsssize, note_desc));
}

/// `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
/// data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
/// build (src/xa_dwarf.aln) describes the unchanged image.
[[nodiscard]] AlVal xa_stream_finish_elf_parts(auto sst, auto rtdata, auto udata, auto bsssize, auto note_desc) {
  const auto vbase = int64_t{4194304};
  const auto codeend = al_head(sst);
  const auto tbl1 = al_nth(int64_t{1}, sst);
  const auto codeacc = al_nth(int64_t{2}, sst);
  const auto dataoff = xa_page_align(codeend);
  const auto datavaddr = (vbase + dataoff);
  const auto rt_split = xa_rt_bss_split(rtdata, int64_t{0}, int64_t{49});
  const auto u_split = xa_rt_bss_split(udata, int64_t{0}, int64_t{49});
  const auto prd = xa_pass1_data(al_head(rt_split), int64_t{0}, datavaddr, tbl1);
  const auto rtnorm = al_head(prd);
  const auto rtdsz = al_head(al_tail(prd));
  const auto pud = xa_pass1_data(al_head(u_split), rtdsz, datavaddr, al_tail(al_tail(prd)));
  const auto unorm = al_head(pud);
  const auto datasz = al_head(al_tail(pud));
  const auto tbl2 = al_tail(al_tail(pud));
  const auto bssbase = al_fx_add(datasz, xa_align8_pad(datasz));
  const auto bssend = al_fx_add(bssbase, bsssize);
  const auto rt_bss_size = al_head(al_tail(rt_split));
  const auto rt_bss_base = al_if((rt_bss_size == int64_t{0}), [&]() { return bssend; }, [&]() { return al_fx_add(bssend, xa_align16_pad(bssend)); });
  const auto u_bss_size = al_head(al_tail(u_split));
  const auto u_bss_base = [&]() -> AlVal {
    const auto e = al_fx_add(rt_bss_base, rt_bss_size);
    if (u_bss_size == int64_t{0}) {
      return e;
    } else {
      return al_fx_add(e, xa_align16_pad(e));
    }
  }();
  const auto tbl3a = xa_rt_bss_bind_labels(
    al_tail(al_tail(rt_split)),
    al_fx_add(datavaddr, rt_bss_base),
    xa_lbl_put("xa_bss_base", al_fx_add(datavaddr, bssbase), tbl2)
  );
  const auto tbl3 = xa_rt_bss_bind_labels(
    al_tail(al_tail(u_split)),
    al_fx_add(datavaddr, u_bss_base),
    tbl3a
  );
  const auto entry = xa_lookup_label("_start", tbl3);
  const auto dmemsz = al_fx_add(u_bss_base, u_bss_size);
  const auto padlen = (dataoff - codeend);
  const auto r5a = xa_pass2_raw_loop(rtnorm, int64_t{0}, datavaddr, tbl3, nullptr);
  const auto r5 = xa_pass2_raw_loop(unorm, rtdsz, datavaddr, tbl3, r5a);
  const auto datachunks = al_reverse(r5);
  const auto bodychunks = xa_stream_resolve_all(codeacc, tbl3, xa_push_zeros_raw(padlen, datachunks));
  const auto note_p = (!al_is_null(note_desc));
  const auto h0 = xa_push_elf_ehdr_phnum_raw(
    entry,
    (al_truthy(note_p) ? int64_t{3} : int64_t{2}),
    nullptr
  );
  const auto h1 = xa_push_elf_phdr_raw(int64_t{5}, int64_t{0}, vbase, codeend, codeend, h0);
  const auto h2 = xa_push_elf_phdr_raw(int64_t{6}, dataoff, datavaddr, datasz, dmemsz, h1);
  const auto h3 = xa_push_zeros_raw(
    xa_elf_hdr_pad(
      al_if(al_truthy(note_p), [&]() { return xa_elf_air_jit_code_off(); }, [&]() { return xa_elf_code_off(); }),
      (al_truthy(note_p) ? int64_t{272} : int64_t{176})
    ),
    al_if(al_truthy(note_p), [&]() { return xa_push_air_jit_note_raw(vbase, note_desc, h2); }, [&]() { return h2; })
  );
  const auto chunks = xa_rev_prepend(h3, bodychunks);
  const auto totbytes = (dataoff + datasz);
  return std::vector<AlVal>{
    al_cons(totbytes, chunks),
    tbl3,
    codeend,
    dataoff,
    datasz,
    dmemsz,
    note_p,
  };
}

/// Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses.
[[nodiscard]] AlVal xa_stream_finish_jit(auto sst, auto udata, auto jitvbase) {
  const auto codeend = al_head(sst);
  const auto tbl1 = al_nth(int64_t{1}, sst);
  const auto codeacc = al_nth(int64_t{2}, sst);
  const auto dnorm = xa_norm_insts(udata);
  const auto dataoff = xa_page_align(codeend);
  const auto datavaddr = (jitvbase + dataoff);
  const auto p1d = xa_pass1_loop(dnorm, int64_t{0}, datavaddr, tbl1);
  const auto datasz = al_head(p1d);
  const auto tbl2 = al_tail(p1d);
  const auto initaddr = xa_lookup_label("xa_init_program", tbl2);
  const auto expaddr = xa_lookup_label("xa_exports_table", tbl2);
  const auto gsaddr = xa_lookup_label("xa_user_globals_start", tbl2);
  const auto geaddr = xa_lookup_label("xa_user_globals_end", tbl2);
  const auto padlen = (dataoff - codeend);
  const auto r2 = xa_push_zeros_raw(padlen, codeacc);
  const auto r3 = xa_pass2_raw_loop(dnorm, int64_t{0}, datavaddr, tbl2, r2);
  const auto chunks = xa_stream_resolve_loop(r3, tbl2, nullptr);
  const auto totbytes = (dataoff + datasz);
  return al_list(totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks);
}

/// Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text.
[[nodiscard]] std::string xa_pk_hex_loop(int64_t val, int64_t cnt, XaIrStrList acc) {
  if (cnt <= int64_t{0}) {
    return xa_join_rev(acc);
  } else {
    const auto b = (val & int64_t{255});
    const auto nxt = al_shr(val, int64_t{8});
    return xa_pk_hex_loop(nxt, al_fx_sub(cnt, int64_t{1}), al_cons(xa_hex_byte(b), acc));
  }
}

/// Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order.
[[nodiscard]] std::string xa_pvec_chunk_hex_loop(std::vector<int64_t> pvec, int64_t plen, std::vector<int64_t> rvec, int64_t rlen, int64_t pi, int64_t ri, XaIrStrList acc) {
  if (pi >= plen) {
    return xa_join_rev(acc);
  } else {
    const auto has_rel = ((ri < rlen) && (pi == al_vec_ref(rvec, ri)));
    const auto v = al_if(al_truthy(has_rel), [&]() { return al_vec_ref(rvec, al_fx_add(ri, int64_t{1})); }, [&]() { return al_vec_ref(pvec, pi); });
    const auto nri = al_if(al_truthy(has_rel), [&]() { return al_fx_add(ri, int64_t{2}); }, [&]() { return ri; });
    const auto h = al_if((v < int64_t{0}), [&]() { return xa_hex_zeros_loop((int64_t{0} - v), nullptr); }, [&]() { return xa_pk_hex_loop(v, al_shr(v, int64_t{56}), nullptr); });
    return xa_pvec_chunk_hex_loop(
      pvec,
      plen,
      rvec,
      rlen,
      al_fx_add(pi, int64_t{1}),
      nri,
      al_cons(h, acc)
    );
  }
}

/// Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex.
[[nodiscard]] std::string xa_chunk_to_hex(auto ch) {
  if (al_is_str(ch)) {
    return xa_hex_ascii(ch);
  } else if (al_is_vec(ch)) {
    const auto pvec = al_at_c<0>(ch);
    const auto rvec = al_at_c<1>(ch);
    return xa_pvec_chunk_hex_loop(
      pvec,
      al_len(pvec),
      rvec,
      al_len(rvec),
      int64_t{0},
      int64_t{0},
      nullptr
    );
  } else if (ch < int64_t{0}) {
    return xa_hex_zeros_loop((int64_t{0} - ch), nullptr);
  } else {
    const auto cnt = al_shr(ch, int64_t{56});
    return xa_pk_hex_loop(al_narrow<int64_t>(ch), cnt, nullptr);
  }
}

/// Tail-recursively convert an entire packed ELF chunk list into one hex string.
[[nodiscard]] std::string xa_chunks_to_hex_loop(std::vector<AlVal> xs, XaIrStrList acc) {
  if (al_list_empty(xs)) {
    return xa_join_rev(acc);
  } else {
    return xa_chunks_to_hex_loop(al_tail(xs), al_cons(xa_chunk_to_hex(al_head(xs)), acc));
  }
}

/// Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
/// within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
[[nodiscard]] AlVal xa_chunks_to_hex_safe_loop(std::vector<AlVal> xs, int64_t tot, XaIrStrList acc) {
  if (al_list_empty(xs)) {
    if (tot <= int64_t{67108864}) {
      return xa_join_rev(acc);
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto h = xa_chunk_to_hex(al_head(xs));
    return xa_chunks_to_hex_safe_loop(al_tail(xs), (tot + al_len(h)), al_cons(h, acc));
  }
}

/// Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF).
[[nodiscard]] AlVal xa_chunks_to_hex_safe(std::vector<AlVal> xs) {
  return xa_chunks_to_hex_safe_loop(xs, int64_t{0}, nullptr);
}

/// Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc.
[[nodiscard]] AlVal xa_obj_unpack_pk(auto val, auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    return xa_obj_unpack_pk(
      al_shr(val, int64_t{8}),
      al_fx_sub(cnt, int64_t{1}),
      al_cons((val & int64_t{255}), acc)
    );
  }
}

/// Push raw bytes of string s[i..lim) onto reversed byte list acc.
[[nodiscard]] AlVal xa_obj_unpack_str(auto s, auto i, auto lim, auto acc) {
  if (i >= lim) {
    return acc;
  } else {
    return xa_obj_unpack_str(s, al_fx_add(i, int64_t{1}), lim, al_cons(al_at(s, i), acc));
  }
}

/// Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255).
[[nodiscard]] AlVal xa_obj_unpack_chunks_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ch = al_head(xs);
    return xa_obj_unpack_chunks_loop(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_str(ch)) {
          return xa_obj_unpack_str(ch, int64_t{0}, al_len(ch), acc);
        } else if (ch < int64_t{0}) {
          return xa_gcd_zeros((int64_t{0} - ch), acc);
        } else {
          return xa_obj_unpack_pk(ch, al_shr(ch, int64_t{56}), acc);
        }
      }()
    );
  }
}

/// Grow zero padding geometrically so a large .zero form never allocates one cell per byte.
// local
[[nodiscard]] AlVal xa_obj_zero_str_loop(auto n, auto zeros) {
  const auto sz = al_len(zeros);
  const auto left = al_fx_sub(n, sz);
  if (left == int64_t{0}) {
    return zeros;
  } else if (left < int64_t{0}) {
    return al_sub(zeros, int64_t{0}, n);
  } else if (left < sz) {
    return al_cat(zeros, al_sub(zeros, int64_t{0}, left));
  } else {
    return xa_obj_zero_str_loop(n, al_cat(zeros, zeros));
  }
}

/// Decode one raw-encoder chunk without exploding its packed bytes into individual cells.
// local
[[nodiscard]] AlVal xa_obj_chunk_str(auto ch) {
  if (al_is_str(ch)) {
    return ch;
  } else if (ch < int64_t{0}) {
    return xa_obj_zero_str_loop(al_fx_sub(int64_t{0}, ch), al_bytes_u64(int64_t{0}));
  } else {
    const auto n = al_shr(ch, int64_t{56});
    const auto xar_case_k = n;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          return al_bytes_byte((ch & int64_t{255}));
        }
        case int64_t{4}:
        {
          return al_bytes_u32((ch & int64_t{4294967295LL}));
        }
        default: break;
      }
    }
    return al_sub(al_bytes_u64(ch), int64_t{0}, n);
  }
}

/// Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy.
// local
[[nodiscard]] AlVal xa_obj_chunks_str_loop(auto xs, auto blk, auto nblk, auto done) {
  if (al_is_null(xs)) {
    return al_bytes_concat(al_if(al_is_null(blk), [&]() { return done; }, [&]() { return al_cons(al_bytes_concat(blk), done); }));
  } else if (nblk >= int64_t{1024}) {
    return xa_obj_chunks_str_loop(xs, nullptr, int64_t{0}, al_cons(al_bytes_concat(blk), done));
  } else {
    return xa_obj_chunks_str_loop(
      al_tail(xs),
      al_cons(xa_obj_chunk_str(al_head(xs)), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives.
[[nodiscard]] AlVal xa_obj_chunks_str(auto xs) {
  return xa_obj_chunks_str_loop(xs, nullptr, int64_t{0}, nullptr);
}

/// Return true when label string starts with '.' (compiler-internal basic-block label).
[[nodiscard]] AlVal xa_obj_dot_lbl_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return al_or(
            (al_at_c<0>(s) == int64_t{46}),
            [&]() -> AlVal {
              return ((al_len(s) >= int64_t{5}) && al_string_eq_at(s, int64_t{0}, "xdbg_"));
            }
          );
        }
      );
    }
  );
}

/// Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
/// a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
[[nodiscard]] AlVal xa_obj_x64_pass1(auto insts, auto pos, auto lmap, auto rev_ord) {
  if (al_is_null(insts)) {
    return al_list(pos, lmap, al_reverse(rev_ord));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(lmap, lbl)) {
        throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: duplicate label definition: ", al_str(lbl))));
      } else {
        return xa_obj_x64_pass1(
          al_tail(insts),
          pos,
          al_put(lmap, lbl, pos),
          al_cons(al_cons(lbl, pos), rev_ord)
        );
      }
    } else {
      return xa_obj_x64_pass1(al_tail(insts), al_fx_add(pos, xa_inst_size(ins, pos)), lmap, rev_ord);
    }
  }
}

/// Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none.
[[nodiscard]] AlVal xa_obj_x64_next_nondot_off(auto ord, auto sec_end) {
  if (al_is_null(ord)) {
    return sec_end;
  } else if ((!al_is_str(al_head(al_head(ord)))) || al_truthy(xa_obj_dot_lbl_p(al_head(al_head(ord))))) {
    return xa_obj_x64_next_nondot_off(al_tail(ord), sec_end);
  } else {
    return al_tail(al_head(ord));
  }
}

/// Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size.
[[nodiscard]] AlVal xa_obj_x64_mk_sec_syms(auto ord, auto sec, auto sec_end, auto kind, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else {
    const auto cur = al_head(ord);
    const auto nm = al_head(cur);
    const auto off = al_tail(cur);
    if (!al_is_str(nm)) {
      return xa_obj_x64_mk_sec_syms(al_tail(ord), sec, sec_end, kind, acc);
    } else {
      const auto sz = [&]() -> AlVal {
        if (al_truthy(xa_obj_dot_lbl_p(nm))) {
          return int64_t{0};
        } else if (al_eq(kind, al_sym("func"))) {
          return al_fx_sub(xa_obj_x64_next_nondot_off(al_tail(ord), sec_end), off);
        } else if (al_is_pair(al_tail(ord))) {
          return al_fx_sub(al_tail(al_head(al_tail(ord))), off);
        } else {
          return al_fx_sub(sec_end, off);
        }
      }();
      return xa_obj_x64_mk_sec_syms(
        al_tail(ord),
        sec,
        sec_end,
        kind,
        al_cons(al_list(
          nm,
          sec,
          off,
          al_if((sz < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return sz; }),
          kind
        ), acc)
      );
    }
  }
}

/// Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined.
[[nodiscard]] AlVal xa_obj_x64_classify_lbl(auto lbl, auto text_m, auto data_m, auto bss_m, auto ext_m) {
  if (al_has(text_m, lbl)) {
    return al_sym("text");
  } else if (al_has(data_m, lbl)) {
    return al_sym("data");
  } else if (al_has(bss_m, lbl)) {
    return al_sym("bss");
  } else if (al_has(ext_m, lbl)) {
    return al_sym("ext");
  } else {
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: undefined symbol reference: ", lbl)));
  }
}

/// Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`.
// local
[[nodiscard]] AlVal xa_obj_x64_enc_movdqu_xrip(auto ins, auto pos, auto sz, auto text_m, auto data_m, auto bss_m, auto ext_m, auto bytes_acc, auto rels_acc) {
  const auto x = xa_chk_reg16(al_nth(int64_t{1}, ins), "movdqu-xrip");
  const auto lbl = al_nth(int64_t{2}, ins);
  const auto hi = xa_reg_hi(x);
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(x), int64_t{5});
  const auto skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
  const auto local_p = (al_eq(skind, al_sym("text")) && (!al_is_str(lbl)));
  const auto disp = al_if(al_truthy(local_p), [&]() { return al_fx_sub(al_get(text_m, lbl), al_fx_add(pos, sz)); }, [&]() { return int64_t{0}; });
  const auto pfx = al_if((hi == int64_t{1}), [&]() { return xa_pk5(int64_t{243}, int64_t{68}, int64_t{15}, int64_t{111}, mrm); }, [&]() { return xa_pk4(int64_t{243}, int64_t{15}, int64_t{111}, mrm); });
  const auto nb = al_cons(xa_pk_u32(disp), al_cons(pfx, bytes_acc));
  const auto nr = [&]() -> AlVal {
    if (al_truthy(local_p)) {
      return rels_acc;
    } else {
      return al_cons(al_list(
        al_fx_add(pos, ((hi == int64_t{1}) ? int64_t{5} : int64_t{4})),
        al_sym("x64-pc32"),
        skind,
        lbl,
        int64_t{0},
        al_fx_add(pos, sz)
      ), rels_acc);
    }
  }();
  return al_cons(nb, nr);
}

/// Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
/// RIP and external PLT32 relocs.
[[nodiscard]] AlVal xa_obj_x64_pass2_code(auto insts, auto pos, auto text_m, auto data_m, auto bss_m, auto ext_m, auto bytes_acc, auto rels_acc) {
  if (al_is_null(insts)) {
    return al_cons(bytes_acc, al_reverse(rels_acc));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto sz = xa_inst_size(ins, pos);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_obj_x64_pass2_code(
            al_tail(insts),
            pos,
            text_m,
            data_m,
            bss_m,
            ext_m,
            bytes_acc,
            rels_acc
          );
        }
        case int64_t{7}:
        case int64_t{9}:
        {
          const auto lbl = al_nth(int64_t{1}, ins);
          if (al_has(text_m, lbl)) {
            return xa_obj_x64_pass2_code(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              xa_enc_rel5_dst(
                ((op == int64_t{9}) ? int64_t{232} : int64_t{233}),
                lbl,
                al_get(text_m, lbl),
                pos,
                bytes_acc
              ),
              rels_acc
            );
          } else if (al_has(ext_m, lbl)) {
            return xa_obj_x64_pass2_code(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              al_cons(xa_pk1_u32(((op == int64_t{9}) ? int64_t{232} : int64_t{233}), int64_t{0}), bytes_acc),
              al_cons(al_list(
                al_fx_add(pos, int64_t{1}),
                al_sym("x64-plt32"),
                al_sym("ext"),
                lbl,
                int64_t{0},
                al_fx_add(pos, int64_t{5})
              ), rels_acc)
            );
          } else {
            throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: undefined call/jmp target: ", lbl)));
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{8}:
        {
          const auto lbl = al_if((op == int64_t{8}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
          const auto dst = al_get(text_m, lbl);
          if (al_is_null(dst)) {
            throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: undefined intra-text branch target: ", lbl)));
          } else {
            const auto nb = [&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{5}:
                  {
                    return xa_enc_jcc_dst(al_nth(int64_t{1}, ins), lbl, dst, pos, bytes_acc);
                  }
                  case int64_t{6}:
                  {
                    return xa_enc_jccs_raw(al_nth(int64_t{1}, ins), lbl, pos, text_m, bytes_acc);
                  }
                  default: break;
                }
              }
              return xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc);
            }();
            return xa_obj_x64_pass2_code(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              nb,
              rels_acc
            );
          }
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        {
          const auto lbl = al_if((op == int64_t{17}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
          const auto r = al_if((op == int64_t{17}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
          const auto opc = [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{15}:
                {
                  return int64_t{141};
                }
                case int64_t{16}:
                {
                  return int64_t{139};
                }
                default: break;
              }
            }
            return int64_t{137};
          }();
          const auto skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
          const auto local_p = (al_eq(skind, al_sym("text")) && (!al_is_str(lbl)));
          const auto disp = al_if(al_truthy(local_p), [&]() { return al_fx_sub(al_get(text_m, lbl), al_fx_add(pos, int64_t{7})); }, [&]() { return int64_t{0}; });
          const auto nb = al_cons(xa_pk3_u32(
            xa_rex_w1(xa_reg_hi(r), int64_t{0}),
            opc,
            xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{5}),
            disp
          ), bytes_acc);
          const auto nr = [&]() -> AlVal {
            if (al_truthy(local_p)) {
              return rels_acc;
            } else {
              return al_cons(al_list(
                al_fx_add(pos, int64_t{3}),
                al_sym("x64-pc32"),
                skind,
                lbl,
                int64_t{0},
                al_fx_add(pos, int64_t{7})
              ), rels_acc);
            }
          }();
          return xa_obj_x64_pass2_code(
            al_tail(insts),
            al_fx_add(pos, sz),
            text_m,
            data_m,
            bss_m,
            ext_m,
            nb,
            nr
          );
        }
        case int64_t{180}:
        {
          const auto res = xa_obj_x64_enc_movdqu_xrip(
            ins,
            pos,
            sz,
            text_m,
            data_m,
            bss_m,
            ext_m,
            bytes_acc,
            rels_acc
          );
          return xa_obj_x64_pass2_code(
            al_tail(insts),
            al_fx_add(pos, sz),
            text_m,
            data_m,
            bss_m,
            ext_m,
            al_head(res),
            al_tail(res)
          );
        }
        case int64_t{47}:
        {
          throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: ", al_str(al_nth(int64_t{1}, ins)))));
        }
        default: break;
      }
    }
    return xa_obj_x64_pass2_code(
      al_tail(insts),
      al_fx_add(pos, sz),
      text_m,
      data_m,
      bss_m,
      ext_m,
      xa_enc_inst_raw(ins, pos, text_m, bytes_acc),
      rels_acc
    );
  }
}

/// Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries.
[[nodiscard]] AlVal xa_obj_x64_pass2_data(auto insts, auto pos, auto text_m, auto data_m, auto bss_m, auto ext_m, auto bytes_acc, auto rels_acc) {
  if (al_is_null(insts)) {
    return al_cons(bytes_acc, al_reverse(rels_acc));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto sz = xa_inst_size(ins, pos);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            pos,
            text_m,
            data_m,
            bss_m,
            ext_m,
            bytes_acc,
            rels_acc
          );
        }
        case int64_t{46}:
        {
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, int64_t{8}),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_data_u64_raw(al_nth(int64_t{1}, ins), bytes_acc),
            rels_acc
          );
        }
        case int64_t{47}:
        {
          const auto lbl = al_nth(int64_t{1}, ins);
          const auto skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, int64_t{8}),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_zeros_raw(int64_t{8}, bytes_acc),
            al_cons(al_list(pos, skind, lbl, int64_t{0}), rels_acc)
          );
        }
        case int64_t{48}:
        {
          const auto s = al_nth(int64_t{1}, ins);
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, al_len(s)),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_ascii_raw(s, bytes_acc),
            rels_acc
          );
        }
        case int64_t{49}:
        {
          const auto n = al_nth(int64_t{1}, ins);
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, n),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_zeros_raw(n, bytes_acc),
            rels_acc
          );
        }
        case int64_t{50}:
        {
          const auto pad = xa_align8_pad(al_narrow<int64_t>(pos));
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, pad),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_zeros_raw(pad, bytes_acc),
            rels_acc
          );
        }
        case int64_t{51}:
        {
          const auto pad = xa_align16_pad(al_narrow<int64_t>(pos));
          return xa_obj_x64_pass2_data(
            al_tail(insts),
            al_fx_add(pos, pad),
            text_m,
            data_m,
            bss_m,
            ext_m,
            xa_push_zeros_raw(pad, bytes_acc),
            rels_acc
          );
        }
        default: break;
      }
    }
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: unsupported .data opcode: ", al_str(op))));
  }
}

/// Build a lookup map from a list of string keys to t.
[[nodiscard]] AlVal xa_obj_x64_str_set(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_obj_x64_str_set(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records.
[[nodiscard]] AlVal xa_obj_x64_index_bss(auto pairs, auto m, auto syms) {
  if (al_is_null(pairs)) {
    return al_cons(m, al_reverse(syms));
  } else {
    const auto p = al_head(pairs);
    const auto nm = al_head(p);
    const auto off = al_tail(p);
    return xa_obj_x64_index_bss(
      al_tail(pairs),
      al_put(m, nm, off),
      al_cons(al_list(nm, al_sym("bss"), off, int64_t{0}, al_sym("obj")), syms)
    );
  }
}

/// Build a name -> sym-record lookup map from local symbol definitions.
[[nodiscard]] AlVal xa_obj_x64_sym_map(auto syms, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    return xa_obj_x64_sym_map(
      al_tail(syms),
      al_put(m, al_nth(int64_t{0}, al_head(syms)), al_head(syms))
    );
  }
}

/// Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs.
[[nodiscard]] AlVal xa_obj_x64_resolve_globals(auto gdefs, auto sym_m, auto acc) {
  if (al_is_null(gdefs)) {
    return al_reverse(acc);
  } else {
    const auto g = al_head(gdefs);
    if (al_is_pair(g)) {
      return xa_obj_x64_resolve_globals(al_tail(gdefs), sym_m, al_cons(g, acc));
    } else {
      const auto hit = al_get(sym_m, g);
      if (al_is_null(hit)) {
        throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: exported global symbol not defined: ", al_str(g))));
      } else {
        return xa_obj_x64_resolve_globals(al_tail(gdefs), sym_m, al_cons(hit, acc));
      }
    }
  }
}

/// Look up an optional key in opts alist, returning default when absent.
[[nodiscard]] AlVal xa_obj_x64_opt_get(auto opts, auto key, auto defval) {
  if (al_is_null(opts)) {
    return defval;
  } else if (al_is_pair(al_head(opts)) && al_equal(al_head(al_head(opts)), key)) {
    return al_tail(al_head(opts));
  } else {
    return xa_obj_x64_opt_get(al_tail(opts), key, defval);
  }
}

/// Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling.
[[nodiscard]] AlVal xa_obj_x64_apply_sym_names(auto syms, auto name_m, auto acc) {
  if (al_is_null(syms)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(syms);
    const auto hit = al_if(al_is_null(name_m), [&]() { return nullptr; }, [&]() { return al_get(name_m, al_nth(int64_t{0}, s)); });
    return xa_obj_x64_apply_sym_names(
      al_tail(syms),
      name_m,
      al_cons([&]() -> AlVal {
        if (al_is_str(hit)) {
          return al_list(
            al_nth(int64_t{0}, s),
            al_nth(int64_t{1}, s),
            al_nth(int64_t{2}, s),
            al_nth(int64_t{3}, s),
            al_nth(int64_t{4}, s),
            hit
          );
        } else {
          return s;
        }
      }(), acc)
    );
  }
}

/// Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads.
// local
[[nodiscard]] AlVal xa_obj_x64_section_payload(auto chunks, auto flat_p) {
  if (al_truthy(flat_p)) {
    return xa_obj_chunks_str(chunks);
  } else {
    return xa_obj_unpack_chunks_loop(al_reverse(chunks), nullptr);
  }
}

/// Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
/// relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
/// old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
// local
[[nodiscard]] AlVal xa_obj_x64_chk_sec_size(auto bytes, auto sz, auto what) {
  if (al_len(bytes) == sz) {
    return bytes;
  } else {
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: pass 2 emitted ", al_cat(al_str(al_len(bytes)), al_cat(" ", al_cat(what, al_cat(" bytes but pass 1 sized ", al_str(sz))))))));
  }
}

/// Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks.
// local
[[nodiscard]] AlVal xa_emit_x64_obj_bundle_format(auto code_insts, auto data_insts, auto bss_size, auto global_defs, auto ext_syms, auto opts, auto flat_p) {
  const auto ncode0 = xa_norm_insts(code_insts);
  const auto ncode = al_if(al_truthy(flat_p), [&]() { return al_nth(int64_t{2}, xa_relax_code_chunk(ncode0, int64_t{0}, int64_t{0}, nullptr)); }, [&]() { return ncode0; });
  const auto ndata = xa_norm_insts(data_insts);
  const auto cp1 = xa_obj_x64_pass1(ncode, int64_t{0}, AlMap{}, nullptr);
  const auto text_sz = al_nth(int64_t{0}, cp1);
  const auto text_m = al_nth(int64_t{1}, cp1);
  const auto text_ord = al_nth(int64_t{2}, cp1);
  const auto dp1 = xa_obj_x64_pass1(ndata, int64_t{0}, AlMap{}, nullptr);
  const auto data_sz = al_nth(int64_t{0}, dp1);
  const auto data_m = al_nth(int64_t{1}, dp1);
  const auto data_ord = al_nth(int64_t{2}, dp1);
  const auto bss_pairs0 = xa_obj_x64_opt_get(opts, al_sym("bss-labels"), nullptr);
  const auto bss_pairs = al_if(al_is_null(al_assoc("xa_bss_base", bss_pairs0)), [&]() { return al_cons(al_cons("xa_bss_base", int64_t{0}), bss_pairs0); }, [&]() { return bss_pairs0; });
  const auto bss_r = xa_obj_x64_index_bss(bss_pairs, AlMap{}, nullptr);
  const auto rt_bss_labels = xa_obj_x64_opt_get(opts, al_sym("rt-bss-labels"), nullptr);
  const auto bss_m = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, al_head(bss_r));
  const auto bss_syms = xa_append_fast(
    al_tail(bss_r),
    xa_obj_x64_mk_sec_syms(rt_bss_labels, al_sym("bss"), bss_size, al_sym("obj"), nullptr)
  );
  const auto ext_m = xa_obj_x64_str_set(ext_syms, AlMap{});
  const auto sym_names = xa_obj_x64_opt_get(opts, al_sym("sym-names"), nullptr);
  const auto text_syms0 = xa_obj_x64_mk_sec_syms(text_ord, al_sym("text"), text_sz, al_sym("func"), nullptr);
  const auto text_syms = al_if(al_is_null(sym_names), [&]() { return text_syms0; }, [&]() { return xa_obj_x64_apply_sym_names(text_syms0, sym_names, nullptr); });
  const auto data_syms = xa_obj_x64_mk_sec_syms(data_ord, al_sym("data"), data_sz, al_sym("obj"), nullptr);
  const auto local_defs = al_append(text_syms, al_append(data_syms, bss_syms));
  const auto sym_m = xa_obj_x64_sym_map(local_defs, AlMap{});
  const auto gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, nullptr);
  const auto cp2 = xa_obj_x64_pass2_code(ncode, int64_t{0}, text_m, data_m, bss_m, ext_m, nullptr, nullptr);
  const auto text_bytes = xa_obj_x64_chk_sec_size(
    xa_obj_x64_section_payload(al_head(cp2), flat_p),
    text_sz,
    ".text"
  );
  const auto dp2 = xa_obj_x64_pass2_data(ndata, int64_t{0}, text_m, data_m, bss_m, ext_m, nullptr, nullptr);
  const auto data_bytes = xa_obj_x64_chk_sec_size(
    xa_obj_x64_section_payload(al_head(dp2), flat_p),
    data_sz,
    ".data"
  );
  const auto tmap = xa_obj_map_num_trelocs(al_tail(cp2), text_m, data_m, AlMap{}, nullptr, nullptr);
  const auto dmap = xa_obj_map_num_drelocs(
    al_tail(dp2),
    text_m,
    data_m,
    al_nth(int64_t{2}, tmap),
    al_nth(int64_t{1}, tmap),
    nullptr
  );
  const auto trelocs = al_nth(int64_t{0}, tmap);
  const auto drelocs = al_nth(int64_t{0}, dmap);
  const auto local_defs_all = xa_append_fast(local_defs, al_reverse(al_nth(int64_t{1}, dmap)));
  const auto lib_p = xa_obj_x64_opt_get(opts, al_sym("lib-p"), nullptr);
  const auto lib_pfx = xa_obj_x64_opt_get(opts, al_sym("lib-pfx"), "");
  return al_list(
    "x86-64",
    "linux",
    "elf64",
    lib_p,
    lib_pfx,
    int64_t{0},
    int64_t{0},
    text_bytes,
    data_bytes,
    bss_size,
    trelocs,
    drelocs,
    local_defs_all,
    gdefs_resolved,
    ext_syms
  );
}

/// Preserve the byte-list bundle interface for direct, unoptioned assembler callers.
[[nodiscard]] AlVal xa_emit_x64_obj_bundle(auto code_insts, auto data_insts, auto bss_size, auto global_defs, auto ext_syms, auto opts) {
  return xa_emit_x64_obj_bundle_format(
    code_insts,
    data_insts,
    bss_size,
    global_defs,
    ext_syms,
    opts,
    nullptr
  );
}

/// Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32).
[[nodiscard]] AlVal xa_enc_r15op_raw(auto opc, auto r, auto off, auto acc) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, int64_t{1});
  const auto mrm = xa_modrm(int64_t{2}, xa_reg_lo(r), int64_t{7});
  const auto d32 = xa_chk_i32(off, "tc-r15-offset");
  return al_cons(xa_pk3_u32(rex, opc, mrm, d32), acc);
}

/// Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32).
[[nodiscard]] AlVal xa_enc_mov_r15i64_raw(auto off, auto imm, auto acc) {
  const auto o32 = xa_chk_i32(off, "tc-r15-imm-off");
  const auto i32 = xa_chk_i32(imm, "tc-r15-imm-val");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(xa_pk3_u32(int64_t{73}, int64_t{199}, int64_t{135}, o32), _x_th_1);
  return al_cons(xa_pk_u32(i32), _x_th_2);
}

/// Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
/// pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
[[nodiscard]] AlVal xa_inst_size_opts(auto ins, auto pos, auto tc_r15_p) {
  const auto op = al_head(ins);
  if (op == int64_t{182}) {
    return int64_t{8};
  } else if (al_truthy(tc_r15_p) && ((op == int64_t{70}) || (op == int64_t{71}))) {
    return int64_t{7};
  } else if (al_truthy(tc_r15_p) && (op == int64_t{150})) {
    return int64_t{11};
  } else {
    return xa_inst_size(ins, pos);
  }
}

/// Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks.
[[nodiscard]] AlVal xa_enc_inst_raw_opts(auto ins, auto vaddr, auto lbls, auto acc, auto tc_r15_p, auto win64_p) {
  const auto op = al_head(ins);
  if (al_truthy(win64_p) && (op == int64_t{53})) {
    throw std::runtime_error(al_str("xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64"));
  } else if (al_truthy(tc_r15_p) && ((op == int64_t{177}) || (op == int64_t{178}))) {
    throw std::runtime_error(al_str("xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode"));
  } else if (al_truthy(tc_r15_p) && (op == int64_t{70})) {
    return xa_enc_r15op_raw(int64_t{139}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
  } else if (al_truthy(tc_r15_p) && (op == int64_t{71})) {
    return xa_enc_r15op_raw(int64_t{137}, al_nth(int64_t{2}, ins), al_nth(int64_t{1}, ins), acc);
  } else if (al_truthy(tc_r15_p) && (op == int64_t{150})) {
    return xa_enc_mov_r15i64_raw(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
  } else if (al_truthy(win64_p) && (op == int64_t{182})) {
    return al_cons(xa_pk_u32(xa_chk_i32(al_nth(int64_t{1}, ins), "win64-probe")), al_cons(xa_pk4(int64_t{72}, int64_t{133}, int64_t{164}, int64_t{36}), acc));
  } else {
    return xa_enc_inst_raw(ins, vaddr, lbls, acc);
  }
}

/// Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error).
[[nodiscard]] AlVal xa_obj_x64_pass1_opts(auto insts, auto pos, auto lmap, auto rev_ord, auto tc_r15_p) {
  if (al_is_null(insts)) {
    return al_list(pos, lmap, al_reverse(rev_ord));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(lmap, lbl)) {
        throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: duplicate label definition: ", al_str(lbl))));
      } else {
        return xa_obj_x64_pass1_opts(
          al_tail(insts),
          pos,
          al_put(lmap, lbl, pos),
          al_cons(al_cons(lbl, pos), rev_ord),
          tc_r15_p
        );
      }
    } else {
      return xa_obj_x64_pass1_opts(
        al_tail(insts),
        al_fx_add(pos, xa_inst_size_opts(ins, pos, tc_r15_p)),
        lmap,
        rev_ord,
        tc_r15_p
      );
    }
  }
}

/// Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
/// are resolved in place).
[[nodiscard]] AlVal xa_obj_x64_pass2_code_opts(auto insts, auto pos, auto text_m, auto data_m, auto bss_m, auto ext_m, auto bytes_acc, auto rels_acc, auto tc_r15_p, auto win64_p) {
  if (al_is_null(insts)) {
    return al_cons(bytes_acc, al_reverse(rels_acc));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    const auto sz = xa_inst_size_opts(ins, pos, tc_r15_p);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_obj_x64_pass2_code_opts(
            al_tail(insts),
            pos,
            text_m,
            data_m,
            bss_m,
            ext_m,
            bytes_acc,
            rels_acc,
            tc_r15_p,
            win64_p
          );
        }
        case int64_t{7}:
        case int64_t{9}:
        {
          const auto lbl = al_nth(int64_t{1}, ins);
          if (al_has(text_m, lbl)) {
            return xa_obj_x64_pass2_code_opts(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              xa_enc_rel5_dst(
                ((op == int64_t{9}) ? int64_t{232} : int64_t{233}),
                lbl,
                al_get(text_m, lbl),
                pos,
                bytes_acc
              ),
              rels_acc,
              tc_r15_p,
              win64_p
            );
          } else if (al_has(ext_m, lbl)) {
            return xa_obj_x64_pass2_code_opts(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              al_cons(xa_pk1_u32(((op == int64_t{9}) ? int64_t{232} : int64_t{233}), int64_t{0}), bytes_acc),
              al_cons(al_list(
                al_fx_add(pos, int64_t{1}),
                al_sym("x64-plt32"),
                al_sym("ext"),
                lbl,
                int64_t{0},
                al_fx_add(pos, int64_t{5})
              ), rels_acc),
              tc_r15_p,
              win64_p
            );
          } else {
            throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: ", lbl)));
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{8}:
        {
          const auto lbl = al_if((op == int64_t{8}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
          const auto dst = al_get(text_m, lbl);
          if (al_is_null(dst)) {
            throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: ", lbl)));
          } else {
            const auto nb = [&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{5}:
                  {
                    return xa_enc_jcc_dst(al_nth(int64_t{1}, ins), lbl, dst, pos, bytes_acc);
                  }
                  case int64_t{6}:
                  {
                    return xa_enc_jccs_raw(al_nth(int64_t{1}, ins), lbl, pos, text_m, bytes_acc);
                  }
                  default: break;
                }
              }
              return xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc);
            }();
            return xa_obj_x64_pass2_code_opts(
              al_tail(insts),
              al_fx_add(pos, sz),
              text_m,
              data_m,
              bss_m,
              ext_m,
              nb,
              rels_acc,
              tc_r15_p,
              win64_p
            );
          }
        }
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        {
          const auto lbl = al_if((op == int64_t{17}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
          const auto r = al_if((op == int64_t{17}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
          const auto opc = [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{15}:
                {
                  return int64_t{141};
                }
                case int64_t{16}:
                {
                  return int64_t{139};
                }
                default: break;
              }
            }
            return int64_t{137};
          }();
          const auto skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
          const auto local_p = (al_eq(skind, al_sym("text")) && (!al_is_str(lbl)));
          const auto disp = al_if(al_truthy(local_p), [&]() { return al_fx_sub(al_get(text_m, lbl), al_fx_add(pos, int64_t{7})); }, [&]() { return int64_t{0}; });
          const auto nb = al_cons(xa_pk3_u32(
            xa_rex_w1(xa_reg_hi(r), int64_t{0}),
            opc,
            xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{5}),
            disp
          ), bytes_acc);
          const auto nr = [&]() -> AlVal {
            if (al_truthy(local_p)) {
              return rels_acc;
            } else {
              return al_cons(al_list(
                al_fx_add(pos, int64_t{3}),
                al_sym("x64-pc32"),
                skind,
                lbl,
                int64_t{0},
                al_fx_add(pos, int64_t{7})
              ), rels_acc);
            }
          }();
          return xa_obj_x64_pass2_code_opts(
            al_tail(insts),
            al_fx_add(pos, sz),
            text_m,
            data_m,
            bss_m,
            ext_m,
            nb,
            nr,
            tc_r15_p,
            win64_p
          );
        }
        case int64_t{180}:
        {
          const auto res = xa_obj_x64_enc_movdqu_xrip(
            ins,
            pos,
            sz,
            text_m,
            data_m,
            bss_m,
            ext_m,
            bytes_acc,
            rels_acc
          );
          return xa_obj_x64_pass2_code_opts(
            al_tail(insts),
            al_fx_add(pos, sz),
            text_m,
            data_m,
            bss_m,
            ext_m,
            al_head(res),
            al_tail(res),
            tc_r15_p,
            win64_p
          );
        }
        case int64_t{47}:
        {
          throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: ", al_str(al_nth(int64_t{1}, ins)))));
        }
        default: break;
      }
    }
    return xa_obj_x64_pass2_code_opts(
      al_tail(insts),
      al_fx_add(pos, sz),
      text_m,
      data_m,
      bss_m,
      ext_m,
      xa_enc_inst_raw_opts(ins, pos, text_m, bytes_acc, tc_r15_p, win64_p),
      rels_acc,
      tc_r15_p,
      win64_p
    );
  }
}

/// Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15).
[[nodiscard]] AlVal xa_obj_x64_win64_nonvol_p(auto r) {
  return ((r == int64_t{3}) ||
    (r == int64_t{5}) ||
    (r == int64_t{6}) ||
    (r == int64_t{7}) ||
    (r == int64_t{12}) ||
    (r == int64_t{13}) ||
    (r == int64_t{14}) ||
    (r == int64_t{15}));
}

/// Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
/// ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
[[nodiscard]] AlVal xa_obj_x64_unw_pre_ok_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{19}:
      {
        return nullptr;
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{52}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{145}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{260}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return (!(al_equal(d, int64_t{4}) || al_equal(d, int64_t{5})));
      }
      case int64_t{76}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        return (!(al_equal(d, int64_t{4}) || al_equal(d, int64_t{5})));
      }
      default: break;
    }
  }
  return true;
}

/// Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
/// rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
/// With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
/// the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
/// unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
/// reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
[[nodiscard]] AlVal xa_obj_x64_unw_fp_close(auto fn, auto ops, auto pro, auto nk) {
  if (nk <= int64_t{30}) {
    const auto pad = (((nk & int64_t{1}) == int64_t{1}) ? int64_t{8} : int64_t{0});
    const auto f = al_shr(al_fx_add(al_fx_mul(nk, int64_t{8}), pad), int64_t{4});
    const auto ops1 = al_if((pad == int64_t{8}), [&]() { return al_cons(al_list(al_sym("alloc"), pro, int64_t{8}), ops); }, [&]() { return ops; });
    return al_cons(al_list(al_sym("set-fpreg"), pro, int64_t{5}, f), ops1);
  } else {
    const auto kept = xa_obj_x64_unw_drop_allocs(fn, ops, al_fx_sub(nk, int64_t{30}));
    return al_cons(al_list(al_sym("set-fpreg"), al_nth(int64_t{1}, al_head(kept)), int64_t{5}, int64_t{15}), kept);
  }
}

/// Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
/// (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
[[nodiscard]] AlVal xa_obj_x64_unw_drop_allocs(auto fn, auto ops, auto k) {
  if (k <= int64_t{0}) {
    return ops;
  } else if (al_eq(al_head(al_head(ops)), al_sym("alloc"))) {
    return xa_obj_x64_unw_drop_allocs(fn, al_tail(ops), al_fx_sub(k, int64_t{1}));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", al_str(fn))));
  }
}

/// Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
/// left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
/// prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
[[nodiscard]] AlVal xa_obj_x64_unw_chk_cutoff(auto fn, auto mode, auto insts) {
  if (al_eq(mode, al_sym("fppush"))) {
    return xa_obj_x64_unw_chk_tail_pushes(fn, insts);
  } else if (al_eq(mode, al_sym("nofp")) &&
    al_is_pair(insts) &&
    al_truthy(xa_obj_x64_unw_prolog_op_p(al_head(insts)))) {
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in ", al_str(fn))));
  } else {
    return true;
  }
}

/// Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register.
[[nodiscard]] AlVal xa_obj_x64_unw_chk_tail_pushes(auto fn, auto insts) {
  if (al_is_null(insts)) {
    return true;
  } else if (al_head(al_head(insts)) == int64_t{20}) {
    return xa_obj_x64_unw_chk_tail_pushes(fn, al_tail(insts));
  } else if ((al_head(al_head(insts)) == int64_t{18}) &&
    (!(al_truthy(xa_obj_x64_win64_nonvol_p(al_nth(int64_t{1}, al_head(insts))))))) {
    return xa_obj_x64_unw_chk_tail_pushes(fn, al_tail(insts));
  } else if (al_head(al_head(insts)) == int64_t{18}) {
    throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", al_str(fn))));
  } else {
    return true;
  }
}

/// True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save).
[[nodiscard]] AlVal xa_obj_x64_unw_prolog_op_p(auto ins) {
  const auto op = al_head(ins);
  return ((op == int64_t{18}) ||
    (op == int64_t{20}) ||
    (op == int64_t{182}) ||
    ((op == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{4})) ||
    ((op == int64_t{12}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) > int64_t{0}) &&
      ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) ||
    ((op == int64_t{14}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == int64_t{4})) ||
    (((op == int64_t{151}) || (op == int64_t{98})) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{6})));
}

/// Finish the reversed op list of the current collection mode (only an open rbp frame needs closing).
[[nodiscard]] AlVal xa_obj_x64_unw_final(auto fn, auto mode, auto ops, auto pro, auto nk) {
  if (al_eq(mode, al_sym("fppush"))) {
    return xa_obj_x64_unw_fp_close(fn, ops, pro, nk);
  } else {
    return ops;
  }
}

/// Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap).
[[nodiscard]] AlVal xa_obj_x64_unw_emit(auto fn, auto start, auto pos, auto pro, auto ops, auto acc) {
  if ((!al_is_null(fn)) && al_is_pair(ops)) {
    return al_cons(al_list(
      fn,
      start,
      pos,
      al_if((al_nth(int64_t{1}, al_head(ops)) < pro), [&]() { return al_nth(int64_t{1}, al_head(ops)); }, [&]() { return pro; }),
      al_reverse(ops)
    ), acc);
  } else {
    return acc;
  }
}

/// Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch).
[[nodiscard]] AlVal xa_obj_x64_unw_zero_offs(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    return xa_obj_x64_unw_zero_offs(
      al_tail(ops),
      al_cons(al_cons(al_head(o), al_cons(int64_t{0}, al_tail(al_tail(o)))), acc)
    );
  }
}

/// Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc).
[[nodiscard]] AlVal xa_obj_x64_unw_push_op(auto r, auto rel) {
  if (al_truthy(xa_obj_x64_win64_nonvol_p(r))) {
    return al_list(al_sym("push-nonvol"), rel, r);
  } else {
    return al_list(al_sym("alloc"), rel, int64_t{8});
  }
}

/// Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
/// Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
/// follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
/// rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
/// rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
/// Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
[[nodiscard]] AlVal xa_obj_x64_collect_unwind(auto insts, auto pos, auto tc_r15_p, auto fn, auto start, auto mode, auto pro, auto ops, auto nk, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(xa_obj_x64_unw_emit(
      fn,
      start,
      pos,
      pro,
      xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
      acc
    ));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_equal(lbl, "rt_tail_guard_ret")) {
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          pos,
          tc_r15_p,
          lbl,
          pos,
          al_sym("done"),
          int64_t{0},
          al_list(
            al_list(al_sym("set-fpreg"), int64_t{0}, int64_t{5}, int64_t{1}),
            al_list(al_sym("alloc"), int64_t{0}, int64_t{16}),
            al_list(al_sym("push-nonvol"), int64_t{0}, int64_t{5})
          ),
          int64_t{0},
          xa_obj_x64_unw_emit(
            fn,
            start,
            pos,
            pro,
            xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
            acc
          )
        );
      } else if (al_equal(lbl, "rt_try_catch")) {
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          pos,
          tc_r15_p,
          lbl,
          pos,
          al_sym("done"),
          int64_t{0},
          xa_obj_x64_unw_zero_offs(xa_obj_x64_unw_final(fn, mode, ops, pro, nk), nullptr),
          int64_t{0},
          xa_obj_x64_unw_emit(
            fn,
            start,
            pos,
            pro,
            xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
            acc
          )
        );
      } else if (al_is_str(lbl) && (!al_truthy(xa_obj_dot_lbl_p(lbl)))) {
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          pos,
          tc_r15_p,
          lbl,
          pos,
          al_sym("pre"),
          int64_t{0},
          nullptr,
          int64_t{0},
          xa_obj_x64_unw_emit(
            fn,
            start,
            pos,
            pro,
            xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
            acc
          )
        );
      } else if (al_eq(mode, al_sym("pre"))) {
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          pos,
          tc_r15_p,
          fn,
          start,
          mode,
          pro,
          ops,
          nk,
          acc
        );
      } else {
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          pos,
          tc_r15_p,
          fn,
          start,
          al_sym("done"),
          pro,
          xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
          int64_t{0},
          acc
        );
      }
    } else {
      const auto npos = al_fx_add(pos, xa_inst_size_opts(ins, pos, tc_r15_p));
      const auto rel = al_fx_sub(npos, start);
      if (al_eq(mode, al_sym("done")) || ((!(al_eq(mode, al_sym("pre")))) && (rel > int64_t{255}))) {
        [[maybe_unused]] const auto _cut = xa_obj_x64_unw_chk_cutoff(fn, mode, insts);
        return xa_obj_x64_collect_unwind(
          al_tail(insts),
          npos,
          tc_r15_p,
          fn,
          start,
          al_sym("done"),
          pro,
          xa_obj_x64_unw_final(fn, mode, ops, pro, nk),
          int64_t{0},
          acc
        );
      } else if (al_eq(mode, al_sym("pre"))) {
        if ((op == int64_t{18}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            pos,
            al_sym("fpwait"),
            al_fx_sub(npos, pos),
            al_list(al_list(al_sym("push-nonvol"), al_fx_sub(npos, pos), int64_t{5})),
            int64_t{0},
            acc
          );
        } else if ((op == int64_t{18}) ||
          (op == int64_t{20}) ||
          ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4}))) {
          return xa_obj_x64_collect_unwind(
            insts,
            pos,
            tc_r15_p,
            fn,
            pos,
            al_sym("nofp"),
            int64_t{0},
            ops,
            nk,
            acc
          );
        } else if (al_truthy(xa_obj_x64_unw_pre_ok_p(ins))) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("pre"),
            pro,
            ops,
            nk,
            acc
          );
        } else {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("done"),
            pro,
            ops,
            int64_t{0},
            acc
          );
        }
      } else if (al_eq(mode, al_sym("fpwait"))) {
        if ((op == int64_t{1}) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) == int64_t{4})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("fppush"),
            rel,
            ops,
            int64_t{0},
            acc
          );
        } else {
          return xa_obj_x64_collect_unwind(
            insts,
            pos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            pro,
            ops,
            nk,
            acc
          );
        }
      } else if (al_eq(mode, al_sym("fppush"))) {
        if (op == int64_t{18}) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("fppush"),
            rel,
            al_cons(xa_obj_x64_unw_push_op(al_nth(int64_t{1}, ins), rel), ops),
            al_fx_add(nk, int64_t{1}),
            acc
          );
        } else if (op == int64_t{20}) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("fppush"),
            rel,
            al_cons(al_list(al_sym("alloc"), rel, int64_t{8}), ops),
            al_fx_add(nk, int64_t{1}),
            acc
          );
        } else {
          const auto lc = xa_obj_x64_leaf_unw_close(fn, ins, ops, pro, rel, nk);
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("done"),
            al_head(lc),
            al_tail(lc),
            int64_t{0},
            acc
          );
        }
      } else {
        if (op == int64_t{18}) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            rel,
            al_cons(xa_obj_x64_unw_push_op(al_nth(int64_t{1}, ins), rel), ops),
            nk,
            acc
          );
        } else if (op == int64_t{20}) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            rel,
            al_cons(al_list(al_sym("alloc"), rel, int64_t{8}), ops),
            nk,
            acc
          );
        } else if (op == int64_t{182}) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            pro,
            ops,
            nk,
            acc
          );
        } else if ((op == int64_t{1}) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) == int64_t{4})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("done"),
            rel,
            al_cons(al_list(al_sym("set-fpreg"), rel, int64_t{5}, int64_t{0}), ops),
            int64_t{0},
            acc
          );
        } else if ((op == int64_t{12}) &&
          (al_nth(int64_t{1}, ins) == int64_t{4}) &&
          (al_nth(int64_t{2}, ins) > int64_t{0}) &&
          ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            rel,
            al_cons(al_list(al_sym("alloc"), rel, al_nth(int64_t{2}, ins)), ops),
            nk,
            acc
          );
        } else if ((op == int64_t{14}) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) == int64_t{4}) &&
          (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{3}, ins) <= int64_t{240}) &&
          ((al_nth(int64_t{3}, ins) & int64_t{15}) == int64_t{0})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("done"),
            rel,
            al_cons(al_list(
              al_sym("set-fpreg"),
              rel,
              int64_t{5},
              al_shr(al_nth(int64_t{3}, ins), int64_t{4})
            ), ops),
            int64_t{0},
            acc
          );
        } else if (((op == int64_t{151}) || (op == int64_t{98})) &&
          (al_nth(int64_t{1}, ins) == int64_t{4}) &&
          (al_nth(int64_t{3}, ins) >= int64_t{6}) &&
          (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
          ((al_nth(int64_t{2}, ins) & int64_t{15}) == int64_t{0})) {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("nofp"),
            rel,
            al_cons(al_list(al_sym("save-xmm128"), rel, al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)), ops),
            nk,
            acc
          );
        } else {
          return xa_obj_x64_collect_unwind(
            al_tail(insts),
            npos,
            tc_r15_p,
            fn,
            start,
            al_sym("done"),
            pro,
            ops,
            int64_t{0},
            acc
          );
        }
      }
    }
  }
}

/// Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n.
[[nodiscard]] AlVal xa_obj_x64_win64_probes(auto k, auto n, auto acc) {
  if (k > n) {
    if ((n & int64_t{4095}) == int64_t{0}) {
      return acc;
    } else {
      return al_cons(al_list(int64_t{182}, al_fx_sub(int64_t{0}, n)), acc);
    }
  } else {
    return xa_obj_x64_win64_probes(
      al_fx_add(k, int64_t{4096}),
      n,
      al_cons(al_list(int64_t{182}, al_fx_sub(int64_t{0}, k)), acc)
    );
  }
}

/// Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
/// skip the thread's guard page on a partially committed stack.
[[nodiscard]] AlVal xa_obj_x64_win64_probe_expand(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(insts);
    if ((al_head(ins) == int64_t{12}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{4096})) {
      return xa_obj_x64_win64_probe_expand(
        al_tail(insts),
        al_cons(ins, xa_obj_x64_win64_probes(int64_t{4096}, al_nth(int64_t{2}, ins), acc))
      );
    } else {
      return xa_obj_x64_win64_probe_expand(al_tail(insts), al_cons(ins, acc));
    }
  }
}

/// Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections.
[[nodiscard]] AlVal xa_emit_x64_obj_bundle_opts(auto code_insts, auto data_insts, auto bss_size, auto global_defs, auto ext_syms, auto opts) {
  const auto tc_r15_p = (!(al_is_null(xa_obj_x64_opt_get(opts, al_sym("tc-r15"), nullptr))));
  const auto win64_p = (!(al_is_null(xa_obj_x64_opt_get(opts, al_sym("win64"), nullptr))));
  const auto flat_p = (!(al_is_null(al_assoc(al_sym("target"), opts))));
  if ((!al_truthy(tc_r15_p)) && (!al_truthy(win64_p))) {
    return xa_emit_x64_obj_bundle_format(
      code_insts,
      data_insts,
      bss_size,
      global_defs,
      ext_syms,
      opts,
      flat_p
    );
  } else {
    const auto ncode0 = xa_norm_insts(code_insts);
    const auto ncode = al_if(al_truthy(win64_p), [&]() { return xa_obj_x64_win64_probe_expand(ncode0, nullptr); }, [&]() { return ncode0; });
    const auto ndata = xa_norm_insts(data_insts);
    const auto cp1 = xa_obj_x64_pass1_opts(ncode, int64_t{0}, AlMap{}, nullptr, tc_r15_p);
    const auto text_sz = al_nth(int64_t{0}, cp1);
    const auto text_m = al_nth(int64_t{1}, cp1);
    const auto text_ord = al_nth(int64_t{2}, cp1);
    const auto dp1 = xa_obj_x64_pass1_opts(ndata, int64_t{0}, AlMap{}, nullptr, nullptr);
    const auto data_sz = al_nth(int64_t{0}, dp1);
    const auto data_m = al_nth(int64_t{1}, dp1);
    const auto data_ord = al_nth(int64_t{2}, dp1);
    const auto bss_pairs0 = xa_obj_x64_opt_get(opts, al_sym("bss-labels"), nullptr);
    const auto bss_pairs = al_if(al_is_null(al_assoc("xa_bss_base", bss_pairs0)), [&]() { return al_cons(al_cons("xa_bss_base", int64_t{0}), bss_pairs0); }, [&]() { return bss_pairs0; });
    const auto bss_r = xa_obj_x64_index_bss(bss_pairs, AlMap{}, nullptr);
    const auto rt_bss_labels = xa_obj_x64_opt_get(opts, al_sym("rt-bss-labels"), nullptr);
    const auto bss_m = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, al_head(bss_r));
    const auto bss_syms = xa_append_fast(
      al_tail(bss_r),
      xa_obj_x64_mk_sec_syms(rt_bss_labels, al_sym("bss"), bss_size, al_sym("obj"), nullptr)
    );
    const auto ext_m = xa_obj_x64_str_set(ext_syms, AlMap{});
    const auto text_syms = xa_obj_x64_mk_sec_syms(text_ord, al_sym("text"), text_sz, al_sym("func"), nullptr);
    const auto data_syms = xa_obj_x64_mk_sec_syms(data_ord, al_sym("data"), data_sz, al_sym("obj"), nullptr);
    const auto local_defs = al_append(text_syms, al_append(data_syms, bss_syms));
    const auto sym_m = xa_obj_x64_sym_map(local_defs, AlMap{});
    const auto gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, nullptr);
    const auto cp2 = xa_obj_x64_pass2_code_opts(
      ncode,
      int64_t{0},
      text_m,
      data_m,
      bss_m,
      ext_m,
      nullptr,
      nullptr,
      tc_r15_p,
      win64_p
    );
    const auto text_bytes = xa_obj_x64_chk_sec_size(
      xa_obj_x64_section_payload(al_head(cp2), flat_p),
      text_sz,
      ".text"
    );
    const auto trelocs = al_tail(cp2);
    const auto dp2 = xa_obj_x64_pass2_data(ndata, int64_t{0}, text_m, data_m, bss_m, ext_m, nullptr, nullptr);
    const auto data_bytes = xa_obj_x64_chk_sec_size(
      xa_obj_x64_section_payload(al_head(dp2), flat_p),
      data_sz,
      ".data"
    );
    const auto drelocs = al_tail(dp2);
    const auto lib_p = xa_obj_x64_opt_get(opts, al_sym("lib-p"), nullptr);
    const auto lib_pfx = xa_obj_x64_opt_get(opts, al_sym("lib-pfx"), "");
    const auto td = xa_obj_x64_opt_get(opts, al_sym("target"), nullptr);
    const auto os_name = [&]() -> AlVal {
      if (al_truthy(win64_p)) {
        return "windows";
      } else if (al_is_pair(td)) {
        return al_nth(int64_t{2}, td);
      } else {
        return "android";
      }
    }();
    const auto obj_fmt = (al_truthy(win64_p) ? "coff64" : "elf64");
    if (al_truthy(win64_p)) {
      const auto unw = xa_obj_x64_collect_unwind(
        ncode,
        int64_t{0},
        tc_r15_p,
        nullptr,
        int64_t{0},
        al_sym("pre"),
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr
      );
      return al_list(
        "x86-64",
        os_name,
        obj_fmt,
        lib_p,
        lib_pfx,
        int64_t{0},
        int64_t{0},
        text_bytes,
        data_bytes,
        bss_size,
        trelocs,
        drelocs,
        local_defs,
        gdefs_resolved,
        ext_syms,
        unw
      );
    } else {
      return al_list(
        "x86-64",
        os_name,
        obj_fmt,
        lib_p,
        lib_pfx,
        int64_t{0},
        int64_t{0},
        text_bytes,
        data_bytes,
        bss_size,
        trelocs,
        drelocs,
        local_defs,
        gdefs_resolved,
        ext_syms
      );
    }
  }
}

