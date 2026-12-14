// [Alien pure view (cpp) | 217 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_r11ss_i32f_fs(auto fs, auto hf, auto hr);
[[nodiscard]] AlVal xa_air_r11ss_collect_i32f(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m);
[[nodiscard]] AlVal xa_air_r11ss_ci32f_ps(auto ps, auto m);
[[nodiscard]] AlVal xa_air_r11ss_ops_ok(auto ops, std::string tnm, int64_t pi, std::string pn, auto m, auto is_x8, auto seen);
[[nodiscard]] AlVal xa_air_r11ss_fix(std::vector<AlVal> blks, int64_t nb, auto it, auto vt, auto i32f_m, auto i32_m, auto x8_m, int64_t rem);
[[nodiscard]] AlVal xa_air_r11ss_cm_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto i32_m, auto m8, auto tr_m, auto sr_m);
[[nodiscard]] AlVal xa_air_r12fs_i32_to_sw(auto ks, auto m);
[[nodiscard]] AlVal xa_air_r12nm_fvb_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string pnm);
[[nodiscard]] AlVal xa_air_r12nm_heq7_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string vb);
[[nodiscard]] AlVal xa_air_r13nn_vlen_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto m);
[[nodiscard]] AlVal xa_air_r13nn_cmp_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m);
[[nodiscard]] AlVal xa_air_r13nn_rpo(auto rpo, std::vector<AlVal> blks, auto vt, auto idom, auto pc, auto it, auto cmp_m, auto vlen_m, auto nn_out, auto tr_out, auto ed, auto chg);
[[nodiscard]] AlVal xa_air_opt_r10_post_mod_fns(auto fns, auto acc);

// local
[[nodiscard]] AlVal xa_air_r9bm_chk(int64_t r, int64_t m, int64_t lut, int64_t c, int64_t th, auto is_uge) {
  if (r > m) {
    return true;
  } else {
    const auto want = (!((al_shr(lut, r) & int64_t{1}) == int64_t{0}));
    const auto u = (r ^ c);
    const auto got = (al_truthy(is_uge) ? (u >= th) : (u < th));
    if (al_eq(want, got)) {
      return xa_air_r9bm_chk(al_fx_add(r, int64_t{1}), m, lut, c, th, is_uge);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r9bm_pop(int64_t r, int64_t m, int64_t lut, int64_t acc) {
  if (r > m) {
    return acc;
  } else {
    return xa_air_r9bm_pop(
      al_fx_add(r, int64_t{1}),
      m,
      lut,
      al_if((!((al_shr(lut, r) & int64_t{1}) == int64_t{0})), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9bm_find_c(int64_t c, int64_t m, int64_t lut, int64_t pop) {
  if (c > m) {
    return nullptr;
  } else {
    const auto th_ge = al_fx_sub(al_fx_add(m, int64_t{1}), pop);
    if ((th_ge >= int64_t{1}) &&
      (th_ge <= m) &&
      al_truthy(xa_air_r9bm_chk(int64_t{0}, m, lut, c, th_ge, true))) {
      return al_list(c, th_ge, true);
    } else if ((pop >= int64_t{1}) &&
      (pop <= m) &&
      al_truthy(xa_air_r9bm_chk(int64_t{0}, m, lut, c, pop, nullptr))) {
      return al_list(c, pop, nullptr);
    } else {
      return xa_air_r9bm_find_c(al_fx_add(c, int64_t{1}), m, lut, pop);
    }
  }
}

/// Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts).
[[nodiscard]] AlVal xa_air_r9bm_emit(auto x, int64_t m_all, int64_t lut, auto vt) {
  const auto pow2m1 = ((m_all >= int64_t{1}) &&
    (m_all <= int64_t{30}) &&
    ((m_all & al_fx_add(m_all, int64_t{1})) == int64_t{0}));
  const auto pop = al_if(al_truthy(pow2m1), [&]() { return xa_air_r9bm_pop(int64_t{0}, m_all, lut, int64_t{0}); }, [&]() { return int64_t{0}; });
  const auto hit = al_if((al_truthy(pow2m1) && (pop >= int64_t{1}) && (pop <= m_all)), [&]() { return xa_air_r9bm_find_c(int64_t{0}, m_all, lut, pop); }, [&]() { return nullptr; });
  const auto n1 = xa_air_opt_loop_fresh_blk("_r7bm_i_", "", int64_t{0}, vt, AlMap{});
  const auto tk1 = al_put(AlMap{}, n1, true);
  if (!al_is_null(hit)) {
    const auto c = al_nth(int64_t{0}, hit);
    const auto th = al_nth(int64_t{1}, hit);
    const auto is_uge = al_nth(int64_t{2}, hit);
    const auto cop = (al_truthy(is_uge) ? "l.uge" : "l.ult");
    if (c == int64_t{0}) {
      const auto nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", int64_t{0}, vt, tk1);
      return al_cons(nc, al_list(
        xa_air_mk_inst(
          al_list(al_list(n1, "i64")),
          "l.and",
          al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), m_all)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(nc, "b1")),
          cop,
          al_list(al_list(al_sym("var"), n1), al_list(al_sym("imm-i"), th)),
          nullptr,
          nullptr,
          nullptr
        )
      ));
    } else {
      const auto nx = xa_air_opt_loop_fresh_blk("_r7bm_x_", "", int64_t{0}, vt, tk1);
      const auto nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", int64_t{0}, vt, al_put(tk1, nx, true));
      return al_cons(nc, al_list(
        xa_air_mk_inst(
          al_list(al_list(n1, "i64")),
          "l.and",
          al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), m_all)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(nx, "i64")),
          "l.xor",
          al_list(al_list(al_sym("var"), n1), al_list(al_sym("imm-i"), c)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(nc, "b1")),
          cop,
          al_list(al_list(al_sym("var"), nx), al_list(al_sym("imm-i"), th)),
          nullptr,
          nullptr,
          nullptr
        )
      ));
    }
  } else {
    const auto n2 = xa_air_opt_loop_fresh_blk("_r7bm_s_", "", int64_t{0}, vt, tk1);
    const auto tk2 = al_put(tk1, n2, true);
    const auto n3 = xa_air_opt_loop_fresh_blk("_r7bm_b_", "", int64_t{0}, vt, tk2);
    const auto tk3 = al_put(tk2, n3, true);
    const auto nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", int64_t{0}, vt, tk3);
    return al_cons(nc, al_list(
      xa_air_mk_inst(
        al_list(al_list(n1, "i64")),
        "l.and",
        al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), m_all)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(n2, "i64")),
        "l.shr",
        al_list(al_list(al_sym("imm-i"), lut), al_list(al_sym("var"), n1)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(n3, "i64")),
        "l.and",
        al_list(al_list(al_sym("var"), n2), al_list(al_sym("imm-i"), int64_t{1})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(nc, "b1")),
        "l.ne",
        al_list(al_list(al_sym("var"), n3), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        nullptr,
        nullptr
      )
    ));
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_pure_op_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.select"));
}

// local
[[nodiscard]] AlVal xa_air_r9td_insts_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    if (al_truthy(xa_air_r9td_pure_op_p(op)) && al_is_pair(ds) && al_is_null(al_tail(ds))) {
      return xa_air_r9td_insts_ok_p(iv, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_mark_ext_args(auto as, int64_t b, auto db_m, auto ext_m) {
  if (al_is_null(as)) {
    return ext_m;
  } else {
    const auto a = al_head(as);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var"))) {
      const auto db = al_get(db_m, xa_air_v_op_arg1(a));
      return xa_air_r9td_mark_ext_args(
        al_tail(as),
        b,
        db_m,
        al_if(((!al_is_null(db)) && (!(db == b))), [&]() { return al_put(ext_m, db, true); }, [&]() { return ext_m; })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r9td_mark_ext_args(
        xa_append_fast(xa_air_v_op_arg2(a), al_tail(as)),
        b,
        db_m,
        ext_m
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r9td_mark_ext_args(al_cons(al_nth(int64_t{2}, a), al_tail(as)), b, db_m, ext_m);
    } else {
      return xa_air_r9td_mark_ext_args(al_tail(as), b, db_m, ext_m);
    }
  }
}

/// Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`.
// local
[[nodiscard]] AlVal xa_air_r9td_mark_ext_facts(auto stk, int64_t b, auto db_m, auto ext_m) {
  if (al_is_null(stk)) {
    return ext_m;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (al_is_str(x) || (al_is_sym(x) && (!al_is_null(x)))) {
      const auto db = al_get(db_m, al_if(al_is_str(x), [&]() { return x; }, [&]() { return al_str(x); }));
      return xa_air_r9td_mark_ext_facts(
        r,
        b,
        db_m,
        al_if(((!al_is_null(db)) && (!(db == b))), [&]() { return al_put(ext_m, db, true); }, [&]() { return ext_m; })
      );
    } else if (al_is_pair(x)) {
      return xa_air_r9td_mark_ext_facts(al_cons(al_head(x), al_cons(al_tail(x), r)), b, db_m, ext_m);
    } else {
      return xa_air_r9td_mark_ext_facts(r, b, db_m, ext_m);
    }
  }
}

/// Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`.
// local
[[nodiscard]] AlVal xa_air_r9td_mark_ext_pfacts(auto ps, int64_t b, auto db_m, auto ext_m) {
  if (al_is_null(ps)) {
    return ext_m;
  } else {
    return xa_air_r9td_mark_ext_pfacts(
      al_tail(ps),
      b,
      db_m,
      xa_air_r9td_mark_ext_facts(xa_air_v_param_facts(al_head(ps)), b, db_m, ext_m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_mark_ext_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto db_m, auto ext_m) {
  if (i >= n) {
    return ext_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto e1 = xa_air_r9td_mark_ext_args(xa_air_inst_args(ins), b, db_m, ext_m);
    const auto e2 = xa_air_r9td_mark_ext_facts(xa_air_inst_facts(ins), b, db_m, e1);
    return xa_air_r9td_mark_ext_iv(iv, al_fx_add(i, int64_t{1}), n, b, db_m, e2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_ext_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto db_m, auto ext_m) {
  if (b >= nb) {
    return ext_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto e0 = xa_air_r9td_mark_ext_pfacts(xa_air_blk_params(blk), b, db_m, ext_m);
    const auto e1 = xa_air_r9td_mark_ext_iv(iv, int64_t{0}, al_len(iv), b, db_m, e0);
    const auto tm = xa_air_blk_term(blk);
    const auto e2 = al_if(al_is_null(tm), [&]() { return e1; }, [&]() { return xa_air_r9td_mark_ext_args(xa_air_term_args(tm), b, db_m, e1); });
    return xa_air_r9td_ext_blks(blks, al_fx_add(b, int64_t{1}), nb, db_m, e2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_rpo_pos(auto rpo, int64_t k, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    return xa_air_r9td_rpo_pos(al_tail(rpo), al_fx_add(k, int64_t{1}), al_put(m, al_head(rpo), k));
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_lh_ref_p(auto ref, int64_t m, auto bi, std::vector<AlVal> blks, auto rp_m) {
  if (!(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto ti = al_get(bi, al_str(xa_air_v_op_arg1(ref)));
    return al_and(
      (!al_is_null(ti)),
      [&]() -> AlVal {
        return al_and(
          (!(ti == m)),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header"),
              [&]() -> AlVal {
                return (al_has(rp_m, ti) && al_has(rp_m, m) && (al_get(rp_m, ti) <= al_get(rp_m, m)));
              }
            );
          }
        );
      }
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_term_ok_p(auto tm, int64_t m, auto bi, std::vector<AlVal> blks, auto rp_m) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto top = al_str(xa_air_term_op(tm));
    const auto tas = xa_air_term_args(tm);
    if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
      return xa_air_r9td_lh_ref_p(al_nth(int64_t{0}, tas), m, bi, blks, rp_m);
    } else if (al_equal(top, "br") &&
      (xa_list_len(tas) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
      const auto t1 = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto t2 = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      return al_and(
        (!al_is_null(t1)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t2)),
            [&]() -> AlVal {
              return al_and(
                (!(t1 == m)),
                [&]() -> AlVal {
                  return al_and(
                    (!(t2 == m)),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_r9td_lh_ref_p(al_nth(int64_t{1}, tas), m, bi, blks, rp_m),
                        [&]() -> AlVal {
                          return xa_air_r9td_lh_ref_p(al_nth(int64_t{2}, tas), m, bi, blks, rp_m);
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
    } else if (al_equal(top, "ret")) {
      return true;
    } else {
      return nullptr;
    }
  }
}

/// True when no block parameter name in `ps` is referenced by any relational fact in `frefs`.
// local
[[nodiscard]] AlVal xa_air_r9td_ps_clean_p(auto ps, auto frefs) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_has(frefs, xa_air_v_param_name(al_head(ps)))) {
    return nullptr;
  } else {
    return xa_air_r9td_ps_clean_p(al_tail(ps), frefs);
  }
}

/// True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`.
// local
[[nodiscard]] AlVal xa_air_r9td_iv_clean_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto frefs) {
  if (i >= n) {
    return true;
  } else {
    const auto d = xa_air_r4_one_dst(al_vec_ref(iv, i));
    if ((!al_is_null(d)) && al_has(frefs, d)) {
      return nullptr;
    } else {
      return xa_air_r9td_iv_clean_p(iv, al_fx_add(i, int64_t{1}), n, frefs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_blk_ok_p(std::vector<AlVal> blks, int64_t b, auto bi, auto pc, auto it, auto ext_m, auto rp_m, auto frefs) {
  const auto blk = al_vec_ref(blks, b);
  const auto ats = xa_air_blk_attrs(blk);
  const auto iv = xa_air_blk_insts(blk);
  const auto ni = al_len(iv);
  const auto bnm = al_str(xa_air_blk_name(blk));
  const auto pv = al_get(pc, b);
  return al_and(
    (b > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(pv)),
        [&]() -> AlVal {
          return al_and(
            (pv >= int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (!(al_has(it, bnm))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_has(ext_m, b))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(ats, "cold")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(ats, "handler")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_air_v_has_attr_p(ats, "loop-header")))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_air_v_has_attr_p(ats, "lv-avx2")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_truthy(xa_air_v_has_attr_p(ats, "lv-wdisp")))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_truthy(xa_air_v_has_attr_p(ats, "lv-wfh")))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (ni <= int64_t{3}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_air_r9td_ps_clean_p(xa_air_blk_params(blk), frefs),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_air_r9td_iv_clean_p(iv, int64_t{0}, ni, frefs),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_air_r9td_insts_ok_p(iv, int64_t{0}, ni),
                                                                [&]() -> AlVal {
                                                                  return xa_air_r9td_term_ok_p(xa_air_blk_term(blk), b, bi, blks, rp_m);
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
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r9td_collect_preds(std::vector<AlVal> blks, int64_t p, int64_t nb, int64_t m, std::string mnm, int64_t np, auto bi, auto acc) {
  if (p >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blks, p);
    const auto ats = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    if ((!(p == m)) &&
      (!al_is_null(tm)) &&
      (!(al_truthy(xa_air_v_has_attr_p(ats, "cold")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(ats, "handler")))) &&
      al_equal(al_str(xa_air_term_op(tm)), "jump") &&
      (xa_list_len(xa_air_term_args(tm)) == int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto ref = al_head(xa_air_term_args(tm));
        return (al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(ref)), mnm) &&
          (xa_list_len(xa_air_v_op_arg2(ref)) == np));
      }())) {
      return xa_air_r9td_collect_preds(
        blks,
        al_fx_add(p, int64_t{1}),
        nb,
        m,
        mnm,
        np,
        bi,
        al_cons(p, acc)
      );
    } else {
      return xa_air_r9td_collect_preds(blks, al_fx_add(p, int64_t{1}), nb, m, mnm, np, bi, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_bind_ps(auto ps, auto args, auto sub) {
  if (al_is_null(ps) || al_is_null(args)) {
    return sub;
  } else {
    return xa_air_r9td_bind_ps(
      al_tail(ps),
      al_tail(args),
      al_put(sub, xa_air_v_param_name(al_head(ps)), al_head(args))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_clone_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string pfx, auto sub, auto vt, auto tk, auto acc) {
  if (i >= n) {
    return al_list(al_reverse(acc), sub, tk);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto dnm = xa_air_v_param_name(d0);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto nnm = xa_air_opt_loop_fresh_blk(pfx, dnm, int64_t{0}, vt, tk);
    const auto tk1 = al_put(tk, nnm, true);
    const auto nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sub, nullptr);
    const auto nats = al_if(al_equal(op, "l.fix.word"), [&]() { return xa_air_inst_attrs(ins); }, [&]() { return nullptr; });
    const auto ni = xa_air_mk_inst(
      al_list(al_list(nnm, xa_air_v_dst_type(d0))),
      op,
      nas,
      nullptr,
      xa_air_inst_src(ins),
      nats
    );
    return xa_air_r9td_clone_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      al_put(sub, dnm, al_list(al_sym("var"), nnm)),
      vt,
      tk1,
      al_cons(ni, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_dup_preds(auto preds, std::vector<AlVal> blks, auto mblk, auto vt, auto tk, auto edits) {
  if (al_is_null(preds)) {
    return al_cons(edits, tk);
  } else {
    const auto p = al_head(preds);
    const auto pblk = al_vec_ref(blks, p);
    const auto ptm = xa_air_blk_term(pblk);
    const auto jargs = xa_air_v_op_arg2(al_head(xa_air_term_args(ptm)));
    const auto sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), jargs, AlMap{});
    const auto miv = xa_air_blk_insts(mblk);
    const auto pfx = al_cat("_r9td", al_str(p), "_");
    const auto cl = xa_air_r9td_clone_iv(miv, int64_t{0}, al_len(miv), pfx, sub0, vt, tk, nullptr);
    const auto cis = al_nth(int64_t{0}, cl);
    const auto sub1 = al_nth(int64_t{1}, cl);
    const auto tk1 = al_nth(int64_t{2}, cl);
    const auto mtm = xa_air_blk_term(mblk);
    const auto ntm = xa_air_mk_term(
      xa_air_term_op(mtm),
      xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, nullptr),
      xa_air_term_src(mtm),
      xa_air_term_attrs(mtm)
    );
    const auto piv = xa_air_blk_insts(pblk);
    const auto niv = xa_air_list_to_vec(
      xa_append_fast(
        al_reverse(xa_air_opt_gvn_prefix(piv, int64_t{0}, al_len(piv), nullptr)),
        cis
      )
    );
    const auto npblk = xa_air_mk_blk(
      p,
      xa_air_blk_name(pblk),
      xa_air_blk_params(pblk),
      niv,
      ntm,
      xa_air_blk_attrs(pblk)
    );
    return xa_air_r9td_dup_preds(al_tail(preds), blks, mblk, vt, tk1, al_put(edits, p, npblk));
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_find(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto it, auto ext_m, auto rp_m, auto frefs) {
  if (b >= nb) {
    return nullptr;
  } else if (!(al_truthy(xa_air_r9td_blk_ok_p(blks, b, bi, pc, it, ext_m, rp_m, frefs)))) {
    return xa_air_r9td_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, ext_m, rp_m, frefs);
  } else {
    const auto mblk = al_vec_ref(blks, b);
    const auto mnm = al_str(xa_air_blk_name(mblk));
    const auto np = xa_list_len(xa_air_blk_params(mblk));
    const auto preds = xa_air_r9td_collect_preds(blks, int64_t{0}, nb, b, mnm, np, bi, nullptr);
    const auto k = xa_list_len(preds);
    if ((k >= int64_t{2}) && (k <= int64_t{36})) {
      return al_list(b, preds);
    } else {
      return xa_air_r9td_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, ext_m, rp_m, frefs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9td_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{4}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto rp_m = xa_air_r9td_rpo_pos(rpo, int64_t{0}, AlMap{});
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
      const auto ext_m = xa_air_r9td_ext_blks(blks, int64_t{0}, nb, db_m, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto hit = xa_air_r9td_find(blks, int64_t{1}, nb, bi, pc, it, ext_m, rp_m, frefs);
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto m = al_nth(int64_t{0}, hit);
        const auto preds = al_nth(int64_t{1}, hit);
        const auto mblk = al_vec_ref(blks, m);
        const auto dr = xa_air_r9td_dup_preds(preds, blks, mblk, vt, AlMap{}, AlMap{});
        const auto nblks = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_head(dr), nullptr);
        const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks)));
        return xa_air_r9td_rounds(f1, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r9_tail_dup_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f1 = xa_air_r9td_rounds(fn, int64_t{4});
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      [[maybe_unused]] const auto _x_th_1 = f1;
      [[maybe_unused]] const auto _x_th_2 = xa_air_opt_r5_untag_affine_fn(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_air_opt_r4_i32_sar3_fn(_x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_air_opt_r5_cast_addr_fn(_x_th_3);
      return xa_air_opt_l_cfg_dce(_x_th_4);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_simple_leaf_p(auto node) {
  return (al_eq(al_head(node), al_sym("imm")) || al_eq(al_head(node), al_sym("shl")));
}

// local
[[nodiscard]] AlVal xa_air_r9um_simple_node_p(auto node) {
  if (al_eq(al_head(node), al_sym("imm"))) {
    return true;
  } else if (al_eq(al_head(node), al_sym("shl"))) {
    return true;
  } else if (al_eq(al_head(node), al_sym("bin"))) {
    return al_and(
      xa_air_r9um_simple_leaf_p(al_nth(int64_t{2}, node)),
      [&]() -> AlVal {
        return xa_air_r9um_simple_leaf_p(al_nth(int64_t{3}, node));
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_arg_ok_p(auto a, auto sw_m, auto ut_m) {
  const auto tg = xa_air_v_op_tag(a);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(a);
    return al_and(xa_air_s3_fixnum_p(k), [&]() -> AlVal { return ((k & int64_t{7}) == int64_t{0}); });
  } else if (al_eq(tg, al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(a);
    const auto w = al_get(sw_m, v);
    const auto nd = al_get(ut_m, v);
    return al_and(
      (!al_is_null(w)),
      [&]() -> AlVal {
        return al_and(
          (w <= int64_t{56}),
          [&]() -> AlVal {
            return al_and((!al_is_null(nd)), [&]() -> AlVal { return xa_air_r9um_simple_node_p(nd); });
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_emit_leaf(auto node, auto vt, auto tk) {
  if (al_eq(al_head(node), al_sym("imm"))) {
    return al_list(al_list(al_sym("imm-i"), al_nth(int64_t{1}, node)), nullptr, tk);
  } else {
    const auto x = al_nth(int64_t{1}, node);
    const auto k = al_nth(int64_t{2}, node);
    if (k == int64_t{3}) {
      return al_list(al_list(al_sym("var"), x), nullptr, tk);
    } else {
      const auto nv = xa_air_opt_loop_fresh_blk("_r9um_s_", "", int64_t{0}, vt, tk);
      const auto ins = xa_air_mk_inst(
        al_list(al_list(nv, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), al_fx_sub(k, int64_t{3}))),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(al_list(al_sym("var"), nv), al_list(ins), al_put(tk, nv, true));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_emit_arg(auto a, auto ut_m, auto vt, auto tk) {
  if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
    return al_list(al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(a), int64_t{8})), nullptr, tk);
  } else {
    const auto nd = al_get(ut_m, xa_air_v_op_arg1(a));
    if (!(al_eq(al_head(nd), al_sym("bin")))) {
      return xa_air_r9um_emit_leaf(nd, vt, tk);
    } else {
      const auto e0 = xa_air_r9um_emit_leaf(al_nth(int64_t{2}, nd), vt, tk);
      const auto e1 = xa_air_r9um_emit_leaf(al_nth(int64_t{3}, nd), vt, al_nth(int64_t{2}, e0));
      const auto nv = xa_air_opt_loop_fresh_blk("_r9um_b_", "", int64_t{0}, vt, al_nth(int64_t{2}, e1));
      const auto ins = xa_air_mk_inst(
        al_list(al_list(nv, "i64")),
        al_nth(int64_t{1}, nd),
        al_list(al_nth(int64_t{0}, e0), al_nth(int64_t{0}, e1)),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(
        al_list(al_sym("var"), nv),
        xa_append_fast(
          al_nth(int64_t{1}, e0),
          xa_append_fast(al_nth(int64_t{1}, e1), al_list(ins))
        ),
        al_put(al_nth(int64_t{2}, e1), nv, true)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_arg_uses_p(auto as, std::string pnm) {
  if (al_is_null(as)) {
    return nullptr;
  } else {
    const auto a = al_head(as);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r9um_arg_uses_p(xa_append_fast(xa_air_v_op_arg2(a), al_tail(as)), pnm);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r9um_arg_uses_p(al_cons(al_nth(int64_t{2}, a), al_tail(as)), pnm);
    } else {
      return xa_air_r9um_arg_uses_p(al_tail(as), pnm);
    }
  }
}

/// Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`.
// local
[[nodiscard]] AlVal xa_air_r9um_scan_uses_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto cold_p, std::string pnm, int64_t sc, auto cb_m, auto frefs) {
  if (i >= n) {
    return al_list(true, sc, cb_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    if (!(al_truthy(xa_air_r9um_arg_uses_p(as, pnm)))) {
      return xa_air_r9um_scan_uses_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        cold_p,
        pnm,
        sc,
        cb_m,
        frefs
      );
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto d = xa_air_r4_one_dst(ins);
      if (al_equal(op, "l.sar") &&
        (xa_list_len(as) == int64_t{2}) &&
        (!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (!(al_has(frefs, d))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pnm) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
        return xa_air_r9um_scan_uses_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          cold_p,
          pnm,
          al_fx_add(sc, int64_t{1}),
          cb_m,
          frefs
        );
      } else if (al_truthy(cold_p) &&
        (!(al_equal(op, "l.sar") &&
          (xa_list_len(as) == int64_t{2}) &&
          (!al_is_null(d)) &&
          al_is_null(xa_air_inst_facts(ins)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pnm) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})))) {
        return xa_air_r9um_scan_uses_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          cold_p,
          pnm,
          sc,
          al_put(cb_m, b, true),
          frefs
        );
      } else {
        return al_list(nullptr, int64_t{0}, cb_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_scan_uses_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string pnm, int64_t sc, auto cb_m, auto frefs) {
  if (b >= nb) {
    return al_list(true, sc, cb_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ats = xa_air_blk_attrs(blk);
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(ats, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(ats, "pwf-cold");
      }
    );
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r9um_scan_uses_iv(iv, int64_t{0}, al_len(iv), b, cold_p, pnm, sc, cb_m, frefs);
    if (!(al_truthy(al_nth(int64_t{0}, r)))) {
      return r;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto t_hit = al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return xa_air_r9um_arg_uses_p(xa_air_term_args(tm), pnm);
        }
      );
      if (al_truthy(t_hit) && (!al_truthy(cold_p))) {
        return al_list(nullptr, int64_t{0}, cb_m);
      } else {
        return xa_air_r9um_scan_uses_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          pnm,
          al_nth(int64_t{1}, r),
          al_if(al_truthy(t_hit), [&]() { return al_put(al_nth(int64_t{2}, r), b, true); }, [&]() { return al_nth(int64_t{2}, r); }),
          frefs
        );
      }
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r9um_check_ref(auto ref, std::string mnm, int64_t pidx, auto sw_m, auto ut_m, int64_t ec) {
  if (al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm)) {
    const auto jargs = xa_air_v_op_arg2(ref);
    if ((pidx < xa_list_len(jargs)) &&
      al_truthy(xa_air_r9um_arg_ok_p(al_nth(pidx, jargs), sw_m, ut_m))) {
      return al_fx_add(ec, int64_t{1});
    } else {
      return int64_t{-1};
    }
  } else {
    return ec;
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_refs_blk_p(auto as, std::string mnm) {
  if (al_is_null(as)) {
    return nullptr;
  } else {
    const auto a = al_head(as);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(a)), mnm)) {
      return true;
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r9um_refs_blk_p(al_cons(al_nth(int64_t{2}, a), al_tail(as)), mnm);
    } else {
      return xa_air_r9um_refs_blk_p(al_tail(as), mnm);
    }
  }
}

/// Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
/// Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
// local
[[nodiscard]] int64_t xa_air_r9um_check_edges(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mb, std::string mnm, int64_t pidx, auto sw_m, auto ut_m, int64_t ec) {
  if (b >= nb) {
    return ec;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r9um_check_edges(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        mb,
        mnm,
        pidx,
        sw_m,
        ut_m,
        ec
      );
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if ((b == mb) && al_truthy(xa_air_r9um_refs_blk_p(tas, mnm))) {
        return int64_t{-1};
      } else if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
        const auto e1 = xa_air_r9um_check_ref(al_nth(int64_t{0}, tas), mnm, pidx, sw_m, ut_m, ec);
        if (e1 < int64_t{0}) {
          return int64_t{-1};
        } else {
          return xa_air_r9um_check_edges(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            mb,
            mnm,
            pidx,
            sw_m,
            ut_m,
            e1
          );
        }
      } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
        const auto e1 = xa_air_r9um_check_ref(al_nth(int64_t{1}, tas), mnm, pidx, sw_m, ut_m, ec);
        const auto e2 = al_if((e1 < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r9um_check_ref(al_nth(int64_t{2}, tas), mnm, pidx, sw_m, ut_m, e1); });
        if (e2 < int64_t{0}) {
          return int64_t{-1};
        } else {
          return xa_air_r9um_check_edges(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            mb,
            mnm,
            pidx,
            sw_m,
            ut_m,
            e2
          );
        }
      } else if (al_truthy(xa_air_r9um_refs_blk_p(tas, mnm))) {
        return int64_t{-1};
      } else {
        return xa_air_r9um_check_edges(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          mb,
          mnm,
          pidx,
          sw_m,
          ut_m,
          ec
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_find_param(auto ps, int64_t idx, int64_t b, std::string mnm, std::vector<AlVal> blks, int64_t nb, auto sw_m, auto ut_m, auto frefs) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto pfs = xa_air_v_param_facts(p);
    if (al_equal(pty, "i64") && al_is_null(pfs) && (!(al_has(frefs, pnm)))) {
      const auto ec = xa_air_r9um_check_edges(blks, int64_t{0}, nb, b, mnm, idx, sw_m, ut_m, int64_t{0});
      if (ec >= int64_t{2}) {
        const auto ur = xa_air_r9um_scan_uses_blks(blks, int64_t{0}, nb, pnm, int64_t{0}, AlMap{}, frefs);
        if (al_truthy(al_nth(int64_t{0}, ur)) && (al_nth(int64_t{1}, ur) >= int64_t{1})) {
          return al_list(b, mnm, idx, pnm, al_nth(int64_t{2}, ur));
        } else {
          return xa_air_r9um_find_param(
            al_tail(ps),
            al_fx_add(idx, int64_t{1}),
            b,
            mnm,
            blks,
            nb,
            sw_m,
            ut_m,
            frefs
          );
        }
      } else {
        return xa_air_r9um_find_param(
          al_tail(ps),
          al_fx_add(idx, int64_t{1}),
          b,
          mnm,
          blks,
          nb,
          sw_m,
          ut_m,
          frefs
        );
      }
    } else {
      return xa_air_r9um_find_param(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        b,
        mnm,
        blks,
        nb,
        sw_m,
        ut_m,
        frefs
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_find(std::vector<AlVal> blks, int64_t b, int64_t nb, auto pc, auto it, auto sw_m, auto ut_m, auto frefs) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ats = xa_air_blk_attrs(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto pv = al_get(pc, b);
    if ((b > int64_t{0}) &&
      (!al_is_null(pv)) &&
      (pv >= int64_t{2}) &&
      (!(al_has(it, bnm))) &&
      (!(al_truthy(xa_air_v_has_attr_p(ats, "handler")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(ats, "loop-header")))) &&
      al_is_pair(xa_air_blk_params(blk))) {
      const auto hit = xa_air_r9um_find_param(
        xa_air_blk_params(blk),
        int64_t{0},
        b,
        bnm,
        blks,
        nb,
        sw_m,
        ut_m,
        frefs
      );
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r9um_find(blks, al_fx_add(b, int64_t{1}), nb, pc, it, sw_m, ut_m, frefs);
      }
    } else {
      return xa_air_r9um_find(blks, al_fx_add(b, int64_t{1}), nb, pc, it, sw_m, ut_m, frefs);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_set_nth(auto xs, int64_t i, auto nv, int64_t k, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_r9um_set_nth(
      al_tail(xs),
      i,
      nv,
      al_fx_add(k, int64_t{1}),
      al_cons(al_if((k == i), [&]() { return nv; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_rw_ref(auto ref, std::string mnm, int64_t pidx, auto ut_m, auto vt, auto tk) {
  if (al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm)) {
    const auto jargs = xa_air_v_op_arg2(ref);
    const auto em = xa_air_r9um_emit_arg(al_nth(pidx, jargs), ut_m, vt, tk);
    const auto nj = xa_air_r9um_set_nth(jargs, pidx, al_nth(int64_t{0}, em), int64_t{0}, nullptr);
    return al_list(
      al_list(al_sym("blk-ref"), xa_air_v_op_arg1(ref), nj),
      al_nth(int64_t{1}, em),
      al_nth(int64_t{2}, em)
    );
  } else {
    return al_list(ref, nullptr, tk);
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_rw_sar_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string pnm, auto sub_m, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pnm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r9um_rw_sar_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pnm,
        al_put(sub_m, d, al_list(al_sym("var"), pnm)),
        acc
      );
    } else {
      return xa_air_r9um_rw_sar_iv(iv, al_fx_add(i, int64_t{1}), n, pnm, sub_m, al_cons(ins, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string mnm, int64_t pidx, std::string pnm, auto cb_m, auto ut_m, auto vt, auto tk, auto sub_m, auto acc) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto sr = xa_air_r9um_rw_sar_iv(iv0, int64_t{0}, al_len(iv0), pnm, sub_m, nullptr);
    const auto iv1 = al_head(sr);
    const auto sub1 = al_tail(sr);
    const auto tm0 = xa_air_blk_term(blk);
    const auto er = [&]() -> AlVal {
      if (al_is_null(tm0)) {
        return al_list(tm0, nullptr, tk);
      } else {
        const auto top = al_str(xa_air_term_op(tm0));
        const auto tas = xa_air_term_args(tm0);
        if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
          const auto r0 = xa_air_r9um_rw_ref(al_nth(int64_t{0}, tas), mnm, pidx, ut_m, vt, tk);
          return al_list(
            xa_air_mk_term(
              top,
              al_list(al_nth(int64_t{0}, r0)),
              xa_air_term_src(tm0),
              xa_air_term_attrs(tm0)
            ),
            al_nth(int64_t{1}, r0),
            al_nth(int64_t{2}, r0)
          );
        } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
          const auto r1 = xa_air_r9um_rw_ref(al_nth(int64_t{1}, tas), mnm, pidx, ut_m, vt, tk);
          const auto r2 = xa_air_r9um_rw_ref(al_nth(int64_t{2}, tas), mnm, pidx, ut_m, vt, al_nth(int64_t{2}, r1));
          return al_list(
            xa_air_mk_term(
              top,
              al_list(al_nth(int64_t{0}, tas), al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)),
              xa_air_term_src(tm0),
              xa_air_term_attrs(tm0)
            ),
            xa_append_fast(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r2)),
            al_nth(int64_t{2}, r2)
          );
        } else {
          return al_list(tm0, nullptr, tk);
        }
      }
    }();
    const auto tm1 = al_nth(int64_t{0}, er);
    const auto add_end = al_nth(int64_t{1}, er);
    const auto tk1 = al_nth(int64_t{2}, er);
    const auto iv2 = [&]() -> AlVal {
      if (al_is_null(add_end)) {
        return iv1;
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr)),
            add_end
          )
        );
      }
    }();
    if (!(al_has(cb_m, b))) {
      return xa_air_r9um_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        mnm,
        pidx,
        pnm,
        cb_m,
        ut_m,
        vt,
        tk1,
        sub1,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv2,
          tm1,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    } else {
      const auto rt = xa_air_opt_loop_fresh_blk("_r9um_rt_", "", int64_t{0}, vt, tk1);
      const auto tk2 = al_put(tk1, rt, true);
      const auto csub = al_put(AlMap{}, pnm, al_list(al_sym("var"), rt));
      const auto rti = xa_air_mk_inst(
        al_list(al_list(rt, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), pnm), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto iv3 = xa_air_r2rl_sub_insts(iv2, csub);
      const auto iv4 = xa_air_list_to_vec(al_cons(rti, al_reverse(xa_air_opt_gvn_prefix(iv3, int64_t{0}, al_len(iv3), nullptr))));
      const auto tm2 = [&]() -> AlVal {
        if (al_is_null(tm1)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm1),
            xa_air_opt_subst_ops(xa_air_term_args(tm1), csub, nullptr),
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
          );
        }
      }();
      return xa_air_r9um_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        mnm,
        pidx,
        pnm,
        cb_m,
        ut_m,
        vt,
        tk2,
        sub1,
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv4,
          tm2,
          xa_air_blk_attrs(blk)
        ), acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9um_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto sc = xa_air_r5ua_scan_rpo(rpo, blks, vt, AlMap{}, AlMap{}, AlMap{}, AlMap{});
        const auto sw_m = al_nth(int64_t{0}, sc);
        const auto ut_m = al_nth(int64_t{1}, sc);
        const auto frefs = xa_air_uiv_fact_refs(
          fn,
          blks,
          int64_t{0},
          nb,
          xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
        );
        const auto hit = xa_air_r9um_find(blks, int64_t{1}, nb, pc, it, sw_m, ut_m, frefs);
        if (al_is_null(hit)) {
          return fn;
        } else {
          const auto mnm = al_nth(int64_t{1}, hit);
          const auto pidx = al_nth(int64_t{2}, hit);
          const auto pnm = al_nth(int64_t{3}, hit);
          const auto cb_m = al_nth(int64_t{4}, hit);
          const auto rr = xa_air_r9um_rw_blks(
            blks,
            int64_t{0},
            nb,
            mnm,
            pidx,
            pnm,
            cb_m,
            ut_m,
            vt,
            AlMap{},
            AlMap{},
            nullptr
          );
          const auto b1 = al_head(rr);
          const auto sub_m = al_tail(rr);
          const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r5_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
          const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2)));
          return xa_air_r9um_rounds(f1, al_fx_sub(rem, int64_t{1}));
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r9_untag_mparam_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r9um_rounds(fn, int64_t{6});
  }
}

// local
[[nodiscard]] AlVal xa_air_r9lf_scan_add_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto am) {
  if (i >= n) {
    return am;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_equal(op, "l.add") && (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto k = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) {
          return xa_air_v_op_arg1(a1);
        } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) {
          return xa_air_v_op_arg1(a0);
        } else {
          return int64_t{0};
        }
      }();
      return xa_air_r9lf_scan_add_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(((!(k == int64_t{0})) && (k >= int64_t{-268435456}) && (k <= int64_t{268435455})), [&]() { return al_put(am, d, k); }, [&]() { return am; })
      );
    } else {
      return xa_air_r9lf_scan_add_iv(iv, al_fx_add(i, int64_t{1}), n, am);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9lf_scan_add_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto am) {
  if (b >= nb) {
    return am;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r9lf_scan_add_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r9lf_scan_add_iv(iv, int64_t{0}, al_len(iv), am)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9lf_find(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto it, auto uc_m, auto am, auto frefs) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bats = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      al_truthy(xa_air_v_has_attr_p(bats, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(bats, "pwf-cold")) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
      return xa_air_r9lf_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, uc_m, am, frefs);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto tr = al_nth(int64_t{1}, tas);
      const auto fr = al_nth(int64_t{2}, tas);
      if (!(al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
        (xa_list_len(xa_air_v_op_arg2(tr)) == int64_t{1}) &&
        al_is_null(xa_air_v_op_arg2(fr)))) {
        return xa_air_r9lf_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, uc_m, am, frefs);
      } else {
        const auto idx_op = al_head(xa_air_v_op_arg2(tr));
        const auto fnm = al_str(xa_air_v_op_arg1(tr));
        const auto snm = al_str(xa_air_v_op_arg1(fr));
        const auto fi = al_get(bi, fnm);
        const auto si = al_get(bi, snm);
        if ((!(al_eq(xa_air_v_op_tag(idx_op), al_sym("var")))) ||
          (!(al_has(am, xa_air_v_op_arg1(idx_op)))) ||
          al_is_null(fi) ||
          al_is_null(si) ||
          (!(si == al_fx_add(b, int64_t{1}))) ||
          (!(fi == al_fx_add(b, int64_t{2}))) ||
          (!(al_equal(al_get(pc, fi), int64_t{2}))) ||
          (!(al_equal(al_get(pc, si), int64_t{1}))) ||
          al_has(it, fnm) ||
          al_has(it, snm)) {
          return xa_air_r9lf_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, uc_m, am, frefs);
        } else {
          const auto fblk = al_vec_ref(blks, fi);
          const auto sblk = al_vec_ref(blks, si);
          const auto fats = xa_air_blk_attrs(fblk);
          const auto sats = xa_air_blk_attrs(sblk);
          const auto fps = xa_air_blk_params(fblk);
          const auto fiv = xa_air_blk_insts(fblk);
          const auto stm = xa_air_blk_term(sblk);
          if (al_truthy(xa_air_v_has_attr_p(sats, "cold")) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "cold")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "pwf-cold")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "loop-header")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "handler")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "lv-avx2")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "lv-wdisp")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(fats, "lv-wfh")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(sats, "handler")))) &&
            (xa_list_len(fps) == int64_t{1}) &&
            al_equal(al_str(xa_air_v_param_type(al_head(fps))), "i64") &&
            al_is_null(xa_air_v_param_facts(al_head(fps))) &&
            (!(al_has(frefs, xa_air_v_param_name(al_head(fps))))) &&
            (al_len(fiv) >= int64_t{1}) &&
            (!al_is_null(stm)) &&
            al_equal(al_str(xa_air_term_op(stm)), "br") &&
            (xa_list_len(xa_air_term_args(stm)) == int64_t{3}) &&
            al_truthy([&]() -> AlVal {
              const auto str1 = al_nth(int64_t{1}, xa_air_term_args(stm));
              const auto str2 = al_nth(int64_t{2}, xa_air_term_args(stm));
              return (al_eq(xa_air_v_op_tag(str1), al_sym("blk-ref")) &&
                al_equal(al_str(xa_air_v_op_arg1(str1)), fnm) &&
                (xa_list_len(xa_air_v_op_arg2(str1)) == int64_t{1}) &&
                (!(al_eq(xa_air_v_op_tag(str2), al_sym("blk-ref")) &&
                  al_equal(al_str(xa_air_v_op_arg1(str2)), fnm))));
            }()) &&
            al_truthy([&]() -> AlVal {
              const auto pnm = xa_air_v_param_name(al_head(fps));
              const auto ld = al_at_c<0>(fiv);
              const auto las = xa_air_inst_args(ld);
              const auto ldst = xa_air_r4_one_dst(ld);
              return al_and(
                (!al_is_null(ldst)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_air_inst_facts(ld)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_str(xa_air_inst_op(ld)), "l.loadx"),
                        [&]() -> AlVal {
                          return al_and(
                            (xa_list_len(las) == int64_t{5}),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_get(uc_m, pnm), int64_t{1}),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, las)), al_sym("var")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, las)), pnm),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, las)), al_sym("var")) &&
                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, las)), pnm))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, las)), al_sym("imm-i")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, las)), al_sym("imm-i")),
                                                    [&]() -> AlVal {
                                                      return [&]() -> AlVal {
                                                        const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, las));
                                                        const auto d0 = xa_air_v_op_arg1(al_nth(int64_t{4}, las));
                                                        const auto k = al_get(am, xa_air_v_op_arg1(idx_op));
                                                        const auto d2 = al_fx_add(d0, al_fx_mul(k, sc));
                                                        return (((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8})) &&
                                                          (d2 >= int64_t{-2147483648}) &&
                                                          (d2 <= int64_t{2147483647}));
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
            }())) {
            const auto ld = al_at_c<0>(fiv);
            const auto ldst = xa_air_r4_one_dst(ld);
            const auto has_sx = al_and(
              (al_len(fiv) >= int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_get(uc_m, ldst), int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(frefs, ldst))),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto s1 = al_at_c<1>(fiv);
                          const auto sas = xa_air_inst_args(s1);
                          return ((!al_is_null(xa_air_r4_one_dst(s1))) &&
                            al_is_null(xa_air_inst_facts(s1)) &&
                            (al_equal(al_str(xa_air_inst_op(s1)), "l.sext") ||
                              al_equal(al_str(xa_air_inst_op(s1)), "l.zext")) &&
                            (xa_list_len(sas) == int64_t{2}) &&
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")) &&
                            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), ldst));
                        }();
                      }
                    );
                  }
                );
              }
            );
            return al_list(b, fi, si, idx_op, has_sx);
          } else {
            return xa_air_r9lf_find(blks, al_fx_add(b, int64_t{1}), nb, bi, pc, it, uc_m, am, frefs);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9lf_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
      const auto am = xa_air_r9lf_scan_add_blks(blks, int64_t{0}, nb, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto hit = xa_air_r9lf_find(blks, int64_t{0}, nb, bi, pc, it, uc_m, am, frefs);
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto b = al_nth(int64_t{0}, hit);
        const auto fi = al_nth(int64_t{1}, hit);
        const auto si = al_nth(int64_t{2}, hit);
        const auto idx_op = al_nth(int64_t{3}, hit);
        const auto has_sx = al_nth(int64_t{4}, hit);
        const auto bblk = al_vec_ref(blks, b);
        const auto fblk = al_vec_ref(blks, fi);
        const auto sblk = al_vec_ref(blks, si);
        const auto fnm = al_str(xa_air_blk_name(fblk));
        const auto fiv = xa_air_blk_insts(fblk);
        const auto ld = al_at_c<0>(fiv);
        const auto ld0 = al_head(xa_air_inst_dsts(ld));
        const auto vty0 = xa_air_v_dst_type(ld0);
        const auto las = xa_air_inst_args(ld);
        const auto sx = al_if(al_truthy(has_sx), [&]() { return al_at_c<1>(fiv); }, [&]() { return nullptr; });
        const auto out_d0 = al_if(al_truthy(has_sx), [&]() { return al_head(xa_air_inst_dsts(sx)); }, [&]() { return ld0; });
        const auto out_nm = xa_air_v_param_name(out_d0);
        const auto out_ty = xa_air_v_dst_type(out_d0);
        const auto stm = xa_air_blk_term(sblk);
        const auto stas = xa_air_term_args(stm);
        const auto idx2_op = al_head(xa_air_v_op_arg2(al_nth(int64_t{1}, stas)));
        const auto btm = xa_air_blk_term(bblk);
        const auto btas = xa_air_term_args(btm);
        const auto ffnm = xa_air_opt_loop_fresh_blk("_r9lf_f_", fnm, int64_t{0}, bi, AlMap{});
        const auto sonm = xa_air_opt_loop_fresh_blk("_r9lf_s_", fnm, int64_t{0}, bi, al_put(AlMap{}, ffnm, true));
        const auto vf = xa_air_opt_loop_fresh_blk("_r9lv_f_", "", int64_t{0}, vt, AlMap{});
        const auto tk1 = al_put(AlMap{}, vf, true);
        const auto vs = xa_air_opt_loop_fresh_blk("_r9lv_s_", "", int64_t{0}, vt, tk1);
        const auto tk2 = al_put(tk1, vs, true);
        const auto xf = al_if(al_truthy(has_sx), [&]() { return xa_air_opt_loop_fresh_blk("_r9lx_f_", "", int64_t{0}, vt, tk2); }, [&]() { return vf; });
        const auto tk3 = al_if(al_truthy(has_sx), [&]() { return al_put(tk2, xf, true); }, [&]() { return tk2; });
        const auto xs = al_if(al_truthy(has_sx), [&]() { return xa_air_opt_loop_fresh_blk("_r9lx_s_", "", int64_t{0}, vt, tk3); }, [&]() { return vs; });
        const auto ldf = xa_air_mk_inst(
          al_list(al_list(vf, vty0)),
          "l.loadx",
          al_list(
            al_nth(int64_t{0}, las),
            al_nth(int64_t{1}, las),
            idx_op,
            al_nth(int64_t{3}, las),
            al_nth(int64_t{4}, las)
          ),
          nullptr,
          xa_air_inst_src(ld),
          xa_air_inst_attrs(ld)
        );
        const auto lds = xa_air_mk_inst(
          al_list(al_list(vs, vty0)),
          "l.loadx",
          al_list(
            al_nth(int64_t{0}, las),
            al_nth(int64_t{1}, las),
            idx2_op,
            al_nth(int64_t{3}, las),
            al_nth(int64_t{4}, las)
          ),
          nullptr,
          xa_air_inst_src(ld),
          xa_air_inst_attrs(ld)
        );
        const auto ff_is = [&]() -> AlVal {
          if (al_truthy(has_sx)) {
            return al_list(
              ldf,
              xa_air_mk_inst(
                al_list(al_list(xf, out_ty)),
                xa_air_inst_op(sx),
                al_list(al_nth(int64_t{0}, xa_air_inst_args(sx)), al_list(al_sym("var"), vf)),
                nullptr,
                xa_air_inst_src(sx),
                xa_air_inst_attrs(sx)
              )
            );
          } else {
            return al_list(ldf);
          }
        }();
        const auto so_is = [&]() -> AlVal {
          if (al_truthy(has_sx)) {
            return al_list(
              lds,
              xa_air_mk_inst(
                al_list(al_list(xs, out_ty)),
                xa_air_inst_op(sx),
                al_list(al_nth(int64_t{0}, xa_air_inst_args(sx)), al_list(al_sym("var"), vs)),
                nullptr,
                xa_air_inst_src(sx),
                xa_air_inst_attrs(sx)
              )
            );
          } else {
            return al_list(lds);
          }
        }();
        const auto nbtm = xa_air_mk_term(
          "br",
          al_list(
            al_nth(int64_t{0}, btas),
            al_list(al_sym("blk-ref"), ffnm, nullptr),
            al_nth(int64_t{2}, btas)
          ),
          xa_air_term_src(btm),
          xa_air_term_attrs(btm)
        );
        const auto nstm = xa_air_mk_term(
          "br",
          al_list(
            al_nth(int64_t{0}, stas),
            al_list(al_sym("blk-ref"), sonm, nullptr),
            al_nth(int64_t{2}, stas)
          ),
          xa_air_term_src(stm),
          xa_air_term_attrs(stm)
        );
        const auto nbblk = xa_air_mk_blk(
          b,
          xa_air_blk_name(bblk),
          xa_air_blk_params(bblk),
          xa_air_blk_insts(bblk),
          nbtm,
          xa_air_blk_attrs(bblk)
        );
        const auto nsblk = xa_air_mk_blk(
          nb,
          xa_air_blk_name(sblk),
          xa_air_blk_params(sblk),
          xa_air_blk_insts(sblk),
          nstm,
          xa_air_blk_attrs(sblk)
        );
        const auto drop_k = (al_truthy(has_sx) ? int64_t{2} : int64_t{1});
        const auto nfiv = xa_air_list_to_vec(al_reverse(xa_air_opt_gvn_prefix(fiv, drop_k, al_len(fiv), nullptr)));
        const auto nfblk = xa_air_mk_blk(
          fi,
          xa_air_blk_name(fblk),
          al_list(al_list(out_nm, out_ty, nullptr)),
          nfiv,
          xa_air_blk_term(fblk),
          xa_air_blk_attrs(fblk)
        );
        const auto ffblk = xa_air_mk_blk(
          si,
          ffnm,
          nullptr,
          xa_air_list_to_vec(ff_is),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), fnm, al_list(al_list(al_sym("var"), xf)))),
            xa_air_inst_src(ld),
            nullptr
          ),
          nullptr
        );
        const auto soblk = xa_air_mk_blk(
          al_fx_add(nb, int64_t{1}),
          sonm,
          nullptr,
          xa_air_list_to_vec(so_is),
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), fnm, al_list(al_list(al_sym("var"), xs)))),
            xa_air_inst_src(ld),
            nullptr
          ),
          xa_air_blk_attrs(sblk)
        );
        const auto eds = al_put(al_put(al_put(AlMap{}, b, nbblk), fi, nfblk), si, ffblk);
        const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, eds, nullptr);
        const auto b2 = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(b1, int64_t{0}, nb, nullptr)),
            al_list(nsblk, soblk)
          )
        );
        return xa_air_r9lf_rounds(xa_air_opt_rebuild_fn(fn, b2), al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r9_loadx_fast_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r9lf_rounds(fn, int64_t{64});
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_esc_ops(auto ops, auto skip0, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_truthy(skip0)) {
      return xa_air_r9al_esc_ops(al_tail(ops), nullptr, m);
    } else if (al_eq(tg, al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(a));
      const auto pt = xa_air_wproof_partner(s);
      const auto m1 = al_put(m, s, true);
      return xa_air_r9al_esc_ops(
        al_tail(ops),
        nullptr,
        al_if(al_is_null(pt), [&]() { return m1; }, [&]() { return al_put(m1, pt, true); })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r9al_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), nullptr, m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r9al_esc_ops(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), nullptr, m);
    } else {
      return xa_air_r9al_esc_ops(al_tail(ops), nullptr, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_esc_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto is_dc = (al_equal(op, "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")));
    return xa_air_r9al_esc_iv(iv, al_fx_add(i, int64_t{1}), n, xa_air_r9al_esc_ops(as, is_dc, m));
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_esc_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_r9al_esc_iv(iv, int64_t{0}, al_len(iv), m);
    const auto m2 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return m1;
      } else {
        const auto top = al_str(xa_air_term_op(tm));
        const auto tas = xa_air_term_args(tm);
        const auto is_dt = (al_equal(top, "tailcall") &&
          al_is_pair(tas) &&
          al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym")));
        return xa_air_r9al_esc_ops(tas, is_dt, m1);
      }
    }();
    return xa_air_r9al_esc_blks(blks, al_fx_add(b, int64_t{1}), nb, m2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_esc_fns(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    return xa_air_r9al_esc_fns(
      al_tail(fns),
      xa_air_r9al_esc_blks(blks, int64_t{0}, al_len(blks), m)
    );
  }
}

/// Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`.
// local
[[nodiscard]] int64_t xa_air_r9al_len_val(auto fs) {
  if (al_is_null(fs)) {
    return int64_t{-1};
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-is") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{0}) &&
    (al_nth(int64_t{1}, al_head(fs)) <= int64_t{1048576})) {
    return al_nth(int64_t{1}, al_head(fs));
  } else {
    return xa_air_r9al_len_val(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_merge(auto acc_m, std::string cnm, int64_t lv) {
  const auto old = al_get(acc_m, cnm);
  if (al_is_null(old)) {
    return al_put(acc_m, cnm, ((lv >= int64_t{0}) ? lv : int64_t{-2}));
  } else if (old < int64_t{0}) {
    return acc_m;
  } else if (old == lv) {
    return acc_m;
  } else {
    return al_put(acc_m, cnm, int64_t{-2});
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_scan_call(std::string caller, std::string p0nm, auto as, auto vt, auto acc_m) {
  if (al_is_null(as) ||
    (!(al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")))) ||
    al_is_null(al_tail(as))) {
    return acc_m;
  } else {
    const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
    const auto a0 = al_nth(int64_t{1}, as);
    if (al_equal(cnm, caller) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a0), p0nm)) {
      return acc_m;
    } else {
      const auto lv = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_r9al_len_val(xa_air_v_val_facts(xa_air_v_op_arg1(a0), vt)); }, [&]() { return int64_t{-1}; });
      return xa_air_r9al_merge(acc_m, cnm, lv);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string caller, std::string p0nm, auto vt, auto acc_m) {
  if (i >= n) {
    return acc_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    return xa_air_r9al_scan_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      caller,
      p0nm,
      vt,
      al_if(al_equal(op, "call"), [&]() { return xa_air_r9al_scan_call(caller, p0nm, xa_air_inst_args(ins), vt, acc_m); }, [&]() { return acc_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string caller, std::string p0nm, auto vt, auto acc_m) {
  if (b >= nb) {
    return acc_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_r9al_scan_iv(iv, int64_t{0}, al_len(iv), caller, p0nm, vt, acc_m);
    const auto m2 = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "tailcall")), [&]() { return xa_air_r9al_scan_call(caller, p0nm, xa_air_term_args(tm), vt, m1); }, [&]() { return m1; });
    return xa_air_r9al_scan_blks(blks, al_fx_add(b, int64_t{1}), nb, caller, p0nm, vt, m2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_scan_fns(auto fns, auto dead_m, auto acc_m) {
  if (al_is_null(fns)) {
    return acc_m;
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    if (al_has(dead_m, nm)) {
      return xa_air_r9al_scan_fns(al_tail(fns), dead_m, acc_m);
    } else {
      const auto ps = xa_air_fn_params(fn);
      const auto p0nm = al_if(al_is_pair(ps), [&]() { return xa_air_v_param_name(al_head(ps)); }, [&]() { return ""; });
      const auto blks = xa_air_fn_blocks(fn);
      return xa_air_r9al_scan_fns(
        al_tail(fns),
        dead_m,
        xa_air_r9al_scan_blks(
          blks,
          int64_t{0},
          al_len(blks),
          nm,
          p0nm,
          xa_air_fn_valtbl(fn),
          acc_m
        )
      );
    }
  }
}

/// Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
/// verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
/// non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
/// has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
// local
[[nodiscard]] AlVal xa_air_r9al_apply_fn(auto fn, int64_t lv) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto ps = xa_air_fn_params(fn);
  if ((nb < int64_t{1}) || al_is_null(ps)) {
    return fn;
  } else {
    const auto p0 = al_head(ps);
    const auto p0fs = xa_air_v_param_facts(p0);
    const auto b0 = al_at_c<0>(blks);
    const auto b0ps = xa_air_blk_params(b0);
    if (al_is_null(b0ps) ||
      (!(al_equal(xa_air_v_param_name(al_head(b0ps)), xa_air_v_param_name(p0))))) {
      return fn;
    } else {
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn), AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto b0nm = al_str(xa_air_blk_name(b0));
      const auto p0nm = xa_air_v_param_name(p0);
      if (al_has(it, b0nm) ||
        (([&]() -> AlVal {
            const auto c = al_get(pc, int64_t{0});
            if (al_is_null(c)) {
              return int64_t{0};
            } else {
              return c;
            }
          }() > int64_t{2}) &&
          (!(al_truthy(xa_air_r5ua_param_alias_of(blks, int64_t{0}, nb, b0nm, int64_t{0}, p0nm, p0nm)))))) {
        return fn;
      } else {
        const auto lf = al_list("len-is", lv);
        const auto np0 = al_list(p0nm, xa_air_v_param_type(p0), al_cons(lf, p0fs));
        const auto nps = al_cons(np0, al_tail(ps));
        const auto nb0p0 = al_list(
          p0nm,
          xa_air_v_param_type(al_head(b0ps)),
          al_cons(lf, xa_air_v_param_facts(al_head(b0ps)))
        );
        const auto nb0 = xa_air_mk_blk(
          int64_t{0},
          b0nm,
          al_cons(nb0p0, al_tail(b0ps)),
          xa_air_blk_insts(b0),
          xa_air_blk_term(b0),
          xa_air_blk_attrs(b0)
        );
        const auto nblks = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr);
        const auto nf0 = xa_air_mk_fn(
          xa_air_fn_name(fn),
          nps,
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          nblks,
          AlMap{},
          nullptr,
          AlMap{},
          xa_air_fn_attrs(fn)
        );
        const auto nf1 = xa_air_opt_rebuild_fn(nf0, nblks);
        return xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(nf1)));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_vis_ok_p(auto at, auto pwf_m, std::string nm) {
  return al_and(
    (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "isr")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "no-tc")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "noguard")))),
                        [&]() -> AlVal {
                          return al_or(
                            al_has(pwf_m, nm),
                            [&]() -> AlVal {
                              return al_or(
                                xa_air_v_has_attr_p(at, "private"),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_air_v_has_attr_p(at, "mod-local"),
                                    [&]() -> AlVal {
                                      return xa_air_v_has_attr_p(at, "closed-world");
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

// local
[[nodiscard]] AlVal xa_air_r9al_map_fns(auto fns, auto pwf_m, auto esc_m, auto len_m, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return al_reverse(acc); }, [&]() { return fns; }), chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto lv = al_get(len_m, nm);
    const auto ps = xa_air_fn_params(fn);
    const auto ok = al_and(
      (!al_is_null(lv)),
      [&]() -> AlVal {
        return al_and(
          (lv >= int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(esc_m, nm))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(nm, "main"))),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_opt_loop_enabled_p(fn),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn), pwf_m, nm),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(ps),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val"),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto pfs = xa_air_v_param_facts(al_head(ps));
                                      return ((xa_air_r9al_len_val(pfs) < int64_t{0}) && (!al_is_null(xa_air_r6m_kind_fact(pfs))));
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
                );
              }
            );
          }
        );
      }
    );
    const auto nfn = al_if(al_truthy(ok), [&]() { return xa_air_r9al_apply_fn(fn, lv); }, [&]() { return fn; });
    return xa_air_r9al_map_fns(
      al_tail(fns),
      pwf_m,
      esc_m,
      len_m,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_rounds(auto fns, auto pwf_m, auto esc_m, auto dead_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fns;
  } else {
    const auto len_m = xa_air_r9al_scan_fns(fns, dead_m, AlMap{});
    if (al_len(len_m) == int64_t{0}) {
      return fns;
    } else {
      const auto r = xa_air_r9al_map_fns(fns, pwf_m, esc_m, len_m, nullptr, nullptr);
      if (!al_truthy(al_tail(r))) {
        return fns;
      } else {
        return xa_air_r9al_rounds(al_head(r), pwf_m, esc_m, dead_m, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r9al_dead_priv(auto fns, auto pwf_m, auto ref_m, auto dead_m) {
  if (al_is_null(fns)) {
    return dead_m;
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto d1 = [&]() -> AlVal {
      if ((!(al_has(dead_m, nm))) &&
        (!(al_has(ref_m, nm))) &&
        (!(al_equal(nm, "main"))) &&
        al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn), pwf_m, nm))) {
        return al_put(dead_m, nm, true);
      } else {
        return dead_m;
      }
    }();
    return xa_air_r9al_dead_priv(al_tail(fns), pwf_m, ref_m, d1);
  }
}

/// Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`.
[[nodiscard]] AlVal xa_air_opt_r9_prop_arg_len_fns_data(auto fns, auto ptw_m, auto dead_m, auto mod_data) {
  const auto dref = al_if(al_is_null(mod_data), [&]() { return AlMap{}; }, [&]() { return xa_air_ipa2_scan_data(mod_data, AlMap{}); });
  const auto esc_m = xa_air_r9al_esc_fns(fns, dref);
  const auto dead2 = xa_air_r9al_dead_priv(fns, ptw_m, xa_air_r7m_ref_fns(fns, dref), dead_m);
  return xa_air_r9al_rounds(fns, ptw_m, esc_m, dead2, int64_t{4});
}

/// Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads.
[[nodiscard]] AlVal xa_air_opt_r9_prop_arg_len_fns(auto fns, auto ptw_m, auto dead_m) {
  return xa_air_opt_r9_prop_arg_len_fns_data(fns, ptw_m, dead_m, nullptr);
}

/// Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`.
[[nodiscard]] AlVal xa_air_r7m_dead_ptw_map_data(auto fns, auto ptw_m, auto mod_data) {
  if (al_len(ptw_m) == int64_t{0}) {
    return AlMap{};
  } else {
    const auto wr_m = xa_air_r7m_ptw_wrappers(al_map_keys(ptw_m), ptw_m, AlMap{});
    const auto dref = al_if(al_is_null(mod_data), [&]() { return AlMap{}; }, [&]() { return xa_air_ipa2_scan_data(mod_data, AlMap{}); });
    const auto ref_m = xa_air_r7m_ref_fns(fns, dref);
    return xa_air_r7m_dead_wrappers(fns, wr_m, ref_m, AlMap{});
  }
}

/// Legacy 2-arg wrapper forwarding `nil` `mod-data`.
[[nodiscard]] AlVal xa_air_r7m_dead_ptw_map(auto fns, auto ptw_m) {
  return xa_air_r7m_dead_ptw_map_data(fns, ptw_m, nullptr);
}

/// Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references.
[[nodiscard]] AlVal xa_air_opt_r5_post_mod_data(auto fns, auto mod_data) {
  const auto dref = al_if(al_is_null(mod_data), [&]() { return AlMap{}; }, [&]() { return xa_air_ipa2_scan_data(mod_data, AlMap{}); });
  const auto ptw_m0 = xa_air_r3_ptw_twins_map(fns);
  const auto fns0 = xa_air_opt_r16_inl_leaf_pwf_fns(fns, ptw_m0);
  const auto ptw_m = al_if(al_eq(fns0, fns), [&]() { return ptw_m0; }, [&]() { return xa_air_r3_ptw_twins_map(fns0); });
  const auto bad0 = al_tail(xa_air_r3lp_scan_c_fns(fns0, AlMap{}, dref));
  const auto lp_m = xa_air_r18lp_collect(fns0, ptw_m, bad0, AlMap{}, int64_t{8});
  const auto dead_m = xa_air_r7m_dead_ptw_map_data(fns0, ptw_m, mod_data);
  const auto f1a = al_if((al_len(lp_m) == int64_t{0}), [&]() { return fns0; }, [&]() { return xa_air_r6m_rounds_data(fns0, ptw_m, lp_m, dead_m, dref, int64_t{4}); });
  const auto ptw_1 = al_if(al_eq(f1a, fns0), [&]() { return ptw_m; }, [&]() { return xa_air_r3_ptw_twins_map(f1a); });
  const auto f1 = xa_air_opt_r16_inl_leaf_pwf_fns(f1a, ptw_1);
  const auto f2 = xa_air_opt_r18_prop_arg_len_fns_data(
    f1,
    al_if(al_eq(f1, f1a), [&]() { return ptw_1; }, [&]() { return xa_air_r3_ptw_twins_map(f1); }),
    lp_m,
    dead_m,
    mod_data
  );
  return xa_air_opt_r18_post_r10_len_data(
    xa_air_opt_r10_post_mod_fns(xa_air_opt_r17_ret_param_fns(f2), nullptr),
    mod_data
  );
}

/// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
[[nodiscard]] AlVal xa_air_opt_r5_post_mod(auto fns) {
  return xa_air_opt_r5_post_mod_data(fns, nullptr);
}

/// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`.
// local
[[nodiscard]] AlVal xa_air_r10fm_scan_shl_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto sw_m, auto sm) {
  if (i >= n) {
    return sm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      const auto u = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto wu = al_get(sw_m, u);
      return xa_air_r10fm_scan_shl_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        sw_m,
        al_if(((!al_is_null(wu)) && (wu > int64_t{0}) && (wu <= int64_t{36})), [&]() { return al_put(sm, d, u); }, [&]() { return sm; })
      );
    } else {
      return xa_air_r10fm_scan_shl_iv(iv, al_fx_add(i, int64_t{1}), n, sw_m, sm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_scan_shl_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto sw_m, auto sm) {
  if (b >= nb) {
    return sm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r10fm_scan_shl_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      sw_m,
      xa_air_r10fm_scan_shl_iv(iv, int64_t{0}, al_len(iv), sw_m, sm)
    );
  }
}

/// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
/// AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
// local
[[nodiscard]] AlVal xa_air_r10fm_scan_fw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto shl_m, auto fm) {
  if (i >= n) {
    return fm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.fix.word") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) &&
      al_has(shl_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r10fm_scan_fw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_m,
        al_put(fm, d, al_list(al_sym("var"), al_get(shl_m, xa_air_v_op_arg1(al_head(as)))))
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "h.const") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(as)))) &&
      (xa_air_v_op_arg1(al_head(as)) >= int64_t{-2147483648}) &&
      (xa_air_v_op_arg1(al_head(as)) <= int64_t{2147483647})) {
      return xa_air_r10fm_scan_fw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_m,
        al_put(fm, d, al_list(al_sym("imm-i"), xa_air_v_op_arg1(al_head(as))))
      );
    } else {
      return xa_air_r10fm_scan_fw_iv(iv, al_fx_add(i, int64_t{1}), n, shl_m, fm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_scan_fw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto shl_m, auto fm) {
  if (b >= nb) {
    return fm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r10fm_scan_fw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      shl_m,
      xa_air_r10fm_scan_fw_iv(iv, int64_t{0}, al_len(iv), shl_m, fm)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_check_ref(auto ref, std::string mnm, int64_t pidx, auto fw_m, int64_t cnt) {
  if (!(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm))) {
    return cnt;
  } else {
    const auto as = xa_air_v_op_arg2(ref);
    if (pidx >= xa_list_len(as)) {
      return int64_t{-1};
    } else {
      const auto a = al_nth(pidx, as);
      if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(fw_m, xa_air_v_op_arg1(a))) {
        return al_fx_add(cnt, int64_t{1});
      } else {
        return int64_t{-1};
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_check_edges(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mb, std::string mnm, int64_t pidx, auto fw_m, int64_t cnt) {
  if (cnt < int64_t{0}) {
    return int64_t{-1};
  } else if (b >= nb) {
    return cnt;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r10fm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, fw_m, cnt);
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
        const auto r0 = al_nth(int64_t{0}, tas);
        const auto hits = (al_eq(xa_air_v_op_tag(r0), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r0)), mnm));
        if (al_truthy(hits) && (b == mb)) {
          return int64_t{-1};
        } else {
          return xa_air_r10fm_check_edges(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            mb,
            mnm,
            pidx,
            fw_m,
            xa_air_r10fm_check_ref(r0, mnm, pidx, fw_m, cnt)
          );
        }
      } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
        const auto r1 = al_nth(int64_t{1}, tas);
        const auto r2 = al_nth(int64_t{2}, tas);
        const auto h1 = (al_eq(xa_air_v_op_tag(r1), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r1)), mnm));
        const auto h2 = (al_eq(xa_air_v_op_tag(r2), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r2)), mnm));
        if ((al_truthy(h1) || al_truthy(h2)) && (b == mb)) {
          return int64_t{-1};
        } else {
          const auto c1 = xa_air_r10fm_check_ref(r1, mnm, pidx, fw_m, cnt);
          const auto c2 = al_if((c1 < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r10fm_check_ref(r2, mnm, pidx, fw_m, c1); });
          return xa_air_r10fm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, fw_m, c2);
        }
      } else {
        if (al_truthy(xa_air_r9um_refs_blk_p(tas, mnm))) {
          return int64_t{-1};
        } else {
          return xa_air_r10fm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, fw_m, cnt);
        }
      }
    }
  }
}

/// Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
/// Returns `(cons has-vb has-other)`.
// local
[[nodiscard]] AlVal xa_air_r10fm_uses_iv(auto fn, std::vector<AlVal> blks, std::vector<AlVal> iv, int64_t i, int64_t n, std::string pnm, auto hvb, auto hot) {
  if (i >= n) {
    return al_cons(hvb, hot);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), pnm) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
      return xa_air_r10fm_uses_iv(fn, blks, iv, al_fx_add(i, int64_t{1}), n, pnm, true, hot);
    } else {
      const auto u = al_has(xa_air_r4_collect_vars_ops(as, AlMap{}), pnm);
      return xa_air_r10fm_uses_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pnm,
        hvb,
        al_or(hot, [&]() -> AlVal { return u; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_uses_blks(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, std::string pnm, auto hvb, auto hot) {
  if (b >= nb) {
    return al_cons(hvb, hot);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r10fm_uses_iv(fn, blks, iv, int64_t{0}, al_len(iv), pnm, hvb, hot);
    const auto tu = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_has(xa_air_r4_collect_vars_ops(xa_air_term_args(tm), AlMap{}), pnm); });
    return xa_air_r10fm_uses_blks(
      fn,
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pnm,
      al_head(r),
      al_or(al_tail(r), [&]() -> AlVal { return tu; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_find_ps(auto fn, std::vector<AlVal> blks, int64_t nb, int64_t mb, std::string mnm, auto ps, int64_t pidx, auto fw_m) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    if (al_equal(al_str(xa_air_v_param_type(p)), "val") &&
      al_is_null(xa_air_v_param_facts(p)) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true))) &&
      (xa_air_r10fm_check_edges(blks, int64_t{0}, nb, mb, mnm, pidx, fw_m, int64_t{0}) >= int64_t{2})) {
      const auto ur = xa_air_r10fm_uses_blks(fn, blks, int64_t{0}, nb, pnm, nullptr, nullptr);
      if (al_truthy(al_head(ur))) {
        return al_list(mb, mnm, pidx, pnm, al_tail(ur));
      } else {
        return xa_air_r10fm_find_ps(
          fn,
          blks,
          nb,
          mb,
          mnm,
          al_tail(ps),
          al_fx_add(pidx, int64_t{1}),
          fw_m
        );
      }
    } else {
      return xa_air_r10fm_find_ps(
        fn,
        blks,
        nb,
        mb,
        mnm,
        al_tail(ps),
        al_fx_add(pidx, int64_t{1}),
        fw_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto pc, auto it, auto fw_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto at = xa_air_blk_attrs(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto k = [&]() -> AlVal {
      const auto c = al_get(pc, b);
      if (al_is_null(c)) {
        return int64_t{0};
      } else {
        return c;
      }
    }();
    if (al_is_null(ps) ||
      (k < int64_t{2}) ||
      al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm)) {
      return xa_air_r10fm_find(fn, blks, al_fx_add(b, int64_t{1}), nb, pc, it, fw_m);
    } else {
      const auto hit = xa_air_r10fm_find_ps(fn, blks, nb, b, bnm, ps, int64_t{0}, fw_m);
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r10fm_find(fn, blks, al_fx_add(b, int64_t{1}), nb, pc, it, fw_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_rw_ref(auto ref, std::string mnm, int64_t pidx, auto fw_m) {
  if (!(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm))) {
    return ref;
  } else {
    const auto as = xa_air_v_op_arg2(ref);
    const auto v = xa_air_v_op_arg1(al_nth(pidx, as));
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(ref),
      xa_air_r9um_set_nth(as, pidx, al_get(fw_m, v), int64_t{0}, nullptr)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_rw_vb_iv(auto fn, std::vector<AlVal> blks, std::vector<AlVal> iv, int64_t i, int64_t n, std::string pnm, std::string psh, auto sub_m, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), pnm) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
      return xa_air_r10fm_rw_vb_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pnm,
        psh,
        al_put(sub_m, d, al_list(al_sym("var"), psh)),
        acc
      );
    } else {
      return xa_air_r10fm_rw_vb_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pnm,
        psh,
        sub_m,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_rw_blks(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mb, std::string mnm, int64_t pidx, std::string pnm, std::string pu, std::string psh, auto need_fw, auto fw_m, auto sub_m, auto acc) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto vr = xa_air_r10fm_rw_vb_iv(fn, blks, iv0, int64_t{0}, al_len(iv0), pnm, psh, sub_m, nullptr);
    const auto iv1 = al_head(vr);
    const auto sub1 = al_tail(vr);
    const auto nps = [&]() -> AlVal {
      if (b == mb) {
        return xa_air_r9um_set_nth(
          xa_air_blk_params(blk),
          pidx,
          al_list(pu, "i64"),
          int64_t{0},
          nullptr
        );
      } else {
        return xa_air_blk_params(blk);
      }
    }();
    const auto iv2 = [&]() -> AlVal {
      if (!(b == mb)) {
        return iv1;
      } else {
        const auto sh_i = xa_air_mk_inst(
          al_list(al_list(psh, "i64")),
          "l.shl",
          al_list(al_list(al_sym("var"), pu), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        );
        const auto hdr = [&]() -> AlVal {
          if (al_truthy(need_fw)) {
            return al_list(
              sh_i,
              xa_air_mk_inst(
                al_list(al_list(pnm, "val")),
                "l.fix.word",
                al_list(al_list(al_sym("var"), psh)),
                nullptr,
                nullptr,
                al_list(al_list("tag0", true))
              )
            );
          } else {
            return al_list(sh_i);
          }
        }();
        return xa_air_list_to_vec(
          xa_append_fast(
            hdr,
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr))
          )
        );
      }
    }();
    const auto tm0 = xa_air_blk_term(blk);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm0)) {
        return nullptr;
      } else {
        const auto top = al_str(xa_air_term_op(tm0));
        const auto tas = xa_air_term_args(tm0);
        if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
          return xa_air_mk_term(
            top,
            al_list(xa_air_r10fm_rw_ref(al_nth(int64_t{0}, tas), mnm, pidx, fw_m)),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
          );
        } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
          return xa_air_mk_term(
            top,
            al_list(
              al_nth(int64_t{0}, tas),
              xa_air_r10fm_rw_ref(al_nth(int64_t{1}, tas), mnm, pidx, fw_m),
              xa_air_r10fm_rw_ref(al_nth(int64_t{2}, tas), mnm, pidx, fw_m)
            ),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
          );
        } else {
          return tm0;
        }
      }
    }();
    return xa_air_r10fm_rw_blks(
      fn,
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      mb,
      mnm,
      pidx,
      pnm,
      pu,
      psh,
      need_fw,
      fw_m,
      sub1,
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv2, tm1, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10fm_rounds(auto fn, int64_t rem, auto chg) {
  if (rem <= int64_t{0}) {
    return al_cons(fn, chg);
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return al_cons(fn, chg);
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return al_cons(fn, chg);
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        const auto sw_m = al_nth(int64_t{0}, xa_air_r5ua_scan_rpo(rpo, blks, vt, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto i32f_m = xa_air_r11ss_collect_i32f(blks, int64_t{0}, nb, AlMap{});
        const auto i32_m = al_head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, AlMap{}, AlMap{}, int64_t{4}));
        const auto sw2 = xa_air_r12fs_i32_to_sw(al_map_keys(i32_m), sw_m);
        const auto shl_m = xa_air_r10fm_scan_shl_blks(blks, int64_t{0}, nb, sw2, AlMap{});
        const auto fw_m = al_if((al_len(shl_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_r10fm_scan_fw_blks(blks, int64_t{0}, nb, shl_m, AlMap{}); });
        const auto hit = al_if((al_len(fw_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_r10fm_find(fn, blks, int64_t{1}, nb, pc, it, fw_m); });
        if (al_is_null(hit)) {
          return al_cons(fn, chg);
        } else {
          const auto pu = xa_air_opt_loop_fresh_blk("_r10fm_u_", "", int64_t{0}, vt, AlMap{});
          const auto psh = xa_air_opt_loop_fresh_blk("_r10fm_s_", "", int64_t{0}, vt, al_put(AlMap{}, pu, true));
          const auto rr = xa_air_r10fm_rw_blks(
            fn,
            blks,
            int64_t{0},
            nb,
            al_nth(int64_t{0}, hit),
            al_nth(int64_t{1}, hit),
            al_nth(int64_t{2}, hit),
            al_nth(int64_t{3}, hit),
            pu,
            psh,
            al_nth(int64_t{4}, hit),
            fw_m,
            AlMap{},
            nullptr
          );
          const auto b1 = al_head(rr);
          const auto sub_m = al_tail(rr);
          const auto b2 = al_if((al_len(sub_m) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_r5_sub_blks(b1, int64_t{0}, nb, sub_m, nullptr); });
          const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2)));
          return xa_air_r10fm_rounds(f1, al_fx_sub(rem, int64_t{1}), true);
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r10_unbox_fix_mparam_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto r = xa_air_r10fm_rounds(fn, int64_t{8}, nullptr);
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_l_cfg_dce(xa_air_opt_r5_cast_addr_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_opt_r5_untag_affine_fn(al_head(r)))));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10tu_ult_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    return xa_air_r10tu_ult_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((!al_is_null(d)) &&
          al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
          (xa_list_len(as) == int64_t{2})) {
          return al_put(m, d, as);
        } else {
          return m;
        }
      }()
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10tu_ult_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r10tu_ult_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r10tu_ult_iv(iv, int64_t{0}, al_len(iv), m)
    );
  }
}

/// True when none of `ps` parameter names appear in `frefs`.
// local
[[nodiscard]] AlVal xa_air_r10tu_ps_fclean_p(auto ps, auto frefs) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_has(frefs, xa_air_v_param_name(al_head(ps)))) {
    return nullptr;
  } else {
    return xa_air_r10tu_ps_fclean_p(al_tail(ps), frefs);
  }
}

/// True when none of instruction destinations in `iv[i..n)` appear in `frefs`.
// local
[[nodiscard]] AlVal xa_air_r10tu_iv_fclean_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto frefs) {
  if (i >= n) {
    return true;
  } else {
    const auto d = xa_air_r4_one_dst(al_vec_ref(iv, i));
    if ((!al_is_null(d)) && al_has(frefs, d)) {
      return nullptr;
    } else {
      return xa_air_r10tu_iv_fclean_p(iv, al_fx_add(i, int64_t{1}), n, frefs);
    }
  }
}

/// If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
/// (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
// local
[[nodiscard]] AlVal xa_air_r10tu_match_recheck(std::vector<AlVal> blks, int64_t ti, auto pc, auto it, auto uc_m, auto frefs, auto ult_as) {
  if ((ti <= int64_t{0}) || (!(al_equal(al_get(pc, ti), int64_t{1})))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, ti);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_pair(xa_air_blk_params(blk)) ||
      (!(al_len(iv) == int64_t{1})) ||
      al_is_null(tm) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
      return nullptr;
    } else {
      const auto ins = al_at_c<0>(iv);
      const auto d = xa_air_r4_one_dst(ins);
      const auto tas = xa_air_term_args(tm);
      if ((!al_is_null(d)) &&
        al_equal(al_get(uc_m, d), int64_t{1}) &&
        (!(al_has(frefs, d))) &&
        al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
        al_equal(xa_air_inst_args(ins), ult_as) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), d) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, tas)))) {
        return al_nth(int64_t{1}, tas);
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10tu_find(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pc, auto it, auto ext_m, auto def_m, auto uc_m, auto frefs) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      al_truthy(xa_air_v_has_attr_p(at, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
      return xa_air_r10tu_find(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        pc,
        it,
        ext_m,
        def_m,
        uc_m,
        frefs
      );
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto c0 = al_nth(int64_t{0}, tas);
      const auto rh = al_nth(int64_t{1}, tas);
      const auto rs = al_nth(int64_t{2}, tas);
      const auto uas = al_if(al_eq(xa_air_v_op_tag(c0), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(c0)); }, [&]() { return nullptr; });
      const auto hi = [&]() -> AlVal {
        if ((!al_is_null(uas)) &&
          al_eq(xa_air_v_op_tag(rh), al_sym("blk-ref")) &&
          al_is_null(xa_air_v_op_arg2(rh)) &&
          ((!(al_eq(xa_air_v_op_tag(rs), al_sym("blk-ref")))) ||
            (!(al_equal(al_str(xa_air_v_op_arg1(rh)), al_str(xa_air_v_op_arg1(rs))))))) {
          return al_get(bi, al_str(xa_air_v_op_arg1(rh)));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(hi) ||
        (hi <= int64_t{0}) ||
        (hi == b) ||
        (!(al_equal(al_get(pc, hi), int64_t{1})))) {
        return xa_air_r10tu_find(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          bi,
          pc,
          it,
          ext_m,
          def_m,
          uc_m,
          frefs
        );
      } else {
        const auto hblk = al_vec_ref(blks, hi);
        const auto hat = xa_air_blk_attrs(hblk);
        const auto htm = xa_air_blk_term(hblk);
        const auto hnm = al_str(xa_air_blk_name(hblk));
        const auto mref = [&]() -> AlVal {
          if ((!al_is_null(htm)) &&
            (!(al_truthy(xa_air_v_has_attr_p(hat, "cold")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(hat, "handler")))) &&
            (!(al_has(it, hnm))) &&
            al_equal(al_str(xa_air_term_op(htm)), "jump") &&
            (xa_list_len(xa_air_term_args(htm)) == int64_t{1}) &&
            al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(htm))), al_sym("blk-ref"))) {
            return al_head(xa_air_term_args(htm));
          } else {
            return nullptr;
          }
        }();
        const auto mi = al_if(al_is_null(mref), [&]() { return nullptr; }, [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(mref))); });
        if (al_is_null(mi) || (mi <= int64_t{0}) || (mi == hi) || (mi == b) || al_has(ext_m, mi)) {
          return xa_air_r10tu_find(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            bi,
            pc,
            it,
            ext_m,
            def_m,
            uc_m,
            frefs
          );
        } else {
          const auto mblk = al_vec_ref(blks, mi);
          const auto mat = xa_air_blk_attrs(mblk);
          const auto miv = xa_air_blk_insts(mblk);
          const auto mni = al_len(miv);
          const auto mtm = xa_air_blk_term(mblk);
          const auto mnm = al_str(xa_air_blk_name(mblk));
          const auto mpv = [&]() -> AlVal {
            const auto c = al_get(pc, mi);
            if (al_is_null(c)) {
              return int64_t{0};
            } else {
              return c;
            }
          }();
          if ((mpv < int64_t{2}) ||
            (mni > int64_t{3}) ||
            al_is_null(mtm) ||
            al_has(it, mnm) ||
            al_truthy(xa_air_v_has_attr_p(mat, "cold")) ||
            al_truthy(xa_air_v_has_attr_p(mat, "handler")) ||
            al_truthy(xa_air_v_has_attr_p(mat, "loop-header")) ||
            al_truthy(xa_air_v_has_attr_p(mat, "lv-avx2")) ||
            al_truthy(xa_air_v_has_attr_p(mat, "lv-wdisp")) ||
            al_truthy(xa_air_v_has_attr_p(mat, "lv-wfh")) ||
            (!(xa_list_len(xa_air_blk_params(mblk)) == xa_list_len(xa_air_v_op_arg2(mref)))) ||
            (!(al_truthy(xa_air_r10tu_ps_fclean_p(xa_air_blk_params(mblk), frefs)))) ||
            (!(al_truthy(xa_air_r10tu_iv_fclean_p(miv, int64_t{0}, mni, frefs)))) ||
            (!(al_truthy(xa_air_r9td_insts_ok_p(miv, int64_t{0}, mni)))) ||
            (!(al_equal(al_str(xa_air_term_op(mtm)), "br"))) ||
            (!(xa_list_len(xa_air_term_args(mtm)) == int64_t{3}))) {
            return xa_air_r10tu_find(
              blks,
              al_fx_add(b, int64_t{1}),
              nb,
              bi,
              pc,
              it,
              ext_m,
              def_m,
              uc_m,
              frefs
            );
          } else {
            const auto mtas = xa_air_term_args(mtm);
            const auto rt = al_nth(int64_t{1}, mtas);
            const auto rf = al_nth(int64_t{2}, mtas);
            const auto ti = al_if((al_eq(xa_air_v_op_tag(rt), al_sym("blk-ref")) && al_is_null(xa_air_v_op_arg2(rt))), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(rt))); }, [&]() { return int64_t{-1}; });
            const auto fi = al_if((al_eq(xa_air_v_op_tag(rf), al_sym("blk-ref")) && al_is_null(xa_air_v_op_arg2(rf))), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(rf))); }, [&]() { return int64_t{-1}; });
            const auto t2 = al_if((ti > int64_t{0}), [&]() { return xa_air_r10tu_match_recheck(blks, ti, pc, it, uc_m, frefs, uas); }, [&]() { return nullptr; });
            const auto f2 = al_if((al_is_null(t2) && (fi > int64_t{0})), [&]() { return xa_air_r10tu_match_recheck(blks, fi, pc, it, uc_m, frefs, uas); }, [&]() { return nullptr; });
            if (!al_is_null(t2)) {
              return al_list(hi, mi, xa_air_v_op_arg2(mref), true, t2);
            } else if (!al_is_null(f2)) {
              return al_list(hi, mi, xa_air_v_op_arg2(mref), nullptr, f2);
            } else {
              return xa_air_r10tu_find(
                blks,
                al_fx_add(b, int64_t{1}),
                nb,
                bi,
                pc,
                it,
                ext_m,
                def_m,
                uc_m,
                frefs
              );
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10tu_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{4}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
      const auto ext_m = xa_air_r9td_ext_blks(blks, int64_t{0}, nb, db_m, AlMap{});
      const auto def_m = xa_air_r10tu_ult_blks(blks, int64_t{0}, nb, AlMap{});
      const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto hit = xa_air_r10tu_find(blks, int64_t{0}, nb, bi, pc, it, ext_m, def_m, uc_m, frefs);
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto hi = al_nth(int64_t{0}, hit);
        const auto mi = al_nth(int64_t{1}, hit);
        const auto margs = al_nth(int64_t{2}, hit);
        const auto is_t = al_nth(int64_t{3}, hit);
        const auto nref = al_nth(int64_t{4}, hit);
        const auto hblk = al_vec_ref(blks, hi);
        const auto mblk = al_vec_ref(blks, mi);
        const auto hiv = xa_air_blk_insts(hblk);
        const auto miv = xa_air_blk_insts(mblk);
        const auto mtm = xa_air_blk_term(mblk);
        const auto sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), margs, AlMap{});
        const auto cl = xa_air_r9td_clone_iv(
          miv,
          int64_t{0},
          al_len(miv),
          al_cat("_r10tu_", al_str(hi), "_"),
          sub0,
          vt,
          AlMap{},
          nullptr
        );
        const auto sub1 = al_nth(int64_t{1}, cl);
        const auto mtas = xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, nullptr);
        const auto nref1 = al_head(xa_air_opt_subst_ops(al_list(nref), sub1, nullptr));
        const auto ntas = al_if(al_truthy(is_t), [&]() { return al_list(al_nth(int64_t{0}, mtas), nref1, al_nth(int64_t{2}, mtas)); }, [&]() { return al_list(al_nth(int64_t{0}, mtas), al_nth(int64_t{1}, mtas), nref1); });
        const auto ntm = xa_air_mk_term("br", ntas, xa_air_term_src(mtm), xa_air_term_attrs(mtm));
        const auto niv = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(hiv, int64_t{0}, al_len(hiv), nullptr)),
            al_nth(int64_t{0}, cl)
          )
        );
        const auto nhblk = xa_air_mk_blk(
          hi,
          xa_air_blk_name(hblk),
          xa_air_blk_params(hblk),
          niv,
          ntm,
          xa_air_blk_attrs(hblk)
        );
        const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_put(AlMap{}, hi, nhblk), nullptr);
        const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1));
        return xa_air_r10tu_rounds(f1, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r10_thread_hot_ult_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r10tu_rounds(fn, int64_t{6});
  }
}

// local
[[nodiscard]] AlVal xa_air_r10se_find_inst(std::vector<AlVal> iv, int64_t i, int64_t n, auto uc_m, auto frefs, auto cond_nm, auto t_vs, auto f_vs) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(al_get(uc_m, d), int64_t{1}) &&
      (!(al_has(frefs, d))) &&
      (al_equal(op, "l.shl") || al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      (!(al_equal(d, cond_nm)))) {
      const auto in_t = al_has(t_vs, d);
      const auto in_f = al_has(f_vs, d);
      if (al_truthy(in_t) && (!al_truthy(in_f))) {
        return al_list(i, d, true);
      } else if (al_truthy(in_f) && (!al_truthy(in_t))) {
        return al_list(i, d, nullptr);
      } else {
        return xa_air_r10se_find_inst(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          uc_m,
          frefs,
          cond_nm,
          t_vs,
          f_vs
        );
      }
    } else {
      return xa_air_r10se_find_inst(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        uc_m,
        frefs,
        cond_nm,
        t_vs,
        f_vs
      );
    }
  }
}

/// True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!).
// local
[[nodiscard]] AlVal xa_air_r10se_has_hot_pred_p(std::vector<AlVal> blks, int64_t p, int64_t nb, std::string bnm) {
  if (p >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, p);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")))) &&
      al_truthy(xa_air_r9um_refs_blk_p(xa_air_term_args(tm), bnm))) {
      return true;
    } else {
      return xa_air_r10se_has_hot_pred_p(blks, al_fx_add(p, int64_t{1}), nb, bnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10se_find(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto uc_m, auto frefs) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if (al_is_null(tm) ||
      al_truthy(xa_air_v_has_attr_p(at, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) ||
      ((b > int64_t{0}) && (!(al_truthy(xa_air_r10se_has_hot_pred_p(blks, int64_t{0}, nb, bnm))))) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
      return xa_air_r10se_find(blks, al_fx_add(b, int64_t{1}), nb, bi, uc_m, frefs);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto c0 = al_nth(int64_t{0}, tas);
      const auto rt = al_nth(int64_t{1}, tas);
      const auto rf = al_nth(int64_t{2}, tas);
      if ((!(al_eq(xa_air_v_op_tag(rt), al_sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(rf), al_sym("blk-ref")))) ||
        al_equal(al_str(xa_air_v_op_arg1(rt)), al_str(xa_air_v_op_arg1(rf)))) {
        return xa_air_r10se_find(blks, al_fx_add(b, int64_t{1}), nb, bi, uc_m, frefs);
      } else {
        const auto cnm = al_if(al_eq(xa_air_v_op_tag(c0), al_sym("var")), [&]() { return xa_air_v_op_arg1(c0); }, [&]() { return ""; });
        const auto tvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rt), AlMap{});
        const auto fvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rf), AlMap{});
        const auto iv = xa_air_blk_insts(blk);
        const auto ih = xa_air_r10se_find_inst(iv, int64_t{0}, al_len(iv), uc_m, frefs, cnm, tvs, fvs);
        if (al_is_null(ih)) {
          return xa_air_r10se_find(blks, al_fx_add(b, int64_t{1}), nb, bi, uc_m, frefs);
        } else {
          const auto is_t = al_nth(int64_t{2}, ih);
          const auto tgt_nm = al_str(xa_air_v_op_arg1(al_if(al_truthy(is_t), [&]() { return rt; }, [&]() { return rf; })));
          const auto ti = al_get(bi, tgt_nm);
          if ((!al_is_null(ti)) &&
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header"))) {
            return al_list(b, al_nth(int64_t{0}, ih), is_t);
          } else {
            return xa_air_r10se_find(blks, al_fx_add(b, int64_t{1}), nb, bi, uc_m, frefs);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r10se_ins_after(std::vector<AlVal> blks, int64_t i, int64_t nb, int64_t at, auto nb1, auto nb2, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == at) {
    return xa_air_r10se_ins_after(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      at,
      nb1,
      nb2,
      al_cons(nb2, al_cons(nb1, acc))
    );
  } else {
    return xa_air_r10se_ins_after(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      at,
      nb1,
      nb2,
      al_cons(al_vec_ref(blks, i), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10se_drop_i(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t di, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_r10se_drop_i(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      di,
      al_if((i == di), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(iv, i), acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r10se_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{2}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto hit = xa_air_r10se_find(blks, int64_t{0}, nb, bi, uc_m, frefs);
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto b = al_nth(int64_t{0}, hit);
        const auto di = al_nth(int64_t{1}, hit);
        const auto is_t = al_nth(int64_t{2}, hit);
        const auto blk = al_vec_ref(blks, b);
        const auto iv = xa_air_blk_insts(blk);
        const auto tm = xa_air_blk_term(blk);
        const auto tas = xa_air_term_args(tm);
        const auto sins = al_vec_ref(iv, di);
        const auto enm = xa_air_opt_loop_fresh_blk("_r10se_", al_str(b), int64_t{0}, bi, AlMap{});
        const auto eref = al_list(al_sym("blk-ref"), enm, nullptr);
        const auto tref = al_if(al_truthy(is_t), [&]() { return al_nth(int64_t{1}, tas); }, [&]() { return al_nth(int64_t{2}, tas); });
        const auto ntas = al_if(al_truthy(is_t), [&]() { return al_list(al_nth(int64_t{0}, tas), eref, al_nth(int64_t{2}, tas)); }, [&]() { return al_list(al_nth(int64_t{0}, tas), al_nth(int64_t{1}, tas), eref); });
        const auto nb1 = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_r10se_drop_i(iv, int64_t{0}, al_len(iv), di, nullptr),
          xa_air_mk_term("br", ntas, xa_air_term_src(tm), xa_air_term_attrs(tm)),
          xa_air_blk_attrs(blk)
        );
        const auto nb2 = xa_air_mk_blk(
          int64_t{-1},
          enm,
          nullptr,
          xa_air_list_to_vec(al_list(sins)),
          xa_air_mk_term("jump", al_list(tref), xa_air_term_src(tm), nullptr),
          nullptr
        );
        const auto b1 = xa_air_r10se_ins_after(blks, int64_t{0}, nb, b, nb1, nb2, nullptr);
        return xa_air_r10se_rounds(xa_air_opt_rebuild_fn(fn, b1), al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r10_sink_edge_alu_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r10se_rounds(fn, int64_t{4});
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_cmp_op_p(std::string op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge"));
}

/// Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`).
// local
[[nodiscard]] AlVal xa_air_r11uc_inv_fix_ps(auto ps, int64_t idx, std::vector<AlVal> blks, int64_t nb, std::string b0nm, auto b0_np, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto ok = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(p) >= int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              xa_air_r5sb_has_fix_p(al_nth(int64_t{2}, p)),
              [&]() -> AlVal {
                return al_or(
                  b0_np,
                  [&]() -> AlVal {
                    return xa_air_r5ua_param_alias_of(blks, int64_t{0}, nb, b0nm, idx, pnm, pnm);
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_r11uc_inv_fix_ps(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      blks,
      nb,
      b0nm,
      b0_np,
      al_if(al_truthy(ok), [&]() { return al_put(m, pnm, true); }, [&]() { return m; })
    );
  }
}

/// Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
/// and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
// local
[[nodiscard]] AlVal xa_air_r11uc_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto sw_m, auto inv_m, auto sh3_m, auto vb_m) {
  if (i >= n) {
    return al_cons(sh3_m, vb_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto wx = al_get(sw_m, x);
      return xa_air_r11uc_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        sw_m,
        inv_m,
        al_if(((!al_is_null(wx)) && (wx > int64_t{0}) && (wx <= int64_t{56})), [&]() { return al_put(sh3_m, d, x); }, [&]() { return sh3_m; }),
        vb_m
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(inv_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r11uc_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        sw_m,
        inv_m,
        sh3_m,
        al_put(vb_m, d, xa_air_v_op_arg1(al_head(as)))
      );
    } else {
      return xa_air_r11uc_scan_iv(iv, al_fx_add(i, int64_t{1}), n, vt, sw_m, inv_m, sh3_m, vb_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto sw_m, auto inv_m, auto sh3_m, auto vb_m) {
  if (b >= nb) {
    return al_cons(sh3_m, vb_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r11uc_scan_iv(iv, int64_t{0}, al_len(iv), vt, sw_m, inv_m, sh3_m, vb_m);
    return xa_air_r11uc_scan_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      sw_m,
      inv_m,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
/// only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
// local
[[nodiscard]] AlVal xa_air_r11uc_b0_exist(std::vector<AlVal> iv, int64_t i, int64_t n, auto inv_m, auto vb0_m, auto ex_m) {
  if (i >= n) {
    return ex_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(inv_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r11uc_b0_exist(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_m,
        al_put(vb0_m, d, xa_air_v_op_arg1(al_head(as))),
        ex_m
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(vb0_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      const auto p = al_get(vb0_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      return xa_air_r11uc_b0_exist(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        inv_m,
        vb0_m,
        al_if(al_has(ex_m, p), [&]() { return ex_m; }, [&]() { return al_put(ex_m, p, al_cons(d, i)); })
      );
    } else {
      return xa_air_r11uc_b0_exist(iv, al_fx_add(i, int64_t{1}), n, inv_m, vb0_m, ex_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_get_s3(std::string p, int64_t b, int64_t cur_i, auto ex_m, auto hoist_m, auto vt, auto tk) {
  const auto ex = al_get(ex_m, p);
  if ((!al_is_null(ex)) && ((b > int64_t{0}) || (al_tail(ex) < cur_i))) {
    return al_list(al_head(ex), hoist_m, tk);
  } else if (al_has(hoist_m, p)) {
    return al_list(al_nth(int64_t{1}, al_get(hoist_m, p)), hoist_m, tk);
  } else {
    const auto hv = xa_air_opt_loop_fresh_blk("_r11cb_", "", al_len(tk), vt, tk);
    const auto tk1 = al_put(tk, hv, true);
    const auto hs = xa_air_opt_loop_fresh_blk("_r11cs_", "", al_len(tk1), vt, tk1);
    const auto tk2 = al_put(tk1, hs, true);
    return al_list(hs, al_put(hoist_m, p, al_list(hv, hs)), tk2);
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, int64_t pe0, auto sh3_m, auto vb_m, auto ex_m, auto hoist_m, auto vt, auto tk, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      hoist_m,
      tk,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (!((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_truthy(xa_air_r11uc_cmp_op_p(op)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")))) {
      return xa_air_r11uc_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        pe0,
        sh3_m,
        vb_m,
        ex_m,
        hoist_m,
        vt,
        tk,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto hoist_ok = ((b > int64_t{0}) || (i >= pe0));
      if (al_has(sh3_m, v0) && al_has(sh3_m, v1)) {
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_list(
            al_list(al_sym("var"), al_get(sh3_m, v0)),
            al_list(al_sym("var"), al_get(sh3_m, v1))
          ),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r11uc_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          pe0,
          sh3_m,
          vb_m,
          ex_m,
          hoist_m,
          vt,
          tk,
          al_cons(ni, acc),
          true
        );
      } else if (al_truthy(hoist_ok) && al_has(sh3_m, v0) && al_has(vb_m, v1)) {
        const auto sr = xa_air_r11uc_get_s3(
          al_narrow<std::string>(al_get(vb_m, v1)),
          b,
          i,
          ex_m,
          hoist_m,
          vt,
          tk
        );
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_list(
            al_list(al_sym("var"), al_get(sh3_m, v0)),
            al_list(al_sym("var"), al_nth(int64_t{0}, sr))
          ),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r11uc_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          pe0,
          sh3_m,
          vb_m,
          ex_m,
          al_nth(int64_t{1}, sr),
          vt,
          al_nth(int64_t{2}, sr),
          al_cons(ni, acc),
          true
        );
      } else if (al_truthy(hoist_ok) && al_has(vb_m, v0) && al_has(sh3_m, v1)) {
        const auto sr = xa_air_r11uc_get_s3(
          al_narrow<std::string>(al_get(vb_m, v0)),
          b,
          i,
          ex_m,
          hoist_m,
          vt,
          tk
        );
        const auto ni = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_list(
            al_list(al_sym("var"), al_nth(int64_t{0}, sr)),
            al_list(al_sym("var"), al_get(sh3_m, v1))
          ),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_r11uc_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          pe0,
          sh3_m,
          vb_m,
          ex_m,
          al_nth(int64_t{1}, sr),
          vt,
          al_nth(int64_t{2}, sr),
          al_cons(ni, acc),
          true
        );
      } else {
        return xa_air_r11uc_rw_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          pe0,
          sh3_m,
          vb_m,
          ex_m,
          hoist_m,
          vt,
          tk,
          al_cons(ins, acc),
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t pe0, auto sh3_m, auto vb_m, auto ex_m, auto hoist_m, auto vt, auto tk, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }),
      hoist_m,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r11uc_rw_iv(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      pe0,
      sh3_m,
      vb_m,
      ex_m,
      hoist_m,
      vt,
      tk,
      nullptr,
      nullptr
    );
    if (al_truthy(al_nth(int64_t{3}, r))) {
      return xa_air_r11uc_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        pe0,
        sh3_m,
        vb_m,
        ex_m,
        al_nth(int64_t{1}, r),
        vt,
        al_nth(int64_t{2}, r),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r11uc_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        pe0,
        sh3_m,
        vb_m,
        ex_m,
        al_nth(int64_t{1}, r),
        vt,
        al_nth(int64_t{2}, r),
        al_cons(blk, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_hoist_is(auto ks, auto hoist_m, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto pnm = al_head(ks);
    const auto pr = al_get(hoist_m, pnm);
    const auto hv = al_nth(int64_t{0}, pr);
    const auto hs = al_nth(int64_t{1}, pr);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(hv, "i64")),
      "l.val.bits",
      al_list(al_list(al_sym("var"), pnm)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(hs, "i64")),
      "l.sar",
      al_list(al_list(al_sym("var"), hv), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_r11uc_hoist_is(al_tail(ks), hoist_m, al_cons(i2, al_cons(i1, acc)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r11uc_prefix_end(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "h.refine") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) {
      return xa_air_r11uc_prefix_end(iv, al_fx_add(i, int64_t{1}), n);
    } else {
      return i;
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r11_untag_cmp_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
        const auto b0 = al_at_c<0>(blks);
        const auto b0nm = al_str(xa_air_blk_name(b0));
        const auto b0_np = ([&]() -> AlVal {
          const auto c = al_get(pc, int64_t{0});
          if (al_is_null(c)) {
            return int64_t{0};
          } else {
            return c;
          }
        }() <= int64_t{2});
        const auto inv_m = [&]() -> AlVal {
          if (al_truthy(b0_np)) {
            return xa_air_r11uc_inv_fix_ps(
              xa_air_blk_params(b0),
              int64_t{0},
              blks,
              nb,
              b0nm,
              true,
              AlMap{}
            );
          } else {
            return AlMap{};
          }
        }();
        const auto sw_m = al_nth(int64_t{0}, xa_air_r5ua_scan_rpo(rpo, blks, vt, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto sr = xa_air_r11uc_scan_blks(blks, int64_t{0}, nb, vt, sw_m, inv_m, AlMap{}, AlMap{});
        const auto sh3_m = al_head(sr);
        const auto vb_m = al_tail(sr);
        if (al_len(sh3_m) == int64_t{0}) {
          return fn;
        } else {
          const auto iv0 = xa_air_blk_insts(b0);
          const auto pe0 = xa_air_r11uc_prefix_end(iv0, int64_t{0}, al_len(iv0));
          const auto ex_m = xa_air_r11uc_b0_exist(iv0, int64_t{0}, al_len(iv0), inv_m, AlMap{}, AlMap{});
          const auto rr = xa_air_r11uc_rw_blks(
            blks,
            int64_t{0},
            nb,
            pe0,
            sh3_m,
            vb_m,
            ex_m,
            AlMap{},
            vt,
            AlMap{},
            nullptr,
            nullptr
          );
          if (!(al_truthy(al_nth(int64_t{2}, rr)))) {
            return fn;
          } else {
            const auto b1 = al_nth(int64_t{0}, rr);
            const auto hm = al_nth(int64_t{1}, rr);
            const auto b2 = [&]() -> AlVal {
              if (al_len(hm) == int64_t{0}) {
                return b1;
              } else {
                const auto nb0 = al_at_c<0>(b1);
                const auto niv0 = xa_air_blk_insts(nb0);
                const auto pe = xa_air_r11uc_prefix_end(niv0, int64_t{0}, al_len(niv0));
                const auto his = xa_air_r11uc_hoist_is(al_map_keys(hm), hm, nullptr);
                const auto fiv = xa_air_list_to_vec(
                  xa_append_fast(
                    al_reverse(xa_air_opt_gvn_prefix(niv0, int64_t{0}, pe, nullptr)),
                    xa_append_fast(his, al_reverse(xa_air_opt_gvn_prefix(niv0, pe, al_len(niv0), nullptr)))
                  )
                );
                return xa_air_r2_apply_edits(
                  b1,
                  int64_t{0},
                  nb,
                  al_put(AlMap{}, int64_t{0}, xa_air_mk_blk(
                    int64_t{0},
                    b0nm,
                    xa_air_blk_params(nb0),
                    fiv,
                    xa_air_blk_term(nb0),
                    xa_air_blk_attrs(nb0)
                  )),
                  nullptr
                );
              }
            }();
            return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2));
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_i32_op_p(auto op, auto i32_m) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return al_has(i32_m, xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(op);
    return al_and(
      xa_air_s3_fixnum_p(v),
      [&]() -> AlVal {
        return ((v >= int64_t{-2147483648}) && (v <= int64_t{2147483647}));
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_x8_op_p(auto op, auto x8_m) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return al_has(x8_m, xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(op);
    return al_and(
      xa_air_s3_fixnum_p(v),
      [&]() -> AlVal {
        return (((v & int64_t{7}) == int64_t{0}) &&
          (v >= int64_t{-17179869184LL}) &&
          (v <= int64_t{17179869176LL}));
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_i32f_param_p(auto p) {
  return al_and(
    al_equal(al_str(xa_air_v_param_type(p)), "val"),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(p) >= int64_t{3}),
        [&]() -> AlVal {
          return xa_air_r11ss_i32f_fs(al_nth(int64_t{2}, p), nullptr, nullptr);
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r11ss_i32f_fs(auto fs, auto hf, auto hr) {
  if (al_is_null(fs)) {
    return al_and(hf, [&]() -> AlVal { return hr; });
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return xa_air_r11ss_i32f_fs(al_tail(fs), true, hr);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    (xa_list_len(al_head(fs)) == int64_t{3}) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{1}, al_head(fs)))) &&
    al_truthy(xa_air_s3_fixnum_p(al_nth(int64_t{2}, al_head(fs)))) &&
    (al_nth(int64_t{1}, al_head(fs)) >= int64_t{-2147483648}) &&
    (al_nth(int64_t{2}, al_head(fs)) <= int64_t{2147483647})) {
    return xa_air_r11ss_i32f_fs(al_tail(fs), hf, true);
  } else {
    return xa_air_r11ss_i32f_fs(al_tail(fs), hf, hr);
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_collect_i32f(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r11ss_collect_i32f(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r11ss_ci32f_ps(xa_air_blk_params(al_vec_ref(blks, b)), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_ci32f_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    return xa_air_r11ss_ci32f_ps(
      al_tail(ps),
      al_if(al_truthy(xa_air_r11ss_i32f_param_p(p)), [&]() { return al_put(m, xa_air_v_param_name(p), true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto i32f_m, auto i32_m, auto x8_m, auto chg) {
  if (i >= n) {
    return al_list(i32_m, x8_m, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if (al_is_null(d) ||
      (!(al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64")))) {
      return xa_air_r11ss_scan_iv(iv, al_fx_add(i, int64_t{1}), n, vt, i32f_m, i32_m, x8_m, chg);
    } else if ((!(al_has(i32_m, d))) &&
      al_equal(op, "l.sext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_truthy([&]() -> AlVal {
        const auto sty = al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt));
        return (al_equal(sty, "i32") || al_equal(sty, "i16") || al_equal(sty, "i8") || al_equal(sty, "b1"));
      }())) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        al_put(i32_m, d, true),
        x8_m,
        true
      );
    } else if ((!(al_has(i32_m, d))) &&
      al_equal(op, "l.zext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_truthy([&]() -> AlVal {
        const auto sty = al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt));
        return (al_equal(sty, "i16") || al_equal(sty, "i8") || al_equal(sty, "b1"));
      }())) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        al_put(i32_m, d, true),
        x8_m,
        true
      );
    } else if ((!(al_has(i32_m, d))) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_truthy(xa_air_r11ss_i32_op_p(al_nth(int64_t{1}, as), i32_m)) &&
      al_truthy(xa_air_r11ss_i32_op_p(al_nth(int64_t{2}, as), i32_m))) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        al_put(i32_m, d, true),
        x8_m,
        true
      );
    } else if ((!(al_has(i32_m, d))) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(x8_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        al_put(i32_m, d, true),
        x8_m,
        true
      );
    } else if ((!(al_has(x8_m, d))) &&
      al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_has(i32f_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        i32_m,
        al_put(x8_m, d, true),
        true
      );
    } else if ((!(al_has(x8_m, d))) &&
      al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(i32_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r11ss_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        i32f_m,
        i32_m,
        al_put(x8_m, d, true),
        true
      );
    } else {
      return xa_air_r11ss_scan_iv(iv, al_fx_add(i, int64_t{1}), n, vt, i32f_m, i32_m, x8_m, chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto i32f_m, auto i32_m, auto x8_m, auto chg) {
  if (b >= nb) {
    return al_list(i32_m, x8_m, chg);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r11ss_scan_iv(iv, int64_t{0}, al_len(iv), vt, i32f_m, i32_m, x8_m, chg);
    return xa_air_r11ss_scan_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      i32f_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_edges_ok(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string tnm, int64_t pi, std::string pn, auto m, auto is_x8, auto seen) {
  if (al_eq(seen, al_sym("bad"))) {
    return al_sym("bad");
  } else if (b >= nb) {
    return seen;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r11ss_edges_ok(blks, al_fx_add(b, int64_t{1}), nb, tnm, pi, pn, m, is_x8, seen);
    } else {
      const auto r = xa_air_r11ss_ops_ok(xa_air_term_args(tm), tnm, pi, pn, m, is_x8, seen);
      return xa_air_r11ss_edges_ok(blks, al_fx_add(b, int64_t{1}), nb, tnm, pi, pn, m, is_x8, r);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_ops_ok(auto ops, std::string tnm, int64_t pi, std::string pn, auto m, auto is_x8, auto seen) {
  if (al_eq(seen, al_sym("bad")) || al_is_null(ops)) {
    return seen;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), tnm)) {
      const auto as = xa_air_v_op_arg2(o);
      if (pi >= xa_list_len(as)) {
        return al_sym("bad");
      } else {
        const auto a = al_nth(pi, as);
        if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn)) {
          return xa_air_r11ss_ops_ok(al_tail(ops), tnm, pi, pn, m, is_x8, seen);
        } else if (al_truthy(al_if(al_truthy(is_x8), [&]() { return xa_air_r11ss_x8_op_p(a, m); }, [&]() { return xa_air_r11ss_i32_op_p(a, m); }))) {
          return xa_air_r11ss_ops_ok(al_tail(ops), tnm, pi, pn, m, is_x8, true);
        } else {
          return al_sym("bad");
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r11ss_ops_ok(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        tnm,
        pi,
        pn,
        m,
        is_x8,
        seen
      );
    } else {
      return xa_air_r11ss_ops_ok(al_tail(ops), tnm, pi, pn, m, is_x8, seen);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_scan_ps(auto ps, int64_t pi, std::vector<AlVal> blks, int64_t nb, std::string tnm, auto i32_m, auto x8_m, auto chg) {
  if (al_is_null(ps)) {
    return al_list(i32_m, x8_m, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    if (!(al_equal(al_str(xa_air_v_param_type(p)), "i64"))) {
      return xa_air_r11ss_scan_ps(
        al_tail(ps),
        al_fx_add(pi, int64_t{1}),
        blks,
        nb,
        tnm,
        i32_m,
        x8_m,
        chg
      );
    } else {
      const auto ok32 = ((!(al_has(i32_m, pn))) &&
        al_eq(xa_air_r11ss_edges_ok(blks, int64_t{0}, nb, tnm, pi, pn, i32_m, nullptr, nullptr), true));
      const auto okx8 = ((!(al_has(x8_m, pn))) &&
        al_eq(xa_air_r11ss_edges_ok(blks, int64_t{0}, nb, tnm, pi, pn, x8_m, true, nullptr), true));
      return xa_air_r11ss_scan_ps(
        al_tail(ps),
        al_fx_add(pi, int64_t{1}),
        blks,
        nb,
        tnm,
        al_if(al_truthy(ok32), [&]() { return al_put(i32_m, pn, true); }, [&]() { return i32_m; }),
        al_if(al_truthy(okx8), [&]() { return al_put(x8_m, pn, true); }, [&]() { return x8_m; }),
        al_or(chg, [&]() -> AlVal { return al_or(ok32, [&]() -> AlVal { return okx8; }); })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_scan_pblks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto it, auto i32_m, auto x8_m, auto chg) {
  if (b >= nb) {
    return al_list(i32_m, x8_m, chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) || al_has(it, bnm)) {
      return xa_air_r11ss_scan_pblks(blks, al_fx_add(b, int64_t{1}), nb, it, i32_m, x8_m, chg);
    } else {
      const auto r = xa_air_r11ss_scan_ps(
        xa_air_blk_params(blk),
        int64_t{0},
        blks,
        nb,
        bnm,
        i32_m,
        x8_m,
        chg
      );
      return xa_air_r11ss_scan_pblks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        it,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_fix(std::vector<AlVal> blks, int64_t nb, auto it, auto vt, auto i32f_m, auto i32_m, auto x8_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return al_cons(i32_m, x8_m);
  } else {
    const auto r1 = xa_air_r11ss_scan_blks(blks, int64_t{0}, nb, vt, i32f_m, i32_m, x8_m, nullptr);
    const auto r2 = xa_air_r11ss_scan_pblks(
      blks,
      int64_t{1},
      nb,
      it,
      al_nth(int64_t{0}, r1),
      al_nth(int64_t{1}, r1),
      al_nth(int64_t{2}, r1)
    );
    if (al_truthy(al_nth(int64_t{2}, r2))) {
      return xa_air_r11ss_fix(
        blks,
        nb,
        it,
        vt,
        i32f_m,
        al_nth(int64_t{0}, r2),
        al_nth(int64_t{1}, r2),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return al_cons(al_nth(int64_t{0}, r2), al_nth(int64_t{1}, r2));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_collect_maps(std::vector<AlVal> blks, int64_t b, int64_t nb, auto i32_m, auto m8, auto tr_m, auto sr_m) {
  if (b >= nb) {
    return al_cons(tr_m, sr_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r11ss_cm_iv(iv, int64_t{0}, al_len(iv), i32_m, m8, tr_m, sr_m);
    return xa_air_r11ss_collect_maps(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      i32_m,
      m8,
      al_head(r),
      al_tail(r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_cm_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto i32_m, auto m8, auto tr_m, auto sr_m) {
  if (i >= n) {
    return al_cons(tr_m, sr_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.trunc") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(i32_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
      return xa_air_r11ss_cm_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        i32_m,
        m8,
        al_put(tr_m, d, xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
        sr_m
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(m8, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r11ss_cm_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        i32_m,
        m8,
        tr_m,
        al_put(sr_m, d, xa_air_v_op_arg1(al_nth(int64_t{0}, as)))
      );
    } else {
      return xa_air_r11ss_cm_iv(iv, al_fx_add(i, int64_t{1}), n, i32_m, m8, tr_m, sr_m);
    }
  }
}

/// Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
/// so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
// local
[[nodiscard]] AlVal xa_air_r11ss_find_iv(auto fn, std::vector<AlVal> blks, std::vector<AlVal> iv, int64_t i, int64_t n, auto tr_m, auto sr_m, auto sub_m) {
  if (i >= n) {
    return sub_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto rep = [&]() -> AlVal {
      if ((!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_equal(op, "l.sext") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_has(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return al_get(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      } else if ((!al_is_null(d)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        al_equal(op, "l.shl") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_has(sr_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
        return al_get(sr_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      } else {
        return nullptr;
      }
    }();
    return xa_air_r11ss_find_iv(
      fn,
      blks,
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      tr_m,
      sr_m,
      al_if(((!al_is_null(rep)) && (!(al_equal(rep, d)))), [&]() { return al_put(sub_m, d, rep); }, [&]() { return sub_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_find_blks(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto tr_m, auto sr_m, auto sub_m) {
  if (b >= nb) {
    return sub_m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r11ss_find_blks(
      fn,
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      tr_m,
      sr_m,
      xa_air_r11ss_find_iv(fn, blks, iv, int64_t{0}, al_len(iv), tr_m, sr_m, sub_m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_chase(auto v, auto raw_m, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_has(raw_m, v)) {
    return xa_air_r11ss_chase(al_get(raw_m, v), raw_m, al_fx_sub(fuel, int64_t{1}));
  } else {
    return v;
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_resolve(auto ks, auto raw_m, auto out_m) {
  if (al_is_null(ks)) {
    return out_m;
  } else {
    const auto d = al_head(ks);
    const auto fin = xa_air_r11ss_chase(al_get(raw_m, d), raw_m, int64_t{32});
    return xa_air_r11ss_resolve(
      al_tail(ks),
      raw_m,
      al_if(((!al_is_null(fin)) && (!(al_equal(fin, d)))), [&]() { return al_put(out_m, d, al_list(al_sym("var"), fin)); }, [&]() { return out_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_drop_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto drop_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_has(drop_m, d)) {
      return xa_air_r11ss_drop_iv(iv, al_fx_add(i, int64_t{1}), n, drop_m, acc, true);
    } else {
      return xa_air_r11ss_drop_iv(iv, al_fx_add(i, int64_t{1}), n, drop_m, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_drop_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto drop_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r11ss_drop_iv(iv, int64_t{0}, al_len(iv), drop_m, nullptr, nullptr);
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r11ss_drop_blks(blks, al_fx_add(b, int64_t{1}), nb, drop_m, al_cons(nbk, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r11ss_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto i32f_m = xa_air_r11ss_collect_i32f(blks, int64_t{0}, nb, AlMap{});
      const auto fx = xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, AlMap{}, AlMap{}, int64_t{4});
      const auto m8 = xa_air_r6_r3lp_collect_m8(blks, nb, nullptr, vt);
      const auto cm = xa_air_r11ss_collect_maps(blks, int64_t{0}, nb, al_head(fx), m8, AlMap{}, AlMap{});
      if ((al_len(al_head(cm)) == int64_t{0}) && (al_len(al_tail(cm)) == int64_t{0})) {
        return fn;
      } else {
        const auto raw_m = xa_air_r11ss_find_blks(fn, blks, int64_t{0}, nb, al_head(cm), al_tail(cm), AlMap{});
        const auto sub_m = al_if((al_len(raw_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_r11ss_resolve(al_map_keys(raw_m), raw_m, AlMap{}); });
        if (al_len(sub_m) == int64_t{0}) {
          return fn;
        } else {
          const auto b0 = xa_air_r11ss_drop_blks(blks, int64_t{0}, nb, sub_m, nullptr);
          const auto b1 = xa_air_r5_sub_blks(b0, int64_t{0}, nb, sub_m, nullptr);
          const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b1)));
          return xa_air_r11ss_rounds(f1, al_fx_sub(rem, int64_t{1}));
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r11_i32_sext_shl_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r11ss_rounds(fn, int64_t{3});
  }
}

/// Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`.
// local
[[nodiscard]] AlVal xa_air_r12fs_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto shl_m, auto vm) {
  if (i >= n) {
    return vm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "h.const") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(as)))) &&
      (xa_air_v_op_arg1(al_head(as)) >= int64_t{-2147483648}) &&
      (xa_air_v_op_arg1(al_head(as)) <= int64_t{2147483647})) {
      return xa_air_r12fs_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_m,
        al_put(vm, d, al_list(al_sym("imm-i"), xa_air_v_op_arg1(al_head(as))))
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.fix.word") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) &&
      al_has(shl_m, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r12fs_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_m,
        al_put(vm, d, al_list(al_sym("var"), al_get(shl_m, xa_air_v_op_arg1(al_head(as)))))
      );
    } else {
      return xa_air_r12fs_scan_iv(iv, al_fx_add(i, int64_t{1}), n, shl_m, vm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12fs_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto shl_m, auto vm) {
  if (b >= nb) {
    return vm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r12fs_scan_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      shl_m,
      xa_air_r12fs_scan_iv(iv, int64_t{0}, al_len(iv), shl_m, vm)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r12fs_facts_ok_p(auto fs) {
  return (al_is_null(fs) ||
    (al_is_pair(fs) && al_is_null(al_tail(fs)) && al_equal(al_str(al_head(fs)), "fix")));
}

// local
[[nodiscard]] AlVal xa_air_r12fs_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vm, auto vt, auto tk, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      tk,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "val") &&
      al_truthy(xa_air_r12fs_facts_ok_p(xa_air_inst_facts(ins))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(vm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_has(vm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) {
      const auto u0 = al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      const auto u1 = al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
      const auto du = xa_air_opt_loop_fresh_blk("_r12fs_u_", "", al_len(tk), vt, tk);
      const auto tk1 = al_put(tk, du, true);
      const auto ds = xa_air_opt_loop_fresh_blk("_r12fs_s_", "", al_len(tk1), vt, tk1);
      const auto tk2 = al_put(tk1, ds, true);
      const auto i_sel = xa_air_mk_inst(
        al_list(al_list(du, "i64")),
        "l.select",
        al_list(al_nth(int64_t{0}, as), u0, u1),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      const auto i_shl = xa_air_mk_inst(
        al_list(al_list(ds, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), du), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      const auto i_fw = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.fix.word",
        al_list(al_list(al_sym("var"), ds)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        al_list(al_list("tag0", true))
      );
      return xa_air_r12fs_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vm,
        vt,
        tk2,
        al_cons(i_fw, al_cons(i_shl, al_cons(i_sel, acc))),
        true
      );
    } else {
      return xa_air_r12fs_rw_iv(iv, al_fx_add(i, int64_t{1}), n, vm, vt, tk, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12fs_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vm, auto vt, auto tk, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r12fs_rw_iv(iv, int64_t{0}, al_len(iv), vm, vt, tk, nullptr, nullptr);
    if (al_truthy(al_nth(int64_t{2}, r))) {
      return xa_air_r12fs_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        vm,
        vt,
        al_nth(int64_t{1}, r),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), acc),
        true
      );
    } else {
      return xa_air_r12fs_rw_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        vm,
        vt,
        al_nth(int64_t{1}, r),
        al_cons(blk, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12fs_rounds(auto fn, int64_t rem, auto chg) {
  if (rem <= int64_t{0}) {
    return al_cons(fn, chg);
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{1}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return al_cons(fn, chg);
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto i32f_m = xa_air_r11ss_collect_i32f(blks, int64_t{0}, nb, AlMap{});
      const auto i32_m = al_head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, AlMap{}, AlMap{}, int64_t{4}));
      const auto shl_m = xa_air_r10fm_scan_shl_blks(
        blks,
        int64_t{0},
        nb,
        xa_air_r12fs_i32_to_sw(al_map_keys(i32_m), AlMap{}),
        AlMap{}
      );
      const auto vm = xa_air_r12fs_scan_blks(blks, int64_t{0}, nb, shl_m, AlMap{});
      if (al_len(vm) == int64_t{0}) {
        return al_cons(fn, chg);
      } else {
        const auto rr = xa_air_r12fs_rw_blks(blks, int64_t{0}, nb, vm, vt, AlMap{}, nullptr, nullptr);
        if (!al_truthy(al_tail(rr))) {
          return al_cons(fn, chg);
        } else {
          const auto f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(rr))));
          return xa_air_r12fs_rounds(f1, al_fx_sub(rem, int64_t{1}), true);
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12fs_i32_to_sw(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_r12fs_i32_to_sw(al_tail(ks), al_put(m, al_head(ks), int64_t{32}));
  }
}

[[nodiscard]] AlVal xa_air_opt_r12_unbox_fix_sel_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return al_head(xa_air_r12fs_rounds(fn, int64_t{4}, nullptr));
  }
}

/// Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`!
// local
[[nodiscard]] AlVal xa_air_r12nm_scan_c_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto cm) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) && al_equal(op, "h.const") && (xa_list_len(as) == int64_t{1})) {
      const auto a = al_head(as);
      const auto tg = xa_air_v_op_tag(a);
      if (al_eq(tg, al_sym("imm-nil"))) {
        return xa_air_r12nm_scan_c_iv(iv, al_fx_add(i, int64_t{1}), n, al_put(cm, d, int64_t{0}));
      } else if (al_eq(tg, al_sym("imm-t")) || al_eq(tg, al_sym("imm-i"))) {
        return xa_air_r12nm_scan_c_iv(iv, al_fx_add(i, int64_t{1}), n, al_put(cm, d, int64_t{1}));
      } else {
        return xa_air_r12nm_scan_c_iv(iv, al_fx_add(i, int64_t{1}), n, cm);
      }
    } else {
      return xa_air_r12nm_scan_c_iv(iv, al_fx_add(i, int64_t{1}), n, cm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_scan_c_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto cm) {
  if (b >= nb) {
    return cm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r12nm_scan_c_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r12nm_scan_c_iv(iv, int64_t{0}, al_len(iv), cm)
    );
  }
}

/// Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`!
// local
[[nodiscard]] AlVal xa_air_r12nm_scan_s_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto cm, auto sm) {
  if (i >= n) {
    return sm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_has(cm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) {
      return xa_air_r12nm_scan_s_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        cm,
        al_put(sm, d, al_list(
          al_nth(int64_t{0}, as),
          al_get(cm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
          al_get(cm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))
        ))
      );
    } else {
      return xa_air_r12nm_scan_s_iv(iv, al_fx_add(i, int64_t{1}), n, cm, sm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_scan_s_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto cm, auto sm) {
  if (b >= nb) {
    return sm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r12nm_scan_s_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      cm,
      xa_air_r12nm_scan_s_iv(iv, int64_t{0}, al_len(iv), cm, sm)
    );
  }
}

/// Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`.
// local
[[nodiscard]] AlVal xa_air_r12nm_find_vb(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string pnm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_r12nm_fvb_iv(iv, int64_t{0}, al_len(iv), pnm);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xa_air_r12nm_find_vb(blks, al_fx_add(b, int64_t{1}), nb, pnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_fvb_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string pnm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), pnm)) {
      return d;
    } else {
      return xa_air_r12nm_fvb_iv(iv, al_fx_add(i, int64_t{1}), n, pnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_has_eq7_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, std::string vb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    if (al_truthy(xa_air_r12nm_heq7_iv(iv, int64_t{0}, al_len(iv), vb))) {
      return true;
    } else {
      return xa_air_r12nm_has_eq7_blks(blks, al_fx_add(b, int64_t{1}), nb, vb);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_heq7_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string vb) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7})) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vb) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), int64_t{7})))) {
      return true;
    } else {
      return xa_air_r12nm_heq7_iv(iv, al_fx_add(i, int64_t{1}), n, vb);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_check_ref(auto ref, std::string mnm, int64_t pidx, auto cm, auto sm, int64_t cnt) {
  if (!(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm))) {
    return cnt;
  } else {
    const auto as = xa_air_v_op_arg2(ref);
    if (pidx >= xa_list_len(as)) {
      return int64_t{-1};
    } else {
      const auto a = al_nth(pidx, as);
      if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
        (al_has(cm, xa_air_v_op_arg1(a)) || al_has(sm, xa_air_v_op_arg1(a)))) {
        return al_fx_add(cnt, int64_t{1});
      } else {
        return int64_t{-1};
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_check_edges(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mb, std::string mnm, int64_t pidx, auto cm, auto sm, int64_t cnt) {
  if (cnt < int64_t{0}) {
    return int64_t{-1};
  } else if (b >= nb) {
    return cnt;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    if (al_is_null(tm)) {
      return xa_air_r12nm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, cm, sm, cnt);
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
        const auto r0 = al_nth(int64_t{0}, tas);
        const auto h = (al_eq(xa_air_v_op_tag(r0), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r0)), mnm));
        if (al_truthy(h) && (b == mb)) {
          return int64_t{-1};
        } else {
          return xa_air_r12nm_check_edges(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            mb,
            mnm,
            pidx,
            cm,
            sm,
            xa_air_r12nm_check_ref(r0, mnm, pidx, cm, sm, cnt)
          );
        }
      } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
        const auto r1 = al_nth(int64_t{1}, tas);
        const auto r2 = al_nth(int64_t{2}, tas);
        const auto h1 = (al_eq(xa_air_v_op_tag(r1), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r1)), mnm));
        const auto h2 = (al_eq(xa_air_v_op_tag(r2), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(r2)), mnm));
        if ((al_truthy(h1) || al_truthy(h2)) && (b == mb)) {
          return int64_t{-1};
        } else {
          const auto c1 = xa_air_r12nm_check_ref(r1, mnm, pidx, cm, sm, cnt);
          const auto c2 = al_if((c1 < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r12nm_check_ref(r2, mnm, pidx, cm, sm, c1); });
          return xa_air_r12nm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, cm, sm, c2);
        }
      } else {
        if (al_truthy(xa_air_r9um_refs_blk_p(tas, mnm))) {
          return int64_t{-1};
        } else {
          return xa_air_r12nm_check_edges(blks, al_fx_add(b, int64_t{1}), nb, mb, mnm, pidx, cm, sm, cnt);
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_find_ps(auto fn, std::vector<AlVal> blks, int64_t nb, int64_t mb, std::string mnm, auto ps, int64_t pidx, auto uc_m, auto cm, auto sm) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    if (al_equal(al_str(xa_air_v_param_type(p)), "val") &&
      al_is_null(xa_air_v_param_facts(p)) &&
      al_equal(al_get(uc_m, pnm), int64_t{1}) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, pnm, true))) &&
      (xa_air_r12nm_check_edges(blks, int64_t{0}, nb, mb, mnm, pidx, cm, sm, int64_t{0}) >= int64_t{2})) {
      const auto vb = xa_air_r12nm_find_vb(blks, int64_t{0}, nb, pnm);
      if ((!al_is_null(vb)) &&
        al_equal(al_get(uc_m, vb), int64_t{1}) &&
        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, vb, true))) &&
        al_truthy(xa_air_r12nm_has_eq7_blks(blks, int64_t{0}, nb, vb))) {
        return al_list(mb, mnm, pidx, pnm, vb);
      } else {
        return xa_air_r12nm_find_ps(
          fn,
          blks,
          nb,
          mb,
          mnm,
          al_tail(ps),
          al_fx_add(pidx, int64_t{1}),
          uc_m,
          cm,
          sm
        );
      }
    } else {
      return xa_air_r12nm_find_ps(
        fn,
        blks,
        nb,
        mb,
        mnm,
        al_tail(ps),
        al_fx_add(pidx, int64_t{1}),
        uc_m,
        cm,
        sm
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto pc, auto it, auto uc_m, auto cm, auto sm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto at = xa_air_blk_attrs(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto k = [&]() -> AlVal {
      const auto c = al_get(pc, b);
      if (al_is_null(c)) {
        return int64_t{0};
      } else {
        return c;
      }
    }();
    if (al_is_null(ps) ||
      (k < int64_t{2}) ||
      al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(it, bnm)) {
      return xa_air_r12nm_find(fn, blks, al_fx_add(b, int64_t{1}), nb, pc, it, uc_m, cm, sm);
    } else {
      const auto hit = xa_air_r12nm_find_ps(fn, blks, nb, b, bnm, ps, int64_t{0}, uc_m, cm, sm);
      if (!al_is_null(hit)) {
        return hit;
      } else {
        return xa_air_r12nm_find(fn, blks, al_fx_add(b, int64_t{1}), nb, pc, it, uc_m, cm, sm);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_rw_ref(auto ref, std::string mnm, int64_t pidx, auto cm, auto sm, auto vt, auto tk) {
  if (!(al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(ref)), mnm))) {
    return al_list(ref, nullptr, tk);
  } else {
    const auto as = xa_air_v_op_arg2(ref);
    const auto v = xa_air_v_op_arg1(al_nth(pidx, as));
    if (al_has(cm, v)) {
      return al_list(
        al_list(
          al_sym("blk-ref"),
          xa_air_v_op_arg1(ref),
          xa_air_r9um_set_nth(
            as,
            pidx,
            al_list(al_sym("imm-i"), al_get(cm, v)),
            int64_t{0},
            nullptr
          )
        ),
        nullptr,
        tk
      );
    } else {
      const auto sp = al_get(sm, v);
      const auto dn = xa_air_opt_loop_fresh_blk("_r12nm_s_", "", al_len(tk), vt, tk);
      const auto si = xa_air_mk_inst(
        al_list(al_list(dn, "i64")),
        "l.select",
        al_list(
          al_nth(int64_t{0}, sp),
          al_list(al_sym("imm-i"), al_nth(int64_t{1}, sp)),
          al_list(al_sym("imm-i"), al_nth(int64_t{2}, sp))
        ),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(
        al_list(
          al_sym("blk-ref"),
          xa_air_v_op_arg1(ref),
          xa_air_r9um_set_nth(as, pidx, al_list(al_sym("var"), dn), int64_t{0}, nullptr)
        ),
        al_list(si),
        al_put(tk, dn, true)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, std::string vb, std::string pn, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) && al_equal(d, vb)) {
      return xa_air_r12nm_rw_iv(iv, al_fx_add(i, int64_t{1}), n, vb, pn, acc);
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vb) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{7})) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vb) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), int64_t{7})))) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        op,
        al_list(al_list(al_sym("var"), pn), al_list(al_sym("imm-i"), int64_t{0})),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r12nm_rw_iv(iv, al_fx_add(i, int64_t{1}), n, vb, pn, al_cons(ni, acc));
    } else {
      return xa_air_r12nm_rw_iv(iv, al_fx_add(i, int64_t{1}), n, vb, pn, al_cons(ins, acc));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mb, std::string mnm, int64_t pidx, std::string vb, std::string pn, auto cm, auto sm, auto vt, auto tk, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv1 = xa_air_r12nm_rw_iv(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vb,
      pn,
      nullptr
    );
    const auto nps = [&]() -> AlVal {
      if (b == mb) {
        return xa_air_r9um_set_nth(
          xa_air_blk_params(blk),
          pidx,
          al_list(pn, "i64"),
          int64_t{0},
          nullptr
        );
      } else {
        return xa_air_blk_params(blk);
      }
    }();
    const auto tm0 = xa_air_blk_term(blk);
    const auto er = [&]() -> AlVal {
      if (al_is_null(tm0)) {
        return al_list(tm0, nullptr, tk);
      } else {
        const auto top = al_str(xa_air_term_op(tm0));
        const auto tas = xa_air_term_args(tm0);
        if (al_equal(top, "jump") && (xa_list_len(tas) == int64_t{1})) {
          const auto r0 = xa_air_r12nm_rw_ref(al_nth(int64_t{0}, tas), mnm, pidx, cm, sm, vt, tk);
          return al_list(
            xa_air_mk_term(
              top,
              al_list(al_nth(int64_t{0}, r0)),
              xa_air_term_src(tm0),
              xa_air_term_attrs(tm0)
            ),
            al_nth(int64_t{1}, r0),
            al_nth(int64_t{2}, r0)
          );
        } else if (al_equal(top, "br") && (xa_list_len(tas) == int64_t{3})) {
          const auto r1 = xa_air_r12nm_rw_ref(al_nth(int64_t{1}, tas), mnm, pidx, cm, sm, vt, tk);
          const auto r2 = xa_air_r12nm_rw_ref(
            al_nth(int64_t{2}, tas),
            mnm,
            pidx,
            cm,
            sm,
            vt,
            al_nth(int64_t{2}, r1)
          );
          return al_list(
            xa_air_mk_term(
              top,
              al_list(al_nth(int64_t{0}, tas), al_nth(int64_t{0}, r1), al_nth(int64_t{0}, r2)),
              xa_air_term_src(tm0),
              xa_air_term_attrs(tm0)
            ),
            xa_append_fast(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r2)),
            al_nth(int64_t{2}, r2)
          );
        } else {
          return al_list(tm0, nullptr, tk);
        }
      }
    }();
    const auto iv2 = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{1}, er))) {
        return iv1;
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(iv1, int64_t{0}, al_len(iv1), nullptr)),
            al_nth(int64_t{1}, er)
          )
        );
      }
    }();
    return xa_air_r12nm_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      mb,
      mnm,
      pidx,
      vb,
      pn,
      cm,
      sm,
      vt,
      al_nth(int64_t{2}, er),
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        nps,
        iv2,
        al_nth(int64_t{0}, er),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`!
// local
[[nodiscard]] AlVal xa_air_r12nm_fold_sel_iv(auto fn, std::vector<AlVal> blks, std::vector<AlVal> iv, int64_t i, int64_t n, std::string pn, auto eq0_m, auto ne0_m, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      eq0_m,
      ne0_m,
      sub_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    if ((!al_is_null(d)) &&
      al_equal(op, "l.eq") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pn) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
      return xa_air_r12nm_fold_sel_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pn,
        al_put(eq0_m, d, true),
        ne0_m,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.ne") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), pn) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})) {
      return xa_air_r12nm_fold_sel_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pn,
        eq0_m,
        al_put(ne0_m, d, true),
        sub_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      ((al_has(eq0_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{1})) ||
        (al_has(ne0_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{1}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{0}))) &&
      al_truthy(xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, d, true)))) {
      return xa_air_r12nm_fold_sel_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pn,
        eq0_m,
        ne0_m,
        al_put(sub_m, d, al_list(al_sym("var"), pn)),
        acc,
        true
      );
    } else {
      return xa_air_r12nm_fold_sel_iv(
        fn,
        blks,
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pn,
        eq0_m,
        ne0_m,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_fold_sel_blks(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, std::string pn, auto eq0_m, auto ne0_m, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }),
      sub_m,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r12nm_fold_sel_iv(
      fn,
      blks,
      iv,
      int64_t{0},
      al_len(iv),
      pn,
      eq0_m,
      ne0_m,
      sub_m,
      nullptr,
      nullptr
    );
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{4}, r))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r12nm_fold_sel_blks(
      fn,
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pn,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{4}, r); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r12nm_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
      const auto cm = xa_air_r12nm_scan_c_blks(blks, int64_t{0}, nb, AlMap{});
      const auto sm = al_if((al_len(cm) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_r12nm_scan_s_blks(blks, int64_t{0}, nb, cm, AlMap{}); });
      const auto hit = al_if((al_len(cm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_r12nm_find(fn, blks, int64_t{1}, nb, pc, it, uc_m, cm, sm); });
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto pn = xa_air_opt_loop_fresh_blk("_r12nm_p_", "", int64_t{0}, vt, AlMap{});
        const auto b1 = xa_air_r12nm_rw_blks(
          blks,
          int64_t{0},
          nb,
          al_nth(int64_t{0}, hit),
          al_nth(int64_t{1}, hit),
          al_nth(int64_t{2}, hit),
          al_nth(int64_t{4}, hit),
          pn,
          cm,
          sm,
          vt,
          al_put(AlMap{}, pn, true),
          nullptr
        );
        const auto f1 = xa_air_opt_rebuild_fn(fn, b1);
        const auto b1v = xa_air_fn_blocks(f1);
        const auto fr = xa_air_r12nm_fold_sel_blks(
          f1,
          b1v,
          int64_t{0},
          al_len(b1v),
          pn,
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr,
          nullptr
        );
        const auto b2 = [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{2}, fr))) {
            return xa_air_r5_sub_blks(
              al_nth(int64_t{0}, fr),
              int64_t{0},
              al_len(b1v),
              al_nth(int64_t{1}, fr),
              nullptr
            );
          } else {
            return b1v;
          }
        }();
        const auto f2 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2)));
        return xa_air_r12nm_rounds(f2, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r12_unbox_nil_mparam_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r12nm_rounds(fn, int64_t{4});
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_idom_get(auto idom, int64_t b) {
  if (al_is_vec(idom)) {
    return al_vec_ref(idom, b);
  } else {
    return al_get(idom, b);
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_dom_p(auto idom, int64_t a, int64_t b, int64_t fuel) {
  if (a == b) {
    return true;
  } else if ((b <= int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = xa_air_r13_idom_get(idom, b);
    if (al_is_null(p) || (p < int64_t{0}) || (p == b)) {
      return nullptr;
    } else {
      return xa_air_r13_dom_p(idom, a, p, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`).
// local
[[nodiscard]] AlVal xa_air_r13_loop_walk(auto wl, int64_t h, auto preds_m, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto u = al_head(wl);
    if ((u == h) || al_has(seen, u)) {
      return xa_air_r13_loop_walk(al_tail(wl), h, preds_m, al_put(seen, u, true));
    } else {
      return xa_air_r13_loop_walk(
        xa_append_fast(al_get(preds_m, u), al_tail(wl)),
        h,
        preds_m,
        al_put(seen, u, true)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_loop_succs(auto tas, int64_t b, auto bi, auto idom, int64_t nb, auto preds_m, auto lm) {
  if (al_is_null(tas)) {
    return lm;
  } else {
    const auto op = al_head(tas);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r13_loop_succs(
        al_cons(al_nth(int64_t{2}, op), al_tail(tas)),
        b,
        bi,
        idom,
        nb,
        preds_m,
        lm
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      const auto h = al_get(bi, al_str(xa_air_v_op_arg1(op)));
      return xa_air_r13_loop_succs(
        al_tail(tas),
        b,
        bi,
        idom,
        nb,
        preds_m,
        al_if(((!al_is_null(h)) && al_truthy(xa_air_r13_dom_p(idom, h, b, nb))), [&]() { return xa_air_r13_loop_walk(al_list(b), h, preds_m, al_put(lm, h, true)); }, [&]() { return lm; })
      );
    } else {
      return xa_air_r13_loop_succs(al_tail(tas), b, bi, idom, nb, preds_m, lm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_in_loop_m(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto idom, auto preds_m, auto lm) {
  if (b >= nb) {
    return lm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    return xa_air_r13_in_loop_m(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bi,
      idom,
      preds_m,
      al_if(al_is_null(tm), [&]() { return lm; }, [&]() { return xa_air_r13_loop_succs(xa_air_term_args(tm), b, bi, idom, nb, preds_m, lm); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_ops_cnt(auto ops, std::string nm, int64_t acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), nm)) {
      return xa_air_r13_ops_cnt(al_tail(ops), nm, al_fx_add(acc, int64_t{1}));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r13_ops_cnt(xa_append_fast(xa_air_v_op_arg2(op), al_tail(ops)), nm, acc);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r13_ops_cnt(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), nm, acc);
    } else {
      return xa_air_r13_ops_cnt(al_tail(ops), nm, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_blk_uc(std::vector<AlVal> iv, int64_t i, int64_t n, std::string nm, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_r13_blk_uc(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      nm,
      xa_air_r13_ops_cnt(xa_air_inst_args(al_vec_ref(iv, i)), nm, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13_blk_uses_var_p(auto blk, std::string nm) {
  const auto iv = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto c1 = xa_air_r13_blk_uc(iv, int64_t{0}, al_len(iv), nm, int64_t{0});
  const auto c2 = al_if(al_is_null(tm), [&]() { return c1; }, [&]() { return xa_air_r13_ops_cnt(xa_air_term_args(tm), nm, c1); });
  return (c2 > int64_t{0});
}

// local
[[nodiscard]] AlVal xa_air_r13_uses_dom_p(std::vector<AlVal> blks, int64_t k, int64_t nb, int64_t skip_b, int64_t dom_b, std::string nm, auto idom) {
  if (k >= nb) {
    return true;
  } else if (k == skip_b) {
    return xa_air_r13_uses_dom_p(blks, al_fx_add(k, int64_t{1}), nb, skip_b, dom_b, nm, idom);
  } else if (al_truthy(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), nm)) &&
    (!(al_truthy(xa_air_r13_dom_p(idom, dom_b, k, nb))))) {
    return nullptr;
  } else {
    return xa_air_r13_uses_dom_p(blks, al_fx_add(k, int64_t{1}), nb, skip_b, dom_b, nm, idom);
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_find_def(std::vector<AlVal> iv, int64_t i, int64_t n, std::string nm) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(xa_air_r4_one_dst(al_vec_ref(iv, i)), nm)) {
    return i;
  } else {
    return xa_air_r13sg_find_def(iv, al_fx_add(i, int64_t{1}), n, nm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_match_chain(std::vector<AlVal> iv, int64_t n, std::string cnm, auto vt) {
  const auto ci = xa_air_r13sg_find_def(iv, int64_t{0}, n, cnm);
  if (ci < int64_t{0}) {
    return nullptr;
  } else {
    const auto cins = al_vec_ref(iv, ci);
    const auto cas = xa_air_inst_args(cins);
    if (!(al_equal(al_str(xa_air_inst_op(cins)), "l.ult") &&
      al_is_null(xa_air_inst_facts(cins)) &&
      al_is_null(xa_air_inst_attrs(cins)) &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto anm = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
      const auto nop = al_nth(int64_t{1}, cas);
      const auto ai = xa_air_r13sg_find_def(iv, int64_t{0}, ci, anm);
      if (ai < int64_t{0}) {
        return nullptr;
      } else {
        const auto ains = al_vec_ref(iv, ai);
        const auto aas = xa_air_inst_args(ains);
        if (!(al_equal(al_str(xa_air_inst_op(ains)), "l.add") &&
          al_is_null(xa_air_inst_facts(ains)) &&
          al_is_null(xa_air_inst_attrs(ains)) &&
          (xa_list_len(aas) == int64_t{2}))) {
          return nullptr;
        } else {
          const auto a0 = al_nth(int64_t{0}, aas);
          const auto a1 = al_nth(int64_t{1}, aas);
          const auto kp = [&]() -> AlVal {
            if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
              return al_cons(a0, a1);
            } else if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
              return al_cons(a1, a0);
            } else {
              return nullptr;
            }
          }();
          if (al_is_null(kp)) {
            return nullptr;
          } else {
            const auto kv = xa_air_v_op_arg1(al_head(kp));
            const auto snm = xa_air_v_op_arg1(al_tail(kp));
            const auto si = al_if((al_truthy(xa_air_s3_fixnum_p(kv)) && (kv >= int64_t{1}) && (kv <= int64_t{1048576})), [&]() { return xa_air_r13sg_find_def(iv, int64_t{0}, ai, snm); }, [&]() { return int64_t{-1}; });
            if (si < int64_t{0}) {
              return nullptr;
            } else {
              const auto sins = al_vec_ref(iv, si);
              const auto sas = xa_air_inst_args(sins);
              if (al_equal(al_str(xa_air_inst_op(sins)), "l.shl") &&
                al_is_null(xa_air_inst_facts(sins)) &&
                al_is_null(xa_air_inst_attrs(sins)) &&
                (xa_list_len(sas) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
                al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, sas), vt)), "i64") &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")) &&
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)))) &&
                (xa_air_v_op_arg1(al_nth(int64_t{1}, sas)) >= int64_t{1}) &&
                (xa_air_v_op_arg1(al_nth(int64_t{1}, sas)) <= int64_t{16})) {
                return al_list(
                  ci,
                  ai,
                  si,
                  anm,
                  snm,
                  xa_air_v_op_arg1(al_nth(int64_t{0}, sas)),
                  xa_air_v_op_arg1(al_nth(int64_t{1}, sas)),
                  kv,
                  nop
                );
              } else {
                return nullptr;
              }
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_match_blk(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto vt, auto pc, auto it, auto uc_m, auto db_m, auto idom, auto in_loop_m, auto hoist_m) {
  const auto blk = al_vec_ref(blks, b);
  const auto at = xa_air_blk_attrs(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto bnm = al_str(xa_air_blk_name(blk));
  if (al_is_null(tm) ||
    al_has(it, bnm) ||
    al_truthy(xa_air_v_has_attr_p(at, "cold")) ||
    al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) ||
    ((b > int64_t{0}) && (!(al_truthy(xa_air_r10se_has_hot_pred_p(blks, int64_t{0}, nb, bnm))))) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto c0 = al_nth(int64_t{0}, tas);
    const auto rt = al_nth(int64_t{1}, tas);
    const auto rf = al_nth(int64_t{2}, tas);
    if ((!(al_eq(xa_air_v_op_tag(c0), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(rt), al_sym("blk-ref")))) ||
      (!(al_eq(xa_air_v_op_tag(rf), al_sym("blk-ref")))) ||
      (!al_is_null(xa_air_v_op_arg2(rt))) ||
      (!al_is_null(xa_air_v_op_arg2(rf)))) {
      return nullptr;
    } else {
      const auto tnm = al_str(xa_air_v_op_arg1(rt));
      const auto fnm = al_str(xa_air_v_op_arg1(rf));
      const auto tb = al_get(bi, tnm);
      const auto fb = al_get(bi, fnm);
      const auto cnm = xa_air_v_op_arg1(c0);
      const auto iv = xa_air_blk_insts(blk);
      const auto n = al_len(iv);
      if (al_is_null(tb) ||
        al_is_null(fb) ||
        (tb <= int64_t{0}) ||
        (fb <= int64_t{0}) ||
        (tb == fb) ||
        (tb == b) ||
        (fb == b) ||
        al_has(it, tnm) ||
        al_has(it, fnm) ||
        (!(al_is_null(xa_air_blk_params(al_vec_ref(blks, tb))))) ||
        (!(al_is_null(xa_air_blk_params(al_vec_ref(blks, fb))))) ||
        (!(al_equal(al_get(uc_m, cnm), int64_t{1})))) {
        return nullptr;
      } else {
        const auto ch = xa_air_r13sg_match_chain(iv, n, cnm, vt);
        if (al_is_null(ch)) {
          return nullptr;
        } else {
          const auto ci = al_nth(int64_t{0}, ch);
          const auto ai = al_nth(int64_t{1}, ch);
          const auto si = al_nth(int64_t{2}, ch);
          const auto anm = al_nth(int64_t{3}, ch);
          const auto snm = al_nth(int64_t{4}, ch);
          const auto vnm = al_nth(int64_t{5}, ch);
          const auto sk = al_nth(int64_t{6}, ch);
          const auto kv = al_nth(int64_t{7}, ch);
          const auto nop = al_nth(int64_t{8}, ch);
          const auto auc_b = xa_air_r13_blk_uc(iv, int64_t{0}, n, anm, int64_t{0});
          const auto a_ok = al_and(
            (auc_b == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, anm, true)),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(al_get(uc_m, anm), int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_get(pc, fb), int64_t{1}),
                        [&]() -> AlVal {
                          return xa_air_r13_uses_dom_p(blks, int64_t{0}, nb, b, fb, anm, idom);
                        }
                      );
                    }
                  );
                }
              );
            }
          );
          const auto suc_b = xa_air_r13_blk_uc(iv, int64_t{0}, n, snm, int64_t{0});
          const auto sink_s = al_and(
            (suc_b == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_get(pc, tb), int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_r2u_facts_clean_p(fn, blks, al_put(AlMap{}, snm, true)),
                    [&]() -> AlVal {
                      return xa_air_r13_uses_dom_p(blks, int64_t{0}, nb, b, tb, snm, idom);
                    }
                  );
                }
              );
            }
          );
          const auto ntag = xa_air_v_op_tag(nop);
          if (!al_truthy(a_ok)) {
            return nullptr;
          } else if (al_eq(ntag, al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nop))) &&
            (xa_air_v_op_arg1(nop) > kv)) {
            const auto lm = al_fx_add(al_shr(al_fx_sub(al_fx_sub(xa_air_v_op_arg1(nop), kv), int64_t{1}), sk), int64_t{1});
            return al_list(
              b,
              tb,
              fb,
              ci,
              ai,
              si,
              vnm,
              sk,
              kv,
              nop,
              al_list(al_sym("imm-i"), lm),
              int64_t{-1},
              sink_s
            );
          } else if (al_eq(ntag, al_sym("var"))) {
            const auto nv = xa_air_v_op_arg1(nop);
            const auto db = al_get(db_m, nv);
            const auto hkey = al_cat(nv, "#", al_str(kv), "#", al_str(sk));
            const auto ex_lm = al_get(hoist_m, hkey);
            if ((!al_is_null(ex_lm)) &&
              (!al_is_null(db)) &&
              (!(db == b)) &&
              al_truthy(xa_air_r13_dom_p(idom, db, b, nb))) {
              return al_list(
                b,
                tb,
                fb,
                ci,
                ai,
                si,
                vnm,
                sk,
                kv,
                nop,
                al_list(al_sym("var"), ex_lm),
                int64_t{-1},
                sink_s
              );
            } else if ((!al_is_null(db)) &&
              (!(db == b)) &&
              (!(al_has(it, al_str(xa_air_blk_name(al_vec_ref(blks, db)))))) &&
              (!(al_has(in_loop_m, db))) &&
              al_has(in_loop_m, b) &&
              al_truthy(xa_air_r13_dom_p(idom, db, b, nb))) {
              return al_list(b, tb, fb, ci, ai, si, vnm, sk, kv, nop, nullptr, db, sink_s);
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_find(auto fn, std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto vt, auto pc, auto it, auto uc_m, auto db_m, auto idom, auto in_loop_m, auto hoist_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto hit = xa_air_r13sg_match_blk(
      fn,
      blks,
      b,
      nb,
      bi,
      vt,
      pc,
      it,
      uc_m,
      db_m,
      idom,
      in_loop_m,
      hoist_m
    );
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_r13sg_find(
        fn,
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        bi,
        vt,
        pc,
        it,
        uc_m,
        db_m,
        idom,
        in_loop_m,
        hoist_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t ci, int64_t ai, int64_t si, auto sink_s, auto nc, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == ai) {
    return xa_air_r13sg_rw_iv(iv, al_fx_add(i, int64_t{1}), n, ci, ai, si, sink_s, nc, acc);
  } else if (al_truthy(sink_s) && (i == si)) {
    return xa_air_r13sg_rw_iv(iv, al_fx_add(i, int64_t{1}), n, ci, ai, si, sink_s, nc, acc);
  } else if (i == ci) {
    return xa_air_r13sg_rw_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      ci,
      ai,
      si,
      sink_s,
      nc,
      al_cons(nc, acc)
    );
  } else {
    return xa_air_r13sg_rw_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      ci,
      ai,
      si,
      sink_s,
      nc,
      al_cons(al_vec_ref(iv, i), acc)
    );
  }
}

/// Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`).
// local
[[nodiscard]] AlVal xa_air_r13sg_sx32_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.sext") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i32"));
    return xa_air_r13sg_sx32_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      vt,
      al_if(al_truthy(ok), [&]() { return al_put(m, d, true); }, [&]() { return m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_sx32_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r13sg_sx32_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      xa_air_r13sg_sx32_iv(iv, int64_t{0}, al_len(iv), vt, m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13sg_rounds(auto fn, int64_t rem, auto hoist_m) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{4}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto preds_m = al_nth(int64_t{0}, pri);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        if (al_len(it) > int64_t{0}) {
          return fn;
        } else {
          const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
          const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
          const auto db_m = xa_air_r5ca_def_blks(blks, int64_t{0}, nb, AlMap{});
          const auto in_loop_m = xa_air_r13_in_loop_m(blks, int64_t{0}, nb, bi, idom, preds_m, AlMap{});
          const auto hit = xa_air_r13sg_find(
            fn,
            blks,
            int64_t{0},
            nb,
            bi,
            vt,
            pc,
            it,
            uc_m,
            db_m,
            idom,
            in_loop_m,
            hoist_m
          );
          if (al_is_null(hit)) {
            return fn;
          } else {
            const auto b = al_nth(int64_t{0}, hit);
            const auto tb = al_nth(int64_t{1}, hit);
            const auto fb = al_nth(int64_t{2}, hit);
            const auto ci = al_nth(int64_t{3}, hit);
            const auto ai = al_nth(int64_t{4}, hit);
            const auto si = al_nth(int64_t{5}, hit);
            const auto vnm = al_nth(int64_t{6}, hit);
            const auto sk = al_nth(int64_t{7}, hit);
            const auto kv = al_nth(int64_t{8}, hit);
            const auto nop = al_nth(int64_t{9}, hit);
            const auto lim_op0 = al_nth(int64_t{10}, hit);
            const auto hdb = al_nth(int64_t{11}, hit);
            const auto sink_s = al_nth(int64_t{12}, hit);
            const auto blk = al_vec_ref(blks, b);
            const auto iv = xa_air_blk_insts(blk);
            const auto tm = xa_air_blk_term(blk);
            const auto cins = al_vec_ref(iv, ci);
            const auto ains = al_vec_ref(iv, ai);
            const auto sins = al_vec_ref(iv, si);
            const auto anm = xa_air_r4_one_dst(ains);
            const auto sx32_m = xa_air_r13sg_sx32_blks(blks, int64_t{0}, nb, vt, AlMap{});
            const auto wg_df = xa_air_r13sg_wg_direct_p(blks, b, tb, fb, pc);
            const auto sink_s_2 = al_if((al_truthy(wg_df) && (!(al_equal(al_get(uc_m, anm), int64_t{1})))), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{12}, hit); });
            const auto direct_f = al_or(
              wg_df,
              [&]() -> AlVal {
                return al_and(
                  al_has(sx32_m, vnm),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(uc_m, anm), int64_t{1}),
                      [&]() -> AlVal {
                        return al_and(
                          (kv >= int64_t{1}),
                          [&]() -> AlVal {
                            return al_and(
                              (kv <= int64_t{1048576}),
                              [&]() -> AlVal {
                                return al_and(
                                  (sk >= int64_t{1}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (sk <= int64_t{16}),
                                      [&]() -> AlVal {
                                        return [&]() -> AlVal {
                                          const auto vlm = xa_air_r13nn_vlen_blks(blks, int64_t{0}, nb, vt, AlMap{});
                                          const auto cmpm = xa_air_r13nn_cmp_blks(blks, int64_t{0}, nb, AlMap{});
                                          const auto nno = al_nth(int64_t{2}, xa_air_r13nn_rpo(
                                            rpo,
                                            blks,
                                            vt,
                                            idom,
                                            pc,
                                            it,
                                            cmpm,
                                            vlm,
                                            AlMap{},
                                            AlMap{},
                                            AlMap{},
                                            nullptr
                                          ));
                                          const auto nnb = al_get(nno, b);
                                          return ((!al_is_null(nnb)) && al_has(nnb, vnm));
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
                    );
                  }
                );
              }
            );
            const auto src0 = xa_air_inst_src(cins);
            const auto tk0 = AlMap{};
            const auto hr = [&]() -> AlVal {
              if (!al_is_null(lim_op0)) {
                return al_list(lim_op0, nullptr, hoist_m, tk0);
              } else {
                const auto nv = xa_air_v_op_arg1(nop);
                const auto gn = xa_air_opt_loop_fresh_blk("_r13sg_g_", "", int64_t{0}, vt, tk0);
                const auto t1 = al_put(tk0, gn, true);
                const auto dn = xa_air_opt_loop_fresh_blk("_r13sg_d_", "", int64_t{0}, vt, t1);
                const auto t2 = al_put(t1, dn, true);
                const auto qn = xa_air_opt_loop_fresh_blk("_r13sg_q_", "", int64_t{0}, vt, t2);
                const auto t3 = al_put(t2, qn, true);
                const auto pn = xa_air_opt_loop_fresh_blk("_r13sg_p_", "", int64_t{0}, vt, t3);
                const auto t4 = al_put(t3, pn, true);
                const auto ln = xa_air_opt_loop_fresh_blk("_r13sg_l_", "", int64_t{0}, vt, t4);
                const auto t5 = al_put(t4, ln, true);
                const auto his = al_list(
                  xa_air_mk_inst(
                    al_list(al_list(gn, "b1")),
                    "l.ult",
                    al_list(al_list(al_sym("imm-i"), kv), nop),
                    nullptr,
                    src0,
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(dn, "i64")),
                    "l.sub",
                    al_list(nop, al_list(al_sym("imm-i"), al_fx_add(kv, int64_t{1}))),
                    nullptr,
                    src0,
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(qn, "i64")),
                    "l.shr",
                    al_list(al_list(al_sym("var"), dn), al_list(al_sym("imm-i"), sk)),
                    nullptr,
                    src0,
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(pn, "i64")),
                    "l.add",
                    al_list(al_list(al_sym("var"), qn), al_list(al_sym("imm-i"), int64_t{1})),
                    nullptr,
                    src0,
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(ln, "i64")),
                    "l.select",
                    al_list(
                      al_list(al_sym("var"), gn),
                      al_list(al_sym("var"), pn),
                      al_list(al_sym("imm-i"), int64_t{0})
                    ),
                    nullptr,
                    src0,
                    nullptr
                  )
                );
                const auto hkey = al_cat(nv, "#", al_str(kv), "#", al_str(sk));
                return al_list(al_list(al_sym("var"), ln), his, al_put(hoist_m, hkey, ln), t5);
              }
            }();
            const auto lim_op = al_nth(int64_t{0}, hr);
            const auto his = al_nth(int64_t{1}, hr);
            const auto hm1 = al_nth(int64_t{2}, hr);
            const auto tk1 = al_nth(int64_t{3}, hr);
            const auto cnm = xa_air_opt_loop_fresh_blk("_r13sg_c_", "", int64_t{0}, bi, tk1);
            const auto tk2 = al_put(tk1, cnm, true);
            const auto ccn = xa_air_opt_loop_fresh_blk("_r13sg_cc_", "", int64_t{0}, vt, tk2);
            const auto tk3 = al_put(tk2, ccn, true);
            const auto scn = al_if(al_truthy(sink_s_2), [&]() { return xa_air_opt_loop_fresh_blk("_r13sg_sc_", "", int64_t{0}, vt, tk3); }, [&]() { return nullptr; });
            const auto tas = xa_air_term_args(tm);
            const auto rt = al_nth(int64_t{1}, tas);
            const auto rf = al_nth(int64_t{2}, tas);
            const auto nc = xa_air_mk_inst(
              xa_air_inst_dsts(cins),
              "l.ult",
              al_list(al_list(al_sym("var"), vnm), lim_op),
              nullptr,
              src0,
              nullptr
            );
            const auto niv = xa_air_r13sg_rw_iv(iv, int64_t{0}, al_len(iv), ci, ai, si, sink_s_2, nc, nullptr);
            const auto ntm = [&]() -> AlVal {
              if (al_truthy(direct_f)) {
                return tm;
              } else {
                return xa_air_mk_term(
                  "br",
                  al_list(al_nth(int64_t{0}, tas), rt, al_list(al_sym("blk-ref"), cnm, nullptr)),
                  xa_air_term_src(tm),
                  xa_air_term_attrs(tm)
                );
              }
            }();
            const auto nblk = xa_air_mk_blk(
              b,
              xa_air_blk_name(blk),
              xa_air_blk_params(blk),
              niv,
              ntm,
              xa_air_blk_attrs(blk)
            );
            const auto cb_is = [&]() -> AlVal {
              if (al_truthy(direct_f)) {
                return nullptr;
              } else if (al_truthy(sink_s_2)) {
                return al_list(
                  xa_air_mk_inst(
                    al_list(al_list(scn, "i64")),
                    "l.shl",
                    al_list(al_list(al_sym("var"), vnm), al_list(al_sym("imm-i"), sk)),
                    nullptr,
                    xa_air_inst_src(sins),
                    nullptr
                  ),
                  xa_air_mk_inst(
                    xa_air_inst_dsts(ains),
                    "l.add",
                    al_list(al_list(al_sym("imm-i"), kv), al_list(al_sym("var"), scn)),
                    nullptr,
                    xa_air_inst_src(ains),
                    nullptr
                  ),
                  xa_air_mk_inst(
                    al_list(al_list(ccn, "b1")),
                    "l.ult",
                    al_list(al_list(al_sym("var"), xa_air_r4_one_dst(ains)), nop),
                    nullptr,
                    src0,
                    nullptr
                  )
                );
              } else {
                return al_list(
                  ains,
                  xa_air_mk_inst(
                    al_list(al_list(ccn, "b1")),
                    "l.ult",
                    al_list(al_list(al_sym("var"), xa_air_r4_one_dst(ains)), nop),
                    nullptr,
                    src0,
                    nullptr
                  )
                );
              }
            }();
            const auto cblk = [&]() -> AlVal {
              if (al_truthy(direct_f)) {
                return nullptr;
              } else {
                return xa_air_mk_blk(
                  nb,
                  cnm,
                  nullptr,
                  xa_air_list_to_vec(cb_is),
                  xa_air_mk_term("br", al_list(al_list(al_sym("var"), ccn), rt, rf), src0, nullptr),
                  al_list("cold")
                );
              }
            }();
            const auto ed0 = al_if((al_truthy(direct_f) && (!(al_equal(al_get(uc_m, anm), int64_t{1})))), [&]() { return xa_air_r13sg_sink_a_fb(al_put(AlMap{}, b, nblk), blks, fb, ains); }, [&]() { return al_put(AlMap{}, b, nblk); });
            const auto ed1 = [&]() -> AlVal {
              if (!al_truthy(sink_s_2)) {
                return ed0;
              } else {
                const auto tblk = al_vec_ref(blks, tb);
                const auto tiv = xa_air_blk_insts(tblk);
                const auto ntiv = xa_air_list_to_vec(al_cons(sins, al_reverse(xa_air_opt_gvn_prefix(tiv, int64_t{0}, al_len(tiv), nullptr))));
                return al_put(ed0, tb, xa_air_mk_blk(
                  tb,
                  xa_air_blk_name(tblk),
                  xa_air_blk_params(tblk),
                  ntiv,
                  xa_air_blk_term(tblk),
                  xa_air_blk_attrs(tblk)
                ));
              }
            }();
            const auto ed2 = [&]() -> AlVal {
              if ((hdb < int64_t{0}) || al_is_null(his)) {
                return ed1;
              } else {
                const auto dblk = al_vec_ref(blks, hdb);
                const auto div = xa_air_blk_insts(dblk);
                const auto ndiv = xa_air_list_to_vec(
                  xa_append_fast(
                    al_reverse(xa_air_opt_gvn_prefix(div, int64_t{0}, al_len(div), nullptr)),
                    his
                  )
                );
                return al_put(ed1, hdb, xa_air_mk_blk(
                  hdb,
                  xa_air_blk_name(dblk),
                  xa_air_blk_params(dblk),
                  ndiv,
                  xa_air_blk_term(dblk),
                  xa_air_blk_attrs(dblk)
                ));
              }
            }();
            const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, ed2, nullptr);
            const auto b2 = [&]() -> AlVal {
              if (al_truthy(direct_f)) {
                return b1;
              } else {
                return xa_air_list_to_vec(
                  xa_append_fast(
                    al_reverse(xa_air_opt_gvn_prefix(b1, int64_t{0}, nb, nullptr)),
                    al_list(cblk)
                  )
                );
              }
            }();
            return xa_air_r13sg_rounds(xa_air_opt_rebuild_fn(fn, b2), al_fx_sub(rem, int64_t{1}), hm1);
          }
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r13_scale_guard_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r13sg_rounds(fn, int64_t{24}, AlMap{});
  }
}

/// Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
/// typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
// local
[[nodiscard]] AlVal xa_air_r13nn_scan_vlen(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "val") &&
      al_truthy([&]() -> AlVal {
        const auto kf = xa_air_r6m_kind_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
        return al_and(
          (!al_is_null(kf)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ks = al_str(al_nth(int64_t{1}, kf));
              return (al_equal(ks, "i32-vec") ||
                al_equal(ks, "i64-vec") ||
                al_equal(ks, "f32-vec") ||
                al_equal(ks, "f64-vec"));
            }();
          }
        );
      }()) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
      return xa_air_r13nn_scan_vlen(iv, al_fx_add(i, int64_t{1}), n, vt, al_put(m, d, true));
    } else {
      return xa_air_r13nn_scan_vlen(iv, al_fx_add(i, int64_t{1}), n, vt, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_vlen_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto vt, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r13nn_vlen_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      xa_air_r13nn_scan_vlen(iv, int64_t{0}, al_len(iv), vt, m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_scan_cmps(std::vector<AlVal> iv, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((!al_is_null(d)) &&
      (xa_list_len(as) == int64_t{2}) &&
      (al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.uge") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.gt"))) {
      return xa_air_r13nn_scan_cmps(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(m, d, al_list(op, al_nth(int64_t{0}, as), al_nth(int64_t{1}, as)))
      );
    } else {
      return xa_air_r13nn_scan_cmps(iv, al_fx_add(i, int64_t{1}), n, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_cmp_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_r13nn_cmp_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r13nn_scan_cmps(iv, int64_t{0}, al_len(iv), m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_edge_add(int64_t p, std::string bnm, std::vector<AlVal> blks, auto vt, auto cmp_m, auto vlen_m, auto nn) {
  const auto tm = xa_air_blk_term(al_vec_ref(blks, p));
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
    return nn;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto c0 = al_nth(int64_t{0}, tas);
    const auto rt = al_nth(int64_t{1}, tas);
    const auto rf = al_nth(int64_t{2}, tas);
    if ((!(al_eq(xa_air_v_op_tag(c0), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(rt), al_sym("blk-ref")))) ||
      (!(al_eq(xa_air_v_op_tag(rf), al_sym("blk-ref")))) ||
      al_equal(al_str(xa_air_v_op_arg1(rt)), al_str(xa_air_v_op_arg1(rf)))) {
      return nn;
    } else {
      const auto ci = al_get(cmp_m, xa_air_v_op_arg1(c0));
      const auto is_t = al_equal(al_str(xa_air_v_op_arg1(rt)), bnm);
      const auto is_f = al_equal(al_str(xa_air_v_op_arg1(rf)), bnm);
      if (al_is_null(ci)) {
        return nn;
      } else {
        const auto cop = al_nth(int64_t{0}, ci);
        const auto a0 = al_nth(int64_t{1}, ci);
        const auto a1 = al_nth(int64_t{2}, ci);
        const auto a0_i64 = (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(a0, vt)), "i64"));
        if (!al_truthy(a0_i64)) {
          return nn;
        } else if ((al_truthy(is_t) && al_equal(cop, "l.ult")) || (al_truthy(is_f) && al_equal(cop, "l.uge"))) {
          if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
            (xa_air_v_op_arg1(a1) > int64_t{0}) &&
            (xa_air_v_op_arg1(a1) <= int64_t{576460752303423488LL})) {
            return al_put(nn, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
          } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && al_has(vlen_m, xa_air_v_op_arg1(a1))) {
            return al_put(nn, xa_air_v_op_arg1(a0), int64_t{1125899906842624LL});
          } else {
            return nn;
          }
        } else if (al_truthy(is_t) &&
          al_equal(cop, "l.ule") &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
          (xa_air_v_op_arg1(a1) >= int64_t{0}) &&
          (xa_air_v_op_arg1(a1) < int64_t{576460752303423488LL})) {
          return al_put(nn, xa_air_v_op_arg1(a0), al_fx_add(xa_air_v_op_arg1(a1), int64_t{1}));
        } else if (al_truthy(is_t) &&
          al_equal(cop, "l.ge") &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(a1), int64_t{0})) {
          if (al_has(nn, xa_air_v_op_arg1(a0))) {
            return nn;
          } else {
            return al_put(nn, xa_air_v_op_arg1(a0), int64_t{0});
          }
        } else if (al_truthy(is_f) &&
          al_equal(cop, "l.lt") &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(a1), int64_t{0})) {
          if (al_has(nn, xa_air_v_op_arg1(a0))) {
            return nn;
          } else {
            return al_put(nn, xa_air_v_op_arg1(a0), int64_t{0});
          }
        } else {
          return nn;
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_op_ub(auto op, auto nn) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    return al_get(nn, xa_air_v_op_arg1(op));
  } else if (al_eq(tg, al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) &&
    (xa_air_v_op_arg1(op) >= int64_t{0})) {
    if (xa_air_v_op_arg1(op) < int64_t{576460752303423488LL}) {
      return al_fx_add(xa_air_v_op_arg1(op), int64_t{1});
    } else {
      return int64_t{0};
    }
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_step_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto nn, auto tr_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      nn,
      tr_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_r4_one_dst(ins);
    const auto dty = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))); });
    if ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      (al_equal(op, "l.ne") || al_equal(op, "l.eq")) &&
      (xa_list_len(as) == int64_t{2}) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
          al_has(nn, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) < int64_t{0})) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i64") &&
          al_has(nn, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) < int64_t{0})))) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        (al_equal(op, "l.ne") ? "l.eq" : "l.ne"),
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn,
        tr_m,
        al_cons(ni, acc),
        true
      );
    } else if ((!al_is_null(d)) &&
      (al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
      (al_equal(dty, "i64") || al_equal(dty, "val")) &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto sty = al_str(xa_air_v_op_type(al_head(as), vt));
        return (al_equal(sty, "i64") || al_equal(sty, "val"));
      }()) &&
      al_has(nn, xa_air_v_op_arg1(al_head(as)))) {
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(nn, d, al_get(nn, xa_air_v_op_arg1(al_head(as)))),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.trunc") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), vt)), "i64")) {
      const auto ux = al_get(nn, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn,
        al_if(((!al_is_null(ux)) && (ux > int64_t{0}) && (ux <= int64_t{2147483648LL})), [&]() { return al_put(tr_m, d, ux); }, [&]() { return tr_m; }),
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sext") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(nn, d, al_get(tr_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_has(nn, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{62})) {
      const auto ux = al_get(nn, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto u1 = al_if((ux > int64_t{0}), [&]() { return al_fx_add(al_shr(al_fx_sub(ux, int64_t{1}), k), int64_t{1}); }, [&]() { return int64_t{0}; });
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(nn, d, u1),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.shr") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{1}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{63})) {
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto u1 = al_if((k >= int64_t{5}), [&]() { return al_shl(int64_t{1}, al_fx_sub(int64_t{64}, k)); }, [&]() { return int64_t{0}; });
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(nn, d, u1),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.shl") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_has(nn, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{16})) {
      const auto ux = al_get(nn, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_if(((ux > int64_t{0}) && (ux <= al_shr(int64_t{576460752303423488LL}, k))), [&]() { return al_put(nn, d, al_fx_add(al_shl(al_fx_sub(ux, int64_t{1}), k), int64_t{1})); }, [&]() { return nn; }),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.and") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2})) {
      const auto m0 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1073741824})) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) >= int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) <= int64_t{1073741824})) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        } else {
          return int64_t{-1};
        }
      }();
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_if((m0 >= int64_t{0}), [&]() { return al_put(nn, d, al_fx_add(m0, int64_t{1})); }, [&]() { return nn; }),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.select") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{3})) {
      const auto ua = xa_air_r13nn_op_ub(al_nth(int64_t{1}, as), nn);
      const auto ub = xa_air_r13nn_op_ub(al_nth(int64_t{2}, as), nn);
      if ((!al_is_null(ua)) && (!al_is_null(ub))) {
        const auto u1 = [&]() -> AlVal {
          if ((ua > int64_t{0}) && (ub > int64_t{0})) {
            if (ua > ub) {
              return ua;
            } else {
              return ub;
            }
          } else {
            return int64_t{0};
          }
        }();
        return xa_air_r13nn_step_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          al_put(nn, d, u1),
          tr_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        return xa_air_r13nn_step_iv(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          nn,
          tr_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return xa_air_r13nn_step_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn,
        tr_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13nn_rpo(auto rpo, std::vector<AlVal> blks, auto vt, auto idom, auto pc, auto it, auto cmp_m, auto vlen_m, auto nn_out, auto tr_out, auto ed, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(ed, chg, nn_out);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto p = al_if((b == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r13_idom_get(idom, b); });
    const auto it_p = al_has(it, bnm);
    const auto nn0 = al_if((al_truthy(it_p) || (b <= int64_t{0}) || al_is_null(p) || (p < int64_t{0})), [&]() { return AlMap{}; }, [&]() { return al_or(al_get(nn_out, p), [&]() -> AlVal { return AlMap{}; }); });
    const auto tr0 = al_if((al_truthy(it_p) || (b <= int64_t{0}) || al_is_null(p) || (p < int64_t{0})), [&]() { return AlMap{}; }, [&]() { return al_or(al_get(tr_out, p), [&]() -> AlVal { return AlMap{}; }); });
    const auto nn1 = [&]() -> AlVal {
      if ((!al_truthy(it_p)) &&
        (b > int64_t{0}) &&
        (!al_is_null(p)) &&
        (p >= int64_t{0}) &&
        al_equal(al_get(pc, b), int64_t{1})) {
        return xa_air_r13nn_edge_add(p, bnm, blks, vt, cmp_m, vlen_m, nn0);
      } else {
        return nn0;
      }
    }();
    const auto iv = xa_air_blk_insts(blk);
    const auto st = xa_air_r13nn_step_iv(iv, int64_t{0}, al_len(iv), vt, nn1, tr0, nullptr, nullptr);
    const auto bchg = al_nth(int64_t{3}, st);
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(ed, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, st),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return ed;
      }
    }();
    return xa_air_r13nn_rpo(
      al_tail(rpo),
      blks,
      vt,
      idom,
      pc,
      it,
      cmp_m,
      vlen_m,
      al_put(nn_out, b, al_nth(int64_t{1}, st)),
      al_put(tr_out, b, al_nth(int64_t{2}, st)),
      ed1,
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_param_idx(auto ps, std::string nm, int64_t idx) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return idx;
  } else {
    return xa_air_r13bp_param_idx(al_tail(ps), nm, al_fx_add(idx, int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_match_hdr(std::vector<AlVal> blks, int64_t h, [[maybe_unused]] int64_t nb, auto bi, auto pc, auto uc_m, auto it) {
  const auto blk = al_vec_ref(blks, h);
  const auto hnm = al_str(xa_air_blk_name(blk));
  const auto ats = xa_air_blk_attrs(blk);
  const auto ps = xa_air_blk_params(blk);
  const auto iv = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  if ((h <= int64_t{0}) ||
    al_is_null(ps) ||
    (!(al_len(iv) == int64_t{1})) ||
    al_is_null(tm) ||
    al_has(it, hnm) ||
    al_truthy(xa_air_v_has_attr_p(ats, "cold")) ||
    al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold")) ||
    al_truthy(xa_air_v_has_attr_p(ats, "handler")) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(xa_list_len(xa_air_term_args(tm)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto ins = al_at_c<0>(iv);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto cd = xa_air_r4_one_dst(ins);
    const auto tas = xa_air_term_args(tm);
    const auto c0 = al_nth(int64_t{0}, tas);
    const auto rt = al_nth(int64_t{1}, tas);
    const auto rf = al_nth(int64_t{2}, tas);
    if (al_is_null(cd) ||
      (!al_is_null(xa_air_inst_facts(ins))) ||
      (!(al_equal(al_get(uc_m, cd), int64_t{1}))) ||
      (!(al_eq(xa_air_v_op_tag(c0), al_sym("var")))) ||
      (!(al_equal(xa_air_v_op_arg1(c0), cd))) ||
      (!(al_eq(xa_air_v_op_tag(rt), al_sym("blk-ref")))) ||
      (!(al_eq(xa_air_v_op_tag(rf), al_sym("blk-ref")))) ||
      (!al_is_null(xa_air_v_op_arg2(rt))) ||
      (!al_is_null(xa_air_v_op_arg2(rf))) ||
      (!(xa_list_len(as) == int64_t{2})) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")))) ||
      (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))))) {
      return nullptr;
    } else {
      const auto pidx = xa_air_r13bp_param_idx(ps, xa_air_v_op_arg1(al_nth(int64_t{0}, as)), int64_t{0});
      const auto kv = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto tb = al_get(bi, al_str(xa_air_v_op_arg1(rt)));
      const auto fb = al_get(bi, al_str(xa_air_v_op_arg1(rf)));
      if ((pidx < int64_t{0}) ||
        (!(al_equal(al_str(xa_air_v_param_type(al_nth(pidx, ps))), "i64"))) ||
        al_is_null(tb) ||
        al_is_null(fb) ||
        (tb <= int64_t{0}) ||
        (fb <= int64_t{0}) ||
        (tb == fb) ||
        (tb == h) ||
        (fb == h)) {
        return nullptr;
      } else {
        const auto spec = [&]() -> AlVal {
          if (al_equal(op, "l.eq") && (kv < int64_t{0})) {
            return al_list(al_sym("nn"), fb, nullptr, int64_t{0});
          } else if (al_equal(op, "l.ne") && (kv < int64_t{0})) {
            return al_list(al_sym("nn"), tb, true, int64_t{0});
          } else if (al_equal(op, "l.ult") && (kv > int64_t{0}) && (kv <= int64_t{576460752303423488LL})) {
            return al_list(al_sym("ult"), tb, true, kv);
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(spec)) {
          return nullptr;
        } else {
          const auto bb = al_nth(int64_t{1}, spec);
          const auto ob = al_if(al_truthy(al_nth(int64_t{2}, spec)), [&]() { return fb; }, [&]() { return tb; });
          const auto bblk = al_vec_ref(blks, bb);
          const auto bbnm = al_str(xa_air_blk_name(bblk));
          const auto bats = xa_air_blk_attrs(bblk);
          if (al_equal(al_get(pc, bb), int64_t{1}) &&
            (!(al_has(it, bbnm))) &&
            al_is_null(xa_air_blk_params(bblk)) &&
            (!(al_truthy(xa_air_v_has_attr_p(bats, "handler")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(bats, "cold")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(bats, "pwf-cold"))))) {
            return al_list(
              h,
              bb,
              al_nth(int64_t{0}, spec),
              al_nth(int64_t{2}, spec),
              al_nth(int64_t{3}, spec),
              pidx,
              ob
            );
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_edge_ok_p(auto arg, auto kind, int64_t lim, auto nn) {
  const auto ub = xa_air_r13nn_op_ub(arg, nn);
  if (al_is_null(ub)) {
    return nullptr;
  } else if (al_eq(kind, al_sym("nn"))) {
    return true;
  } else {
    return ((ub > int64_t{0}) && (ub <= lim));
  }
}

/// Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating.
// local
[[nodiscard]] AlVal xa_air_r13bp_collect_preds(std::vector<AlVal> blks, int64_t p, int64_t nb, int64_t h, std::string hnm, int64_t np, int64_t pidx, auto kind, int64_t lim, auto idom, auto nn_out, auto acc) {
  if (p >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blks, p);
    const auto tm = xa_air_blk_term(blk);
    if ((!(p == h)) &&
      al_truthy(xa_air_r13_dom_p(idom, h, p, nb)) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "jump") &&
      (xa_list_len(xa_air_term_args(tm)) == int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto ref = al_head(xa_air_term_args(tm));
        return al_and(
          al_eq(xa_air_v_op_tag(ref), al_sym("blk-ref")),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_str(xa_air_v_op_arg1(ref)), hnm),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(xa_air_v_op_arg2(ref)) == np),
                  [&]() -> AlVal {
                    return xa_air_r13bp_edge_ok_p(
                      al_nth(pidx, xa_air_v_op_arg2(ref)),
                      kind,
                      lim,
                      al_or(al_get(nn_out, p), [&]() -> AlVal { return AlMap{}; })
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      return xa_air_r13bp_collect_preds(
        blks,
        al_fx_add(p, int64_t{1}),
        nb,
        h,
        hnm,
        np,
        pidx,
        kind,
        lim,
        idom,
        nn_out,
        al_cons(p, acc)
      );
    } else {
      return xa_air_r13bp_collect_preds(
        blks,
        al_fx_add(p, int64_t{1}),
        nb,
        h,
        hnm,
        np,
        pidx,
        kind,
        lim,
        idom,
        nn_out,
        acc
      );
    }
  }
}

/// Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
/// by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
/// reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
// local
[[nodiscard]] AlVal xa_air_r13bp_var_uses_ok_p(std::vector<AlVal> blks, int64_t k, int64_t nb, int64_t h, int64_t bb, int64_t ob, auto ob_sp_p, std::string pnm, auto idom) {
  if (k >= nb) {
    return true;
  } else if (k == h) {
    return xa_air_r13bp_var_uses_ok_p(
      blks,
      al_fx_add(k, int64_t{1}),
      nb,
      h,
      bb,
      ob,
      ob_sp_p,
      pnm,
      idom
    );
  } else if (!(al_truthy(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), pnm)))) {
    return xa_air_r13bp_var_uses_ok_p(
      blks,
      al_fx_add(k, int64_t{1}),
      nb,
      h,
      bb,
      ob,
      ob_sp_p,
      pnm,
      idom
    );
  } else if (al_truthy(xa_air_r13_dom_p(idom, bb, k, nb)) ||
    (al_truthy(ob_sp_p) && al_truthy(xa_air_r13_dom_p(idom, ob, k, nb)))) {
    return xa_air_r13bp_var_uses_ok_p(
      blks,
      al_fx_add(k, int64_t{1}),
      nb,
      h,
      bb,
      ob,
      ob_sp_p,
      pnm,
      idom
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_ps_uses_ok_p(auto ps, std::vector<AlVal> blks, int64_t nb, int64_t h, int64_t bb, int64_t ob, auto ob_sp_p, auto idom) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_r13bp_var_uses_ok_p(
    blks,
    int64_t{0},
    nb,
    h,
    bb,
    ob,
    ob_sp_p,
    xa_air_v_param_name(al_head(ps)),
    idom
  ))) {
    return xa_air_r13bp_ps_uses_ok_p(al_tail(ps), blks, nb, h, bb, ob, ob_sp_p, idom);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_mk_ps(auto ps, int64_t idx, auto vt, auto tk, auto nps, auto sub_m, auto vops) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(nps), sub_m, al_reverse(vops));
  } else {
    const auto p = al_head(ps);
    const auto pnm = xa_air_v_param_name(p);
    const auto nnm = xa_air_opt_loop_fresh_blk("_r13bp_", al_cat(al_str(idx), "_"), int64_t{0}, vt, tk);
    const auto np = al_if((xa_list_len(p) >= int64_t{3}), [&]() { return al_list(nnm, xa_air_v_param_type(p), al_nth(int64_t{2}, p)); }, [&]() { return al_list(nnm, xa_air_v_param_type(p)); });
    return xa_air_r13bp_mk_ps(
      al_tail(ps),
      al_fx_add(idx, int64_t{1}),
      vt,
      al_put(tk, nnm, true),
      al_cons(np, nps),
      al_put(sub_m, pnm, al_list(al_sym("var"), nnm)),
      al_cons(al_list(al_sym("var"), pnm), vops)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_dom_sub_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t bb, auto idom, auto sub_m, auto ed) {
  if (b >= nb) {
    return ed;
  } else if (!(al_truthy(xa_air_r13_dom_p(idom, bb, b, nb)))) {
    return xa_air_r13bp_dom_sub_blks(blks, al_fx_add(b, int64_t{1}), nb, bb, idom, sub_m, ed);
  } else {
    const auto blk = al_if(al_has(ed, b), [&]() { return al_get(ed, b); }, [&]() { return al_vec_ref(blks, b); });
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto niv = xa_air_r2rl_sub_insts(iv, sub_m);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r13bp_dom_sub_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bb,
      idom,
      sub_m,
      al_put(ed, b, xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        niv,
        ntm,
        xa_air_blk_attrs(blk)
      ))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_rw_preds(auto preds, std::vector<AlVal> blks, std::string bbnm, auto ed) {
  if (al_is_null(preds)) {
    return ed;
  } else {
    const auto p = al_head(preds);
    const auto blk = al_if(al_has(ed, p), [&]() { return al_get(ed, p); }, [&]() { return al_vec_ref(blks, p); });
    const auto tm = xa_air_blk_term(blk);
    const auto args = xa_air_v_op_arg2(al_head(xa_air_term_args(tm)));
    const auto ntm = xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), bbnm, args)),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    return xa_air_r13bp_rw_preds(
      al_tail(preds),
      blks,
      bbnm,
      al_put(ed, p, xa_air_mk_blk(
        p,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        ntm,
        xa_air_blk_attrs(blk)
      ))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_find(std::vector<AlVal> blks, int64_t h, int64_t nb, auto bi, auto pc, auto uc_m, auto it, auto idom, auto nn_out) {
  if (h >= nb) {
    return nullptr;
  } else {
    const auto hm = xa_air_r13bp_match_hdr(blks, h, nb, bi, pc, uc_m, it);
    if (al_is_null(hm)) {
      return xa_air_r13bp_find(blks, al_fx_add(h, int64_t{1}), nb, bi, pc, uc_m, it, idom, nn_out);
    } else {
      const auto hblk = al_vec_ref(blks, h);
      const auto hnm = al_str(xa_air_blk_name(hblk));
      const auto hps = xa_air_blk_params(hblk);
      const auto np = xa_list_len(hps);
      const auto bb = al_nth(int64_t{1}, hm);
      const auto ob = al_nth(int64_t{6}, hm);
      const auto ob_sp_p = al_equal(al_get(pc, ob), int64_t{1});
      const auto preds = [&]() -> AlVal {
        if (al_truthy(xa_air_r13bp_ps_uses_ok_p(hps, blks, nb, h, bb, ob, ob_sp_p, idom))) {
          return xa_air_r13bp_collect_preds(
            blks,
            int64_t{0},
            nb,
            h,
            hnm,
            np,
            al_nth(int64_t{5}, hm),
            al_nth(int64_t{2}, hm),
            al_nth(int64_t{4}, hm),
            idom,
            nn_out,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(preds)) {
        return xa_air_r13bp_find(blks, al_fx_add(h, int64_t{1}), nb, bi, pc, uc_m, it, idom, nn_out);
      } else {
        return al_cons(hm, preds);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r13bp_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto f0 = xa_air_opt_l_cfg_dce(fn);
    const auto blks = xa_air_fn_blocks(f0);
    const auto nb = al_len(blks);
    if ((nb < int64_t{3}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(f0);
      const auto vt = xa_air_fn_valtbl(f0);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        if (al_len(it) > int64_t{0}) {
          return fn;
        } else {
          const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
          const auto uc_m = xa_air_r5_uc_blks(blks, int64_t{0}, nb, AlMap{});
          const auto vlen_m = xa_air_r13nn_vlen_blks(blks, int64_t{0}, nb, vt, AlMap{});
          const auto cmp_m = xa_air_r13nn_cmp_blks(blks, int64_t{0}, nb, AlMap{});
          const auto r0 = xa_air_r13nn_rpo(
            rpo,
            blks,
            vt,
            idom,
            pc,
            it,
            cmp_m,
            vlen_m,
            AlMap{},
            AlMap{},
            AlMap{},
            nullptr
          );
          const auto nn_out = al_nth(int64_t{2}, r0);
          if (al_truthy(al_nth(int64_t{1}, r0))) {
            return xa_air_r13bp_rounds(
              xa_air_opt_l_fn_core(
                xa_air_opt_rebuild_fn(
                  f0,
                  xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_nth(int64_t{0}, r0), nullptr)
                )
              ),
              al_fx_sub(rem, int64_t{1})
            );
          } else {
            const auto hit = xa_air_r13bp_find(blks, int64_t{1}, nb, bi, pc, uc_m, it, idom, nn_out);
            if (al_is_null(hit)) {
              return fn;
            } else {
              const auto hm = al_head(hit);
              const auto preds = al_tail(hit);
              const auto h = al_nth(int64_t{0}, hm);
              const auto bb = al_nth(int64_t{1}, hm);
              const auto is_t = al_nth(int64_t{3}, hm);
              const auto hblk = al_vec_ref(blks, h);
              const auto bblk = al_vec_ref(blks, bb);
              const auto bbnm = al_str(xa_air_blk_name(bblk));
              const auto hps = xa_air_blk_params(hblk);
              const auto pr = xa_air_r13bp_mk_ps(hps, int64_t{0}, vt, AlMap{}, nullptr, AlMap{}, nullptr);
              const auto nps = al_nth(int64_t{0}, pr);
              const auto sub_m = al_nth(int64_t{1}, pr);
              const auto vops = al_nth(int64_t{2}, pr);
              if (!(al_truthy(xa_air_r2u_facts_clean_p(f0, blks, sub_m)))) {
                return fn;
              } else {
                const auto htm = xa_air_blk_term(hblk);
                const auto htas = xa_air_term_args(htm);
                const auto bref = al_list(al_sym("blk-ref"), bbnm, vops);
                const auto nhtas = al_if(al_truthy(is_t), [&]() { return al_list(al_nth(int64_t{0}, htas), bref, al_nth(int64_t{2}, htas)); }, [&]() { return al_list(al_nth(int64_t{0}, htas), al_nth(int64_t{1}, htas), bref); });
                const auto nhtm = xa_air_mk_term("br", nhtas, xa_air_term_src(htm), xa_air_term_attrs(htm));
                const auto nhblk = xa_air_mk_blk(
                  h,
                  xa_air_blk_name(hblk),
                  hps,
                  xa_air_blk_insts(hblk),
                  nhtm,
                  xa_air_blk_attrs(hblk)
                );
                const auto bats0 = xa_air_blk_attrs(bblk);
                const auto bats1 = [&]() -> AlVal {
                  if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header")) &&
                    (!(al_truthy(xa_air_v_has_attr_p(bats0, "loop-header"))))) {
                    return al_cons("loop-header", bats0);
                  } else {
                    return bats0;
                  }
                }();
                const auto nbblk0 = xa_air_mk_blk(
                  bb,
                  xa_air_blk_name(bblk),
                  nps,
                  xa_air_blk_insts(bblk),
                  xa_air_blk_term(bblk),
                  bats1
                );
                const auto ed0 = al_put(al_put(AlMap{}, h, nhblk), bb, nbblk0);
                const auto ed1 = xa_air_r13bp_rw_preds(preds, blks, bbnm, ed0);
                const auto ed2 = xa_air_r13bp_dom_sub_blks(blks, int64_t{0}, nb, bb, idom, sub_m, ed1);
                const auto b1 = xa_air_r2_apply_edits(blks, int64_t{0}, nb, ed2, nullptr);
                return xa_air_r13bp_rounds(
                  xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(f0, b1)),
                  al_fx_sub(rem, int64_t{1})
                );
              }
            }
          }
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r13_nonneg_ne_neg_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r13bp_rounds(fn, int64_t{4});
  }
}

[[nodiscard]] AlVal xa_air_opt_r13_nonneg_ne_neg_text(std::string src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto f = al_head(xa_air_mod_funcs(m));
    const auto f1 = xa_air_opt_r13_nonneg_ne_neg_fn(f);
    return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), al_list(f1), xa_air_mod_attrs(m)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_has_fix_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if ((!al_is_pair(al_head(fs))) && al_equal(al_str(al_head(fs)), "fix")) {
    return true;
  } else {
    return xa_air_r14du_has_fix_p(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_m8_op_p(auto op, auto m8_m) {
  const auto tg = xa_air_v_op_tag(op);
  return al_or(
    (al_eq(tg, al_sym("var")) && al_has(m8_m, xa_air_v_op_arg1(op))),
    [&]() -> AlVal {
      return al_and(
        al_eq(tg, al_sym("imm-i")),
        [&]() -> AlVal {
          return al_and(
            xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)),
            [&]() -> AlVal {
              return ((xa_air_v_op_arg1(op) & int64_t{7}) == int64_t{0});
            }
          );
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r14du_lim_ok_p(auto op, auto vlen_m) {
  const auto tg = xa_air_v_op_tag(op);
  return al_or(
    (al_eq(tg, al_sym("var")) && al_has(vlen_m, xa_air_v_op_arg1(op))),
    [&]() -> AlVal {
      return al_and(
        al_eq(tg, al_sym("imm-i")),
        [&]() -> AlVal {
          return al_and(
            xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)),
            [&]() -> AlVal {
              return ((xa_air_v_op_arg1(op) >= int64_t{0}) &&
                (xa_air_v_op_arg1(op) <= int64_t{72057594037927936LL}));
            }
          );
        }
      );
    }
  );
}

// local
[[nodiscard]] AlVal xa_air_r14du_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m8_m, auto vlen_m, auto uge_m, auto sub_m, auto sar3_m, auto ult_m, auto add8_m, auto addl_m, auto ult2_m) {
  if (i >= n) {
    return al_list(m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto dty = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))); });
    if (al_is_null(d)) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        vlen_m,
        uge_m,
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if (al_equal(op, "l.val.bits") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_truthy(xa_air_r14du_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vt)))) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(m8_m, d, true),
        vlen_m,
        uge_m,
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if (al_equal(op, "l.shl") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{3}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{63})) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        al_put(m8_m, d, true),
        vlen_m,
        uge_m,
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2})) {
      const auto a0 = al_nth(int64_t{0}, as);
      const auto a1 = al_nth(int64_t{1}, as);
      const auto m81 = al_if((al_truthy(xa_air_r14du_m8_op_p(a0, m8_m)) && al_truthy(xa_air_r14du_m8_op_p(a1, m8_m))), [&]() { return al_put(m8_m, d, true); }, [&]() { return m8_m; });
      const auto sub1 = [&]() -> AlVal {
        if (al_equal(op, "l.sub") &&
          al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_has(vlen_m, xa_air_v_op_arg1(a0)) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
          (xa_air_v_op_arg1(a1) >= int64_t{0}) &&
          (xa_air_v_op_arg1(a1) <= int64_t{1048576})) {
          return al_put(sub_m, d, al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)));
        } else {
          return sub_m;
        }
      }();
      const auto a81 = [&]() -> AlVal {
        if (al_equal(op, "l.add")) {
          if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_has(m8_m, xa_air_v_op_arg1(a0)) &&
            al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) &&
            (xa_air_v_op_arg1(a1) >= int64_t{0}) &&
            (xa_air_v_op_arg1(a1) <= int64_t{8388608}) &&
            ((xa_air_v_op_arg1(a1) & int64_t{7}) == int64_t{0})) {
            return al_put(add8_m, d, al_list(xa_air_v_op_arg1(a0), al_shr(xa_air_v_op_arg1(a1), int64_t{3})));
          } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_has(m8_m, xa_air_v_op_arg1(a1)) &&
            al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
            (xa_air_v_op_arg1(a0) >= int64_t{0}) &&
            (xa_air_v_op_arg1(a0) <= int64_t{8388608}) &&
            ((xa_air_v_op_arg1(a0) & int64_t{7}) == int64_t{0})) {
            return al_put(add8_m, d, al_list(xa_air_v_op_arg1(a1), al_shr(xa_air_v_op_arg1(a0), int64_t{3})));
          } else {
            return add8_m;
          }
        } else {
          return add8_m;
        }
      }();
      const auto al1 = [&]() -> AlVal {
        if (al_equal(op, "l.add")) {
          if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_has(sar3_m, xa_air_v_op_arg1(a0)) &&
            al_truthy(xa_air_r14du_lim_ok_p(a1, vlen_m))) {
            return al_put(addl_m, d, al_list(xa_air_v_op_arg1(a0), a1));
          } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_has(sar3_m, xa_air_v_op_arg1(a1)) &&
            al_truthy(xa_air_r14du_lim_ok_p(a0, vlen_m))) {
            return al_put(addl_m, d, al_list(xa_air_v_op_arg1(a1), a0));
          } else {
            return addl_m;
          }
        } else {
          return addl_m;
        }
      }();
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m81,
        vlen_m,
        uge_m,
        sub1,
        sar3_m,
        ult_m,
        a81,
        al1,
        ult2_m
      );
    } else if (al_equal(op, "l.uge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(vlen_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        vlen_m,
        al_put(uge_m, d, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)))),
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if (al_equal(op, "l.select") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(uge_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_has(sub_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
      al_equal(al_get(uge_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))), al_get(sub_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{0})) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        al_put(vlen_m, d, true),
        uge_m,
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if (al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(m8_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        vlen_m,
        uge_m,
        sub_m,
        al_put(sar3_m, d, xa_air_v_op_arg1(al_nth(int64_t{0}, as))),
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    } else if (al_equal(op, "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
      const auto a0nm = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto o1 = al_nth(int64_t{1}, as);
      const auto u1 = al_if((al_has(sar3_m, a0nm) && al_truthy(xa_air_r14du_lim_ok_p(o1, vlen_m))), [&]() { return al_put(ult_m, d, al_list(al_get(sar3_m, a0nm), a0nm, o1)); }, [&]() { return ult_m; });
      const auto al = al_get(addl_m, a0nm);
      const auto u2 = al_if(((!al_is_null(al)) && al_equal(al_nth(int64_t{1}, al), o1)), [&]() { return al_put(ult2_m, d, al); }, [&]() { return ult2_m; });
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        vlen_m,
        uge_m,
        sub_m,
        sar3_m,
        u1,
        add8_m,
        addl_m,
        u2
      );
    } else {
      return xa_air_r14du_scan_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        m8_m,
        vlen_m,
        uge_m,
        sub_m,
        sar3_m,
        ult_m,
        add8_m,
        addl_m,
        ult2_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_scan_rpo(auto rpo, std::vector<AlVal> blks, auto vt, auto m8_m, auto vlen_m, auto uge_m, auto sub_m, auto sar3_m, auto ult_m, auto add8_m, auto addl_m, auto ult2_m) {
  if (al_is_null(rpo)) {
    return al_list(ult_m, add8_m, ult2_m);
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, al_head(rpo)));
    const auto r = xa_air_r14du_scan_iv(
      iv,
      int64_t{0},
      al_len(iv),
      vt,
      m8_m,
      vlen_m,
      uge_m,
      sub_m,
      sar3_m,
      ult_m,
      add8_m,
      addl_m,
      ult2_m
    );
    return xa_air_r14du_scan_rpo(
      al_tail(rpo),
      blks,
      vt,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r),
      al_nth(int64_t{6}, r),
      al_nth(int64_t{7}, r),
      al_nth(int64_t{8}, r)
    );
  }
}

/// Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`!
// local
[[nodiscard]] AlVal xa_air_r14du_neg_diamond_p(int64_t p, int64_t b, std::string bnm, auto rf, std::vector<AlVal> blks, auto bi, auto pc, auto ult2_m, std::string snm, auto nop) {
  const auto nnm = al_str(xa_air_v_op_arg1(rf));
  const auto neg = al_get(bi, nnm);
  if (al_is_null(neg) ||
    (neg == b) ||
    (neg == p) ||
    (b == p) ||
    (!(al_equal(al_get(pc, neg), int64_t{1}))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "handler")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, neg)), "handler"))) {
    return nullptr;
  } else {
    const auto ntm = xa_air_blk_term(al_vec_ref(blks, neg));
    if (al_is_null(ntm) ||
      (!(al_equal(al_str(xa_air_term_op(ntm)), "br"))) ||
      (!(xa_list_len(xa_air_term_args(ntm)) == int64_t{3}))) {
      return nullptr;
    } else {
      const auto nas = xa_air_term_args(ntm);
      const auto c2 = al_nth(int64_t{0}, nas);
      const auto t2 = al_nth(int64_t{1}, nas);
      const auto f2 = al_nth(int64_t{2}, nas);
      return (al_eq(xa_air_v_op_tag(c2), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(t2), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(f2), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(t2)), bnm) &&
        (!(al_equal(al_str(xa_air_v_op_arg1(f2)), bnm))) &&
        al_equal(al_get(ult2_m, xa_air_v_op_arg1(c2)), al_list(snm, nop)));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_add_dom(auto dm, std::string xnm, std::string snm, auto add8_m) {
  const auto d1 = al_put(dm, xnm, al_cons(snm, int64_t{0}));
  const auto ent = al_get(add8_m, xnm);
  if (al_is_null(ent) || al_has(d1, al_nth(int64_t{0}, ent))) {
    return d1;
  } else {
    return al_put(d1, al_nth(int64_t{0}, ent), al_cons(snm, al_nth(int64_t{1}, ent)));
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_rw_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto nn_m, auto bd_m, auto add8_m, auto frefs, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d = xa_air_r4_one_dst(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto dty = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))); });
    const auto clean = ((!al_is_null(d)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (!(al_has(frefs, d))));
    if (al_truthy(clean) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_truthy([&]() -> AlVal {
        const auto ent = al_get(add8_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        return ((!al_is_null(ent)) && al_has(bd_m, al_nth(int64_t{0}, ent)));
      }())) {
      const auto ent = al_get(add8_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto pr = al_get(bd_m, al_nth(int64_t{0}, ent));
      const auto s = al_head(pr);
      const auto dk = al_fx_sub(al_nth(int64_t{1}, ent), al_tail(pr));
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("var"), s), al_list(al_sym("imm-i"), dk)),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r14du_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn_m,
        bd_m,
        add8_m,
        frefs,
        al_cons(ni, acc),
        true
      );
    } else if (al_truthy(clean) &&
      al_equal(op, "l.ge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), vt)), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto a = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        const auto p0 = al_get(nn_m, a);
        const auto ent = al_get(add8_m, a);
        return al_or(
          ((!al_is_null(p0)) && (al_tail(p0) == int64_t{0})),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(ent)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto px = al_get(nn_m, al_nth(int64_t{0}, ent));
                  return ((!al_is_null(px)) && (al_nth(int64_t{1}, ent) >= al_tail(px)));
                }();
              }
            );
          }
        );
      }())) {
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r14du_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn_m,
        bd_m,
        add8_m,
        frefs,
        al_cons(ni, acc),
        true
      );
    } else {
      return xa_air_r14du_rw_iv(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nn_m,
        bd_m,
        add8_m,
        frefs,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r14du_walk_rpo(auto rpo, std::vector<AlVal> blks, auto bi, auto idom, auto pc, auto vt, auto ult_m, auto ult2_m, auto add8_m, auto frefs, auto nn_ms, auto bd_ms, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(edits, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    const auto bnm = al_str(xa_air_blk_name(blk));
    const auto p = al_if((b == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r13_idom_get(idom, b); });
    const auto nn0 = [&]() -> AlVal {
      if ((b == int64_t{0}) || al_is_null(p) || (p < int64_t{0})) {
        return AlMap{};
      } else {
        const auto m = al_get(nn_ms, p);
        if (al_is_null(m)) {
          return AlMap{};
        } else {
          return m;
        }
      }
    }();
    const auto bd0 = [&]() -> AlVal {
      if ((b == int64_t{0}) || al_is_null(p) || (p < int64_t{0})) {
        return AlMap{};
      } else {
        const auto m = al_get(bd_ms, p);
        if (al_is_null(m)) {
          return AlMap{};
        } else {
          return m;
        }
      }
    }();
    const auto pbv = al_get(pc, b);
    const auto ptm = [&]() -> AlVal {
      if ((b > int64_t{0}) &&
        (!al_is_null(p)) &&
        (p >= int64_t{0}) &&
        (al_equal(pbv, int64_t{1}) || al_equal(pbv, int64_t{2}))) {
        return xa_air_blk_term(al_vec_ref(blks, p));
      } else {
        return nullptr;
      }
    }();
    const auto hit = [&]() -> AlVal {
      if ((!al_is_null(ptm)) &&
        al_equal(al_str(xa_air_term_op(ptm)), "br") &&
        (xa_list_len(xa_air_term_args(ptm)) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(ptm))), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_term_args(ptm))), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_term_args(ptm))), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_term_args(ptm)))), bnm) &&
        (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_term_args(ptm)))), bnm)))) {
        return al_get(ult_m, xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_term_args(ptm))));
      } else {
        return nullptr;
      }
    }();
    const auto nn1 = [&]() -> AlVal {
      if ((!al_is_null(hit)) &&
        al_equal(pbv, int64_t{1}) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
        return xa_air_r14du_add_dom(nn0, al_nth(int64_t{0}, hit), al_nth(int64_t{1}, hit), add8_m);
      } else {
        return nn0;
      }
    }();
    const auto bd1 = [&]() -> AlVal {
      if ((!al_is_null(hit)) &&
        al_equal(pbv, int64_t{1}) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
        return xa_air_r14du_add_dom(bd0, al_nth(int64_t{0}, hit), al_nth(int64_t{1}, hit), add8_m);
      } else if ((!al_is_null(hit)) &&
        al_equal(pbv, int64_t{2}) &&
        al_truthy(xa_air_r14du_neg_diamond_p(
          p,
          b,
          bnm,
          al_nth(int64_t{2}, xa_air_term_args(ptm)),
          blks,
          bi,
          pc,
          ult2_m,
          al_nth(int64_t{1}, hit),
          al_nth(int64_t{2}, hit)
        ))) {
        return xa_air_r14du_add_dom(bd0, al_nth(int64_t{0}, hit), al_nth(int64_t{1}, hit), add8_m);
      } else {
        return bd0;
      }
    }();
    const auto iv = xa_air_blk_insts(blk);
    const auto rr = [&]() -> AlVal {
      if ((al_len(nn1) == int64_t{0}) && (al_len(bd1) == int64_t{0})) {
        return al_cons(iv, nullptr);
      } else {
        return xa_air_r14du_rw_iv(
          iv,
          int64_t{0},
          al_len(iv),
          vt,
          nn1,
          bd1,
          add8_m,
          frefs,
          nullptr,
          nullptr
        );
      }
    }();
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_tail(rr))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(rr),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r14du_walk_rpo(
      al_tail(rpo),
      blks,
      bi,
      idom,
      pc,
      vt,
      ult_m,
      ult2_m,
      add8_m,
      frefs,
      al_put(nn_ms, b, nn1),
      al_put(bd_ms, b, bd1),
      ed1,
      al_or(chg, [&]() -> AlVal { return al_tail(rr); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r14_dom_untag_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    if ((nb < int64_t{2}) || (!(al_truthy(xa_air_r4_no_reg_p(blks, int64_t{0}, nb))))) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
        if (al_len(it) > int64_t{0}) {
          return fn;
        } else {
          const auto vl0 = xa_air_r13nn_vlen_blks(blks, int64_t{0}, nb, vt, AlMap{});
          const auto sc = xa_air_r14du_scan_rpo(
            rpo,
            blks,
            vt,
            AlMap{},
            vl0,
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{}
          );
          const auto ult_m = al_nth(int64_t{0}, sc);
          const auto add8_m = al_nth(int64_t{1}, sc);
          const auto ult2_m = al_nth(int64_t{2}, sc);
          if (al_len(ult_m) == int64_t{0}) {
            return fn;
          } else {
            const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
            const auto frefs = xa_air_uiv_fact_refs(
              fn,
              blks,
              int64_t{0},
              nb,
              xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
            );
            const auto wr = xa_air_r14du_walk_rpo(
              rpo,
              blks,
              bi,
              idom,
              pc,
              vt,
              ult_m,
              ult2_m,
              add8_m,
              frefs,
              AlMap{},
              AlMap{},
              AlMap{},
              nullptr
            );
            if (!al_truthy(al_tail(wr))) {
              return fn;
            } else {
              return xa_air_opt_l_cfg_dce(
                xa_air_opt_l_fn_core(
                  xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_head(wr), nullptr)
                  )
                )
              );
            }
          }
        }
      }
    }
  }
}

/// Direct AIR-L text harness for R14-2 soundness unit tests.
[[nodiscard]] AlVal xa_air_opt_r14_dom_untag_text(std::string src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto f = al_head(xa_air_mod_funcs(m));
    const auto f1 = xa_air_opt_r14_dom_untag_fn(f);
    return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), al_list(f1), xa_air_mod_attrs(m)));
  }
}

/// Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests.
[[nodiscard]] AlVal xa_air_opt_r13_scale_guard_text(std::string src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto f = al_head(xa_air_mod_funcs(m));
    const auto f1 = xa_air_opt_r13_scale_guard_fn(f);
    return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), al_list(f1), xa_air_mod_attrs(m)));
  }
}

[[nodiscard]] AlVal xa_air_opt_r6_post_fn(auto fn) {
  const auto fdu0 = xa_air_opt_r14_dom_untag_fn(fn);
  const auto fdu = [&]() -> AlVal {
    if (al_eq(fdu0, fn)) {
      return fn;
    } else {
      const auto u = xa_air_opt_r5_untag_affine_fn(fdu0);
      return xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, int64_t{16}))));
    }
  }();
  const auto f0a = xa_air_opt_r12_unbox_fix_sel_fn(fdu);
  const auto f0b = xa_air_opt_r12_unbox_nil_mparam_fn(f0a);
  const auto f0 = xa_air_opt_r11_untag_cmp_fn(f0b);
  const auto f1 = xa_air_opt_r10_unbox_fix_mparam_fn(f0);
  const auto f2 = xa_air_opt_r9_untag_mparam_fn(f1);
  const auto f3 = xa_air_opt_r9_tail_dup_fn(f2);
  const auto f3b = xa_air_opt_r11_i32_sext_shl_fn(f3);
  const auto f4 = xa_air_opt_r9_loadx_fast_fn(f3b);
  return f4;
}

/// Post-module-IPA final CFG cleanup (`R10-B2` hot `l.ult` threading + `R10-B1` ALU sinking ->
/// `R11-1` untag-cmp -> `R13-1` scale-guard -> `R13-2` nonneg-ne-neg + loop-header guard bypass):
/// runs strictly AFTER `xa-air-r6m-rounds` so length-preservation proofs on single-pred store guards stay intact!
[[nodiscard]] AlVal xa_air_opt_r10_post_mod_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto f1 = xa_air_opt_r10_sink_edge_alu_fn(xa_air_opt_r10_thread_hot_ult_fn(fn));
    const auto f1b = xa_air_opt_r11_untag_cmp_fn(f1);
    const auto f2 = xa_air_opt_r13_scale_guard_fn(f1b);
    const auto f3 = xa_air_opt_r17_post_mod_fn(xa_air_opt_r13_nonneg_ne_neg_fn(f2));
    return xa_air_opt_r10_post_mod_fns(al_tail(fns), al_cons(f3, acc));
  }
}

/// Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions!
[[nodiscard]] AlVal xa_air_opt_r6_post_r4uf_fn(auto fn) {
  const auto u = xa_air_opt_r5_untag_affine_fn(fn);
  if (al_eq(u, fn)) {
    return fn;
  } else {
    return xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, int64_t{16}))));
  }
}

/// Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`).
// local
[[nodiscard]] AlVal xa_air_opt_r6_post_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r6_post_fns(al_tail(fns), al_cons(xa_air_opt_r6_post_fn(al_head(fns)), acc));
  }
}

/// Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text.
[[nodiscard]] AlVal xa_air_opt_r6_post_air_str(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cat("ERR:", al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto fns1 = xa_air_opt_r6_post_fns(xa_air_mod_funcs(m), nullptr);
    return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)));
  }
}

/// Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text.
[[nodiscard]] AlVal xa_air_opt_r10_post_air_str(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cat("ERR:", al_str(al_tail(pr)));
  } else {
    const auto m = al_tail(pr);
    const auto fns1 = xa_air_opt_r10_post_mod_fns(xa_air_mod_funcs(m), nullptr);
    return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)));
  }
}

