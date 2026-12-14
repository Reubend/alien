// [Alien pure view (cpp) | 145 fns, 0 structs | 5 effectful]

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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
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
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xcl_set_args(auto st, auto args);
[[nodiscard]] int64_t xcl_load_ex(auto st, auto ea, int64_t w, bool pubm, int64_t pk);
[[nodiscard]] AlVal xcl_smear_keys(auto st, auto ks, int64_t v);
[[nodiscard]] AlVal xcl_store_ex(auto st, auto ea, int64_t w, int64_t v, int64_t sp, int64_t pk);
[[nodiscard]] std::pair<int64_t, AlVal> xcl_mload_ex(auto st, auto ins, bool pubm, auto pol, std::string arch);
[[nodiscard]] int64_t xcl_addi_v_ex(int64_t v, int64_t imm, int64_t pk);
[[nodiscard]] int64_t xcl_lea_v_ex(auto st, auto mem, int64_t pk);
[[nodiscard]] AlVal xcl_zref(auto st, auto ins, bool taken);
[[nodiscard]] AlVal xcl_ret_ext(auto cx, int64_t i, auto st);
[[nodiscard]] AlVal xcl_ret(auto cx, int64_t i, auto st);
[[nodiscard]] AlVal xcl_sec_keys_c(auto st, auto ks, auto acc);
[[nodiscard]] std::string xcl_cell_span(auto cs);
[[nodiscard]] AlVal xcl_resolve_ex(auto im, auto om, int64_t n, int64_t addr, int64_t i, auto lead, auto errs, std::string arch, auto pol, auto asym);
[[nodiscard]] AlVal xcl_policy_find(auto tbl, std::string name);
[[nodiscard]] AlVal xcl_mapl(auto f, auto xs);
[[nodiscard]] AlVal xcl_mapl_loop(auto f, auto xs, auto acc);
[[nodiscard]] int64_t xcl_lmin(auto xs, int64_t m);
[[nodiscard]] AlVal xcl_range(int64_t lo, int64_t hi, auto acc);
[[nodiscard]] AlVal xcl_audit_ex(std::string code, int64_t p, int64_t size, int64_t addr, std::string arch, std::string sym, auto pol, auto asym, auto relas);
[[nodiscard]] AlVal xcl_x86_dec(std::string code, int64_t p, int64_t end, int64_t addr);
[[nodiscard]] AlVal xcl_x86_1b(std::string code, int64_t p0, int64_t q, int64_t end, int64_t addr, int64_t pf, int64_t rex, int64_t b);
[[nodiscard]] AlVal xcl_x86_0f(std::string code, int64_t p0, int64_t q, int64_t end, int64_t addr, int64_t pf, int64_t rex);
[[nodiscard]] AlVal xcl_x86_gpr0f(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b);
[[nodiscard]] AlVal xcl_x86_sse(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b);
[[nodiscard]] AlVal xcl_x86_0f38(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex);
[[nodiscard]] AlVal xcl_x86_0f3a(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex);
[[nodiscard]] AlVal xcl_x86_vex(std::string code, int64_t p0, int64_t q, int64_t end);
[[nodiscard]] AlVal xcl_vex_op(std::string code, int64_t p0, int64_t q, int64_t end, int64_t rx, int64_t mm, int64_t pp, int64_t l, int64_t v);
[[nodiscard]] AlVal xcl_vex_build(int64_t n, int64_t f, auto mr, int64_t o, int64_t l, int64_t v, int64_t wq, bool zp);
[[nodiscard]] AlVal xcl_x86_evex(std::string code, int64_t p0, int64_t q, int64_t end);
[[nodiscard]] AlVal xcl_evex_op(std::string code, int64_t p0, int64_t q, int64_t end, int64_t rx, int64_t mm, int64_t pp, int64_t ll, int64_t v, int64_t e0);
[[nodiscard]] std::string xcl_hex(int64_t n);
[[nodiscard]] AlVal xcl_unhex(std::string s, int64_t i, auto acc);

/// Public value with unsigned upper bound ub (-1 = unbounded; bounds past 2^32 widen to unbounded).
[[nodiscard]] int64_t xcl_pv(int64_t ub) {
  if ((ub < int64_t{0}) || (ub > int64_t{4294967296LL})) {
    return int64_t{1};
  } else {
    return al_fx_add(int64_t{1}, al_fx_mul(int64_t{8}, al_fx_add(ub, int64_t{1})));
  }
}

/// Kind of an abstract value.
[[nodiscard]] int64_t xcl_k(int64_t v) {
  return (v & int64_t{7});
}

/// Upper bound of a public value, -1 when unbounded or not a public scalar.
[[nodiscard]] int64_t xcl_ub(int64_t v) {
  if (xcl_k(v) == int64_t{1}) {
    return al_fx_sub(al_shr(v, int64_t{3}), int64_t{1});
  } else {
    return int64_t{-1};
  }
}

/// Stack pointer value with offset range [lo, hi] (X when out of range).
[[nodiscard]] int64_t xcl_spv(int64_t lo, int64_t hi) {
  if ((lo < int64_t{-1000000}) || (hi > int64_t{1000000}) || (lo > hi)) {
    return int64_t{4};
  } else {
    return al_fx_add(int64_t{5}, al_fx_mul(int64_t{8}, al_fx_add(al_fx_add(lo, int64_t{2097152}), al_fx_mul(int64_t{4194304}, al_fx_add(hi, int64_t{2097152})))));
  }
}

/// Lowest offset of a stack pointer value.
[[nodiscard]] int64_t xcl_splo(int64_t v) {
  return al_fx_sub((al_shr(v, int64_t{3}) & int64_t{4194303}), int64_t{2097152});
}

/// Highest offset of a stack pointer value.
[[nodiscard]] int64_t xcl_sphi(int64_t v) {
  return al_fx_sub(al_shr(v, int64_t{25}), int64_t{2097152});
}

/// True for stack pointer kinds (X or SP).
[[nodiscard]] bool xcl_stk_p(int64_t v) {
  return ((xcl_k(v) == int64_t{4}) || (xcl_k(v) == int64_t{5}));
}

/// Smaller / larger of two integers.
[[nodiscard]] int64_t xcl_min(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

[[nodiscard]] int64_t xcl_max(int64_t a, int64_t b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Least upper bound of two abstract values.
[[nodiscard]] int64_t xcl_join(int64_t a, int64_t b) {
  if (a == b) {
    return a;
  } else if ((a == int64_t{2}) || (b == int64_t{2})) {
    return int64_t{2};
  } else if ((xcl_k(a) == int64_t{5}) && (xcl_k(b) == int64_t{5})) {
    return xcl_spv(xcl_min(xcl_splo(a), xcl_splo(b)), xcl_max(xcl_sphi(a), xcl_sphi(b)));
  } else if (xcl_stk_p(a) || xcl_stk_p(b) || (a == int64_t{7}) || (b == int64_t{7})) {
    return int64_t{4};
  } else if (al_truthy(xcl_global_p(a)) && al_truthy(xcl_global_p(b))) {
    return int64_t{27};
  } else if ((a == int64_t{0}) ||
    (b == int64_t{0}) ||
    (xcl_k(a) == int64_t{3}) ||
    (xcl_k(b) == int64_t{3})) {
    return int64_t{0};
  } else if ((xcl_k(a) == int64_t{6}) && (xcl_k(b) == int64_t{6})) {
    return int64_t{6};
  } else if ((a == int64_t{14}) && (xcl_k(b) == int64_t{1})) {
    return xcl_join(xcl_pv(int64_t{1}), b);
  } else if ((b == int64_t{14}) && (xcl_k(a) == int64_t{1})) {
    return xcl_join(a, xcl_pv(int64_t{1}));
  } else if ((xcl_k(a) == int64_t{1}) && (xcl_k(b) == int64_t{1})) {
    if ((xcl_ub(a) < int64_t{0}) || (xcl_ub(b) < int64_t{0})) {
      return int64_t{1};
    } else {
      return xcl_pv(xcl_max(xcl_ub(a), xcl_ub(b)));
    }
  } else {
    return int64_t{1};
  }
}

/// Join with widening: a growing stack range becomes X and a growing public bound becomes unbounded.
[[nodiscard]] int64_t xcl_widen(int64_t old, int64_t new_) {
  const auto j = xcl_join(old, new_);
  if (j == old) {
    return old;
  } else if (xcl_k(j) == int64_t{5}) {
    return int64_t{4};
  } else if (xcl_k(j) == int64_t{1}) {
    return int64_t{1};
  } else {
    return j;
  }
}

/// Result of an arithmetic instruction over value v: stack pointers and wide-pointer upper sentinel (7) become X (4),
/// context/global/TCB provenance (`k == 3` or `M = 0`) becomes M (0: loads as secret, forbids secret stores).
[[nodiscard]] int64_t xcl_norm(int64_t v) {
  if (v == int64_t{2}) {
    return int64_t{2};
  } else if (xcl_stk_p(v) || (v == int64_t{7})) {
    return int64_t{4};
  } else if ((v == int64_t{0}) || (xcl_k(v) == int64_t{3})) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// Value of register key k.
[[nodiscard]] int64_t xcl_rv(auto st, int64_t k) {
  return al_vec_ref(al_at_c<0>(st), k);
}

/// State with register key k set to v.
[[nodiscard]] AlVal xcl_set(auto st, int64_t k, int64_t v) {
  return std::vector<AlVal>{al_vec_set(al_at_c<0>(st), k, v), al_at_c<1>(st)};
}

/// Value of frame cell c (never-written cells are secret fail-closed).
[[nodiscard]] int64_t xcl_cget(auto st, int64_t c) {
  return al_narrow<int64_t>(al_map_get_or(al_at_c<1>(st), c, int64_t{2}));
}

/// State with frame cell c set to v.
[[nodiscard]] AlVal xcl_cput(auto st, int64_t c, int64_t v) {
  return std::vector<AlVal>{al_at_c<0>(st), al_put(al_at_c<1>(st), c, v)};
}

/// Frame cell holding byte offset off (relative to the entry stack pointer).
[[nodiscard]] int64_t xcl_ckey(int64_t off) {
  return al_shr(al_fx_add(off, int64_t{1048576}), int64_t{2});
}

/// Byte offset of the first byte of frame cell c.
[[nodiscard]] int64_t xcl_coff(int64_t c) {
  return al_fx_sub(al_fx_mul(c, int64_t{4}), int64_t{1048576});
}

/// Entry state: every register public, the stack pointer at offset 0, argument registers from `args` (key . value).
/// Slots 85 (`gs-tcb-active` = 0) and 86 (`active-catch-idx` = -1) track slow-shim %gs and catch-handler state.
[[nodiscard]] AlVal xcl_init_st(int64_t spk, auto args) {
  const auto st = xcl_set(
    std::vector<AlVal>{al_i64_vec_make(int64_t{87}, int64_t{1}), AlMap{}},
    spk,
    xcl_spv(int64_t{0}, int64_t{0})
  );
  return xcl_set(
    xcl_set(
      xcl_set(
        xcl_set(xcl_set_args(st, args), int64_t{81}, int64_t{-1}),
        int64_t{84},
        int64_t{0}
      ),
      int64_t{85},
      int64_t{0}
    ),
    int64_t{86},
    int64_t{-1}
  );
}

/// State with every (key . value) of args written.
[[nodiscard]] AlVal xcl_set_args(auto st, auto args) {
  if (al_is_null(args)) {
    return st;
  } else {
    return xcl_set_args(xcl_set(st, al_head(al_head(args)), al_tail(al_head(args))), al_tail(args));
  }
}

/// Pointwise join (widening when w) of frame cells over keys ks.
/// Enforce lattice: public < absent (unwritten -> secret on read) < 2 (secret-written -> must wipe on ret).
[[nodiscard]] AlVal xcl_cjoin_keys(auto ks, auto acc, auto a, auto b, bool w) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto c = al_head(ks);
    const auto ha = al_has(a, c);
    const auto hb = al_has(b, c);
    if (al_truthy(ha) && al_truthy(hb)) {
      const auto x = al_get(a, c);
      const auto y = al_get(b, c);
      return xcl_cjoin_keys(
        al_tail(ks),
        al_put(acc, c, al_if(w, [&]() { return xcl_widen(x, y); }, [&]() { return xcl_join(x, y); })),
        a,
        b,
        w
      );
    } else if ((al_truthy(ha) && (al_get(a, c) == int64_t{2})) ||
      (al_truthy(hb) && (al_get(b, c) == int64_t{2}))) {
      return xcl_cjoin_keys(al_tail(ks), al_put(acc, c, int64_t{2}), a, b, w);
    } else {
      return xcl_cjoin_keys(al_tail(ks), acc, a, b, w);
    }
  }
}

/// Pointwise join of register keys i..80 into the i64-vec acc.
[[nodiscard]] AlVal xcl_rjoin(auto acc, auto ra, auto rb, int64_t i, bool w) {
  if (i > int64_t{80}) {
    return acc;
  } else {
    const auto x = al_vec_ref(ra, i);
    const auto y = al_vec_ref(rb, i);
    const auto v = [&]() -> AlVal {
      if (x == y) {
        return x;
      } else if (w) {
        return xcl_widen(x, y);
      } else {
        return xcl_join(x, y);
      }
    }();
    return xcl_rjoin(
      al_if((v == x), [&]() { return acc; }, [&]() { return al_vec_set(acc, i, v); }),
      ra,
      rb,
      al_fx_add(i, int64_t{1}),
      w
    );
  }
}

/// Join of two states (widening when w); the compare tuple (81..83) survives only when all three slots match.
[[nodiscard]] AlVal xcl_sjoin(auto a, auto b, bool w) {
  const auto ra = al_at_c<0>(a);
  const auto rb = al_at_c<0>(b);
  const auto r0 = xcl_rjoin(ra, ra, rb, int64_t{0}, w);
  const auto cmp_ok = ((al_vec_ref(ra, int64_t{81}) == al_vec_ref(rb, int64_t{81})) &&
    (al_vec_ref(ra, int64_t{82}) == al_vec_ref(rb, int64_t{82})) &&
    (al_vec_ref(ra, int64_t{83}) == al_vec_ref(rb, int64_t{83})));
  const auto r1 = al_if(al_truthy(cmp_ok), [&]() { return r0; }, [&]() { return al_vec_set(al_vec_set(al_vec_set(r0, int64_t{81}, int64_t{-1}), int64_t{82}, int64_t{-1}), int64_t{83}, int64_t{0}); });
  const auto va = al_vec_ref(ra, int64_t{84});
  const auto vb = al_vec_ref(rb, int64_t{84});
  const auto r2 = al_if((va >= vb), [&]() { return r1; }, [&]() { return al_vec_set(r1, int64_t{84}, vb); });
  const auto ga = al_vec_ref(ra, int64_t{85});
  const auto gb = al_vec_ref(rb, int64_t{85});
  const auto r3 = al_vec_set(r2, int64_t{85}, xcl_min(ga, gb));
  const auto ca = al_vec_ref(ra, int64_t{86});
  const auto cb = al_vec_ref(rb, int64_t{86});
  const auto r4 = al_vec_set(r3, int64_t{86}, al_if((ca == cb), [&]() { return ca; }, [&]() { return int64_t{-1}; }));
  const auto cs = xcl_cjoin_keys(
    al_map_keys(al_at_c<1>(b)),
    xcl_cjoin_keys(al_map_keys(al_at_c<1>(a)), AlMap{}, al_at_c<1>(a), al_at_c<1>(b), w),
    al_at_c<1>(a),
    al_at_c<1>(b),
    w
  );
  return std::vector<AlVal>{r4, cs};
}

/// True when register vectors agree on keys i..86.
[[nodiscard]] bool xcl_req(auto ra, auto rb, int64_t i) {
  if (i > int64_t{86}) {
    return true;
  } else if (al_vec_ref(ra, i) == al_vec_ref(rb, i)) {
    return xcl_req(ra, rb, al_fx_add(i, int64_t{1}));
  } else {
    return false;
  }
}

/// True when every cell of map a has the same value in b (-1 sentinel keeps absent distinct from public 1).
[[nodiscard]] bool xcl_ceq(auto ks, auto a, auto b) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_map_get_or(a, al_head(ks), int64_t{-1}) == al_map_get_or(b, al_head(ks), int64_t{-1})) {
    return xcl_ceq(al_tail(ks), a, b);
  } else {
    return false;
  }
}

/// State equality.
[[nodiscard]] bool xcl_seq(auto a, auto b) {
  return (xcl_req(al_at_c<0>(a), al_at_c<0>(b), int64_t{0}) &&
    xcl_ceq(al_map_keys(al_at_c<1>(a)), al_at_c<1>(a), al_at_c<1>(b)) &&
    xcl_ceq(al_map_keys(al_at_c<1>(b)), al_at_c<1>(b), al_at_c<1>(a)));
}

/// Classify the address of mem: (vec kind lo hi) with kind 0 = stack bytes [lo, hi] (first-byte offsets), 1 = stack
/// at an unknown offset, 2 = context field lo, 3 = public pointer, 4 = pc-relative global, 5 = secret address.
[[nodiscard]] AlVal xcl_ea(auto st, auto mem) {
  const auto b = al_at_c<0>(mem);
  const auto x = al_at_c<1>(mem);
  const auto d = al_at_c<2>(mem);
  const auto bv = al_if((b >= int64_t{0}), [&]() { return xcl_rv(st, b); }, [&]() { return int64_t{1}; });
  const auto xv = al_if((x >= int64_t{0}), [&]() { return xcl_rv(st, x); }, [&]() { return xcl_pv(int64_t{0}); });
  if ((bv == int64_t{2}) || (xv == int64_t{2})) {
    return std::vector<AlVal>{int64_t{5}, int64_t{0}, int64_t{0}};
  } else if ((b == int64_t{-2}) || ((b == int64_t{-1}) && (x == int64_t{-1}))) {
    return std::vector<AlVal>{int64_t{4}, int64_t{0}, int64_t{0}};
  } else if (xcl_stk_p(xv)) {
    return std::vector<AlVal>{int64_t{1}, int64_t{0}, int64_t{0}};
  } else if (xcl_k(bv) == int64_t{5}) {
    const auto u = xcl_ub(xv);
    if ((u < int64_t{0}) ||
      (u > int64_t{1000000}) ||
      (al_fx_sub(xcl_sphi(bv), xcl_splo(bv)) > int64_t{1000000})) {
      return std::vector<AlVal>{int64_t{1}, int64_t{0}, int64_t{0}};
    } else {
      return std::vector<AlVal>{
        int64_t{0},
        al_fx_add(xcl_splo(bv), d),
        al_fx_add(al_fx_add(xcl_sphi(bv), d), al_fx_mul(u, al_at_c<5>(mem))),
      };
    }
  } else if (bv == int64_t{4}) {
    return std::vector<AlVal>{int64_t{1}, int64_t{0}, int64_t{0}};
  } else if ((bv == int64_t{0}) ||
    (xv == int64_t{0}) ||
    (bv == int64_t{43}) ||
    ((xcl_k(bv) == int64_t{3}) && (x >= int64_t{0})) ||
    (xcl_k(xv) == int64_t{3})) {
    return std::vector<AlVal>{int64_t{6}, int64_t{0}, int64_t{0}};
  } else if ((xcl_k(bv) == int64_t{3}) && (x < int64_t{0})) {
    return std::vector<AlVal>{int64_t{2}, d, bv};
  } else {
    return std::vector<AlVal>{int64_t{3}, int64_t{0}, int64_t{0}};
  }
}

/// Join of cells c..ce starting from acc.
[[nodiscard]] int64_t xcl_cjoin_range(auto st, int64_t c, int64_t ce, int64_t acc) {
  if (c > ce) {
    return acc;
  } else {
    return xcl_cjoin_range(st, al_fx_add(c, int64_t{1}), ce, xcl_join(acc, xcl_cget(st, c)));
  }
}

/// Join of every recorded frame cell starting from acc.
[[nodiscard]] int64_t xcl_call_join(auto st, auto ks, int64_t acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xcl_call_join(st, al_tail(ks), xcl_join(acc, xcl_cget(st, al_head(ks))));
  }
}

/// Value loaded from address class ea with width w (pubm: every public pointer reads public data).
/// SP(lo, hi) and C survive only across an exact 4-byte-aligned 8-byte reload whose upper cell holds the
/// wide-pointer sentinel 7; all other loads normalize SP -> X and C/7 -> P.
[[nodiscard]] int64_t xcl_load(auto st, auto ea, int64_t w, bool pubm) {
  return xcl_load_ex(st, ea, w, pubm, int64_t{0});
}

/// Policy-aware variant of `xcl-load`: enforces exact provenance subkinds for slow trampolines (`pk == 6`) and
/// AArch64 TC save/restore helpers (`pk == 7`) without changing HW leaf (`pk 0..3`) behavior (`sub == 3`).
[[nodiscard]] int64_t xcl_load_ex(auto st, auto ea, int64_t w, bool pubm, int64_t pk) {
  const auto k = al_at_c<0>(ea);
  if (k == int64_t{0}) {
    const auto lo = al_at_c<1>(ea);
    const auto exact = (lo == al_at_c<2>(ea));
    const auto al = ((lo & int64_t{3}) == int64_t{0});
    const auto c0 = xcl_ckey(lo);
    const auto ce = xcl_ckey(al_fx_add(al_at_c<2>(ea), al_fx_sub(w, int64_t{1})));
    const auto v0 = xcl_cget(st, c0);
    if (al_truthy(exact) &&
      al_truthy(al) &&
      (w == int64_t{8}) &&
      ((xcl_k(v0) == int64_t{3}) || (xcl_k(v0) == int64_t{5}) || (xcl_k(v0) == int64_t{6})) &&
      (xcl_cget(st, al_fx_add(c0, int64_t{1})) == int64_t{7})) {
      return v0;
    } else {
      const auto v = xcl_cjoin_range(st, al_fx_add(c0, int64_t{1}), ce, v0);
      if (v == int64_t{2}) {
        return int64_t{2};
      } else if ((xcl_k(v) == int64_t{1}) && (xcl_ub(v) >= int64_t{0})) {
        if (c0 == ce) {
          return v;
        } else if (al_truthy(exact) &&
          al_truthy(al) &&
          (w <= int64_t{8}) &&
          (xcl_cjoin_range(
            st,
            al_fx_add(c0, int64_t{2}),
            ce,
            xcl_cget(st, al_fx_add(c0, int64_t{1}))
          ) == xcl_pv(int64_t{0}))) {
          return v0;
        } else {
          return int64_t{1};
        }
      } else {
        return xcl_norm(v);
      }
    }
  } else if (k == int64_t{1}) {
    return int64_t{2};
  } else if (k == int64_t{2}) {
    const auto d = al_at_c<1>(ea);
    const auto sub = al_at_c<2>(ea);
    if (sub == int64_t{3}) {
      return int64_t{1};
    } else if (sub == int64_t{11}) {
      if (d == int64_t{0}) {
        return int64_t{11};
      } else if (d == int64_t{208}) {
        return int64_t{19};
      } else if (d == int64_t{344}) {
        return al_narrow<int64_t>(al_map_get_or(al_at_c<1>(st), int64_t{-1}, int64_t{1}));
      } else if (d == int64_t{352}) {
        return al_narrow<int64_t>(al_map_get_or(al_at_c<1>(st), int64_t{-2}, int64_t{1}));
      } else if (d == int64_t{360}) {
        return int64_t{27};
      } else if (d == int64_t{70032}) {
        return int64_t{43};
      } else {
        return int64_t{1};
      }
    } else if (sub == int64_t{51}) {
      return int64_t{1};
    } else if (al_truthy(xcl_global_p(sub))) {
      return int64_t{1};
    } else if ((sub == int64_t{35}) &&
      (pk == int64_t{7}) &&
      (d >= int64_t{0}) &&
      (al_fx_add(d, w) <= int64_t{120})) {
      if (d == int64_t{0}) {
        return int64_t{19};
      } else if (d == int64_t{48}) {
        return int64_t{27};
      } else {
        return int64_t{1};
      }
    } else {
      return int64_t{2};
    }
  } else if ((k == int64_t{4}) || pubm) {
    return int64_t{1};
  } else {
    return int64_t{2};
  }
}

/// Part of a store of v that lands in the cell at byte o: SP(lo, hi), C subkinds, and NZ/EXACT1 stay only on exact
/// 4-byte-aligned 8-byte stores (low cell holds v, upper cell holds sentinel 7); bounds below 2^32 stay on the first
/// cell with P(0) above; unaligned or mismatched-width stores normalize SP -> X and C/bounds -> P.
[[nodiscard]] int64_t xcl_cell_v(int64_t v, int64_t o, int64_t lo, int64_t w) {
  const auto k = xcl_k(v);
  if (k == int64_t{6}) {
    if ((w == int64_t{8}) && ((lo & int64_t{3}) == int64_t{0})) {
      if (o == lo) {
        return v;
      } else {
        return int64_t{7};
      }
    } else {
      return int64_t{1};
    }
  } else if ((k == int64_t{3}) || (k == int64_t{5})) {
    if ((w == int64_t{8}) && ((lo & int64_t{3}) == int64_t{0})) {
      if (o == lo) {
        return v;
      } else {
        return int64_t{7};
      }
    } else {
      return xcl_norm(v);
    }
  } else if ((w > int64_t{4}) && (!((lo & int64_t{3}) == int64_t{0}))) {
    if (v == xcl_pv(int64_t{0})) {
      return v;
    } else {
      return xcl_norm(v);
    }
  } else if ((w <= int64_t{4}) || (!(k == int64_t{1})) || (xcl_ub(v) < int64_t{0})) {
    return v;
  } else if (xcl_ub(v) >= int64_t{4294967296LL}) {
    return int64_t{1};
  } else if (o == lo) {
    return v;
  } else {
    return xcl_pv(int64_t{0});
  }
}

/// Store v over bytes [lo, hi + w): cells fully covered by an exact (lo = hi) store take v; weak stores join into
/// already-written cells and record only secrets into previously unwritten cells (preserving unwritten-read secrecy).
[[nodiscard]] AlVal xcl_cstore(auto st, int64_t c, int64_t ce, int64_t lo, int64_t end, int64_t v, bool strong) {
  if (c > ce) {
    return st;
  } else {
    const auto o = xcl_coff(c);
    const auto full = al_and(strong, [&]() -> AlVal { return ((o >= lo) && (al_fx_add(o, int64_t{4}) <= end)); });
    const auto cv = xcl_cell_v(v, o, lo, al_fx_sub(end, lo));
    const auto nv = xcl_norm(v);
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(full)) {
        return xcl_cput(st, c, cv);
      } else if (al_has(al_at_c<1>(st), c)) {
        return xcl_cput(st, c, xcl_join(xcl_cget(st, c), nv));
      } else if (nv == int64_t{2}) {
        return xcl_cput(st, c, int64_t{2});
      } else {
        return st;
      }
    }();
    return xcl_cstore(st1, al_fx_add(c, int64_t{1}), ce, lo, end, v, strong);
  }
}

/// Join v into every frame cell from the stack pointer value sp up to the entry stack pointer and every recorded cell.
[[nodiscard]] AlVal xcl_smear(auto st, int64_t sp, int64_t v) {
  const auto lo = al_if((xcl_k(sp) == int64_t{5}), [&]() { return xcl_splo(sp); }, [&]() { return int64_t{0}; });
  const auto st1 = xcl_cstore(
    st,
    xcl_ckey(lo),
    al_fx_sub(xcl_ckey(int64_t{0}), int64_t{1}),
    lo,
    int64_t{0},
    v,
    false
  );
  return xcl_smear_keys(st1, al_map_keys(al_at_c<1>(st1)), v);
}

/// Join v into every cell of ks.
[[nodiscard]] AlVal xcl_smear_keys(auto st, auto ks, int64_t v) {
  if (al_is_null(ks)) {
    return st;
  } else {
    return xcl_smear_keys(
      xcl_cput(st, al_head(ks), xcl_join(xcl_cget(st, al_head(ks)), v)),
      al_tail(ks),
      v
    );
  }
}

/// Store v of width w at address class ea: (pair state error-or-nil).
[[nodiscard]] AlVal xcl_store(auto st, auto ea, int64_t w, int64_t v, int64_t sp) {
  return xcl_store_ex(st, ea, w, v, sp, int64_t{0});
}

/// Policy-aware variant of `xcl-store`: slow trampolines (`pk == 6`) may save `SP` (rbp/rsp/x29/sp) into TCB (`k == 2`),
/// remembering TCB_TRAP_FP (344) / TCB_TRAP_SP (352) for catch-handler frame reload, and split `st[84]` on exact
/// Policy-aware variant of `xcl-store`: enforces strict provenance separation on TCB (`11`), TCB_HI (`51`),
/// write-only CATCH_REC (`19`), read-only GLOBAL (`27`), and bounded TC_SAVE_BUF (`35`), clears stale trap FP/SP
/// (`-1`/`-2`) on non-SP stores, and splits `st[84]` ONLY on exact literal `EXACT1 (14)` (never `P(1)`).
[[nodiscard]] AlVal xcl_store_ex(auto st, auto ea, int64_t w, int64_t v, int64_t sp, int64_t pk) {
  const auto k = al_at_c<0>(ea);
  const auto vk = xcl_k(v);
  if (k == int64_t{0}) {
    const auto lo = al_at_c<1>(ea);
    const auto end = al_fx_add(al_at_c<2>(ea), w);
    if (end > int64_t{0}) {
      return al_cons(st, "stack store above the entry stack pointer");
    } else {
      const auto exact = (lo == al_at_c<2>(ea));
      const auto is_flag1 = al_and(
        (pk == int64_t{6}),
        [&]() -> AlVal {
          return al_and(
            exact,
            [&]() -> AlVal {
              return ((w == int64_t{8}) && (v == int64_t{14}) && (xcl_rv(st, int64_t{84}) == int64_t{0}));
            }
          );
        }
      );
      const auto st1 = xcl_cstore(
        st,
        xcl_ckey(lo),
        xcl_ckey(al_fx_sub(end, int64_t{1})),
        lo,
        end,
        v,
        al_truthy(exact)
      );
      return al_cons(al_if(al_truthy(is_flag1), [&]() { return xcl_set(st1, int64_t{84}, int64_t{2}); }, [&]() { return st1; }), nullptr);
    }
  } else if (k == int64_t{1}) {
    return al_cons(xcl_smear(st, sp, v), al_if((v == int64_t{2}), [&]() { return "secret stored to the stack at an unbounded offset"; }, [&]() { return nullptr; }));
  } else if ((k == int64_t{2}) && (!(al_at_c<2>(ea) == int64_t{3}))) {
    const auto d = al_at_c<1>(ea);
    const auto sub = al_at_c<2>(ea);
    const auto pub_sc = ((vk == int64_t{1}) || (vk == int64_t{6}));
    if (v == int64_t{2}) {
      return al_cons(st, "secret stored into TCB/context memory");
    } else if (sub == int64_t{11}) {
      if (d == int64_t{0}) {
        return al_cons(st, "TCB self-pointer [TCB+0] is read-only");
      } else if (d == int64_t{208}) {
        if ((v == int64_t{19}) || (v == xcl_pv(int64_t{0}))) {
          return al_cons(st, nullptr);
        } else {
          return al_cons(st, "invalid non-CATCH_REC value stored to TCB catch-stack head [TCB+208]");
        }
      } else if ((d == int64_t{344}) || (d == int64_t{352})) {
        const auto ck = ((d == int64_t{344}) ? int64_t{-1} : int64_t{-2});
        if ((w == int64_t{8}) && (vk == int64_t{5})) {
          return al_cons(xcl_cput(st, ck, v), nullptr);
        } else if (al_truthy(pub_sc)) {
          return al_cons(xcl_cput(st, ck, int64_t{1}), nullptr);
        } else {
          return al_cons(st, "invalid value stored to TCB trap FP/SP");
        }
      } else if (d == int64_t{360}) {
        if (al_truthy(xcl_global_p(v))) {
          const auto ci = xcl_global_ci(v);
          return al_cons(al_if((ci >= int64_t{0}), [&]() { return xcl_set(st, int64_t{86}, ci); }, [&]() { return st; }), nullptr);
        } else if (al_truthy(pub_sc)) {
          return al_cons(st, nullptr);
        } else {
          return al_cons(st, "invalid value stored to TCB trap IP [TCB+360]");
        }
      } else if (d == int64_t{70032}) {
        if ((v == int64_t{43}) || al_truthy(pub_sc)) {
          return al_cons(st, nullptr);
        } else {
          return al_cons(st, "invalid value stored to TCB saved gs_base");
        }
      } else if (al_truthy(pub_sc)) {
        return al_cons(st, nullptr);
      } else {
        return al_cons(st, "pointer/SP value stored to scalar TCB slot");
      }
    } else if (sub == int64_t{51}) {
      if (al_truthy(pub_sc)) {
        return al_cons(st, nullptr);
      } else {
        return al_cons(st, "non-scalar value stored to shifted TCB slot");
      }
    } else if (sub == int64_t{19}) {
      if ((d == int64_t{0}) && ((v == int64_t{19}) || (v == xcl_pv(int64_t{0})))) {
        return al_cons(st, nullptr);
      } else if (((d == int64_t{8}) || (d == int64_t{16})) && (vk == int64_t{5})) {
        return al_cons(st, nullptr);
      } else if ((d == int64_t{24}) && al_truthy(xcl_global_p(v))) {
        return al_cons(st, nullptr);
      } else {
        return al_cons(st, "invalid offset or value stored to CATCH_REC");
      }
    } else if ((sub == int64_t{35}) && (pk == int64_t{7})) {
      if ((d < int64_t{0}) || (al_fx_add(d, w) > int64_t{120})) {
        return al_cons(st, "TC save buffer store outside [0, 120)");
      } else if ((d == int64_t{0}) && ((v == int64_t{19}) || al_truthy(pub_sc))) {
        return al_cons(st, nullptr);
      } else if ((d == int64_t{48}) && (al_truthy(xcl_global_p(v)) || al_truthy(pub_sc))) {
        return al_cons(st, nullptr);
      } else if (al_truthy(pub_sc)) {
        return al_cons(st, nullptr);
      } else {
        return al_cons(st, "invalid value stored to TC save buffer");
      }
    } else if (al_truthy(xcl_global_p(sub))) {
      return al_cons(st, "plain store to GLOBAL memory forbidden");
    } else {
      return al_cons(st, "store through disallowed context subkind");
    }
  } else if (xcl_stk_p(v)) {
    return al_cons(st, "stack pointer stored outside the frame");
  } else if ((v == int64_t{2}) && (k == int64_t{2})) {
    return al_cons(st, "secret stored into the public context struct");
  } else if ((v == int64_t{2}) && (k == int64_t{4})) {
    return al_cons(st, "secret stored to pc-relative global memory");
  } else if ((v == int64_t{2}) && (k == int64_t{6})) {
    return al_cons(st, "secret stored through a pointer that may alias context or global memory");
  } else if (((vk == int64_t{3}) || (v == int64_t{0})) &&
    ((k == int64_t{2}) || (k == int64_t{4}) || (k == int64_t{6}))) {
    return al_cons(st, "context/global pointer stored into public-read memory");
  } else if (k == int64_t{5}) {
    return al_cons(st, "secret-indexed memory access");
  } else {
    return al_cons(st, nullptr);
  }
}

/// Join of the values of register keys ks starting from acc (-1 = no value yet).
[[nodiscard]] int64_t xcl_jkeys(auto st, auto ks, int64_t acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xcl_jkeys(
      st,
      al_tail(ks),
      [&]() -> AlVal {
        const auto v = xcl_rv(st, al_head(ks));
        if (acc == int64_t{-1}) {
          return v;
        } else {
          return xcl_join(acc, v);
        }
      }()
    );
  }
}

/// Write v to every key of ks (the flags key fk records only public/secret) and refresh the compare slots.
[[nodiscard]] AlVal xcl_wkeys(auto st, auto ks, int64_t v, int64_t fk) {
  if (al_is_null(ks)) {
    return st;
  } else {
    const auto k = al_head(ks);
    const auto st1 = xcl_set(
      st,
      k,
      [&]() -> AlVal {
        if (k == fk) {
          if (v == int64_t{2}) {
            return int64_t{2};
          } else {
            return int64_t{1};
          }
        } else {
          return v;
        }
      }()
    );
    const auto a = xcl_rv(st1, int64_t{81});
    return xcl_wkeys(
      al_if(((a >= int64_t{0}) && (!(k == fk)) && ((k == a) || (k == xcl_rv(st1, int64_t{82})))), [&]() { return xcl_set(st1, int64_t{81}, int64_t{-1}); }, [&]() { return st1; }),
      al_tail(ks),
      v,
      fk
    );
  }
}

/// Record the compare facts of ins (a b imm) or clear them when ins writes the flags without a compare.
[[nodiscard]] AlVal xcl_cmp_slots(auto st, auto ins, int64_t fk) {
  const auto c = al_at_c<10>(ins);
  if (!al_is_null(c)) {
    return xcl_set(
      xcl_set(xcl_set(st, int64_t{81}, al_at_c<0>(c)), int64_t{82}, al_at_c<1>(c)),
      int64_t{83},
      al_at_c<2>(c)
    );
  } else if (al_truthy(al_member(fk, al_at_c<2>(ins)))) {
    return xcl_set(st, int64_t{81}, int64_t{-1});
  } else {
    return st;
  }
}

/// Finish an instruction: write v to its destinations, zero its zero-destinations, store to memory when it writes
/// memory, refresh compare facts. Returns (pair state errors).
[[nodiscard]] AlVal xcl_finish(auto st, auto ins, int64_t v, auto av, auto errs) {
  const auto fk = al_at_c<1>(av);
  const auto pk = al_if((al_len(av) > int64_t{4}), [&]() { return al_at_c<0>(al_at_c<4>(av)); }, [&]() { return int64_t{0}; });
  const auto st1 = xcl_wkeys(st, al_at_c<2>(ins), v, fk);
  const auto st2 = xcl_wkeys(
    st1,
    al_if(al_is_null(al_at_c<8>(ins)), [&]() { return nullptr; }, [&]() { return al_at_c<8>(ins); }),
    int64_t{1},
    fk
  );
  const auto mem = al_at_c<4>(ins);
  const auto r = al_if(((!al_is_null(mem)) && (al_at_c<4>(mem) >= int64_t{2})), [&]() { return xcl_store_ex(st2, xcl_ea(st, mem), al_at_c<3>(mem), v, xcl_rv(st, al_at_c<0>(av)), pk); }, [&]() { return al_cons(st2, nullptr); });
  return al_cons(xcl_cmp_slots(al_head(r), ins, fk), al_if(al_is_null(al_tail(r)), [&]() { return errs; }, [&]() { return al_cons(al_tail(r), errs); }));
}

/// Value read through the load operand of ins (or `none` when it has none), failing closed on secret-indexed
/// addresses and (for secret-bearing leaves, pubm=nil) stack loads at or above the entry stack pointer
/// (except exact incoming caller stack-arg slots on 12-arg AEAD C-ABI shims).
[[nodiscard]] std::pair<int64_t, AlVal> xcl_mload(auto st, auto ins, bool pubm) {
  return xcl_mload_ex(st, ins, pubm, nullptr, "");
}

/// Policy-aware variant of `xcl-mload`.
[[nodiscard]] std::pair<int64_t, AlVal> xcl_mload_ex(auto st, auto ins, bool pubm, auto pol, std::string arch) {
  const auto mem = al_at_c<4>(ins);
  if (al_is_null(mem) || (al_at_c<4>(mem) == int64_t{2})) {
    return std::pair<int64_t, AlVal>{int64_t{-1}, nullptr};
  } else {
    const auto ea = xcl_ea(st, mem);
    const auto pk = al_if(al_is_null(pol), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(pol); });
    if (al_at_c<0>(ea) == int64_t{5}) {
      return std::pair<int64_t, AlVal>{int64_t{2}, "secret-indexed memory access"};
    } else if ((al_at_c<0>(ea) == int64_t{2}) &&
      (al_at_c<2>(ea) == int64_t{19}) &&
      (!(al_at_c<4>(mem) == int64_t{0}))) {
      return std::pair<int64_t, AlVal>{int64_t{2}, "load from write-only CATCH_REC"};
    } else if ((al_at_c<0>(ea) == int64_t{2}) &&
      (al_at_c<2>(ea) == int64_t{35}) &&
      ((!(pk == int64_t{7})) ||
        (al_at_c<1>(ea) < int64_t{0}) ||
        (al_fx_add(al_at_c<1>(ea), al_at_c<3>(mem)) > int64_t{120}))) {
      return std::pair<int64_t, AlVal>{int64_t{2}, "TC save buffer load outside [0, 120)"};
    } else if ((!pubm) &&
      (al_at_c<0>(ea) == int64_t{0}) &&
      (al_fx_add(al_at_c<2>(ea), al_at_c<3>(mem)) > int64_t{0})) {
      if ((!al_is_null(pol)) &&
        (al_at_c<1>(ea) == al_at_c<2>(ea)) &&
        al_truthy(xcl_shim_stack_arg_ok_p(
          arch,
          pol,
          al_at_c<1>(ea),
          al_fx_add(al_at_c<2>(ea), al_at_c<3>(mem))
        ))) {
        return std::pair<int64_t, AlVal>{int64_t{1}, nullptr};
      } else {
        return std::pair<int64_t, AlVal>{int64_t{2}, "stack load above the entry stack pointer"};
      }
    } else {
      return std::pair<int64_t, AlVal>{al_if(pubm, [&]() { return int64_t{1}; }, [&]() { return xcl_load_ex(st, ea, al_at_c<3>(mem), pubm, pk); }), nullptr};
    }
  }
}

/// Store-address check for stores whose value is computed later: a secret base/index is an error.
[[nodiscard]] AlVal xcl_saddr_err(auto st, auto ins) {
  const auto mem = al_at_c<4>(ins);
  if ((!al_is_null(mem)) &&
    (al_at_c<4>(mem) == int64_t{2}) &&
    (al_at_c<0>(xcl_ea(st, mem)) == int64_t{5})) {
    return "secret-indexed memory access";
  } else {
    return nullptr;
  }
}

/// Value of an add-immediate: stack offsets shift, context/global pointers downgrade to M (0) for HW leaves
/// (or stay C for slow trampolines/TC helpers `pk >= 6` so TCB+imm accesses remain classified as TCB).
[[nodiscard]] int64_t xcl_addi_v(int64_t v, int64_t imm) {
  return xcl_addi_v_ex(v, imm, int64_t{0});
}

/// Policy-aware variant of `xcl-addi-v` with strict provenance transitions for TCB/CATCH_REC/GLOBAL/TCB_HI.
[[nodiscard]] int64_t xcl_addi_v_ex(int64_t v, int64_t imm, int64_t pk) {
  if (xcl_k(v) == int64_t{5}) {
    return xcl_spv(al_fx_add(xcl_splo(v), imm), al_fx_add(xcl_sphi(v), imm));
  } else if (v == int64_t{2}) {
    return int64_t{2};
  } else if (xcl_stk_p(v)) {
    return int64_t{4};
  } else if ((pk >= int64_t{6}) && (v == int64_t{11})) {
    if ((imm == int64_t{8704}) || (imm == int64_t{66624})) {
      return int64_t{19};
    } else if (imm >= int64_t{4096}) {
      return int64_t{51};
    } else {
      return int64_t{0};
    }
  } else if ((pk == int64_t{6}) && (v == int64_t{51})) {
    if ((imm == int64_t{512}) || (imm == int64_t{1088})) {
      return int64_t{19};
    } else if (imm >= int64_t{0}) {
      return int64_t{51};
    } else {
      return int64_t{0};
    }
  } else if ((pk == int64_t{6}) && (v == int64_t{19}) && (imm == int64_t{32})) {
    return int64_t{19};
  } else if ((pk >= int64_t{4}) &&
    al_truthy(xcl_global_p(v)) &&
    (imm >= int64_t{0}) &&
    (imm < int64_t{4096})) {
    return v;
  } else if ((xcl_k(v) == int64_t{3}) || (v == int64_t{0})) {
    return int64_t{0};
  } else if ((imm >= int64_t{0}) && (xcl_ub(v) >= int64_t{0})) {
    return xcl_pv(al_fx_add(xcl_ub(v), imm));
  } else {
    return int64_t{1};
  }
}

/// Value of a register add a + b: a stack pointer plus a bounded public index widens its range.
[[nodiscard]] int64_t xcl_add2_v(int64_t a, int64_t b) {
  if ((a == int64_t{2}) || (b == int64_t{2})) {
    return int64_t{2};
  } else if ((xcl_k(a) == int64_t{5}) && (xcl_ub(b) >= int64_t{0})) {
    return xcl_spv(xcl_splo(a), al_fx_add(xcl_sphi(a), xcl_ub(b)));
  } else if ((xcl_k(b) == int64_t{5}) && (xcl_ub(a) >= int64_t{0})) {
    return xcl_spv(xcl_splo(b), al_fx_add(xcl_sphi(b), xcl_ub(a)));
  } else if ((xcl_ub(a) >= int64_t{0}) && (xcl_ub(b) >= int64_t{0})) {
    return xcl_pv(al_fx_add(xcl_ub(a), xcl_ub(b)));
  } else {
    return xcl_norm(xcl_join(a, b));
  }
}

/// Value of `lea` of mem (materialized RIP-relative or context-derived addresses become M = 0 via xcl-norm/join;
/// for shims `pk >= 4`, RIP-relative becomes GLOBAL (27), and `[TCB + 0x2200/0x10440]` / `[CATCH_REC + 32]` become CATCH_REC (19)).
[[nodiscard]] int64_t xcl_lea_v(auto st, auto mem) {
  return xcl_lea_v_ex(st, mem, int64_t{0});
}

/// Policy-aware variant of `xcl-lea-v`.
[[nodiscard]] int64_t xcl_lea_v_ex(auto st, auto mem, int64_t pk) {
  const auto b = al_at_c<0>(mem);
  const auto x = al_at_c<1>(mem);
  const auto d = al_at_c<2>(mem);
  const auto bv = al_if((b >= int64_t{0}), [&]() { return xcl_rv(st, b); }, [&]() { return int64_t{1}; });
  const auto xv = al_if((x >= int64_t{0}), [&]() { return xcl_rv(st, x); }, [&]() { return xcl_pv(int64_t{0}); });
  if ((bv == int64_t{2}) || (xv == int64_t{2})) {
    return int64_t{2};
  } else if ((pk >= int64_t{4}) && (b == int64_t{-2})) {
    return int64_t{27};
  } else if (b == int64_t{-2}) {
    return int64_t{0};
  } else if ((pk == int64_t{6}) && (bv == int64_t{11}) && (x < int64_t{0})) {
    if ((d == int64_t{8704}) || (d == int64_t{66624})) {
      return int64_t{19};
    } else if (d >= int64_t{4096}) {
      return int64_t{51};
    } else {
      return int64_t{0};
    }
  } else if ((pk == int64_t{6}) && (bv == int64_t{19}) && (x < int64_t{0}) && (d == int64_t{32})) {
    return int64_t{19};
  } else if ((xcl_k(bv) == int64_t{5}) && (xcl_ub(xv) >= int64_t{0})) {
    return xcl_spv(
      al_fx_add(xcl_splo(bv), d),
      al_fx_add(al_fx_add(xcl_sphi(bv), d), al_fx_mul(xcl_ub(xv), al_at_c<5>(mem)))
    );
  } else {
    return xcl_norm(xcl_join(bv, xv));
  }
}

/// Push/pop/stos transfer: (pair state errors).
[[nodiscard]] AlVal xcl_step_stack(auto st, auto ins, int64_t op, auto av) {
  const auto spk = al_at_c<0>(av);
  const auto sp = xcl_rv(st, spk);
  if ((op < int64_t{10}) && (!((xcl_k(sp) == int64_t{5}) && (xcl_splo(sp) == xcl_sphi(sp))))) {
    return al_cons(st, al_list("push/pop with an untracked stack pointer"));
  } else if (op == int64_t{8}) {
    const auto o = al_fx_sub(xcl_splo(sp), int64_t{8});
    return xcl_finish(
      xcl_set(st, spk, xcl_spv(o, o)),
      std::vector<AlVal>{
        int64_t{0},
        int64_t{0},
        nullptr,
        nullptr,
        std::vector<AlVal>{spk, int64_t{-1}, int64_t{0}, int64_t{8}, int64_t{2}, int64_t{1}},
        int64_t{-1},
        "",
        nullptr,
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
      },
      xcl_rv(st, al_head(al_at_c<3>(ins))),
      av,
      nullptr
    );
  } else if (op == int64_t{9}) {
    const auto o = xcl_splo(sp);
    return al_cons(xcl_set(
      xcl_set(
        xcl_set(st, spk, xcl_spv(al_fx_add(o, int64_t{8}), al_fx_add(o, int64_t{8}))),
        al_head(al_at_c<2>(ins)),
        xcl_load(st, std::vector<AlVal>{int64_t{0}, o, o}, int64_t{8}, false)
      ),
      int64_t{81},
      int64_t{-1}
    ), nullptr);
  } else {
    const auto dv = xcl_rv(st, int64_t{7});
    const auto cv = xcl_rv(st, int64_t{1});
    if ((dv == int64_t{2}) || (cv == int64_t{2})) {
      return al_cons(st, al_list("secret-indexed memory access"));
    } else {
      const auto r = xcl_store(
        st,
        [&]() -> AlVal {
          if (xcl_stk_p(dv)) {
            return std::vector<AlVal>{int64_t{1}, int64_t{0}, int64_t{0}};
          } else if (dv == int64_t{0}) {
            return std::vector<AlVal>{int64_t{6}, int64_t{0}, int64_t{0}};
          } else if (dv == int64_t{3}) {
            return std::vector<AlVal>{int64_t{2}, int64_t{0}, int64_t{0}};
          } else {
            return std::vector<AlVal>{int64_t{3}, int64_t{0}, int64_t{0}};
          }
        }(),
        int64_t{1},
        xcl_rv(st, int64_t{0}),
        xcl_rv(st, spk)
      );
      return al_cons(xcl_set(
        xcl_set(xcl_set(al_head(r), int64_t{7}, xcl_norm(dv)), int64_t{1}, xcl_pv(int64_t{0})),
        int64_t{81},
        int64_t{-1}
      ), al_if(al_is_null(al_tail(r)), [&]() { return nullptr; }, [&]() { return al_list(al_tail(r)); }));
    }
  }
}

/// AArch64 has no red zone: tracked stack accesses must fit in the currently allocated frame
/// (except exact incoming caller stack-arg reads on 12-arg AEAD C-ABI shims).
[[nodiscard]] AlVal xcl_a64_frame_err(auto st, auto ins, auto av) {
  const auto mem = al_at_c<4>(ins);
  if (al_is_null(mem) || (!(al_at_c<0>(av) == int64_t{31}))) {
    return nullptr;
  } else {
    const auto ea = xcl_ea(st, mem);
    const auto k = al_at_c<0>(ea);
    const auto sp = xcl_rv(st, int64_t{31});
    const auto pol = al_if((al_len(av) > int64_t{4}), [&]() { return al_at_c<4>(av); }, [&]() { return nullptr; });
    if (k == int64_t{1}) {
      return "unbounded offset in AArch64 stack access";
    } else if ((k == int64_t{0}) &&
      (al_at_c<4>(mem) == int64_t{1}) &&
      (!al_is_null(pol)) &&
      (al_at_c<1>(ea) == al_at_c<2>(ea)) &&
      al_truthy(xcl_shim_stack_arg_ok_p(
        "aarch64",
        pol,
        al_at_c<1>(ea),
        al_fx_add(al_at_c<2>(ea), al_at_c<3>(mem))
      ))) {
      return nullptr;
    } else if ((k == int64_t{0}) &&
      ((!(xcl_k(sp) == int64_t{5})) ||
        (al_at_c<1>(ea) < xcl_sphi(sp)) ||
        (al_fx_add(al_at_c<2>(ea), al_at_c<3>(mem)) > int64_t{0}))) {
      return "stack access outside the allocated frame";
    } else {
      return nullptr;
    }
  }
}

/// Transfer of one non-branch instruction under arch info av (vec spk fk vkeys pubm [pol arch]): (pair state errors).
[[nodiscard]] AlVal xcl_step(auto st, auto ins, auto av) {
  const auto op = al_at_c<1>(ins);
  const auto fk = al_at_c<1>(av);
  const auto pubm = al_at_c<3>(av);
  const auto pol = al_if((al_len(av) > int64_t{4}), [&]() { return al_at_c<4>(av); }, [&]() { return nullptr; });
  const auto pk = al_if(al_is_null(pol), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(pol); });
  const auto arch = al_if((al_len(av) > int64_t{5}), [&]() { return al_at_c<5>(av); }, [&]() { return ""; });
  const auto ml = xcl_mload_ex(st, ins, al_truthy(pubm), pol, arch);
  const auto lv = al_head(ml);
  const auto tc_err = xcl_shim_tc_reg_err(arch, pk, ins);
  const auto err = al_or(
    tc_err,
    [&]() -> AlVal {
      return al_or(
        xcl_a64_frame_err(st, ins, av),
        [&]() -> AlVal {
          return al_or(al_tail(ml), [&]() -> AlVal { return xcl_saddr_err(st, ins); });
        }
      );
    }
  );
  const auto e0 = al_if(al_is_null(err), [&]() { return nullptr; }, [&]() { return al_list(err); });
  const auto sv = xcl_jkeys(
    st,
    al_at_c<3>(ins),
    al_if((lv == int64_t{-1}), [&]() { return int64_t{-1}; }, [&]() { return lv; })
  );
  const auto gv = al_if((sv == int64_t{-1}), [&]() { return int64_t{1}; }, [&]() { return sv; });
  if (op == int64_t{14}) {
    return al_cons(st, nullptr);
  } else if (op >= int64_t{8}) {
    if (op <= int64_t{10}) {
      return xcl_step_stack(st, ins, op, av);
    } else if (op == int64_t{11}) {
      return xcl_finish(
        st,
        ins,
        xcl_addi_v_ex(xcl_rv(st, al_head(al_at_c<3>(ins))), al_at_c<9>(ins), pk),
        av,
        e0
      );
    } else if (op == int64_t{12}) {
      const auto lv_2 = xcl_lea_v_ex(st, al_at_c<4>(ins), pk);
      return xcl_finish(
        st,
        ins,
        al_if(al_is_null(al_at_c<3>(ins)), [&]() { return lv_2; }, [&]() { return xcl_join(xcl_jkeys(st, al_at_c<3>(ins), int64_t{-1}), lv_2); }),
        av,
        e0
      );
    } else if (op == int64_t{13}) {
      return xcl_finish(
        st,
        ins,
        xcl_norm(gv),
        av,
        al_if((gv == int64_t{2}), [&]() { return al_cons("bit scan of a secret operand", e0); }, [&]() { return e0; })
      );
    } else if (op == int64_t{16}) {
      return xcl_finish(
        st,
        ins,
        al_if((xcl_k(gv) == int64_t{1}), [&]() { return xcl_pv(al_at_c<9>(ins)); }, [&]() { return xcl_norm(gv); }),
        av,
        e0
      );
    } else if (op == int64_t{17}) {
      return xcl_finish(
        st,
        ins,
        xcl_norm(gv),
        av,
        al_if((xcl_rv(st, al_at_c<9>(ins)) == int64_t{2}), [&]() { return al_cons("secret variable shift count", e0); }, [&]() { return e0; })
      );
    } else {
      return xcl_finish(
        st,
        ins,
        xcl_add2_v(
          xcl_rv(st, al_head(al_at_c<3>(ins))),
          xcl_rv(st, al_nth(int64_t{1}, al_at_c<3>(ins)))
        ),
        av,
        e0
      );
    }
  } else if (op == int64_t{2}) {
    return xcl_finish(
      st,
      ins,
      al_if(((pk == int64_t{6}) && (al_at_c<9>(ins) == int64_t{1})), [&]() { return int64_t{14}; }, [&]() { return xcl_pv(al_at_c<9>(ins)); }),
      av,
      e0
    );
  } else if (op == int64_t{1}) {
    return xcl_finish(
      st,
      ins,
      [&]() -> AlVal {
        const auto v = al_if((lv == int64_t{-1}), [&]() { return xcl_rv(st, al_head(al_at_c<3>(ins))); }, [&]() { return lv; });
        if ((xcl_k(v) == int64_t{6}) && (!(pk == int64_t{6}))) {
          return int64_t{1};
        } else {
          return v;
        }
      }(),
      av,
      e0
    );
  } else {
    return xcl_finish(st, ins, xcl_norm(gv), av, e0);
  }
}

/// Refine the last unsigned compare a < b / a <= b on a branch edge (taken = t): class 1 jb/lo, 2 jae/hs, 3 jbe/ls,
/// 4 ja/hi.
[[nodiscard]] AlVal xcl_refine(auto st, auto ins, bool taken) {
  const auto cls = al_at_c<9>(ins);
  const auto a = xcl_rv(st, int64_t{81});
  const auto lt = (taken ? (cls == int64_t{1}) : (cls == int64_t{2}));
  const auto le = (taken ? (cls == int64_t{3}) : (cls == int64_t{4}));
  if ((a < int64_t{0}) ||
    (!(al_truthy(lt) || al_truthy(le))) ||
    (!(xcl_k(xcl_rv(st, a)) == int64_t{1}))) {
    return st;
  } else {
    const auto b = xcl_rv(st, int64_t{82});
    const auto bound = al_if((b < int64_t{0}), [&]() { return xcl_rv(st, int64_t{83}); }, [&]() { return xcl_ub(xcl_rv(st, b)); });
    const auto nb = al_if(al_truthy(lt), [&]() { return al_fx_sub(bound, int64_t{1}); }, [&]() { return bound; });
    const auto ua = xcl_ub(xcl_rv(st, a));
    if (bound < int64_t{0}) {
      return st;
    } else {
      return xcl_set(
        st,
        a,
        xcl_pv(al_if((ua < int64_t{0}), [&]() { return xcl_max(nb, int64_t{0}); }, [&]() { return xcl_min(ua, xcl_max(nb, int64_t{0})); }))
      );
    }
  }
}

/// Record error msg at instruction i under category key k: a later message of the same instruction and category
/// (from a larger fixpoint state) replaces the earlier one.
[[nodiscard]] AlVal xcl_err_k(auto cx, int64_t i, std::string k, std::string msg) {
  const auto ins = al_get(al_get(cx, "ins"), i);
  const auto key = al_cat(al_str(i), ":", k);
  const auto m = al_cat("+0x", xcl_hex(al_if(al_is_null(ins), [&]() { return al_get(cx, "size"); }, [&]() { return al_at_c<11>(ins); })), al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_cat(" ", al_at_c<6>(ins)); }), ": ", msg);
  if (al_has(al_get(cx, "eset"), key)) {
    return al_put(cx, "eset", al_put(al_get(cx, "eset"), key, m));
  } else {
    return al_put(al_put(cx, "eset", al_put(al_get(cx, "eset"), key, m)), "errs", al_cons(key, al_get(cx, "errs")));
  }
}

/// Record error msg at instruction i (deduplicated by message).
[[nodiscard]] AlVal xcl_err(auto cx, int64_t i, std::string msg) {
  return xcl_err_k(cx, i, msg, msg);
}

/// Record every message of errs at instruction i.
[[nodiscard]] AlVal xcl_errs(auto cx, int64_t i, auto errs) {
  if (al_is_null(errs)) {
    return cx;
  } else {
    return xcl_errs(xcl_err(cx, i, al_head(errs)), i, al_tail(errs));
  }
}

/// Join st into the state of leader j0 with st's verdict count (widening after 64 visits) and queue that key when it
/// changed; a nil st (infeasible edge) is dropped.
[[nodiscard]] AlVal xcl_prop(auto cx, int64_t j0, auto st) {
  if (al_is_null(st)) {
    return cx;
  } else {
    const auto j = al_fx_add(al_fx_mul(j0, int64_t{8}), xcl_rv(st, int64_t{84}));
    const auto sts = al_get(cx, "st");
    const auto old = al_get(sts, j);
    const auto vis = al_fx_add(int64_t{1}, al_map_get_or(al_get(cx, "vis"), j, int64_t{0}));
    const auto cx1 = al_put(cx, "vis", al_put(al_get(cx, "vis"), j, vis));
    if (al_is_null(old)) {
      return al_put(al_put(cx1, "st", al_put(sts, j, st)), "wl", al_cons(j, al_get(cx1, "wl")));
    } else {
      const auto nw = xcl_sjoin(old, st, (vis > int64_t{64}));
      if (xcl_seq(nw, old)) {
        return cx1;
      } else {
        return al_put(al_put(cx1, "st", al_put(sts, j, nw)), "wl", al_cons(j, al_get(cx1, "wl")));
      }
    }
  }
}

/// Check that no branch can enter a verdict sequence after its first instruction.
[[nodiscard]] AlVal xcl_verdict_linear(int64_t lo, int64_t hi, auto leaders) {
  return al_or(
    (lo > hi),
    [&]() -> AlVal {
      return al_and(
        (!(al_has(leaders, lo))),
        [&]() -> AlVal {
          return xcl_verdict_linear(al_fx_add(lo, int64_t{1}), hi, leaders);
        }
      );
    }
  );
}

/// The AArch64 ChaCha verdict must test both tag words from ctx+56. Pin the contiguous six-word sequence
/// (tag pointer load, two tag loads, two XORs, ORR); the only variable encoding is the CBZ target.
[[nodiscard]] AlVal xcl_cc_verdict(auto cx, int64_t i, auto ins, auto st, int64_t key) {
  const auto sig = al_get(cx, "cc-verdict");
  const auto off = al_fx_sub(al_at_c<11>(ins), int64_t{24});
  return al_or(
    al_is_null(sig),
    [&]() -> AlVal {
      return al_and(
        (off >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (key == int64_t{8}),
            [&]() -> AlVal {
              return al_and(
                (al_at_c<9>(ins) == int64_t{10}),
                [&]() -> AlVal {
                  return al_and(
                    (xcl_rv(st, int64_t{15}) == int64_t{3}),
                    [&]() -> AlVal {
                      return al_and(
                        xcl_verdict_linear(al_fx_sub(i, int64_t{5}), i, al_get(cx, "lead")),
                        [&]() -> AlVal {
                          return al_string_eq_at(al_get(cx, "code"), al_fx_add(al_get(cx, "base"), off), sig);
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

/// Check that a conditional branch tests public data, or directly tests a declared OR fold / vptest verdict.
/// Both x86-64 (jz/jnz only) and AArch64 (cbz/cbnz only) require a zero test with no edge bypassing the fold.
[[nodiscard]] AlVal xcl_cond_chk(auto cx, int64_t i, auto ins, auto st, auto prev) {
  const auto fk = al_at_c<1>(al_get(cx, "av"));
  const auto key = al_if((al_at_c<1>(ins) == int64_t{3}), [&]() { return fk; }, [&]() { return al_head(al_at_c<3>(ins)); });
  if (!(xcl_rv(st, key) == int64_t{2})) {
    return al_cons(cx, nullptr);
  } else if ((!al_is_null(prev)) &&
    al_truthy(al_at_c<7>(prev)) &&
    al_truthy(al_member(key, al_at_c<2>(prev))) &&
    (al_at_c<1>(al_get(cx, "pol")) > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      if (al_equal(al_get(cx, "arch"), "aarch64")) {
        return al_and(
          al_member(al_at_c<9>(ins), sexp(int64_t{10}, int64_t{11})),
          [&]() -> AlVal {
            return (!(al_has(al_get(cx, "lead"), i)));
          }
        );
      } else {
        return al_and(
          al_member(al_at_c<9>(ins), sexp(int64_t{5}, int64_t{6})),
          [&]() -> AlVal {
            return (!(al_has(al_get(cx, "lead"), i)));
          }
        );
      }
    }()) &&
    al_truthy(xcl_cc_verdict(cx, i, ins, st, key))) {
    return al_cons(al_put(cx, "vd", al_put(al_get(cx, "vd"), i, true)), true);
  } else {
    return al_cons(xcl_err(cx, i, "conditional branch on secret data"), nullptr);
  }
}

/// Conditional branch at i: count a verdict on this path (failing when one path takes more than the declared number,
/// e.g. a verdict inside an early-exit compare loop), then propagate both refined edges (or check external shim edge).
[[nodiscard]] AlVal xcl_walk_cbr(auto cx, int64_t i, auto ins, auto st, auto prev) {
  const auto r = xcl_cond_chk(cx, i, ins, st, prev);
  const auto cx1 = al_head(r);
  const auto st1 = al_if(al_truthy(al_tail(r)), [&]() { return xcl_set(st, int64_t{84}, al_fx_add(int64_t{1}, xcl_rv(st, int64_t{84}))); }, [&]() { return st; });
  const auto mx = al_at_c<1>(al_get(cx, "pol"));
  const auto tgt = al_at_c<5>(ins);
  if (al_truthy(al_tail(r)) && (xcl_rv(st1, int64_t{84}) > mx)) {
    return xcl_err(
      cx1,
      i,
      al_cat("verdict branch inside a loop or taken more than the declared ", al_str(mx), " time(s) on one path")
    );
  } else {
    const auto st_t = xcl_zref(xcl_refine(st1, ins, true), ins, true);
    const auto st_f = xcl_zref(xcl_refine(st1, ins, false), ins, false);
    const auto cx2 = [&]() -> AlVal {
      if (tgt == int64_t{-2}) {
        if (al_is_null(st_t)) {
          return cx1;
        } else {
          return xcl_ret_ext(cx1, i, st_t);
        }
      } else if (tgt == int64_t{-3}) {
        return cx1;
      } else {
        return xcl_prop(cx1, tgt, st_t);
      }
    }();
    return xcl_prop(cx2, al_fx_add(i, int64_t{1}), st_f);
  }
}

/// Zero/nonzero refinement of a public register on a cbz/cbnz edge (slot 9: 10..13) or x86-64 `test r, r; je/jne`
/// edge (slot 9: 5 je, 6 jne with compare slot `st[83] == -2`): nil when the edge is infeasible.
[[nodiscard]] AlVal xcl_zref(auto st, auto ins, bool taken) {
  const auto cls = al_at_c<9>(ins);
  if (((cls == int64_t{5}) || (cls == int64_t{6})) &&
    (xcl_rv(st, int64_t{81}) >= int64_t{0}) &&
    (xcl_rv(st, int64_t{82}) == int64_t{-1}) &&
    (xcl_rv(st, int64_t{83}) == int64_t{-2})) {
    const auto r = xcl_rv(st, int64_t{81});
    const auto v = xcl_rv(st, r);
    const auto zero = ((cls == int64_t{5}) ? taken : (!taken));
    if (al_truthy(zero) && (xcl_k(v) == int64_t{6})) {
      return nullptr;
    } else if ((!al_truthy(zero)) && (xcl_ub(v) == int64_t{0})) {
      return nullptr;
    } else {
      return st;
    }
  } else if ((cls < int64_t{10}) || (cls > int64_t{13})) {
    return st;
  } else {
    const auto r = al_head(al_at_c<3>(ins));
    const auto v = xcl_rv(st, r);
    const auto zero = (((cls & int64_t{1}) == int64_t{0}) ? taken : (!taken));
    if (al_truthy(zero) && (cls >= int64_t{12})) {
      return st;
    } else if (al_truthy(zero) && (xcl_k(v) == int64_t{6})) {
      return nullptr;
    } else if (al_truthy(zero) && (xcl_k(v) == int64_t{1})) {
      return xcl_set(st, r, xcl_pv(int64_t{0}));
    } else if (al_truthy(zero)) {
      return st;
    } else if (xcl_ub(v) == int64_t{0}) {
      return nullptr;
    } else if (v == int64_t{1}) {
      return xcl_set(st, r, int64_t{6});
    } else {
      return st;
    }
  }
}

/// Register name of key k for diagnostics.
[[nodiscard]] std::string xcl_kname(auto cx, int64_t k) {
  if (al_equal(al_get(cx, "arch"), "aarch64")) {
    if (k >= int64_t{32}) {
      return al_cat("v", al_str(al_fx_sub(k, int64_t{32})));
    } else {
      return al_cat("x", al_str(k));
    }
  } else if (k < int64_t{16}) {
    return al_cat("r", al_str(k));
  } else if (k < int64_t{48}) {
    return al_cat("xmm", al_str(al_fx_sub(k, int64_t{16})));
  } else {
    return al_cat("ymm", al_str(al_fx_sub(k, int64_t{48})), ".hi");
  }
}

/// Secret-holding keys among ks.
[[nodiscard]] AlVal xcl_sec_keys(auto st, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xcl_sec_keys(
      st,
      al_tail(ks),
      al_if((xcl_rv(st, al_head(ks)) == int64_t{2}), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// ECC arithmetic leaves (`pk == 3`) and AArch64 TC helpers (`pk == 7`) must leave GPRs and flags free of secrets.
[[nodiscard]] AlVal xcl_ret_ecc(auto cx, int64_t i, auto st) {
  const auto pk = al_at_c<0>(al_get(cx, "pol"));
  if (pk == int64_t{3}) {
    const auto lim = (al_equal(al_get(cx, "arch"), "aarch64") ? int64_t{31} : int64_t{16});
    const auto ks = xcl_sec_keys(st, xcl_range(int64_t{0}, lim, al_list(int64_t{80})), nullptr);
    if (al_is_null(ks)) {
      return cx;
    } else {
      return xcl_err_k(
        cx,
        i,
        "gpr",
        "missing zeroization: secret left in ECC registers or flags at ret"
      );
    }
  } else if (pk == int64_t{7}) {
    const auto ks = xcl_sec_keys(st, sexp(int64_t{16}, int64_t{17}, int64_t{80}), nullptr);
    if (al_is_null(ks)) {
      return cx;
    } else {
      return xcl_err_k(
        cx,
        i,
        "gpr",
        "missing zeroization: secret left in TC helper scratch registers or flags at ret"
      );
    }
  } else {
    return cx;
  }
}

/// External transfer check (tail-jump `tgt == -2` or `alien_<op>` fallthrough): enforces `xcl-ret` plus zero secrets
/// in ALL GPRs and flags so a shim can never pass a secret scalar into a public-arg entry point or `rt_zc_*`.
[[nodiscard]] AlVal xcl_ret_ext(auto cx, int64_t i, auto st) {
  const auto cx1 = xcl_ret(cx, i, st);
  const auto lim = (al_equal(al_get(cx, "arch"), "aarch64") ? int64_t{31} : int64_t{16});
  const auto ks = xcl_sec_keys(st, xcl_range(int64_t{0}, lim, al_list(int64_t{80})), nullptr);
  if (al_is_null(ks)) {
    return cx1;
  } else {
    return xcl_err_k(
      cx1,
      i,
      "ext-gpr",
      "secret left in GPR or flags across external shim transfer"
    );
  }
}

/// Check stack balance, AArch64 link register taint, and the register and frame wipe requirements at each return.
[[nodiscard]] AlVal xcl_ret(auto cx, int64_t i, auto st) {
  const auto av = al_get(cx, "av");
  const auto sp = xcl_rv(st, al_at_c<0>(av));
  const auto cx0 = al_if((sp == xcl_spv(int64_t{0}, int64_t{0})), [&]() { return cx; }, [&]() { return xcl_err(cx, i, "unbalanced stack pointer at ret"); });
  const auto cx1 = al_if((al_equal(al_get(cx, "arch"), "aarch64") && (xcl_rv(st, int64_t{30}) == int64_t{2})), [&]() { return xcl_err(cx0, i, "secret link register x30 at ret"); }, [&]() { return cx0; });
  const auto cx1_2 = xcl_ret_ecc(cx1, i, st);
  const auto vs = xcl_sec_keys(st, al_append(al_get(cx, "wipe-gprs"), al_at_c<2>(av)), nullptr);
  const auto cx2 = [&]() -> AlVal {
    if (al_is_null(vs)) {
      return cx1_2;
    } else {
      return xcl_err_k(
        cx1_2,
        i,
        "vec",
        al_cat("missing zeroization: secret left in ", al_string_join(xcl_mapl(
          [=](auto k) -> AlVal {
            return xcl_kname(cx, al_narrow<int64_t>(k));
          },
          vs
        ), ","), " at ret")
      );
    }
  }();
  const auto cs = xcl_sec_keys_c(st, al_map_keys(al_at_c<1>(st)), nullptr);
  if (al_is_null(cs)) {
    return cx2;
  } else {
    return xcl_err_k(
      cx2,
      i,
      "stack",
      al_cat("missing zeroization: ", al_str(xav_list_len(cs)), " stack cells hold secret data at ret (", xcl_cell_span(cs), ")")
    );
  }
}

/// Secret frame cells among ks.
[[nodiscard]] AlVal xcl_sec_keys_c(auto st, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xcl_sec_keys_c(
      st,
      al_tail(ks),
      al_if((xcl_cget(st, al_head(ks)) == int64_t{2}), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// "entry_sp-0x..+0x.." span of cells cs.
[[nodiscard]] std::string xcl_cell_span(auto cs) {
  const auto lo = xcl_lmin(cs, al_head(cs));
  const auto hi = al_fx_sub(int64_t{0}, xcl_lmin(
    xcl_mapl(
      [=](auto c) -> AlVal {
        return al_fx_sub(int64_t{0}, c);
      },
      cs
    ),
    al_fx_sub(int64_t{0}, al_head(cs))
  ));
  return al_cat("entry_sp-0x", xcl_hex(al_fx_sub(int64_t{0}, xcl_coff(lo))), " .. entry_sp-0x", xcl_hex(al_fx_sub(int64_t{0}, xcl_coff(hi))));
}

/// Walk from instruction i with state st (prev = previous instruction of this walk).
[[nodiscard]] AlVal xcl_walk(auto cx, int64_t i, auto st, auto prev) {
  if (i >= al_get(cx, "n")) {
    if (al_truthy(xcl_shim_fallthrough_ok_p(cx))) {
      return xcl_ret_ext(cx, i, st);
    } else {
      return xcl_err(cx, i, "execution falls off the end of the leaf");
    }
  } else {
    const auto ins = al_get(al_get(cx, "ins"), i);
    const auto op = al_at_c<1>(ins);
    const auto pk = al_at_c<0>(al_get(cx, "pol"));
    const auto arch = al_get(cx, "arch");
    const auto tc_e = xcl_shim_tc_reg_err(arch, pk, ins);
    const auto th_e = xcl_shim_tc_helper_err(pk, ins);
    const auto cx0 = al_put(cx, "seen", al_put(al_get(cx, "seen"), i, true));
    const auto cx1 = al_if(al_is_null(tc_e), [&]() { return cx0; }, [&]() { return xcl_err(cx0, i, tc_e); });
    const auto cx_2 = al_if(al_is_null(th_e), [&]() { return cx1; }, [&]() { return xcl_err(cx1, i, th_e); });
    if (op == int64_t{7}) {
      return xcl_err(cx_2, i, al_cat("forbidden or unmodeled instruction: ", al_at_c<6>(ins)));
    } else if (op == int64_t{6}) {
      return xcl_ret(cx_2, i, st);
    } else if (op == int64_t{5}) {
      const auto tgt = al_at_c<5>(ins);
      if (tgt == int64_t{-2}) {
        return xcl_ret_ext(cx_2, i, st);
      } else if (tgt == int64_t{-3}) {
        return cx_2;
      } else {
        return xcl_prop(cx_2, tgt, st);
      }
    } else if ((op == int64_t{3}) || (op == int64_t{4})) {
      return xcl_walk_cbr(cx_2, i, ins, st, prev);
    } else {
      const auto r = [&]() -> AlVal {
        if (op == int64_t{18}) {
          return xcl_shim_step_call(st, ins, cx_2);
        } else if (op >= int64_t{19}) {
          return xcl_shim_step_op(st, ins, i, cx_2);
        } else {
          return xcl_step(st, ins, al_get(cx_2, "av"));
        }
      }();
      const auto cm = al_get(cx_2, "catch-map");
      const auto ci = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(cm, i); });
      const auto st_nxt = al_if(((op == int64_t{12}) && (!al_is_null(ci)) && al_is_pair(al_at_c<2>(ins))), [&]() { return xcl_set(al_head(r), al_head(al_at_c<2>(ins)), xcl_global_with_ci(ci)); }, [&]() { return al_head(r); });
      const auto cx1_2 = xcl_errs(cx_2, i, al_tail(r));
      const auto cx2 = al_if((op == int64_t{18}), [&]() { return xcl_shim_prop_catch(cx1_2, i, ins, st_nxt); }, [&]() { return cx1_2; });
      const auto j = al_fx_add(i, int64_t{1});
      if (al_has(al_get(cx2, "lead"), j)) {
        return xcl_prop(cx2, j, st_nxt);
      } else {
        return xcl_walk(cx2, j, st_nxt, ins);
      }
    }
  }
}

/// Run the worklist to a fixpoint (fails closed after `fuel` walks).
[[nodiscard]] AlVal xcl_fix(auto cx, int64_t fuel) {
  const auto wl = al_get(cx, "wl");
  if (al_is_null(wl)) {
    return cx;
  } else if (fuel <= int64_t{0}) {
    return xcl_err(al_put(cx, "wl", nullptr), int64_t{0}, "taint fixpoint did not converge");
  } else {
    const auto cx1 = al_put(cx, "wl", al_tail(wl));
    return xcl_fix(
      xcl_walk(
        cx1,
        al_shr(al_head(wl), int64_t{3}),
        al_get(al_get(cx1, "st"), al_head(wl)),
        nullptr
      ),
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Instruction record constructor.
[[nodiscard]] AlVal xcl_ins(int64_t n, int64_t op, auto dsts, auto srcs, auto mem, int64_t tgt, std::string txt) {
  return std::vector<AlVal>{
    n,
    op,
    dsts,
    srcs,
    mem,
    tgt,
    txt,
    nullptr,
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{0},
  };
}

/// Forbidden / undecodable instruction of length n.
[[nodiscard]] AlVal xcl_bad(int64_t n, std::string txt) {
  return xcl_ins(n, int64_t{7}, nullptr, nullptr, nullptr, int64_t{-1}, txt);
}

/// Public-constant instruction writing keys ds with constant imm (-1 = unknown).
[[nodiscard]] AlVal xcl_pub(int64_t n, auto ds, int64_t imm, std::string txt) {
  return al_vec_set(xcl_ins(n, int64_t{2}, ds, nullptr, nullptr, int64_t{-1}, txt), int64_t{9}, imm);
}

/// Mem operand with width w and direction dir.
[[nodiscard]] AlVal xcl_memw(auto m, int64_t w, int64_t dir) {
  return std::vector<AlVal>{al_at_c<0>(m), al_at_c<1>(m), al_at_c<2>(m), w, dir, al_at_c<5>(m)};
}

/// Decode loop: records (map idx -> ins), offsets (map off -> idx), errors; stops at the first undecodable byte.
[[nodiscard]] AlVal xcl_dec_loop(std::string code, int64_t p, int64_t end, int64_t base, int64_t addr, std::string arch, int64_t i, auto im, auto om, auto errs) {
  if (p >= end) {
    return std::vector<AlVal>{im, om, i, errs};
  } else {
    const auto ins0 = al_if(al_equal(arch, "aarch64"), [&]() { return xcl_a64_dec(code, p, end, al_fx_add(addr, al_fx_sub(p, base))); }, [&]() { return xcl_x86_dec(code, p, end, al_fx_add(addr, al_fx_sub(p, base))); });
    const auto n = al_at_c<0>(ins0);
    const auto off = al_fx_sub(p, base);
    const auto ins = al_vec_set(ins0, int64_t{11}, off);
    const auto e = [&]() -> AlVal {
      if ((n <= int64_t{0}) || (al_fx_add(p, n) > end)) {
        return al_cat("+0x", xcl_hex(off), ": truncated or undecodable instruction bytes");
      } else if (al_at_c<1>(ins) == int64_t{7}) {
        return al_cat("+0x", xcl_hex(off), " ", al_at_c<6>(ins), ": forbidden or unmodeled instruction");
      } else {
        return nullptr;
      }
    }();
    if ((n <= int64_t{0}) || (al_fx_add(p, n) > end)) {
      return std::vector<AlVal>{im, om, i, al_cons(e, errs)};
    } else {
      return xcl_dec_loop(
        code,
        al_fx_add(p, n),
        end,
        base,
        addr,
        arch,
        al_fx_add(i, int64_t{1}),
        al_put(im, i, ins),
        al_put(om, off, i),
        al_if(al_is_null(e), [&]() { return errs; }, [&]() { return al_cons(e, errs); })
      );
    }
  }
}

/// Resolve branch targets (absolute addresses -> instruction indices) and the leader set: (vec im lead errs).
/// For C-ABI shims (`pk >= 4`), also validates exact-allowlisted external branches and direct `call`/`bl` targets.
[[nodiscard]] AlVal xcl_resolve(auto im, auto om, int64_t n, int64_t addr, int64_t i, auto lead, auto errs) {
  return xcl_resolve_ex(
    im,
    om,
    n,
    addr,
    i,
    lead,
    errs,
    "",
    std::vector<AlVal>{int64_t{2}, int64_t{0}},
    nullptr
  );
}

/// Policy- and symbol-aware branch/call resolver.
[[nodiscard]] AlVal xcl_resolve_ex(auto im, auto om, int64_t n, int64_t addr, int64_t i, auto lead, auto errs, std::string arch, auto pol, auto asym) {
  if (i >= n) {
    return std::vector<AlVal>{im, lead, errs};
  } else {
    const auto ins = al_get(im, i);
    const auto op = al_at_c<1>(ins);
    const auto pk = al_at_c<0>(pol);
    const auto br = ((op == int64_t{3}) || (op == int64_t{4}) || (op == int64_t{5}));
    const auto ti = al_if(al_truthy(br), [&]() { return al_get(om, al_fx_sub(al_at_c<5>(ins), addr)); }, [&]() { return nullptr; });
    const auto lead1 = al_if((al_truthy(br) || (op == int64_t{6})), [&]() { return al_put(lead, al_fx_add(i, int64_t{1}), true); }, [&]() { return lead; });
    if ((pk < int64_t{4}) && (op >= int64_t{19})) {
      return xcl_resolve_ex(
        im,
        om,
        n,
        addr,
        al_fx_add(i, int64_t{1}),
        lead1,
        al_cons(al_cat("+0x", xcl_hex(al_at_c<11>(ins)), " ", al_at_c<6>(ins), ": forbidden or unmodeled instruction"), errs),
        arch,
        pol,
        asym
      );
    } else if (op == int64_t{18}) {
      const auto tnm = al_if(al_is_null(asym), [&]() { return nullptr; }, [&]() { return al_get(asym, al_at_c<5>(ins)); });
      const auto ck = al_if((pk >= int64_t{4}), [&]() { return xcl_shim_call_kind(arch, pol, tnm); }, [&]() { return nullptr; });
      if (al_is_null(ck)) {
        return xcl_resolve_ex(
          im,
          om,
          n,
          addr,
          al_fx_add(i, int64_t{1}),
          lead1,
          al_cons(al_cat("+0x", xcl_hex(al_at_c<11>(ins)), " ", al_at_c<6>(ins), al_if((pk < int64_t{4}), [&]() { return " (leaves must not call out): forbidden or unmodeled instruction"; }, [&]() { return al_cat(": unallowlisted call target ", al_if(al_is_null(tnm), [&]() { return al_cat("0x", xcl_hex(al_at_c<5>(ins))); }, [&]() { return tnm; })); })), errs),
          arch,
          pol,
          asym
        );
      } else {
        return xcl_resolve_ex(
          al_put(im, i, al_vec_set(ins, int64_t{10}, ck)),
          om,
          n,
          addr,
          al_fx_add(i, int64_t{1}),
          lead1,
          errs,
          arch,
          pol,
          asym
        );
      }
    } else if (!al_truthy(br)) {
      return xcl_resolve_ex(im, om, n, addr, al_fx_add(i, int64_t{1}), lead1, errs, arch, pol, asym);
    } else if (al_is_null(ti)) {
      const auto tnm = al_if(al_is_null(asym), [&]() { return nullptr; }, [&]() { return al_get(asym, al_at_c<5>(ins)); });
      const auto ek = al_if((pk >= int64_t{4}), [&]() { return xcl_shim_ext_branch_kind(pol, op, tnm); }, [&]() { return int64_t{-1}; });
      if (ek < int64_t{-1}) {
        return xcl_resolve_ex(
          al_put(im, i, al_vec_set(ins, int64_t{5}, ek)),
          om,
          n,
          addr,
          al_fx_add(i, int64_t{1}),
          lead1,
          errs,
          arch,
          pol,
          asym
        );
      } else {
        return xcl_resolve_ex(
          im,
          om,
          n,
          addr,
          al_fx_add(i, int64_t{1}),
          lead1,
          al_cons(al_cat("+0x", xcl_hex(al_at_c<11>(ins)), " ", al_at_c<6>(ins), ": branch target outside the leaf or inside an instruction"), errs),
          arch,
          pol,
          asym
        );
      }
    } else {
      return xcl_resolve_ex(
        al_put(im, i, al_vec_set(ins, int64_t{5}, ti)),
        om,
        n,
        addr,
        al_fx_add(i, int64_t{1}),
        al_put(lead1, ti, true),
        errs,
        arch,
        pol,
        asym
      );
    }
  }
}

/// The x86-64 ECC arithmetic leaves share the stricter register scrub policy and allow no verdict branches.
[[nodiscard]] AlVal xcl_x64_ecc_leaves() {
  return sexp(
    "rt_fe25519_mul_hw",
    "rt_fe25519_sq_hw",
    "rt_fe25519_add_hw",
    "rt_fe25519_sub_hw",
    "rt_p256_mont_mul_hw",
    "rt_p256_mont_sq_hw",
    "rt_p256_add_hw",
    "rt_p256_sub_hw",
    "rt_p256_dbl_hw",
    "rt_p256_madd_hw",
    "rt_fe25519_ed_dbl_hw",
    "rt_fe25519_ed_add_hw",
    "rt_ecc_lookup_hw",
    "rt_p384_mont_mul_hw",
    "rt_p384_mont_sq_hw",
    "rt_p384_add_hw",
    "rt_p384_sub_hw",
    "rt_p384_lookup_hw",
    "rt_mont_mul_hw",
    "rt_mont_sqr_hw",
    "rt_mont_gather_hw",
    "rt_mont_rmodn_hw"
  );
}

/// Policy of a known leaf: (vec kind max-verdicts [strict-cc or GPR wipe list]), or nil for unknown symbols. Kind 0 is a
/// probe (public inputs only), 1 is a context pointer in the first argument, 2 is pointer arguments, and 3 is
/// pointer arguments with the ECC register and flag scrub.
[[nodiscard]] AlVal xcl_policy(std::string arch, std::string name) {
  const auto tbl = [&]() -> AlVal {
    if (al_equal(arch, "aarch64")) {
      return sexp(
        sexp("rt_aead_hw_probe", int64_t{0}, int64_t{0}),
        sexp("rt_sha512_hw_probe", int64_t{0}, int64_t{0}),
        sexp("rt_pqc_hw_probe", int64_t{0}, int64_t{0}),
        sexp(
          "rt_aead_aes128_ecb_hw",
          int64_t{1},
          int64_t{0},
          sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}, int64_t{9})
        ),
        sexp(
          "rt_aead_aes_ecb_hw",
          int64_t{1},
          int64_t{0},
          sexp(
            int64_t{1},
            int64_t{2},
            int64_t{3},
            int64_t{4},
            int64_t{5},
            int64_t{6},
            int64_t{7},
            int64_t{8},
            int64_t{9}
          )
        ),
        sexp(
          "rt_aead_aes128_cbcmac_hw",
          int64_t{1},
          int64_t{0},
          sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}, int64_t{9})
        ),
        sexp(
          "rt_aead_aes128_ctr_hw",
          int64_t{1},
          int64_t{0},
          sexp(
            int64_t{1},
            int64_t{2},
            int64_t{3},
            int64_t{4},
            int64_t{9},
            int64_t{13},
            int64_t{14}
          )
        ),
        sexp("rt_aead_aes128_gcm_hw", int64_t{1}, int64_t{1}),
        sexp("rt_aead_aes256_gcm_hw", int64_t{1}, int64_t{1}),
        sexp("rt_aead_chacha20_avx2", int64_t{1}, int64_t{1}, al_sym("strict-cc")),
        sexp("rt_sha512_blocks_hw", int64_t{2}, int64_t{0}),
        sexp("rt_keccak1x_hw", int64_t{2}, int64_t{0}),
        sexp("rt_sha256_blocks_shani", int64_t{2}, int64_t{0}),
        sexp("rt_sha1_blocks_shani", int64_t{2}, int64_t{0}),
        sexp("rt_ntt_a64", int64_t{2}, int64_t{0}),
        sexp("rt_pqmul_a64", int64_t{2}, int64_t{0})
      );
    } else {
      return sexp(
        sexp("rt_aead_hw_probe", int64_t{0}, int64_t{0}),
        sexp("rt_sha512_hw_probe", int64_t{0}, int64_t{0}),
        sexp("rt_pqc_hw_probe", int64_t{0}, int64_t{0}),
        sexp("rt_aead_aes128_ecb_hw", int64_t{1}, int64_t{0}),
        sexp("rt_aead_aes_ecb_hw", int64_t{1}, int64_t{0}),
        sexp("rt_aead_aes128_cbcmac_hw", int64_t{1}, int64_t{0}),
        sexp("rt_aead_aes128_ctr_hw", int64_t{1}, int64_t{0}),
        sexp("rt_aead_aes128_gcm_hw", int64_t{1}, int64_t{1}),
        sexp("rt_aead_aes256_gcm_hw", int64_t{1}, int64_t{1}),
        sexp("rt_aead_chacha20_avx2", int64_t{1}, int64_t{1}),
        sexp("rt_aead_chacha20_avx512", int64_t{1}, int64_t{1}),
        sexp("rt_aead_aes256_gcm_siv_hw", int64_t{1}, int64_t{1}),
        sexp("rt_argon2_fill_block_avx512", int64_t{2}, int64_t{0}),
        sexp("rt_argon2_fill_block_avx2", int64_t{2}, int64_t{0}),
        sexp("rt_sha512_blocks_hw", int64_t{2}, int64_t{0}),
        sexp("rt_sha512_blocks_avx512", int64_t{2}, int64_t{0}),
        sexp("rt_keccak1x_hw", int64_t{2}, int64_t{0}),
        sexp("rt_keccak1x_avx512", int64_t{2}, int64_t{0}),
        sexp("rt_keccak1x_absorb_avx512", int64_t{2}, int64_t{0}),
        sexp("rt_keccak4x_hw", int64_t{2}, int64_t{0}),
        sexp("rt_ntt_avx2", int64_t{2}, int64_t{4}),
        sexp("rt_pqmul_avx2", int64_t{2}, int64_t{2}),
        sexp("rt_sha256_blocks_shani", int64_t{2}, int64_t{0}),
        sexp("rt_sha1_blocks_shani", int64_t{2}, int64_t{0})
      );
    }
  }();
  if (al_equal(arch, "x86-64") &&
    (al_equal(name, "rt_ecc_hw_probe") || al_equal(name, "rt_modexp_hw_probe"))) {
    return std::vector<AlVal>{int64_t{0}, int64_t{0}};
  } else if (al_equal(arch, "x86-64") && al_truthy(al_member(name, xcl_x64_ecc_leaves()))) {
    return std::vector<AlVal>{int64_t{3}, int64_t{0}};
  } else {
    const auto p = xcl_policy_find(tbl, name);
    if (al_is_null(p)) {
      return xcl_shim_policy(arch, name);
    } else {
      return p;
    }
  }
}

/// Linear lookup in a policy table.
[[nodiscard]] AlVal xcl_policy_find(auto tbl, std::string name) {
  if (al_is_null(tbl)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(tbl)), name)) {
    const auto row = al_tail(al_head(tbl));
    if (al_is_null(al_tail(al_tail(row)))) {
      return std::vector<AlVal>{al_head(row), al_nth(int64_t{1}, row)};
    } else {
      return std::vector<AlVal>{al_head(row), al_nth(int64_t{1}, row), al_nth(int64_t{2}, row)};
    }
  } else {
    return xcl_policy_find(al_tail(tbl), name);
  }
}

/// Every known leaf (and C-ABI crypto shim) name of arch.
[[nodiscard]] AlVal xcl_known_leaves(std::string arch) {
  return xav_append_fast(
    [&]() -> AlVal {
      if (al_equal(arch, "aarch64")) {
        return sexp(
          "rt_aead_hw_probe",
          "rt_sha512_hw_probe",
          "rt_pqc_hw_probe",
          "rt_aead_aes128_ecb_hw",
          "rt_aead_aes_ecb_hw",
          "rt_aead_aes128_cbcmac_hw",
          "rt_aead_aes128_ctr_hw",
          "rt_aead_aes128_gcm_hw",
          "rt_aead_aes256_gcm_hw",
          "rt_aead_chacha20_avx2",
          "rt_sha512_blocks_hw",
          "rt_keccak1x_hw",
          "rt_sha256_blocks_shani",
          "rt_sha1_blocks_shani",
          "rt_ntt_a64",
          "rt_pqmul_a64"
        );
      } else {
        return xav_append_fast(
          sexp(
            "rt_aead_hw_probe",
            "rt_sha512_hw_probe",
            "rt_pqc_hw_probe",
            "rt_aead_aes128_ecb_hw",
            "rt_aead_aes_ecb_hw",
            "rt_aead_aes128_cbcmac_hw",
            "rt_aead_aes128_ctr_hw",
            "rt_aead_aes128_gcm_hw",
            "rt_aead_aes256_gcm_hw",
            "rt_aead_chacha20_avx2",
            "rt_aead_chacha20_avx512",
            "rt_aead_aes256_gcm_siv_hw",
            "rt_argon2_fill_block_avx512",
            "rt_argon2_fill_block_avx2",
            "rt_sha512_blocks_hw",
            "rt_sha512_blocks_avx512",
            "rt_keccak1x_hw",
            "rt_keccak1x_avx512",
            "rt_keccak1x_absorb_avx512",
            "rt_keccak4x_hw",
            "rt_ntt_avx2",
            "rt_pqmul_avx2",
            "rt_sha256_blocks_shani",
            "rt_sha1_blocks_shani",
            "rt_ecc_hw_probe",
            "rt_modexp_hw_probe"
          ),
          xcl_x64_ecc_leaves()
        );
      }
    }(),
    xcl_shim_known_names(arch)
  );
}

/// Arch info (vec sp-key flags-key vector-keys pubm [pol arch]) for policy kind pk.
[[nodiscard]] AlVal xcl_av(std::string arch, int64_t pk) {
  if (al_equal(arch, "aarch64")) {
    return std::vector<AlVal>{
      int64_t{31},
      int64_t{80},
      xcl_range(int64_t{32}, int64_t{64}, nullptr),
      (pk == int64_t{0}),
    };
  } else {
    return std::vector<AlVal>{
      int64_t{4},
      int64_t{80},
      xcl_range(int64_t{16}, int64_t{80}, nullptr),
      (pk == int64_t{0}),
    };
  }
}

/// Policy-carrying variant of `xcl-av` used inside `xcl-audit-ex`.
// local
[[nodiscard]] AlVal xcl_av_pol(std::string arch, auto pol) {
  const auto pk = al_at_c<0>(pol);
  if (al_equal(arch, "aarch64")) {
    return std::vector<AlVal>{
      int64_t{31},
      int64_t{80},
      xcl_range(int64_t{32}, int64_t{64}, nullptr),
      (pk == int64_t{0}),
      pol,
      arch,
    };
  } else {
    return std::vector<AlVal>{
      int64_t{4},
      int64_t{80},
      xcl_range(int64_t{16}, int64_t{80}, nullptr),
      (pk == int64_t{0}),
      pol,
      arch,
    };
  }
}

/// List of (f x) for every x of xs.
[[nodiscard]] AlVal xcl_mapl(auto f, auto xs) {
  return xcl_mapl_loop(f, xs, nullptr);
}

/// Accumulating loop of `xcl-mapl`.
[[nodiscard]] AlVal xcl_mapl_loop(auto f, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xcl_mapl_loop(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Minimum of the integers xs and m.
[[nodiscard]] int64_t xcl_lmin(auto xs, int64_t m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xcl_lmin(al_tail(xs), xcl_min(m, al_head(xs)));
  }
}

/// Print every string of xs indented.
// effects: !io
[[nodiscard]] AlVal xcl_print_all(auto xs) {
  if (al_is_null(xs)) {
    return int64_t{0};
  } else {
    (void)(al_print(al_cat("  ", al_head(xs))));
    return xcl_print_all(al_tail(xs));
  }
}

/// Integers lo..hi-1.
[[nodiscard]] AlVal xcl_range(int64_t lo, int64_t hi, auto acc) {
  if (lo >= hi) {
    return al_reverse(acc);
  } else {
    return xcl_range(al_fx_add(lo, int64_t{1}), hi, al_cons(lo, acc));
  }
}

/// Fail closed on instructions that no path reaches (other than nop padding): they may be inline data.
[[nodiscard]] AlVal xcl_unreached(auto cx, int64_t i, int64_t n, auto acc) {
  if (i < n) {
    return xcl_unreached(
      cx,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_has(al_get(cx, "seen"), i) || (al_at_c<1>(al_get(al_get(cx, "ins"), i)) == int64_t{14})), [&]() { return acc; }, [&]() { return al_cons(i, acc); })
    );
  } else if (al_is_null(acc)) {
    return cx;
  } else {
    return xcl_err(
      cx,
      al_head(al_reverse(acc)),
      al_cat(al_str(xav_list_len(acc)), " unreachable non-padding instruction(s) (possible inline data)")
    );
  }
}

/// Context map from a flat key/value list.
[[nodiscard]] AlVal xcl_cx_new(auto kv, auto m) {
  if (al_is_null(kv)) {
    return m;
  } else {
    return xcl_cx_new(al_tail(al_tail(kv)), al_put(m, al_head(kv), al_head(al_tail(kv))));
  }
}

/// Insert every leader index of `xs` into leader map `m`.
// local
[[nodiscard]] AlVal xcl_add_leaders(auto m, auto xs) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xcl_add_leaders(al_put(m, al_head(xs), true), al_tail(xs));
  }
}

/// Audit the leaf bytes code[p, p + size) at address addr: (vec ok-p errors n-insns n-verdicts).
[[nodiscard]] AlVal xcl_audit(std::string code, int64_t p, int64_t size, int64_t addr, std::string arch, std::string sym, auto pol) {
  return xcl_audit_ex(code, p, size, addr, arch, sym, pol, nullptr, nullptr);
}

/// Symbol- and relocation-aware leaf/shim audit: `asym` maps address -> ELF symbol name, `relas` carries `.rela.text`.
[[nodiscard]] AlVal xcl_audit_ex(std::string code, int64_t p, int64_t size, int64_t addr, std::string arch, std::string sym, auto pol, auto asym, auto relas) {
  const auto d = xcl_dec_loop(
    code,
    p,
    al_fx_add(p, size),
    p,
    addr,
    arch,
    int64_t{0},
    AlMap{},
    AlMap{},
    nullptr
  );
  const auto n = al_at_c<2>(d);
  const auto pk = al_at_c<0>(pol);
  const auto r = xcl_resolve_ex(
    al_at_c<0>(d),
    al_at_c<1>(d),
    n,
    addr,
    int64_t{0},
    al_put(AlMap{}, int64_t{0}, true),
    al_at_c<3>(d),
    arch,
    pol,
    asym
  );
  const auto rc = xcl_shim_check_relas(relas, al_at_c<0>(r), al_at_c<1>(d), n, addr, size, arch, pk, asym);
  const auto r_errs = xav_append_fast(al_at_c<2>(rc), al_at_c<2>(r));
  const auto lead = xcl_add_leaders(al_at_c<1>(r), al_at_c<1>(rc));
  const auto av = xcl_av_pol(arch, pol);
  const auto ctxk = (al_equal(arch, "aarch64") ? int64_t{0} : int64_t{7});
  const auto init_regs = [&]() -> AlVal {
    if (pk == int64_t{1}) {
      return al_list(al_cons(ctxk, int64_t{3}));
    } else if (pk == int64_t{7}) {
      return al_list(al_cons(int64_t{28}, int64_t{11}), al_cons(int64_t{9}, int64_t{35}));
    } else if (al_equal(arch, "x86-64") &&
      (al_equal(sym, "rt_p256_madd_hw") ||
        al_equal(sym, "rt_fe25519_ed_add_hw") ||
        al_equal(sym, "rt_mont_gather_hw") ||
        al_equal(sym, "rt_p384_lookup_hw"))) {
      return al_list(al_cons(int64_t{2}, int64_t{2}));
    } else if (al_equal(arch, "x86-64") && al_equal(sym, "rt_ecc_lookup_hw")) {
      return al_list(al_cons(int64_t{8}, int64_t{2}));
    } else {
      return nullptr;
    }
  }();
  const auto st0 = xcl_init_st(al_at_c<0>(av), init_regs);
  const auto extra = al_if(((pk < int64_t{4}) && (al_len(pol) > int64_t{2})), [&]() { return al_at_c<2>(pol); }, [&]() { return nullptr; });
  const auto strict_cc = al_eq(extra, al_sym("strict-cc"));
  const auto cc_sig = al_if(al_truthy(strict_cc), [&]() { return xcl_unhex("ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa", int64_t{0}, nullptr); }, [&]() { return nullptr; });
  const auto cx0 = xcl_cx_new(
    al_list(
      "cc-verdict",
      cc_sig,
      "wipe-gprs",
      al_if(al_truthy(strict_cc), [&]() { return nullptr; }, [&]() { return extra; }),
      "code",
      code,
      "base",
      p,
      "addr",
      addr,
      "asym",
      asym,
      "catch-map",
      al_at_c<0>(rc),
      "ins",
      al_at_c<0>(r),
      "n",
      n,
      "lead",
      lead,
      "st",
      al_put(AlMap{}, int64_t{0}, st0),
      "vis",
      AlMap{},
      "wl",
      al_list(int64_t{0}),
      "errs",
      nullptr,
      "eset",
      AlMap{},
      "vd",
      AlMap{},
      "seen",
      AlMap{},
      "pol",
      pol,
      "av",
      av,
      "arch",
      arch,
      "sym",
      sym,
      "size",
      size
    ),
    AlMap{}
  );
  const auto cx = al_if(((n == int64_t{0}) || (!al_is_null(r_errs))), [&]() { return cx0; }, [&]() { return xcl_fix(cx0, int64_t{400000}); });
  const auto cx_2 = al_if(((n == int64_t{0}) || (!al_is_null(r_errs))), [&]() { return cx; }, [&]() { return xcl_unreached(cx, int64_t{0}, n, nullptr); });
  const auto nv = xav_list_len(al_map_keys(al_get(cx_2, "vd")));
  const auto errs = xcl_mapl(
    [=](auto e) -> AlVal {
      return al_cat(sym, e);
    },
    xav_append_fast(
      al_reverse(r_errs),
      xcl_mapl(
        [=](auto k) -> AlVal {
          return al_get(al_get(cx_2, "eset"), k);
        },
        al_reverse(al_get(cx_2, "errs"))
      )
    )
  );
  const auto errs2 = [&]() -> AlVal {
    if (n == int64_t{0}) {
      return al_cons(al_cat(sym, ": empty leaf"), errs);
    } else if (nv > al_at_c<1>(pol)) {
      return al_cons(al_cat(sym, ": ", al_str(nv), " verdict branches exceed the declared ", al_str(al_at_c<1>(pol))), errs);
    } else {
      return errs;
    }
  }();
  return std::vector<AlVal>{al_is_null(errs2), errs2, n, nv};
}

/// Signed 8-bit and 32-bit immediates at byte q.
[[nodiscard]] int64_t xcl_s8(std::string code, int64_t q) {
  const auto b = al_at(code, q);
  if (b >= int64_t{128}) {
    return al_fx_sub(b, int64_t{256});
  } else {
    return b;
  }
}

[[nodiscard]] int64_t xcl_s32(std::string code, int64_t q) {
  const auto u = al_bytes_u32_at(code, q);
  if (u >= int64_t{2147483648LL}) {
    return al_fx_sub(u, int64_t{4294967296LL});
  } else {
    return u;
  }
}

/// ModRM displacement tail: (vec nbytes mod reg rmreg mem) with mem (vec base index disp 0 0 scale).
[[nodiscard]] AlVal xcl_disp(std::string code, int64_t p, int64_t end, int64_t md, int64_t rg, int64_t base, int64_t idx, int64_t sc, int64_t nb) {
  if (md == int64_t{0}) {
    return std::vector<AlVal>{
      nb,
      md,
      rg,
      int64_t{-1},
      std::vector<AlVal>{base, idx, int64_t{0}, int64_t{0}, int64_t{0}, sc},
    };
  } else if (md == int64_t{1}) {
    if (p >= end) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_fx_add(nb, int64_t{1}),
        md,
        rg,
        int64_t{-1},
        std::vector<AlVal>{base, idx, xcl_s8(code, p), int64_t{0}, int64_t{0}, sc},
      };
    }
  } else {
    if (al_fx_add(p, int64_t{4}) > end) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_fx_add(nb, int64_t{4}),
        md,
        rg,
        int64_t{-1},
        std::vector<AlVal>{base, idx, xcl_s32(code, p), int64_t{0}, int64_t{0}, sc},
      };
    }
  }
}

/// SIB byte at p.
[[nodiscard]] AlVal xcl_sib(std::string code, int64_t p, int64_t end, int64_t md, int64_t rg, int64_t bx, int64_t xx) {
  if (p >= end) {
    return nullptr;
  } else {
    const auto s = al_at(code, p);
    const auto sc = al_shl(int64_t{1}, al_shr(s, int64_t{6}));
    const auto ix = ((al_shr(s, int64_t{3}) & int64_t{7}) | xx);
    const auto bs = (s & int64_t{7});
    const auto idx = al_if((ix == int64_t{4}), [&]() { return int64_t{-1}; }, [&]() { return ix; });
    if ((md == int64_t{0}) && (bs == int64_t{5})) {
      if (al_fx_add(p, int64_t{5}) > end) {
        return nullptr;
      } else {
        return std::vector<AlVal>{
          int64_t{6},
          int64_t{0},
          rg,
          int64_t{-1},
          std::vector<AlVal>{
            int64_t{-1},
            idx,
            xcl_s32(code, al_fx_add(p, int64_t{1})),
            int64_t{0},
            int64_t{0},
            sc,
          },
        };
      }
    } else {
      return xcl_disp(code, al_fx_add(p, int64_t{1}), end, md, rg, (bs | bx), idx, sc, int64_t{2});
    }
  }
}

/// ModRM (+ SIB + displacement) at q under REX bits rex: (vec nbytes mod reg rmreg mem), nil when truncated.
[[nodiscard]] AlVal xcl_modrm(std::string code, int64_t q, int64_t end, int64_t rex) {
  if (q >= end) {
    return nullptr;
  } else {
    const auto m = al_at(code, q);
    const auto md = al_shr(m, int64_t{6});
    const auto rg = ((al_shr(m, int64_t{3}) & int64_t{7}) | (((rex & int64_t{4}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
    const auto rm = (m & int64_t{7});
    const auto bx = (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8});
    const auto xx = (((rex & int64_t{2}) == int64_t{0}) ? int64_t{0} : int64_t{8});
    if (md == int64_t{3}) {
      return std::vector<AlVal>{int64_t{1}, int64_t{3}, rg, (rm | bx), nullptr};
    } else if (rm == int64_t{4}) {
      return xcl_sib(code, al_fx_add(q, int64_t{1}), end, md, rg, bx, xx);
    } else if ((md == int64_t{0}) && (rm == int64_t{5})) {
      if (al_fx_add(q, int64_t{5}) > end) {
        return nullptr;
      } else {
        return std::vector<AlVal>{
          int64_t{5},
          int64_t{0},
          rg,
          int64_t{-1},
          std::vector<AlVal>{
            int64_t{-2},
            int64_t{-1},
            xcl_s32(code, al_fx_add(q, int64_t{1})),
            int64_t{0},
            int64_t{0},
            int64_t{1},
          },
        };
      }
    } else {
      return xcl_disp(
        code,
        al_fx_add(q, int64_t{1}),
        end,
        md,
        rg,
        (rm | bx),
        int64_t{-1},
        int64_t{1},
        int64_t{1}
      );
    }
  }
}

/// Byte register key: without any REX prefix, 4..7 name ah..bh (parts of rax..rbx).
[[nodiscard]] int64_t xcl_b8(int64_t r, int64_t rex) {
  if ((rex == int64_t{0}) && (r >= int64_t{4}) && (r < int64_t{8})) {
    return al_fx_sub(r, int64_t{4});
  } else {
    return r;
  }
}

/// GPR operand width from prefixes.
[[nodiscard]] int64_t xcl_ow(int64_t pf, int64_t rex) {
  if (!((rex & int64_t{8}) == int64_t{0})) {
    return int64_t{8};
  } else if (!((pf & int64_t{1}) == int64_t{0})) {
    return int64_t{2};
  } else {
    return int64_t{4};
  }
}

/// Instruction over ModRM operand E (register keys ekl in register form): E is read when er and written when ew,
/// plus destination keys ds and source keys ss.
[[nodiscard]] AlVal xcl_eop(int64_t n, int64_t op, auto mr, auto ekl, int64_t w, auto er, auto ew, auto ds, auto ss, std::string txt) {
  if (al_at_c<1>(mr) == int64_t{3}) {
    return xcl_ins(
      n,
      op,
      al_if(al_truthy(ew), [&]() { return xav_append_fast(ekl, ds); }, [&]() { return ds; }),
      al_if(al_truthy(er), [&]() { return xav_append_fast(ekl, ss); }, [&]() { return ss; }),
      nullptr,
      int64_t{-1},
      txt
    );
  } else {
    return xcl_ins(
      n,
      op,
      ds,
      ss,
      xcl_memw(
        al_at_c<4>(mr),
        w,
        [&]() -> AlVal {
          if (al_truthy(er) && al_truthy(ew)) {
            return int64_t{3};
          } else if (al_truthy(ew)) {
            return int64_t{2};
          } else {
            return int64_t{1};
          }
        }()
      ),
      int64_t{-1},
      txt
    );
  }
}

/// Base and index register keys of mem (pc-relative and absent ones dropped).
[[nodiscard]] AlVal xcl_mregs(auto m) {
  return xav_append_fast(
    al_if((al_at_c<0>(m) >= int64_t{0}), [&]() { return al_list(al_at_c<0>(m)); }, [&]() { return nullptr; }),
    al_if((al_at_c<1>(m) >= int64_t{0}), [&]() { return al_list(al_at_c<1>(m)); }, [&]() { return nullptr; })
  );
}

/// Mark ins as a verdict-capable OR fold / vptest.
[[nodiscard]] AlVal xcl_vd(auto ins) {
  return al_vec_set(ins, int64_t{7}, true);
}

/// Condition class of x86 condition code cc for compare refinement (1..4) and verdict zero-test (5=jz, 6=jnz).
[[nodiscard]] int64_t xcl_x86_cls(int64_t cc) {
  if (cc == int64_t{2}) {
    return int64_t{1};
  } else if (cc == int64_t{3}) {
    return int64_t{2};
  } else if (cc == int64_t{6}) {
    return int64_t{3};
  } else if (cc == int64_t{7}) {
    return int64_t{4};
  } else if (cc == int64_t{4}) {
    return int64_t{5};
  } else if (cc == int64_t{5}) {
    return int64_t{6};
  } else {
    return int64_t{0};
  }
}

/// Conditional branch record.
[[nodiscard]] AlVal xcl_jcc(int64_t n, int64_t tgt, int64_t cls, std::string txt) {
  return al_vec_set(xcl_ins(n, int64_t{3}, nullptr, al_list(int64_t{80}), nullptr, tgt, txt), int64_t{9}, cls);
}

/// Prefix scanner: pf bits 1 = 66, 2 = F2, 4 = F3, 8 = GS (0x65), 16 = LOCK (0xF0); rex = 256 | REX byte.
[[nodiscard]] AlVal xcl_x86_pfx(std::string code, int64_t p0, int64_t q, int64_t end, int64_t addr, int64_t pf, int64_t rex) {
  if ((q >= end) || (al_fx_sub(q, p0) > int64_t{14})) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto b = al_at(code, q);
    if (b == int64_t{102}) {
      return xcl_x86_pfx(
        code,
        p0,
        al_fx_add(q, int64_t{1}),
        end,
        addr,
        (pf | int64_t{1}),
        int64_t{0}
      );
    } else if (b == int64_t{242}) {
      return xcl_x86_pfx(
        code,
        p0,
        al_fx_add(q, int64_t{1}),
        end,
        addr,
        (pf | int64_t{2}),
        int64_t{0}
      );
    } else if (b == int64_t{243}) {
      return xcl_x86_pfx(
        code,
        p0,
        al_fx_add(q, int64_t{1}),
        end,
        addr,
        (pf | int64_t{4}),
        int64_t{0}
      );
    } else if (b == int64_t{101}) {
      return xcl_x86_pfx(
        code,
        p0,
        al_fx_add(q, int64_t{1}),
        end,
        addr,
        (pf | int64_t{8}),
        int64_t{0}
      );
    } else if (b == int64_t{240}) {
      return xcl_x86_pfx(
        code,
        p0,
        al_fx_add(q, int64_t{1}),
        end,
        addr,
        (pf | int64_t{16}),
        int64_t{0}
      );
    } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
      return xcl_x86_pfx(code, p0, al_fx_add(q, int64_t{1}), end, addr, pf, (int64_t{256} | b));
    } else if (!((pf & int64_t{8}) == int64_t{0})) {
      return xcl_x86_gs_dec(code, p0, q, end, pf, rex, b);
    } else if (!((pf & int64_t{16}) == int64_t{0})) {
      return xcl_x86_lock_dec(code, p0, q, end, pf, rex);
    } else if ((b == int64_t{196}) || (b == int64_t{197})) {
      if ((!(pf == int64_t{0})) || (!(rex == int64_t{0}))) {
        return xcl_bad(int64_t{1}, "prefixed VEX");
      } else {
        return xcl_x86_vex(code, p0, q, end);
      }
    } else if (b == int64_t{98}) {
      if ((!(pf == int64_t{0})) || (!(rex == int64_t{0}))) {
        return xcl_bad(int64_t{1}, "prefixed EVEX");
      } else {
        return xcl_x86_evex(code, p0, q, end);
      }
    } else if (b == int64_t{15}) {
      return xcl_x86_0f(code, p0, al_fx_add(q, int64_t{1}), end, addr, pf, rex);
    } else {
      return xcl_x86_1b(code, p0, q, end, addr, pf, rex, b);
    }
  }
}

/// Decode one x86-64 instruction at p (virtual address addr).
[[nodiscard]] AlVal xcl_x86_dec(std::string code, int64_t p, int64_t end, int64_t addr) {
  return xcl_x86_pfx(code, p, p, end, addr, int64_t{0}, int64_t{0});
}

/// Integer ALU source keys: adc / sbb (k = 2, 3) also read the flags.
[[nodiscard]] AlVal xcl_alu_ss(int64_t k, auto ss) {
  if ((k == int64_t{2}) || (k == int64_t{3})) {
    return al_cons(int64_t{80}, ss);
  } else {
    return ss;
  }
}

/// Mnemonic of ALU group index k.
[[nodiscard]] std::string xcl_alu_name(int64_t k) {
  return al_nth(k, sexp("add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"));
}

/// ALU opcodes 00..3D (forms E,G / G,E / AL|eAX,imm).
[[nodiscard]] AlVal xcl_x86_alu(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto k = al_shr(b, int64_t{3});
  const auto form = (b & int64_t{7});
  const auto byte = ((form & int64_t{1}) == int64_t{0});
  const auto nm = xcl_alu_name(k);
  if (form >= int64_t{4}) {
    const auto isz = [&]() -> AlVal {
      if (al_truthy(byte)) {
        return int64_t{1};
      } else if (xcl_ow(pf, rex) == int64_t{2}) {
        return int64_t{2};
      } else {
        return int64_t{4};
      }
    }();
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, isz));
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (k == int64_t{7}) {
      return xcl_ins(
        n,
        int64_t{0},
        al_list(int64_t{80}),
        al_list(int64_t{0}),
        nullptr,
        int64_t{-1},
        nm
      );
    } else {
      return xcl_ins(
        n,
        int64_t{0},
        al_list(int64_t{0}, int64_t{80}),
        xcl_alu_ss(k, al_list(int64_t{0})),
        nullptr,
        int64_t{-1},
        nm
      );
    }
  } else {
    const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
    if (al_is_null(mr)) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_at_c<0>(mr)));
      const auto w = al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); });
      const auto gk = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<2>(mr), rex); }, [&]() { return al_at_c<2>(mr); });
      const auto ek = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); });
      const auto edst = (form < int64_t{2});
      const auto r3 = (al_at_c<1>(mr) == int64_t{3});
      if (al_truthy(r3) &&
        ((k == int64_t{5}) || (k == int64_t{6})) &&
        (gk == ek) &&
        (w >= int64_t{4})) {
        return xcl_pub(n, al_list(ek, int64_t{80}), int64_t{0}, nm);
      } else if (al_truthy(r3) && (k == int64_t{0}) && (w == int64_t{8})) {
        return xcl_ins(
          n,
          int64_t{15},
          al_list(al_if(al_truthy(edst), [&]() { return ek; }, [&]() { return gk; }), int64_t{80}),
          al_list(ek, gk),
          nullptr,
          int64_t{-1},
          nm
        );
      } else if (k == int64_t{7}) {
        const auto ins = xcl_eop(
          n,
          int64_t{0},
          mr,
          al_list(ek),
          w,
          true,
          nullptr,
          al_list(int64_t{80}),
          al_list(gk),
          nm
        );
        if (al_truthy(r3) && (w == int64_t{8})) {
          return al_vec_set(ins, int64_t{10}, std::vector<AlVal>{
            al_if(al_truthy(edst), [&]() { return ek; }, [&]() { return gk; }),
            al_if(al_truthy(edst), [&]() { return gk; }, [&]() { return ek; }),
            int64_t{0},
          });
        } else {
          return ins;
        }
      } else {
        const auto ins = [&]() -> AlVal {
          if (al_truthy(edst)) {
            return xcl_eop(
              n,
              int64_t{0},
              mr,
              al_list(ek),
              w,
              true,
              true,
              al_list(int64_t{80}),
              xcl_alu_ss(k, al_list(gk)),
              nm
            );
          } else {
            return xcl_eop(
              n,
              int64_t{0},
              mr,
              al_list(ek),
              w,
              true,
              nullptr,
              al_list(gk, int64_t{80}),
              xcl_alu_ss(k, al_list(gk)),
              nm
            );
          }
        }();
        if (al_truthy(r3) && (k == int64_t{1}) && (w == int64_t{8}) && (!(gk == ek))) {
          return xcl_vd(ins);
        } else {
          return ins;
        }
      }
    }
  }
}

/// Group 1 (80, 81, 83): ALU E, imm; add/sub of a register is an add-immediate (tracks stack offsets and bounds).
[[nodiscard]] AlVal xcl_x86_grp1(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr) || (b == int64_t{130})) {
    return xcl_bad(int64_t{0}, "truncated or invalid group 1");
  } else {
    const auto byte = (b == int64_t{128});
    const auto isz = [&]() -> AlVal {
      if (b == int64_t{129}) {
        if (xcl_ow(pf, rex) == int64_t{2}) {
          return int64_t{2};
        } else {
          return int64_t{4};
        }
      } else {
        return int64_t{1};
      }
    }();
    const auto ip = al_fx_add(al_fx_add(q, int64_t{1}), al_at_c<0>(mr));
    const auto n = al_fx_add(al_fx_sub(ip, p0), isz);
    const auto imm = [&]() -> AlVal {
      if (al_fx_add(ip, isz) > end) {
        return int64_t{0};
      } else if (isz == int64_t{4}) {
        return xcl_s32(code, ip);
      } else if (isz == int64_t{1}) {
        return xcl_s8(code, ip);
      } else {
        const auto u = bytes_u16_at(code, ip);
        if (u >= int64_t{32768}) {
          return al_fx_sub(u, int64_t{65536});
        } else {
          return u;
        }
      }
    }();
    const auto k = (al_at_c<2>(mr) & int64_t{7});
    const auto w = al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); });
    const auto r3 = (al_at_c<1>(mr) == int64_t{3});
    const auto ek = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); });
    const auto nm = xcl_alu_name(k);
    if (al_fx_add(ip, isz) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (k == int64_t{7}) {
      const auto ins = xcl_eop(
        n,
        int64_t{0},
        mr,
        al_list(ek),
        w,
        true,
        nullptr,
        al_list(int64_t{80}),
        nullptr,
        nm
      );
      if (al_truthy(r3) && (w == int64_t{8}) && (imm >= int64_t{0})) {
        return al_vec_set(ins, int64_t{10}, std::vector<AlVal>{ek, int64_t{-1}, imm});
      } else {
        return ins;
      }
    } else if (al_truthy(r3) && (w == int64_t{8}) && ((k == int64_t{0}) || (k == int64_t{5}))) {
      return al_vec_set(xcl_ins(n, int64_t{11}, al_list(ek, int64_t{80}), al_list(ek), nullptr, int64_t{-1}, nm), int64_t{9}, al_if((k == int64_t{5}), [&]() { return al_fx_sub(int64_t{0}, imm); }, [&]() { return imm; }));
    } else {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        al_list(ek),
        w,
        true,
        true,
        al_list(int64_t{80}),
        xcl_alu_ss(k, nullptr),
        nm
      );
    }
  }
}

/// Shift group 2 (C0, C1, D0..D3): E <- shift(E) (D2/D3 count in cl); flags are read because a zero count keeps them.
[[nodiscard]] AlVal xcl_x86_grp2(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto byte = ((b == int64_t{192}) || (b == int64_t{208}) || (b == int64_t{210}));
    const auto isz = ((b < int64_t{194}) ? int64_t{1} : int64_t{0});
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_fx_add(al_at_c<0>(mr), isz)));
    const auto ek = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); });
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      const auto ins = xcl_eop(
        n,
        ((b >= int64_t{210}) ? int64_t{17} : int64_t{0}),
        mr,
        al_list(ek),
        al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); }),
        true,
        true,
        al_list(int64_t{80}),
        al_if((b >= int64_t{210}), [&]() { return al_list(int64_t{1}, int64_t{80}); }, [&]() { return al_list(int64_t{80}); }),
        "shift"
      );
      if (b >= int64_t{210}) {
        return al_vec_set(ins, int64_t{9}, int64_t{1});
      } else {
        return ins;
      }
    }
  }
}

/// Group 3 (F6, F7): test imm / not / neg / mul / imul; div and idiv are forbidden (variable latency).
[[nodiscard]] AlVal xcl_x86_grp3(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto byte = (b == int64_t{246});
    const auto k = (al_at_c<2>(mr) & int64_t{7});
    const auto isz = [&]() -> AlVal {
      if (k < int64_t{2}) {
        if (al_truthy(byte)) {
          return int64_t{1};
        } else if (xcl_ow(pf, rex) == int64_t{2}) {
          return int64_t{2};
        } else {
          return int64_t{4};
        }
      } else {
        return int64_t{0};
      }
    }();
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_fx_add(al_at_c<0>(mr), isz)));
    const auto w = al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); });
    const auto ek = al_list(al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); }));
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (k < int64_t{2}) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, nullptr, al_list(int64_t{80}), nullptr, "test");
    } else if (k == int64_t{2}) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, true, nullptr, nullptr, "not");
    } else if (k == int64_t{3}) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, true, al_list(int64_t{80}), nullptr, "neg");
    } else if (k < int64_t{6}) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        ek,
        w,
        true,
        nullptr,
        al_if(al_truthy(byte), [&]() { return al_list(int64_t{0}, int64_t{80}); }, [&]() { return al_list(int64_t{0}, int64_t{2}, int64_t{80}); }),
        al_if((w == int64_t{2}), [&]() { return al_list(int64_t{0}, int64_t{2}); }, [&]() { return al_list(int64_t{0}); }),
        "mul"
      );
    } else {
      return xcl_bad(
        n,
        ((k == int64_t{6}) ? al_str("div (variable-latency divide)") : al_str("idiv (variable-latency divide)"))
      );
    }
  }
}

/// Groups 4/5 (FE, FF): inc / dec / push; call and jmp through registers or memory are forbidden.
[[nodiscard]] AlVal xcl_x86_grp5(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto k = (al_at_c<2>(mr) & int64_t{7});
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_at_c<0>(mr)));
    const auto byte = (b == int64_t{254});
    const auto ek = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); });
    if (k < int64_t{2}) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        al_list(ek),
        al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); }),
        true,
        true,
        al_list(int64_t{80}),
        al_list(int64_t{80}),
        ((k == int64_t{0}) ? al_str("inc") : al_str("dec"))
      );
    } else if ((k == int64_t{6}) && (!al_truthy(byte)) && (al_at_c<1>(mr) == int64_t{3})) {
      if (xcl_ow(pf, rex) == int64_t{2}) {
        return xcl_bad(n, "16-bit push");
      } else {
        return xcl_ins(n, int64_t{8}, nullptr, al_list(ek), nullptr, int64_t{-1}, "push");
      }
    } else {
      return xcl_bad(n, "indirect call/jmp or unmodeled group 5");
    }
  }
}

/// MOV / LEA / TEST forms with a ModRM operand (84, 85, 88..8B, 8D, C6, C7).
[[nodiscard]] AlVal xcl_x86_movs(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto byte = ((b == int64_t{132}) || (b == int64_t{136}) || (b == int64_t{138}) || (b == int64_t{198}));
    const auto w = al_if(al_truthy(byte), [&]() { return int64_t{1}; }, [&]() { return xcl_ow(pf, rex); });
    const auto gk = al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<2>(mr), rex); }, [&]() { return al_at_c<2>(mr); });
    const auto ek = al_list(al_if(al_truthy(byte), [&]() { return xcl_b8(al_at_c<3>(mr), rex); }, [&]() { return al_at_c<3>(mr); }));
    const auto isz = [&]() -> AlVal {
      if (b == int64_t{198}) {
        return int64_t{1};
      } else if (b == int64_t{199}) {
        if (xcl_ow(pf, rex) == int64_t{2}) {
          return int64_t{2};
        } else {
          return int64_t{4};
        }
      } else {
        return int64_t{0};
      }
    }();
    const auto ip = al_fx_add(al_fx_add(q, int64_t{1}), al_at_c<0>(mr));
    const auto n = al_fx_add(al_fx_sub(ip, p0), isz);
    if (al_fx_add(ip, isz) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (b < int64_t{134}) {
      const auto ins = xcl_eop(
        n,
        int64_t{0},
        mr,
        ek,
        w,
        true,
        nullptr,
        al_list(int64_t{80}),
        al_list(gk),
        "test"
      );
      if ((al_at_c<1>(mr) == int64_t{3}) && (w == int64_t{8}) && (gk == al_head(ek))) {
        return al_vec_set(ins, int64_t{10}, std::vector<AlVal>{gk, int64_t{-1}, int64_t{-2}});
      } else {
        return ins;
      }
    } else if ((b < int64_t{138}) && (w < int64_t{4})) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, true, nullptr, al_list(gk), "mov");
    } else if ((b < int64_t{138}) && (w == int64_t{8})) {
      return xcl_eop(n, int64_t{1}, mr, ek, w, nullptr, true, nullptr, al_list(gk), "mov");
    } else if (b < int64_t{138}) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, nullptr, true, nullptr, al_list(gk), "mov");
    } else if ((b < int64_t{140}) && (w < int64_t{4})) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, nullptr, al_list(gk), al_list(gk), "mov");
    } else if ((b < int64_t{140}) && (w == int64_t{8})) {
      return xcl_eop(n, int64_t{1}, mr, ek, w, true, nullptr, al_list(gk), nullptr, "mov");
    } else if (b < int64_t{140}) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, nullptr, al_list(gk), nullptr, "mov");
    } else if (b == int64_t{141}) {
      if (al_at_c<1>(mr) == int64_t{3}) {
        return xcl_bad(n, "lea with a register operand");
      } else if ((w == int64_t{8}) || (al_at_c<0>(al_at_c<4>(mr)) == int64_t{-2})) {
        return xcl_ins(
          n,
          int64_t{12},
          al_list(gk),
          al_if((w == int64_t{2}), [&]() { return al_list(gk); }, [&]() { return nullptr; }),
          xcl_memw(al_at_c<4>(mr), int64_t{0}, int64_t{0}),
          int64_t{-1},
          "lea"
        );
      } else if (w == int64_t{2}) {
        return xcl_ins(
          n,
          int64_t{0},
          al_list(gk),
          al_cons(gk, xcl_mregs(al_at_c<4>(mr))),
          nullptr,
          int64_t{-1},
          "lea"
        );
      } else {
        return xcl_ins(
          n,
          int64_t{0},
          al_list(gk),
          xcl_mregs(al_at_c<4>(mr)),
          nullptr,
          int64_t{-1},
          "lea"
        );
      }
    } else if (!((al_at_c<2>(mr) & int64_t{7}) == int64_t{0})) {
      return xcl_bad(n, "unmodeled C6/C7");
    } else if ((al_at_c<1>(mr) == int64_t{3}) && (w < int64_t{4})) {
      return xcl_ins(n, int64_t{0}, ek, ek, nullptr, int64_t{-1}, "mov");
    } else if (al_at_c<1>(mr) == int64_t{3}) {
      return xcl_pub(n, ek, xcl_s32(code, ip), "mov");
    } else {
      return al_vec_set(xcl_eop(n, int64_t{2}, mr, ek, w, nullptr, true, nullptr, nullptr, "mov"), int64_t{9}, [&]() -> AlVal {
        if (isz == int64_t{1}) {
          return al_at(code, ip);
        } else if (isz == int64_t{2}) {
          return bytes_u16_at(code, ip);
        } else if (w == int64_t{4}) {
          return al_bytes_u32_at(code, ip);
        } else {
          return xcl_s32(code, ip);
        }
      }());
    }
  }
}

/// One-byte opcode map.
[[nodiscard]] AlVal xcl_x86_1b(std::string code, int64_t p0, int64_t q, int64_t end, int64_t addr, int64_t pf, int64_t rex, int64_t b) {
  const auto bx = (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8});
  const auto n1 = al_fx_add(al_fx_sub(q, p0), int64_t{1});
  if ((b < int64_t{64}) && ((b & int64_t{7}) < int64_t{6})) {
    return xcl_x86_alu(code, p0, q, end, pf, rex, b);
  } else if ((b >= int64_t{80}) && (b < int64_t{88})) {
    if (xcl_ow(pf, rex) == int64_t{2}) {
      return xcl_bad(n1, "16-bit push");
    } else {
      return xcl_ins(
        n1,
        int64_t{8},
        nullptr,
        al_list((al_fx_sub(b, int64_t{80}) | bx)),
        nullptr,
        int64_t{-1},
        "push"
      );
    }
  } else if ((b >= int64_t{88}) && (b < int64_t{96})) {
    if (xcl_ow(pf, rex) == int64_t{2}) {
      return xcl_bad(n1, "16-bit pop");
    } else {
      return xcl_ins(
        n1,
        int64_t{9},
        al_list((al_fx_sub(b, int64_t{88}) | bx)),
        nullptr,
        nullptr,
        int64_t{-1},
        "pop"
      );
    }
  } else if (b == int64_t{106}) {
    if (xcl_ow(pf, rex) == int64_t{2}) {
      return xcl_bad(n1, "16-bit push imm8");
    } else if (al_fx_add(q, int64_t{1}) >= end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return al_vec_set(xcl_ins(
        al_fx_add(n1, int64_t{1}),
        int64_t{19},
        nullptr,
        nullptr,
        nullptr,
        int64_t{-1},
        "push imm8"
      ), int64_t{9}, xcl_s8(code, al_fx_add(q, int64_t{1})));
    }
  } else if ((!((pf & int64_t{1}) == int64_t{0})) &&
    (((b >= int64_t{112}) && (b < int64_t{128})) ||
      (b == int64_t{195}) ||
      (b == int64_t{232}) ||
      (b == int64_t{233}) ||
      (b == int64_t{235}))) {
    return xcl_bad(n1, "operand-size prefixed near branch or return (vendor-dependent width)");
  } else if ((b >= int64_t{112}) && (b < int64_t{128})) {
    if (al_fx_add(q, int64_t{1}) >= end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return xcl_jcc(
        al_fx_add(n1, int64_t{1}),
        al_fx_add(al_fx_add(addr, al_fx_add(n1, int64_t{1})), xcl_s8(code, al_fx_add(q, int64_t{1}))),
        xcl_x86_cls(al_fx_sub(b, int64_t{112})),
        "jcc"
      );
    }
  } else if ((b >= int64_t{128}) && (b <= int64_t{131})) {
    return xcl_x86_grp1(code, p0, q, end, pf, rex, b);
  } else if ((b == int64_t{132}) ||
    (b == int64_t{133}) ||
    ((b >= int64_t{136}) && (b <= int64_t{139})) ||
    (b == int64_t{141}) ||
    (b == int64_t{198}) ||
    (b == int64_t{199})) {
    return xcl_x86_movs(code, p0, q, end, pf, rex, b);
  } else if ((b == int64_t{144}) && (bx == int64_t{0})) {
    return xcl_ins(n1, int64_t{14}, nullptr, nullptr, nullptr, int64_t{-1}, "nop");
  } else if ((b == int64_t{46}) &&
    (pf == int64_t{1}) &&
    (rex == int64_t{0}) &&
    (al_fx_add(q, int64_t{9}) <= end) &&
    (al_at(code, al_fx_add(q, int64_t{1})) == int64_t{15}) &&
    (al_at(code, al_fx_add(q, int64_t{2})) == int64_t{31}) &&
    (al_at(code, al_fx_add(q, int64_t{3})) == int64_t{132}) &&
    (al_at(code, al_fx_add(q, int64_t{4})) == int64_t{0}) &&
    (al_at(code, al_fx_add(q, int64_t{5})) == int64_t{0}) &&
    (al_at(code, al_fx_add(q, int64_t{6})) == int64_t{0}) &&
    (al_at(code, al_fx_add(q, int64_t{7})) == int64_t{0}) &&
    (al_at(code, al_fx_add(q, int64_t{8})) == int64_t{0})) {
    return xcl_ins(
      al_fx_add(n1, int64_t{8}),
      int64_t{14},
      nullptr,
      nullptr,
      nullptr,
      int64_t{-1},
      "nop"
    );
  } else if (b == int64_t{168}) {
    if (al_fx_add(q, int64_t{1}) >= end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return xcl_ins(
        al_fx_add(n1, int64_t{1}),
        int64_t{0},
        al_list(int64_t{80}),
        al_list(int64_t{0}),
        nullptr,
        int64_t{-1},
        "test"
      );
    }
  } else if (b == int64_t{169}) {
    const auto n = al_fx_add(n1, ((xcl_ow(pf, rex) == int64_t{2}) ? int64_t{2} : int64_t{4}));
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return xcl_ins(
        n,
        int64_t{0},
        al_list(int64_t{80}),
        al_list(int64_t{0}),
        nullptr,
        int64_t{-1},
        "test"
      );
    }
  } else if (((b == int64_t{170}) || (b == int64_t{171})) && ((pf & int64_t{4}) == int64_t{0})) {
    return xcl_bad(n1, "stos without rep (unmodeled)");
  } else if ((b == int64_t{170}) || (b == int64_t{171})) {
    return xcl_ins(
      n1,
      int64_t{10},
      al_list(int64_t{7}, int64_t{1}),
      al_list(int64_t{0}, int64_t{7}, int64_t{1}),
      nullptr,
      int64_t{-1},
      "rep stos"
    );
  } else if ((b >= int64_t{176}) && (b < int64_t{184})) {
    if (al_fx_add(q, int64_t{1}) >= end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      const auto r = al_list(xcl_b8((al_fx_sub(b, int64_t{176}) | bx), rex));
      return xcl_ins(al_fx_add(n1, int64_t{1}), int64_t{0}, r, r, nullptr, int64_t{-1}, "mov");
    }
  } else if ((b >= int64_t{184}) && (b < int64_t{192})) {
    const auto isz = [&]() -> AlVal {
      if (!((rex & int64_t{8}) == int64_t{0})) {
        return int64_t{8};
      } else if (!((pf & int64_t{1}) == int64_t{0})) {
        return int64_t{2};
      } else {
        return int64_t{4};
      }
    }();
    const auto n = al_fx_add(n1, isz);
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (isz == int64_t{2}) {
      const auto r = al_list((al_fx_sub(b, int64_t{184}) | bx));
      return xcl_ins(n, int64_t{0}, r, r, nullptr, int64_t{-1}, "mov");
    } else {
      return xcl_pub(
        n,
        al_list((al_fx_sub(b, int64_t{184}) | bx)),
        ((isz == int64_t{4}) ? al_bytes_u32_at(code, al_fx_add(q, int64_t{1})) : int64_t{-1}),
        "mov"
      );
    }
  } else if ((b == int64_t{192}) || (b == int64_t{193}) || ((b >= int64_t{208}) && (b <= int64_t{211}))) {
    return xcl_x86_grp2(code, p0, q, end, pf, rex, b);
  } else if (b == int64_t{195}) {
    return xcl_ins(n1, int64_t{6}, nullptr, nullptr, nullptr, int64_t{-1}, "ret");
  } else if ((b == int64_t{233}) || (b == int64_t{235})) {
    const auto n = al_fx_add(n1, ((b == int64_t{233}) ? int64_t{4} : int64_t{1}));
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return xcl_ins(
        n,
        int64_t{5},
        nullptr,
        nullptr,
        nullptr,
        al_fx_add(al_fx_add(addr, n), al_if((b == int64_t{233}), [&]() { return xcl_s32(code, al_fx_add(q, int64_t{1})); }, [&]() { return xcl_s8(code, al_fx_add(q, int64_t{1})); })),
        "jmp"
      );
    }
  } else if ((b == int64_t{246}) || (b == int64_t{247})) {
    return xcl_x86_grp3(code, p0, q, end, pf, rex, b);
  } else if ((b == int64_t{254}) || (b == int64_t{255})) {
    return xcl_x86_grp5(code, p0, q, end, pf, rex, b);
  } else if (b == int64_t{232}) {
    const auto n = al_fx_add(n1, int64_t{4});
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      return xcl_ins(
        n,
        int64_t{18},
        nullptr,
        nullptr,
        nullptr,
        al_fx_add(al_fx_add(addr, n), xcl_s32(code, al_fx_add(q, int64_t{1}))),
        "call"
      );
    }
  } else {
    return xcl_bad(n1, al_cat("unknown opcode 0x", xcl_hex(b)));
  }
}

/// Two-byte opcode map (q = byte after 0F).
[[nodiscard]] AlVal xcl_x86_0f(std::string code, int64_t p0, int64_t q, int64_t end, int64_t addr, int64_t pf, int64_t rex) {
  if (q >= end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto b = al_at(code, q);
    const auto n1 = al_fx_add(al_fx_sub(q, p0), int64_t{1});
    if (b == int64_t{5}) {
      return xcl_ins(
        n1,
        int64_t{21},
        al_list(int64_t{0}, int64_t{1}, int64_t{11}, int64_t{80}),
        al_list(
          int64_t{0},
          int64_t{7},
          int64_t{6},
          int64_t{2},
          int64_t{10},
          int64_t{8},
          int64_t{9}
        ),
        nullptr,
        int64_t{-1},
        "syscall"
      );
    } else if ((b == int64_t{174}) &&
      (pf == int64_t{4}) &&
      (al_fx_add(q, int64_t{1}) < end) &&
      al_truthy([&]() -> AlVal {
        const auto mb = al_at(code, al_fx_add(q, int64_t{1}));
        return ((mb >= int64_t{192}) &&
          (((al_shr(mb, int64_t{3}) & int64_t{7}) == int64_t{1}) ||
            ((al_shr(mb, int64_t{3}) & int64_t{7}) == int64_t{3})));
      }())) {
      const auto mb = al_at(code, al_fx_add(q, int64_t{1}));
      const auto rg = (al_shr(mb, int64_t{3}) & int64_t{7});
      const auto rm = ((mb & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
      if (rg == int64_t{1}) {
        return xcl_ins(
          al_fx_add(n1, int64_t{1}),
          int64_t{21},
          al_list(rm),
          nullptr,
          nullptr,
          int64_t{-1},
          "rdgsbase"
        );
      } else {
        return xcl_ins(
          al_fx_add(n1, int64_t{1}),
          int64_t{21},
          nullptr,
          al_list(rm),
          nullptr,
          int64_t{-1},
          "wrgsbase"
        );
      }
    } else if (b == int64_t{31}) {
      const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
      if (al_is_null(mr) || (!((al_at_c<2>(mr) & int64_t{7}) == int64_t{0}))) {
        return xcl_bad(n1, "unmodeled 0x0f 0x1f");
      } else {
        return xcl_ins(
          al_fx_add(n1, al_at_c<0>(mr)),
          int64_t{14},
          nullptr,
          nullptr,
          nullptr,
          int64_t{-1},
          "nop"
        );
      }
    } else if (b == int64_t{56}) {
      return xcl_x86_0f38(code, p0, al_fx_add(q, int64_t{1}), end, pf, rex);
    } else if (b == int64_t{58}) {
      return xcl_x86_0f3a(code, p0, al_fx_add(q, int64_t{1}), end, pf, rex);
    } else if (b == int64_t{162}) {
      return xcl_ins(
        n1,
        int64_t{0},
        al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
        al_list(int64_t{0}, int64_t{1}),
        nullptr,
        int64_t{-1},
        "cpuid"
      );
    } else if ((b == int64_t{1}) &&
      (al_fx_add(q, int64_t{1}) < end) &&
      (al_at(code, al_fx_add(q, int64_t{1})) == int64_t{208})) {
      return xcl_ins(
        al_fx_add(n1, int64_t{1}),
        int64_t{0},
        al_list(int64_t{0}, int64_t{2}),
        al_list(int64_t{1}),
        nullptr,
        int64_t{-1},
        "xgetbv"
      );
    } else if ((b >= int64_t{128}) && (b < int64_t{144}) && (!((pf & int64_t{1}) == int64_t{0}))) {
      return xcl_bad(n1, "operand-size prefixed near branch or return (vendor-dependent width)");
    } else if ((b >= int64_t{128}) && (b < int64_t{144})) {
      if (al_fx_add(q, int64_t{5}) > end) {
        return xcl_bad(int64_t{0}, "truncated");
      } else {
        return xcl_jcc(
          al_fx_add(n1, int64_t{4}),
          al_fx_add(al_fx_add(addr, al_fx_add(n1, int64_t{4})), xcl_s32(code, al_fx_add(q, int64_t{1}))),
          xcl_x86_cls(al_fx_sub(b, int64_t{128})),
          "jcc"
        );
      }
    } else if ((b >= int64_t{200}) && (b < int64_t{208})) {
      const auto r = (al_fx_sub(b, int64_t{200}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
      return xcl_ins(n1, int64_t{0}, al_list(r), al_list(r), nullptr, int64_t{-1}, "bswap");
    } else {
      return xcl_x86_gpr0f(code, p0, q, end, pf, rex, b);
    }
  }
}

/// Two-byte map GPR forms with ModRM (nop, cmov, setcc, imul, movzx/movsx, bsf/bsr/tzcnt/lzcnt, popcnt), else SSE.
[[nodiscard]] AlVal xcl_x86_gpr0f(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_at_c<0>(mr)));
    const auto w = xcl_ow(pf, rex);
    const auto gk = al_at_c<2>(mr);
    const auto ek = al_list(al_at_c<3>(mr));
    const auto bk = al_list(xcl_b8(al_at_c<3>(mr), rex));
    const auto gs = al_if((w == int64_t{2}), [&]() { return al_list(gk); }, [&]() { return nullptr; });
    if ((b == int64_t{31}) && ((gk & int64_t{7}) == int64_t{0})) {
      return xcl_ins(n, int64_t{14}, nullptr, nullptr, nullptr, int64_t{-1}, "nop");
    } else if ((b >= int64_t{64}) && (b < int64_t{80})) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        ek,
        w,
        true,
        nullptr,
        al_list(gk),
        al_list(gk, int64_t{80}),
        "cmov"
      );
    } else if ((b >= int64_t{144}) && (b < int64_t{160})) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        bk,
        int64_t{1},
        true,
        true,
        nullptr,
        al_list(int64_t{80}),
        "setcc"
      );
    } else if (b == int64_t{175}) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        ek,
        w,
        true,
        nullptr,
        al_list(gk, int64_t{80}),
        al_list(gk),
        "imul"
      );
    } else if ((b == int64_t{182}) || (b == int64_t{190})) {
      return xcl_eop(n, int64_t{0}, mr, bk, int64_t{1}, true, nullptr, al_list(gk), gs, "movzx");
    } else if ((b == int64_t{183}) || (b == int64_t{191})) {
      return xcl_eop(n, int64_t{0}, mr, ek, int64_t{2}, true, nullptr, al_list(gk), gs, "movzx");
    } else if ((b == int64_t{188}) || (b == int64_t{189})) {
      return xcl_eop(
        n,
        int64_t{13},
        mr,
        ek,
        w,
        true,
        nullptr,
        al_list(gk, int64_t{80}),
        al_list(gk),
        "bit scan"
      );
    } else if ((b == int64_t{184}) && (pf == int64_t{4})) {
      return xcl_eop(n, int64_t{0}, mr, ek, w, true, nullptr, al_list(gk, int64_t{80}), gs, "popcnt");
    } else {
      return xcl_x86_sse(code, p0, q, end, pf, rex, b);
    }
  }
}

/// Legacy SSE operation at opcode byte q (ModRM at q + 1) in mode 0 = G op= E, 1 = G <- E, 2 = E <- G, 3 = flags,
/// 4 = shift E by imm; eg / gg select GPR (else xmm) operands; isz immediate bytes; xs extra sources.
[[nodiscard]] AlVal xcl_xop(std::string code, int64_t p0, int64_t q, int64_t end, int64_t rex, int64_t mode, int64_t w, int64_t isz, std::string txt, bool eg, bool gg, auto xs) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto n = al_fx_add(al_fx_sub(q, p0), al_fx_add(int64_t{1}, al_fx_add(al_at_c<0>(mr), isz)));
    const auto gk = al_if(gg, [&]() { return al_at_c<2>(mr); }, [&]() { return al_fx_add(int64_t{16}, al_at_c<2>(mr)); });
    const auto ek = al_if(eg, [&]() { return al_at_c<3>(mr); }, [&]() { return al_fx_add(int64_t{16}, al_at_c<3>(mr)); });
    const auto r3 = (al_at_c<1>(mr) == int64_t{3});
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else if (mode == int64_t{0}) {
      return xcl_eop(
        n,
        int64_t{0},
        mr,
        al_list(ek),
        w,
        true,
        nullptr,
        al_list(gk),
        al_cons(gk, xs),
        txt
      );
    } else if (mode == int64_t{1}) {
      return xcl_eop(n, int64_t{0}, mr, al_list(ek), w, true, nullptr, al_list(gk), xs, txt);
    } else if (mode == int64_t{2}) {
      return xcl_eop(n, int64_t{0}, mr, al_list(ek), w, nullptr, true, nullptr, al_list(gk), txt);
    } else if (mode == int64_t{3}) {
      const auto ins = xcl_eop(
        n,
        int64_t{0},
        mr,
        al_list(ek),
        w,
        true,
        nullptr,
        al_list(int64_t{80}),
        al_list(gk),
        txt
      );
      if (al_truthy(r3) && (gk == ek)) {
        return xcl_vd(ins);
      } else {
        return ins;
      }
    } else if (al_truthy(r3)) {
      return xcl_ins(n, int64_t{0}, al_list(ek), al_list(ek), nullptr, int64_t{-1}, txt);
    } else {
      return xcl_bad(n, "shift with a memory operand");
    }
  }
}

/// True when the ModRM at q + 1 is a register form whose reg and rm fields name the same register.
[[nodiscard]] bool xcl_same_rr(std::string code, int64_t q, int64_t end) {
  return ((al_fx_add(q, int64_t{1}) < end) &&
    al_truthy([&]() -> AlVal {
      const auto m = al_at(code, al_fx_add(q, int64_t{1}));
      return ((al_shr(m, int64_t{6}) == int64_t{3}) &&
        ((al_shr(m, int64_t{3}) & int64_t{7}) == (m & int64_t{7})));
    }()));
}

/// Legacy SSE two-byte map (pxor/pand/por/padd*/punpck*, movdqa/movdqu, pshufd, shifts, movd/movq, movups/movaps).
[[nodiscard]] AlVal xcl_x86_sse(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex, int64_t b) {
  const auto wq = (((rex & int64_t{8}) == int64_t{0}) ? int64_t{4} : int64_t{8});
  const auto rb = ((rex & int64_t{4}) == al_shl((rex & int64_t{1}), int64_t{2}));
  if ((pf == int64_t{1}) &&
    al_truthy(al_member(b, sexp(int64_t{239}))) &&
    xcl_same_rr(code, q, end) &&
    al_truthy(rb)) {
    return xcl_pub(
      al_fx_add(al_fx_sub(q, p0), int64_t{2}),
      al_list(al_fx_add(int64_t{16}, ((al_shr(al_at(code, al_fx_add(q, int64_t{1})), int64_t{3}) & int64_t{7}) | (((rex & int64_t{4}) == int64_t{0}) ? int64_t{0} : int64_t{8})))),
      int64_t{0},
      "pxor"
    );
  } else if ((pf == int64_t{1}) &&
    al_truthy(al_member(b, sexp(
      int64_t{212},
      int64_t{219},
      int64_t{223},
      int64_t{235},
      int64_t{239},
      int64_t{254},
      int64_t{250},
      int64_t{251},
      int64_t{108},
      int64_t{109},
      int64_t{98},
      int64_t{106},
      int64_t{97},
      int64_t{105},
      int64_t{244},
      int64_t{118},
      int64_t{102}
    )))) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{0},
      int64_t{16},
      int64_t{0},
      "sse",
      false,
      false,
      nullptr
    );
  } else if (((pf == int64_t{1}) || (pf == int64_t{4})) && (b == int64_t{111})) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{1},
      int64_t{16},
      int64_t{0},
      "movdqu",
      false,
      false,
      nullptr
    );
  } else if (((pf == int64_t{1}) || (pf == int64_t{4})) && (b == int64_t{127})) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{2},
      int64_t{16},
      int64_t{0},
      "movdqu",
      false,
      false,
      nullptr
    );
  } else if ((!(pf == int64_t{0})) && (b == int64_t{112})) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{1},
      int64_t{16},
      int64_t{1},
      "pshufd",
      false,
      false,
      nullptr
    );
  } else if ((pf == int64_t{1}) && ((b == int64_t{113}) || (b == int64_t{114}) || (b == int64_t{115}))) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{4},
      int64_t{16},
      int64_t{1},
      "psh",
      false,
      false,
      nullptr
    );
  } else if ((pf == int64_t{1}) && (b == int64_t{110})) {
    return xcl_xop(code, p0, q, end, rex, int64_t{1}, wq, int64_t{0}, "movd", true, false, nullptr);
  } else if ((pf == int64_t{1}) && (b == int64_t{126})) {
    return xcl_xop(code, p0, q, end, rex, int64_t{2}, wq, int64_t{0}, "movd", true, false, nullptr);
  } else if ((pf == int64_t{4}) && (b == int64_t{126})) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{1},
      int64_t{8},
      int64_t{0},
      "movq",
      false,
      false,
      nullptr
    );
  } else if ((pf == int64_t{1}) && (b == int64_t{214})) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{2},
      int64_t{8},
      int64_t{0},
      "movq",
      false,
      false,
      nullptr
    );
  } else if ((pf == int64_t{0}) && ((b == int64_t{16}) || (b == int64_t{40}))) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{1},
      int64_t{16},
      int64_t{0},
      "movups",
      false,
      false,
      nullptr
    );
  } else if ((pf == int64_t{0}) && ((b == int64_t{17}) || (b == int64_t{41}))) {
    return xcl_xop(
      code,
      p0,
      q,
      end,
      rex,
      int64_t{2},
      int64_t{16},
      int64_t{0},
      "movups",
      false,
      false,
      nullptr
    );
  } else {
    return xcl_bad(
      al_fx_add(al_fx_sub(q, p0), int64_t{1}),
      al_cat("unknown opcode 0x0f 0x", xcl_hex(b))
    );
  }
}

/// ADX preserves every flag except its own carry bit. The shared flags key joins all flags, so it is both read
/// and written, even when the two explicit operands are public.
[[nodiscard]] AlVal xcl_x86_adx(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex) {
  const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rex);
  if (al_is_null(mr)) {
    return xcl_bad(int64_t{0}, "truncated ADX operand");
  } else {
    const auto g = al_at_c<2>(mr);
    const auto n = al_fx_add(al_fx_add(al_fx_sub(q, p0), int64_t{1}), al_at_c<0>(mr));
    return xcl_eop(
      n,
      int64_t{0},
      mr,
      al_list(al_at_c<3>(mr)),
      (((rex & int64_t{8}) == int64_t{0}) ? int64_t{4} : int64_t{8}),
      true,
      nullptr,
      al_list(g, int64_t{80}),
      al_list(g, int64_t{80}),
      ((pf == int64_t{1}) ? al_str("adcx") : al_str("adox"))
    );
  }
}

/// Three-byte map 0F 38 (ADX, pshufb, aesenc*, aesimc, ptest, sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
[[nodiscard]] AlVal xcl_x86_0f38(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex) {
  if (q >= end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto b = al_at(code, q);
    if ((b == int64_t{246}) && ((pf == int64_t{1}) || (pf == int64_t{4}))) {
      return xcl_x86_adx(code, p0, q, end, pf, rex);
    } else if ((pf == int64_t{1}) &&
      al_truthy(al_member(b, sexp(
        int64_t{0},
        int64_t{220},
        int64_t{221},
        int64_t{222},
        int64_t{223},
        int64_t{4},
        int64_t{11},
        int64_t{28},
        int64_t{29},
        int64_t{30}
      )))) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{0},
        "sse38",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{1}) && (b == int64_t{219})) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{1},
        int64_t{16},
        int64_t{0},
        "aesimc",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{1}) && (b == int64_t{23})) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{3},
        int64_t{16},
        int64_t{0},
        "ptest",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{0}) && ((b == int64_t{200}) || (b == int64_t{201}) || (b == int64_t{202}))) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{0},
        "sha1",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{0}) && (b == int64_t{203})) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{0},
        "sha256rnds2",
        false,
        false,
        al_list(int64_t{16})
      );
    } else if ((pf == int64_t{0}) && ((b == int64_t{204}) || (b == int64_t{205}))) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{0},
        "sha256msg",
        false,
        false,
        nullptr
      );
    } else {
      return xcl_bad(
        al_fx_add(al_fx_sub(q, p0), int64_t{1}),
        al_cat("unknown opcode 0x0f 0x38 0x", xcl_hex(b))
      );
    }
  }
}

/// Three-byte map 0F 3A (palignr, pclmulqdq, aeskeygenassist, pblendw, sha1rnds4).
[[nodiscard]] AlVal xcl_x86_0f3a(std::string code, int64_t p0, int64_t q, int64_t end, int64_t pf, int64_t rex) {
  if (q >= end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto b = al_at(code, q);
    if ((pf == int64_t{1}) && al_truthy(al_member(b, sexp(int64_t{15}, int64_t{68}, int64_t{14})))) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{1},
        "sse3a",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{1}) && (b == int64_t{223})) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{1},
        int64_t{16},
        int64_t{1},
        "aeskeygenassist",
        false,
        false,
        nullptr
      );
    } else if ((pf == int64_t{0}) && (b == int64_t{204})) {
      return xcl_xop(
        code,
        p0,
        q,
        end,
        rex,
        int64_t{0},
        int64_t{16},
        int64_t{1},
        "sha1rnds4",
        false,
        false,
        nullptr
      );
    } else {
      return xcl_bad(
        al_fx_add(al_fx_sub(q, p0), int64_t{1}),
        al_cat("unknown opcode 0x0f 0x3a 0x", xcl_hex(b))
      );
    }
  }
}

/// VEX prefix (C4 / C5 at q): decode the fields and dispatch the opcode.
[[nodiscard]] AlVal xcl_x86_vex(std::string code, int64_t p0, int64_t q, int64_t end) {
  const auto three = (al_at(code, q) == int64_t{196});
  if (al_fx_add(q, (al_truthy(three) ? int64_t{4} : int64_t{3})) >= end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto b1 = al_at(code, al_fx_add(q, int64_t{1}));
    const auto b2 = al_if(al_truthy(three), [&]() { return al_at(code, al_fx_add(q, int64_t{2})); }, [&]() { return b1; });
    const auto r = (((b1 & int64_t{128}) == int64_t{0}) ? int64_t{4} : int64_t{0});
    const auto x = ((al_truthy(three) && ((b1 & int64_t{64}) == int64_t{0})) ? int64_t{2} : int64_t{0});
    const auto bb = ((al_truthy(three) && ((b1 & int64_t{32}) == int64_t{0})) ? int64_t{1} : int64_t{0});
    const auto mm = al_if(al_truthy(three), [&]() { return (b1 & int64_t{31}); }, [&]() { return int64_t{1}; });
    const auto w = ((al_truthy(three) && (b2 >= int64_t{128})) ? int64_t{8} : int64_t{0});
    const auto vvvv = ((al_shr(b2, int64_t{3}) & int64_t{15}) ^ int64_t{15});
    const auto l = (al_shr(b2, int64_t{2}) & int64_t{1});
    const auto pp = (b2 & int64_t{3});
    return xcl_vex_op(
      code,
      p0,
      al_fx_add(q, (al_truthy(three) ? int64_t{3} : int64_t{2})),
      end,
      (int64_t{320} | (w | (r | (x | bb)))),
      mm,
      pp,
      l,
      vvvv
    );
  }
}

/// Vector operand keys of register n (both halves when l = 1).
[[nodiscard]] AlVal xcl_vk(int64_t n, int64_t l) {
  if (l == int64_t{1}) {
    return al_list(al_fx_add(int64_t{16}, n), al_fx_add(int64_t{48}, n));
  } else {
    return al_list(al_fx_add(int64_t{16}, n));
  }
}

/// VEX operand form of (map, pp, opcode): 1 rvm, 2 rm, 3 vmi (shift imm), 4 mr (store / extract), 5 vptest,
/// 6 rorx, 7 andn, 8 mulx, 9 vmovd/q xmm <- gpr, 10 vmovd/q gpr <- xmm; 0 unmodeled.
[[nodiscard]] int64_t xcl_vex_form(int64_t mm, int64_t pp, int64_t o) {
  if ((mm == int64_t{1}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(
      int64_t{212},
      int64_t{219},
      int64_t{223},
      int64_t{235},
      int64_t{239},
      int64_t{254},
      int64_t{250},
      int64_t{251},
      int64_t{108},
      int64_t{109},
      int64_t{98},
      int64_t{106},
      int64_t{97},
      int64_t{105},
      int64_t{244},
      int64_t{118},
      int64_t{102},
      int64_t{252},
      int64_t{213},
      int64_t{214}
    )))) {
      if (o == int64_t{214}) {
        return int64_t{4};
      } else {
        return int64_t{1};
      }
    } else if ((o == int64_t{111}) || (o == int64_t{112})) {
      return int64_t{2};
    } else if (al_truthy(al_member(o, sexp(int64_t{113}, int64_t{114}, int64_t{115})))) {
      return int64_t{3};
    } else if (o == int64_t{127}) {
      return int64_t{4};
    } else if (o == int64_t{110}) {
      return int64_t{9};
    } else if (o == int64_t{126}) {
      return int64_t{10};
    } else {
      return int64_t{0};
    }
  } else if ((mm == int64_t{1}) && (pp == int64_t{2})) {
    if ((o == int64_t{111}) || (o == int64_t{126})) {
      return int64_t{2};
    } else if (o == int64_t{127}) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((mm == int64_t{1}) && (pp == int64_t{0})) {
    if (o == int64_t{87}) {
      return int64_t{1};
    } else if ((o == int64_t{16}) || (o == int64_t{40})) {
      return int64_t{2};
    } else if ((o == int64_t{17}) || (o == int64_t{41})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((mm == int64_t{2}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(
      int64_t{0},
      int64_t{220},
      int64_t{221},
      int64_t{222},
      int64_t{223},
      int64_t{40},
      int64_t{64},
      int64_t{54},
      int64_t{69},
      int64_t{70},
      int64_t{71},
      int64_t{11},
      int64_t{43},
      int64_t{57},
      int64_t{59},
      int64_t{61},
      int64_t{63},
      int64_t{62},
      int64_t{4},
      int64_t{28},
      int64_t{29},
      int64_t{30}
    )))) {
      return int64_t{1};
    } else if (al_truthy(al_member(o, sexp(
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{37},
      int64_t{24},
      int64_t{25},
      int64_t{32},
      int64_t{33},
      int64_t{35},
      int64_t{36}
    )))) {
      return int64_t{2};
    } else if (o == int64_t{23}) {
      return int64_t{5};
    } else {
      return int64_t{0};
    }
  } else if ((mm == int64_t{2}) && (pp == int64_t{0}) && (o == int64_t{242})) {
    return int64_t{7};
  } else if ((mm == int64_t{2}) && (pp == int64_t{3}) && (o == int64_t{246})) {
    return int64_t{8};
  } else if ((mm == int64_t{3}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(
      int64_t{15},
      int64_t{68},
      int64_t{70},
      int64_t{56},
      int64_t{2},
      int64_t{14},
      int64_t{0},
      int64_t{1}
    )))) {
      if (o <= int64_t{1}) {
        return int64_t{2};
      } else {
        return int64_t{1};
      }
    } else if (o == int64_t{57}) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((mm == int64_t{3}) && (pp == int64_t{3}) && (o == int64_t{240})) {
    return int64_t{6};
  } else {
    return int64_t{0};
  }
}

/// VEX instruction at opcode byte q (rexlike carries W/R/X/B), length-checked.
[[nodiscard]] AlVal xcl_vex_op(std::string code, int64_t p0, int64_t q, int64_t end, int64_t rx, int64_t mm, int64_t pp, int64_t l, int64_t v) {
  const auto o = al_at(code, q);
  const auto n1 = al_fx_add(al_fx_sub(q, p0), int64_t{1});
  if ((mm == int64_t{1}) && (o == int64_t{119})) {
    return xcl_pub(
      n1,
      [&]() -> AlVal {
        if (l == int64_t{1}) {
          return xcl_range(
            int64_t{16},
            int64_t{32},
            al_reverse(xcl_range(int64_t{48}, int64_t{64}, nullptr))
          );
        } else {
          return xcl_range(int64_t{48}, int64_t{64}, nullptr);
        }
      }(),
      int64_t{0},
      ((l == int64_t{1}) ? al_str("vzeroall") : al_str("vzeroupper"))
    );
  } else {
    const auto f = xcl_vex_form(mm, pp, o);
    const auto mr = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rx);
    if ((f == int64_t{0}) || al_is_null(mr) || ((f == int64_t{8}) && (!(l == int64_t{0})))) {
      return xcl_bad(n1, al_cat("unmodeled VEX opcode map ", al_str(mm), " 0x", xcl_hex(o)));
    } else {
      const auto isz = (((mm == int64_t{3}) || ((mm == int64_t{1}) && (o >= int64_t{112}) && (o <= int64_t{115}))) ? int64_t{1} : int64_t{0});
      const auto n = al_fx_add(n1, al_fx_add(al_at_c<0>(mr), isz));
      if (al_fx_add(p0, n) > end) {
        return xcl_bad(int64_t{0}, "truncated");
      } else {
        return xcl_vex_build(
          n,
          f,
          mr,
          o,
          l,
          v,
          (((rx & int64_t{8}) == int64_t{0}) ? int64_t{4} : int64_t{8}),
          ((f == int64_t{1}) && (mm == int64_t{1}) && ((o == int64_t{239}) || (o == int64_t{87})))
        );
      }
    }
  }
}

/// Build the record of a decoded VEX instruction of form f (see `xcl-vex-form`).
[[nodiscard]] AlVal xcl_vex_build(int64_t n, int64_t f, auto mr, int64_t o, int64_t l, int64_t v, int64_t wq, bool zp) {
  const auto g = al_at_c<2>(mr);
  const auto e = al_at_c<3>(mr);
  const auto r3 = (al_at_c<1>(mr) == int64_t{3});
  const auto vw = ((l == int64_t{1}) ? int64_t{32} : int64_t{16});
  const auto zd = al_if((l == int64_t{1}), [&]() { return nullptr; }, [&]() { return al_list(al_fx_add(int64_t{48}, g)); });
  const auto ek = al_if(al_truthy(r3), [&]() { return xcl_vk(e, l); }, [&]() { return nullptr; });
  if (zp && al_truthy(r3) && (v == e)) {
    return xcl_pub(
      n,
      al_list(al_fx_add(int64_t{16}, g), al_fx_add(int64_t{48}, g)),
      int64_t{0},
      "vpxor"
    );
  } else if (f == int64_t{1}) {
    return al_vec_set(xcl_eop(n, int64_t{0}, mr, ek, vw, true, nullptr, xcl_vk(g, l), xcl_vk(v, l), "vex"), int64_t{8}, zd);
  } else if (f == int64_t{2}) {
    return al_vec_set(xcl_eop(
      n,
      int64_t{0},
      mr,
      ek,
      al_if((o == int64_t{126}), [&]() { return int64_t{8}; }, [&]() { return vw; }),
      true,
      nullptr,
      xcl_vk(g, l),
      nullptr,
      "vex"
    ), int64_t{8}, zd);
  } else if (f == int64_t{3}) {
    if (al_truthy(r3)) {
      return al_vec_set(xcl_ins(n, int64_t{0}, xcl_vk(v, l), ek, nullptr, int64_t{-1}, "vshift"), int64_t{8}, al_if((l == int64_t{1}), [&]() { return nullptr; }, [&]() { return al_list(al_fx_add(int64_t{48}, v)); }));
    } else {
      return xcl_bad(n, "vex shift with memory");
    }
  } else if (f == int64_t{4}) {
    if (o == int64_t{57}) {
      return al_vec_set(xcl_eop(
        n,
        int64_t{0},
        mr,
        al_if(al_truthy(r3), [&]() { return al_list(al_fx_add(int64_t{16}, e)); }, [&]() { return nullptr; }),
        int64_t{16},
        nullptr,
        true,
        nullptr,
        xcl_vk(g, int64_t{1}),
        "vextracti128"
      ), int64_t{8}, al_if(al_truthy(r3), [&]() { return al_list(al_fx_add(int64_t{48}, e)); }, [&]() { return nullptr; }));
    } else {
      return al_vec_set(xcl_eop(
        n,
        int64_t{0},
        mr,
        ek,
        al_if((o == int64_t{214}), [&]() { return int64_t{8}; }, [&]() { return vw; }),
        nullptr,
        true,
        nullptr,
        xcl_vk(g, l),
        "vmov"
      ), int64_t{8}, al_if((al_truthy(r3) && (l == int64_t{0})), [&]() { return al_list(al_fx_add(int64_t{48}, e)); }, [&]() { return nullptr; }));
    }
  } else if (f == int64_t{5}) {
    const auto ins = xcl_eop(
      n,
      int64_t{0},
      mr,
      ek,
      vw,
      true,
      nullptr,
      al_list(int64_t{80}),
      xcl_vk(g, l),
      "vptest"
    );
    if (al_truthy(r3) && (g == e)) {
      return xcl_vd(ins);
    } else {
      return ins;
    }
  } else if (f == int64_t{6}) {
    return xcl_eop(n, int64_t{0}, mr, al_list(e), wq, true, nullptr, al_list(g), nullptr, "rorx");
  } else if (f == int64_t{7}) {
    return xcl_eop(
      n,
      int64_t{0},
      mr,
      al_list(e),
      wq,
      true,
      nullptr,
      al_list(g, int64_t{80}),
      al_list(v),
      "andn"
    );
  } else if (f == int64_t{8}) {
    return xcl_eop(
      n,
      int64_t{0},
      mr,
      al_list(e),
      wq,
      true,
      nullptr,
      al_list(g, v),
      al_list(int64_t{2}),
      "mulx"
    );
  } else if (f == int64_t{9}) {
    return al_vec_set(xcl_eop(
      n,
      int64_t{0},
      mr,
      al_list(e),
      wq,
      true,
      nullptr,
      al_list(al_fx_add(int64_t{16}, g)),
      nullptr,
      "vmovd"
    ), int64_t{8}, al_list(al_fx_add(int64_t{48}, g)));
  } else {
    return xcl_eop(
      n,
      int64_t{0},
      mr,
      al_list(e),
      wq,
      nullptr,
      true,
      nullptr,
      al_list(al_fx_add(int64_t{16}, g)),
      "vmovd"
    );
  }
}

/// EVEX (62 at q): unmasked, no broadcast / rounding, L'L <= 2 (xmm, ymm, zmm) and registers 0..31; the high key of a
/// vector register covers all of its bits above 127. Only the opcodes of `xcl-evex-form` are modeled (fail closed).
[[nodiscard]] AlVal xcl_x86_evex(std::string code, int64_t p0, int64_t q, int64_t end) {
  if (al_fx_add(q, int64_t{5}) >= end) {
    return xcl_bad(int64_t{0}, "truncated");
  } else {
    const auto e0 = al_at(code, al_fx_add(q, int64_t{1}));
    const auto e1 = al_at(code, al_fx_add(q, int64_t{2}));
    const auto e2 = al_at(code, al_fx_add(q, int64_t{3}));
    const auto w = al_shr(e1, int64_t{7});
    const auto ll = (al_shr(e2, int64_t{5}) & int64_t{3});
    const auto v = (((al_shr(e1, int64_t{3}) & int64_t{15}) ^ int64_t{15}) | (((e2 & int64_t{8}) == int64_t{0}) ? int64_t{16} : int64_t{0}));
    const auto rx = (int64_t{320} | (al_shl(w, int64_t{3}) | ((((e0 & int64_t{128}) == int64_t{0}) ? int64_t{4} : int64_t{0}) | ((((e0 & int64_t{64}) == int64_t{0}) ? int64_t{2} : int64_t{0}) | (((e0 & int64_t{32}) == int64_t{0}) ? int64_t{1} : int64_t{0})))));
    if ((!((e0 & int64_t{12}) == int64_t{0})) ||
      ((e1 & int64_t{4}) == int64_t{0}) ||
      (!((e2 & int64_t{151}) == int64_t{0})) ||
      (ll > int64_t{2})) {
      return xcl_bad(
        al_fx_add(al_fx_sub(q, p0), int64_t{5}),
        "unmodeled EVEX instruction (masking, broadcast, rounding or reserved bits)"
      );
    } else {
      return xcl_evex_op(
        code,
        p0,
        al_fx_add(q, int64_t{4}),
        end,
        rx,
        (e0 & int64_t{3}),
        (e1 & int64_t{3}),
        ll,
        v,
        e0
      );
    }
  }
}

/// EVEX operand form of (map, pp, opcode, w) as in `xcl-vex-form` (1 rvm, 2 rm, 3 vmi shift, 4 mr) and the memory operand
/// size for vector length ll: (pair form size), form 0 = unmodeled. Full-vector operands have size 16 << ll; the
/// 128 / 256-bit broadcast, insert and extract forms have their fixed tuple size, and W-sensitive T1S forms validate W.
[[nodiscard]] std::pair<int64_t, int64_t> xcl_evex_form(int64_t mm, int64_t pp, int64_t o, int64_t ll, int64_t w) {
  const auto fv = al_shl(int64_t{16}, ll);
  const auto w1 = (!(w == int64_t{0}));
  if ((mm == int64_t{1}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(
      int64_t{239},
      int64_t{254},
      int64_t{212},
      int64_t{219},
      int64_t{235},
      int64_t{223},
      int64_t{108},
      int64_t{109},
      int64_t{98},
      int64_t{106},
      int64_t{244},
      int64_t{250},
      int64_t{251}
    )))) {
      return std::pair<int64_t, int64_t>{int64_t{1}, fv};
    } else if ((o == int64_t{111}) || (o == int64_t{112})) {
      return std::pair<int64_t, int64_t>{int64_t{2}, fv};
    } else if (al_truthy(al_member(o, sexp(int64_t{113}, int64_t{114}, int64_t{115})))) {
      return std::pair<int64_t, int64_t>{int64_t{3}, fv};
    } else if (o == int64_t{127}) {
      return std::pair<int64_t, int64_t>{int64_t{4}, fv};
    } else if ((o == int64_t{214}) && (ll == int64_t{0}) && al_truthy(w1)) {
      return std::pair<int64_t, int64_t>{int64_t{4}, int64_t{8}};
    } else if ((o == int64_t{110}) && (ll == int64_t{0})) {
      return std::pair<int64_t, int64_t>{int64_t{9}, (al_truthy(w1) ? int64_t{8} : int64_t{4})};
    } else if ((o == int64_t{126}) && (ll == int64_t{0})) {
      return std::pair<int64_t, int64_t>{int64_t{10}, (al_truthy(w1) ? int64_t{8} : int64_t{4})};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    }
  } else if ((mm == int64_t{1}) && (pp == int64_t{2})) {
    if (o == int64_t{111}) {
      return std::pair<int64_t, int64_t>{int64_t{2}, fv};
    } else if ((o == int64_t{126}) && (ll == int64_t{0}) && al_truthy(w1)) {
      return std::pair<int64_t, int64_t>{int64_t{2}, int64_t{8}};
    } else if (o == int64_t{127}) {
      return std::pair<int64_t, int64_t>{int64_t{4}, fv};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    }
  } else if ((mm == int64_t{2}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(
      int64_t{0},
      int64_t{220},
      int64_t{221},
      int64_t{222},
      int64_t{223},
      int64_t{64},
      int64_t{180},
      int64_t{181}
    )))) {
      return std::pair<int64_t, int64_t>{int64_t{1}, fv};
    } else if ((o == int64_t{88}) && (!al_truthy(w1))) {
      return std::pair<int64_t, int64_t>{int64_t{2}, int64_t{4}};
    } else if ((o == int64_t{89}) && al_truthy(w1)) {
      return std::pair<int64_t, int64_t>{int64_t{2}, int64_t{8}};
    } else if ((o == int64_t{90}) && (ll > int64_t{0})) {
      return std::pair<int64_t, int64_t>{int64_t{2}, int64_t{16}};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    }
  } else if ((mm == int64_t{3}) && (pp == int64_t{1})) {
    if (al_truthy(al_member(o, sexp(int64_t{68}, int64_t{37}, int64_t{67}, int64_t{3}, int64_t{15})))) {
      return std::pair<int64_t, int64_t>{int64_t{1}, fv};
    } else if ((o == int64_t{0}) && (ll > int64_t{0}) && al_truthy(w1)) {
      return std::pair<int64_t, int64_t>{int64_t{2}, fv};
    } else if (o == int64_t{56}) {
      return std::pair<int64_t, int64_t>{int64_t{1}, int64_t{16}};
    } else if (o == int64_t{58}) {
      return std::pair<int64_t, int64_t>{int64_t{1}, int64_t{32}};
    } else if (o == int64_t{57}) {
      return std::pair<int64_t, int64_t>{int64_t{4}, int64_t{16}};
    } else if (o == int64_t{59}) {
      return std::pair<int64_t, int64_t>{int64_t{4}, int64_t{32}};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    }
  } else {
    return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
  }
}

/// EVEX instruction at opcode byte q: extend ModRM.reg by EVEX.R' and a register rm by EVEX.X (rejecting EVEX.X == 0
/// on GPR rm forms 9/10), scale a disp8 by the memory operand size, build through `xcl-vex-build`, then set the exact
/// memory width; vpternlog and vpmadd52 also read their destination.
[[nodiscard]] AlVal xcl_evex_op(std::string code, int64_t p0, int64_t q, int64_t end, int64_t rx, int64_t mm, int64_t pp, int64_t ll, int64_t v, int64_t e0) {
  const auto o = al_at(code, q);
  const auto n1 = al_fx_add(al_fx_sub(q, p0), int64_t{1});
  const auto fs = xcl_evex_form(mm, pp, o, ll, (al_shr(rx, int64_t{3}) & int64_t{1}));
  const auto f = al_head(fs);
  const auto nm = al_tail(fs);
  const auto mr0 = xcl_modrm(code, al_fx_add(q, int64_t{1}), end, rx);
  if ((f == int64_t{0}) ||
    al_is_null(mr0) ||
    ((mm == int64_t{2}) && (o == int64_t{90}) && (al_at_c<1>(mr0) == int64_t{3})) ||
    (((f == int64_t{9}) || (f == int64_t{10})) &&
      (al_at_c<1>(mr0) == int64_t{3}) &&
      ((e0 & int64_t{64}) == int64_t{0}))) {
    return xcl_bad(n1, al_cat("unmodeled EVEX opcode map ", al_str(mm), " 0x", xcl_hex(o)));
  } else {
    const auto r3 = (al_at_c<1>(mr0) == int64_t{3});
    const auto m0 = al_at_c<4>(mr0);
    const auto l = ((ll > int64_t{0}) ? int64_t{1} : int64_t{0});
    const auto g = (al_at_c<2>(mr0) | (((e0 & int64_t{16}) == int64_t{0}) ? int64_t{16} : int64_t{0}));
    const auto e = al_if((al_truthy(r3) && (!((f == int64_t{9}) || (f == int64_t{10})))), [&]() { return (al_at_c<3>(mr0) | (((e0 & int64_t{64}) == int64_t{0}) ? int64_t{16} : int64_t{0})); }, [&]() { return al_at_c<3>(mr0); });
    const auto mem = al_if(((!al_truthy(r3)) && (al_at_c<1>(mr0) == int64_t{1})), [&]() { return al_vec_set(m0, int64_t{2}, al_fx_mul(al_at_c<2>(m0), nm)); }, [&]() { return m0; });
    const auto isz = (((mm == int64_t{3}) || ((mm == int64_t{1}) && (o >= int64_t{112}) && (o <= int64_t{115}))) ? int64_t{1} : int64_t{0});
    const auto n = al_fx_add(n1, al_fx_add(al_at_c<0>(mr0), isz));
    if (al_fx_add(p0, n) > end) {
      return xcl_bad(int64_t{0}, "truncated");
    } else {
      const auto ins = xcl_vex_build(
        n,
        f,
        std::vector<AlVal>{al_at_c<0>(mr0), al_at_c<1>(mr0), g, e, mem},
        o,
        l,
        v,
        int64_t{4},
        ((f == int64_t{1}) && (mm == int64_t{1}) && (o == int64_t{239}))
      );
      const auto im = al_at_c<4>(ins);
      const auto ins1 = al_if(al_is_null(im), [&]() { return ins; }, [&]() { return al_vec_set(ins, int64_t{4}, xcl_memw(im, nm, al_at_c<4>(im))); });
      if (((mm == int64_t{3}) && (o == int64_t{37})) ||
        ((mm == int64_t{2}) && ((o == int64_t{180}) || (o == int64_t{181})))) {
        return al_vec_set(ins1, int64_t{3}, xav_append_fast(xcl_vk(g, l), al_at_c<3>(ins1)));
      } else {
        return ins1;
      }
    }
  }
}

/// Lowercase hexadecimal rendering of a non-negative integer.
[[nodiscard]] std::string xcl_hex(int64_t n) {
  if (n < int64_t{16}) {
    return al_sub("0123456789abcdef", n, al_fx_add(n, int64_t{1}));
  } else {
    return al_cat(xcl_hex(al_shr(n, int64_t{4})), xcl_hex((n & int64_t{15})));
  }
}

/// Bytes of an even-length hex string (whitespace ignored), nil when malformed.
[[nodiscard]] AlVal xcl_unhex(std::string s, int64_t i, auto acc) {
  if (i >= al_len(s)) {
    return al_bytes_concat(al_reverse(acc));
  } else if (al_truthy(xav_is_ws(al_at(s, i)))) {
    return xcl_unhex(s, al_fx_add(i, int64_t{1}), acc);
  } else if ((al_fx_add(i, int64_t{1}) < al_len(s)) &&
    al_truthy(xav_is_hex_char_p(al_at(s, i))) &&
    al_truthy(xav_is_hex_char_p(al_at(s, al_fx_add(i, int64_t{1}))))) {
    return xcl_unhex(
      s,
      al_fx_add(i, int64_t{2}),
      al_cons(al_bytes_byte(al_fx_add(al_fx_mul(int64_t{16}, xav_hex_val(al_at(s, i))), xav_hex_val(al_at(s, al_fx_add(i, int64_t{1}))))), acc)
    );
  } else {
    return nullptr;
  }
}

/// NUL-terminated string at offset o.
[[nodiscard]] std::string xcl_cstr(std::string s, int64_t o) {
  const auto e = al_string_find(s, al_bytes_byte(int64_t{0}), o);
  if (e < int64_t{0}) {
    return "";
  } else {
    return al_sub(s, o, e);
  }
}

/// Section header field reader: (vec type flags addr off size link) of section i.
[[nodiscard]] AlVal xcl_shdr(std::string s, int64_t shoff, int64_t i) {
  const auto h = al_fx_add(shoff, al_fx_mul(i, int64_t{64}));
  return std::vector<AlVal>{
    al_bytes_u32_at(s, al_fx_add(h, int64_t{4})),
    bytes_u64_at(s, al_fx_add(h, int64_t{8})),
    bytes_u64_at(s, al_fx_add(h, int64_t{16})),
    bytes_u64_at(s, al_fx_add(h, int64_t{24})),
    bytes_u64_at(s, al_fx_add(h, int64_t{32})),
    al_bytes_u32_at(s, al_fx_add(h, int64_t{40})),
  };
}

/// Index of the first SYMTAB section at or after i, or -1.
[[nodiscard]] int64_t xcl_find_symtab(std::string s, int64_t shoff, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at_c<0>(xcl_shdr(s, shoff, i)) == int64_t{2}) {
    return i;
  } else {
    return xcl_find_symtab(s, shoff, al_fx_add(i, int64_t{1}), n);
  }
}

/// Verify that virtual range [va, va + sz) maps uniquely into one executable file-backed PT_LOAD at file offset foff
/// with no other PT_LOAD overlapping any 4 KiB loader page intersecting [va, va + sz).
[[nodiscard]] bool xcl_ptload_ok(std::string s, int64_t phoff, int64_t phent, int64_t phnum, int64_t i, int64_t va, int64_t sz, int64_t foff, int64_t hits) {
  if (i >= phnum) {
    return (hits == int64_t{1});
  } else {
    const auto p = al_fx_add(phoff, al_fx_mul(i, phent));
    const auto pt = al_bytes_u32_at(s, p);
    if (!(pt == int64_t{1})) {
      return xcl_ptload_ok(s, phoff, phent, phnum, al_fx_add(i, int64_t{1}), va, sz, foff, hits);
    } else {
      const auto pf = al_bytes_u32_at(s, al_fx_add(p, int64_t{4}));
      const auto po = bytes_u64_at(s, al_fx_add(p, int64_t{8}));
      const auto pv = bytes_u64_at(s, al_fx_add(p, int64_t{16}));
      const auto pfsz = bytes_u64_at(s, al_fx_add(p, int64_t{32}));
      const auto pmsz = bytes_u64_at(s, al_fx_add(p, int64_t{40}));
      const auto end = al_fx_add(va, sz);
      const auto pve = al_fx_add(pv, pmsz);
      const auto pfe = al_fx_add(po, pfsz);
      const auto va_pg = (va & int64_t{-4096});
      const auto end_pg = (al_fx_add(end, int64_t{4095}) & int64_t{-4096});
      const auto pv_pg = (pv & int64_t{-4096});
      const auto pve_pg = (al_fx_add(pve, int64_t{4095}) & int64_t{-4096});
      if ((po < int64_t{0}) ||
        (pv < int64_t{0}) ||
        (pfsz < int64_t{0}) ||
        (pmsz < int64_t{0}) ||
        (pfsz > pmsz) ||
        (pve < pv) ||
        (pfe < po) ||
        (pfe > al_len(s)) ||
        (va < int64_t{0}) ||
        (end < va) ||
        (end_pg < va_pg) ||
        (pve_pg < pv_pg)) {
        return false;
      } else if ((end_pg <= pv_pg) || (va_pg >= pve_pg)) {
        return xcl_ptload_ok(s, phoff, phent, phnum, al_fx_add(i, int64_t{1}), va, sz, foff, hits);
      } else if ((!((pf & int64_t{1}) == int64_t{0})) &&
        (va >= int64_t{0}) &&
        (end >= va) &&
        (va >= pv) &&
        (end <= al_fx_add(pv, pfsz)) &&
        (al_fx_add(po, al_fx_sub(va, pv)) == foff)) {
        return xcl_ptload_ok(
          s,
          phoff,
          phent,
          phnum,
          al_fx_add(i, int64_t{1}),
          va,
          sz,
          foff,
          al_fx_add(hits, int64_t{1})
        );
      } else {
        return false;
      }
    }
  }
}

/// Collect executable STT_FUNC symbols: map name -> (vec file-offset address size), or 'dup if distinct ranges share a name.
[[nodiscard]] AlVal xcl_syms(std::string s, int64_t shoff, int64_t shnum, int64_t so, int64_t stro, int64_t phoff, int64_t phent, int64_t phnum, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto e = al_fx_add(so, al_fx_mul(i, int64_t{24}));
    const auto shndx = bytes_u16_at(s, al_fx_add(e, int64_t{6}));
    const auto val = bytes_u64_at(s, al_fx_add(e, int64_t{8}));
    const auto sz = bytes_u64_at(s, al_fx_add(e, int64_t{16}));
    const auto ok = (((al_at(s, al_fx_add(e, int64_t{4})) & int64_t{15}) == int64_t{2}) &&
      (shndx > int64_t{0}) &&
      (shndx < shnum));
    const auto sh = al_if(al_truthy(ok), [&]() { return xcl_shdr(s, shoff, shndx); }, [&]() { return nullptr; });
    const auto foff = al_if(al_truthy(ok), [&]() { return al_fx_add(al_at_c<3>(sh), al_fx_sub(val, al_at_c<2>(sh))); }, [&]() { return int64_t{0}; });
    const auto good = al_and(
      ok,
      [&]() -> AlVal {
        return al_and(
          (!((al_at_c<1>(sh) & int64_t{4}) == int64_t{0})),
          [&]() -> AlVal {
            return al_and(
              (sz > int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (val >= al_at_c<2>(sh)),
                  [&]() -> AlVal {
                    return al_and(
                      (al_fx_add(val, sz) <= al_fx_add(al_at_c<2>(sh), al_at_c<4>(sh))),
                      [&]() -> AlVal {
                        return al_and(
                          (al_fx_add(foff, sz) <= al_len(s)),
                          [&]() -> AlVal {
                            return ((phnum == int64_t{0}) ||
                              xcl_ptload_ok(s, phoff, phent, phnum, int64_t{0}, val, sz, foff, int64_t{0}));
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
    const auto nm = al_if(al_truthy(ok), [&]() { return xcl_cstr(s, al_fx_add(stro, al_bytes_u32_at(s, e))); }, [&]() { return ""; });
    const auto rec = al_if(al_truthy(good), [&]() { return std::vector<AlVal>{foff, val, sz, shndx}; }, [&]() { return al_sym("bad"); });
    const auto prev = al_if(al_truthy(ok), [&]() { return al_get(acc, nm); }, [&]() { return nullptr; });
    const auto next_v = [&]() -> AlVal {
      if (!al_truthy(good)) {
        return al_sym("bad");
      } else if (al_eq(prev, al_sym("bad"))) {
        return al_sym("bad");
      } else if (al_is_null(prev) || al_equal(prev, rec)) {
        return rec;
      } else {
        return al_sym("dup");
      }
    }();
    return xcl_syms(
      s,
      shoff,
      shnum,
      so,
      stro,
      phoff,
      phent,
      phnum,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_truthy(ok) && (al_len(nm) > int64_t{0})), [&]() { return al_put(acc, nm, next_v); }, [&]() { return acc; })
    );
  }
}

/// Parse an ELF64 little-endian image: (vec arch syms) or an error string.
[[nodiscard]] AlVal xcl_elf(std::string s) {
  if ((al_len(s) < int64_t{64}) ||
    (!(al_equal(al_sub(s, int64_t{0}, int64_t{4}), al_cat(al_bytes_byte(int64_t{127}), "ELF")))) ||
    (!(al_at_c<4>(s) == int64_t{2})) ||
    (!(al_at_c<5>(s) == int64_t{1}))) {
    return "not an ELF64 little-endian file";
  } else {
    const auto etype = bytes_u16_at(s, int64_t{16});
    const auto mach = bytes_u16_at(s, int64_t{18});
    const auto phoff = bytes_u64_at(s, int64_t{32});
    const auto phent = bytes_u16_at(s, int64_t{54});
    const auto phnum = bytes_u16_at(s, int64_t{56});
    const auto shoff = bytes_u64_at(s, int64_t{40});
    const auto shnum = bytes_u16_at(s, int64_t{60});
    const auto arch = [&]() -> AlVal {
      if (mach == int64_t{62}) {
        return "x86-64";
      } else if (mach == int64_t{183}) {
        return "aarch64";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(arch)) {
      return "unsupported ELF machine (expected x86-64 or AArch64)";
    } else if ((!(etype == int64_t{1})) &&
      ((phnum == int64_t{0}) ||
        (phent < int64_t{56}) ||
        (phoff < int64_t{0}) ||
        (al_fx_mul(phnum, phent) > al_fx_sub(al_len(s), phoff)))) {
      return "missing or truncated ELF program headers";
    } else if (shnum == int64_t{0}) {
      return "no section headers and no .symtab (build the binary with -g)";
    } else if (al_fx_add(shoff, al_fx_mul(shnum, int64_t{64})) > al_len(s)) {
      return "truncated section headers";
    } else {
      const auto si = xcl_find_symtab(s, shoff, int64_t{0}, shnum);
      if (si < int64_t{0}) {
        return "no .symtab (build the binary with -g)";
      } else {
        const auto sh = xcl_shdr(s, shoff, si);
        const auto lk = al_at_c<5>(sh);
        if ((lk >= shnum) || (al_fx_add(al_at_c<3>(sh), al_at_c<4>(sh)) > al_len(s))) {
          return "corrupt .symtab";
        } else {
          return std::vector<AlVal>{
            arch,
            xcl_syms(
              s,
              shoff,
              shnum,
              al_at_c<3>(sh),
              al_at_c<3>(xcl_shdr(s, shoff, lk)),
              phoff,
              phent,
              al_if((etype == int64_t{1}), [&]() { return int64_t{0}; }, [&]() { return phnum; }),
              int64_t{0},
              al_fx_div(al_at_c<4>(sh), int64_t{24}),
              AlMap{}
            ),
            xcl_elf_text_relas(s, shoff, shnum, etype),
          };
        }
      }
    }
  }
}

/// Print one leaf verdict line (and its errors); returns ok-p.
// effects: !io
[[nodiscard]] bool xcl_report(std::string arch, std::string sym, auto r, int64_t size) {
  if (al_truthy(al_at_c<0>(r))) {
    (void)(al_print(al_cat("CT-LEAF PASS ", arch, " ", sym, ": ", al_str(al_at_c<2>(r)), " insns, ", al_str(size), " B, ", al_str(al_at_c<3>(r)), " verdict branch(es)")));
  } else {
    (void)(al_print(al_cat("CT-LEAF FAIL ", arch, " ", sym, ": ", al_str(xav_list_len(al_at_c<1>(r))), " violation(s)")));
    (void)(xcl_print_all(al_at_c<1>(r)));
  }
  return al_truthy(al_at_c<0>(r));
}

/// Audit each name of names found in syms; missing names fail when required.
// effects: !io
[[nodiscard]] std::pair<bool, int64_t> xcl_run_syms(std::string s, std::string arch, auto syms, auto asym, auto relas, auto names, bool req, bool ok, int64_t cnt) {
  if (al_is_null(names)) {
    return std::pair<bool, int64_t>{ok, cnt};
  } else {
    const auto nm = al_head(names);
    const auto e = al_get(syms, al_head(names));
    if (al_is_null(e)) {
      if (req) {
        (void)(al_print(al_cat("CT-LEAF FAIL ", arch, " ", nm, ": symbol not found")));
        return xcl_run_syms(s, arch, syms, asym, relas, al_tail(names), req, false, cnt);
      } else {
        return xcl_run_syms(s, arch, syms, asym, relas, al_tail(names), req, ok, cnt);
      }
    } else if (al_eq(e, al_sym("dup"))) {
      (void)(al_print(al_cat("CT-LEAF FAIL ", arch, " ", nm, ": duplicate executable symbol definitions")));
      return xcl_run_syms(
        s,
        arch,
        syms,
        asym,
        relas,
        al_tail(names),
        req,
        false,
        al_fx_add(cnt, int64_t{1})
      );
    } else if (al_eq(e, al_sym("bad"))) {
      (void)(al_print(al_cat("CT-LEAF FAIL ", arch, " ", nm, ": symbol failed executable PT_LOAD/section validation")));
      return xcl_run_syms(
        s,
        arch,
        syms,
        asym,
        relas,
        al_tail(names),
        req,
        false,
        al_fx_add(cnt, int64_t{1})
      );
    } else {
      const auto pol = [&]() -> AlVal {
        const auto p = xcl_policy(arch, nm);
        if (al_is_null(p)) {
          return std::vector<AlVal>{int64_t{2}, int64_t{0}};
        } else {
          return p;
        }
      }();
      const auto r = xcl_audit_ex(s, al_at_c<0>(e), al_at_c<2>(e), al_at_c<1>(e), arch, nm, pol, asym, relas);
      return xcl_run_syms(
        s,
        arch,
        syms,
        asym,
        relas,
        al_tail(names),
        req,
        (xcl_report(arch, nm, r, al_at_c<2>(e)) && ok),
        al_fx_add(cnt, int64_t{1})
      );
    }
  }
}

/// --ct-leaf <elf>: audit every known leaf present (and every --leaf name, which must be present). True on success.
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xcl_run_elf(std::string path, auto want) {
  const auto rf = al_try([=]() -> std::string {
    return al_read_file(path);
  });
  if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
    (void)(al_print(al_cat("CT-LEAF FAIL ", path, ": read error: ", al_str(al_if(al_is_vec(rf), [&]() { return al_at_c<1>(rf); }, [&]() { return rf; })))));
    return false;
  } else {
    const auto s = al_at_c<1>(rf);
    const auto pe = xcl_elf(s);
    if (al_is_str(pe)) {
      (void)(al_print(al_cat("CT-LEAF FAIL ", path, ": ", pe)));
      return false;
    } else {
      const auto arch = al_at_c<0>(pe);
      const auto syms = al_at_c<1>(pe);
      const auto relas = al_at_c<2>(pe);
      const auto want_sh = al_if((al_is_vec(relas) && (al_at_c<0>(relas) == int64_t{1})), [&]() { return al_at_c<1>(relas); }, [&]() { return int64_t{-1}; });
      const auto asym = xcl_addr_sym_map_sec(syms, want_sh);
      const auto r = [&]() -> AlVal {
        if (al_is_null(want)) {
          return xcl_run_syms(
            s,
            arch,
            syms,
            asym,
            relas,
            xcl_known_leaves(arch),
            false,
            true,
            int64_t{0}
          );
        } else {
          return xcl_run_syms(s, arch, syms, asym, relas, want, true, true, int64_t{0});
        }
      }();
      (void)(al_print(al_cat("CT-LEAF SUMMARY ", arch, " ", path, ": ", al_str(al_tail(r)), " leaves audited, ", (al_truthy(al_head(r)) ? "all pass" : "FAIL"))));
      return (al_truthy(al_head(r)) && (al_tail(r) > int64_t{0}));
    }
  }
}

/// --ct-leaf-hex <hex>: audit a raw instruction stream for arch under the policy of leaf name nm (default: pointer
/// arguments, no verdict branches). True on success.
// effects: !io
[[nodiscard]] bool xcl_run_hex(std::string hex, std::string arch, auto nm) {
  const auto code = xcl_unhex(hex, int64_t{0}, nullptr);
  if (al_is_null(code) || (al_len(code) == int64_t{0})) {
    (void)(al_print("CT-LEAF FAIL hex: malformed or empty hex stream"));
    return false;
  } else {
    const auto name = al_if(al_is_null(nm), [&]() { return "hex"; }, [&]() { return nm; });
    const auto pol = [&]() -> AlVal {
      const auto p = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return xcl_policy(arch, al_narrow<std::string>(nm)); });
      if (al_is_null(p)) {
        return std::vector<AlVal>{int64_t{2}, int64_t{0}};
      } else {
        return p;
      }
    }();
    return xcl_report(
      arch,
      name,
      xcl_audit(code, int64_t{0}, al_len(code), int64_t{4194304}, arch, name, pol),
      al_len(code)
    );
  }
}

