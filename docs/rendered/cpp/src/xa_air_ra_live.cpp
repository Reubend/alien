// [Alien pure view (cpp) | 234 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_ra_pa_rep(auto x, auto k, auto acc);
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_st_flags(auto bs, auto base, std::vector<int64_t> st);
[[nodiscard]] AlVal xa_air_ra_liv_vregs_lim_ok_p(auto vregs, auto i, auto n, auto lim);
[[nodiscard]] AlVal xa_air_ra_iv_walk_inst_full(std::vector<AlVal> minsts, int64_t i, int64_t n, int64_t blk_start, int64_t bid, auto id_map, auto astk, auto st_p, auto spans, auto fixed_ev, auto tied_ev, auto arena_m, auto cand, auto flag_open, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc, auto csp_acc, auto soft_acc, auto dlist, auto cand_l, auto x64_p, auto cold_p, auto tied2_ev);
[[nodiscard]] AlVal xa_air_ra_op_hint_kind(auto op, auto x64_p, auto one_use_p);
[[nodiscard]] AlVal xa_air_ra_iv_copy_hint(auto uses, auto defs, auto tied_ev);
[[nodiscard]] AlVal xa_air_ra_csp_insts(auto minsts, auto i, auto n, auto blk_start, auto acc);
[[nodiscard]] AlVal xa_air_ra_rngl_close_ins_fast(auto a, auto bs, auto rng);
[[nodiscard]] AlVal xa_air_ra_rngd_blks(auto rord, int64_t nv, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr);
[[nodiscard]] AlVal xa_air_ra_rng_final(auto ent);
[[nodiscard]] AlVal xa_air_ra_xq_csps_scan(auto cv, auto k, auto hi, auto acc);
[[nodiscard]] AlVal xa_air_ra_build_intervals_tgt(auto mfn, auto order, auto live_in, auto live_out, auto single_blk_p, auto target);

/// Extracts all vreg IDs from a MIR operand list for per-block use/def scanning.
[[nodiscard]] AlVal xa_air_ra_liv_opnds_vids(auto opnds, auto acc) {
  if (al_is_null(opnds)) {
    return acc;
  } else {
    return xa_air_ra_liv_opnds_vids(al_tail(opnds), al_cons(al_at_c<1>(al_head(opnds)), acc));
  }
}

/// Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list.
[[nodiscard]] AlVal xa_air_ra_liv_scan_use_opnds(auto opnds, auto def_m, auto use_m, auto use_acc) {
  if (al_is_null(opnds)) {
    return al_cons(use_m, use_acc);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!(al_has(def_m, v))) && (!(al_has(use_m, v)))) {
      return xa_air_ra_liv_scan_use_opnds(
        al_tail(opnds),
        def_m,
        al_put(use_m, v, true),
        al_cons(v, use_acc)
      );
    } else {
      return xa_air_ra_liv_scan_use_opnds(al_tail(opnds), def_m, use_m, use_acc);
    }
  }
}

/// Records block definitions directly from MIR def operands without allocating an intermediate vid list.
[[nodiscard]] AlVal xa_air_ra_liv_scan_def_opnds(auto opnds, auto def_m, auto def_acc) {
  if (al_is_null(opnds)) {
    return al_cons(def_m, def_acc);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if (!(al_has(def_m, v))) {
      return xa_air_ra_liv_scan_def_opnds(
        al_tail(opnds),
        al_put(def_m, v, true),
        al_cons(v, def_acc)
      );
    } else {
      return xa_air_ra_liv_scan_def_opnds(al_tail(opnds), def_m, def_acc);
    }
  }
}

/// Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward.
[[nodiscard]] AlVal xa_air_ra_liv_blk_ud_insts(auto minsts, auto i, auto n, auto use_m, auto def_m, auto use_acc, auto def_acc) {
  if (i >= n) {
    return al_cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc));
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto r1 = xa_air_ra_liv_scan_use_opnds(al_at_c<1>(mi), def_m, use_m, use_acc);
    const auto r2 = xa_air_ra_liv_scan_def_opnds(al_at_c<2>(mi), def_m, def_acc);
    return xa_air_ra_liv_blk_ud_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      al_head(r1),
      al_head(r2),
      al_tail(r1),
      al_tail(r2)
    );
  }
}

/// Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`.
[[nodiscard]] AlVal xa_air_ra_liv_small_uses(auto opnds, auto defs, auto acc) {
  if (al_is_null(opnds)) {
    return acc;
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    return xa_air_ra_liv_small_uses(
      al_tail(opnds),
      defs,
      al_if(al_truthy(xa_air_l_dual_has_ix_p(v, defs)), [&]() { return acc; }, [&]() { return al_cons(v, acc); })
    );
  }
}

/// Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
/// test beats map updates); the final sorted sets are identical.
[[nodiscard]] AlVal xa_air_ra_liv_small_ud_insts(auto minsts, auto i, auto n, auto use_acc, auto def_acc) {
  if (i >= n) {
    return al_cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc));
  } else {
    const auto mi = al_vec_ref(minsts, i);
    return xa_air_ra_liv_small_ud_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_liv_small_uses(al_at_c<1>(mi), def_acc, use_acc),
      xa_air_ra_liv_opnds_vids(al_at_c<2>(mi), def_acc)
    );
  }
}

/// Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
/// xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
[[nodiscard]] AlVal xa_air_ra_liv_bs_scan_uses(auto opnds, auto lim, auto def_s, auto use_s, auto use_acc) {
  if (al_is_null(opnds)) {
    return al_cons(use_s, use_acc);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= lim)) {
      return nullptr;
    } else if (al_truthy(xa_air_ra_bset_has(def_s, v)) || al_truthy(xa_air_ra_bset_has(use_s, v))) {
      return xa_air_ra_liv_bs_scan_uses(al_tail(opnds), lim, def_s, use_s, use_acc);
    } else {
      return xa_air_ra_liv_bs_scan_uses(
        al_tail(opnds),
        lim,
        def_s,
        xa_air_ra_bset_add(use_s, v),
        al_cons(v, use_acc)
      );
    }
  }
}

/// Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id.
[[nodiscard]] AlVal xa_air_ra_liv_bs_scan_defs(auto opnds, auto lim, auto def_s, auto def_acc) {
  if (al_is_null(opnds)) {
    return al_cons(def_s, def_acc);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= lim)) {
      return nullptr;
    } else if (al_truthy(xa_air_ra_bset_has(def_s, v))) {
      return xa_air_ra_liv_bs_scan_defs(al_tail(opnds), lim, def_s, def_acc);
    } else {
      return xa_air_ra_liv_bs_scan_defs(
        al_tail(opnds),
        lim,
        xa_air_ra_bset_add(def_s, v),
        al_cons(v, def_acc)
      );
    }
  }
}

/// Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
/// operand id falls outside `0..lim-1`.
[[nodiscard]] AlVal xa_air_ra_liv_bs_ud_insts(auto minsts, auto i, auto n, auto lim, auto use_s, auto def_s, auto use_acc, auto def_acc) {
  if (i >= n) {
    return al_cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc));
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto r1 = xa_air_ra_liv_bs_scan_uses(al_at_c<1>(mi), lim, def_s, use_s, use_acc);
    if (al_is_null(r1)) {
      return nullptr;
    } else {
      const auto r2 = xa_air_ra_liv_bs_scan_defs(al_at_c<2>(mi), lim, def_s, def_acc);
      if (al_is_null(r2)) {
        return nullptr;
      } else {
        return xa_air_ra_liv_bs_ud_insts(
          minsts,
          al_fx_add(i, int64_t{1}),
          n,
          lim,
          al_head(r1),
          al_head(r2),
          al_tail(r1),
          al_tail(r2)
        );
      }
    }
  }
}

/// A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
/// vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
[[nodiscard]] AlVal xa_air_ra_liv_blk_ud(auto minsts, auto lim) {
  const auto n = al_len(minsts);
  if (n <= int64_t{12}) {
    return xa_air_ra_liv_small_ud_insts(minsts, int64_t{0}, n, nullptr, nullptr);
  } else {
    const auto r = [&]() -> AlVal {
      if (lim > int64_t{0}) {
        return xa_air_ra_liv_bs_ud_insts(
          minsts,
          int64_t{0},
          n,
          lim,
          xa_air_ra_bset_new(lim),
          xa_air_ra_bset_new(lim),
          nullptr,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(r)) {
      return xa_air_ra_liv_blk_ud_insts(minsts, int64_t{0}, n, AlMap{}, AlMap{}, nullptr, nullptr);
    } else {
      return r;
    }
  }
}

/// Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge.
[[nodiscard]] AlVal xa_air_ra_liv_ec_srcs(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    return xa_air_ra_liv_ec_srcs(al_tail(pairs), al_cons(al_tail(al_head(pairs)), acc));
  }
}

/// Value of integer key `k` in association list `al`, or nil.
[[nodiscard]] AlVal xa_air_ra_alist_get_int(auto k, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_head(al_head(al)) == k) {
    return al_tail(al_head(al));
  } else {
    return xa_air_ra_alist_get_int(k, al_tail(al));
  }
}

/// Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands).
[[nodiscard]] AlVal xa_air_ra_alist_put_int(auto k, auto v, auto al, auto acc) {
  if (al_is_null(al)) {
    return al_cons(al_cons(k, v), al_reverse(acc));
  } else if (al_head(al_head(al)) == k) {
    return xa_rev_prepend(acc, al_cons(al_cons(k, v), al_tail(al)));
  } else {
    return xa_air_ra_alist_put_int(k, v, al_tail(al), al_cons(al_head(al), acc));
  }
}

/// Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
/// successors, so a list beats a map).
[[nodiscard]] AlVal xa_air_ra_liv_ec_map_loop(auto ecs, auto ec_map) {
  if (al_is_null(ecs)) {
    return ec_map;
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const auto srcs = xa_air_ra_iset_from_list(xa_air_ra_liv_ec_srcs(al_nth(int64_t{1}, e), nullptr));
    const auto prev = xa_air_ra_alist_get_int(sbid, ec_map);
    const auto merged = al_if(al_is_null(prev), [&]() { return srcs; }, [&]() { return xa_air_ra_iset_union(prev, srcs); });
    return xa_air_ra_liv_ec_map_loop(
      al_tail(ecs),
      xa_air_ra_alist_put_int(sbid, merged, ec_map, nullptr)
    );
  }
}

/// Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries.
[[nodiscard]] AlVal xa_air_ra_lp_nsucc(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_ra_lp_nsucc(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, xa_list_len(al_at_c<5>(al_vec_ref(blks, i))))
    );
  }
}

/// Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lp_count_succs(auto succs, auto b1, auto n, std::vector<int64_t> pv) {
  if (al_is_null(succs)) {
    return pv;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n) && (!(al_vec_ref(pv, al_fx_add(n, s)) == b1))) {
      return xa_air_ra_lp_count_succs(
        al_tail(succs),
        b1,
        n,
        al_vec_set(al_vec_set(pv, s, al_fx_add(al_vec_ref(pv, s), int64_t{1})), al_fx_add(n, s), b1)
      );
    } else {
      return xa_air_ra_lp_count_succs(al_tail(succs), b1, n, pv);
    }
  }
}

/// Predecessor counts from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lp_count(auto blks, auto i, auto n, std::vector<int64_t> pv) {
  if (i >= n) {
    return pv;
  } else {
    return xa_air_ra_lp_count(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_lp_count_succs(
        al_at_c<5>(al_vec_ref(blks, i)),
        al_fx_add(i, int64_t{1}),
        n,
        pv
      )
    );
  }
}

/// Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch.
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lp_starts(std::vector<int64_t> pv, auto i, auto n, auto acc) {
  if (i >= n) {
    return pv;
  } else {
    const auto c = al_vec_ref(pv, i);
    return xa_air_ra_lp_starts(
      al_vec_set(al_vec_set(pv, i, acc), al_fx_add(n, i), int64_t{0}),
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, c)
    );
  }
}

/// Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry).
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lp_fill_succs(auto succs, auto b1, auto n, std::vector<int64_t> pv) {
  if (al_is_null(succs)) {
    return pv;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n) && (!(al_vec_ref(pv, al_fx_add(n, s)) == b1))) {
      const auto k = al_vec_ref(pv, s);
      return xa_air_ra_lp_fill_succs(
        al_tail(succs),
        b1,
        n,
        al_vec_set(al_vec_set(al_vec_set(pv, al_fx_add(al_fx_mul(int64_t{2}, n), k), al_fx_sub(b1, int64_t{1})), s, al_fx_add(k, int64_t{1})), al_fx_add(n, s), b1)
      );
    } else {
      return xa_air_ra_lp_fill_succs(al_tail(succs), b1, n, pv);
    }
  }
}

/// Fills the predecessor entries from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lp_fill(auto blks, auto i, auto n, std::vector<int64_t> pv) {
  if (i >= n) {
    return pv;
  } else {
    return xa_air_ra_lp_fill(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_lp_fill_succs(
        al_at_c<5>(al_vec_ref(blks, i)),
        al_fx_add(i, int64_t{1}),
        n,
        pv
      )
    );
  }
}

/// Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
/// (`seen`: the successors emitted for `b` so far).
[[nodiscard]] AlVal xa_air_ra_lp_edges_succs(auto succs, auto b, auto n, auto seen, auto acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n) && (!(al_truthy(xa_air_l_dual_has_ix_p(s, seen))))) {
      return xa_air_ra_lp_edges_succs(
        al_tail(succs),
        b,
        n,
        al_cons(s, seen),
        al_cons(al_cons(s, b), acc)
      );
    } else {
      return xa_air_ra_lp_edges_succs(al_tail(succs), b, n, seen, acc);
    }
  }
}

/// The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done).
[[nodiscard]] AlVal xa_air_ra_lp_edges(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_lp_edges(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_lp_edges_succs(al_at_c<5>(al_vec_ref(blks, i)), i, n, nullptr, acc)
    );
  }
}

/// Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`.
[[nodiscard]] AlVal xa_air_ra_lp_dat(auto es, auto acc, auto tail) {
  if (al_is_null(es)) {
    return xa_rev_prepend(acc, tail);
  } else {
    return xa_air_ra_lp_dat(al_tail(es), al_cons(al_tail(al_head(es)), acc), tail);
  }
}

/// Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
/// ends so far), consed onto `tail`.
[[nodiscard]] AlVal xa_air_ra_lp_ends(auto es, auto s, auto n, auto k, auto acc, auto tail) {
  if (s >= n) {
    return xa_rev_prepend(acc, tail);
  } else if (al_is_pair(es) && (al_head(al_head(es)) == s)) {
    return xa_air_ra_lp_ends(al_tail(es), s, n, al_fx_add(k, int64_t{1}), acc, tail);
  } else {
    return xa_air_ra_lp_ends(es, al_fx_add(s, int64_t{1}), n, k, al_cons(k, acc), tail);
  }
}

/// Predecessor table of the `n` blocks of `blks` (see the section comment).
[[nodiscard]] AlVal xa_air_ra_liv_preds_pv(auto blks, auto n) {
  const auto nsucc = xa_air_ra_lp_nsucc(blks, int64_t{0}, n, int64_t{0});
  if ((nsucc > int64_t{6}) && (al_fx_add(al_fx_mul(int64_t{2}, n), nsucc) <= int64_t{4000})) {
    return xa_air_ra_lp_fill(
      blks,
      int64_t{0},
      n,
      xa_air_ra_lp_starts(
        xa_air_ra_lp_count(
          blks,
          int64_t{0},
          n,
          al_i64_vec_make(al_fx_add(al_fx_mul(int64_t{2}, n), nsucc), int64_t{0})
        ),
        int64_t{0},
        n,
        int64_t{0}
      )
    );
  } else {
    const auto es = xa_air_ra_sort_car(xa_air_ra_lp_edges(blks, int64_t{0}, n, nullptr));
    return al_i64_vec_from_list(xa_air_ra_lp_ends(
      es,
      int64_t{0},
      n,
      int64_t{0},
      nullptr,
      xa_air_ra_pa_rep(int64_t{0}, n, xa_air_ra_lp_dat(es, nullptr, nullptr))
    ));
  }
}

/// Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`.
[[nodiscard]] AlVal xa_air_ra_lp_start(auto pv, auto b) {
  if (b == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_vec_ref(pv, al_fx_sub(b, int64_t{1}));
  }
}

/// In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add).
// local
// !unique: w: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_bset_fill(auto bs, std::vector<int64_t> w) {
  if (al_is_null(bs)) {
    return w;
  } else {
    const auto b = al_head(bs);
    const auto k = al_shr(b, int64_t{5});
    return xa_air_ra_bset_fill(
      al_tail(bs),
      al_vec_set(w, k, (al_vec_ref(w, k) | al_shl(int64_t{1}, (b & int64_t{31}))))
    );
  }
}

/// Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
/// copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
[[nodiscard]] AlVal xa_air_ra_pa_new(auto n) {
  return xa_air_list_to_vec(
    xa_air_ra_pa_rep(
      xa_air_list_to_vec(xa_air_w13b_n_nils(int64_t{32}, nullptr)),
      al_shr(al_fx_add(n, int64_t{31}), int64_t{5}),
      nullptr
    )
  );
}

/// `k` copies of `x` consed onto `acc`.
[[nodiscard]] AlVal xa_air_ra_pa_rep(auto x, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_ra_pa_rep(x, al_fx_sub(k, int64_t{1}), al_cons(x, acc));
  }
}

/// Entry `i` of persistent array `pa`.
[[nodiscard]] AlVal xa_air_ra_pa_ref(auto pa, auto i) {
  return al_vec_ref(al_vec_ref(pa, al_shr(i, int64_t{5})), (i & int64_t{31}));
}

/// Persistent array `pa` with entry `i` set to `v`.
[[nodiscard]] AlVal xa_air_ra_pa_set(auto pa, auto i, auto v) {
  const auto c = al_shr(i, int64_t{5});
  return al_vec_set(pa, c, al_vec_set(al_vec_ref(pa, c), (i & int64_t{31}), v));
}

/// Block-indexed vector of the entries `[i, n)` of persistent array `pa`.
[[nodiscard]] AlVal xa_air_ra_pa_to_vec(auto pa, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ra_pa_to_vec(
      pa,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_ra_pa_ref(pa, i), acc)
    );
  }
}

/// Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
/// bound of the block-set use/def scan, 0 for maps).
[[nodiscard]] AlVal xa_air_ra_liv_precompute_loop(auto blks, auto i, auto nblks, auto lim, auto use_acc, auto def_acc, auto param_acc, auto ec_acc) {
  if (i >= nblks) {
    return al_list(
      xa_air_list_to_vec(al_reverse(use_acc)),
      xa_air_list_to_vec(al_reverse(def_acc)),
      xa_air_list_to_vec(al_reverse(param_acc)),
      xa_air_list_to_vec(al_reverse(ec_acc))
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto ud = xa_air_ra_liv_blk_ud(minsts, lim);
    const auto p_iset = xa_air_ra_iset_from_list(al_at_c<3>(blk));
    const auto ec_map = xa_air_ra_liv_ec_map_loop(al_at_c<6>(blk), nullptr);
    return xa_air_ra_liv_precompute_loop(
      blks,
      al_fx_add(i, int64_t{1}),
      nblks,
      lim,
      al_cons(al_head(ud), use_acc),
      al_cons(al_tail(ud), def_acc),
      al_cons(p_iset, param_acc),
      al_cons(ec_map, ec_acc)
    );
  }
}

/// Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
/// blocks, else a block-set word vector (xa-air-ra-bset-has).
[[nodiscard]] AlVal xa_air_ra_liv_wl_init(auto bs, auto nblks) {
  if (nblks <= int64_t{60}) {
    return xa_air_ra_bm_from_list_loop(bs, int64_t{0});
  } else {
    return xa_air_ra_bset_fill(
      bs,
      al_i64_vec_make(al_fx_add(al_shr(nblks, int64_t{5}), int64_t{1}), int64_t{0})
    );
  }
}

/// Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
/// `(cons q in-wl)`.
[[nodiscard]] AlVal xa_air_ra_liv_q_push_pv(auto pv, auto base, auto k, auto e, auto q, auto in_wl) {
  if (k >= e) {
    return al_cons(q, in_wl);
  } else {
    const auto b = al_vec_ref(pv, al_fx_add(base, k));
    if (al_truthy(xa_air_ra_bset_has(in_wl, b))) {
      return xa_air_ra_liv_q_push_pv(pv, base, al_fx_add(k, int64_t{1}), e, q, in_wl);
    } else {
      return xa_air_ra_liv_q_push_pv(
        pv,
        base,
        al_fx_add(k, int64_t{1}),
        e,
        xa_air_ra_q_push(b, q),
        xa_air_ra_bset_add(in_wl, b)
      );
    }
  }
}

/// Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
/// (`live-in`: a persistent array, xa-air-ra-pa-ref).
[[nodiscard]] AlVal xa_air_ra_liv_compute_out(auto succs, auto nblks, auto live_in, auto param_vec, auto ec_map, auto acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < nblks)) {
      const auto s_in = xa_air_ra_pa_ref(live_in, s);
      const auto ec_srcs = xa_air_ra_alist_get_int(s, ec_map);
      const auto acc1 = al_if(al_is_null(s_in), [&]() { return acc; }, [&]() { return xa_air_ra_iset_union_diff(acc, s_in, al_vec_ref(param_vec, s)); });
      return xa_air_ra_liv_compute_out(
        al_tail(succs),
        nblks,
        live_in,
        param_vec,
        ec_map,
        al_if(al_is_null(ec_srcs), [&]() { return acc1; }, [&]() { return xa_air_ra_iset_union(acc1, ec_srcs); })
      );
    } else {
      return xa_air_ra_liv_compute_out(al_tail(succs), nblks, live_in, param_vec, ec_map, acc);
    }
  }
}

/// Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
/// cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
[[nodiscard]] AlVal xa_air_ra_liv_wl_loop(auto q, auto in_wl, auto blks, auto nblks, auto use_vec, auto def_vec, auto param_vec, auto ec_vec, auto pv, auto live_in, auto live_out, auto iters, auto max_iters) {
  if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_list(live_in, live_out, iters, nullptr);
  } else if ((max_iters > int64_t{0}) && (iters >= max_iters)) {
    return al_list(live_in, live_out, iters, true);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const auto in_wl1 = xa_air_ra_bset_del(in_wl, bid);
    const auto blk = al_vec_ref(blks, bid);
    const auto new_out = xa_air_ra_liv_compute_out(
      al_at_c<5>(blk),
      nblks,
      live_in,
      param_vec,
      al_vec_ref(ec_vec, bid),
      nullptr
    );
    const auto old_in = xa_air_ra_pa_ref(live_in, bid);
    const auto old_out = xa_air_ra_pa_ref(live_out, bid);
    const auto out_same = xa_air_ra_iset_eq_p(old_out, new_out);
    const auto keep_in = al_and(out_same, [&]() -> AlVal { return (!al_is_null(old_in)); });
    const auto new_in = al_if(al_truthy(keep_in), [&]() { return old_in; }, [&]() { return xa_air_ra_iset_union_diff(al_vec_ref(use_vec, bid), new_out, al_vec_ref(def_vec, bid)); });
    const auto live_out1 = al_if(al_truthy(out_same), [&]() { return live_out; }, [&]() { return xa_air_ra_pa_set(live_out, bid, new_out); });
    if (al_truthy(keep_in) || al_truthy(xa_air_ra_iset_eq_p(old_in, new_in))) {
      return xa_air_ra_liv_wl_loop(
        q1,
        in_wl1,
        blks,
        nblks,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        live_in,
        live_out1,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    } else {
      const auto pr = xa_air_ra_liv_q_push_pv(
        pv,
        al_fx_mul(int64_t{2}, nblks),
        xa_air_ra_lp_start(pv, bid),
        al_vec_ref(pv, bid),
        q1,
        in_wl1
      );
      return xa_air_ra_liv_wl_loop(
        al_head(pr),
        al_tail(pr),
        blks,
        nblks,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        xa_air_ra_pa_set(live_in, bid, new_in),
        live_out1,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    }
  }
}

/// Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
[[nodiscard]] AlVal xa_air_ra_liv_bm_scan_uses(auto opnds, auto def_bm, auto use_bm) {
  if (al_is_null(opnds)) {
    return use_bm;
  } else if (use_bm < int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{60})) {
      return int64_t{-1};
    } else {
      const auto bit = al_shl(int64_t{1}, v);
      if ((def_bm & bit) == int64_t{0}) {
        return xa_air_ra_liv_bm_scan_uses(al_tail(opnds), def_bm, (use_bm | bit));
      } else {
        return xa_air_ra_liv_bm_scan_uses(al_tail(opnds), def_bm, use_bm);
      }
    }
  }
}

/// Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
[[nodiscard]] AlVal xa_air_ra_liv_bm_scan_defs(auto opnds, auto def_bm) {
  if (al_is_null(opnds)) {
    return def_bm;
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{60})) {
      return int64_t{-1};
    } else {
      return xa_air_ra_liv_bm_scan_defs(al_tail(opnds), (def_bm | al_shl(int64_t{1}, v)));
    }
  }
}

/// Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60.
[[nodiscard]] AlVal xa_air_ra_liv_bm_blk_ud_insts(auto minsts, auto i, auto n, auto use_bm, auto def_bm, auto has_a) {
  if (i >= n) {
    return al_list(use_bm, def_bm, has_a);
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ha = al_or(has_a, [&]() -> AlVal { return (!((al_at_c<4>(mi) & int64_t{16}) == int64_t{0})); });
    const auto ubm = xa_air_ra_liv_bm_scan_uses(al_at_c<1>(mi), def_bm, use_bm);
    if (ubm < int64_t{0}) {
      return nullptr;
    } else {
      const auto dbm = xa_air_ra_liv_bm_scan_defs(al_at_c<2>(mi), def_bm);
      if (dbm < int64_t{0}) {
        return nullptr;
      } else {
        return xa_air_ra_liv_bm_blk_ud_insts(minsts, al_fx_add(i, int64_t{1}), n, ubm, dbm, ha);
      }
    }
  }
}

/// Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path.
[[nodiscard]] AlVal xa_air_ra_liv_bm_ec_srcs(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto v = al_tail(al_head(pairs));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{60})) {
      return int64_t{-1};
    } else {
      return xa_air_ra_liv_bm_ec_srcs(al_tail(pairs), (acc | al_shl(int64_t{1}, v)));
    }
  }
}

/// Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
/// returning `nil` if fallback to general sets is needed.
[[nodiscard]] AlVal xa_air_ra_liv_bm_ec_map_loop(auto ecs, auto ec_map) {
  if (al_is_null(ecs)) {
    if (al_is_null(ec_map)) {
      return std::vector<AlVal>{};
    } else {
      return ec_map;
    }
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const auto srcs = xa_air_ra_liv_bm_ec_srcs(al_nth(int64_t{1}, e), int64_t{0});
    if (srcs < int64_t{0}) {
      return nullptr;
    } else {
      const auto prev = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(sbid, ec_map); });
      const auto merged = al_if(al_is_null(prev), [&]() { return srcs; }, [&]() { return (prev | srcs); });
      return xa_air_ra_liv_bm_ec_map_loop(
        al_tail(ecs),
        xa_air_ra_alist_put_int(
          sbid,
          merged,
          al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return ec_map; }),
          nullptr
        )
      );
    }
  }
}

/// Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
[[nodiscard]] AlVal xa_air_ra_liv_bm_precompute_loop(auto blks, auto i, auto nblks, auto use_acc, auto def_acc, auto param_acc, auto ec_acc, auto has_a) {
  if (i >= nblks) {
    return al_list(
      xa_air_list_to_vec(al_reverse(use_acc)),
      xa_air_list_to_vec(al_reverse(def_acc)),
      xa_air_list_to_vec(al_reverse(param_acc)),
      xa_air_list_to_vec(al_reverse(ec_acc)),
      has_a
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto ud = xa_air_ra_liv_bm_blk_ud_insts(
      minsts,
      int64_t{0},
      al_len(minsts),
      int64_t{0},
      int64_t{0},
      has_a
    );
    if (al_is_null(ud)) {
      return nullptr;
    } else {
      const auto p_bm = xa_air_ra_bm_from_list_loop(al_at_c<3>(blk), int64_t{0});
      if (p_bm < int64_t{0}) {
        return nullptr;
      } else {
        const auto ec_map = xa_air_ra_liv_bm_ec_map_loop(al_at_c<6>(blk), nullptr);
        if (al_is_null(ec_map)) {
          return nullptr;
        } else {
          return xa_air_ra_liv_bm_precompute_loop(
            blks,
            al_fx_add(i, int64_t{1}),
            nblks,
            al_cons(al_nth(int64_t{0}, ud), use_acc),
            al_cons(al_nth(int64_t{1}, ud), def_acc),
            al_cons(p_bm, param_acc),
            al_cons(ec_map, ec_acc),
            al_nth(int64_t{2}, ud)
          );
        }
      }
    }
  }
}

/// Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1.
// local
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_st_new(auto bs, auto wl, auto w, auto n) {
  const std::vector<int64_t> st = al_i64_vec_make(al_fx_add(al_fx_add(al_fx_mul(al_fx_mul(int64_t{2}, w), n), n), w), int64_t{0}); // !unique
  if (wl < int64_t{0}) {
    return xa_air_ra_liv_st_flags(bs, al_fx_mul(al_fx_mul(int64_t{2}, w), n), st);
  } else {
    return st;
  }
}

/// Sets the queued flags (base slot `base`) of the blocks of `bs`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_st_flags(auto bs, auto base, std::vector<int64_t> st) {
  if (al_is_null(bs)) {
    return st;
  } else {
    return xa_air_ra_liv_st_flags(
      al_tail(bs),
      base,
      al_vec_set(st, al_fx_add(base, al_head(bs)), int64_t{1})
    );
  }
}

/// Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`).
[[nodiscard]] AlVal xa_air_ra_liv_st_wl(auto bs, auto nblks) {
  if (nblks <= int64_t{60}) {
    const auto b0 = xa_air_ra_bm_from_list_loop(bs, int64_t{0});
    if (b0 < int64_t{0}) {
      return int64_t{-1};
    } else {
      return b0;
    }
  } else {
    return int64_t{-1};
  }
}

/// 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
/// scratch slot `st[3n]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bm_out(auto succs, auto n, auto param_vec, auto ec_map, auto acc, std::vector<int64_t> st) {
  if (al_is_null(succs)) {
    return al_vec_set(st, al_fx_mul(int64_t{3}, n), acc);
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n)) {
      const auto ec0 = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(s, ec_map); });
      const auto edge_live = (xa_air_ra_bm_andnot(al_vec_ref(st, s), al_vec_ref(param_vec, s)) | al_if(al_is_null(ec0), [&]() { return int64_t{0}; }, [&]() { return ec0; }));
      return xa_air_ra_liv_bm_out(al_tail(succs), n, param_vec, ec_map, (acc | edge_live), st);
    } else {
      return xa_air_ra_liv_bm_out(al_tail(succs), n, param_vec, ec_map, acc, st);
    }
  }
}

/// 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item.
// local
// !unique: st: !i64-vec
[[nodiscard]] AlVal xa_air_ra_liv_bm_wl_loop(auto q, auto wl, auto k, auto e, auto blks, auto n, auto use_vec, auto def_vec, auto param_vec, auto ec_vec, auto pv, std::vector<int64_t> st, auto iters, auto max_iters) {
  if (k < e) {
    const auto b = al_vec_ref(pv, al_fx_add(al_fx_mul(int64_t{2}, n), k));
    if (wl >= int64_t{0}) {
      const auto bit = al_shl(int64_t{1}, b);
      if ((wl & bit) == int64_t{0}) {
        return xa_air_ra_liv_bm_wl_loop(
          xa_air_ra_q_push(b, q),
          (wl | bit),
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      } else {
        return xa_air_ra_liv_bm_wl_loop(
          q,
          wl,
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      }
    } else if (al_vec_ref(st, al_fx_add(al_fx_mul(int64_t{2}, n), b)) == int64_t{0}) {
      return xa_air_ra_liv_bm_wl_loop(
        xa_air_ra_q_push(b, q),
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        al_vec_set(st, al_fx_add(al_fx_mul(int64_t{2}, n), b), int64_t{1}),
        iters,
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm_wl_loop(
        q,
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st,
        iters,
        max_iters
      );
    }
  } else if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_list(st, iters, nullptr);
  } else if ((max_iters > int64_t{0}) && (iters >= max_iters)) {
    return al_list(st, iters, true);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const std::vector<int64_t> st1 = al_if((wl < int64_t{0}), [&]() { return al_vec_set(st, al_fx_add(al_fx_mul(int64_t{2}, n), bid), int64_t{0}); }, [&]() { return st; }); // !unique
    const std::vector<int64_t> st2 = xa_air_ra_liv_bm_out(
      al_at_c<5>(al_vec_ref(blks, bid)),
      n,
      param_vec,
      al_vec_ref(ec_vec, bid),
      int64_t{0},
      st1
    ); // !unique
    const auto new_out = al_vec_ref(st2, al_fx_mul(int64_t{3}, n));
    const auto new_in = (al_vec_ref(use_vec, bid) | xa_air_ra_bm_andnot(new_out, al_vec_ref(def_vec, bid)));
    const auto same_in = (new_in == al_vec_ref(st2, bid));
    const std::vector<int64_t> st3 = al_if((al_truthy(same_in) && (new_out == al_vec_ref(st2, al_fx_add(n, bid)))), [&]() { return st2; }, [&]() { return al_vec_set(al_vec_set(st2, bid, new_in), al_fx_add(n, bid), new_out); }); // !unique
    const auto wl1 = al_if((wl < int64_t{0}), [&]() { return wl; }, [&]() { return xa_air_ra_bm_andnot(wl, al_shl(int64_t{1}, bid)); });
    if (al_truthy(same_in)) {
      return xa_air_ra_liv_bm_wl_loop(
        q1,
        wl1,
        int64_t{0},
        int64_t{0},
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st3,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm_wl_loop(
        q1,
        wl1,
        xa_air_ra_lp_start(pv, bid),
        al_vec_ref(pv, bid),
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st3,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    }
  }
}

/// Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass.
[[nodiscard]] AlVal xa_air_ra_liv_bm_decode(auto i, auto n, auto st, auto ins, auto outs) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(ins)), xa_air_list_to_vec(al_reverse(outs)));
  } else {
    return xa_air_ra_liv_bm_decode(
      al_fx_add(i, int64_t{1}),
      n,
      st,
      al_cons(xa_air_ra_bm_to_list(al_vec_ref(st, i)), ins),
      al_cons(xa_air_ra_bm_to_list(al_vec_ref(st, al_fx_add(n, i))), outs)
    );
  }
}

/// General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist.
[[nodiscard]] AlVal xa_air_ra_liveness_general(auto mfn, auto order, auto max_iters) {
  const auto blks = al_at_c<3>(mfn);
  const auto nblks = al_len(blks);
  const auto vregs = al_at_c<2>(mfn);
  const auto nv = al_len(vregs);
  const auto lim = [&]() -> AlVal {
    if ((nv <= int64_t{1024}) &&
      al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, nv))) {
      return nv;
    } else {
      return int64_t{0};
    }
  }();
  const auto pre = xa_air_ra_liv_precompute_loop(
    blks,
    int64_t{0},
    nblks,
    lim,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto init_front = al_reverse(order);
  const auto eff_max = al_if((al_is_int(max_iters) && (max_iters > int64_t{0})), [&]() { return max_iters; }, [&]() { return al_fx_mul(nblks, int64_t{32}); });
  const auto res = xa_air_ra_liv_wl_loop(
    al_cons(init_front, nullptr),
    xa_air_ra_liv_wl_init(init_front, nblks),
    blks,
    nblks,
    al_nth(int64_t{0}, pre),
    al_nth(int64_t{1}, pre),
    al_nth(int64_t{2}, pre),
    al_nth(int64_t{3}, pre),
    xa_air_ra_liv_preds_pv(blks, nblks),
    xa_air_ra_pa_new(nblks),
    xa_air_ra_pa_new(nblks),
    int64_t{0},
    eff_max
  );
  return al_list(
    xa_air_ra_pa_to_vec(al_nth(int64_t{0}, res), int64_t{0}, nblks, nullptr),
    xa_air_ra_pa_to_vec(al_nth(int64_t{1}, res), int64_t{0}, nblks, nullptr),
    al_nth(int64_t{2}, res),
    al_nth(int64_t{3}, res),
    true
  );
}

/// Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies.
[[nodiscard]] AlVal xa_air_ra_liv_vregs_lim_ok_p(auto vregs, auto i, auto n, auto lim) {
  if (i >= n) {
    return true;
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < lim)) {
      return xa_air_ra_liv_vregs_lim_ok_p(vregs, al_fx_add(i, int64_t{1}), n, lim);
    } else {
      return nullptr;
    }
  }
}

/// 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
/// Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_scan_uses(auto opnds, auto d0, auto d1, auto u0, auto u1) {
  if (al_is_null(opnds)) {
    return al_cons(u0, u1);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{120})) {
      return nullptr;
    } else if (v < int64_t{60}) {
      const auto bit = al_shl(int64_t{1}, v);
      return xa_air_ra_liv_bm2_scan_uses(
        al_tail(opnds),
        d0,
        d1,
        al_if(((d0 & bit) == int64_t{0}), [&]() { return (u0 | bit); }, [&]() { return u0; }),
        u1
      );
    } else {
      const auto bit = al_shl(int64_t{1}, al_fx_sub(v, int64_t{60}));
      return xa_air_ra_liv_bm2_scan_uses(
        al_tail(opnds),
        d0,
        d1,
        u0,
        al_if(((d1 & bit) == int64_t{0}), [&]() { return (u1 | bit); }, [&]() { return u1; })
      );
    }
  }
}

/// Scans instruction def operands into a 2-word `(lo . hi)` def bitmask.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_scan_defs(auto opnds, auto d0, auto d1) {
  if (al_is_null(opnds)) {
    return al_cons(d0, d1);
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{120})) {
      return nullptr;
    } else if (v < int64_t{60}) {
      return xa_air_ra_liv_bm2_scan_defs(al_tail(opnds), (d0 | al_shl(int64_t{1}, v)), d1);
    } else {
      return xa_air_ra_liv_bm2_scan_defs(
        al_tail(opnds),
        d0,
        (d1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60})))
      );
    }
  }
}

/// Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_blk_ud(auto minsts, auto i, auto n, auto u0, auto u1, auto d0, auto d1, auto has_a) {
  if (i >= n) {
    return al_list(al_cons(u0, u1), al_cons(d0, d1), has_a);
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ha = al_or(has_a, [&]() -> AlVal { return (!((al_at_c<4>(mi) & int64_t{16}) == int64_t{0})); });
    const auto ur = xa_air_ra_liv_bm2_scan_uses(al_at_c<1>(mi), d0, d1, u0, u1);
    if (al_is_null(ur)) {
      return nullptr;
    } else {
      const auto dr = xa_air_ra_liv_bm2_scan_defs(al_at_c<2>(mi), d0, d1);
      if (al_is_null(dr)) {
        return nullptr;
      } else {
        return xa_air_ra_liv_bm2_blk_ud(
          minsts,
          al_fx_add(i, int64_t{1}),
          n,
          al_head(ur),
          al_tail(ur),
          al_head(dr),
          al_tail(dr),
          ha
        );
      }
    }
  }
}

/// Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
[[nodiscard]] AlVal xa_air_ra_bm2_from_list(auto xs, auto w0, auto w1) {
  if (al_is_null(xs)) {
    return al_cons(w0, w1);
  } else {
    const auto v = al_head(xs);
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{120})) {
      return nullptr;
    } else if (v < int64_t{60}) {
      return xa_air_ra_bm2_from_list(al_tail(xs), (w0 | al_shl(int64_t{1}, v)), w1);
    } else {
      return xa_air_ra_bm2_from_list(
        al_tail(xs),
        w0,
        (w1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60})))
      );
    }
  }
}

/// Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_ec_srcs(auto pairs, auto w0, auto w1) {
  if (al_is_null(pairs)) {
    return al_cons(w0, w1);
  } else {
    const auto v = al_tail(al_head(pairs));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{120})) {
      return nullptr;
    } else if (v < int64_t{60}) {
      return xa_air_ra_liv_bm2_ec_srcs(al_tail(pairs), (w0 | al_shl(int64_t{1}, v)), w1);
    } else {
      return xa_air_ra_liv_bm2_ec_srcs(
        al_tail(pairs),
        w0,
        (w1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60})))
      );
    }
  }
}

/// Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_ec_map(auto ecs, auto ec_map) {
  if (al_is_null(ecs)) {
    if (al_is_null(ec_map)) {
      return std::vector<AlVal>{};
    } else {
      return ec_map;
    }
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const auto srcs = xa_air_ra_liv_bm2_ec_srcs(al_nth(int64_t{1}, e), int64_t{0}, int64_t{0});
    if (al_is_null(srcs)) {
      return nullptr;
    } else {
      const auto prev = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(sbid, ec_map); });
      const auto merged = al_if(al_is_null(prev), [&]() { return srcs; }, [&]() { return al_cons((al_head(prev) | al_head(srcs)), (al_tail(prev) | al_tail(srcs))); });
      return xa_air_ra_liv_bm2_ec_map(
        al_tail(ecs),
        xa_air_ra_alist_put_int(
          sbid,
          merged,
          al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return ec_map; }),
          nullptr
        )
      );
    }
  }
}

/// Precomputes 2-word bitmask tables and arena presence across all blocks; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
[[nodiscard]] AlVal xa_air_ra_liv_bm2_precompute(auto blks, auto i, auto nblks, auto use_acc, auto def_acc, auto param_acc, auto ec_acc, auto has_a) {
  if (i >= nblks) {
    return al_list(
      xa_air_list_to_vec(al_reverse(use_acc)),
      xa_air_list_to_vec(al_reverse(def_acc)),
      xa_air_list_to_vec(al_reverse(param_acc)),
      xa_air_list_to_vec(al_reverse(ec_acc)),
      has_a
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto ud = xa_air_ra_liv_bm2_blk_ud(
      minsts,
      int64_t{0},
      al_len(minsts),
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      has_a
    );
    if (al_is_null(ud)) {
      return nullptr;
    } else {
      const auto p_bm = xa_air_ra_bm2_from_list(al_at_c<3>(blk), int64_t{0}, int64_t{0});
      if (al_is_null(p_bm)) {
        return nullptr;
      } else {
        const auto ec_map = xa_air_ra_liv_bm2_ec_map(al_at_c<6>(blk), nullptr);
        if (al_is_null(ec_map)) {
          return nullptr;
        } else {
          return xa_air_ra_liv_bm2_precompute(
            blks,
            al_fx_add(i, int64_t{1}),
            nblks,
            al_cons(al_nth(int64_t{0}, ud), use_acc),
            al_cons(al_nth(int64_t{1}, ud), def_acc),
            al_cons(p_bm, param_acc),
            al_cons(ec_map, ec_acc),
            al_nth(int64_t{2}, ud)
          );
        }
      }
    }
  }
}

/// 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
/// slots `st[5n]`, `st[5n+1]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bm2_out(auto succs, auto n, auto param_vec, auto ec_map, auto a0, auto a1, std::vector<int64_t> st) {
  if (al_is_null(succs)) {
    return al_vec_set(al_vec_set(st, al_fx_mul(int64_t{5}, n), a0), al_fx_add(al_fx_mul(int64_t{5}, n), int64_t{1}), a1);
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n)) {
      const auto sp = al_vec_ref(param_vec, s);
      const auto ec = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(s, ec_map); });
      const auto e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_fx_mul(int64_t{2}, s)), al_head(sp)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_head(ec); }));
      const auto e1 = (xa_air_ra_bm_andnot(
        al_vec_ref(st, al_fx_add(al_fx_mul(int64_t{2}, s), int64_t{1})),
        al_tail(sp)
      ) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_tail(ec); }));
      return xa_air_ra_liv_bm2_out(al_tail(succs), n, param_vec, ec_map, (a0 | e0), (a1 | e1), st);
    } else {
      return xa_air_ra_liv_bm2_out(al_tail(succs), n, param_vec, ec_map, a0, a1, st);
    }
  }
}

/// 120-bit worklist (see the bitmask solver section comment, W = 2).
// local
// !unique: st: !i64-vec
[[nodiscard]] AlVal xa_air_ra_liv_bm2_wl_loop(auto q, auto wl, auto k, auto e, auto blks, auto n, auto use_vec, auto def_vec, auto param_vec, auto ec_vec, auto pv, std::vector<int64_t> st, auto iters, auto max_iters) {
  if (k < e) {
    const auto b = al_vec_ref(pv, al_fx_add(al_fx_mul(int64_t{2}, n), k));
    if (wl >= int64_t{0}) {
      const auto bit = al_shl(int64_t{1}, b);
      if ((wl & bit) == int64_t{0}) {
        return xa_air_ra_liv_bm2_wl_loop(
          xa_air_ra_q_push(b, q),
          (wl | bit),
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      } else {
        return xa_air_ra_liv_bm2_wl_loop(
          q,
          wl,
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      }
    } else if (al_vec_ref(st, al_fx_add(al_fx_mul(int64_t{4}, n), b)) == int64_t{0}) {
      return xa_air_ra_liv_bm2_wl_loop(
        xa_air_ra_q_push(b, q),
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        al_vec_set(st, al_fx_add(al_fx_mul(int64_t{4}, n), b), int64_t{1}),
        iters,
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm2_wl_loop(
        q,
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st,
        iters,
        max_iters
      );
    }
  } else if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_list(st, iters, nullptr);
  } else if ((max_iters > int64_t{0}) && (iters >= max_iters)) {
    return al_list(st, iters, true);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const std::vector<int64_t> st1 = al_if((wl < int64_t{0}), [&]() { return al_vec_set(st, al_fx_add(al_fx_mul(int64_t{4}, n), bid), int64_t{0}); }, [&]() { return st; }); // !unique
    const std::vector<int64_t> st2 = xa_air_ra_liv_bm2_out(
      al_at_c<5>(al_vec_ref(blks, bid)),
      n,
      param_vec,
      al_vec_ref(ec_vec, bid),
      int64_t{0},
      int64_t{0},
      st1
    ); // !unique
    const auto no0 = al_vec_ref(st2, al_fx_mul(int64_t{5}, n));
    const auto no1 = al_vec_ref(st2, al_fx_add(al_fx_mul(int64_t{5}, n), int64_t{1}));
    const auto uv = al_vec_ref(use_vec, bid);
    const auto dv = al_vec_ref(def_vec, bid);
    const auto ni0 = (al_head(uv) | xa_air_ra_bm_andnot(no0, al_head(dv)));
    const auto ni1 = (al_tail(uv) | xa_air_ra_bm_andnot(no1, al_tail(dv)));
    const auto ib = al_fx_mul(int64_t{2}, bid);
    const auto ob = al_fx_add(al_fx_mul(int64_t{2}, n), ib);
    const auto in_same = ((ni0 == al_vec_ref(st2, ib)) && (ni1 == al_vec_ref(st2, al_fx_add(ib, int64_t{1}))));
    const auto out_same = ((no0 == al_vec_ref(st2, ob)) && (no1 == al_vec_ref(st2, al_fx_add(ob, int64_t{1}))));
    const std::vector<int64_t> st3 = al_if(al_truthy(out_same), [&]() { return st2; }, [&]() { return al_vec_set(al_vec_set(st2, ob, no0), al_fx_add(ob, int64_t{1}), no1); }); // !unique
    const std::vector<int64_t> st4 = al_if(al_truthy(in_same), [&]() { return st3; }, [&]() { return al_vec_set(al_vec_set(st3, ib, ni0), al_fx_add(ib, int64_t{1}), ni1); }); // !unique
    const auto wl1 = al_if((wl < int64_t{0}), [&]() { return wl; }, [&]() { return xa_air_ra_bm_andnot(wl, al_shl(int64_t{1}, bid)); });
    if (al_truthy(in_same)) {
      return xa_air_ra_liv_bm2_wl_loop(
        q1,
        wl1,
        int64_t{0},
        int64_t{0},
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st4,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm2_wl_loop(
        q1,
        wl1,
        xa_air_ra_lp_start(pv, bid),
        al_vec_ref(pv, bid),
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st4,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    }
  }
}

/// Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
/// ascending integer-set lists (a block vector).
[[nodiscard]] AlVal xa_air_ra_liv_bm2_decode(auto st, auto base, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto k = al_fx_add(base, al_fx_mul(int64_t{2}, i));
    return xa_air_ra_liv_bm2_decode(
      st,
      base,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_reverse(xa_air_ra_bm_to_list_rev(
        al_vec_ref(st, al_fx_add(k, int64_t{1})),
        int64_t{60},
        xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), int64_t{0}, nullptr)
      )), acc)
    );
  }
}

/// 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
/// Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_scan_uses(auto opnds, auto d0, auto d1, auto d2, auto d3, auto u0, auto u1, auto u2, auto u3) {
  if (al_is_null(opnds)) {
    return std::vector<AlVal>{u0, u1, u2, u3};
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{240})) {
      return nullptr;
    } else if (v < int64_t{120}) {
      if (v < int64_t{60}) {
        const auto bit = al_shl(int64_t{1}, v);
        return xa_air_ra_liv_bm4_scan_uses(
          al_tail(opnds),
          d0,
          d1,
          d2,
          d3,
          al_if(((d0 & bit) == int64_t{0}), [&]() { return (u0 | bit); }, [&]() { return u0; }),
          u1,
          u2,
          u3
        );
      } else {
        const auto bit = al_shl(int64_t{1}, al_fx_sub(v, int64_t{60}));
        return xa_air_ra_liv_bm4_scan_uses(
          al_tail(opnds),
          d0,
          d1,
          d2,
          d3,
          u0,
          al_if(((d1 & bit) == int64_t{0}), [&]() { return (u1 | bit); }, [&]() { return u1; }),
          u2,
          u3
        );
      }
    } else if (v < int64_t{180}) {
      const auto bit = al_shl(int64_t{1}, al_fx_sub(v, int64_t{120}));
      return xa_air_ra_liv_bm4_scan_uses(
        al_tail(opnds),
        d0,
        d1,
        d2,
        d3,
        u0,
        u1,
        al_if(((d2 & bit) == int64_t{0}), [&]() { return (u2 | bit); }, [&]() { return u2; }),
        u3
      );
    } else {
      const auto bit = al_shl(int64_t{1}, al_fx_sub(v, int64_t{180}));
      return xa_air_ra_liv_bm4_scan_uses(
        al_tail(opnds),
        d0,
        d1,
        d2,
        d3,
        u0,
        u1,
        u2,
        al_if(((d3 & bit) == int64_t{0}), [&]() { return (u3 | bit); }, [&]() { return u3; })
      );
    }
  }
}

/// Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_scan_defs(auto opnds, auto d0, auto d1, auto d2, auto d3) {
  if (al_is_null(opnds)) {
    return std::vector<AlVal>{d0, d1, d2, d3};
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{240})) {
      return nullptr;
    } else if (v < int64_t{120}) {
      if (v < int64_t{60}) {
        return xa_air_ra_liv_bm4_scan_defs(al_tail(opnds), (d0 | al_shl(int64_t{1}, v)), d1, d2, d3);
      } else {
        return xa_air_ra_liv_bm4_scan_defs(
          al_tail(opnds),
          d0,
          (d1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60}))),
          d2,
          d3
        );
      }
    } else if (v < int64_t{180}) {
      return xa_air_ra_liv_bm4_scan_defs(
        al_tail(opnds),
        d0,
        d1,
        (d2 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{120}))),
        d3
      );
    } else {
      return xa_air_ra_liv_bm4_scan_defs(
        al_tail(opnds),
        d0,
        d1,
        d2,
        (d3 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{180})))
      );
    }
  }
}

/// Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_blk_ud(auto minsts, auto i, auto n, auto u0, auto u1, auto u2, auto u3, auto d0, auto d1, auto d2, auto d3, auto has_a) {
  if (i >= n) {
    return al_list(std::vector<AlVal>{u0, u1, u2, u3}, std::vector<AlVal>{d0, d1, d2, d3}, has_a);
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ha = al_or(has_a, [&]() -> AlVal { return (!((al_at_c<4>(mi) & int64_t{16}) == int64_t{0})); });
    const auto ur = xa_air_ra_liv_bm4_scan_uses(al_at_c<1>(mi), d0, d1, d2, d3, u0, u1, u2, u3);
    if (al_is_null(ur)) {
      return nullptr;
    } else {
      const auto dr = xa_air_ra_liv_bm4_scan_defs(al_at_c<2>(mi), d0, d1, d2, d3);
      if (al_is_null(dr)) {
        return nullptr;
      } else {
        return xa_air_ra_liv_bm4_blk_ud(
          minsts,
          al_fx_add(i, int64_t{1}),
          n,
          al_at_c<0>(ur),
          al_at_c<1>(ur),
          al_at_c<2>(ur),
          al_at_c<3>(ur),
          al_at_c<0>(dr),
          al_at_c<1>(dr),
          al_at_c<2>(dr),
          al_at_c<3>(dr),
          ha
        );
      }
    }
  }
}

/// Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
[[nodiscard]] AlVal xa_air_ra_bm4_from_list(auto xs, auto w0, auto w1, auto w2, auto w3) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{w0, w1, w2, w3};
  } else {
    const auto v = al_head(xs);
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{240})) {
      return nullptr;
    } else if (v < int64_t{120}) {
      if (v < int64_t{60}) {
        return xa_air_ra_bm4_from_list(al_tail(xs), (w0 | al_shl(int64_t{1}, v)), w1, w2, w3);
      } else {
        return xa_air_ra_bm4_from_list(
          al_tail(xs),
          w0,
          (w1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60}))),
          w2,
          w3
        );
      }
    } else if (v < int64_t{180}) {
      return xa_air_ra_bm4_from_list(
        al_tail(xs),
        w0,
        w1,
        (w2 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{120}))),
        w3
      );
    } else {
      return xa_air_ra_bm4_from_list(
        al_tail(xs),
        w0,
        w1,
        w2,
        (w3 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{180})))
      );
    }
  }
}

/// Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_ec_srcs(auto pairs, auto w0, auto w1, auto w2, auto w3) {
  if (al_is_null(pairs)) {
    return std::vector<AlVal>{w0, w1, w2, w3};
  } else {
    const auto v = al_tail(al_head(pairs));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= int64_t{240})) {
      return nullptr;
    } else if (v < int64_t{120}) {
      if (v < int64_t{60}) {
        return xa_air_ra_liv_bm4_ec_srcs(al_tail(pairs), (w0 | al_shl(int64_t{1}, v)), w1, w2, w3);
      } else {
        return xa_air_ra_liv_bm4_ec_srcs(
          al_tail(pairs),
          w0,
          (w1 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{60}))),
          w2,
          w3
        );
      }
    } else if (v < int64_t{180}) {
      return xa_air_ra_liv_bm4_ec_srcs(
        al_tail(pairs),
        w0,
        w1,
        (w2 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{120}))),
        w3
      );
    } else {
      return xa_air_ra_liv_bm4_ec_srcs(
        al_tail(pairs),
        w0,
        w1,
        w2,
        (w3 | al_shl(int64_t{1}, al_fx_sub(v, int64_t{180})))
      );
    }
  }
}

/// Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_ec_map(auto ecs, auto ec_map) {
  if (al_is_null(ecs)) {
    if (al_is_null(ec_map)) {
      return std::vector<AlVal>{};
    } else {
      return ec_map;
    }
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const auto srcs = xa_air_ra_liv_bm4_ec_srcs(
      al_nth(int64_t{1}, e),
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
    if (al_is_null(srcs)) {
      return nullptr;
    } else {
      const auto prev = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(sbid, ec_map); });
      const auto merged = [&]() -> AlVal {
        if (al_is_null(prev)) {
          return srcs;
        } else {
          return std::vector<AlVal>{
            (al_at_c<0>(prev) | al_at_c<0>(srcs)),
            (al_at_c<1>(prev) | al_at_c<1>(srcs)),
            (al_at_c<2>(prev) | al_at_c<2>(srcs)),
            (al_at_c<3>(prev) | al_at_c<3>(srcs)),
          };
        }
      }();
      return xa_air_ra_liv_bm4_ec_map(
        al_tail(ecs),
        xa_air_ra_alist_put_int(
          sbid,
          merged,
          al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return ec_map; }),
          nullptr
        )
      );
    }
  }
}

/// Precomputes 4-word bitmask tables and arena presence across all blocks; returns
/// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
[[nodiscard]] AlVal xa_air_ra_liv_bm4_precompute(auto blks, auto i, auto nblks, auto use_acc, auto def_acc, auto param_acc, auto ec_acc, auto has_a) {
  if (i >= nblks) {
    return al_list(
      xa_air_list_to_vec(al_reverse(use_acc)),
      xa_air_list_to_vec(al_reverse(def_acc)),
      xa_air_list_to_vec(al_reverse(param_acc)),
      xa_air_list_to_vec(al_reverse(ec_acc)),
      has_a
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto ud = xa_air_ra_liv_bm4_blk_ud(
      minsts,
      int64_t{0},
      al_len(minsts),
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      has_a
    );
    if (al_is_null(ud)) {
      return nullptr;
    } else {
      const auto p_bm = xa_air_ra_bm4_from_list(al_at_c<3>(blk), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
      if (al_is_null(p_bm)) {
        return nullptr;
      } else {
        const auto ec_map = xa_air_ra_liv_bm4_ec_map(al_at_c<6>(blk), nullptr);
        if (al_is_null(ec_map)) {
          return nullptr;
        } else {
          return xa_air_ra_liv_bm4_precompute(
            blks,
            al_fx_add(i, int64_t{1}),
            nblks,
            al_cons(al_nth(int64_t{0}, ud), use_acc),
            al_cons(al_nth(int64_t{1}, ud), def_acc),
            al_cons(p_bm, param_acc),
            al_cons(ec_map, ec_acc),
            al_nth(int64_t{2}, ud)
          );
        }
      }
    }
  }
}

/// 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
/// `st[9n..9n+3]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bm4_out(auto succs, auto n, auto param_vec, auto ec_map, auto a0, auto a1, auto a2, auto a3, std::vector<int64_t> st) {
  if (al_is_null(succs)) {
    const auto x = al_fx_mul(int64_t{9}, n);
    return al_vec_set(al_vec_set(al_vec_set(al_vec_set(st, x, a0), al_fx_add(x, int64_t{1}), a1), al_fx_add(x, int64_t{2}), a2), al_fx_add(x, int64_t{3}), a3);
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n)) {
      const auto sp = al_vec_ref(param_vec, s);
      const auto ec = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(s, ec_map); });
      const auto b = al_fx_mul(int64_t{4}, s);
      const auto e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, b), al_at_c<0>(sp)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(ec); }));
      const auto e1 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_fx_add(b, int64_t{1})), al_at_c<1>(sp)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(ec); }));
      const auto e2 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_fx_add(b, int64_t{2})), al_at_c<2>(sp)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_at_c<2>(ec); }));
      const auto e3 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_fx_add(b, int64_t{3})), al_at_c<3>(sp)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_at_c<3>(ec); }));
      return xa_air_ra_liv_bm4_out(
        al_tail(succs),
        n,
        param_vec,
        ec_map,
        (a0 | e0),
        (a1 | e1),
        (a2 | e2),
        (a3 | e3),
        st
      );
    } else {
      return xa_air_ra_liv_bm4_out(al_tail(succs), n, param_vec, ec_map, a0, a1, a2, a3, st);
    }
  }
}

/// 240-bit worklist (see the bitmask solver section comment, W = 4).
// local
// !unique: st: !i64-vec
[[nodiscard]] AlVal xa_air_ra_liv_bm4_wl_loop(auto q, auto wl, auto k, auto e, auto blks, auto n, auto use_vec, auto def_vec, auto param_vec, auto ec_vec, auto pv, std::vector<int64_t> st, auto iters, auto max_iters) {
  if (k < e) {
    const auto b = al_vec_ref(pv, al_fx_add(al_fx_mul(int64_t{2}, n), k));
    if (wl >= int64_t{0}) {
      const auto bit = al_shl(int64_t{1}, b);
      if ((wl & bit) == int64_t{0}) {
        return xa_air_ra_liv_bm4_wl_loop(
          xa_air_ra_q_push(b, q),
          (wl | bit),
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      } else {
        return xa_air_ra_liv_bm4_wl_loop(
          q,
          wl,
          al_fx_add(k, int64_t{1}),
          e,
          blks,
          n,
          use_vec,
          def_vec,
          param_vec,
          ec_vec,
          pv,
          st,
          iters,
          max_iters
        );
      }
    } else if (al_vec_ref(st, al_fx_add(al_fx_mul(int64_t{8}, n), b)) == int64_t{0}) {
      return xa_air_ra_liv_bm4_wl_loop(
        xa_air_ra_q_push(b, q),
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        al_vec_set(st, al_fx_add(al_fx_mul(int64_t{8}, n), b), int64_t{1}),
        iters,
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm4_wl_loop(
        q,
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st,
        iters,
        max_iters
      );
    }
  } else if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_list(st, iters, nullptr);
  } else if ((max_iters > int64_t{0}) && (iters >= max_iters)) {
    return al_list(st, iters, true);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const std::vector<int64_t> st1 = al_if((wl < int64_t{0}), [&]() { return al_vec_set(st, al_fx_add(al_fx_mul(int64_t{8}, n), bid), int64_t{0}); }, [&]() { return st; }); // !unique
    const std::vector<int64_t> st2 = xa_air_ra_liv_bm4_out(
      al_at_c<5>(al_vec_ref(blks, bid)),
      n,
      param_vec,
      al_vec_ref(ec_vec, bid),
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      st1
    ); // !unique
    const auto x = al_fx_mul(int64_t{9}, n);
    const auto no0 = al_vec_ref(st2, x);
    const auto no1 = al_vec_ref(st2, al_fx_add(x, int64_t{1}));
    const auto no2 = al_vec_ref(st2, al_fx_add(x, int64_t{2}));
    const auto no3 = al_vec_ref(st2, al_fx_add(x, int64_t{3}));
    const auto uv = al_vec_ref(use_vec, bid);
    const auto dv = al_vec_ref(def_vec, bid);
    const auto ni0 = (al_at_c<0>(uv) | xa_air_ra_bm_andnot(no0, al_at_c<0>(dv)));
    const auto ni1 = (al_at_c<1>(uv) | xa_air_ra_bm_andnot(no1, al_at_c<1>(dv)));
    const auto ni2 = (al_at_c<2>(uv) | xa_air_ra_bm_andnot(no2, al_at_c<2>(dv)));
    const auto ni3 = (al_at_c<3>(uv) | xa_air_ra_bm_andnot(no3, al_at_c<3>(dv)));
    const auto ib = al_fx_mul(int64_t{4}, bid);
    const auto ob = al_fx_add(al_fx_mul(int64_t{4}, n), ib);
    const auto in_same = ((ni0 == al_vec_ref(st2, ib)) &&
      (ni1 == al_vec_ref(st2, al_fx_add(ib, int64_t{1}))) &&
      (ni2 == al_vec_ref(st2, al_fx_add(ib, int64_t{2}))) &&
      (ni3 == al_vec_ref(st2, al_fx_add(ib, int64_t{3}))));
    const auto out_same = ((no0 == al_vec_ref(st2, ob)) &&
      (no1 == al_vec_ref(st2, al_fx_add(ob, int64_t{1}))) &&
      (no2 == al_vec_ref(st2, al_fx_add(ob, int64_t{2}))) &&
      (no3 == al_vec_ref(st2, al_fx_add(ob, int64_t{3}))));
    const std::vector<int64_t> st3 = al_if(al_truthy(out_same), [&]() { return st2; }, [&]() { return al_vec_set(al_vec_set(al_vec_set(al_vec_set(st2, ob, no0), al_fx_add(ob, int64_t{1}), no1), al_fx_add(ob, int64_t{2}), no2), al_fx_add(ob, int64_t{3}), no3); }); // !unique
    const std::vector<int64_t> st4 = al_if(al_truthy(in_same), [&]() { return st3; }, [&]() { return al_vec_set(al_vec_set(al_vec_set(al_vec_set(st3, ib, ni0), al_fx_add(ib, int64_t{1}), ni1), al_fx_add(ib, int64_t{2}), ni2), al_fx_add(ib, int64_t{3}), ni3); }); // !unique
    const auto wl1 = al_if((wl < int64_t{0}), [&]() { return wl; }, [&]() { return xa_air_ra_bm_andnot(wl, al_shl(int64_t{1}, bid)); });
    if (al_truthy(in_same)) {
      return xa_air_ra_liv_bm4_wl_loop(
        q1,
        wl1,
        int64_t{0},
        int64_t{0},
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st4,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    } else {
      return xa_air_ra_liv_bm4_wl_loop(
        q1,
        wl1,
        xa_air_ra_lp_start(pv, bid),
        al_vec_ref(pv, bid),
        blks,
        n,
        use_vec,
        def_vec,
        param_vec,
        ec_vec,
        pv,
        st4,
        al_fx_add(iters, int64_t{1}),
        max_iters
      );
    }
  }
}

/// Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
/// ascending integer-set lists (a block vector).
[[nodiscard]] AlVal xa_air_ra_liv_bm4_decode(auto st, auto base, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto k = al_fx_add(base, al_fx_mul(int64_t{4}, i));
    return xa_air_ra_liv_bm4_decode(
      st,
      base,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_reverse(xa_air_ra_bm_to_list_rev(
        al_vec_ref(st, al_fx_add(k, int64_t{3})),
        int64_t{180},
        xa_air_ra_bm_to_list_rev(
          al_vec_ref(st, al_fx_add(k, int64_t{2})),
          int64_t{120},
          xa_air_ra_bm_to_list_rev(
            al_vec_ref(st, al_fx_add(k, int64_t{1})),
            int64_t{60},
            xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), int64_t{0}, nullptr)
          )
        )
      )), acc)
    );
  }
}

/// General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
/// the bitmask solvers for functions whose state vector would exceed the in-place size cap).
[[nodiscard]] AlVal xa_air_ra_liveness_general_ha(auto mfn, auto order, auto max_iters, auto has_a) {
  const auto g = xa_air_ra_liveness_general(mfn, order, max_iters);
  return al_list(
    al_nth(int64_t{0}, g),
    al_nth(int64_t{1}, g),
    al_nth(int64_t{2}, g),
    al_nth(int64_t{3}, g),
    has_a
  );
}

/// Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection.
// macro
[[nodiscard]] AlVal xa_air_ra_liv_bm_dispatch(auto w, auto max_blks, auto pre_fn, auto wl_fn, auto dec_fn) {
  const auto pre = al_quasiquote(al_sym("pre#"));
  const auto front = al_quasiquote(al_sym("front#"));
  const auto wl = al_quasiquote(al_sym("wl#"));
  const auto eff = al_quasiquote(al_sym("eff#"));
  const auto res = al_quasiquote(al_sym("res#"));
  const auto st = al_quasiquote(al_sym("st#"));
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_unquote(pre),
        sexp(
          al_unquote(pre_fn),
          al_sym("blks"),
          int64_t{0},
          al_sym("nblks"),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    sexp(
      al_sym("cond"),
      sexp(
        sexp(al_sym("null"), al_unquote(pre)),
        sexp(
          al_sym("xa-air-ra-liveness-general"),
          al_sym("mfn"),
          al_sym("order"),
          al_sym("max-iters")
        )
      ),
      sexp(
        sexp(al_sym("fx>"), al_sym("nblks"), al_unquote(max_blks)),
        sexp(
          al_sym("xa-air-ra-liveness-general-ha"),
          al_sym("mfn"),
          al_sym("order"),
          al_sym("max-iters"),
          sexp(al_sym("nth"), int64_t{4}, al_unquote(pre))
        )
      ),
      sexp(
        true,
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_unquote(front), sexp(al_sym("reverse"), al_sym("order"))),
            sexp(
              al_unquote(wl),
              sexp(al_sym("xa-air-ra-liv-st-wl"), al_unquote(front), al_sym("nblks"))
            ),
            sexp(
              al_unquote(eff),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("numberp"), al_sym("max-iters")),
                  sexp(al_sym("fx>"), al_sym("max-iters"), int64_t{0})
                ),
                al_sym("max-iters"),
                sexp(al_sym("fx*"), al_sym("nblks"), int64_t{32})
              )
            ),
            sexp(
              al_unquote(res),
              sexp(
                al_unquote(wl_fn),
                sexp(al_sym("cons"), al_unquote(front), nullptr),
                al_unquote(wl),
                int64_t{0},
                int64_t{0},
                al_sym("blks"),
                al_sym("nblks"),
                sexp(al_sym("nth"), int64_t{0}, al_unquote(pre)),
                sexp(al_sym("nth"), int64_t{1}, al_unquote(pre)),
                sexp(al_sym("nth"), int64_t{2}, al_unquote(pre)),
                sexp(al_sym("nth"), int64_t{3}, al_unquote(pre)),
                sexp(al_sym("xa-air-ra-liv-preds-pv"), al_sym("blks"), al_sym("nblks")),
                sexp(
                  al_sym("xa-air-ra-liv-st-new"),
                  al_unquote(front),
                  al_unquote(wl),
                  al_unquote(w),
                  al_sym("nblks")
                ),
                int64_t{0},
                al_unquote(eff)
              )
            ),
            sexp(al_unquote(st), sexp(al_sym("nth"), int64_t{0}, al_unquote(res)))
          ),
          sexp(
            al_sym("list"),
            sexp(
              al_unquote(dec_fn),
              al_unquote(st),
              int64_t{0},
              int64_t{0},
              al_sym("nblks"),
              nullptr
            ),
            sexp(
              al_unquote(dec_fn),
              al_unquote(st),
              sexp(al_sym("fx*"), al_unquote(w), al_sym("nblks")),
              int64_t{0},
              al_sym("nblks"),
              nullptr
            ),
            sexp(al_sym("nth"), int64_t{1}, al_unquote(res)),
            sexp(al_sym("nth"), int64_t{2}, al_unquote(res)),
            sexp(al_sym("nth"), int64_t{4}, al_unquote(pre))
          )
        )
      )
    )
  ));
}

/// Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`.
// local
// !unique: bv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_bmn_set(std::vector<int64_t> bv, auto v, int64_t nw, int64_t lim) {
  if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= lim)) {
    return al_vec_set(bv, nw, int64_t{1});
  } else {
    const auto w = al_fx_div(v, int64_t{60});
    const auto b = al_fx_sub(v, al_fx_mul(w, int64_t{60}));
    return al_vec_set(bv, w, (al_vec_ref(bv, w) | al_shl(int64_t{1}, b)));
  }
}

/// Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows).
// local
// !unique: uv: !i64-vec, dv: !i64-vec
[[nodiscard]] AlVal xa_air_ra_liv_bmn_blk_ud(auto minsts, int64_t i, int64_t n, int64_t nw, int64_t lim, auto uops, auto dops, std::vector<int64_t> uv, std::vector<int64_t> dv, auto has_a) {
  if (al_is_pair(uops)) {
    const auto v = al_at_c<1>(al_head(uops));
    if ((!al_is_int(v)) || (v < int64_t{0}) || (v >= lim)) {
      return xa_air_ra_liv_bmn_blk_ud(
        minsts,
        i,
        n,
        nw,
        lim,
        al_tail(uops),
        dops,
        al_vec_set(uv, nw, int64_t{1}),
        dv,
        has_a
      );
    } else {
      const auto w = al_fx_div(v, int64_t{60});
      const auto bit = al_shl(int64_t{1}, al_fx_sub(v, al_fx_mul(w, int64_t{60})));
      return xa_air_ra_liv_bmn_blk_ud(
        minsts,
        i,
        n,
        nw,
        lim,
        al_tail(uops),
        dops,
        al_if(((al_vec_ref(dv, w) & bit) == int64_t{0}), [&]() { return al_vec_set(uv, w, (al_vec_ref(uv, w) | bit)); }, [&]() { return uv; }),
        dv,
        has_a
      );
    }
  } else if (al_is_pair(dops)) {
    return xa_air_ra_liv_bmn_blk_ud(
      minsts,
      i,
      n,
      nw,
      lim,
      nullptr,
      al_tail(dops),
      uv,
      xa_air_ra_bmn_set(dv, al_at_c<1>(al_head(dops)), nw, lim),
      has_a
    );
  } else if (i >= n) {
    if ((al_vec_ref(uv, nw) == int64_t{0}) && (al_vec_ref(dv, nw) == int64_t{0})) {
      return al_list(uv, dv, has_a);
    } else {
      return nullptr;
    }
  } else {
    const auto mi = al_vec_ref(minsts, i);
    return xa_air_ra_liv_bmn_blk_ud(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      nw,
      lim,
      al_at_c<1>(mi),
      al_at_c<2>(mi),
      uv,
      dv,
      al_or(has_a, [&]() -> AlVal { return (!((al_at_c<4>(mi) & int64_t{16}) == int64_t{0})); })
    );
  }
}

/// Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_bmn_from_list(auto xs, int64_t nw, int64_t lim, std::vector<int64_t> bv) {
  if (al_is_null(xs)) {
    return bv;
  } else {
    return xa_air_ra_bmn_from_list(
      al_tail(xs),
      nw,
      lim,
      xa_air_ra_bmn_set(bv, al_head(xs), nw, lim)
    );
  }
}

/// Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bmn_ec_srcs(auto pairs, int64_t nw, int64_t lim, std::vector<int64_t> bv) {
  if (al_is_null(pairs)) {
    return bv;
  } else {
    return xa_air_ra_liv_bmn_ec_srcs(
      al_tail(pairs),
      nw,
      lim,
      xa_air_ra_bmn_set(bv, al_tail(al_head(pairs)), nw, lim)
    );
  }
}

/// Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`.
// local
// !unique: a: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_bmn_or_into(int64_t w, int64_t nw, std::vector<int64_t> a, auto b) {
  if (w >= nw) {
    return a;
  } else {
    return xa_air_ra_bmn_or_into(
      al_fx_add(w, int64_t{1}),
      nw,
      al_vec_set(a, w, (al_vec_ref(a, w) | al_vec_ref(b, w))),
      b
    );
  }
}

/// Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range.
// local
[[nodiscard]] AlVal xa_air_ra_liv_bmn_ec_map(auto ecs, int64_t nw, int64_t lim, auto ec_map) {
  if (al_is_null(ecs)) {
    if (al_is_null(ec_map)) {
      return std::vector<AlVal>{};
    } else {
      return ec_map;
    }
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const std::vector<int64_t> srcs = xa_air_ra_liv_bmn_ec_srcs(
      al_nth(int64_t{1}, e),
      nw,
      lim,
      al_i64_vec_make(al_fx_add(nw, int64_t{1}), int64_t{0})
    ); // !unique
    if (!(al_vec_ref(srcs, nw) == int64_t{0})) {
      return nullptr;
    } else {
      const auto prev = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(sbid, ec_map); });
      const auto merged = al_if(al_is_null(prev), [&]() { return srcs; }, [&]() { return xa_air_ra_bmn_or_into(int64_t{0}, nw, srcs, prev); });
      return xa_air_ra_liv_bmn_ec_map(
        al_tail(ecs),
        nw,
        lim,
        xa_air_ra_alist_put_int(
          sbid,
          merged,
          al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return ec_map; }),
          nullptr
        )
      );
    }
  }
}

/// Precomputes `nw`-word bitmask tables and arena presence across all blocks.
// local
[[nodiscard]] AlVal xa_air_ra_liv_bmn_pre(auto blks, int64_t i, int64_t nblks, int64_t nw, int64_t lim, auto use_acc, auto def_acc, auto param_acc, auto ec_acc, auto has_a) {
  if (i >= nblks) {
    return al_list(
      xa_air_list_to_vec(al_reverse(use_acc)),
      xa_air_list_to_vec(al_reverse(def_acc)),
      xa_air_list_to_vec(al_reverse(param_acc)),
      xa_air_list_to_vec(al_reverse(ec_acc)),
      has_a
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto ud = xa_air_ra_liv_bmn_blk_ud(
      minsts,
      int64_t{0},
      al_len(minsts),
      nw,
      lim,
      nullptr,
      nullptr,
      al_i64_vec_make(al_fx_add(nw, int64_t{1}), int64_t{0}),
      al_i64_vec_make(al_fx_add(nw, int64_t{1}), int64_t{0}),
      has_a
    );
    if (al_is_null(ud)) {
      return nullptr;
    } else {
      const auto p_bm = xa_air_ra_bmn_from_list(
        al_at_c<3>(blk),
        nw,
        lim,
        al_i64_vec_make(al_fx_add(nw, int64_t{1}), int64_t{0})
      );
      if (!(al_vec_ref(p_bm, nw) == int64_t{0})) {
        return nullptr;
      } else {
        const auto ec_map = xa_air_ra_liv_bmn_ec_map(al_at_c<6>(blk), nw, lim, nullptr);
        if (al_is_null(ec_map)) {
          return nullptr;
        } else {
          return xa_air_ra_liv_bmn_pre(
            blks,
            al_fx_add(i, int64_t{1}),
            nblks,
            nw,
            lim,
            al_cons(al_nth(int64_t{0}, ud), use_acc),
            al_cons(al_nth(int64_t{1}, ud), def_acc),
            al_cons(p_bm, param_acc),
            al_cons(ec_map, ec_acc),
            al_nth(int64_t{2}, ud)
          );
        }
      }
    }
  }
}

/// Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bmn_zero(int64_t j, int64_t nw, int64_t scr, std::vector<int64_t> st) {
  if (j >= nw) {
    return st;
  } else {
    return xa_air_ra_liv_bmn_zero(
      al_fx_add(j, int64_t{1}),
      nw,
      scr,
      al_vec_set(st, al_fx_add(scr, j), int64_t{0})
    );
  }
}

/// ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bmn_or_succ(int64_t j, int64_t nw, int64_t sbase, int64_t scr, auto sp, auto ec, std::vector<int64_t> st) {
  if (j >= nw) {
    return st;
  } else {
    const auto e = (xa_air_ra_bm_andnot(al_vec_ref(st, al_fx_add(sbase, j)), al_vec_ref(sp, j)) | al_if(al_is_null(ec), [&]() { return int64_t{0}; }, [&]() { return al_vec_ref(ec, j); }));
    const auto cur = al_vec_ref(st, al_fx_add(scr, j));
    const auto nv = (cur | e);
    return xa_air_ra_liv_bmn_or_succ(
      al_fx_add(j, int64_t{1}),
      nw,
      sbase,
      scr,
      sp,
      ec,
      al_if((nv == cur), [&]() { return st; }, [&]() { return al_vec_set(st, al_fx_add(scr, j), nv); })
    );
  }
}

/// Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bmn_out(auto succs, int64_t n, int64_t nw, int64_t scr, auto param_vec, auto ec_map, std::vector<int64_t> st) {
  if (al_is_null(succs)) {
    return st;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < n)) {
      const auto sp = al_vec_ref(param_vec, s);
      const auto ec = al_if(al_is_vec(ec_map), [&]() { return nullptr; }, [&]() { return xa_air_ra_alist_get_int(s, ec_map); });
      return xa_air_ra_liv_bmn_out(
        al_tail(succs),
        n,
        nw,
        scr,
        param_vec,
        ec_map,
        xa_air_ra_liv_bmn_or_succ(int64_t{0}, nw, al_fx_mul(nw, s), scr, sp, ec, st)
      );
    } else {
      return xa_air_ra_liv_bmn_out(al_tail(succs), n, nw, scr, param_vec, ec_map, st);
    }
  }
}

/// Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed.
// local
// !unique: st: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_liv_bmn_commit(int64_t j, int64_t nw, int64_t ib, int64_t ob, int64_t scr, auto uv, auto dv, int64_t chg, std::vector<int64_t> st) {
  if (j >= nw) {
    return al_vec_set(st, scr, chg);
  } else {
    const auto no = al_vec_ref(st, al_fx_add(scr, j));
    const auto ni = (al_vec_ref(uv, j) | xa_air_ra_bm_andnot(no, al_vec_ref(dv, j)));
    const auto oi = al_vec_ref(st, al_fx_add(ib, j));
    const auto oo = al_vec_ref(st, al_fx_add(ob, j));
    const std::vector<int64_t> st1 = al_if((no == oo), [&]() { return st; }, [&]() { return al_vec_set(st, al_fx_add(ob, j), no); }); // !unique
    const std::vector<int64_t> st2 = al_if((ni == oi), [&]() { return st1; }, [&]() { return al_vec_set(st1, al_fx_add(ib, j), ni); }); // !unique
    return xa_air_ra_liv_bmn_commit(
      al_fx_add(j, int64_t{1}),
      nw,
      ib,
      ob,
      scr,
      uv,
      dv,
      ((ni == oi) ? chg : int64_t{1}),
      st2
    );
  }
}

/// General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers).
// local
// !unique: st: !i64-vec
[[nodiscard]] AlVal xa_air_ra_liv_bmn_wl(auto q, auto wl, int64_t k, int64_t e, auto cx, std::vector<int64_t> st, int64_t iters) {
  const auto blks = al_at_c<0>(cx);
  const auto n = al_at_c<1>(cx);
  const auto nw = al_at_c<2>(cx);
  const auto fbase = al_at_c<3>(cx);
  const auto scr = al_at_c<4>(cx);
  const auto pv = al_at_c<9>(cx);
  const auto max_iters = al_at_c<10>(cx);
  if (k < e) {
    const auto b = al_vec_ref(pv, al_fx_add(al_fx_mul(int64_t{2}, n), k));
    if (wl >= int64_t{0}) {
      const auto bit = al_shl(int64_t{1}, b);
      if ((wl & bit) == int64_t{0}) {
        return xa_air_ra_liv_bmn_wl(
          xa_air_ra_q_push(b, q),
          (wl | bit),
          al_fx_add(k, int64_t{1}),
          e,
          cx,
          st,
          iters
        );
      } else {
        return xa_air_ra_liv_bmn_wl(q, wl, al_fx_add(k, int64_t{1}), e, cx, st, iters);
      }
    } else if (al_vec_ref(st, al_fx_add(fbase, b)) == int64_t{0}) {
      return xa_air_ra_liv_bmn_wl(
        xa_air_ra_q_push(b, q),
        wl,
        al_fx_add(k, int64_t{1}),
        e,
        cx,
        al_vec_set(st, al_fx_add(fbase, b), int64_t{1}),
        iters
      );
    } else {
      return xa_air_ra_liv_bmn_wl(q, wl, al_fx_add(k, int64_t{1}), e, cx, st, iters);
    }
  } else if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_list(st, iters, nullptr);
  } else if ((max_iters > int64_t{0}) && (iters >= max_iters)) {
    return al_list(st, iters, true);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const std::vector<int64_t> st1 = al_if((wl < int64_t{0}), [&]() { return al_vec_set(st, al_fx_add(fbase, bid), int64_t{0}); }, [&]() { return st; }); // !unique
    const std::vector<int64_t> st2 = xa_air_ra_liv_bmn_out(
      al_at_c<5>(al_vec_ref(blks, bid)),
      n,
      nw,
      scr,
      al_at_c<7>(cx),
      al_vec_ref(al_at_c<8>(cx), bid),
      xa_air_ra_liv_bmn_zero(int64_t{0}, nw, scr, st1)
    ); // !unique
    const auto ib = al_fx_mul(nw, bid);
    const auto ob = al_fx_add(al_fx_mul(nw, n), ib);
    const std::vector<int64_t> st3 = xa_air_ra_liv_bmn_commit(
      int64_t{0},
      nw,
      ib,
      ob,
      scr,
      al_vec_ref(al_at_c<5>(cx), bid),
      al_vec_ref(al_at_c<6>(cx), bid),
      int64_t{0},
      st2
    ); // !unique
    const auto chg = al_vec_ref(st3, scr);
    const auto wl1 = al_if((wl < int64_t{0}), [&]() { return wl; }, [&]() { return xa_air_ra_bm_andnot(wl, al_shl(int64_t{1}, bid)); });
    if (chg == int64_t{0}) {
      return xa_air_ra_liv_bmn_wl(
        q1,
        wl1,
        int64_t{0},
        int64_t{0},
        cx,
        st3,
        al_fx_add(iters, int64_t{1})
      );
    } else {
      return xa_air_ra_liv_bmn_wl(
        q1,
        wl1,
        xa_air_ra_lp_start(pv, bid),
        al_vec_ref(pv, bid),
        cx,
        st3,
        al_fx_add(iters, int64_t{1})
      );
    }
  }
}

/// Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list.
// local
[[nodiscard]] AlVal xa_air_ra_liv_bmn_dec_words(auto st, int64_t k, int64_t w, int64_t nw, auto acc) {
  if (w >= nw) {
    return acc;
  } else {
    return xa_air_ra_liv_bmn_dec_words(
      st,
      k,
      al_fx_add(w, int64_t{1}),
      nw,
      xa_air_ra_bm_to_list_rev(
        al_vec_ref(st, al_fx_add(k, w)),
        al_fx_mul(int64_t{60}, w),
        acc
      )
    );
  }
}

/// Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists.
// local
[[nodiscard]] AlVal xa_air_ra_liv_bmn_decode(auto st, int64_t base, int64_t nw, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ra_liv_bmn_decode(
      st,
      base,
      nw,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_reverse(xa_air_ra_liv_bmn_dec_words(
        st,
        al_fx_add(base, al_fx_mul(nw, i)),
        int64_t{0},
        nw,
        nullptr
      )), acc)
    );
  }
}

/// General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots.
// local
[[nodiscard]] AlVal xa_air_ra_liveness_bmn(auto mfn, auto blks, int64_t nblks, int64_t nw, auto order, auto max_iters) {
  const auto lim = al_fx_mul(int64_t{60}, nw);
  const auto pre = xa_air_ra_liv_bmn_pre(
    blks,
    int64_t{0},
    nblks,
    nw,
    lim,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  if (al_is_null(pre)) {
    return xa_air_ra_liveness_general(mfn, order, max_iters);
  } else {
    const auto front = al_reverse(order);
    const auto wl = xa_air_ra_liv_st_wl(front, nblks);
    const auto eff = al_if((al_is_int(max_iters) && (max_iters > int64_t{0})), [&]() { return max_iters; }, [&]() { return al_fx_mul(nblks, int64_t{32}); });
    const auto fbase = al_fx_mul(al_fx_mul(int64_t{2}, nw), nblks);
    const auto cx = std::vector<AlVal>{
      blks,
      nblks,
      nw,
      fbase,
      al_fx_add(fbase, nblks),
      al_nth(int64_t{0}, pre),
      al_nth(int64_t{1}, pre),
      al_nth(int64_t{2}, pre),
      al_nth(int64_t{3}, pre),
      xa_air_ra_liv_preds_pv(blks, nblks),
      eff,
    };
    const auto res = xa_air_ra_liv_bmn_wl(
      al_cons(front, nullptr),
      wl,
      int64_t{0},
      int64_t{0},
      cx,
      xa_air_ra_liv_st_new(front, wl, nw, nblks),
      int64_t{0}
    );
    const auto st = al_nth(int64_t{0}, res);
    return al_list(
      xa_air_ra_liv_bmn_decode(st, int64_t{0}, nw, int64_t{0}, nblks, nullptr),
      xa_air_ra_liv_bmn_decode(st, al_fx_mul(nw, nblks), nw, int64_t{0}, nblks, nullptr),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      al_nth(int64_t{4}, pre)
    );
  }
}

/// Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
/// falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
[[nodiscard]] AlVal xa_air_ra_liveness(auto mfn, auto order, auto max_iters) {
  const auto blks = al_at_c<3>(mfn);
  const auto nblks = al_len(blks);
  const auto vregs = al_at_c<2>(mfn);
  const auto nv = al_len(vregs);
  if (nblks == int64_t{0}) {
    return al_list(std::vector<AlVal>{}, std::vector<AlVal>{}, int64_t{0}, nullptr, nullptr);
  } else if ((nv <= int64_t{60}) &&
    al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, int64_t{60}))) {
    const auto pre = xa_air_ra_liv_bm_precompute_loop(
      blks,
      int64_t{0},
      nblks,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    if (al_is_null(pre)) {
      return xa_air_ra_liveness_general(mfn, order, max_iters);
    } else if (nblks > int64_t{1333}) {
      return xa_air_ra_liveness_general_ha(mfn, order, max_iters, al_nth(int64_t{4}, pre));
    } else {
      const auto init_front = al_reverse(order);
      const auto wl = xa_air_ra_liv_st_wl(init_front, nblks);
      const auto eff_max = al_if((al_is_int(max_iters) && (max_iters > int64_t{0})), [&]() { return max_iters; }, [&]() { return al_fx_mul(nblks, int64_t{32}); });
      const auto res = xa_air_ra_liv_bm_wl_loop(
        al_cons(init_front, nullptr),
        wl,
        int64_t{0},
        int64_t{0},
        blks,
        nblks,
        al_nth(int64_t{0}, pre),
        al_nth(int64_t{1}, pre),
        al_nth(int64_t{2}, pre),
        al_nth(int64_t{3}, pre),
        xa_air_ra_liv_preds_pv(blks, nblks),
        xa_air_ra_liv_st_new(init_front, wl, int64_t{1}, nblks),
        int64_t{0},
        eff_max
      );
      const auto sets = xa_air_ra_liv_bm_decode(int64_t{0}, nblks, al_nth(int64_t{0}, res), nullptr, nullptr);
      return al_list(
        al_head(sets),
        al_tail(sets),
        al_nth(int64_t{1}, res),
        al_nth(int64_t{2}, res),
        al_nth(int64_t{4}, pre)
      );
    }
  } else if ((nv <= int64_t{120}) &&
    al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, int64_t{120}))) {
    return xa_air_ra_liv_bm_dispatch(
      int64_t{2},
      int64_t{799},
      xa_air_ra_liv_bm2_precompute,
      xa_air_ra_liv_bm2_wl_loop,
      xa_air_ra_liv_bm2_decode
    );
  } else if ((nv <= int64_t{240}) &&
    al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, int64_t{240}))) {
    return xa_air_ra_liv_bm_dispatch(
      int64_t{4},
      int64_t{443},
      xa_air_ra_liv_bm4_precompute,
      xa_air_ra_liv_bm4_wl_loop,
      xa_air_ra_liv_bm4_decode
    );
  } else if ((nv <= int64_t{2400}) &&
    al_truthy([&]() -> AlVal {
      const auto nw = al_fx_div(al_fx_add(nv, int64_t{59}), int64_t{60});
      return al_and(
        (al_fx_add(al_fx_add(al_fx_mul(al_fx_mul(int64_t{2}, nw), nblks), nblks), nw) <= int64_t{4000}),
        [&]() -> AlVal {
          return xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, al_fx_mul(int64_t{60}, nw));
        }
      );
    }())) {
    return xa_air_ra_liveness_bmn(
      mfn,
      blks,
      nblks,
      al_fx_div(al_fx_add(nv, int64_t{59}), int64_t{60}),
      order,
      max_iters
    );
  } else {
    return xa_air_ra_liveness_general(mfn, order, max_iters);
  }
}

/// Accessor for the virtual register ID of a live interval.
[[nodiscard]] AlVal xa_air_ra_iv_vid(auto iv) {
  return al_at_c<0>(iv);
}

/// Accessor for the first linear program position where the interval is live (`-1` if unreferenced).
[[nodiscard]] AlVal xa_air_ra_iv_start(auto iv) {
  return al_at_c<2>(iv);
}

/// Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
/// carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
[[nodiscard]] AlVal xa_air_ra_iv_xp(auto iv) {
  if (al_len(iv) > int64_t{11}) {
    return al_at_c<11>(iv);
  } else {
    return al_sym("span");
  }
}

/// Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil.
[[nodiscard]] AlVal xa_air_ra_iv_ein(auto iv) {
  if (al_len(iv) > int64_t{12}) {
    return al_at_c<12>(iv);
  } else {
    return nullptr;
  }
}

/// Accessor for the block parameters this interval's vreg is edge-copied into, or nil.
[[nodiscard]] AlVal xa_air_ra_iv_eout(auto iv) {
  if (al_len(iv) > int64_t{13}) {
    return al_at_c<13>(iv);
  } else {
    return nullptr;
  }
}

/// Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
/// record carries none (single-block and fast-allocator intervals).
[[nodiscard]] AlVal xa_air_ra_iv_ranges(auto iv) {
  const auto rs = al_if((al_len(iv) > int64_t{14}), [&]() { return al_at_c<14>(iv); }, [&]() { return nullptr; });
  if (al_is_null(rs)) {
    return al_list(al_cons(al_at_c<2>(iv), al_at_c<3>(iv)));
  } else {
    return rs;
  }
}

/// Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil.
[[nodiscard]] AlVal xa_air_ra_iv_croot(auto iv) {
  if (al_len(iv) > int64_t{15}) {
    return al_at_c<15>(iv);
  } else {
    return nullptr;
  }
}

/// Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
/// when the first operand's is busy (the backend then operates on it in place), or nil.
[[nodiscard]] AlVal xa_air_ra_iv_tied2(auto iv) {
  if (al_len(iv) > int64_t{17}) {
    return al_at_c<17>(iv);
  } else {
    return nullptr;
  }
}

/// Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID.
[[nodiscard]] AlVal xa_air_ra_iv_class(auto iv) {
  const auto r = xa_air_ra_iv_croot(iv);
  if (al_is_null(r)) {
    return al_at_c<0>(iv);
  } else {
    return r;
  }
}

/// Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle.
[[nodiscard]] AlVal xa_air_ra_ivinfo_ivs(auto info) {
  return al_at_c<1>(info);
}

/// Accessor for the list of `(start . end)` hardware condition-flag live ranges.
[[nodiscard]] AlVal xa_air_ra_ivinfo_flag_ranges(auto info) {
  return al_at_c<2>(info);
}

/// Accessor for the ordered list of linear safepoint instruction positions.
[[nodiscard]] AlVal xa_air_ra_ivinfo_safepoints(auto info) {
  return al_at_c<3>(info);
}

/// Accessor for the ordered list of linear non-tail call instruction positions.
[[nodiscard]] AlVal xa_air_ra_ivinfo_calls(auto info) {
  return al_at_c<4>(info);
}

/// Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering.
[[nodiscard]] AlVal xa_air_ra_ivinfo_clobbers(auto info) {
  return al_at_c<5>(info);
}

/// Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing.
[[nodiscard]] AlVal xa_air_ra_ivinfo_arena_exits(auto info) {
  return al_at_c<6>(info);
}

/// Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds.
[[nodiscard]] AlVal xa_air_ra_ivinfo_blk_spans(auto info) {
  return al_at_c<7>(info);
}

/// Accessor for linear positions where a MIR op illegally clobbers live hardware flags.
[[nodiscard]] AlVal xa_air_ra_ivinfo_flag_clobs(auto info) {
  return al_at_c<9>(info);
}

/// Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk).
[[nodiscard]] AlVal xa_air_ra_ivinfo_csps(auto info) {
  if (al_len(info) > int64_t{10}) {
    return al_at_c<10>(info);
  } else {
    return nullptr;
  }
}

/// Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
/// built without the interval walk).
[[nodiscard]] AlVal xa_air_ra_ivinfo_soft(auto info) {
  if (al_len(info) > int64_t{11}) {
    return al_at_c<11>(info);
  } else {
    return nullptr;
  }
}

/// Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
/// clobber masks), or nil for the checker's bundles.
[[nodiscard]] AlVal xa_air_ra_ivinfo_clob_map(auto info) {
  if (al_len(info) > int64_t{12}) {
    return al_at_c<12>(info);
  } else {
    return nullptr;
  }
}

/// Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
/// Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
[[nodiscard]] AlVal xa_air_ra_arena_id_key(auto bid, auto idx) {
  return al_fx_add(al_fx_mul(bid, int64_t{65536}), idx);
}

/// Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site.
[[nodiscard]] AlVal xa_air_ra_assign_arena_ids_insts(auto minsts, auto i, auto n, auto bid, auto next_rid, auto id_map) {
  if (i >= n) {
    return al_cons(next_rid, id_map);
  } else {
    const auto fl = al_at_c<4>(al_vec_ref(minsts, i));
    if (!((fl & int64_t{16}) == int64_t{0})) {
      return xa_air_ra_assign_arena_ids_insts(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        bid,
        al_fx_add(next_rid, int64_t{1}),
        al_put(id_map, xa_air_ra_arena_id_key(bid, i), next_rid)
      );
    } else {
      return xa_air_ra_assign_arena_ids_insts(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        bid,
        next_rid,
        id_map
      );
    }
  }
}

/// Assigns deterministic integer arena region IDs across all blocks of a MIR function.
[[nodiscard]] AlVal xa_air_ra_assign_arena_ids_blks(auto blks, auto i, auto n, auto next_rid, auto id_map) {
  if (i >= n) {
    return id_map;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = al_at_c<4>(blk);
    const auto r = xa_air_ra_assign_arena_ids_insts(
      minsts,
      int64_t{0},
      al_len(minsts),
      i,
      next_rid,
      id_map
    );
    return xa_air_ra_assign_arena_ids_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
/// Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
/// `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
[[nodiscard]] AlVal xa_air_ra_arena_blk_step(auto minsts, auto i, auto n, auto bid, auto id_map, auto astk, auto cstk, auto ce_rem, auto h_acc) {
  if (i >= n) {
    return std::vector<AlVal>{astk, cstk, al_reverse(h_acc)};
  } else {
    const auto fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i));
    const auto ce_hit = (al_is_pair(ce_rem) && (al_head(al_head(ce_rem)) == i));
    const auto ce_next = al_if(al_truthy(ce_hit), [&]() { return al_tail(ce_rem); }, [&]() { return ce_rem; });
    const auto h_acc1 = al_if(al_truthy(ce_hit), [&]() { return al_cons(al_list(al_tail(al_head(ce_rem)), astk, cstk), h_acc); }, [&]() { return h_acc; });
    const auto cstk1 = [&]() -> AlVal {
      if (al_truthy(ce_hit)) {
        return al_cons(al_tail(al_head(ce_rem)), cstk);
      } else if (!((fl & int64_t{128}) == int64_t{0})) {
        if (al_is_pair(cstk)) {
          return al_tail(cstk);
        } else {
          return nullptr;
        }
      } else {
        return cstk;
      }
    }();
    const auto astk1 = [&]() -> AlVal {
      if (!((fl & int64_t{16}) == int64_t{0})) {
        const auto rid0 = al_get(id_map, xa_air_ra_arena_id_key(bid, i));
        const auto rid = al_if(al_is_null(rid0), [&]() { return int64_t{1}; }, [&]() { return rid0; });
        return al_cons(rid, astk);
      } else if (!((fl & int64_t{32}) == int64_t{0})) {
        if (al_is_pair(astk)) {
          return al_tail(astk);
        } else {
          return nullptr;
        }
      } else {
        return astk;
      }
    }();
    return xa_air_ra_arena_blk_step(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      bid,
      id_map,
      astk1,
      cstk1,
      ce_next,
      h_acc1
    );
  }
}

/// Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers.
[[nodiscard]] AlVal xa_air_ra_arena_prop_handlers(auto h_edges, auto nblks, auto arena_in, auto cstk_in, auto q, auto vis) {
  if (al_is_null(h_edges)) {
    return std::vector<AlVal>{arena_in, cstk_in, q, vis};
  } else {
    const auto he = al_head(h_edges);
    const auto s = al_nth(int64_t{0}, he);
    const auto h_astk = al_nth(int64_t{1}, he);
    const auto h_cstk = al_nth(int64_t{2}, he);
    if ((s >= int64_t{0}) && (s < nblks) && (!(al_has(vis, s)))) {
      return xa_air_ra_arena_prop_handlers(
        al_tail(h_edges),
        nblks,
        al_put(arena_in, s, h_astk),
        al_put(cstk_in, s, h_cstk),
        xa_air_ra_q_push(s, q),
        al_put(vis, s, true)
      );
    } else {
      return xa_air_ra_arena_prop_handlers(al_tail(h_edges), nblks, arena_in, cstk_in, q, vis);
    }
  }
}

/// Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
/// abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
[[nodiscard]] AlVal xa_air_ra_arena_prop_succs(auto succs, auto out_astk, auto out_cstk, auto nblks, auto arena_in, auto cstk_in, auto q, auto vis) {
  if (al_is_null(succs)) {
    return std::vector<AlVal>{arena_in, cstk_in, q, vis};
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < nblks) && (!(al_has(vis, s)))) {
      return xa_air_ra_arena_prop_succs(
        al_tail(succs),
        out_astk,
        out_cstk,
        nblks,
        al_put(arena_in, s, out_astk),
        al_put(cstk_in, s, out_cstk),
        xa_air_ra_q_push(s, q),
        al_put(vis, s, true)
      );
    } else {
      return xa_air_ra_arena_prop_succs(
        al_tail(succs),
        out_astk,
        out_cstk,
        nblks,
        arena_in,
        cstk_in,
        q,
        vis
      );
    }
  }
}

/// Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack.
[[nodiscard]] AlVal xa_air_ra_arena_wl_loop(auto q, auto vis, auto blks, auto nblks, auto id_map, auto arena_in, auto cstk_in) {
  if (al_truthy(xa_air_ra_q_empty_p(q))) {
    return al_cons(arena_in, cstk_in);
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const auto blk = al_vec_ref(blks, bid);
    const auto in_astk = al_get(arena_in, bid);
    const auto in_cstk = al_get(cstk_in, bid);
    const auto minsts = xa_air_ra_mblk_minsts(blk);
    const auto step = xa_air_ra_arena_blk_step(
      minsts,
      int64_t{0},
      al_len(minsts),
      bid,
      id_map,
      in_astk,
      in_cstk,
      xa_air_ra_mblk_catch_enters(blk),
      nullptr
    );
    const auto r1 = xa_air_ra_arena_prop_handlers(al_at_c<2>(step), nblks, arena_in, cstk_in, q1, vis);
    const auto res = xa_air_ra_arena_prop_succs(
      xa_air_ra_mblk_norm_succs(blk),
      al_at_c<0>(step),
      al_at_c<1>(step),
      nblks,
      al_at_c<0>(r1),
      al_at_c<1>(r1),
      al_at_c<2>(r1),
      al_at_c<3>(r1)
    );
    return xa_air_ra_arena_wl_loop(
      al_at_c<2>(res),
      al_at_c<3>(res),
      blks,
      nblks,
      id_map,
      al_at_c<0>(res),
      al_at_c<1>(res)
    );
  }
}

/// True when two arena region stacks are the same list of region ids.
[[nodiscard]] AlVal xa_air_ra_arena_stk_eq_p(auto a, auto b) {
  if (al_is_null(a)) {
    return al_is_null(b);
  } else if (al_is_null(b)) {
    return nullptr;
  } else if (!(al_head(a) == al_head(b))) {
    return nullptr;
  } else {
    return xa_air_ra_arena_stk_eq_p(al_tail(a), al_tail(b));
  }
}

/// True when target block `s` is in range and was either never reached by the forward pass or reached with a
/// different region stack than `stk`, leaving its entry region undetermined.
[[nodiscard]] AlVal xa_air_ra_arena_snap_conflict_p(auto s, auto stk, auto nblks, auto arena_in) {
  return ((s >= int64_t{0}) &&
    (s < nblks) &&
    ((!(al_has(arena_in, s))) ||
      (!(al_truthy(xa_air_ra_arena_stk_eq_p(al_get(arena_in, s), stk))))));
}

/// Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil.
[[nodiscard]] AlVal xa_air_ra_arena_hsnap_conflict_blk(auto hsnaps, auto nblks, auto arena_in) {
  if (al_is_null(hsnaps)) {
    return nullptr;
  } else {
    const auto he = al_head(hsnaps);
    const auto s = al_nth(int64_t{0}, he);
    if (al_truthy(xa_air_ra_arena_snap_conflict_p(s, al_nth(int64_t{1}, he), nblks, arena_in))) {
      return s;
    } else {
      return xa_air_ra_arena_hsnap_conflict_blk(al_tail(hsnaps), nblks, arena_in);
    }
  }
}

/// Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
/// A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
/// list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
[[nodiscard]] AlVal xa_air_ra_arena_succ_conflict_blk(auto succs, auto stk, auto nblks, auto arena_in) {
  if (al_is_null(succs)) {
    return nullptr;
  } else {
    const auto s = al_head(succs);
    if ((s < int64_t{0}) || (s >= nblks)) {
      return xa_air_ra_arena_succ_conflict_blk(al_tail(succs), stk, nblks, arena_in);
    } else if ((!(al_has(arena_in, s))) ||
      (!(al_truthy(xa_air_ra_arena_stk_eq_p(al_get(arena_in, s), stk))))) {
      return s;
    } else {
      return xa_air_ra_arena_succ_conflict_blk(al_tail(succs), stk, nblks, arena_in);
    }
  }
}

/// Returns the target block id of the first merge reached with two different arena region stacks, else nil.
/// Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
/// unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
[[nodiscard]] AlVal xa_air_ra_arena_conflict_blk(auto blks, auto i, auto nblks, auto id_map, auto arena_in, auto cstk_in) {
  if (i >= nblks) {
    return nullptr;
  } else if (!(al_has(arena_in, i))) {
    return xa_air_ra_arena_conflict_blk(
      blks,
      al_fx_add(i, int64_t{1}),
      nblks,
      id_map,
      arena_in,
      cstk_in
    );
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto minsts = xa_air_ra_mblk_minsts(blk);
    const auto step = xa_air_ra_arena_blk_step(
      minsts,
      int64_t{0},
      al_len(minsts),
      i,
      id_map,
      al_get(arena_in, i),
      al_get(cstk_in, i),
      xa_air_ra_mblk_catch_enters(blk),
      nullptr
    );
    const auto hc = xa_air_ra_arena_hsnap_conflict_blk(al_at_c<2>(step), nblks, arena_in);
    if (!al_is_null(hc)) {
      return hc;
    } else {
      const auto sc = xa_air_ra_arena_succ_conflict_blk(
        xa_air_ra_mblk_norm_succs(blk),
        al_at_c<0>(step),
        nblks,
        arena_in
      );
      if (!al_is_null(sc)) {
        return sc;
      } else {
        return xa_air_ra_arena_conflict_blk(
          blks,
          al_fx_add(i, int64_t{1}),
          nblks,
          id_map,
          arena_in,
          cstk_in
        );
      }
    }
  }
}

/// Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
/// refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
[[nodiscard]] AlVal xa_air_ra_arena_cfg_probe(auto blks) {
  const auto nblks = al_len(blks);
  if (nblks == int64_t{0}) {
    return al_list(AlMap{}, AlMap{}, nullptr, AlMap{});
  } else {
    const auto id_map = xa_air_ra_assign_arena_ids_blks(blks, int64_t{0}, nblks, int64_t{1}, AlMap{});
    if (al_len(id_map) == int64_t{0}) {
      return al_list(id_map, AlMap{}, nullptr, AlMap{});
    } else {
      const auto init_q = xa_air_ra_q_push(int64_t{0}, al_cons(nullptr, nullptr));
      const auto init_vis = al_put(AlMap{}, int64_t{0}, true);
      const auto wl = xa_air_ra_arena_wl_loop(
        init_q,
        init_vis,
        blks,
        nblks,
        id_map,
        al_put(AlMap{}, int64_t{0}, nullptr),
        al_put(AlMap{}, int64_t{0}, nullptr)
      );
      const auto arena_in = al_head(wl);
      const auto cstk_in = al_tail(wl);
      return al_list(
        id_map,
        arena_in,
        xa_air_ra_arena_conflict_blk(blks, int64_t{0}, nblks, id_map, arena_in, cstk_in),
        cstk_in
      );
    }
  }
}

/// Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
/// when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
/// region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
[[nodiscard]] AlVal xa_air_ra_compute_arena_cfg(auto blks, [[maybe_unused]] auto order) {
  const auto pr = xa_air_ra_arena_cfg_probe(blks);
  const auto bid = al_nth(int64_t{2}, pr);
  if (al_is_null(bid)) {
    return al_cons(al_nth(int64_t{0}, pr), al_nth(int64_t{1}, pr));
  } else {
    throw std::runtime_error(al_str(al_cat("air-ra: ambiguous arena region stack at block ", al_cat(al_str(bid), al_cat(" (", al_cat(al_str(xa_air_ra_mblk_name(al_vec_ref(blks, bid))), "): it is reached with two different enclosing with-arena regions"))))));
  }
}

/// Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely.
[[nodiscard]] AlVal xa_air_ra_compute_must_spill_loop(auto blks, auto ord, auto live_in, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    if (al_truthy(al_at_c<7>(blk))) {
      const auto lin = al_vec_ref(live_in, bid);
      const auto ps = xa_air_ra_iset_from_list(al_at_c<3>(blk));
      const auto nonp = xa_air_ra_iset_diff(lin, ps);
      return xa_air_ra_compute_must_spill_loop(
        blks,
        al_tail(ord),
        live_in,
        xa_air_ra_wl_set_loop(nonp, m)
      );
    } else {
      return xa_air_ra_compute_must_spill_loop(blks, al_tail(ord), live_in, m);
    }
  }
}

/// Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen.
[[nodiscard]] XaAirRaSpanMap xa_air_ra_iv_extend_span(int64_t vid, int64_t pos, XaAirRaSpanMap spans) {
  const auto sp = al_get(spans, vid);
  if (al_is_null(sp)) {
    return al_put(spans, vid, al_cons(pos, pos));
  } else {
    const auto s0 = al_head(sp);
    const auto e0 = al_tail(sp);
    if ((pos >= s0) && (pos <= e0)) {
      return spans;
    } else {
      return al_put(spans, vid, al_cons(xa_air_ra_min2(s0, pos), xa_air_ra_max2(e0, pos)));
    }
  }
}

/// Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
/// order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
[[nodiscard]] XaAirRaIntMap xa_air_ra_iv_note_start(int64_t vid, int64_t pos, XaAirRaIntMap starts) {
  if (al_has(starts, vid)) {
    return starts;
  } else {
    return al_put(starts, vid, pos);
  }
}

/// Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
/// namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
[[nodiscard]] AlVal xa_air_ra_iv_note_start_min(auto vid, auto pos, auto starts) {
  const auto cur = al_get(starts, vid);
  if (al_is_null(cur) || (pos < cur)) {
    return al_put(starts, vid, pos);
  } else {
    return starts;
  }
}

/// Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`.
[[nodiscard]] XaAirRaIntMap xa_air_ra_iv_note_start_vids(XaAirRaIset vids, int64_t pos, XaAirRaIntMap starts) {
  if (al_is_null(vids)) {
    return starts;
  } else {
    return xa_air_ra_iv_note_start_vids(
      al_tail(vids),
      pos,
      xa_air_ra_iv_note_start(al_head(vids), pos, starts)
    );
  }
}

/// Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
/// to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
[[nodiscard]] AlVal xa_air_ra_iv_extend_uses(auto uses, auto ipos, auto st_p, auto spans, auto fixed_ev) {
  if (al_is_null(uses)) {
    return al_cons(spans, fixed_ev);
  } else {
    const auto u = al_head(uses);
    const auto vid = al_at_c<1>(u);
    const auto con = al_at_c<2>(u);
    const auto sp1 = al_if(al_truthy(st_p), [&]() { return xa_air_ra_iv_note_start(vid, al_narrow<int64_t>(ipos), al_narrow<XaAirRaIntMap>(spans)); }, [&]() { return spans; });
    const auto fe1 = al_if((al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))), [&]() { return al_cons(al_cons(vid, al_nth(int64_t{1}, con)), fixed_ev); }, [&]() { return fixed_ev; });
    return xa_air_ra_iv_extend_uses(al_tail(uses), ipos, st_p, sp1, fe1);
  }
}

/// Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
/// tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
[[nodiscard]] AlVal xa_air_ra_iv_extend_defs(auto defs, auto uses, auto ipos, auto cur_rid, auto st_p, auto spans, auto fixed_ev, auto tied_ev, auto arena_m) {
  if (al_is_null(defs)) {
    return std::vector<AlVal>{spans, fixed_ev, tied_ev, arena_m};
  } else {
    const auto d = al_head(defs);
    const auto vid = al_at_c<1>(d);
    const auto con = al_at_c<2>(d);
    const auto dpos = al_if(al_eq(con, al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto sp1 = [&]() -> AlVal {
      if (!al_truthy(st_p)) {
        return spans;
      } else if (al_eq(con, al_sym("early"))) {
        return xa_air_ra_iv_note_start_min(vid, dpos, spans);
      } else {
        return xa_air_ra_iv_note_start(vid, dpos, al_narrow<XaAirRaIntMap>(spans));
      }
    }();
    const auto fm1 = al_if((al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))), [&]() { return al_cons(al_cons(vid, al_nth(int64_t{1}, con)), fixed_ev); }, [&]() { return fixed_ev; });
    const auto tm1 = [&]() -> AlVal {
      if (al_is_pair(con) && al_eq(al_head(con), al_sym("tied")) && al_is_pair(al_tail(con))) {
        const auto uidx = al_nth(int64_t{1}, con);
        if (al_is_int(uidx) && (uidx >= int64_t{0}) && (uidx < xa_list_len(uses))) {
          return al_cons(al_cons(vid, al_at_c<1>(al_nth(uidx, uses))), tied_ev);
        } else {
          return tied_ev;
        }
      } else {
        return tied_ev;
      }
    }();
    const auto am1 = al_if((!al_is_null(cur_rid)), [&]() { return al_put(arena_m, vid, cur_rid); }, [&]() { return arena_m; });
    return xa_air_ra_iv_extend_defs(al_tail(defs), uses, ipos, cur_rid, st_p, sp1, fm1, tm1, am1);
  }
}

/// Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry.
[[nodiscard]] AlVal xa_air_ra_iv_mark_vids_arena(auto vids, auto rid, auto arena_m) {
  if (al_is_null(vids) || al_is_null(rid)) {
    return arena_m;
  } else {
    return xa_air_ra_iv_mark_vids_arena(al_tail(vids), rid, al_put(arena_m, al_head(vids), rid));
  }
}

/// True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
/// hint to record for them.
[[nodiscard]] AlVal xa_air_ra_opnds_plain_p(auto opnds) {
  if (al_is_null(opnds)) {
    return true;
  } else if (al_is_pair(al_at_c<2>(al_head(opnds)))) {
    return nullptr;
  } else {
    return xa_air_ra_opnds_plain_p(al_tail(opnds));
  }
}

/// Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
/// non-call instruction, see xa-air-ra-clob-map-with-soft).
[[nodiscard]] AlVal xa_air_ra_walk_soft_uses(auto uses, auto ipos, auto acc) {
  if (al_is_null(uses)) {
    return acc;
  } else {
    const auto u = al_head(uses);
    const auto con = al_at_c<2>(u);
    return xa_air_ra_walk_soft_uses(
      al_tail(uses),
      ipos,
      al_if((al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, con), al_cons(ipos, al_at_c<1>(u))), acc); }, [&]() { return acc; })
    );
  }
}

/// Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
/// first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
/// `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
// local
[[nodiscard]] AlVal xa_air_ra_iv_walk_insts(std::vector<AlVal> minsts, int64_t i, int64_t n, int64_t blk_start, int64_t bid, auto id_map, auto astk, auto st_p, auto spans, auto fixed_ev, auto tied_ev, auto arena_m, auto cand, auto flag_open, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc, auto csp_acc, auto soft_acc, auto dlist, auto cand_l, auto x64_p, auto cold_p, auto tied2_ev) {
  if (i >= n) {
    const auto blk_end = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(n, int64_t{1})));
    const auto fr_acc1 = al_if(al_is_null(flag_open), [&]() { return fr_acc; }, [&]() { return al_cons(al_cons(flag_open, blk_end), fr_acc); });
    return std::vector<AlVal>{
      blk_end,
      spans,
      fixed_ev,
      tied_ev,
      arena_m,
      fr_acc1,
      sp_acc,
      call_acc,
      clob_acc,
      ae_acc,
      fclob_acc,
      cand,
      csp_acc,
      soft_acc,
      dlist,
      cand_l,
      tied2_ev,
    };
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto clobs = al_at_c<3>(mi);
    const auto fl = al_at_c<4>(mi);
    if ((fl == int64_t{0}) && al_is_null(clobs) && al_is_null(astk)) {
      const auto ipos = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
      const auto uses = al_at_c<1>(mi);
      const auto defs = al_at_c<2>(mi);
      const auto ur = [&]() -> AlVal {
        if (al_is_null(uses) ||
          ((!al_truthy(st_p)) &&
            al_truthy(al_if(al_is_null(al_tail(uses)), [&]() { return (!al_is_pair(al_at_c<2>(al_head(uses)))); }, [&]() { return xa_air_ra_opnds_plain_p(uses); })))) {
          return nullptr;
        } else {
          return xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev);
        }
      }();
      const auto sp1 = al_if(al_is_null(ur), [&]() { return spans; }, [&]() { return al_head(ur); });
      const auto fm1 = al_if((al_is_null(ur) || al_truthy(cold_p)), [&]() { return fixed_ev; }, [&]() { return al_tail(ur); });
      const auto dr = [&]() -> AlVal {
        if (al_is_null(defs) ||
          ((!al_truthy(st_p)) &&
            al_truthy(al_if(al_is_null(al_tail(defs)), [&]() { return (!al_is_pair(al_at_c<2>(al_head(defs)))); }, [&]() { return xa_air_ra_opnds_plain_p(defs); })))) {
          return nullptr;
        } else {
          return xa_air_ra_iv_extend_defs(defs, uses, ipos, nullptr, st_p, sp1, fm1, tied_ev, arena_m);
        }
      }();
      const auto one_def = (al_is_pair(defs) && al_is_null(al_tail(defs)));
      const auto ohk = al_if((al_truthy(one_def) && al_is_pair(uses)), [&]() { return xa_air_ra_op_hint_kind(al_at_c<0>(mi), x64_p, al_is_null(al_tail(uses))); }, [&]() { return int64_t{0}; });
      const auto copy_p = (ohk == int64_t{4});
      const auto hk0 = al_if(al_truthy(copy_p), [&]() { return int64_t{0}; }, [&]() { return ohk; });
      const auto hk = [&]() -> AlVal {
        if (hk0 == int64_t{0}) {
          return int64_t{0};
        } else if (!al_is_pair(al_at_c<2>(al_head(defs)))) {
          return hk0;
        } else if ((hk0 == int64_t{2}) && al_is_pair(al_tail(uses))) {
          return int64_t{2};
        } else {
          return int64_t{0};
        }
      }();
      const auto tm1 = al_if(al_is_null(dr), [&]() { return tied_ev; }, [&]() { return al_at_c<2>(dr); });
      const auto tm2 = al_if((al_truthy(copy_p) || (hk == int64_t{1}) || (hk == int64_t{3})), [&]() { return xa_air_ra_iv_copy_hint(uses, defs, tm1); }, [&]() { return tm1; });
      const auto t2e = [&]() -> AlVal {
        if ((hk >= int64_t{2}) &&
          al_is_pair(al_tail(uses)) &&
          (!(al_at_c<1>(al_head(uses)) == al_at_c<1>(al_head(al_tail(uses)))))) {
          return al_cons(al_cons(al_at_c<1>(al_head(defs)), al_at_c<1>(al_head(al_tail(uses)))), tied2_ev);
        } else {
          return tied2_ev;
        }
      }();
      const auto cand_new_p = al_and(
        copy_p,
        [&]() -> AlVal {
          return (!(al_at_c<1>(al_head(defs)) == al_at_c<1>(al_head(uses))));
        }
      );
      return xa_air_ra_iv_walk_insts(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        blk_start,
        bid,
        id_map,
        astk,
        st_p,
        al_if(al_is_null(dr), [&]() { return sp1; }, [&]() { return al_at_c<0>(dr); }),
        al_if(al_is_null(dr), [&]() { return fm1; }, [&]() { return al_at_c<1>(dr); }),
        tm2,
        al_if(al_is_null(dr), [&]() { return arena_m; }, [&]() { return al_at_c<3>(dr); }),
        al_if(al_truthy(cand_new_p), [&]() { return al_put(cand, al_at_c<1>(al_head(defs)), al_at_c<1>(al_head(uses))); }, [&]() { return cand; }),
        flag_open,
        fr_acc,
        sp_acc,
        call_acc,
        clob_acc,
        ae_acc,
        fclob_acc,
        csp_acc,
        al_if(al_is_null(ur), [&]() { return soft_acc; }, [&]() { return xa_air_ra_walk_soft_uses(uses, ipos, soft_acc); }),
        [&]() -> AlVal {
          if (al_is_null(defs)) {
            return dlist;
          } else if (al_truthy(one_def)) {
            return al_cons(al_at_c<1>(al_head(defs)), dlist);
          } else {
            return xa_air_ra_liv_opnds_vids(defs, dlist);
          }
        }(),
        al_if(al_truthy(cand_new_p), [&]() { return al_cons(al_at_c<1>(al_head(defs)), cand_l); }, [&]() { return cand_l; }),
        x64_p,
        cold_p,
        t2e
      );
    } else {
      return xa_air_ra_iv_walk_inst_full(
        minsts,
        i,
        n,
        blk_start,
        bid,
        id_map,
        astk,
        st_p,
        spans,
        fixed_ev,
        tied_ev,
        arena_m,
        cand,
        flag_open,
        fr_acc,
        sp_acc,
        call_acc,
        clob_acc,
        ae_acc,
        fclob_acc,
        csp_acc,
        soft_acc,
        dlist,
        cand_l,
        x64_p,
        cold_p,
        tied2_ev
      );
    }
  }
}

/// Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
/// safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
// local
[[nodiscard]] AlVal xa_air_ra_iv_walk_inst_full(std::vector<AlVal> minsts, int64_t i, int64_t n, int64_t blk_start, int64_t bid, auto id_map, auto astk, auto st_p, auto spans, auto fixed_ev, auto tied_ev, auto arena_m, auto cand, auto flag_open, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc, auto csp_acc, auto soft_acc, auto dlist, auto cand_l, auto x64_p, auto cold_p, auto tied2_ev) {
  const auto mi = al_vec_ref(minsts, i);
  const auto clobs = al_at_c<3>(mi);
  const auto fl = al_at_c<4>(mi);
  const auto ipos = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
  const auto uses = al_at_c<1>(mi);
  const auto defs = al_at_c<2>(mi);
  const auto tcall_p = al_if(((fl & int64_t{3}) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_v_tailcall_op_p(al_at_c<0>(mi)); });
  const auto sp_p = ((!al_truthy(tcall_p)) &&
    (!((fl & int64_t{1}) == int64_t{0})) &&
    ((fl & int64_t{256}) == int64_t{0}));
  const auto rcall_p = ((!al_truthy(tcall_p)) && (!((fl & int64_t{2}) == int64_t{0})));
  const auto call_p = al_and(rcall_p, [&]() -> AlVal { return ((fl & int64_t{256}) == int64_t{0}); });
  const auto fdef_p = (!((fl & int64_t{4}) == int64_t{0}));
  const auto fuse_p = (!((fl & int64_t{8}) == int64_t{0}));
  const auto aenter_p = (!((fl & int64_t{16}) == int64_t{0}));
  const auto aexit_p = (!((fl & int64_t{32}) == int64_t{0}));
  const auto fclob_acc1 = [&]() -> AlVal {
    if ((!al_is_null(flag_open)) &&
      (!al_truthy(fuse_p)) &&
      (al_truthy(fdef_p) ||
        al_truthy(rcall_p) ||
        (al_is_pair(clobs) && al_truthy(xa_air_ra_in_list_p("flags", clobs))))) {
      return al_cons(ipos, fclob_acc);
    } else {
      return fclob_acc;
    }
  }();
  const auto fr_acc1 = al_if((al_truthy(fuse_p) && (!al_is_null(flag_open))), [&]() { return al_cons(al_cons(flag_open, ipos), fr_acc); }, [&]() { return fr_acc; });
  const auto flag_open1 = [&]() -> AlVal {
    if (al_truthy(fdef_p)) {
      return ipos;
    } else if (al_truthy(fuse_p)) {
      return nullptr;
    } else {
      return flag_open;
    }
  }();
  const auto closing_rid = al_if((al_truthy(aexit_p) && al_is_pair(astk)), [&]() { return al_head(astk); }, [&]() { return nullptr; });
  const auto astk_after_exit = al_if((al_truthy(aexit_p) && al_is_pair(astk)), [&]() { return al_tail(astk); }, [&]() { return astk; });
  const auto def_rid = al_if(al_is_pair(astk_after_exit), [&]() { return al_head(astk_after_exit); }, [&]() { return nullptr; });
  const auto ur = [&]() -> AlVal {
    if (al_is_null(uses) ||
      ((!al_truthy(st_p)) &&
        ((al_truthy(cold_p) && (!((fl & int64_t{2}) == int64_t{0}))) ||
          al_truthy(al_if(al_is_null(al_tail(uses)), [&]() { return (!al_is_pair(al_at_c<2>(al_head(uses)))); }, [&]() { return xa_air_ra_opnds_plain_p(uses); }))))) {
      return nullptr;
    } else {
      return xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev);
    }
  }();
  const auto sp1 = al_if(al_is_null(ur), [&]() { return spans; }, [&]() { return al_head(ur); });
  const auto fm1 = al_if((al_is_null(ur) || al_truthy(cold_p)), [&]() { return fixed_ev; }, [&]() { return al_tail(ur); });
  const auto dr = [&]() -> AlVal {
    if (al_is_null(defs) ||
      ((!al_truthy(st_p)) &&
        al_is_null(def_rid) &&
        al_truthy(al_if(al_is_null(al_tail(defs)), [&]() { return (!al_is_pair(al_at_c<2>(al_head(defs)))); }, [&]() { return xa_air_ra_opnds_plain_p(defs); })))) {
      return nullptr;
    } else {
      return xa_air_ra_iv_extend_defs(defs, uses, ipos, def_rid, st_p, sp1, fm1, tied_ev, arena_m);
    }
  }();
  const auto one_def = (al_is_pair(defs) && al_is_null(al_tail(defs)));
  const auto ohk = al_if((al_truthy(one_def) && al_is_pair(uses)), [&]() { return xa_air_ra_op_hint_kind(al_at_c<0>(mi), x64_p, al_is_null(al_tail(uses))); }, [&]() { return int64_t{0}; });
  const auto copy_p = (ohk == int64_t{4});
  const auto hk0 = al_if(al_truthy(copy_p), [&]() { return int64_t{0}; }, [&]() { return ohk; });
  const auto hk = [&]() -> AlVal {
    if (hk0 == int64_t{0}) {
      return int64_t{0};
    } else if (!al_is_pair(al_at_c<2>(al_head(defs)))) {
      return hk0;
    } else if ((hk0 == int64_t{2}) && al_is_pair(al_tail(uses))) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  }();
  const auto sp2 = al_if(al_is_null(dr), [&]() { return sp1; }, [&]() { return al_at_c<0>(dr); });
  const auto fm2 = al_if(al_is_null(dr), [&]() { return fm1; }, [&]() { return al_at_c<1>(dr); });
  const auto tm1 = al_if(al_is_null(dr), [&]() { return tied_ev; }, [&]() { return al_at_c<2>(dr); });
  const auto tm2 = al_if((al_truthy(copy_p) || (hk == int64_t{1}) || (hk == int64_t{3})), [&]() { return xa_air_ra_iv_copy_hint(uses, defs, tm1); }, [&]() { return tm1; });
  const auto t2e = [&]() -> AlVal {
    if ((hk >= int64_t{2}) &&
      al_is_pair(al_tail(uses)) &&
      (!(al_at_c<1>(al_head(uses)) == al_at_c<1>(al_head(al_tail(uses)))))) {
      return al_cons(al_cons(al_at_c<1>(al_head(defs)), al_at_c<1>(al_head(al_tail(uses)))), tied2_ev);
    } else {
      return tied2_ev;
    }
  }();
  const auto cand_new_p = al_and(
    copy_p,
    [&]() -> AlVal {
      return (!(al_at_c<1>(al_head(defs)) == al_at_c<1>(al_head(uses))));
    }
  );
  const auto cand1 = al_if(al_truthy(cand_new_p), [&]() { return al_put(cand, al_at_c<1>(al_head(defs)), al_at_c<1>(al_head(uses))); }, [&]() { return cand; });
  const auto am2 = al_if(al_is_null(dr), [&]() { return arena_m; }, [&]() { return al_at_c<3>(dr); });
  const auto astk_next = [&]() -> AlVal {
    if (al_truthy(aenter_p)) {
      const auto rid0 = al_get(id_map, xa_air_ra_arena_id_key(bid, i));
      const auto rid = al_if(al_is_null(rid0), [&]() { return int64_t{1}; }, [&]() { return rid0; });
      return al_cons(rid, astk_after_exit);
    } else {
      return astk_after_exit;
    }
  }();
  const auto sp_acc1 = al_if(al_truthy(sp_p), [&]() { return al_cons(ipos, sp_acc); }, [&]() { return sp_acc; });
  const auto call_acc1 = al_if(al_truthy(call_p), [&]() { return al_cons(ipos, call_acc); }, [&]() { return call_acc; });
  const auto clob_acc1 = al_if(al_is_null(clobs), [&]() { return clob_acc; }, [&]() { return al_cons(al_cons(ipos, clobs), clob_acc); });
  const auto ae_acc1 = al_if(al_truthy(aexit_p), [&]() { return al_cons(al_list(ipos, xa_air_ra_liv_opnds_vids(defs, nullptr), closing_rid), ae_acc); }, [&]() { return ae_acc; });
  const auto csp_acc1 = al_if(((fl & int64_t{256}) == int64_t{0}), [&]() { return csp_acc; }, [&]() { return al_cons(ipos, csp_acc); });
  const auto soft_acc1 = al_if(((!((fl & int64_t{2}) == int64_t{0})) || al_is_null(ur)), [&]() { return soft_acc; }, [&]() { return xa_air_ra_walk_soft_uses(uses, ipos, soft_acc); });
  const auto dlist1 = [&]() -> AlVal {
    if (al_is_null(defs)) {
      return dlist;
    } else if (al_truthy(one_def)) {
      return al_cons(al_at_c<1>(al_head(defs)), dlist);
    } else {
      return xa_air_ra_liv_opnds_vids(defs, dlist);
    }
  }();
  return xa_air_ra_iv_walk_insts(
    minsts,
    al_fx_add(i, int64_t{1}),
    n,
    blk_start,
    bid,
    id_map,
    astk_next,
    st_p,
    sp2,
    fm2,
    tm2,
    am2,
    cand1,
    flag_open1,
    fr_acc1,
    sp_acc1,
    call_acc1,
    clob_acc1,
    ae_acc1,
    fclob_acc1,
    csp_acc1,
    soft_acc1,
    dlist1,
    al_if(al_truthy(cand_new_p), [&]() { return al_cons(al_at_c<1>(al_head(defs)), cand_l); }, [&]() { return cand_l; }),
    x64_p,
    cold_p,
    t2e
  );
}

/// Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
/// 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
/// preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
[[nodiscard]] AlVal xa_air_ra_op_hint_kind(auto op, auto x64_p, auto one_use_p) {
  const auto n = al_len(op);
  if ((n < int64_t{4}) ||
    (!(al_at_c<0>(op) == int64_t{108})) ||
    (!(al_at_c<1>(op) == int64_t{46}))) {
    return int64_t{0};
  } else {
    const auto c = al_at_c<2>(op);
    if (al_truthy(one_use_p) &&
      (n >= int64_t{10}) &&
      (((c == int64_t{118}) && (al_equal(op, "l.val.bits") || al_equal(op, "l.val.from.i64"))) ||
        ((c == int64_t{102}) && al_equal(op, "l.fix.word.t0")) ||
        ((c == int64_t{105}) && al_equal(op, "l.i64.to.ptr")) ||
        ((c == int64_t{112}) && al_equal(op, "l.ptr.to.i64")))) {
      return int64_t{4};
    } else if (al_truthy(one_use_p) && (c == int64_t{102}) && al_equal(op, "l.fix.word")) {
      return int64_t{1};
    } else if (!al_truthy(x64_p)) {
      return xa_air_ra_a64_hint_kind(op, c);
    } else if (c == int64_t{97}) {
      if (al_equal(op, "l.add") || al_equal(op, "l.and")) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    } else if (c == int64_t{111}) {
      if (al_equal(op, "l.or")) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    } else if (c == int64_t{120}) {
      if (al_equal(op, "l.xor")) {
        return int64_t{2};
      } else {
        return int64_t{0};
      }
    } else if (c == int64_t{109}) {
      if (al_equal(op, "l.mul")) {
        return int64_t{3};
      } else {
        return int64_t{0};
      }
    } else if (c == int64_t{110}) {
      if (al_equal(op, "l.not") || al_equal(op, "l.neg")) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else if (c == int64_t{98}) {
      if (al_equal(op, "l.bswap")) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  }
}

/// Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing).
[[nodiscard]] AlVal xa_air_ra_copy_op_p(auto op) {
  return ((al_len(op) >= int64_t{10}) &&
    (al_at_c<0>(op) == int64_t{108}) &&
    (al_equal(op, "l.i64.to.ptr") ||
      al_equal(op, "l.ptr.to.i64") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.val.from.i64") ||
      al_equal(op, "l.fix.word.t0")));
}

/// Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
/// register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
/// `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
[[nodiscard]] AlVal xa_air_ra_iv_copy_hint(auto uses, auto defs, auto tied_ev) {
  const auto dv = al_at_c<1>(al_head(defs));
  const auto uv = al_at_c<1>(al_head(uses));
  if (al_is_int(dv) && al_is_int(uv) && (uv >= int64_t{0})) {
    return al_cons(al_cons(dv, al_list(uv)), tied_ev);
  } else {
    return tied_ev;
  }
}

/// Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
/// metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
/// safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
/// x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
[[nodiscard]] AlVal xa_air_ra_iv_walk_blks(auto ord, auto blks, auto live_in, auto live_out, auto id_map, auto arena_in, auto cur_pos, auto st_p, auto spans, auto fixed_ev, auto tied_ev, auto arena_m, auto cand, auto fr_acc, auto sp_acc, auto call_acc, auto clob_acc, auto ae_acc, auto fclob_acc, auto blk_spans, auto csp_acc, auto soft_acc, auto dlist, auto cand_l, auto x64_p, auto tied2_ev) {
  if (al_is_null(ord)) {
    return std::vector<AlVal>{
      spans,
      fixed_ev,
      tied_ev,
      arena_m,
      al_reverse(fr_acc),
      al_reverse(sp_acc),
      al_reverse(call_acc),
      al_reverse(clob_acc),
      al_reverse(ae_acc),
      al_reverse(fclob_acc),
      blk_spans,
      cand,
      al_reverse(csp_acc),
      soft_acc,
      dlist,
      cand_l,
      cur_pos,
      tied2_ev,
    };
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto blk_start = cur_pos;
    const auto params = al_at_c<3>(blk);
    const auto minsts = al_at_c<4>(blk);
    const auto astk = al_if((al_len(arena_in) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(arena_in, bid); });
    const auto in_rid = al_if(al_is_pair(astk), [&]() { return al_head(astk); }, [&]() { return nullptr; });
    const auto sp1 = [&]() -> AlVal {
      if (al_truthy(st_p)) {
        return xa_air_ra_iv_note_start_vids(
          params,
          blk_start,
          xa_air_ra_iv_note_start_vids(
            al_vec_ref(live_in, bid),
            blk_start,
            al_narrow<XaAirRaIntMap>(spans)
          )
        );
      } else {
        return spans;
      }
    }();
    const auto am0 = xa_air_ra_iv_mark_vids_arena(params, in_rid, arena_m);
    const auto wres = xa_air_ra_iv_walk_insts(
      minsts,
      int64_t{0},
      al_len(minsts),
      blk_start,
      bid,
      id_map,
      astk,
      st_p,
      sp1,
      fixed_ev,
      tied_ev,
      am0,
      cand,
      nullptr,
      fr_acc,
      sp_acc,
      call_acc,
      clob_acc,
      ae_acc,
      fclob_acc,
      csp_acc,
      soft_acc,
      xa_rev_prepend(params, dlist),
      cand_l,
      x64_p,
      al_at_c<2>(blk),
      tied2_ev
    );
    const auto blk_end = al_at_c<0>(wres);
    const auto sp2 = al_if(al_truthy(st_p), [&]() { return xa_air_ra_iv_note_start_vids(al_vec_ref(live_out, bid), blk_end, al_at_c<1>(wres)); }, [&]() { return al_at_c<1>(wres); });
    const auto bs1 = al_put(blk_spans, bid, al_cons(blk_start, blk_end));
    return xa_air_ra_iv_walk_blks(
      al_tail(ord),
      blks,
      live_in,
      live_out,
      id_map,
      arena_in,
      blk_end,
      st_p,
      sp2,
      al_at_c<2>(wres),
      al_at_c<3>(wres),
      al_at_c<4>(wres),
      al_at_c<11>(wres),
      al_at_c<5>(wres),
      al_at_c<6>(wres),
      al_at_c<7>(wres),
      al_at_c<8>(wres),
      al_at_c<9>(wres),
      al_at_c<10>(wres),
      bs1,
      al_at_c<12>(wres),
      al_at_c<13>(wres),
      al_at_c<14>(wres),
      al_at_c<15>(wres),
      x64_p,
      al_at_c<16>(wres)
    );
  }
}

/// Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position).
[[nodiscard]] AlVal xa_air_ra_iv_note_end(auto vid, auto pos, auto starts, auto spans) {
  if (al_has(spans, vid)) {
    return spans;
  } else {
    return al_put(spans, vid, al_cons(al_get(starts, vid), pos));
  }
}

/// Reverse-walk span ends for every vreg ID in a list at `pos`.
[[nodiscard]] AlVal xa_air_ra_iv_note_end_vids(auto vids, auto pos, auto starts, auto spans) {
  if (al_is_null(vids)) {
    return spans;
  } else {
    return xa_air_ra_iv_note_end_vids(
      al_tail(vids),
      pos,
      starts,
      xa_air_ra_iv_note_end(al_head(vids), pos, starts, spans)
    );
  }
}

/// Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses).
[[nodiscard]] AlVal xa_air_ra_iv_note_end_uses(auto uses, auto pos, auto starts, auto spans) {
  if (al_is_null(uses)) {
    return spans;
  } else {
    return xa_air_ra_iv_note_end_uses(
      al_tail(uses),
      pos,
      starts,
      xa_air_ra_iv_note_end(al_at_c<1>(al_head(uses)), pos, starts, spans)
    );
  }
}

/// Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
/// namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
[[nodiscard]] AlVal xa_air_ra_iv_note_end_max(auto vid, auto pos, auto starts, auto spans) {
  const auto cur = al_get(spans, vid);
  if (al_is_null(cur)) {
    return al_put(spans, vid, al_cons(al_get(starts, vid), pos));
  } else if (al_tail(cur) < pos) {
    return al_put(spans, vid, al_cons(al_head(cur), pos));
  } else {
    return spans;
  }
}

/// Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise).
[[nodiscard]] AlVal xa_air_ra_iv_note_end_defs(auto defs, auto ipos, auto starts, auto spans) {
  if (al_is_null(defs)) {
    return spans;
  } else {
    const auto d = al_head(defs);
    return xa_air_ra_iv_note_end_defs(
      al_tail(defs),
      ipos,
      starts,
      al_if(al_eq(al_at_c<2>(d), al_sym("early")), [&]() { return xa_air_ra_iv_note_end(al_at_c<1>(d), ipos, starts, spans); }, [&]() { return xa_air_ra_iv_note_end_max(al_at_c<1>(d), al_fx_add(ipos, int64_t{1}), starts, spans); })
    );
  }
}

/// Visits one block's instructions last-to-first (defs before uses) recording span ends.
[[nodiscard]] AlVal xa_air_ra_iv_rev_insts(auto minsts, auto i, auto blk_start, auto starts, auto spans) {
  if (i < int64_t{0}) {
    return spans;
  } else {
    const auto ipos = al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto mi = al_vec_ref(minsts, i);
    const auto s1 = xa_air_ra_iv_note_end_defs(al_at_c<2>(mi), ipos, starts, spans);
    return xa_air_ra_iv_rev_insts(
      minsts,
      al_fx_sub(i, int64_t{1}),
      blk_start,
      starts,
      xa_air_ra_iv_note_end_uses(al_at_c<1>(mi), ipos, starts, s1)
    );
  }
}

/// Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
/// (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
[[nodiscard]] AlVal xa_air_ra_iv_rev_blks(auto rord, auto blks, auto live_in, auto live_out, auto blk_spans, auto starts, auto spans) {
  if (al_is_null(rord)) {
    return spans;
  } else {
    const auto bid = al_head(rord);
    const auto blk = al_vec_ref(blks, bid);
    const auto bs = al_get(blk_spans, bid);
    const auto blk_start = al_head(bs);
    const auto minsts = al_at_c<4>(blk);
    const auto s1 = xa_air_ra_iv_note_end_vids(al_vec_ref(live_out, bid), al_tail(bs), starts, spans);
    const auto s2 = xa_air_ra_iv_rev_insts(
      minsts,
      al_fx_sub(al_len(minsts), int64_t{1}),
      blk_start,
      starts,
      s1
    );
    const auto s3 = xa_air_ra_iv_note_end_vids(
      al_at_c<3>(blk),
      al_fx_add(blk_start, int64_t{1}),
      starts,
      s2
    );
    return xa_air_ra_iv_rev_blks(
      al_tail(rord),
      blks,
      live_in,
      live_out,
      blk_spans,
      starts,
      xa_air_ra_iv_note_end_vids(al_vec_ref(live_in, bid), blk_start, starts, s3)
    );
  }
}

/// Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers.
[[nodiscard]] AlVal xa_air_ra_xp_positions(auto sp_list, auto call_list, auto clob_list) {
  return xa_air_ra_iset_union(
    xa_air_ra_iset_union(xa_air_ra_ensure_iset(sp_list), xa_air_ra_ensure_iset(call_list)),
    xa_air_ra_ensure_iset(xa_air_wproof_term_idxs(clob_list, nullptr))
  );
}

/// Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
/// The last bit preserves explicit-clobber-only positions in the compact interval record.
[[nodiscard]] AlVal xa_air_ra_xp_kinds(auto ips, auto sps, auto calls, auto csps, auto acc) {
  if (al_is_null(ips)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ips);
    const auto s1 = xa_macho_adv_ints(sps, p);
    const auto c1 = xa_macho_adv_ints(calls, p);
    const auto k1 = xa_macho_adv_ints(csps, p);
    return xa_air_ra_xp_kinds(
      al_tail(ips),
      s1,
      c1,
      k1,
      al_cons(((((al_is_pair(s1) && (al_head(s1) == p)) ? int64_t{9} : int64_t{8}) | ((al_is_pair(c1) && (al_head(c1) == p)) ? int64_t{2} : int64_t{0})) | ((al_is_pair(k1) && (al_head(k1) == p)) ? int64_t{4} : int64_t{0})), acc)
    );
  }
}

/// Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`.
[[nodiscard]] AlVal xa_air_ra_xp_range_scan(auto hi, auto ipv, auto kv, auto k, auto n, auto bits, auto acc) {
  if ((k >= n) || (al_vec_ref(ipv, k) >= hi)) {
    return al_cons(bits, acc);
  } else {
    return xa_air_ra_xp_range_scan(
      hi,
      ipv,
      kv,
      al_fx_add(k, int64_t{1}),
      n,
      (bits | al_vec_ref(kv, k)),
      al_cons(al_vec_ref(ipv, k), acc)
    );
  }
}

/// Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
/// Returns `(kind-bits . positions)`, positions ascending.
[[nodiscard]] AlVal xa_air_ra_xp_ranges(auto rs, auto ipv, auto kv, auto n, auto bits, auto acc) {
  if (al_is_null(rs)) {
    return al_cons(bits, al_reverse(acc));
  } else {
    const auto r = xa_air_ra_xp_range_scan(
      al_tail(al_head(rs)),
      ipv,
      kv,
      xa_air_ra_vec_first_gt(ipv, al_head(al_head(rs)), int64_t{0}, n),
      n,
      bits,
      acc
    );
    return xa_air_ra_xp_ranges(al_tail(rs), ipv, kv, n, al_head(r), al_tail(r));
  }
}

/// Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
/// results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
/// (`csp-list`) get kind bit 4.
[[nodiscard]] AlVal xa_air_ra_xp_context(auto sp_list, auto call_list, auto clob_list, auto csp_list) {
  const auto sps = xa_air_ra_ensure_iset(sp_list);
  const auto calls = xa_air_ra_ensure_iset(call_list);
  const auto csps = xa_air_ra_ensure_iset(csp_list);
  const auto ips = xa_air_ra_iset_union(xa_air_ra_xp_positions(sps, calls, clob_list), csps);
  if (al_is_null(ips)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      xa_air_list_to_vec(ips),
      xa_air_list_to_vec(xa_air_ra_xp_kinds(ips, sps, calls, csps, nullptr)),
    };
  }
}

/// Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
/// out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
[[nodiscard]] AlVal xa_air_ra_csp_positions(auto ord, auto blks, auto blk_spans, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else {
    const auto bid = al_head(ord);
    const auto bs = al_get(blk_spans, bid);
    const auto minsts = al_at_c<4>(al_vec_ref(blks, bid));
    return xa_air_ra_csp_positions(
      al_tail(ord),
      blks,
      blk_spans,
      al_if(al_is_null(bs), [&]() { return acc; }, [&]() { return xa_air_ra_csp_insts(minsts, int64_t{0}, al_len(minsts), al_head(bs), acc); })
    );
  }
}

/// Prepends the positions of one block's cold-safepoint instructions (reversed accumulation).
[[nodiscard]] AlVal xa_air_ra_csp_insts(auto minsts, auto i, auto n, auto blk_start, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_ra_csp_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      blk_start,
      al_if(((al_at_c<4>(al_vec_ref(minsts, i)) & int64_t{256}) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_fx_add(blk_start, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1}))), acc); })
    );
  }
}

/// Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
/// minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
/// and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
/// unlocked no-heap-regs function.
[[nodiscard]] AlVal xa_air_ra_allow_gc_spill_p(auto mfn, auto catch_p, auto sps) {
  return al_or(
    (!al_is_null(al_at_c<4>(mfn))),
    [&]() -> AlVal {
      return al_or(
        al_and(catch_p, [&]() -> AlVal { return (!al_is_null(al_at_c<5>(mfn))); }),
        [&]() -> AlVal {
          return (!al_is_null(sps));
        }
      );
    }
  );
}

/// Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
/// skipped).
[[nodiscard]] AlVal xa_air_ra_ec_partner_pairs(auto pairs, auto ein, auto eout) {
  if (al_is_null(pairs)) {
    return al_cons(ein, eout);
  } else {
    const auto d = al_head(al_head(pairs));
    const auto sv = al_tail(al_head(pairs));
    if (d == sv) {
      return xa_air_ra_ec_partner_pairs(al_tail(pairs), ein, eout);
    } else {
      return xa_air_ra_ec_partner_pairs(
        al_tail(pairs),
        al_cons(al_cons(d, sv), ein),
        al_cons(al_cons(sv, d), eout)
      );
    }
  }
}

/// Prepends the partner events of every pair of one block's outgoing edge-copy lists.
[[nodiscard]] AlVal xa_air_ra_ec_partner_ecs(auto ecs, auto ein, auto eout) {
  if (al_is_null(ecs)) {
    return al_cons(ein, eout);
  } else {
    const auto r = xa_air_ra_ec_partner_pairs(al_nth(int64_t{1}, al_head(ecs)), ein, eout);
    return xa_air_ra_ec_partner_ecs(al_tail(ecs), al_head(r), al_tail(r));
  }
}

/// Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
/// with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
/// scan, folded per vreg by xa-air-ra-ev-uniq).
[[nodiscard]] AlVal xa_air_ra_ec_partner_maps(auto ord, auto blks, auto ein, auto eout) {
  if (al_is_null(ord)) {
    return al_cons(xa_air_ra_sort_car(al_reverse(ein)), xa_air_ra_sort_car(al_reverse(eout)));
  } else {
    const auto r = xa_air_ra_ec_partner_ecs(al_at_c<6>(al_vec_ref(blks, al_head(ord))), ein, eout);
    return xa_air_ra_ec_partner_maps(al_tail(ord), blks, al_head(r), al_tail(r));
  }
}

/// Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1.
[[nodiscard]] AlVal xa_air_ra_rng_add(auto lo, auto hi, auto rest) {
  if (al_is_pair(rest) && (al_fx_add(hi, int64_t{1}) >= al_head(al_head(rest)))) {
    return al_cons(al_cons(lo, xa_air_ra_max2(hi, al_tail(al_head(rest)))), al_tail(rest));
  } else {
    return al_cons(al_cons(lo, hi), rest);
  }
}

/// Opens a run of `vid` ending at `hi` (its last position in the current block).
[[nodiscard]] AlVal xa_air_ra_rng_open(auto vid, auto hi, auto rng) {
  const auto ent = al_get(rng, vid);
  if (al_is_null(ent)) {
    return al_put(rng, vid, std::vector<AlVal>{true, hi, nullptr, hi});
  } else if (al_truthy(al_at_c<0>(ent))) {
    return rng;
  } else {
    return al_put(rng, vid, std::vector<AlVal>{true, hi, al_at_c<2>(ent), al_at_c<3>(ent)});
  }
}

/// Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered.
[[nodiscard]] AlVal xa_air_ra_rng_close(auto vid, auto lo, auto hi0, auto rng) {
  const auto ent = al_get(rng, vid);
  if (al_is_null(ent)) {
    return al_put(rng, vid, std::vector<AlVal>{nullptr, int64_t{0}, al_list(al_cons(lo, hi0)), hi0});
  } else if (al_truthy(al_at_c<0>(ent))) {
    return al_put(rng, vid, std::vector<AlVal>{
      nullptr,
      int64_t{0},
      xa_air_ra_rng_add(lo, al_at_c<1>(ent), al_at_c<2>(ent)),
      al_at_c<3>(ent),
    });
  } else if (al_is_pair(al_at_c<2>(ent)) &&
    (al_head(al_head(al_at_c<2>(ent))) <= lo) &&
    (hi0 <= al_tail(al_head(al_at_c<2>(ent))))) {
    return rng;
  } else {
    return al_put(rng, vid, std::vector<AlVal>{
      nullptr,
      int64_t{0},
      xa_air_ra_rng_add(lo, hi0, al_at_c<2>(ent)),
      al_at_c<3>(ent),
    });
  }
}

/// Removes key `k` from a small association list `al` (preserving order of remaining entries).
[[nodiscard]] AlVal xa_air_ra_alist_del_int(auto k, auto al, auto acc) {
  if (al_is_null(al)) {
    return al_reverse(acc);
  } else if (al_head(al_head(al)) == k) {
    return xa_rev_prepend(acc, al_tail(al));
  } else {
    return xa_air_ra_alist_del_int(k, al_tail(al), al_cons(al_head(al), acc));
  }
}

/// Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map).
[[nodiscard]] AlVal xa_air_ra_lm_get(auto lm, auto vid) {
  if (al_is_null(lm)) {
    return nullptr;
  } else if (al_is_pair(lm)) {
    return xa_air_ra_alist_get_int(vid, lm);
  } else {
    return al_get(lm, vid);
  }
}

/// Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries).
[[nodiscard]] AlVal xa_air_ra_lm_put(auto lm, auto nlm, auto vid, auto pos) {
  if (al_is_null(lm) || al_is_pair(lm)) {
    if (nlm < int64_t{16}) {
      return al_cons(al_cons(vid, pos), lm);
    } else {
      return al_put(xa_be_leaf_ut_al_map(lm, AlMap{}), vid, pos);
    }
  } else {
    return al_put(lm, vid, pos);
  }
}

/// Deletes `vid` from hybrid block-local map `lm`.
[[nodiscard]] AlVal xa_air_ra_lm_del(auto lm, auto vid) {
  if (al_is_null(lm)) {
    return nullptr;
  } else if (al_is_pair(lm)) {
    return xa_air_ra_alist_del_int(vid, lm, nullptr);
  } else {
    return al_del(lm, vid);
  }
}

/// Returns all keys currently held in hybrid block-local map `lm`.
[[nodiscard]] AlVal xa_air_ra_lm_keys(auto lm) {
  if (al_is_null(lm)) {
    return nullptr;
  } else if (al_is_pair(lm)) {
    return xa_ffi_cstr_saved_regs(lm, nullptr);
  } else {
    return al_map_keys(lm);
  }
}

/// Backward walk over one block, closing defs before opening uses at each instruction. Keep both
/// operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
// local
[[nodiscard]] AlVal xa_air_ra_rngl_insts(std::vector<AlVal> minsts, int64_t i, auto defs, auto uses, int64_t ipos, auto rng, auto lm, auto nlm, auto lout) {
  if (al_is_pair(defs)) {
    const auto d = al_head(defs);
    const auto vid = al_at_c<1>(d);
    const auto p = al_if(al_eq(al_at_c<2>(d), al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto h = al_if((nlm == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_ra_lm_get(lm, vid); });
    if (al_is_null(h)) {
      return xa_air_ra_rngl_insts(
        minsts,
        i,
        al_tail(defs),
        uses,
        ipos,
        xa_air_ra_rng_close(vid, p, p, rng),
        lm,
        nlm,
        lout
      );
    } else {
      return xa_air_ra_rngl_insts(
        minsts,
        i,
        al_tail(defs),
        uses,
        ipos,
        rng,
        xa_air_ra_lm_del(lm, vid),
        al_fx_sub(nlm, int64_t{1}),
        al_cons(al_cons(vid, al_cons(p, h)), lout)
      );
    }
  } else if (al_is_pair(uses)) {
    const auto vid = al_at_c<1>(al_head(uses));
    if ((nlm > int64_t{0}) && (!(al_is_null(xa_air_ra_lm_get(lm, vid))))) {
      return xa_air_ra_rngl_insts(minsts, i, nullptr, al_tail(uses), ipos, rng, lm, nlm, lout);
    } else {
      const auto ent = al_get(rng, vid);
      if ((!al_is_null(ent)) && al_truthy(al_at_c<0>(ent))) {
        return xa_air_ra_rngl_insts(minsts, i, nullptr, al_tail(uses), ipos, rng, lm, nlm, lout);
      } else {
        return xa_air_ra_rngl_insts(
          minsts,
          i,
          nullptr,
          al_tail(uses),
          ipos,
          rng,
          xa_air_ra_lm_put(lm, nlm, vid, ipos),
          al_fx_add(nlm, int64_t{1}),
          lout
        );
      }
    }
  } else if (i <= int64_t{0}) {
    return std::vector<AlVal>{rng, lm, nlm, lout};
  } else {
    const auto j = al_fx_sub(i, int64_t{1});
    const auto mi = al_vec_ref(minsts, j);
    return xa_air_ra_rngl_insts(
      minsts,
      j,
      al_at_c<2>(mi),
      al_at_c<1>(mi),
      al_fx_sub(ipos, int64_t{2}),
      rng,
      lm,
      nlm,
      lout
    );
  }
}

/// Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
/// `(vec rng lm nlm lout)`.
[[nodiscard]] AlVal xa_air_ra_rngl_params(auto ps, auto bs, auto rng, auto lm, auto nlm, auto lout) {
  if (al_is_null(ps)) {
    return std::vector<AlVal>{rng, lm, nlm, lout};
  } else {
    const auto v = al_head(ps);
    const auto h = al_if((nlm == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_ra_lm_get(lm, v); });
    if (al_is_null(h)) {
      return xa_air_ra_rngl_params(
        al_tail(ps),
        bs,
        xa_air_ra_rng_close(v, bs, al_fx_add(bs, int64_t{1}), rng),
        lm,
        nlm,
        lout
      );
    } else {
      return xa_air_ra_rngl_params(
        al_tail(ps),
        bs,
        rng,
        xa_air_ra_lm_del(lm, v),
        al_fx_sub(nlm, int64_t{1}),
        al_cons(al_cons(v, al_cons(bs, h)), lout)
      );
    }
  }
}

/// Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block).
[[nodiscard]] AlVal xa_air_ra_rngl_transfer(auto vid, auto h, auto rng) {
  const auto ent = al_get(rng, vid);
  if (al_is_null(ent)) {
    return al_put(rng, vid, std::vector<AlVal>{true, h, nullptr, h});
  } else {
    return al_put(rng, vid, std::vector<AlVal>{true, h, al_at_c<2>(ent), xa_air_ra_max2(h, al_at_c<3>(ent))});
  }
}

/// Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
/// segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
[[nodiscard]] AlVal xa_air_ra_rngl_close_ins(auto a, auto bs, auto params, auto rng, auto lm, auto lout, auto nloc) {
  if (al_is_null(a)) {
    return std::vector<AlVal>{rng, lout, nloc};
  } else {
    const auto v = al_head(a);
    const auto h = al_if(al_is_null(lm), [&]() { return nullptr; }, [&]() { return xa_air_ra_lm_get(lm, v); });
    if (!al_is_null(h)) {
      return xa_air_ra_rngl_close_ins(
        al_tail(a),
        bs,
        params,
        rng,
        lm,
        al_cons(al_cons(v, al_cons(bs, h)), lout),
        al_fx_add(nloc, int64_t{1})
      );
    } else if ((!al_is_null(params)) && al_truthy(xa_air_l_dual_has_ix_p(v, params))) {
      return xa_air_ra_rngl_close_ins(al_tail(a), bs, params, rng, lm, lout, nloc);
    } else {
      return xa_air_ra_rngl_close_ins(
        al_tail(a),
        bs,
        params,
        xa_air_ra_rng_close(v, bs, bs, rng),
        lm,
        lout,
        nloc
      );
    }
  }
}

/// Opens runs for every vreg of `vids` at `hi`.
[[nodiscard]] AlVal xa_air_ra_rng_open_vids(auto vids, auto hi, auto rng) {
  if (al_is_null(vids)) {
    return rng;
  } else {
    return xa_air_ra_rng_open_vids(al_tail(vids), hi, xa_air_ra_rng_open(al_head(vids), hi, rng));
  }
}

/// Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks).
[[nodiscard]] AlVal xa_air_ra_rngl_boundary_fast(auto a, auto b, auto bs, auto hi, auto rng) {
  if (al_is_null(a)) {
    return xa_air_ra_rng_open_vids(b, hi, rng);
  } else if (al_is_null(b)) {
    return xa_air_ra_rngl_close_ins_fast(a, bs, rng);
  } else if (al_head(a) == al_head(b)) {
    return xa_air_ra_rngl_boundary_fast(al_tail(a), al_tail(b), bs, hi, rng);
  } else if (al_head(a) < al_head(b)) {
    return xa_air_ra_rngl_boundary_fast(
      al_tail(a),
      b,
      bs,
      hi,
      xa_air_ra_rng_close(al_head(a), bs, bs, rng)
    );
  } else {
    return xa_air_ra_rngl_boundary_fast(
      a,
      al_tail(b),
      bs,
      hi,
      xa_air_ra_rng_open(al_head(b), hi, rng)
    );
  }
}

/// Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty.
[[nodiscard]] AlVal xa_air_ra_rngl_close_ins_fast(auto a, auto bs, auto rng) {
  if (al_is_null(a)) {
    return rng;
  } else {
    return xa_air_ra_rngl_close_ins_fast(
      al_tail(a),
      bs,
      xa_air_ra_rng_close(al_head(a), bs, bs, rng)
    );
  }
}

/// Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
/// sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
/// `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
[[nodiscard]] AlVal xa_air_ra_rngl_boundary(auto a, auto b, auto bs, auto hi, auto params, auto rng, auto lm, auto lout, auto nloc) {
  if (al_is_null(a)) {
    return std::vector<AlVal>{xa_air_ra_rng_open_vids(b, hi, rng), lout, nloc};
  } else if (al_is_null(b)) {
    return xa_air_ra_rngl_close_ins(a, bs, params, rng, lm, lout, nloc);
  } else if (al_head(a) == al_head(b)) {
    const auto v = al_head(a);
    const auto h = al_if(al_is_null(lm), [&]() { return nullptr; }, [&]() { return xa_air_ra_lm_get(lm, v); });
    if (!al_is_null(h)) {
      return xa_air_ra_rngl_boundary(
        al_tail(a),
        al_tail(b),
        bs,
        hi,
        params,
        xa_air_ra_rngl_transfer(v, h, rng),
        lm,
        lout,
        al_fx_add(nloc, int64_t{1})
      );
    } else if ((!al_is_null(params)) && al_truthy(xa_air_l_dual_has_ix_p(v, params))) {
      return xa_air_ra_rngl_boundary(
        al_tail(a),
        al_tail(b),
        bs,
        hi,
        params,
        xa_air_ra_rng_open(v, hi, rng),
        lm,
        lout,
        nloc
      );
    } else {
      return xa_air_ra_rngl_boundary(al_tail(a), al_tail(b), bs, hi, params, rng, lm, lout, nloc);
    }
  } else if (al_head(a) < al_head(b)) {
    const auto v = al_head(a);
    const auto h = al_if(al_is_null(lm), [&]() { return nullptr; }, [&]() { return xa_air_ra_lm_get(lm, v); });
    if (!al_is_null(h)) {
      return xa_air_ra_rngl_boundary(
        al_tail(a),
        b,
        bs,
        hi,
        params,
        rng,
        lm,
        al_cons(al_cons(v, al_cons(bs, h)), lout),
        al_fx_add(nloc, int64_t{1})
      );
    } else if ((!al_is_null(params)) && al_truthy(xa_air_l_dual_has_ix_p(v, params))) {
      return xa_air_ra_rngl_boundary(al_tail(a), b, bs, hi, params, rng, lm, lout, nloc);
    } else {
      return xa_air_ra_rngl_boundary(
        al_tail(a),
        b,
        bs,
        hi,
        params,
        xa_air_ra_rng_close(v, bs, bs, rng),
        lm,
        lout,
        nloc
      );
    }
  } else {
    return xa_air_ra_rngl_boundary(
      a,
      al_tail(b),
      bs,
      hi,
      params,
      xa_air_ra_rng_open(al_head(b), hi, rng),
      lm,
      lout,
      nloc
    );
  }
}

/// Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
/// open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
[[nodiscard]] AlVal xa_air_ra_rngl_leftovers(auto ks, auto ins, auto lm, auto entry_p, auto rng, auto lout) {
  if (al_is_null(ks)) {
    return al_cons(rng, lout);
  } else if (al_truthy(xa_air_l_dual_has_ix_p(al_head(ks), ins))) {
    return xa_air_ra_rngl_leftovers(al_tail(ks), ins, lm, entry_p, rng, lout);
  } else if (al_truthy(entry_p)) {
    return xa_air_ra_rngl_leftovers(
      al_tail(ks),
      ins,
      lm,
      entry_p,
      rng,
      al_cons(al_cons(al_head(ks), al_cons(int64_t{0}, xa_air_ra_lm_get(lm, al_head(ks)))), lout)
    );
  } else {
    return xa_air_ra_rngl_leftovers(
      al_tail(ks),
      ins,
      lm,
      entry_p,
      xa_air_ra_rngl_transfer(al_head(ks), xa_air_ra_lm_get(lm, al_head(ks)), rng),
      lout
    );
  }
}

/// Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
/// threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
[[nodiscard]] AlVal xa_air_ra_rng_blks(auto rord, auto blks, auto live_in, auto live_out, auto blk_spans, auto rng, auto lout) {
  if (al_is_null(rord)) {
    return al_cons(rng, lout);
  } else {
    const auto bid = al_head(rord);
    const auto bs = al_head(al_get(blk_spans, bid));
    const auto blk = al_vec_ref(blks, bid);
    const auto minsts = al_at_c<4>(blk);
    const auto n = al_len(minsts);
    const auto params = al_at_c<3>(blk);
    const auto r1 = [&]() -> AlVal {
      if (n == int64_t{0}) {
        return std::vector<AlVal>{rng, nullptr, int64_t{0}, lout};
      } else {
        return xa_air_ra_rngl_insts(
          minsts,
          n,
          nullptr,
          nullptr,
          al_fx_add(bs, al_fx_mul(int64_t{2}, al_fx_add(n, int64_t{1}))),
          rng,
          nullptr,
          int64_t{0},
          lout
        );
      }
    }();
    const auto r2 = [&]() -> AlVal {
      if (al_is_null(params)) {
        return r1;
      } else {
        return xa_air_ra_rngl_params(
          params,
          bs,
          al_at_c<0>(r1),
          al_at_c<1>(r1),
          al_at_c<2>(r1),
          al_at_c<3>(r1)
        );
      }
    }();
    const auto rng2 = al_at_c<0>(r2);
    const auto lm = al_at_c<1>(r2);
    const auto nlm = al_at_c<2>(r2);
    const auto lout2 = al_at_c<3>(r2);
    const auto ins = al_vec_ref(live_in, bid);
    const auto nxt = al_tail(rord);
    if ((nlm == int64_t{0}) && al_is_null(params)) {
      const auto rng3 = [&]() -> AlVal {
        if (al_is_null(nxt)) {
          return xa_air_ra_rngl_close_ins_fast(ins, bs, rng2);
        } else {
          return xa_air_ra_rngl_boundary_fast(
            ins,
            al_vec_ref(live_out, al_head(nxt)),
            bs,
            al_fx_sub(bs, int64_t{1}),
            rng2
          );
        }
      }();
      return xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, rng3, lout2);
    } else {
      const auto r3 = [&]() -> AlVal {
        if (al_is_null(nxt)) {
          return xa_air_ra_rngl_close_ins(ins, bs, params, rng2, lm, lout2, int64_t{0});
        } else {
          return xa_air_ra_rngl_boundary(
            ins,
            al_vec_ref(live_out, al_head(nxt)),
            bs,
            al_fx_sub(bs, int64_t{1}),
            params,
            rng2,
            lm,
            lout2,
            int64_t{0}
          );
        }
      }();
      const auto r4 = [&]() -> AlVal {
        if (al_at_c<2>(r3) < nlm) {
          return xa_air_ra_rngl_leftovers(
            xa_air_ra_lm_keys(lm),
            ins,
            lm,
            al_is_null(nxt),
            al_at_c<0>(r3),
            al_at_c<1>(r3)
          );
        } else {
          return al_cons(al_at_c<0>(r3), al_at_c<1>(r3));
        }
      }();
      return xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, al_head(r4), al_tail(r4));
    }
  }
}

/// Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
/// a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
[[nodiscard]] AlVal xa_air_ra_rng_build(auto rord, auto blks, auto live_in, auto live_out, auto blk_spans) {
  const auto b0 = al_head(rord);
  const auto r = xa_air_ra_rng_blks(
    rord,
    blks,
    live_in,
    live_out,
    blk_spans,
    xa_air_ra_rng_open_vids(
      al_vec_ref(live_out, b0),
      al_fx_sub(al_tail(al_get(blk_spans, b0)), int64_t{1}),
      AlMap{}
    ),
    nullptr
  );
  return al_cons(al_head(r), xa_air_ra_sort_car(al_tail(r)));
}

/// Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher.
// local
// !unique: rh: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rngd_open_vids(auto vids, int64_t hi, int64_t nv, std::vector<int64_t> rh) {
  if (al_is_null(vids)) {
    return rh;
  } else {
    const auto v = al_head(vids);
    if (al_vec_ref(rh, v) >= int64_t{0}) {
      return xa_air_ra_rngd_open_vids(al_tail(vids), hi, nv, rh);
    } else {
      const std::vector<int64_t> rh1 = al_vec_set(rh, v, hi); // !unique
      const auto ek = al_fx_add(nv, v);
      return xa_air_ra_rngd_open_vids(
        al_tail(vids),
        hi,
        nv,
        al_if((al_vec_ref(rh1, ek) < hi), [&]() { return al_vec_set(rh1, ek, hi); }, [&]() { return rh1; })
      );
    }
  }
}

/// Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`).
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_close_ins(auto a, int64_t bs, auto params, int64_t nv, auto nxt, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  if (al_is_null(a)) {
    return xa_air_ra_rngd_blks(nxt, nv, ctx, rh, rr);
  } else {
    const auto v = al_head(a);
    if ((!al_is_null(params)) && al_truthy(xa_air_l_dual_has_ix_p(v, params))) {
      return xa_air_ra_rngd_close_ins(al_tail(a), bs, params, nv, nxt, ctx, rh, rr);
    } else {
      const auto oh = al_vec_ref(rh, v);
      if (oh >= int64_t{0}) {
        return xa_air_ra_rngd_close_ins(
          al_tail(a),
          bs,
          params,
          nv,
          nxt,
          ctx,
          al_vec_set(rh, v, int64_t{-1}),
          al_vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v)))
        );
      } else {
        const auto rs = al_vec_ref(rr, v);
        if (al_is_pair(rs) && (al_head(al_head(rs)) <= bs) && (bs <= al_tail(al_head(rs)))) {
          return xa_air_ra_rngd_close_ins(al_tail(a), bs, params, nv, nxt, ctx, rh, rr);
        } else {
          const auto ek = al_fx_add(nv, v);
          return xa_air_ra_rngd_close_ins(
            al_tail(a),
            bs,
            params,
            nv,
            nxt,
            ctx,
            al_if((al_vec_ref(rh, ek) < bs), [&]() { return al_vec_set(rh, ek, bs); }, [&]() { return rh; }),
            al_vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs))
          );
        }
      }
    }
  }
}

/// Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`).
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_boundary(auto a, auto b, int64_t bs, int64_t hi, auto params, int64_t nv, auto nxt, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  if (al_is_null(a)) {
    return xa_air_ra_rngd_blks(nxt, nv, ctx, xa_air_ra_rngd_open_vids(b, hi, nv, rh), rr);
  } else if (al_is_null(b)) {
    return xa_air_ra_rngd_close_ins(a, bs, params, nv, nxt, ctx, rh, rr);
  } else if (al_head(a) == al_head(b)) {
    const auto v = al_head(a);
    if ((!al_is_null(params)) &&
      al_truthy(xa_air_l_dual_has_ix_p(v, params)) &&
      (al_vec_ref(rh, v) < int64_t{0})) {
      const std::vector<int64_t> rh1 = al_vec_set(rh, v, hi); // !unique
      const auto ek = al_fx_add(nv, v);
      return xa_air_ra_rngd_boundary(
        al_tail(a),
        al_tail(b),
        bs,
        hi,
        params,
        nv,
        nxt,
        ctx,
        al_if((al_vec_ref(rh1, ek) < hi), [&]() { return al_vec_set(rh1, ek, hi); }, [&]() { return rh1; }),
        rr
      );
    } else {
      return xa_air_ra_rngd_boundary(al_tail(a), al_tail(b), bs, hi, params, nv, nxt, ctx, rh, rr);
    }
  } else if (al_head(a) < al_head(b)) {
    const auto v = al_head(a);
    if ((!al_is_null(params)) && al_truthy(xa_air_l_dual_has_ix_p(v, params))) {
      return xa_air_ra_rngd_boundary(al_tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr);
    } else {
      const auto oh = al_vec_ref(rh, v);
      if (oh >= int64_t{0}) {
        return xa_air_ra_rngd_boundary(
          al_tail(a),
          b,
          bs,
          hi,
          params,
          nv,
          nxt,
          ctx,
          al_vec_set(rh, v, int64_t{-1}),
          al_vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v)))
        );
      } else {
        const auto rs = al_vec_ref(rr, v);
        if (al_is_pair(rs) && (al_head(al_head(rs)) <= bs) && (bs <= al_tail(al_head(rs)))) {
          return xa_air_ra_rngd_boundary(al_tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr);
        } else {
          const auto ek = al_fx_add(nv, v);
          return xa_air_ra_rngd_boundary(
            al_tail(a),
            b,
            bs,
            hi,
            params,
            nv,
            nxt,
            ctx,
            al_if((al_vec_ref(rh, ek) < bs), [&]() { return al_vec_set(rh, ek, bs); }, [&]() { return rh; }),
            al_vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs))
          );
        }
      }
    }
  } else {
    const auto v = al_head(b);
    if (al_vec_ref(rh, v) >= int64_t{0}) {
      return xa_air_ra_rngd_boundary(a, al_tail(b), bs, hi, params, nv, nxt, ctx, rh, rr);
    } else {
      const std::vector<int64_t> rh1 = al_vec_set(rh, v, hi); // !unique
      const auto ek = al_fx_add(nv, v);
      return xa_air_ra_rngd_boundary(
        a,
        al_tail(b),
        bs,
        hi,
        params,
        nv,
        nxt,
        ctx,
        al_if((al_vec_ref(rh1, ek) < hi), [&]() { return al_vec_set(rh1, ek, hi); }, [&]() { return rh1; }),
        rr
      );
    }
  }
}

/// Dispatches to entry close-ins or inter-block boundary after closing block parameters.
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_after_params(int64_t nv, auto bctx, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  const auto bs = al_at_c<0>(bctx);
  const auto params = al_at_c<1>(bctx);
  const auto nxt = al_at_c<2>(bctx);
  const auto ins = al_vec_ref(al_at_c<1>(ctx), al_at_c<3>(bctx));
  if (al_is_null(nxt)) {
    return xa_air_ra_rngd_close_ins(ins, bs, params, nv, nxt, ctx, rh, rr);
  } else {
    return xa_air_ra_rngd_boundary(
      ins,
      al_vec_ref(al_at_c<2>(ctx), al_head(nxt)),
      bs,
      al_fx_sub(bs, int64_t{1}),
      params,
      nv,
      nxt,
      ctx,
      rh,
      rr
    );
  }
}

/// Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary.
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_params(auto ps, int64_t bs, int64_t nv, auto bctx, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  if (al_is_null(ps)) {
    return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr);
  } else {
    const auto v = al_head(ps);
    const auto oh = al_vec_ref(rh, v);
    if (oh >= int64_t{0}) {
      return xa_air_ra_rngd_params(
        al_tail(ps),
        bs,
        nv,
        bctx,
        ctx,
        al_vec_set(rh, v, int64_t{-1}),
        al_vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v)))
      );
    } else {
      const auto rs = al_vec_ref(rr, v);
      const auto hi0 = al_fx_add(bs, int64_t{1});
      if (al_is_pair(rs) && (al_head(al_head(rs)) <= bs) && (hi0 <= al_tail(al_head(rs)))) {
        return xa_air_ra_rngd_params(al_tail(ps), bs, nv, bctx, ctx, rh, rr);
      } else {
        const auto ek = al_fx_add(nv, v);
        return xa_air_ra_rngd_params(
          al_tail(ps),
          bs,
          nv,
          bctx,
          ctx,
          al_if((al_vec_ref(rh, ek) < hi0), [&]() { return al_vec_set(rh, ek, hi0); }, [&]() { return rh; }),
          al_vec_set(rr, v, xa_air_ra_rng_add(bs, hi0, rs))
        );
      }
    }
  }
}

/// Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn).
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_insts(std::vector<AlVal> minsts, int64_t i, auto defs, auto uses, int64_t ipos, int64_t nv, auto bctx, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  if (al_is_pair(defs)) {
    const auto d = al_head(defs);
    const auto vid = al_at_c<1>(d);
    const auto p = al_if(al_eq(al_at_c<2>(d), al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto oh = al_vec_ref(rh, vid);
    if (oh >= int64_t{0}) {
      return xa_air_ra_rngd_insts(
        minsts,
        i,
        al_tail(defs),
        uses,
        ipos,
        nv,
        bctx,
        ctx,
        al_vec_set(rh, vid, int64_t{-1}),
        al_vec_set(rr, vid, xa_air_ra_rng_add(p, oh, al_vec_ref(rr, vid)))
      );
    } else {
      const auto rs = al_vec_ref(rr, vid);
      if (al_is_pair(rs) && (al_head(al_head(rs)) <= p) && (p <= al_tail(al_head(rs)))) {
        return xa_air_ra_rngd_insts(minsts, i, al_tail(defs), uses, ipos, nv, bctx, ctx, rh, rr);
      } else {
        const auto ek = al_fx_add(nv, vid);
        return xa_air_ra_rngd_insts(
          minsts,
          i,
          al_tail(defs),
          uses,
          ipos,
          nv,
          bctx,
          ctx,
          al_if((al_vec_ref(rh, ek) < p), [&]() { return al_vec_set(rh, ek, p); }, [&]() { return rh; }),
          al_vec_set(rr, vid, xa_air_ra_rng_add(p, p, rs))
        );
      }
    }
  } else if (al_is_pair(uses)) {
    const auto vid = al_at_c<1>(al_head(uses));
    if (al_vec_ref(rh, vid) >= int64_t{0}) {
      return xa_air_ra_rngd_insts(minsts, i, nullptr, al_tail(uses), ipos, nv, bctx, ctx, rh, rr);
    } else {
      const std::vector<int64_t> rh1 = al_vec_set(rh, vid, ipos); // !unique
      const auto ek = al_fx_add(nv, vid);
      return xa_air_ra_rngd_insts(
        minsts,
        i,
        nullptr,
        al_tail(uses),
        ipos,
        nv,
        bctx,
        ctx,
        al_if((al_vec_ref(rh1, ek) < ipos), [&]() { return al_vec_set(rh1, ek, ipos); }, [&]() { return rh1; }),
        rr
      );
    }
  } else if (i <= int64_t{0}) {
    const auto params = al_at_c<1>(bctx);
    if (al_is_null(params)) {
      return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr);
    } else {
      return xa_air_ra_rngd_params(params, al_at_c<0>(bctx), nv, bctx, ctx, rh, rr);
    }
  } else {
    const auto j = al_fx_sub(i, int64_t{1});
    const auto mi = al_vec_ref(minsts, j);
    return xa_air_ra_rngd_insts(
      minsts,
      j,
      al_at_c<2>(mi),
      al_at_c<1>(mi),
      al_fx_sub(ipos, int64_t{2}),
      nv,
      bctx,
      ctx,
      rh,
      rr
    );
  }
}

/// Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`.
// local
// !unique: rh: !i64-vec, rr: !vec
[[nodiscard]] AlVal xa_air_ra_rngd_blks(auto rord, int64_t nv, auto ctx, std::vector<int64_t> rh, std::vector<AlVal> rr) {
  if (al_is_null(rord)) {
    return std::vector<AlVal>{al_sym("dense"), nv, rh, rr};
  } else {
    const auto bid = al_head(rord);
    const auto nxt = al_tail(rord);
    const auto bs = al_head(al_get(al_at_c<3>(ctx), bid));
    const auto blk = al_vec_ref(al_at_c<0>(ctx), bid);
    const auto minsts = al_at_c<4>(blk);
    const auto n = al_len(minsts);
    const auto params = al_at_c<3>(blk);
    const auto bctx = std::vector<AlVal>{bs, params, nxt, bid};
    if (n > int64_t{0}) {
      return xa_air_ra_rngd_insts(
        minsts,
        n,
        nullptr,
        nullptr,
        al_fx_add(bs, al_fx_mul(int64_t{2}, al_fx_add(n, int64_t{1}))),
        nv,
        bctx,
        ctx,
        rh,
        rr
      );
    } else if (al_is_null(params)) {
      return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr);
    } else {
      return xa_air_ra_rngd_params(params, bs, nv, bctx, ctx, rh, rr);
    }
  }
}

/// Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`.
[[nodiscard]] AlVal xa_air_ra_rngd_build(auto rord, auto blks, auto live_in, auto live_out, auto blk_spans, auto nv) {
  const auto b0 = al_head(rord);
  const auto ctx = std::vector<AlVal>{blks, live_in, live_out, blk_spans};
  const std::vector<int64_t> rh0 = xa_air_ra_rngd_open_vids(
    al_vec_ref(live_out, b0),
    al_fx_sub(al_tail(al_get(blk_spans, b0)), int64_t{1}),
    al_narrow<int64_t>(nv),
    al_i64_vec_make(al_fx_mul(int64_t{2}, nv), int64_t{-1})
  ); // !unique
  return al_cons(xa_air_ra_rngd_blks(
    rord,
    al_narrow<int64_t>(nv),
    ctx,
    rh0,
    al_vec_from_list(xa_air_w13b_n_nils(nv, nullptr))
  ), nullptr);
}

/// Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1).
[[nodiscard]] AlVal xa_air_ra_rng_join_dense(auto dr, auto vid) {
  const auto nv = al_at_c<1>(dr);
  const auto rh = al_at_c<2>(dr);
  const auto em = al_vec_ref(rh, al_fx_add(nv, vid));
  if (em < int64_t{0}) {
    return nullptr;
  } else {
    const auto oh = al_vec_ref(rh, vid);
    const auto rs = al_vec_ref(al_at_c<3>(dr), vid);
    return al_cons(al_if((oh >= int64_t{0}), [&]() { return xa_air_ra_rng_add(int64_t{0}, oh, rs); }, [&]() { return rs; }), em);
  }
}

/// Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges.
[[nodiscard]] AlVal xa_air_ra_rng_union(auto a, auto b, auto acc) {
  if (al_is_null(a) && al_is_null(b)) {
    return al_reverse(acc);
  } else {
    const auto take_a = (al_is_null(b) || (al_is_pair(a) && (al_head(al_head(a)) <= al_head(al_head(b)))));
    const auto r = al_if(al_truthy(take_a), [&]() { return al_head(a); }, [&]() { return al_head(b); });
    return xa_air_ra_rng_union(
      al_if(al_truthy(take_a), [&]() { return al_tail(a); }, [&]() { return a; }),
      al_if(al_truthy(take_a), [&]() { return b; }, [&]() { return al_tail(b); }),
      al_if((al_is_pair(acc) && (al_fx_add(al_tail(al_head(acc)), int64_t{1}) >= al_head(r))), [&]() { return al_cons(al_cons(al_head(al_head(acc)), xa_air_ra_max2(al_tail(al_head(acc)), al_tail(r))), al_tail(acc)); }, [&]() { return al_cons(r, acc); })
    );
  }
}

/// The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done).
[[nodiscard]] AlVal xa_air_ra_lseg_take(auto segs, auto vid, auto acc) {
  if (al_is_pair(segs) && (al_head(al_head(segs)) == vid)) {
    return xa_air_ra_lseg_take(al_tail(segs), vid, al_cons(al_tail(al_head(segs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Largest end of the ranges `rs`, at least `m`.
[[nodiscard]] AlVal xa_air_ra_ranges_max_hi(auto rs, auto m) {
  if (al_is_null(rs)) {
    return m;
  } else {
    return xa_air_ra_ranges_max_hi(al_tail(rs), xa_air_ra_max2(m, al_tail(al_head(rs))));
  }
}

/// Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
/// segments `locs` (an ascending range list, or nil).
[[nodiscard]] AlVal xa_air_ra_rng_join(auto rent, auto locs) {
  if (al_is_null(locs)) {
    if (al_is_null(rent)) {
      return nullptr;
    } else {
      return al_cons(xa_air_ra_rng_final(rent), al_at_c<3>(rent));
    }
  } else if (al_is_null(rent)) {
    if (al_is_null(al_tail(locs))) {
      return al_cons(locs, al_tail(al_head(locs)));
    } else {
      const auto u = xa_air_ra_rng_union(locs, nullptr, nullptr);
      return al_cons(u, xa_air_ra_ranges_max_hi(u, int64_t{-1}));
    }
  } else {
    return al_cons(xa_air_ra_rng_union(xa_air_ra_rng_final(rent), locs, nullptr), xa_air_ra_ranges_max_hi(locs, al_at_c<3>(rent)));
  }
}

/// Final ascending ranges of a range map entry (a still-open run closes at position 0).
[[nodiscard]] AlVal xa_air_ra_rng_final(auto ent) {
  if (al_truthy(al_at_c<0>(ent))) {
    return xa_air_ra_rng_add(int64_t{0}, al_at_c<1>(ent), al_at_c<2>(ent));
  } else {
    return al_at_c<2>(ent);
  }
}

/// True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`).
[[nodiscard]] AlVal xa_air_ra_ranges_across_p(auto rs, auto p) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_head(al_head(rs)) >= p) {
    return nullptr;
  } else if (al_tail(al_head(rs)) > p) {
    return true;
  } else {
    return xa_air_ra_ranges_across_p(al_tail(rs), p);
  }
}

/// Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def.
[[nodiscard]] AlVal xa_air_ra_cc_want(auto ds, auto cand, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_ra_cc_want(
      al_tail(ds),
      cand,
      al_put(al_put(m, al_head(ds), int64_t{0}), al_get(cand, al_head(ds)), int64_t{0})
    );
  }
}

/// Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`.
[[nodiscard]] AlVal xa_air_ra_cc_count_list(auto dlist, auto cnt) {
  if (al_is_null(dlist)) {
    return cnt;
  } else {
    const auto v = al_head(dlist);
    const auto c = al_get(cnt, v);
    return xa_air_ra_cc_count_list(
      al_tail(dlist),
      al_if(al_is_null(c), [&]() { return cnt; }, [&]() { return al_put(cnt, v, al_fx_add(c, int64_t{1})); })
    );
  }
}

/// Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked.
[[nodiscard]] AlVal xa_air_ra_cc_cnt(auto cnt, auto v) {
  if (al_is_vec(cnt)) {
    const auto c = al_vec_ref(cnt, v);
    if (c < int64_t{0}) {
      return nullptr;
    } else {
      return c;
    }
  } else {
    return al_get(cnt, v);
  }
}

/// True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once.
[[nodiscard]] AlVal xa_air_ra_cc_valid_p(auto d, auto cand, auto cnt) {
  const auto u = al_get(cand, d);
  return ((!al_is_null(u)) &&
    al_equal(xa_air_ra_cc_cnt(cnt, d), int64_t{1}) &&
    al_equal(xa_air_ra_cc_cnt(cnt, u), int64_t{1}));
}

/// Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
/// xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
[[nodiscard]] AlVal xa_air_ra_cc_follow(auto v, auto cand, auto cnt, auto k) {
  if (!(al_truthy(xa_air_ra_cc_valid_p(v, cand, cnt)))) {
    return v;
  } else if (k <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_ra_cc_follow(al_get(cand, v), cand, cnt, al_fx_sub(k, int64_t{1}));
  }
}

/// Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
/// get none).
[[nodiscard]] AlVal xa_air_ra_cc_roots_loop(auto ds, auto cand, auto cnt, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else if (al_truthy(xa_air_ra_cc_valid_p(al_head(ds), cand, cnt))) {
    const auto r = xa_air_ra_cc_follow(al_head(ds), cand, cnt, int64_t{64});
    return xa_air_ra_cc_roots_loop(
      al_tail(ds),
      cand,
      cnt,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(ds), r), acc); })
    );
  } else {
    return xa_air_ra_cc_roots_loop(al_tail(ds), cand, cnt, acc);
  }
}

/// True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
/// definition counts fit a dense vector.
[[nodiscard]] AlVal xa_air_ra_ccd_ok_p(auto ds, auto cand, auto n) {
  if (al_is_null(ds)) {
    return true;
  } else {
    const auto d = al_head(ds);
    const auto u = al_get(cand, al_head(ds));
    if (al_is_int(d) &&
      (d >= int64_t{0}) &&
      (d < n) &&
      al_is_int(u) &&
      (u >= int64_t{0}) &&
      (u < n)) {
      return xa_air_ra_ccd_ok_p(al_tail(ds), cand, n);
    } else {
      return nullptr;
    }
  }
}

/// Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ccd_want(auto ds, auto cand, std::vector<int64_t> cnt) {
  if (al_is_null(ds)) {
    return cnt;
  } else {
    return xa_air_ra_ccd_want(
      al_tail(ds),
      cand,
      al_vec_set(al_vec_set(cnt, al_head(ds), int64_t{0}), al_get(cand, al_head(ds)), int64_t{0})
    );
  }
}

/// Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ccd_count(auto dlist, auto n, std::vector<int64_t> cnt) {
  if (al_is_null(dlist)) {
    return cnt;
  } else {
    const auto v = al_head(dlist);
    if (al_is_int(v) && (v >= int64_t{0}) && (v < n) && (al_vec_ref(cnt, v) >= int64_t{0})) {
      return xa_air_ra_ccd_count(
        al_tail(dlist),
        n,
        al_vec_set(cnt, v, al_fx_add(al_vec_ref(cnt, v), int64_t{1}))
      );
    } else {
      return xa_air_ra_ccd_count(al_tail(dlist), n, cnt);
    }
  }
}

/// Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks.
// local
// !unique: links: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ccd_links(auto ds, auto cand, std::vector<int64_t> cnt, std::vector<int64_t> links) {
  if (al_is_null(ds)) {
    return links;
  } else {
    const auto d = al_head(ds);
    const auto u = al_get(cand, d);
    return xa_air_ra_ccd_links(
      al_tail(ds),
      cand,
      cnt,
      al_if(((al_vec_ref(cnt, d) == int64_t{1}) && (al_vec_ref(cnt, u) == int64_t{1})), [&]() { return al_vec_set(links, d, u); }, [&]() { return links; })
    );
  }
}

/// Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root.
// local
[[nodiscard]] int64_t xa_air_ra_ccd_follow(int64_t v, std::vector<int64_t> links, int64_t k) {
  const auto u = al_vec_ref(links, v);
  if (u < int64_t{0}) {
    return v;
  } else if (k <= int64_t{0}) {
    return int64_t{-1};
  } else {
    return xa_air_ra_ccd_follow(u, links, al_fx_sub(k, int64_t{1}));
  }
}

/// Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk.
// local
[[nodiscard]] AlVal xa_air_ra_ccd_roots(auto ds, std::vector<int64_t> links, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    const auto d = al_head(ds);
    const auto u = al_vec_ref(links, d);
    const auto r = al_if((u < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ra_ccd_follow(u, links, int64_t{63}); });
    return xa_air_ra_ccd_roots(
      al_tail(ds),
      links,
      al_if((r < int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(d, r), acc); })
    );
  }
}

/// Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
/// below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
[[nodiscard]] AlVal xa_air_ra_ccd_dense_roots(auto cand, auto ds, auto defs, auto n) {
  const auto cnt = xa_air_ra_ccd_count(
    defs,
    n,
    xa_air_ra_ccd_want(ds, cand, al_i64_vec_make(n, int64_t{-1}))
  );
  return xa_air_ra_ccd_roots(
    ds,
    xa_air_ra_ccd_links(ds, cand, cnt, al_i64_vec_make(n, int64_t{-1})),
    nullptr
  );
}

/// Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
/// def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
/// and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
[[nodiscard]] AlVal xa_air_ra_cc_roots(auto cand, auto cand_l, auto dlist, auto n) {
  if (al_is_null(cand_l)) {
    return nullptr;
  } else {
    return xa_air_ra_sort_car(
      [&]() -> AlVal {
        if ((n <= int64_t{4000}) && al_truthy(xa_air_ra_ccd_ok_p(cand_l, cand, n))) {
          const auto cnt = xa_air_ra_ccd_count(
            dlist,
            n,
            xa_air_ra_ccd_want(cand_l, cand, al_i64_vec_make(n, int64_t{-1}))
          );
          if (al_is_pair(al_tail(al_tail(al_tail(al_tail(cand_l)))))) {
            return xa_air_ra_ccd_roots(
              cand_l,
              xa_air_ra_ccd_links(cand_l, cand, cnt, al_i64_vec_make(n, int64_t{-1})),
              nullptr
            );
          } else {
            return xa_air_ra_cc_roots_loop(cand_l, cand, cnt, nullptr);
          }
        } else {
          return xa_air_ra_cc_roots_loop(
            cand_l,
            cand,
            xa_air_ra_cc_count_list(dlist, xa_air_ra_cc_want(cand_l, cand, AlMap{})),
            nullptr
          );
        }
      }()
    );
  }
}

/// Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half).
[[nodiscard]] AlVal xa_air_ra_st_level(auto v, auto half, auto i, auto n, auto acc) {
  if (al_fx_add(i, half) >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ra_st_level(
      v,
      half,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons((al_vec_ref(v, i) | al_vec_ref(v, al_fx_add(i, half))), acc)
    );
  }
}

/// Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty.
[[nodiscard]] AlVal xa_air_ra_st_build_loop(auto prev, auto half, auto acc) {
  if (half >= al_len(prev)) {
    return al_reverse(acc);
  } else {
    const auto w = xa_air_ra_st_level(prev, half, int64_t{0}, al_len(prev), nullptr);
    return xa_air_ra_st_build_loop(w, al_fx_mul(half, int64_t{2}), al_cons(w, acc));
  }
}

/// Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements.
[[nodiscard]] AlVal xa_air_ra_st_build(auto v) {
  return xa_air_list_to_vec(xa_air_ra_st_build_loop(v, int64_t{1}, al_list(v)));
}

/// floor(log2 n) for n >= 1.
[[nodiscard]] AlVal xa_air_ra_ilog2(auto n, auto acc) {
  if (n <= int64_t{1}) {
    return acc;
  } else {
    return xa_air_ra_ilog2(al_shr(n, int64_t{1}), al_fx_add(acc, int64_t{1}));
  }
}

/// OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
/// fast-pathing lengths 1 and 2 without computing ilog2.
[[nodiscard]] AlVal xa_air_ra_st_query(auto st, auto lo, auto hi) {
  const auto d = al_fx_sub(hi, lo);
  if (d == int64_t{1}) {
    return al_vec_ref(al_at_c<0>(st), lo);
  } else if (d == int64_t{2}) {
    const auto lv0 = al_at_c<0>(st);
    return (al_vec_ref(lv0, lo) | al_vec_ref(lv0, al_fx_add(lo, int64_t{1})));
  } else {
    const auto j = xa_air_ra_ilog2(d, int64_t{0});
    const auto lv = al_vec_ref(st, j);
    return (al_vec_ref(lv, lo) | al_vec_ref(lv, al_fx_sub(hi, al_shl(int64_t{1}, j))));
  }
}

/// Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum.
[[nodiscard]] AlVal xa_air_ra_xq_packed_vals(auto ipv, auto kv, auto k, auto n, auto csp_v, auto pos_mask, auto caller, auto acc) {
  if (k >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto p = al_vec_ref(ipv, k);
    const auto m0 = al_if(al_truthy(xa_air_ra_vec_has_p(csp_v, p)), [&]() { return caller; }, [&]() { return int64_t{0}; });
    const auto pm = al_if(al_is_null(pos_mask), [&]() { return nullptr; }, [&]() { return al_get(pos_mask, p); });
    const auto mk = al_if(al_is_null(pm), [&]() { return m0; }, [&]() { return (m0 | pm); });
    return xa_air_ra_xq_packed_vals(
      ipv,
      kv,
      al_fx_add(k, int64_t{1}),
      n,
      csp_v,
      pos_mask,
      caller,
      al_cons((al_shl(mk, int64_t{4}) | al_vec_ref(kv, k)), acc)
    );
  }
}

/// Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
/// (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
[[nodiscard]] AlVal xa_air_ra_xq_pos_masks(auto ipv, auto k, auto n, auto csp_v, auto pos_mask, auto caller, auto acc) {
  if (k >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto p = al_vec_ref(ipv, k);
    const auto m0 = al_if(al_truthy(xa_air_ra_vec_has_p(csp_v, p)), [&]() { return caller; }, [&]() { return int64_t{0}; });
    const auto pm = al_if(al_is_null(pos_mask), [&]() { return nullptr; }, [&]() { return al_get(pos_mask, p); });
    return xa_air_ra_xq_pos_masks(
      ipv,
      al_fx_add(k, int64_t{1}),
      n,
      csp_v,
      pos_mask,
      caller,
      al_cons(al_if(al_is_null(pm), [&]() { return m0; }, [&]() { return (m0 | pm); }), acc)
    );
  }
}

/// Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
/// position of `ipv` above `p`.
// local
// !unique: nv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_xq_next_fill(std::vector<int64_t> nv, auto ipv, auto n, auto k, auto p, auto maxp) {
  if (p > maxp) {
    return nv;
  } else if ((k < n) && (al_vec_ref(ipv, k) <= p)) {
    return xa_air_ra_xq_next_fill(nv, ipv, n, al_fx_add(k, int64_t{1}), p, maxp);
  } else {
    return xa_air_ra_xq_next_fill(al_vec_set(nv, p, k), ipv, n, k, al_fx_add(p, int64_t{1}), maxp);
  }
}

/// Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
/// numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
/// halve build/query work.
[[nodiscard]] AlVal xa_air_ra_xq_context(auto xpc, auto clob_map, auto target, auto maxp) {
  const auto ipv = al_at_c<0>(xpc);
  const auto kv = al_at_c<1>(xpc);
  const auto n = al_len(ipv);
  const auto exp_m = al_at_c<2>(clob_map);
  const auto pos_mask = [&]() -> AlVal {
    if (al_len(exp_m) == int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_ra_lx_pos_masks(
        al_map_keys(exp_m),
        exp_m,
        xa_air_ra_tgt_reg_idx_map(target),
        AlMap{}
      );
    }
  }();
  const auto csp_v = al_at_c<1>(clob_map);
  const auto caller = xa_air_ra_tgt_caller_mask(target);
  const auto next_v = xa_air_ra_xq_next_fill(
    al_i64_vec_make(al_if((maxp < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(maxp, int64_t{1}); }), int64_t{0}),
    ipv,
    n,
    int64_t{0},
    int64_t{0},
    maxp
  );
  if (al_len(xa_air_ra_tgt_reg_names(target)) <= int64_t{56}) {
    return std::vector<AlVal>{
      ipv,
      n,
      xa_air_ra_st_build(xa_air_ra_xq_packed_vals(ipv, kv, int64_t{0}, n, csp_v, pos_mask, caller, nullptr)),
      nullptr,
      nullptr,
      next_v,
    };
  } else {
    return std::vector<AlVal>{
      ipv,
      n,
      xa_air_ra_st_build(kv),
      xa_air_ra_st_build(xa_air_ra_xq_pos_masks(ipv, int64_t{0}, n, csp_v, pos_mask, caller, nullptr)),
      nullptr,
      next_v,
    };
  }
}

/// Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`.
[[nodiscard]] AlVal xa_air_ra_xq_ranges_packed(auto rs, auto nv, auto pt, auto acc) {
  if (al_is_null(rs)) {
    if (acc == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons((acc & int64_t{15}), al_shr(acc, int64_t{4}));
    }
  } else {
    const auto r0 = al_head(rs);
    const auto lo = al_head(r0);
    const auto hi = al_tail(r0);
    if (al_fx_sub(hi, lo) < int64_t{2}) {
      return xa_air_ra_xq_ranges_packed(al_tail(rs), nv, pt, acc);
    } else {
      const auto k0 = al_vec_ref(nv, lo);
      const auto k1 = al_vec_ref(nv, al_fx_sub(hi, int64_t{1}));
      return xa_air_ra_xq_ranges_packed(
        al_tail(rs),
        nv,
        pt,
        al_if((k0 < k1), [&]() { return (acc | xa_air_ra_st_query(pt, k0, k1)); }, [&]() { return acc; })
      );
    }
  }
}

/// Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
/// When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
[[nodiscard]] AlVal xa_air_ra_xq_ranges(auto rs, auto nv, auto kt, auto mt, auto bits, auto mask) {
  if (al_is_null(mt)) {
    if (al_is_pair(rs) && al_is_null(al_tail(rs))) {
      const auto r0 = al_head(rs);
      const auto lo = al_head(r0);
      const auto hi = al_tail(r0);
      if (al_fx_sub(hi, lo) < int64_t{2}) {
        return nullptr;
      } else {
        const auto k0 = al_vec_ref(nv, lo);
        const auto k1 = al_vec_ref(nv, al_fx_sub(hi, int64_t{1}));
        if (k0 < k1) {
          const auto pv = xa_air_ra_st_query(kt, k0, k1);
          if (pv == int64_t{0}) {
            return nullptr;
          } else {
            return al_cons((pv & int64_t{15}), al_shr(pv, int64_t{4}));
          }
        } else {
          return nullptr;
        }
      }
    } else {
      return xa_air_ra_xq_ranges_packed(rs, nv, kt, int64_t{0});
    }
  } else if (al_is_null(rs)) {
    if (bits == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(bits, mask);
    }
  } else {
    const auto lo = al_head(al_head(rs));
    const auto hi = al_tail(al_head(rs));
    if (al_fx_sub(hi, lo) < int64_t{2}) {
      return xa_air_ra_xq_ranges(al_tail(rs), nv, kt, mt, bits, mask);
    } else {
      const auto k0 = al_vec_ref(nv, lo);
      const auto k1 = al_vec_ref(nv, al_fx_sub(hi, int64_t{1}));
      if (k0 < k1) {
        return xa_air_ra_xq_ranges(
          al_tail(rs),
          nv,
          kt,
          mt,
          (bits | xa_air_ra_st_query(kt, k0, k1)),
          (mask | xa_air_ra_st_query(mt, k0, k1))
        );
      } else {
        return xa_air_ra_xq_ranges(al_tail(rs), nv, kt, mt, bits, mask);
      }
    }
  }
}

/// Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending.
[[nodiscard]] AlVal xa_air_ra_xq_csps(auto rs, auto cv, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_xq_csps(
      al_tail(rs),
      cv,
      xa_air_ra_xq_csps_scan(
        cv,
        xa_air_ra_vec_first_gt(cv, al_head(al_head(rs)), int64_t{0}, al_len(cv)),
        al_tail(al_head(rs)),
        acc
      )
    );
  }
}

/// Prepends the positions `cv[k..]` below `hi`.
[[nodiscard]] AlVal xa_air_ra_xq_csps_scan(auto cv, auto k, auto hi, auto acc) {
  if ((k >= al_len(cv)) || (al_vec_ref(cv, k) >= hi)) {
    return acc;
  } else {
    return xa_air_ra_xq_csps_scan(
      cv,
      al_fx_add(k, int64_t{1}),
      hi,
      al_cons(al_vec_ref(cv, k), acc)
    );
  }
}

/// True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form).
[[nodiscard]] AlVal xa_air_ra_iv_crosses_any_p(auto iv) {
  return (!al_is_null(xa_air_ra_iv_xp(iv)));
}

/// Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
/// whose ids are not their indices).
[[nodiscard]] AlVal xa_air_ra_ev_to_map(auto evs, auto kind, auto m) {
  if (al_is_null(evs)) {
    return m;
  } else {
    const auto vid = al_head(al_head(evs));
    const auto v = [&]() -> AlVal {
      if (al_eq(kind, al_sym("tied"))) {
        return xa_air_ra_ev_tied(evs, vid, nullptr);
      } else if (al_eq(kind, al_sym("uniq"))) {
        return xa_air_ra_ev_uniq(evs, vid, nullptr);
      } else if (al_eq(kind, al_sym("segs"))) {
        return xa_air_ra_lseg_take(evs, vid, nullptr);
      } else {
        return xa_air_ra_ev_first(evs, vid);
      }
    }();
    return xa_air_ra_ev_to_map(
      xa_air_ra_ev_drop_eq(evs, vid),
      kind,
      al_if(al_is_null(v), [&]() { return m; }, [&]() { return al_put(m, vid, v); })
    );
  }
}

/// Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
/// (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
/// positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
/// hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
/// `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
// local
[[nodiscard]] AlVal xa_air_ra_iv_build_list_loop(std::vector<AlVal> vregs, int64_t i, int64_t n, auto spans, auto arena_m, auto must_spill_m, auto xpc, auto rng, auto has_arena, auto has_ms, auto xq_mode, auto xq, auto zip_p, auto fe, auto te, auto ie, auto oe, auto ce, auto le, auto t2e, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = al_at_c<0>(vr);
    const auto rep = al_at_c<2>(vr);
    const auto l_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(le) && (al_head(al_head(le)) == vid)); });
    const auto locs = [&]() -> AlVal {
      if (al_truthy(l_p)) {
        return xa_air_ra_lseg_take(le, vid, nullptr);
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(le, vid);
      }
    }();
    const auto rj = [&]() -> AlVal {
      if (al_is_null(rng)) {
        return nullptr;
      } else if (al_is_vec(rng)) {
        return xa_air_ra_rng_join_dense(rng, vid);
      } else {
        return xa_air_ra_rng_join(al_get(rng, vid), locs);
      }
    }();
    const auto rr = al_if(al_is_null(rj), [&]() { return nullptr; }, [&]() { return al_head(rj); });
    const auto sph = al_if(al_is_null(rng), [&]() { return al_get(spans, vid); }, [&]() { return nullptr; });
    const auto s = [&]() -> AlVal {
      if (al_is_pair(rr)) {
        return al_head(al_head(rr));
      } else if (al_is_null(sph)) {
        return int64_t{-1};
      } else {
        return al_head(sph);
      }
    }();
    const auto e = [&]() -> AlVal {
      if (al_is_pair(rr)) {
        return al_tail(rj);
      } else if (al_is_null(sph)) {
        return int64_t{-1};
      } else {
        return al_tail(sph);
      }
    }();
    const auto rs = [&]() -> AlVal {
      if (al_is_pair(rr)) {
        return rr;
      } else if (s < int64_t{0}) {
        return nullptr;
      } else {
        return al_list(al_cons(s, e));
      }
    }();
    const auto xr = [&]() -> AlVal {
      if (al_truthy(xq_mode)) {
        if (al_is_null(xq) || (s < int64_t{0})) {
          return nullptr;
        } else {
          return xa_air_ra_xq_ranges(
            rs,
            al_at_c<5>(xq),
            al_at_c<2>(xq),
            al_at_c<3>(xq),
            int64_t{0},
            int64_t{0}
          );
        }
      } else if (al_is_null(xpc) || (s < int64_t{0})) {
        return al_cons(int64_t{0}, nullptr);
      } else {
        const auto ipv = al_at_c<0>(xpc);
        return xa_air_ra_xp_ranges(rs, ipv, al_at_c<1>(xpc), al_len(ipv), int64_t{0}, nullptr);
      }
    }();
    const auto kbits = al_if(al_is_null(xr), [&]() { return int64_t{0}; }, [&]() { return al_head(xr); });
    const auto cross_sp = (!((kbits & int64_t{1}) == int64_t{0}));
    const auto cross_call = ((!((kbits & int64_t{2}) == int64_t{0})) ||
      ((!((kbits & int64_t{4}) == int64_t{0})) && al_eq(xa_air_ra_rep_kind(rep), al_sym("simd"))));
    const auto xp = [&]() -> AlVal {
      if (al_truthy(xq_mode)) {
        if (al_is_null(xr)) {
          return nullptr;
        } else if ((kbits & int64_t{4}) == int64_t{0}) {
          return al_sym("crossed");
        } else {
          return al_sym("csp");
        }
      } else {
        return al_tail(xr);
      }
    }();
    const auto f_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(fe) && (al_head(al_head(fe)) == vid)); });
    const auto t_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(te) && (al_head(al_head(te)) == vid)); });
    const auto i_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(ie) && (al_head(al_head(ie)) == vid)); });
    const auto o_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(oe) && (al_head(al_head(oe)) == vid)); });
    const auto c_p = al_and(zip_p, [&]() -> AlVal { return (al_is_pair(ce) && (al_head(al_head(ce)) == vid)); });
    const auto fh = [&]() -> AlVal {
      if (al_truthy(f_p)) {
        return al_tail(al_head(fe));
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(fe, vid);
      }
    }();
    const auto th = [&]() -> AlVal {
      if (al_truthy(t_p)) {
        return xa_air_ra_ev_tied(te, vid, nullptr);
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(te, vid);
      }
    }();
    const auto ah = al_if(al_truthy(has_arena), [&]() { return al_get(arena_m, vid); }, [&]() { return nullptr; });
    const auto msh = al_if(al_truthy(has_ms), [&]() { return al_has(must_spill_m, vid); }, [&]() { return nullptr; });
    const auto ein = [&]() -> AlVal {
      if (al_truthy(i_p)) {
        return xa_air_ra_ev_uniq(ie, vid, nullptr);
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(ie, vid);
      }
    }();
    const auto eout = [&]() -> AlVal {
      if (al_truthy(o_p)) {
        return xa_air_ra_ev_uniq(oe, vid, nullptr);
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(oe, vid);
      }
    }();
    const auto cr = [&]() -> AlVal {
      if (al_truthy(c_p)) {
        return al_tail(al_head(ce));
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(ce, vid);
      }
    }();
    const auto t2_p = al_and(
      zip_p,
      [&]() -> AlVal {
        return (al_is_pair(t2e) && (al_head(al_head(t2e)) == vid));
      }
    );
    const auto t2 = [&]() -> AlVal {
      if (al_truthy(t2_p)) {
        return al_tail(al_head(t2e));
      } else if (al_truthy(zip_p)) {
        return nullptr;
      } else {
        return al_get(t2e, vid);
      }
    }();
    if (al_truthy(zip_p) && (!(vid == i))) {
      return al_sym("restart");
    } else {
      return xa_air_ra_iv_build_list_loop(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        spans,
        arena_m,
        must_spill_m,
        xpc,
        rng,
        has_arena,
        has_ms,
        xq_mode,
        xq,
        zip_p,
        al_if(al_truthy(f_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(fe), vid); }, [&]() { return fe; }),
        al_if(al_truthy(t_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(te), vid); }, [&]() { return te; }),
        al_if(al_truthy(i_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(ie), vid); }, [&]() { return ie; }),
        al_if(al_truthy(o_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(oe), vid); }, [&]() { return oe; }),
        al_if(al_truthy(c_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(ce), vid); }, [&]() { return ce; }),
        al_if(al_truthy(l_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(le), vid); }, [&]() { return le; }),
        al_if(al_truthy(t2_p), [&]() { return xa_air_ra_ev_drop_eq(al_tail(t2e), vid); }, [&]() { return t2e; }),
        al_cons([&]() -> AlVal {
          if (al_truthy(xq_mode)) {
            return std::vector<AlVal>{
              vid,
              rep,
              s,
              e,
              cross_sp,
              cross_call,
              fh,
              th,
              ah,
              msh,
              nullptr,
              xp,
              ein,
              eout,
              rs,
              cr,
              al_if(al_is_null(xr), [&]() { return int64_t{0}; }, [&]() { return al_tail(xr); }),
              t2,
            };
          } else {
            return std::vector<AlVal>{
              vid,
              rep,
              s,
              e,
              cross_sp,
              cross_call,
              fh,
              th,
              ah,
              msh,
              nullptr,
              xp,
              ein,
              eout,
              rs,
              cr,
            };
          }
        }(), acc)
      );
    }
  }
}

/// Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass.
[[nodiscard]] AlVal xa_air_ra_build_intervals_core(auto mfn, auto order, auto live_in, auto live_out, auto single_blk_p) {
  return xa_air_ra_build_intervals_tgt(mfn, order, live_in, live_out, single_blk_p, nullptr);
}

/// xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
/// the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
/// When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
[[nodiscard]] AlVal xa_air_ra_build_intervals_tgt_opt(auto mfn, auto order, auto live_in, auto live_out, auto single_blk_p, auto target, auto has_arena_p) {
  const auto vregs = al_at_c<2>(mfn);
  const auto nv = al_len(vregs);
  const auto blks = al_at_c<3>(mfn);
  const auto acfg = [&]() -> AlVal {
    if (!al_truthy(has_arena_p)) {
      return al_cons(AlMap{}, AlMap{});
    } else if (al_truthy(single_blk_p)) {
      const auto minsts0 = al_at_c<4>(al_at_c<0>(blks));
      return al_cons(al_tail(xa_air_ra_assign_arena_ids_insts(
        minsts0,
        int64_t{0},
        al_len(minsts0),
        int64_t{0},
        int64_t{1},
        AlMap{}
      )), AlMap{});
    } else {
      return xa_air_ra_compute_arena_cfg(blks, order);
    }
  }();
  const auto id_map = al_head(acfg);
  const auto arena_in = al_tail(acfg);
  const auto must_spill_m = al_if((al_truthy(single_blk_p) || al_is_null(al_at_c<5>(mfn))), [&]() { return AlMap{}; }, [&]() { return xa_air_ra_compute_must_spill_loop(blks, order, live_in, AlMap{}); });
  const auto x64_p = ((!al_is_null(target)) && al_equal(xa_air_ra_tgt_name(target), "x86-64"));
  const auto wres = xa_air_ra_iv_walk_blks(
    order,
    blks,
    live_in,
    live_out,
    id_map,
    arena_in,
    int64_t{0},
    single_blk_p,
    AlMap{},
    nullptr,
    nullptr,
    AlMap{},
    AlMap{},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    AlMap{},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    x64_p,
    nullptr
  );
  const auto arena_m = al_at_c<3>(wres);
  const auto fr_list = al_at_c<4>(wres);
  const auto sp_list = al_at_c<5>(wres);
  const auto call_list = al_at_c<6>(wres);
  const auto clob_list = al_at_c<7>(wres);
  const auto ae_list = al_at_c<8>(wres);
  const auto fclob_list = al_at_c<9>(wres);
  const auto blk_spans = al_at_c<10>(wres);
  const auto rngs = [&]() -> AlVal {
    if (al_truthy(single_blk_p)) {
      return nullptr;
    } else if ((!al_is_null(target)) &&
      (nv > int64_t{0}) &&
      (nv <= int64_t{4000}) &&
      al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, int64_t{0}, nv, nv))) {
      return xa_air_ra_rngd_build(al_reverse(order), blks, live_in, live_out, blk_spans, nv);
    } else {
      return xa_air_ra_rng_build(al_reverse(order), blks, live_in, live_out, blk_spans);
    }
  }();
  const auto rng = al_if(al_truthy(single_blk_p), [&]() { return nullptr; }, [&]() { return al_head(rngs); });
  const auto segs = al_if(al_truthy(single_blk_p), [&]() { return nullptr; }, [&]() { return al_tail(rngs); });
  const auto spans1 = [&]() -> AlVal {
    if (al_truthy(single_blk_p)) {
      return xa_air_ra_iv_rev_blks(
        al_reverse(order),
        blks,
        live_in,
        live_out,
        blk_spans,
        al_at_c<0>(wres),
        AlMap{}
      );
    } else {
      return nullptr;
    }
  }();
  const auto csp_list = al_at_c<12>(wres);
  const auto xpc = xa_air_ra_xp_context(sp_list, call_list, clob_list, csp_list);
  const auto clob_map = al_if(al_is_null(target), [&]() { return nullptr; }, [&]() { return xa_air_ra_build_clob_map(target, sp_list, call_list, clob_list); });
  const auto xq = al_if((al_is_null(target) || al_is_null(xpc)), [&]() { return nullptr; }, [&]() { return xa_air_ra_xq_context(xpc, clob_map, target, al_at_c<16>(wres)); });
  const auto ecp = al_if(al_truthy(single_blk_p), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_air_ra_ec_partner_maps(order, blks, nullptr, nullptr); });
  const auto fixed_ev = xa_air_ra_sort_car(al_reverse(al_at_c<1>(wres)));
  const auto tied_ev = xa_air_ra_sort_car(al_reverse(al_at_c<2>(wres)));
  const auto tied2_ev = xa_air_ra_sort_car(al_reverse(al_at_c<17>(wres)));
  const auto croots = xa_air_ra_cc_roots(al_at_c<11>(wres), al_at_c<15>(wres), al_at_c<14>(wres), nv);
  const auto has_arena = (al_len(arena_m) > int64_t{0});
  const auto has_ms = (al_len(must_spill_m) > int64_t{0});
  const auto ivs0 = xa_air_ra_iv_build_list_loop(
    vregs,
    int64_t{0},
    nv,
    spans1,
    arena_m,
    must_spill_m,
    xpc,
    rng,
    has_arena,
    has_ms,
    (!al_is_null(target)),
    xq,
    true,
    fixed_ev,
    tied_ev,
    al_head(ecp),
    al_tail(ecp),
    croots,
    segs,
    tied2_ev,
    nullptr
  );
  const auto ivs = [&]() -> AlVal {
    if (al_eq(ivs0, al_sym("restart"))) {
      return xa_air_ra_iv_build_list_loop(
        vregs,
        int64_t{0},
        nv,
        spans1,
        arena_m,
        must_spill_m,
        xpc,
        rng,
        has_arena,
        has_ms,
        (!al_is_null(target)),
        xq,
        nullptr,
        xa_air_ra_ev_to_map(fixed_ev, al_sym("first"), AlMap{}),
        xa_air_ra_ev_to_map(tied_ev, al_sym("tied"), AlMap{}),
        xa_air_ra_ev_to_map(al_head(ecp), al_sym("uniq"), AlMap{}),
        xa_air_ra_ev_to_map(al_tail(ecp), al_sym("uniq"), AlMap{}),
        xa_air_ra_ev_to_map(croots, al_sym("first"), AlMap{}),
        xa_air_ra_ev_to_map(segs, al_sym("segs"), AlMap{}),
        xa_air_ra_ev_to_map(tied2_ev, al_sym("first"), AlMap{}),
        nullptr
      );
    } else {
      return ivs0;
    }
  }();
  return std::vector<AlVal>{
    al_sym("ra-ivinfo"),
    ivs,
    fr_list,
    sp_list,
    call_list,
    clob_list,
    ae_list,
    blk_spans,
    must_spill_m,
    fclob_list,
    csp_list,
    al_at_c<13>(wres),
    clob_map,
  };
}

/// Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled.
[[nodiscard]] AlVal xa_air_ra_build_intervals_tgt(auto mfn, auto order, auto live_in, auto live_out, auto single_blk_p, auto target) {
  return xa_air_ra_build_intervals_tgt_opt(
    mfn,
    order,
    live_in,
    live_out,
    single_blk_p,
    target,
    true
  );
}

/// Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`.
[[nodiscard]] AlVal xa_air_ra_build_intervals(auto mfn, auto order, auto live_in, auto live_out) {
  return xa_air_ra_build_intervals_core(mfn, order, live_in, live_out, nullptr);
}

/// Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values.
// local
[[nodiscard]] int64_t xa_air_ra_ranges_len_lim(auto rs, int64_t from_s, int64_t lim, int64_t acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    const auto lo0 = al_head(r);
    const auto hi0 = al_tail(r);
    if (lo0 > lim) {
      return acc;
    } else if (hi0 < from_s) {
      return xa_air_ra_ranges_len_lim(al_tail(rs), from_s, lim, acc);
    } else {
      const auto lo = al_if((lo0 < from_s), [&]() { return from_s; }, [&]() { return lo0; });
      const auto hi = al_if((hi0 > lim), [&]() { return lim; }, [&]() { return hi0; });
      return xa_air_ra_ranges_len_lim(
        al_tail(rs),
        from_s,
        lim,
        al_fx_add(acc, al_fx_add(al_fx_sub(hi, lo), int64_t{1}))
      );
    }
  }
}

/// Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones.
[[nodiscard]] int64_t xa_air_ra_ranges_len_hot(auto rs, int64_t from_s, int64_t hot_end) {
  if ((hot_end >= int64_t{0}) && (from_s <= hot_end)) {
    return xa_air_ra_ranges_len_lim(rs, from_s, hot_end, int64_t{0});
  } else {
    return xa_air_ra_ranges_len_from(rs, from_s, int64_t{0});
  }
}

/// Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`.
[[nodiscard]] AlVal xa_air_ra_lx_conflicts(auto occ, auto rs, int64_t s, auto acc) {
  if (al_is_null(occ)) {
    return acc;
  } else if ((al_head(al_head(occ)) >= s) &&
    al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    return xa_air_ra_lx_conflicts(al_tail(occ), rs, s, al_cons(al_head(occ), acc));
  } else {
    return xa_air_ra_lx_conflicts(al_tail(occ), rs, s, acc);
  }
}

/// Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`.
// local
[[nodiscard]] AlVal xa_air_ra_evict_many_loop(auto occ, auto rs, int64_t s, int64_t hot_end, auto weight_m, int64_t wsum, int64_t lsum, int64_t mend, auto keep) {
  if (al_is_null(occ)) {
    return std::vector<AlVal>{wsum, lsum, mend, keep};
  } else if ((al_head(al_head(occ)) >= s) &&
    al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    const auto ent = al_head(occ);
    const auto other = al_tail(al_tail(ent));
    const auto w = xa_air_ra_iv_weight(al_at_c<0>(other), weight_m);
    const auto rl = xa_air_ra_ranges_len_hot(al_head(al_tail(ent)), s, hot_end);
    const auto k1 = al_or(
      keep,
      [&]() -> AlVal {
        return al_or(
          al_and((al_len(other) > int64_t{4}), [&]() -> AlVal { return al_at_c<4>(other); }),
          [&]() -> AlVal {
            return (al_equal(al_at_c<1>(other), "ptr") ||
              (!(al_eq(xa_air_ra_rep_kind(al_at_c<1>(other)), al_sym("raw-int")))));
          }
        );
      }
    );
    return xa_air_ra_evict_many_loop(
      al_tail(occ),
      rs,
      s,
      hot_end,
      weight_m,
      al_fx_add(wsum, w),
      al_fx_add(lsum, rl),
      xa_air_ra_max2(mend, al_head(ent)),
      k1
    );
  } else {
    return xa_air_ra_evict_many_loop(
      al_tail(occ),
      rs,
      s,
      hot_end,
      weight_m,
      wsum,
      lsum,
      mend,
      keep
    );
  }
}

/// Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil.
[[nodiscard]] AlVal xa_air_ra_evict_many(auto occ, auto rs, int64_t s, int64_t hot_end, int64_t iv_d, int64_t iv_w, auto weight_m) {
  const auto sm = xa_air_ra_evict_many_loop(
    occ,
    rs,
    s,
    hot_end,
    weight_m,
    int64_t{0},
    int64_t{0},
    int64_t{-1},
    nullptr
  );
  const auto ws = al_at_c<0>(sm);
  const auto ow = xa_air_ra_density_len(ws, al_at_c<1>(sm));
  if (((ws < int64_t{100}) && (iv_w >= int64_t{100}) && (!al_truthy(al_at_c<3>(sm)))) ||
    ((ws < iv_w) && (ow < iv_d))) {
    return al_cons(ow, al_at_c<2>(sm));
  } else {
    return nullptr;
  }
}

/// Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`.
// local
[[nodiscard]] AlVal xa_air_ra_lx_find_evict_rest(auto ent, auto i, auto cands, auto active, auto rs, auto s, auto cm, auto hot_end, auto iv_len, auto iv_d, auto iv_w, auto weight_m, auto best, auto best_w, auto best_end) {
  const auto sc = [&]() -> AlVal {
    if (al_eq(ent, al_sym("many"))) {
      return xa_air_ra_evict_many(
        al_vec_ref(active, i),
        rs,
        al_narrow<int64_t>(s),
        al_narrow<int64_t>(hot_end),
        al_narrow<int64_t>(iv_d),
        al_narrow<int64_t>(iv_w),
        weight_m
      );
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(sc)) &&
    ((best < int64_t{0}) ||
      (al_head(sc) < best_w) ||
      ((al_head(sc) == best_w) && (al_tail(sc) > best_end)))) {
    return xa_air_ra_lx_find_evict(
      al_tail(cands),
      active,
      rs,
      s,
      cm,
      hot_end,
      iv_len,
      iv_d,
      iv_w,
      weight_m,
      i,
      al_head(sc),
      al_tail(sc)
    );
  } else {
    return xa_air_ra_lx_find_evict(
      al_tail(cands),
      active,
      rs,
      s,
      cm,
      hot_end,
      iv_len,
      iv_d,
      iv_w,
      weight_m,
      best,
      best_w,
      best_end
    );
  }
}

/// Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`.
[[nodiscard]] AlVal xa_air_ra_lx_evict_drop(auto confs, auto loc_map, auto occ, auto spills) {
  if (al_is_null(confs)) {
    return std::vector<AlVal>{loc_map, occ, spills};
  } else {
    const auto ent = al_head(confs);
    const auto other = al_tail(al_tail(ent));
    return xa_air_ra_lx_evict_drop(
      al_tail(confs),
      al_del(loc_map, al_at_c<0>(other)),
      xa_air_ra_occ_drop(occ, ent, nullptr),
      al_cons(other, spills)
    );
  }
}

/// Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
/// register (zero new callee saves); returns `(list fi ent r)` or nil.
[[nodiscard]] AlVal xa_air_ra_lx_reloc_fixed(int64_t fi, auto rs, int64_t s, auto cx, auto active, auto pm, int64_t used) {
  const auto ent = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, nullptr);
  if (!al_is_pair(ent)) {
    return nullptr;
  } else {
    const auto v = al_tail(al_tail(ent));
    if ((al_at_c<2>(v) <= int64_t{0}) ||
      (!al_is_null(al_at_c<6>(v))) ||
      (!al_is_null(xa_air_ra_iv_ein(v))) ||
      (!al_is_null(xa_air_ra_iv_eout(v))) ||
      (!al_is_null(xa_air_ra_iv_croot(v)))) {
      return nullptr;
    } else {
      const auto code = xa_air_ra_lx_cand_code(v, al_at_c<3>(cx));
      if (al_is_null(code)) {
        return nullptr;
      } else {
        const auto vc = al_vec_ref(al_at_c<6>(cx), code);
        const auto vrs = al_head(al_tail(ent));
        const auto vcm = al_if(((code == int64_t{1}) && al_has(al_at_c<13>(cx), xa_air_ra_iv_class(v))), [&]() { return (xa_air_ra_lx_clob_mask(v, cx) | al_at_c<0>(al_at_c<7>(cx))); }, [&]() { return xa_air_ra_lx_clob_mask(v, cx); });
        const auto r = xa_air_ra_lx_reloc_pick(vc, fi, v, vrs, vcm, active, pm, (used | al_at_c<10>(cx)), true);
        if (r >= int64_t{0}) {
          return al_list(fi, ent, r);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers.
[[nodiscard]] AlVal xa_air_ra_lx_recoal_only(auto sorted_ivs, auto cx, auto st) {
  const auto n = al_len(al_at_c<4>(cx));
  const auto occ = xa_air_ra_lx_refill_occ(
    sorted_ivs,
    al_at_c<0>(st),
    al_at_c<5>(cx),
    xa_air_list_to_vec(xa_air_w13b_n_nils(n, nullptr))
  );
  const auto lm1 = xa_air_ra_lx_recoal_loop(sorted_ivs, cx, al_at_c<0>(st), occ, al_at_c<4>(st));
  return std::vector<AlVal>{
    lm1,
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
  };
}

/// Prepends the intervals of untried refill pairs to the remaining-spill list `rem`.
[[nodiscard]] AlVal xa_air_ra_lx_refill_rest(auto pairs, auto rem) {
  if (al_is_null(pairs)) {
    return rem;
  } else {
    return xa_air_ra_lx_refill_rest(al_tail(pairs), al_cons(al_tail(al_head(pairs)), rem));
  }
}

