// [Alien pure view (cpp) | 161 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_opt_l_sr_high(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto op, auto opstr, auto c2, auto args, auto facts, auto isrc, auto attrs, auto ins, auto sub_chg, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_val_bits(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_fix_word(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto op, auto args, auto facts, auto isrc, auto attrs, auto ins, auto sub_chg, auto fit61_m);
[[nodiscard]] AlVal xa_air_opt_l_sr_f64_load(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto args, auto ins, auto fit61_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_unsigned_divrem(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_signed_divrem(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_binop(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_compare(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto isrc, auto attrs, auto ins, auto fit61_m);
[[nodiscard]] AlVal xa_air_opt_l_sr_select(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto ins, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_zext(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_opt_l_sr_sext(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc_keep, auto nchg_keep, auto d0, auto args, auto fit61_m, auto alloc_m, auto fstore1);
[[nodiscard]] AlVal xa_air_dbp_inst_tgts_is(auto insts, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_dbp_keep_list(auto ps, auto used_m, auto acc, auto any_drop);
[[nodiscard]] AlVal xa_air_dbp_rw_blks(auto blks, int64_t b, int64_t nb, auto drop_m, auto acc);
[[nodiscard]] AlVal xa_air_uiv_in_ops(auto ops, int64_t b, auto hname, int64_t pos, auto acc);
[[nodiscard]] AlVal xa_air_uiv_chk_blks(auto blks, int64_t b, int64_t nb, auto iv, auto iv_bits, auto back_var, auto valtbl, auto step_op, auto sub8_m, auto cmps, auto sars);
[[nodiscard]] AlVal xa_air_uiv_ops_mention_p(auto ops, auto v1, auto v2);
[[nodiscard]] AlVal xa_air_uiv_chk_insts(auto insts, int64_t i, int64_t n, auto iv, auto iv_bits, auto back_var, auto valtbl, auto blks, auto step_op, auto sub8_m, auto cmps, auto sars);
[[nodiscard]] AlVal xa_air_uiv_any_in_ops_p(auto ops, auto vs);
[[nodiscard]] AlVal xa_air_uiv_chk_sub8_insts(auto insts, int64_t i, int64_t n, auto sub8_m, auto sar_m);
[[nodiscard]] AlVal xa_air_uiv_su_insts(auto insts, int64_t i, int64_t n, auto vn, auto allow_dst);
[[nodiscard]] AlVal xa_air_uiv_bp_idx(auto ps, auto nm, int64_t i);
[[nodiscard]] AlVal xa_air_uiv_rw_tops(auto ops, auto hname, int64_t pos, auto new_op, auto acc);
[[nodiscard]] AlVal xa_air_uiv_fact_refs_is(auto insts, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_uiv_fresh_names_p(auto iv, auto lims, auto valtbl);
[[nodiscard]] AlVal xa_air_uiv_fresh_lims_p(auto iv, auto lims, int64_t k, auto valtbl);
[[nodiscard]] AlVal xa_air_uiv_find_vbits(auto insts, int64_t i, int64_t n, auto iv);
[[nodiscard]] AlVal xa_air_uiv_build_cmps(auto cmps, auto pre_bid, auto hbid, auto blks, auto valtbl, auto acc);
[[nodiscard]] AlVal xa_air_uiv_apply(auto fn, auto blks, auto hbid, auto pre_bid, auto back_bid, auto pos, auto iv, auto iv_bits, auto init_op, auto add_var, auto step_src, auto back_var, auto sub8_m, auto sar_m, auto lim_r);
[[nodiscard]] AlVal xa_air_uiv_emit_lims(auto lims, auto iv, int64_t k, auto pre_rev, auto cmp_m);
[[nodiscard]] AlVal xa_air_uiv_rw_blks(auto blks, int64_t b, int64_t nb, auto hbid, auto pre_bid, auto back_bid, auto hname, auto pos, auto pre_insts, auto init_u, auto iv_u, auto iv_bits, auto add_var, auto step_u, auto back_var, auto sub8_m, auto sar_m, auto cmp_m, auto acc);
[[nodiscard]] AlVal xa_air_uiv_scan_blks(auto fn, auto blks, int64_t b, int64_t nb, auto valtbl, auto inst_tgts);
[[nodiscard]] AlVal xa_air_uiv_scan_ps(auto fn, auto blks, auto hbid, auto pre_bid, int64_t p, int64_t np, auto valtbl);
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_merge_bps(auto ti, auto bps, auto eargs, auto st, int64_t j, auto bmap);
[[nodiscard]] AlVal xa_air_sroa_st_reads_blks(auto blocks, auto b, auto nb, auto op, auto vn);
[[nodiscard]] AlVal xa_air_sroa_st_reads_insts(auto insts, auto i, auto op, auto vn);
[[nodiscard]] AlVal xa_air_opt_st_hcheck_bp_check();
[[nodiscard]] AlVal xa_air_wproof_st_fails(auto cs, auto acc);

/// Tag-0 & constant-i64 helpers
/// Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
[[nodiscard]] AlVal xa_air_opt_l_op_tag0_p(auto opnd, auto tag0_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("imm-i"))) {
      return (al_mod(al_nth(int64_t{1}, opnd), int64_t{8}) == int64_t{0});
    } else if (al_eq(tag, al_sym("var"))) {
      return al_has(tag0_m, al_nth(int64_t{1}, opnd));
    } else {
      return nullptr;
    }
  }
}

/// Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1.
[[nodiscard]] AlVal xa_air_opt_u64_pow2_exp_loop(auto n, auto p, auto k) {
  if (k > int64_t{63}) {
    return int64_t{-1};
  } else if (n == p) {
    return k;
  } else if (n < p) {
    return int64_t{-1};
  } else {
    return xa_air_opt_u64_pow2_exp_loop(n, (p * int64_t{2}), al_fx_add(k, int64_t{1}));
  }
}

/// Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction.
[[nodiscard]] AlVal xa_air_opt_u64_pow2_exp(auto n) {
  if ((!al_is_int(n)) || al_is_f64(n) || (n < int64_t{2})) {
    return int64_t{-1};
  } else {
    return xa_air_opt_u64_pow2_exp_loop(n, int64_t{2}, int64_t{1});
  }
}

/// Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis.
[[nodiscard]] AlVal xa_air_opt_ceil_log2_pair(auto d, auto p, auto k) {
  if (d < p) {
    return al_cons(k, p);
  } else {
    return xa_air_opt_ceil_log2_pair(d, (p * int64_t{2}), al_fx_add(k, int64_t{1}));
  }
}

/// Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding.
[[nodiscard]] AlVal xa_air_opt_u64_wrap(auto n) {
  if (n < int64_t{0}) {
    return (n + al_big_int("18446744073709551616"));
  } else {
    return n;
  }
}

/// Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range.
[[nodiscard]] AlVal xa_air_opt_i64_wrap(auto n) {
  if (n >= al_big_int("9223372036854775808")) {
    return (n - al_big_int("18446744073709551616"));
  } else {
    return n;
  }
}

/// Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl.
[[nodiscard]] AlVal xa_air_opt_fresh_var(auto pfx, auto id, auto valtbl) {
  const auto cand = al_cat(pfx, al_str(id));
  if ((!al_is_null(valtbl)) && al_has(valtbl, cand)) {
    return xa_air_opt_fresh_var(pfx, al_fx_add(id, int64_t{1}), valtbl);
  } else {
    return al_cons(cand, al_fx_add(id, int64_t{1}));
  }
}

/// Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns.
[[nodiscard]] AlVal xa_air_opt_val_kind(auto opnd, auto def_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("imm-nil"))) {
      return al_sym("k-nil");
    } else if (al_eq(tag, al_sym("imm-t")) ||
      al_eq(tag, al_sym("imm-sym")) ||
      al_eq(tag, al_sym("imm-i")) ||
      al_eq(tag, al_sym("imm-f")) ||
      al_eq(tag, al_sym("imm-str")) ||
      al_eq(tag, al_sym("imm-data"))) {
      return al_sym("k-non-nil");
    } else if (al_eq(tag, al_sym("var"))) {
      const auto d = al_get(def_m, al_nth(int64_t{1}, opnd));
      if (al_is_null(d)) {
        return nullptr;
      } else if (al_eq(al_head(d), al_sym("const-nil"))) {
        return al_sym("k-nil");
      } else if (al_eq(al_head(d), al_sym("const-fix")) ||
        al_eq(al_head(d), al_sym("const-non-nil")) ||
        al_eq(al_head(d), al_sym("fix-word"))) {
        return al_sym("k-non-nil");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test.
[[nodiscard]] AlVal xa_air_opt_match_eq7_var(auto opstr, auto args) {
  if ((al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args)))) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(a1) == int64_t{7})) {
      return xa_air_v_op_arg1(a0);
    } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(a0) == int64_t{7})) {
      return xa_air_v_op_arg1(a1);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map.
[[nodiscard]] AlVal xa_air_opt_l_op_const_i64(auto opnd, auto ci64_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("imm-i"))) {
      return al_cons(true, al_nth(int64_t{1}, opnd));
    } else if (al_eq(tag, al_sym("var"))) {
      return xa_sb_get(al_nth(int64_t{1}, opnd), ci64_m);
    } else {
      return nullptr;
    }
  }
}

/// Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift).
[[nodiscard]] AlVal xa_air_opt_l_eval_bin(auto opstr, auto a, auto b) {
  if (!(al_truthy(xa_air_l_fixnum_fits(a)) && al_truthy(xa_air_l_fixnum_fits(b)))) {
    return xa_air_opt_l_eval_bin64(opstr, a, b);
  } else if (al_equal(opstr, "l.add")) {
    const auto r = (a + b);
    return al_cons(true, al_if(al_truthy(xa_air_l_fixnum_fits(r)), [&]() { return r; }, [&]() { return xa_air_opt_kb_wrap(r); }));
  } else if (al_equal(opstr, "l.sub")) {
    const auto r = (a - b);
    return al_cons(true, al_if(al_truthy(xa_air_l_fixnum_fits(r)), [&]() { return r; }, [&]() { return xa_air_opt_kb_wrap(r); }));
  } else if (al_equal(opstr, "l.mul")) {
    const auto r = (a * b);
    return al_cons(true, al_if(al_truthy(xa_air_l_fixnum_fits(r)), [&]() { return r; }, [&]() { return xa_air_opt_kb_wrap(r); }));
  } else if (al_equal(opstr, "l.and")) {
    return al_cons(true, (a & b));
  } else if (al_equal(opstr, "l.or")) {
    return al_cons(true, (a | b));
  } else if (al_equal(opstr, "l.xor")) {
    return al_cons(true, (a ^ b));
  } else if (al_equal(opstr, "l.sar")) {
    return al_cons(true, al_shr(a, (b & int64_t{63})));
  } else if (al_equal(opstr, "l.shr")) {
    if (a >= int64_t{0}) {
      return al_cons(true, al_shr(a, (b & int64_t{63})));
    } else {
      return xa_air_opt_l_eval_bin64(opstr, a, b);
    }
  } else if (al_equal(opstr, "l.shl")) {
    const auto s = (b & int64_t{63});
    if (s == int64_t{0}) {
      return al_cons(true, a);
    } else if (a == int64_t{0}) {
      return al_cons(true, int64_t{0});
    } else if (s > int64_t{60}) {
      return xa_air_opt_l_eval_bin64(opstr, a, b);
    } else {
      const auto r = (a * xa_air_opt_pow2_val(s, int64_t{1}));
      if (al_truthy(xa_air_l_fixnum_fits(r))) {
        return al_cons(true, r);
      } else {
        return xa_air_opt_l_eval_bin64(opstr, a, b);
      }
    }
  } else {
    return nullptr;
  }
}

/// Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants.
[[nodiscard]] AlVal xa_air_opt_l_eval_cmp(auto opstr, auto a, auto b) {
  if (al_equal(opstr, "l.eq")) {
    return al_cons(true, (a == b));
  } else if (al_equal(opstr, "l.ne")) {
    return al_cons(true, (!(a == b)));
  } else if (al_equal(opstr, "l.lt")) {
    return al_cons(true, (a < b));
  } else if (al_equal(opstr, "l.le")) {
    return al_cons(true, (a <= b));
  } else if (al_equal(opstr, "l.gt")) {
    return al_cons(true, (a > b));
  } else if (al_equal(opstr, "l.ge")) {
    return al_cons(true, (a >= b));
  } else if (al_equal(opstr, "l.ult")) {
    return al_cons(true, xa_air_opt_u64_lt(a, b));
  } else if (al_equal(opstr, "l.ule")) {
    return al_cons(true, al_or((a == b), [&]() -> AlVal { return xa_air_opt_u64_lt(a, b); }));
  } else if (al_equal(opstr, "l.ugt")) {
    return al_cons(true, xa_air_opt_u64_lt(b, a));
  } else if (al_equal(opstr, "l.uge")) {
    return al_cons(true, al_or((a == b), [&]() -> AlVal { return xa_air_opt_u64_lt(b, a); }));
  } else {
    return nullptr;
  }
}

/// Returns the static boolean truth value for reflexive integer comparisons (x op x).
[[nodiscard]] AlVal xa_air_opt_l_same_cmp_truth(auto opstr) {
  if (al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.uge")) {
    return al_cons(true, true);
  } else if (al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ugt")) {
    return al_cons(true, nullptr);
  } else {
    return nullptr;
  }
}

/// Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false.
[[nodiscard]] AlVal xa_air_opt_l_b1_fold_inst(auto dsts, auto src, auto attrs, auto truth_p) {
  const auto rhs = al_if(al_truthy(truth_p), [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})); }, [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})); });
  return xa_air_mk_inst(dsts, "l.eq", rhs, nullptr, src, attrs);
}

/// Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits.
[[nodiscard]] AlVal xa_air_opt_l_val_has_fix_p(auto opnd, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto ent = xa_air_v_val_entry(vn, valtbl);
    if (al_is_null(ent)) {
      return nullptr;
    } else if (al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ent), "fix"))) {
      return true;
    } else {
      const auto op0 = al_nth(int64_t{5}, ent);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      return al_or(
        al_equal(op, "l.fix.word"),
        [&]() -> AlVal {
          return al_and(
            (al_equal(op, "h.refine") || al_equal(op, "h.check")),
            [&]() -> AlVal {
              return xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, AlMap{}, int64_t{0});
            }
          );
        }
      );
    }
  }
}

/// Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction.
[[nodiscard]] AlVal xa_air_opt_l_bin_op_p(auto opstr) {
  if ((al_len(opstr) < int64_t{3}) || (!(al_at_c<0>(opstr) == int64_t{108}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(opstr);
    if (c2 == int64_t{97}) {
      return (al_equal(opstr, "l.add") || al_equal(opstr, "l.and"));
    } else if (c2 == int64_t{109}) {
      return al_equal(opstr, "l.mul");
    } else if (c2 == int64_t{111}) {
      return al_equal(opstr, "l.or");
    } else if (c2 == int64_t{115}) {
      return (al_equal(opstr, "l.sub") ||
        al_equal(opstr, "l.shl") ||
        al_equal(opstr, "l.sar") ||
        al_equal(opstr, "l.shr"));
    } else if (c2 == int64_t{120}) {
      return al_equal(opstr, "l.xor");
    } else {
      return nullptr;
    }
  }
}

/// Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes.
[[nodiscard]] AlVal xa_air_opt_l_cmp_op_p(auto opstr) {
  if ((al_len(opstr) < int64_t{3}) || (!(al_at_c<0>(opstr) == int64_t{108}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(opstr);
    if (c2 == int64_t{101}) {
      return al_equal(opstr, "l.eq");
    } else if (c2 == int64_t{103}) {
      return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
    } else if (c2 == int64_t{108}) {
      return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
    } else if (c2 == int64_t{110}) {
      return al_equal(opstr, "l.ne");
    } else if (c2 == int64_t{117}) {
      return (al_equal(opstr, "l.ult") ||
        al_equal(opstr, "l.ule") ||
        al_equal(opstr, "l.ugt") ||
        al_equal(opstr, "l.uge"));
    } else {
      return nullptr;
    }
  }
}

/// Identify comparison results that the native backends already materialize as full-width 0 or 1.
[[nodiscard]] AlVal xa_air_opt_l_cmp_result_p(auto op, auto valtbl) {
  return al_and(
    al_eq(xa_air_v_op_tag(op), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto def_op = al_str(al_nth(int64_t{5}, xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl)));
        return al_or(xa_air_opt_l_cmp_op_p(def_op), [&]() -> AlVal { return al_equal(def_op, "l.fcmp"); });
      }();
    }
  );
}

/// Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
/// including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
[[nodiscard]] AlVal xa_air_opt_l_unmask_shift_count(auto op, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return op;
  } else {
    const auto ent = xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl);
    if (!(al_equal(al_str(al_nth(int64_t{5}, ent)), "l.and"))) {
      return op;
    } else {
      const auto blk = xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ent));
      const auto ins = xa_air_v_inst_at(xa_air_blk_insts(blk), al_nth(int64_t{4}, ent));
      const auto args = xa_air_inst_args(ins);
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      if (al_equal(a, sexp(al_sym("imm-i"), int64_t{63}))) {
        return b;
      } else if (al_equal(b, sexp(al_sym("imm-i"), int64_t{63}))) {
        return a;
      } else {
        return op;
      }
    }
  }
}

/// Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned.
[[nodiscard]] AlVal xa_air_opt_remove_nearby_block(auto ord, auto bid, auto budget, auto prefix) {
  if (al_is_null(ord) || (budget == int64_t{0})) {
    return nullptr;
  } else if (al_head(ord) == bid) {
    return al_cons(true, xa_rev_prepend(prefix, al_tail(ord)));
  } else {
    return xa_air_opt_remove_nearby_block(
      al_tail(ord),
      bid,
      al_fx_sub(budget, int64_t{1}),
      al_cons(al_head(ord), prefix)
    );
  }
}

/// Recognize a hot single-block loop whose body can fall through to the condition.
/// Leave the exit immediately after the condition so the only loop branch is the backedge.
[[nodiscard]] AlVal xa_air_opt_loop_layout_body(auto head, auto ord, auto blks, auto bmap) {
  const auto term = xa_air_blk_term(head);
  const auto args = xa_air_term_args(term);
  const auto take = al_nth(int64_t{1}, args);
  if (al_equal(al_str(xa_air_term_op(term)), "br") && al_is_null(xa_air_v_op_arg2(take))) {
    const auto body_id = al_get(bmap, xa_air_v_op_arg1(take));
    const auto exit_id = al_get(bmap, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    const auto rest = al_if((al_is_null(body_id) || (body_id == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_opt_remove_nearby_block(ord, body_id, int64_t{8}, nullptr); });
    if (al_is_pair(al_tail(rest)) && al_equal(al_head(al_tail(rest)), exit_id)) {
      const auto body = xa_air_v_blk_at(blks, body_id);
      const auto attrs = xa_air_blk_attrs(body);
      const auto back = xa_air_blk_term(body);
      if (al_is_null(xa_air_blk_params(body)) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "cold")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "loop-header")))) &&
        al_equal(al_str(xa_air_term_op(back)), "jump") &&
        al_equal(xa_air_v_op_arg1(al_head(xa_air_term_args(back))), xa_air_blk_name(head))) {
        return al_cons(body_id, al_tail(rest));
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

/// Rotate native block layout while leaving every CFG edge and its copies in place.
/// Record new loop-body alignment in the returned map for the x86-64 emitter.
[[nodiscard]] AlVal xa_air_opt_loop_layout(auto ord, auto blks, auto bmap, auto acc, auto align_m) {
  if (al_is_null(ord)) {
    return al_cons(al_reverse(acc), align_m);
  } else {
    const auto bid = al_head(ord);
    const auto blk = xa_air_v_blk_at(blks, bid);
    const auto attrs = xa_air_blk_attrs(blk);
    const auto rot = [&]() -> AlVal {
      if ((bid > int64_t{0}) &&
        al_is_pair(attrs) &&
        al_truthy(xa_air_v_has_attr_p(attrs, "loop-header")) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "cold")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler"))))) {
        return xa_air_opt_loop_layout_body(blk, al_tail(ord), blks, bmap);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rot)) {
      return xa_air_opt_loop_layout(al_tail(ord), blks, bmap, al_cons(bid, acc), align_m);
    } else {
      const auto m = al_if(al_is_null(align_m), [&]() { return AlMap{}; }, [&]() { return align_m; });
      return xa_air_opt_loop_layout(
        al_tail(rot),
        blks,
        bmap,
        al_cons(bid, al_cons(al_head(rot), acc)),
        al_put(al_put(m, bid, al_sym("head")), al_head(rot), al_sym("body"))
      );
    }
  }
}

/// Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits.
[[nodiscard]] AlVal xa_air_opt_l_fact_fit61_p(auto f) {
  if (al_equal(f, "fix")) {
    return true;
  } else if (al_is_pair(f) &&
    al_equal(al_head(f), "range") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f)))) {
    return al_and(
      xa_air_l_fixnum_fits(al_nth(int64_t{1}, f)),
      [&]() -> AlVal {
        return xa_air_l_fixnum_fits(al_nth(int64_t{2}, f));
      }
    );
  } else {
    return nullptr;
  }
}

/// Checks whether any fact in a list proves an i64 value fits in signed 61 bits.
[[nodiscard]] AlVal xa_air_opt_l_facts_fit61_p(auto flist) {
  if (al_is_null(flist)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_fact_fit61_p(al_head(flist)))) {
    return true;
  } else {
    return xa_air_opt_l_facts_fit61_p(al_tail(flist));
  }
}

/// Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x.
[[nodiscard]] AlVal xa_air_opt_l_op_fit61_p(auto opnd, auto fit61_m, auto valtbl) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("imm-i"))) {
      return xa_air_l_fixnum_fits(al_nth(int64_t{1}, opnd));
    } else if (al_eq(tag, al_sym("var"))) {
      const auto vn = al_nth(int64_t{1}, opnd);
      return al_or(
        al_has(fit61_m, vn),
        [&]() -> AlVal {
          return xa_air_opt_l_facts_fit61_p(xa_air_v_val_facts(vn, valtbl));
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding.
[[nodiscard]] AlVal xa_air_opt_l_sr_kills_mem_p(auto ins) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_str(op);
  const auto info = xa_air_op_info(op);
  if (al_is_null(info)) {
    return true;
  } else {
    const auto eff = xa_air_opt_inst_eff_with_info(ins, info);
    return al_or(
      xa_air_v_any_call_op_p(opstr),
      [&]() -> AlVal {
        return (al_equal(opstr, "h.mv.call") ||
          al_equal(opstr, "l.alloc.fill") ||
          al_equal(opstr, "l.store") ||
          al_equal(opstr, "l.storex") ||
          al_equal(opstr, "l.store.wb") ||
          al_equal(opstr, "l.store.rel") ||
          al_equal(opstr, "l.store.sc") ||
          al_equal(opstr, "l.memcpy") ||
          al_equal(opstr, "l.memset") ||
          al_equal(opstr, "l.tc.store") ||
          al_equal(opstr, "v.store") ||
          al_equal(opstr, "l.cas") ||
          al_equal(opstr, "l.xchg") ||
          al_equal(opstr, "l.xadd") ||
          al_equal(opstr, "l.sys") ||
          al_equal(opstr, "h.arena.enter") ||
          al_equal(opstr, "h.arena.exit") ||
          al_equal(opstr, "h.catch.enter") ||
          al_equal(opstr, "h.catch.exit") ||
          ((!(al_equal(opstr, "l.alloc"))) && (!((eff & int64_t{130}) == int64_t{0}))));
      }
    );
  }
}

/// Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant.
[[nodiscard]] AlVal xa_air_opt_l_match_tag_valbits(auto x_op, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(x_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto dx = al_get(def_m, xa_air_v_op_arg1(x_op));
    if ((!al_is_null(dx)) &&
      al_eq(al_head(dx), al_sym("val-bits")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dx)), al_sym("var"))) {
      const auto dv = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, dx)));
      if ((!al_is_null(dv)) && al_eq(al_head(dv), al_sym("tag"))) {
        return al_cons(true, al_nth(int64_t{2}, dv));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit.
[[nodiscard]] AlVal xa_air_opt_l_match_add_imm(auto opstr, auto a0, auto a1, auto ca, auto cb, auto def_m) {
  if ((al_equal(opstr, "l.add") || al_equal(opstr, "l.sub")) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    (!al_is_null(cb)) &&
    al_is_int(al_tail(cb)) &&
    (!al_is_f64(al_tail(cb)))) {
    const auto da = al_get(def_m, xa_air_v_op_arg1(a0));
    if ((!al_is_null(da)) && al_eq(al_head(da), al_sym("add-imm"))) {
      const auto d1 = al_nth(int64_t{2}, da);
      const auto k2 = al_tail(cb);
      const auto comb = al_if(al_equal(opstr, "l.add"), [&]() { return (d1 + k2); }, [&]() { return (d1 - k2); });
      if ((comb >= int64_t{-2147483648}) && (comb <= int64_t{2147483647})) {
        return al_list(al_nth(int64_t{1}, da), comb);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.add") &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    (!al_is_null(ca)) &&
    al_is_int(al_tail(ca)) &&
    (!al_is_f64(al_tail(ca)))) {
    const auto db = al_get(def_m, xa_air_v_op_arg1(a1));
    if ((!al_is_null(db)) && al_eq(al_head(db), al_sym("add-imm"))) {
      const auto comb = (al_nth(int64_t{2}, db) + al_tail(ca));
      if ((comb >= int64_t{-2147483648}) && (comb <= int64_t{2147483647})) {
        return al_list(al_nth(int64_t{1}, db), comb);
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

/// Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding.
[[nodiscard]] AlVal xa_air_opt_l_match_f64_load(auto args, [[maybe_unused]] auto valtbl, auto def_m, auto fstore_m) {
  const auto mops = xa_air_v_mem_operands(args);
  const auto mty = al_nth(int64_t{0}, mops);
  const auto base_op = al_nth(int64_t{1}, mops);
  const auto off_op = al_nth(int64_t{2}, mops);
  if ((al_is_null(mty) || al_equal(al_str(mty), "f64")) &&
    al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(off_op), al_sym("imm-i"))) {
    const auto bname = xa_air_v_op_arg1(base_op);
    const auto loff = xa_air_v_op_arg1(off_op);
    const auto dh = al_get(fstore_m, bname);
    if ((!al_is_null(dh)) && (loff == al_head(dh))) {
      return al_tail(dh);
    } else {
      const auto dv = al_get(def_m, bname);
      if ((!al_is_null(dv)) &&
        al_eq(al_head(dv), al_sym("tag")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dv)), al_sym("var"))) {
        const auto th = al_get(fstore_m, xa_air_v_op_arg1(al_nth(int64_t{1}, dv)));
        if ((!al_is_null(th)) && ((loff + al_nth(int64_t{2}, dv)) == al_head(th))) {
          return al_tail(th);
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
}

/// Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding.
[[nodiscard]] AlVal xa_air_opt_l_update_fstore(auto args, auto valtbl, auto alloc_m) {
  if (al_is_null(alloc_m)) {
    return nullptr;
  } else {
    const auto mops = xa_air_v_mem_operands(args);
    const auto mty = al_nth(int64_t{0}, mops);
    const auto base_op = al_nth(int64_t{1}, mops);
    const auto off_op = al_nth(int64_t{2}, mops);
    const auto val_op = al_nth(int64_t{3}, mops);
    if ((al_is_null(mty) || al_equal(al_str(mty), "f64")) &&
      (!al_is_null(val_op)) &&
      al_equal(al_str(xa_air_v_op_type(val_op, valtbl)), "f64") &&
      al_eq(xa_air_v_op_tag(base_op), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(off_op), al_sym("imm-i")) &&
      al_has(alloc_m, xa_air_v_op_arg1(base_op))) {
      return al_put(AlMap{}, xa_air_v_op_arg1(base_op), al_cons(xa_air_v_op_arg1(off_op), val_op));
    } else {
      return nullptr;
    }
  }
}

/// Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata.
[[nodiscard]] AlVal xa_air_opt_l_copy_to_op(auto d0, auto rep_op, auto d0ty, auto valtbl, auto tag0_m, auto ci64_m, auto def_m, auto fit61_m, auto subst) {
  const auto is_var = al_eq(xa_air_v_op_tag(rep_op), al_sym("var"));
  const auto same_ty = al_and(
    is_var,
    [&]() -> AlVal {
      return al_equal(al_str(xa_air_v_op_type(rep_op, valtbl)), d0ty);
    }
  );
  const auto is_i64_imm = (al_equal(d0ty, "i64") && al_eq(xa_air_v_op_tag(rep_op), al_sym("imm-i")));
  const auto is_f64_imm = (al_equal(d0ty, "f64") && al_eq(xa_air_v_op_tag(rep_op), al_sym("imm-f")));
  const auto can_subst = al_or(
    same_ty,
    [&]() -> AlVal {
      return al_or(is_i64_imm, [&]() -> AlVal { return is_f64_imm; });
    }
  );
  const auto nsubst = al_if(al_truthy(can_subst), [&]() { return al_put(subst, d0, rep_op); }, [&]() { return subst; });
  const auto ntag0 = al_if((al_equal(d0ty, "i64") && al_truthy(xa_air_opt_l_op_tag0_p(rep_op, tag0_m))), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
  const auto rc = xa_air_opt_l_op_const_i64(rep_op, ci64_m);
  const auto nci64 = al_if((al_equal(d0ty, "i64") && (!al_is_null(rc))), [&]() { return al_put(ci64_m, d0, al_tail(rc)); }, [&]() { return ci64_m; });
  const auto ndef = [&]() -> AlVal {
    if (al_truthy(is_var)) {
      const auto d = al_get(def_m, xa_air_v_op_arg1(rep_op));
      if (al_is_null(d)) {
        return def_m;
      } else {
        return al_put(def_m, d0, d);
      }
    } else {
      return def_m;
    }
  }();
  const auto nfit = al_if((al_equal(d0ty, "i64") && al_truthy(xa_air_opt_l_op_fit61_p(rep_op, fit61_m, valtbl))), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
  return al_list(nsubst, ntag0, nci64, ndef, nfit);
}

/// Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
/// l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
[[nodiscard]] AlVal xa_air_opt_l_emit_udivrem_sr(auto is_rem, auto dsts, auto a0, auto d, auto facts, auto src, auto attrs, auto valtbl, auto tmp_id, auto acc) {
  const auto p2k = xa_air_opt_u64_pow2_exp(d);
  if (p2k >= int64_t{1}) {
    const auto nins = [&]() -> AlVal {
      if (al_truthy(is_rem)) {
        return xa_air_mk_inst(
          dsts,
          "l.and",
          al_list(a0, al_list(al_sym("imm-i"), (d - int64_t{1}))),
          facts,
          src,
          attrs
        );
      } else {
        return xa_air_mk_inst(
          dsts,
          "l.shr",
          al_list(a0, al_list(al_sym("imm-i"), p2k)),
          facts,
          src,
          attrs
        );
      }
    }();
    return al_cons(al_cons(nins, acc), tmp_id);
  } else {
    const auto lp = xa_air_opt_ceil_log2_pair(d, int64_t{2}, int64_t{1});
    const auto l = al_head(lp);
    const auto p_l = al_tail(lp);
    const auto s = al_fx_sub(l, int64_t{1});
    const auto p_s = al_div(p_l, int64_t{2});
    const auto w64 = al_big_int("18446744073709551616");
    const auto p64s = (w64 * p_s);
    const auto r2 = (d - al_mod(p64s, d));
    const auto nworst = ((w64 - int64_t{1}) - al_mod(w64, d));
    const auto use_2op = ((nworst * r2) < p64s);
    const auto qr = al_if(al_truthy(is_rem), [&]() { return xa_air_opt_fresh_var("_sr_q_", tmp_id, valtbl); }, [&]() { return al_cons(nullptr, tmp_id); });
    const auto qv = al_head(qr);
    const auto id1 = al_tail(qr);
    const auto q_dsts = al_if(al_truthy(is_rem), [&]() { return al_list(al_list(qv, "i64")); }, [&]() { return dsts; });
    const auto q_facts = al_if(al_truthy(is_rem), [&]() { return nullptr; }, [&]() { return facts; });
    const auto q_attrs = al_if(al_truthy(is_rem), [&]() { return nullptr; }, [&]() { return attrs; });
    const auto qres = [&]() -> AlVal {
      if (al_truthy(use_2op)) {
        const auto m2 = (al_div(p64s, d) + int64_t{1});
        const auto tr1 = xa_air_opt_fresh_var("_sr_t_", id1, valtbl);
        const auto t1 = al_head(tr1);
        const auto id2 = al_tail(tr1);
        const auto i1 = xa_air_mk_inst(
          al_list(al_list(t1, "i64")),
          "l.umulh",
          al_list(a0, al_list(al_sym("imm-i"), m2)),
          nullptr,
          src,
          nullptr
        );
        const auto i2 = xa_air_mk_inst(
          q_dsts,
          "l.shr",
          al_list(al_list(al_sym("var"), t1), al_list(al_sym("imm-i"), s)),
          q_facts,
          src,
          q_attrs
        );
        return al_cons(al_cons(i2, al_cons(i1, acc)), id2);
      } else {
        const auto m1 = (al_div((w64 * (p_l - d)), d) + int64_t{1});
        const auto tr1 = xa_air_opt_fresh_var("_sr_t_", id1, valtbl);
        const auto t1 = al_head(tr1);
        const auto tr2 = xa_air_opt_fresh_var("_sr_t_", al_tail(tr1), valtbl);
        const auto t2 = al_head(tr2);
        const auto tr3 = xa_air_opt_fresh_var("_sr_t_", al_tail(tr2), valtbl);
        const auto t3 = al_head(tr3);
        const auto tr4 = xa_air_opt_fresh_var("_sr_t_", al_tail(tr3), valtbl);
        const auto t4 = al_head(tr4);
        const auto id2 = al_tail(tr4);
        const auto i1 = xa_air_mk_inst(
          al_list(al_list(t1, "i64")),
          "l.umulh",
          al_list(a0, al_list(al_sym("imm-i"), m1)),
          nullptr,
          src,
          nullptr
        );
        const auto i2 = xa_air_mk_inst(
          al_list(al_list(t2, "i64")),
          "l.sub",
          al_list(a0, al_list(al_sym("var"), t1)),
          nullptr,
          src,
          nullptr
        );
        const auto i3 = xa_air_mk_inst(
          al_list(al_list(t3, "i64")),
          "l.shr",
          al_list(al_list(al_sym("var"), t2), al_list(al_sym("imm-i"), int64_t{1})),
          nullptr,
          src,
          nullptr
        );
        const auto i4 = xa_air_mk_inst(
          al_list(al_list(t4, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), t1), al_list(al_sym("var"), t3)),
          nullptr,
          src,
          nullptr
        );
        const auto i5 = xa_air_mk_inst(
          q_dsts,
          "l.shr",
          al_list(al_list(al_sym("var"), t4), al_list(al_sym("imm-i"), s)),
          q_facts,
          src,
          q_attrs
        );
        return al_cons(al_cons(i5, al_cons(i4, al_cons(i3, al_cons(i2, al_cons(i1, acc))))), id2);
      }
    }();
    if (!al_truthy(is_rem)) {
      return qres;
    } else {
      const auto qdr = xa_air_opt_fresh_var("_sr_qd_", al_tail(qres), valtbl);
      const auto qd = al_head(qdr);
      const auto ir1 = xa_air_mk_inst(
        al_list(al_list(qd, "i64")),
        "l.mul",
        al_list(al_list(al_sym("var"), qv), al_list(al_sym("imm-i"), d)),
        nullptr,
        src,
        nullptr
      );
      const auto ir2 = xa_air_mk_inst(
        dsts,
        "l.sub",
        al_list(a0, al_list(al_sym("var"), qd)),
        facts,
        src,
        attrs
      );
      return al_cons(al_cons(ir2, al_cons(ir1, al_head(qres))), al_tail(qdr));
    }
  }
}

/// Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d.
[[nodiscard]] AlVal xa_air_opt_sdiv_magic_loop(auto d, auto anc, auto p, auto p2) {
  const auto r = al_mod(p2, d);
  const auto e = (d - r);
  if ((p >= int64_t{127}) || ((e * anc) < p2)) {
    return al_cons(al_fx_sub(p, int64_t{64}), al_div((p2 + e), d));
  } else {
    return xa_air_opt_sdiv_magic_loop(d, anc, al_fx_add(p, int64_t{1}), (p2 * int64_t{2}));
  }
}

/// Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor.
[[nodiscard]] AlVal xa_air_opt_sdiv_magic(auto d) {
  const auto h = al_big_int("9223372036854775808");
  const auto anc = ((h - int64_t{1}) - al_mod(h, d));
  return xa_air_opt_sdiv_magic_loop(d, anc, int64_t{64}, al_big_int("18446744073709551616"));
}

/// Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding.
[[nodiscard]] AlVal xa_air_opt_trunc_sdiv(auto a, auto d) {
  if (a >= int64_t{0}) {
    return al_div(a, d);
  } else {
    return (int64_t{0} - al_div((int64_t{0} - a), d));
  }
}

/// Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding.
[[nodiscard]] AlVal xa_air_opt_trunc_srem(auto a, auto d) {
  if (a >= int64_t{0}) {
    return al_mod(a, d);
  } else {
    return (int64_t{0} - al_mod((int64_t{0} - a), d));
  }
}

/// Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
/// sign-correction sequences (with a - q*d subtraction for remainder).
[[nodiscard]] AlVal xa_air_opt_l_emit_sdivrem_sr(auto is_rem, auto dsts, auto a0, auto d, auto facts, auto src, auto attrs, auto valtbl, auto tmp_id, auto acc) {
  const auto p2k = xa_air_opt_u64_pow2_exp(d);
  const auto qr = al_if(al_truthy(is_rem), [&]() { return xa_air_opt_fresh_var("_sr_sq_", tmp_id, valtbl); }, [&]() { return al_cons(nullptr, tmp_id); });
  const auto qv = al_head(qr);
  const auto id1 = al_tail(qr);
  const auto q_dsts = al_if(al_truthy(is_rem), [&]() { return al_list(al_list(qv, "i64")); }, [&]() { return dsts; });
  const auto q_facts = al_if(al_truthy(is_rem), [&]() { return nullptr; }, [&]() { return facts; });
  const auto q_attrs = al_if(al_truthy(is_rem), [&]() { return nullptr; }, [&]() { return attrs; });
  if (p2k >= int64_t{1}) {
    const auto qres = [&]() -> AlVal {
      if (p2k == int64_t{1}) {
        const auto tr1 = xa_air_opt_fresh_var("_sr_st_", id1, valtbl);
        const auto t1 = al_head(tr1);
        const auto tr2 = xa_air_opt_fresh_var("_sr_st_", al_tail(tr1), valtbl);
        const auto t2 = al_head(tr2);
        const auto id2 = al_tail(tr2);
        const auto i1 = xa_air_mk_inst(
          al_list(al_list(t1, "i64")),
          "l.shr",
          al_list(a0, al_list(al_sym("imm-i"), int64_t{63})),
          nullptr,
          src,
          nullptr
        );
        const auto i2 = xa_air_mk_inst(
          al_list(al_list(t2, "i64")),
          "l.add",
          al_list(a0, al_list(al_sym("var"), t1)),
          nullptr,
          src,
          nullptr
        );
        const auto i3 = xa_air_mk_inst(
          q_dsts,
          "l.sar",
          al_list(al_list(al_sym("var"), t2), al_list(al_sym("imm-i"), int64_t{1})),
          q_facts,
          src,
          q_attrs
        );
        return al_cons(al_cons(i3, al_cons(i2, al_cons(i1, acc))), id2);
      } else {
        const auto tr1 = xa_air_opt_fresh_var("_sr_st_", id1, valtbl);
        const auto t1 = al_head(tr1);
        const auto tr2 = xa_air_opt_fresh_var("_sr_st_", al_tail(tr1), valtbl);
        const auto t2 = al_head(tr2);
        const auto tr3 = xa_air_opt_fresh_var("_sr_st_", al_tail(tr2), valtbl);
        const auto t3 = al_head(tr3);
        const auto id2 = al_tail(tr3);
        const auto i1 = xa_air_mk_inst(
          al_list(al_list(t1, "i64")),
          "l.sar",
          al_list(a0, al_list(al_sym("imm-i"), int64_t{63})),
          nullptr,
          src,
          nullptr
        );
        const auto i2 = xa_air_mk_inst(
          al_list(al_list(t2, "i64")),
          "l.shr",
          al_list(
            al_list(al_sym("var"), t1),
            al_list(al_sym("imm-i"), al_fx_sub(int64_t{64}, p2k))
          ),
          nullptr,
          src,
          nullptr
        );
        const auto i3 = xa_air_mk_inst(
          al_list(al_list(t3, "i64")),
          "l.add",
          al_list(a0, al_list(al_sym("var"), t2)),
          nullptr,
          src,
          nullptr
        );
        const auto i4 = xa_air_mk_inst(
          q_dsts,
          "l.sar",
          al_list(al_list(al_sym("var"), t3), al_list(al_sym("imm-i"), p2k)),
          q_facts,
          src,
          q_attrs
        );
        return al_cons(al_cons(i4, al_cons(i3, al_cons(i2, al_cons(i1, acc)))), id2);
      }
    }();
    if (!al_truthy(is_rem)) {
      return qres;
    } else {
      const auto qdr = xa_air_opt_fresh_var("_sr_sqd_", al_tail(qres), valtbl);
      const auto qd = al_head(qdr);
      const auto ir1 = xa_air_mk_inst(
        al_list(al_list(qd, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), qv), al_list(al_sym("imm-i"), p2k)),
        nullptr,
        src,
        nullptr
      );
      const auto ir2 = xa_air_mk_inst(
        dsts,
        "l.sub",
        al_list(a0, al_list(al_sym("var"), qd)),
        facts,
        src,
        attrs
      );
      return al_cons(al_cons(ir2, al_cons(ir1, al_head(qres))), al_tail(qdr));
    }
  } else {
    const auto mg = xa_air_opt_sdiv_magic(d);
    const auto s = al_head(mg);
    const auto ms = xa_air_opt_i64_wrap(al_tail(mg));
    const auto tr0 = xa_air_opt_fresh_var("_sr_sm_", id1, valtbl);
    const auto t0 = al_head(tr0);
    const auto id2 = al_tail(tr0);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(t0, "i64")),
      "l.mulh",
      al_list(a0, al_list(al_sym("imm-i"), ms)),
      nullptr,
      src,
      nullptr
    );
    const auto acc0 = al_cons(i0, acc);
    const auto fix_pair = [&]() -> AlVal {
      if (ms < int64_t{0}) {
        const auto tr1 = xa_air_opt_fresh_var("_sr_sm_", id2, valtbl);
        const auto t1 = al_head(tr1);
        const auto ia = xa_air_mk_inst(
          al_list(al_list(t1, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), t0), a0),
          nullptr,
          src,
          nullptr
        );
        return al_list(t1, al_cons(ia, acc0), al_tail(tr1));
      } else {
        return al_list(t0, acc0, id2);
      }
    }();
    const auto v1 = al_nth(int64_t{0}, fix_pair);
    const auto acc1 = al_nth(int64_t{1}, fix_pair);
    const auto id3 = al_nth(int64_t{2}, fix_pair);
    const auto sh_pair = [&]() -> AlVal {
      if (s > int64_t{0}) {
        const auto tr2 = xa_air_opt_fresh_var("_sr_sm_", id3, valtbl);
        const auto t2 = al_head(tr2);
        const auto ish = xa_air_mk_inst(
          al_list(al_list(t2, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), v1), al_list(al_sym("imm-i"), s)),
          nullptr,
          src,
          nullptr
        );
        return al_list(t2, al_cons(ish, acc1), al_tail(tr2));
      } else {
        return al_list(v1, acc1, id3);
      }
    }();
    const auto v2 = al_nth(int64_t{0}, sh_pair);
    const auto acc2 = al_nth(int64_t{1}, sh_pair);
    const auto id4 = al_nth(int64_t{2}, sh_pair);
    const auto trs = xa_air_opt_fresh_var("_sr_ss_", id4, valtbl);
    const auto ts = al_head(trs);
    const auto id5 = al_tail(trs);
    const auto isgn = xa_air_mk_inst(
      al_list(al_list(ts, "i64")),
      "l.shr",
      al_list(a0, al_list(al_sym("imm-i"), int64_t{63})),
      nullptr,
      src,
      nullptr
    );
    const auto iq = xa_air_mk_inst(
      q_dsts,
      "l.add",
      al_list(al_list(al_sym("var"), v2), al_list(al_sym("var"), ts)),
      q_facts,
      src,
      q_attrs
    );
    const auto qres = al_cons(al_cons(iq, al_cons(isgn, acc2)), id5);
    if (!al_truthy(is_rem)) {
      return qres;
    } else {
      const auto qdr = xa_air_opt_fresh_var("_sr_sqd_", al_tail(qres), valtbl);
      const auto qd = al_head(qdr);
      const auto ir1 = xa_air_mk_inst(
        al_list(al_list(qd, "i64")),
        "l.mul",
        al_list(al_list(al_sym("var"), qv), al_list(al_sym("imm-i"), d)),
        nullptr,
        src,
        nullptr
      );
      const auto ir2 = xa_air_mk_inst(
        dsts,
        "l.sub",
        al_list(a0, al_list(al_sym("var"), qd)),
        facts,
        src,
        attrs
      );
      return al_cons(al_cons(ir2, al_cons(ir1, al_head(qres))), al_tail(qdr));
    }
  }
}

/// Finds the b1 underlying an i64 zero-extension tested against a bit constant.
[[nodiscard]] AlVal xa_air_opt_l_match_zext_b1(auto op, auto a, auto b, auto ca, auto cb, auto def_m) {
  if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
    const auto rhs_const = ((!al_is_null(cb)) && al_eq(xa_air_v_op_tag(a), al_sym("var")));
    const auto lhs_const = ((!al_is_null(ca)) && al_eq(xa_air_v_op_tag(b), al_sym("var")));
    const auto d = [&]() -> AlVal {
      if (al_truthy(rhs_const)) {
        return al_get(def_m, xa_air_v_op_arg1(a));
      } else if (al_truthy(lhs_const)) {
        return al_get(def_m, xa_air_v_op_arg1(b));
      } else {
        return nullptr;
      }
    }();
    const auto k = al_if(al_truthy(rhs_const), [&]() { return cb; }, [&]() { return ca; });
    if (al_is_pair(d) &&
      al_eq(al_head(d), al_sym("zext-b1")) &&
      (!al_is_null(k)) &&
      ((al_tail(k) == int64_t{0}) || (al_tail(k) == int64_t{1}))) {
      return al_cons(al_nth(int64_t{1}, d), al_eq(al_equal(op, "l.eq"), (al_tail(k) == int64_t{1})));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit.
[[nodiscard]] AlVal xa_air_opt_l_sr_acc(auto insts, auto i, auto ins, auto acc, auto chg, auto new_chg) {
  if (al_truthy(chg)) {
    return al_cons(ins, acc);
  } else if (al_truthy(new_chg)) {
    return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
  } else {
    return nullptr;
  }
}

/// Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
/// tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
[[nodiscard]] AlVal xa_air_opt_l_sr_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext, auto tmp_id, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      al_nth(int64_t{0}, ext),
      tmp_id,
      chg,
      ((!(al_is_null(al_nth(int64_t{1}, ext)))) && al_has(al_nth(int64_t{1}, ext), "__hcase__"))
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, subst); });
    const auto sub_chg = (!(al_eq(ins, orig)));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto iop = xa_air_inst_op(ins);
    const auto iargs = xa_air_inst_args(ins);
    const auto ifacts = xa_air_inst_facts(ins);
    const auto isrc = xa_air_inst_src(ins);
    const auto iattrs = xa_air_inst_attrs(ins);
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto fit61_m = al_nth(int64_t{0}, ext);
    const auto alloc_m = al_nth(int64_t{1}, ext);
    const auto fstore_m = al_nth(int64_t{2}, ext);
    if (!al_is_str(d0)) {
      return xa_air_opt_l_sr_void_inst(
        insts,
        i,
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m,
        subst,
        ext,
        tmp_id,
        acc,
        chg,
        iop,
        iargs,
        ifacts,
        isrc,
        iattrs,
        ins,
        sub_chg,
        fit61_m,
        alloc_m,
        fstore_m
      );
    } else {
      const auto op = iop;
      const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
      const auto olen = al_len(opstr);
      const auto c0 = al_if((olen >= int64_t{3}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
      const auto c2 = al_if((olen >= int64_t{3}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
      const auto args0 = iargs;
      const auto count0 = [&]() -> AlVal {
        if ((c0 == int64_t{108}) &&
          (c2 == int64_t{115}) &&
          (al_equal(opstr, "l.shl") || al_equal(opstr, "l.shr") || al_equal(opstr, "l.sar"))) {
          return al_nth(int64_t{1}, args0);
        } else {
          return nullptr;
        }
      }();
      const auto count1 = al_if(al_is_null(count0), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_unmask_shift_count(count0, valtbl, blocks); });
      const auto args = al_if(al_eq(count0, count1), [&]() { return args0; }, [&]() { return al_list(al_head(args0), xa_air_opt_subst_op(count1, subst)); });
      const auto facts = ifacts;
      const auto attrs = iattrs;
      const auto sub_chg_2 = al_or(sub_chg, [&]() -> AlVal { return (!(al_eq(args, args0))); });
      const auto ins_2 = al_if(al_eq(args, args0), [&]() { return ins; }, [&]() { return xa_air_mk_inst(dsts, op, args, facts, isrc, attrs); });
      const auto fstore1 = al_if(((!al_is_null(fstore_m)) && al_truthy(xa_air_opt_l_sr_kills_mem_p(ins_2))), [&]() { return nullptr; }, [&]() { return fstore_m; });
      const auto ext1 = al_if(al_eq(fstore1, fstore_m), [&]() { return ext; }, [&]() { return al_list(fit61_m, alloc_m, fstore1); });
      const auto acc_keep = xa_air_opt_l_sr_acc(insts, i, ins_2, acc, chg, sub_chg_2);
      const auto nchg_keep = al_or(chg, [&]() -> AlVal { return sub_chg_2; });
      if (c0 == int64_t{104}) {
        return xa_air_opt_l_sr_high(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          op,
          opstr,
          c2,
          args,
          facts,
          isrc,
          attrs,
          ins_2,
          sub_chg_2,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if (!(c0 == int64_t{108})) {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep
        );
      } else if ((c2 == int64_t{118}) && al_equal(opstr, "l.val.bits") && al_is_pair(args)) {
        return xa_air_opt_l_sr_val_bits(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          args,
          facts,
          isrc,
          attrs,
          ins_2,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if ((c2 == int64_t{102}) && al_equal(opstr, "l.fix.word") && al_is_pair(args)) {
        return xa_air_opt_l_sr_fix_word(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          op,
          args,
          facts,
          isrc,
          attrs,
          ins_2,
          sub_chg_2,
          fit61_m
        );
      } else if ((c2 == int64_t{97}) && al_equal(opstr, "l.alloc")) {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          al_list(
            fit61_m,
            al_put(al_if(al_is_null(alloc_m), [&]() { return AlMap{}; }, [&]() { return alloc_m; }), d0, true),
            fstore1
          ),
          tmp_id,
          acc_keep,
          nchg_keep
        );
      } else if ((c2 == int64_t{116}) &&
        al_equal(opstr, "l.tag") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
        const auto ndef = al_put(def_m, d0, al_list(
          al_sym("tag"),
          al_nth(int64_t{0}, args),
          xa_air_v_op_arg1(al_nth(int64_t{1}, args))
        ));
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          ndef,
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep
        );
      } else if ((c2 == int64_t{108}) &&
        al_equal(opstr, "l.load") &&
        (!al_is_null(fstore1)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "f64") &&
        al_is_pair(args)) {
        return xa_air_opt_l_sr_f64_load(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          args,
          ins_2,
          fit61_m,
          fstore1
        );
      } else if ((c2 == int64_t{108}) &&
        al_equal(opstr, "l.load") &&
        al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_head(dsts)), "i64")) &&
        al_is_pair(al_tail(al_tail(args))) &&
        al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl))) {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          al_list(al_put(fit61_m, d0, true), alloc_m, fstore1),
          tmp_id,
          acc_keep,
          nchg_keep
        );
      } else if ((c2 == int64_t{108}) && al_equal(opstr, "l.loadx") && al_is_pair(args)) {
        const auto lxf0 = xa_air_opt_l_fold_loadx_inst(dsts, args, facts, isrc, attrs, ci64_m);
        const auto lxf = al_if(al_is_null(lxf0), [&]() { return xa_word_l_fold_loadx_add(dsts, args, facts, isrc, attrs, def_m); }, [&]() { return lxf0; });
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          al_if(al_is_null(lxf), [&]() { return acc_keep; }, [&]() { return xa_air_opt_l_sr_acc(insts, i, lxf, acc, chg, true); }),
          al_or(nchg_keep, [&]() -> AlVal { return (!al_is_null(lxf)); })
        );
      } else if ((c2 == int64_t{117}) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        (al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem") || al_equal(opstr, "l.umulh")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64")) {
        return xa_air_opt_l_sr_unsigned_divrem(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          opstr,
          args,
          facts,
          isrc,
          attrs,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if ((c2 == int64_t{115}) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64")) {
        return xa_air_opt_l_sr_signed_divrem(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          opstr,
          args,
          facts,
          isrc,
          attrs,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xa_air_opt_l_bin_op_p(opstr))) {
        return xa_air_opt_l_sr_binop(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          opstr,
          args,
          facts,
          isrc,
          attrs,
          ins_2,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if ((al_equal(opstr, "l.add.ovf") ||
          al_equal(opstr, "l.sub.ovf") ||
          al_equal(opstr, "l.mul.ovf")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        return xa_air_opt_l_sr_overflow(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          opstr,
          args,
          d0,
          dsts,
          ins_2,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xa_air_opt_l_cmp_op_p(opstr))) {
        return xa_air_opt_l_sr_compare(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          opstr,
          args,
          isrc,
          attrs,
          ins_2,
          fit61_m
        );
      } else if ((c2 == int64_t{115}) &&
        al_equal(opstr, "l.select") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return xa_air_opt_l_sr_select(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          args,
          ins_2,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if ((c2 == int64_t{122}) &&
        al_equal(opstr, "l.zext") &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args)) {
        return xa_air_opt_l_sr_zext(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc,
          chg,
          acc_keep,
          nchg_keep,
          d0,
          dsts,
          args,
          facts,
          isrc,
          attrs,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if ((c2 == int64_t{115}) &&
        al_equal(opstr, "l.sext") &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args)) {
        return xa_air_opt_l_sr_sext(
          insts,
          i,
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep,
          d0,
          args,
          fit61_m,
          alloc_m,
          fstore1
        );
      } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(args) &&
        (al_equal(opstr, "l.ctz") || al_equal(opstr, "l.not"))) {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          al_put(def_m, d0, al_list(
            (al_equal(opstr, "l.ctz") ? al_sym("ctz") : al_sym("not")),
            al_nth(int64_t{0}, args)
          )),
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep
        );
      } else {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          not_b1_m,
          def_m,
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep
        );
      }
    }
  }
}

/// Records high-level constant definitions and marks blocks containing h.case.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_high(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto op, auto opstr, auto c2, auto args, auto facts, auto isrc, auto attrs, auto ins, auto sub_chg, auto fit61_m, auto alloc_m, auto fstore1) {
  if ((c2 == int64_t{99}) && al_equal(opstr, "h.const") && al_is_pair(args)) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto atag = xa_air_v_op_tag(a0);
    if (al_eq(atag, al_sym("imm-i")) && al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))) {
      const auto nval = xa_air_v_op_arg1(a0);
      const auto nfacts = xa_air_opt_facts_add(facts, "fix");
      const auto fchg = (!(al_equal(nfacts, facts)));
      const auto nins = al_if(al_truthy(fchg), [&]() { return xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs); }, [&]() { return ins; });
      const auto ndef = al_put(def_m, d0, al_list(al_sym("const-fix"), nval));
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(
          insts,
          i,
          nins,
          acc,
          chg,
          al_or(sub_chg, [&]() -> AlVal { return fchg; })
        ),
        al_or(nchg_keep, [&]() -> AlVal { return fchg; })
      );
    } else if (al_eq(atag, al_sym("imm-nil"))) {
      const auto ndef = al_put(def_m, d0, al_list(al_sym("const-nil")));
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    } else if (al_eq(atag, al_sym("imm-t")) ||
      al_eq(atag, al_sym("imm-sym")) ||
      al_eq(atag, al_sym("imm-i")) ||
      al_eq(atag, al_sym("imm-f")) ||
      al_eq(atag, al_sym("imm-str")) ||
      al_eq(atag, al_sym("imm-data"))) {
      const auto ndef = al_put(def_m, d0, al_list(al_sym("const-non-nil")));
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    } else {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    }
  } else if ((c2 == int64_t{99}) && al_equal(opstr, "h.case")) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      al_list(
        fit61_m,
        al_put(al_if(al_is_null(alloc_m), [&]() { return AlMap{}; }, [&]() { return alloc_m; }), "__hcase__", true),
        fstore1
      ),
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  }
}

/// Folds fixnum and nil bit patterns and records facts for remaining l.val.bits.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_val_bits(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a0_is_var = al_eq(xa_air_v_op_tag(a0), al_sym("var"));
  const auto d = al_if(al_truthy(a0_is_var), [&]() { return al_get(def_m, xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
  if ((!al_is_null(d)) && al_eq(al_head(d), al_sym("fix-word"))) {
    const auto w_op = al_nth(int64_t{1}, d);
    const auto has_t0_attr = al_and(al_is_pair(al_tail(al_tail(d))), [&]() -> AlVal { return al_nth(int64_t{2}, d); });
    if (al_truthy(xa_air_opt_l_op_tag0_p(w_op, tag0_m)) || al_truthy(has_t0_attr)) {
      const auto cr = xa_air_opt_l_copy_to_op(d0, w_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
      const auto next = al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        cb1_m,
        not_b1_m,
        al_nth(int64_t{3}, cr),
        al_nth(int64_t{0}, cr),
        next,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
        true
      );
    } else {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_put(tag0_m, d0, true),
        ci64_m,
        cb1_m,
        not_b1_m,
        al_put(def_m, d0, al_list(al_sym("val-bits"), a0)),
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    }
  } else if ((!al_is_null(d)) &&
    al_eq(al_head(d), al_sym("select-val")) &&
    al_is_null(attrs) &&
    (!(al_is_null(xa_air_opt_l_fixword_tag0(al_nth(int64_t{2}, d), def_m, tag0_m)))) &&
    (!(al_is_null(xa_air_opt_l_fixword_tag0(al_nth(int64_t{3}, d), def_m, tag0_m))))) {
    const auto c_op = al_nth(int64_t{1}, d);
    const auto wa = xa_air_opt_l_fixword_tag0(al_nth(int64_t{2}, d), def_m, tag0_m);
    const auto wb = xa_air_opt_l_fixword_tag0(al_nth(int64_t{3}, d), def_m, tag0_m);
    const auto nins = xa_air_mk_inst(dsts, "l.select", al_list(c_op, wa, wb), facts, isrc, nullptr);
    const auto ndef = al_put(def_m, d0, al_list(al_sym("select-i64"), c_op, wa, wb));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_put(tag0_m, d0, true),
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if ((!al_is_null(d)) &&
    al_eq(al_head(d), al_sym("select-val")) &&
    al_is_null(attrs) &&
    al_truthy(xa_air_opt_l_diff_blk_p(al_nth(int64_t{2}, d), d0, valtbl)) &&
    al_truthy(xa_air_opt_l_diff_blk_p(al_nth(int64_t{3}, d), d0, valtbl))) {
    const auto c_op = al_nth(int64_t{1}, d);
    const auto sa = al_nth(int64_t{2}, d);
    const auto sb = al_nth(int64_t{3}, d);
    const auto tr1 = xa_air_opt_fresh_var("_sr_vb_", tmp_id, valtbl);
    const auto t1 = al_head(tr1);
    const auto tr2 = xa_air_opt_fresh_var("_sr_vb_", al_tail(tr1), valtbl);
    const auto t2 = al_head(tr2);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(t1, "i64")),
      "l.val.bits",
      al_list(sa),
      nullptr,
      isrc,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(t2, "i64")),
      "l.val.bits",
      al_list(sb),
      nullptr,
      isrc,
      nullptr
    );
    const auto i3 = xa_air_mk_inst(
      dsts,
      "l.select",
      al_list(c_op, al_list(al_sym("var"), t1), al_list(al_sym("var"), t2)),
      facts,
      isrc,
      nullptr
    );
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    const auto nacc = al_cons(i3, al_cons(i2, al_cons(i1, acc0)));
    const auto is_fix = al_or(
      xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_l_val_has_fix_p(sa, valtbl, blocks),
          [&]() -> AlVal {
            return xa_air_opt_l_val_has_fix_p(sb, valtbl, blocks);
          }
        );
      }
    );
    const auto ntag0 = al_if(al_truthy(is_fix), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto ndef = al_put(al_put(al_put(def_m, t1, al_list(al_sym("val-bits"), sa)), t2, al_list(al_sym("val-bits"), sb)), d0, al_list(
      al_sym("select-i64"),
      c_op,
      al_list(al_sym("var"), t1),
      al_list(al_sym("var"), t2)
    ));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      al_tail(tr2),
      nacc,
      true
    );
  } else if (((!al_is_null(d)) && al_eq(al_head(d), al_sym("const-fix"))) ||
    (!(al_is_null(xa_air_opt_l_hconst_fix(a0, valtbl, blocks))))) {
    const auto kv = al_if(((!al_is_null(d)) && al_eq(al_head(d), al_sym("const-fix"))), [&]() { return al_nth(int64_t{1}, d); }, [&]() { return xa_air_opt_l_hconst_fix(a0, valtbl, blocks); });
    const auto w = (kv * int64_t{8});
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), w), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), w));
    const auto nci64 = al_put(ci64_m, d0, w);
    const auto ntag0 = al_put(tag0_m, d0, true);
    const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(w)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-nil")) ||
    ((!al_is_null(d)) && al_eq(al_head(d), al_sym("const-nil")))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), int64_t{7}), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{7}));
    const auto nci64 = al_put(ci64_m, d0, int64_t{7});
    const auto nfit = al_put(fit61_m, d0, true);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_truthy(xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks))) {
    const auto rk = al_if(al_truthy(a0_is_var), [&]() { return xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(a0), valtbl)); }, [&]() { return nullptr; });
    if (!al_is_null(rk)) {
      const auto w = (rk * int64_t{8});
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(al_list(al_sym("imm-i"), w), al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), w));
      const auto nci64 = al_put(ci64_m, d0, w);
      const auto ntag0 = al_put(tag0_m, d0, true);
      const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(w)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        ntag0,
        nci64,
        cb1_m,
        not_b1_m,
        def_m,
        nsubst,
        al_list(nfit, alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    } else {
      const auto ntag0 = al_put(tag0_m, d0, true);
      const auto ndef = al_put(def_m, d0, al_list(al_sym("val-bits"), a0));
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        ntag0,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    }
  } else {
    const auto ndef = al_put(def_m, d0, al_list(al_sym("val-bits"), a0));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  }
}

/// Cancels a proven fixnum bit round-trip or records the l.fix.word definition.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_fix_word(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto op, auto args, auto facts, auto isrc, auto attrs, auto ins, auto sub_chg, auto fit61_m) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a0_is_var = al_eq(xa_air_v_op_tag(a0), al_sym("var"));
  const auto d = al_if(al_truthy(a0_is_var), [&]() { return al_get(def_m, xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
  if ((!al_is_null(d)) &&
    al_eq(al_head(d), al_sym("val-bits")) &&
    al_truthy(xa_air_opt_l_val_has_fix_p(al_nth(int64_t{1}, d), valtbl, blocks))) {
    const auto x_op = al_nth(int64_t{1}, d);
    const auto cr = xa_air_opt_l_copy_to_op(d0, x_op, "val", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (al_truthy(xa_air_opt_l_op_tag0_p(a0, tag0_m))) {
    const auto has_t0 = xa_air_opt_tags_has_p(attrs, "tag0");
    const auto nattrs = al_if(al_truthy(has_t0), [&]() { return attrs; }, [&]() { return xa_air_opt_attrs_set(attrs, "tag0", true); });
    const auto nins = al_if(al_truthy(has_t0), [&]() { return ins; }, [&]() { return xa_air_mk_inst(dsts, op, args, facts, isrc, nattrs); });
    const auto ndef = al_put(def_m, d0, al_list(al_sym("fix-word"), a0, true));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(
        insts,
        i,
        nins,
        acc,
        chg,
        al_or(sub_chg, [&]() -> AlVal { return (!al_truthy(has_t0)); })
      ),
      al_or(nchg_keep, [&]() -> AlVal { return (!al_truthy(has_t0)); })
    );
  } else {
    const auto ndef = al_put(def_m, d0, al_list(al_sym("fix-word"), a0, xa_air_opt_kd_attr_true_p(attrs, "tag0")));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  }
}

/// Forwards a tracked f64 box store to a matching load when available.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_f64_load(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto args, auto ins, auto fit61_m, auto fstore1) {
  const auto fwd = xa_air_opt_l_match_f64_load(args, valtbl, def_m, fstore1);
  if (al_is_null(fwd)) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else {
    const auto cr = xa_air_opt_l_copy_to_op(d0, fwd, "f64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  }
}

/// Folds or lowers unsigned division and remainder by supported positive constants.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_unsigned_divrem(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
  const auto cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
  const auto d = al_if(al_is_null(cb), [&]() { return nullptr; }, [&]() { return al_tail(cb); });
  const auto d_ok = ((!al_is_null(d)) &&
    al_is_int(d) &&
    (!al_is_f64(d)) &&
    (d > int64_t{0}) &&
    (d < al_big_int("18446744073709551616")));
  const auto is_rem = al_equal(opstr, "l.urem");
  if (al_equal(opstr, "l.umulh")) {
    return xa_word_l_sr_umulh_step(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc,
      chg,
      acc_keep,
      nchg_keep,
      d0,
      dsts,
      a0,
      a1,
      ca,
      cb,
      facts,
      isrc,
      attrs,
      fit61_m,
      alloc_m,
      fstore1
    );
  } else if (!al_truthy(d_ok)) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else if ((!al_is_null(ca)) &&
    al_is_int(al_tail(ca)) &&
    (!al_is_f64(al_tail(ca))) &&
    (xa_air_opt_u64_wrap(al_tail(ca)) >= int64_t{0}) &&
    (xa_air_opt_u64_wrap(al_tail(ca)) < al_big_int("18446744073709551616"))) {
    const auto ua = xa_air_opt_u64_wrap(al_tail(ca));
    const auto urv = al_if(al_truthy(is_rem), [&]() { return al_mod(ua, d); }, [&]() { return al_div(ua, d); });
    const auto rv = xa_air_opt_i64_wrap(urv);
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto ntag0 = al_if((al_mod(rv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(rv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (d == int64_t{1}) {
    if (al_truthy(is_rem)) {
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{0}));
      const auto nci64 = al_put(ci64_m, d0, int64_t{0});
      const auto ntag0 = al_put(tag0_m, d0, true);
      const auto nfit = al_put(fit61_m, d0, true);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        ntag0,
        nci64,
        cb1_m,
        not_b1_m,
        def_m,
        nsubst,
        al_list(nfit, alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    } else {
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(a0, al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      const auto cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        cb1_m,
        not_b1_m,
        al_nth(int64_t{3}, cr),
        al_nth(int64_t{0}, cr),
        al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    }
  } else {
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    const auto sr = xa_air_opt_l_emit_udivrem_sr(
      is_rem,
      dsts,
      a0,
      d,
      facts,
      isrc,
      attrs,
      valtbl,
      tmp_id,
      acc0
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      al_tail(sr),
      al_head(sr),
      true
    );
  }
}

/// Folds or lowers signed division and remainder by supported positive constants.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_signed_divrem(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
  const auto cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
  const auto d = al_if(al_is_null(cb), [&]() { return nullptr; }, [&]() { return xa_air_opt_i64_wrap(al_tail(cb)); });
  const auto d_ok = ((!al_is_null(d)) &&
    al_is_int(d) &&
    (!al_is_f64(d)) &&
    (d > int64_t{0}) &&
    (d < al_big_int("9223372036854775808")));
  const auto is_rem = al_equal(opstr, "l.srem");
  if (!al_truthy(d_ok)) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else if ((!al_is_null(ca)) && al_is_int(al_tail(ca)) && (!al_is_f64(al_tail(ca)))) {
    const auto sa = xa_air_opt_i64_wrap(al_tail(ca));
    const auto rv = al_if(al_truthy(is_rem), [&]() { return xa_air_opt_trunc_srem(sa, d); }, [&]() { return xa_air_opt_trunc_sdiv(sa, d); });
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto ntag0 = al_if((al_mod(rv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(rv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (d == int64_t{1}) {
    if (al_truthy(is_rem)) {
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{0}));
      const auto nci64 = al_put(ci64_m, d0, int64_t{0});
      const auto ntag0 = al_put(tag0_m, d0, true);
      const auto nfit = al_put(fit61_m, d0, true);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        ntag0,
        nci64,
        cb1_m,
        not_b1_m,
        def_m,
        nsubst,
        al_list(nfit, alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    } else {
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(a0, al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      const auto cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        cb1_m,
        not_b1_m,
        al_nth(int64_t{3}, cr),
        al_nth(int64_t{0}, cr),
        al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    }
  } else {
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    const auto sr = xa_air_opt_l_emit_sdivrem_sr(
      is_rem,
      dsts,
      a0,
      d,
      facts,
      isrc,
      attrs,
      valtbl,
      tmp_id,
      acc0
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      al_tail(sr),
      al_head(sr),
      true
    );
  }
}

/// Tracks tag0, defining operations, and fit61 on binops left unchanged.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_binop_facts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc_keep, auto nchg_keep, auto d0, auto opstr, auto fit61_m, auto alloc_m, auto fstore1, auto a0, auto a1, auto ca, auto cb) {
  const auto is_t0 = [&]() -> AlVal {
    if (al_equal(opstr, "l.shl")) {
      return al_or(
        al_and(
          (!al_is_null(cb)),
          [&]() -> AlVal {
            return al_and(
              xa_air_l_fixnum_fits(al_tail(cb)),
              [&]() -> AlVal {
                return ((al_tail(cb) & int64_t{63}) >= int64_t{3});
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xa_air_opt_l_op_tag0_p(a0, tag0_m);
        }
      );
    } else if (al_equal(opstr, "l.mul") || al_equal(opstr, "l.and")) {
      return al_or(
        xa_air_opt_l_op_tag0_p(a0, tag0_m),
        [&]() -> AlVal {
          return al_or(
            xa_air_opt_l_op_tag0_p(a1, tag0_m),
            [&]() -> AlVal {
              return (((!al_is_null(ca)) && (al_mod(al_tail(ca), int64_t{8}) == int64_t{0})) ||
                ((!al_is_null(cb)) && (al_mod(al_tail(cb), int64_t{8}) == int64_t{0})));
            }
          );
        }
      );
    } else if (al_equal(opstr, "l.add") ||
      al_equal(opstr, "l.sub") ||
      al_equal(opstr, "l.or") ||
      al_equal(opstr, "l.xor")) {
      return al_and(
        xa_air_opt_l_op_tag0_p(a0, tag0_m),
        [&]() -> AlVal {
          return xa_air_opt_l_op_tag0_p(a1, tag0_m);
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto ntag0 = al_if(al_truthy(is_t0), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
  const auto ndef = [&]() -> AlVal {
    if (al_equal(opstr, "l.shl") &&
      (!al_is_null(cb)) &&
      al_truthy(xa_air_l_fixnum_fits(al_tail(cb)))) {
      const auto sh = (al_tail(cb) & int64_t{63});
      if (sh == int64_t{3}) {
        return al_put(al_put(def_m, d0, al_list(al_sym("shl"), a0, sh)), "!s3!", true);
      } else {
        return al_put(def_m, d0, al_list(al_sym("shl"), a0, sh));
      }
    } else if (al_equal(opstr, "l.and") && al_has(def_m, "!s3!")) {
      const auto as3 = xa_air_opt_l_match_and_shl3(a0, a1, ca, cb, def_m, valtbl);
      if (al_is_null(as3)) {
        return xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl);
      } else {
        return al_put(def_m, d0, as3);
      }
    } else if (al_equal(opstr, "l.add") &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      (!al_is_null(cb)) &&
      al_is_int(al_tail(cb)) &&
      (!al_is_f64(al_tail(cb))) &&
      al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64")) {
      return al_put(def_m, d0, al_list(al_sym("add-imm"), a0, al_tail(cb)));
    } else if (al_equal(opstr, "l.add") &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      (!al_is_null(ca)) &&
      al_is_int(al_tail(ca)) &&
      (!al_is_f64(al_tail(ca))) &&
      al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64")) {
      return al_put(def_m, d0, al_list(al_sym("add-imm"), a1, al_tail(ca)));
    } else if (al_equal(opstr, "l.sub") &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      (!al_is_null(cb)) &&
      al_is_int(al_tail(cb)) &&
      (!al_is_f64(al_tail(cb))) &&
      al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64")) {
      return al_put(def_m, d0, al_list(al_sym("add-imm"), a0, (int64_t{0} - al_tail(cb))));
    } else {
      return xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl);
    }
  }();
  const auto is_f61 = [&]() -> AlVal {
    if (al_equal(opstr, "l.sar")) {
      return al_or(
        al_and(
          (!al_is_null(cb)),
          [&]() -> AlVal {
            return al_and(
              xa_air_l_fixnum_fits(al_tail(cb)),
              [&]() -> AlVal {
                return ((al_tail(cb) & int64_t{63}) >= int64_t{3});
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl);
        }
      );
    } else if (al_equal(opstr, "l.shr")) {
      return al_and(
        (!al_is_null(cb)),
        [&]() -> AlVal {
          return al_and(
            xa_air_l_fixnum_fits(al_tail(cb)),
            [&]() -> AlVal {
              return ((al_tail(cb) & int64_t{63}) >= int64_t{4});
            }
          );
        }
      );
    } else if (al_equal(opstr, "l.and")) {
      return al_or(
        ((!al_is_null(ca)) &&
          (al_tail(ca) >= int64_t{0}) &&
          (al_tail(ca) <= int64_t{1152921504606846975LL})),
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(cb)) &&
              (al_tail(cb) >= int64_t{0}) &&
              (al_tail(cb) <= int64_t{1152921504606846975LL})),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl),
                [&]() -> AlVal {
                  return xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl);
                }
              );
            }
          );
        }
      );
    } else if (al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) {
      return al_and(
        xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl),
        [&]() -> AlVal {
          return xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl);
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto nfit = al_if(al_truthy(is_f61), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
  const auto next = al_if(al_eq(nfit, fit61_m), [&]() { return ext1; }, [&]() { return al_list(nfit, alloc_m, fstore1); });
  return xa_air_opt_l_sr_insts(
    insts,
    al_fx_add(i, int64_t{1}),
    n,
    valtbl,
    blocks,
    ntag0,
    ci64_m,
    cb1_m,
    not_b1_m,
    ndef,
    subst,
    next,
    tmp_id,
    acc_keep,
    nchg_keep
  );
}

/// Applies tag and shift rewrites before falling back to binop fact tracking.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_binop_bits(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1, auto a0, auto a1, auto ca, auto cb) {
  if (al_equal(opstr, "l.and") &&
    (((!al_is_null(cb)) &&
        (al_tail(cb) == int64_t{7}) &&
        (!(al_is_null(xa_air_opt_l_match_tag_valbits(a0, def_m))))) ||
      ((!al_is_null(ca)) &&
        (al_tail(ca) == int64_t{7}) &&
        (!(al_is_null(xa_air_opt_l_match_tag_valbits(a1, def_m))))))) {
    const auto tv = al_if(((!al_is_null(cb)) && (al_tail(cb) == int64_t{7})), [&]() { return xa_air_opt_l_match_tag_valbits(a0, def_m); }, [&]() { return xa_air_opt_l_match_tag_valbits(a1, def_m); });
    const auto rv = al_tail(tv);
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto nfit = al_put(fit61_m, d0, true);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_equal(opstr, "l.and") &&
    (((!al_is_null(cb)) &&
        (al_tail(cb) >= int64_t{0}) &&
        (al_tail(cb) <= int64_t{7}) &&
        al_truthy(xa_air_opt_l_op_tag0_p(a0, tag0_m))) ||
      ((!al_is_null(ca)) &&
        (al_tail(ca) >= int64_t{0}) &&
        (al_tail(ca) <= int64_t{7}) &&
        al_truthy(xa_air_opt_l_op_tag0_p(a1, tag0_m))))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{0}));
    const auto nci64 = al_put(ci64_m, d0, int64_t{0});
    const auto ntag0 = al_put(tag0_m, d0, true);
    const auto nfit = al_put(fit61_m, d0, true);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_equal(opstr, "l.sar") &&
    (!al_is_null(cb)) &&
    (al_tail(cb) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto da0 = al_get(def_m, xa_air_v_op_arg1(a0));
      return al_and(
        (!al_is_null(da0)),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(da0), al_sym("shl")),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{2}, da0) == int64_t{3}),
                [&]() -> AlVal {
                  return xa_air_opt_l_op_fit61_p(al_nth(int64_t{1}, da0), fit61_m, valtbl);
                }
              );
            }
          );
        }
      );
    }())) {
    const auto x_op = al_nth(int64_t{1}, al_get(def_m, xa_air_v_op_arg1(a0)));
    const auto cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (al_equal(opstr, "l.sar") &&
    (!al_is_null(cb)) &&
    (al_tail(cb) == int64_t{3}) &&
    (!(al_is_null(xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks))))) {
    const auto mr = xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks);
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_head(mr), al_list(al_sym("imm-i"), al_tail(mr))),
      facts,
      isrc,
      attrs
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      al_put(def_m, d0, al_list(al_sym("add-imm"), al_head(mr), al_tail(mr))),
      subst,
      al_list(al_put(fit61_m, d0, true), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (al_equal(opstr, "l.sar") &&
    (!al_is_null(cb)) &&
    (al_tail(cb) >= int64_t{1}) &&
    (al_tail(cb) <= int64_t{63}) &&
    al_is_null(attrs) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto da0 = al_get(def_m, xa_air_v_op_arg1(a0));
      return al_and(
        al_is_pair(da0),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(da0), al_sym("select-i64")),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_l_sar_sel_arm_p(al_nth(int64_t{2}, da0), d0, def_m, valtbl),
                [&]() -> AlVal {
                  return xa_air_opt_l_sar_sel_arm_p(al_nth(int64_t{3}, da0), d0, def_m, valtbl);
                }
              );
            }
          );
        }
      );
    }())) {
    const auto da0 = al_get(def_m, xa_air_v_op_arg1(a0));
    const auto k = al_tail(cb);
    const auto c_op = al_nth(int64_t{1}, da0);
    const auto sa = al_nth(int64_t{2}, da0);
    const auto sb = al_nth(int64_t{3}, da0);
    const auto tr1 = xa_air_opt_fresh_var("_sr_ss_", tmp_id, valtbl);
    const auto t1 = al_head(tr1);
    const auto tr2 = xa_air_opt_fresh_var("_sr_ss_", al_tail(tr1), valtbl);
    const auto t2 = al_head(tr2);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(t1, "i64")),
      "l.sar",
      al_list(sa, al_list(al_sym("imm-i"), k)),
      nullptr,
      isrc,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(t2, "i64")),
      "l.sar",
      al_list(sb, al_list(al_sym("imm-i"), k)),
      nullptr,
      isrc,
      nullptr
    );
    const auto i3 = xa_air_mk_inst(
      dsts,
      "l.select",
      al_list(c_op, al_list(al_sym("var"), t1), al_list(al_sym("var"), t2)),
      facts,
      isrc,
      nullptr
    );
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    const auto nacc = al_cons(i3, al_cons(i2, al_cons(i1, acc0)));
    const auto nfit = al_if((k >= int64_t{3}), [&]() { return al_put(al_put(al_put(fit61_m, t1, true), t2, true), d0, true); }, [&]() { return fit61_m; });
    const auto ndef = al_put(def_m, d0, al_list(
      al_sym("select-i64"),
      c_op,
      al_list(al_sym("var"), t1),
      al_list(al_sym("var"), t2)
    ));
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      al_list(nfit, alloc_m, fstore1),
      al_tail(tr2),
      nacc,
      true
    );
  } else if (!(al_is_null(xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs)))) {
    return xa_air_opt_r2_emit_mul_reassoc(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc,
      chg,
      d0,
      dsts,
      facts,
      isrc,
      attrs,
      ins,
      fit61_m,
      alloc_m,
      fstore1,
      xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs)
    );
  } else if (al_equal(opstr, "l.mul") &&
    (((!al_is_null(cb)) && (xa_air_opt_r2_pow2_exp64(al_tail(cb)) >= int64_t{1})) ||
      ((!al_is_null(ca)) && (xa_air_opt_r2_pow2_exp64(al_tail(ca)) >= int64_t{1})))) {
    const auto right_p = ((!al_is_null(cb)) && (xa_air_opt_r2_pow2_exp64(al_tail(cb)) >= int64_t{1}));
    const auto x_op = al_if(al_truthy(right_p), [&]() { return a0; }, [&]() { return a1; });
    const auto k = xa_air_opt_r2_pow2_exp64(al_if(al_truthy(right_p), [&]() { return al_tail(cb); }, [&]() { return al_tail(ca); }));
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.shl",
      al_list(x_op, al_list(al_sym("imm-i"), k)),
      facts,
      isrc,
      attrs
    );
    const auto is_t0 = al_or((k >= int64_t{3}), [&]() -> AlVal { return xa_air_opt_l_op_tag0_p(x_op, tag0_m); });
    const auto ntag0 = al_if(al_truthy(is_t0), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto ndef = [&]() -> AlVal {
      const auto d1 = al_put(def_m, d0, al_list(al_sym("shl"), x_op, k));
      if (k == int64_t{3}) {
        return al_put(d1, "!s3!", true);
      } else {
        return d1;
      }
    }();
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (!(al_is_null(xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m)))) {
    return xa_air_opt_l_sr_mul_k(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl),
      subst,
      ext1,
      tmp_id,
      acc,
      chg,
      d0,
      dsts,
      facts,
      isrc,
      attrs,
      xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m)
    );
  } else if (!(al_is_null(xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m)))) {
    const auto br = xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m);
    const auto bk = al_head(br);
    const auto bx = al_nth(int64_t{1}, br);
    const auto bv = al_nth(int64_t{2}, br);
    if (al_eq(bk, al_sym("const"))) {
      const auto nins = xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(al_list(al_sym("imm-i"), bv), al_list(al_sym("imm-i"), int64_t{0})),
        facts,
        isrc,
        attrs
      );
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_if((al_mod(bv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; }),
        al_put(ci64_m, d0, bv),
        cb1_m,
        not_b1_m,
        def_m,
        al_put(subst, d0, al_list(al_sym("imm-i"), bv)),
        al_list(
          al_if(al_truthy(xa_air_l_fixnum_fits(bv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; }),
          alloc_m,
          fstore1
        ),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    } else if (al_eq(bk, al_sym("copy"))) {
      const auto cr = xa_air_opt_l_copy_to_op(d0, bx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        cb1_m,
        not_b1_m,
        al_nth(int64_t{3}, cr),
        al_nth(int64_t{0}, cr),
        al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
        true
      );
    } else {
      const auto nins = xa_air_mk_inst(
        dsts,
        opstr,
        al_list(bx, al_list(al_sym("imm-i"), bv)),
        facts,
        isrc,
        attrs
      );
      const auto ndef = xa_air_opt_l_sr_record_bit_def(
        def_m,
        d0,
        opstr,
        bx,
        al_list(al_sym("imm-i"), bv),
        nullptr,
        al_cons(true, bv),
        valtbl
      );
      const auto nt0 = [&]() -> AlVal {
        if ((al_equal(opstr, "l.shl") && (bv >= int64_t{3})) ||
          (al_equal(opstr, "l.and") && (al_mod(bv, int64_t{8}) == int64_t{0}))) {
          return al_put(tag0_m, d0, true);
        } else {
          return tag0_m;
        }
      }();
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        nt0,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    }
  } else if (!(al_is_null(xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl)))) {
    const auto cm = xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl);
    const auto w_op = al_tail(cm);
    const auto tr = xa_air_opt_fresh_var("_sr_bt_", tmp_id, valtbl);
    const auto tv = al_head(tr);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(tv, "i64")),
      (al_eq(al_head(cm), al_sym("set-low0")) ? "l.add" : "l.sub"),
      al_list(w_op, al_list(al_sym("imm-i"), int64_t{1})),
      nullptr,
      isrc,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      dsts,
      opstr,
      al_list(w_op, al_list(al_sym("var"), tv)),
      facts,
      isrc,
      attrs
    );
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      al_tail(tr),
      al_cons(i2, al_cons(i1, acc0)),
      true
    );
  } else {
    return xa_air_opt_l_sr_binop_facts(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep,
      d0,
      opstr,
      fit61_m,
      alloc_m,
      fstore1,
      a0,
      a1,
      ca,
      cb
    );
  }
}

/// Folds raw integer binops and applies algebraic identities and reassociation first.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_binop(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto facts, auto isrc, auto attrs, auto ins, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto ca = al_if(al_truthy(xa_air_opt_r2_hoisted_op_p(a0)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks); });
  const auto cb = al_if(al_truthy(xa_air_opt_r2_hoisted_op_p(a1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks); });
  const auto cfold = al_if(((!al_is_null(ca)) && (!al_is_null(cb)) && (!al_truthy(xa_air_opt_r2_hoisted_var_p(d0)))), [&]() { return xa_air_opt_l_eval_bin(opstr, al_tail(ca), al_tail(cb)); }, [&]() { return nullptr; });
  const auto add_re = al_if((al_is_null(cfold) && (al_equal(opstr, "l.add") || al_equal(opstr, "l.sub"))), [&]() { return xa_air_opt_l_match_add_imm(opstr, a0, a1, ca, cb, def_m); }, [&]() { return nullptr; });
  if (!al_is_null(cfold)) {
    const auto rv = al_tail(cfold);
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto ntag0 = al_if((al_mod(rv, int64_t{8}) == int64_t{0}), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    const auto nfit = al_if(al_truthy(xa_air_l_fixnum_fits(rv)), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if ((al_equal(opstr, "l.mul") &&
      (((!al_is_null(ca)) && (al_tail(ca) == int64_t{0})) ||
        ((!al_is_null(cb)) && (al_tail(cb) == int64_t{0})))) ||
    (al_equal(opstr, "l.and") &&
      (((!al_is_null(ca)) && (al_tail(ca) == int64_t{0})) ||
        ((!al_is_null(cb)) && (al_tail(cb) == int64_t{0})))) ||
    ((al_equal(opstr, "l.sub") || al_equal(opstr, "l.xor")) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{0}));
    const auto nci64 = al_put(ci64_m, d0, int64_t{0});
    const auto ntag0 = al_put(tag0_m, d0, true);
    const auto nfit = al_put(fit61_m, d0, true);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else if (((al_equal(opstr, "l.add") ||
        al_equal(opstr, "l.sub") ||
        al_equal(opstr, "l.or") ||
        al_equal(opstr, "l.xor")) &&
      (!al_is_null(cb)) &&
      (al_tail(cb) == int64_t{0})) ||
    ((al_equal(opstr, "l.shl") || al_equal(opstr, "l.sar") || al_equal(opstr, "l.shr")) &&
      (!al_is_null(cb)) &&
      al_truthy(xa_air_l_fixnum_fits(al_tail(cb))) &&
      ((al_tail(cb) & int64_t{63}) == int64_t{0})) ||
    (al_equal(opstr, "l.mul") && (!al_is_null(cb)) && (al_tail(cb) == int64_t{1})) ||
    (al_equal(opstr, "l.and") && (!al_is_null(cb)) && (al_tail(cb) == int64_t{-1})) ||
    ((al_equal(opstr, "l.and") || al_equal(opstr, "l.or")) &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))) {
    const auto cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (((al_equal(opstr, "l.add") || al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) &&
      (!al_is_null(ca)) &&
      (al_tail(ca) == int64_t{0})) ||
    (al_equal(opstr, "l.mul") && (!al_is_null(ca)) && (al_tail(ca) == int64_t{1})) ||
    (al_equal(opstr, "l.and") && (!al_is_null(ca)) && (al_tail(ca) == int64_t{-1}))) {
    const auto cr = xa_air_opt_l_copy_to_op(d0, a1, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (!al_is_null(add_re)) {
    const auto x_op = al_nth(int64_t{0}, add_re);
    const auto comb = al_nth(int64_t{1}, add_re);
    if (comb == int64_t{0}) {
      const auto cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{2}, cr),
        cb1_m,
        not_b1_m,
        al_nth(int64_t{3}, cr),
        al_nth(int64_t{0}, cr),
        al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
        true
      );
    } else {
      const auto use_sub = ((comb < int64_t{0}) && (comb >= int64_t{-2147483647}));
      const auto nins = [&]() -> AlVal {
        if (al_truthy(use_sub)) {
          return xa_air_mk_inst(
            dsts,
            "l.sub",
            al_list(x_op, al_list(al_sym("imm-i"), (int64_t{0} - comb))),
            facts,
            isrc,
            attrs
          );
        } else {
          return xa_air_mk_inst(
            dsts,
            "l.add",
            al_list(x_op, al_list(al_sym("imm-i"), comb)),
            facts,
            isrc,
            attrs
          );
        }
      }();
      const auto is_t0 = al_and(
        xa_air_opt_l_op_tag0_p(x_op, tag0_m),
        [&]() -> AlVal {
          return (al_mod(comb, int64_t{8}) == int64_t{0});
        }
      );
      const auto ntag0 = al_if(al_truthy(is_t0), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
      const auto ndef = al_put(def_m, d0, al_list(al_sym("add-imm"), x_op, comb));
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        ntag0,
        ci64_m,
        cb1_m,
        not_b1_m,
        ndef,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    }
  } else {
    return xa_air_opt_l_sr_binop_bits(
      insts,
      i,
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc,
      chg,
      acc_keep,
      nchg_keep,
      d0,
      dsts,
      opstr,
      facts,
      isrc,
      attrs,
      ins,
      fit61_m,
      alloc_m,
      fstore1,
      a0,
      a1,
      ca,
      cb
    );
  }
}

/// Folds integer comparisons and tracks direct or negated b1 equivalents.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_compare(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto opstr, auto args, auto isrc, auto attrs, auto ins, auto fit61_m) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto ca = xa_air_opt_l_op_const_i64(a0, ci64_m);
  const auto cb = xa_air_opt_l_op_const_i64(a1, ci64_m);
  const auto res = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))) {
      return xa_air_opt_l_same_cmp_truth(opstr);
    } else if ((!al_is_null(ca)) &&
      (!al_is_null(cb)) &&
      al_truthy(xa_air_l_fixnum_fits(al_tail(ca))) &&
      al_truthy(xa_air_l_fixnum_fits(al_tail(cb)))) {
      return xa_air_opt_l_eval_cmp(opstr, al_tail(ca), al_tail(cb));
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(res)) {
    const auto truth = al_tail(res);
    const auto nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      al_put(cb1_m, d0, (al_truthy(truth) ? al_sym("true") : al_sym("false"))),
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const auto zb = xa_air_opt_l_match_zext_b1(opstr, a0, a1, ca, cb, def_m);
    const auto eq7v = al_if(al_is_null(zb), [&]() { return xa_air_opt_match_eq7_var(opstr, args); }, [&]() { return nullptr; });
    const auto vb = al_if(al_is_null(eq7v), [&]() { return nullptr; }, [&]() { return al_get(def_m, eq7v); });
    const auto sel_op = [&]() -> AlVal {
      if ((!al_is_null(vb)) &&
        al_eq(al_head(vb), al_sym("val-bits")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, vb)), al_sym("var"))) {
        return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, vb)));
      } else {
        return nullptr;
      }
    }();
    const auto shl3_r = [&]() -> AlVal {
      if (al_is_null(zb) &&
        al_is_null(sel_op) &&
        (al_len(opstr) == int64_t{4}) &&
        al_has(def_m, "!s3!")) {
        return xa_air_opt_l_sr_cmp_shl3(opstr, a0, a1, ca, cb, attrs, def_m, fit61_m, valtbl, blocks);
      } else {
        return nullptr;
      }
    }();
    const auto def_m1 = al_if(al_is_pair(shl3_r), [&]() { return al_head(shl3_r); }, [&]() { return def_m; });
    const auto shl3 = al_if(al_is_pair(shl3_r), [&]() { return al_tail(shl3_r); }, [&]() { return nullptr; });
    const auto as3 = al_if((al_is_null(zb) && al_is_null(sel_op) && al_is_null(shl3) && al_has(def_m, "!s3!")), [&]() { return xa_air_opt_l_match_cmp_and_shl3(opstr, a0, a1, ca, cb, def_m); }, [&]() { return nullptr; });
    if (al_is_pair(zb) && al_truthy(al_tail(zb))) {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m,
        al_put(subst, d0, al_head(zb)),
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
        true
      );
    } else if (al_is_pair(zb)) {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        al_put(not_b1_m, d0, al_head(zb)),
        def_m,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    } else if ((!al_is_null(sel_op)) &&
      (al_eq(al_head(sel_op), al_sym("const-nil")) ||
        al_eq(al_head(sel_op), al_sym("const-non-nil")) ||
        al_eq(al_head(sel_op), al_sym("const-fix")))) {
      const auto is_nil_val = al_eq(al_head(sel_op), al_sym("const-nil"));
      const auto truth = al_eq(al_equal(opstr, "l.eq"), is_nil_val);
      const auto nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        al_put(cb1_m, d0, (al_truthy(truth) ? al_sym("true") : al_sym("false"))),
        not_b1_m,
        def_m,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
        true
      );
    } else if ((!al_is_null(sel_op)) &&
      al_eq(al_head(sel_op), al_sym("select-bool")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sel_op)), al_sym("var"))) {
      const auto flag_op = al_nth(int64_t{1}, sel_op);
      const auto t_is_nil = al_nth(int64_t{2}, sel_op);
      const auto is_eq = al_equal(opstr, "l.eq");
      if (al_eq(is_eq, t_is_nil)) {
        const auto cr = xa_air_opt_l_copy_to_op(
          d0,
          flag_op,
          "b1",
          valtbl,
          tag0_m,
          ci64_m,
          def_m,
          fit61_m,
          subst
        );
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          al_nth(int64_t{1}, cr),
          al_nth(int64_t{2}, cr),
          cb1_m,
          not_b1_m,
          al_nth(int64_t{3}, cr),
          al_nth(int64_t{0}, cr),
          ext1,
          tmp_id,
          xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
          true
        );
      } else {
        return xa_air_opt_l_sr_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          blocks,
          tag0_m,
          ci64_m,
          cb1_m,
          al_put(not_b1_m, d0, flag_op),
          def_m,
          subst,
          ext1,
          tmp_id,
          acc_keep,
          nchg_keep
        );
      }
    } else if (al_is_pair(shl3) && al_eq(al_head(shl3), al_sym("const"))) {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        al_put(cb1_m, d0, (al_truthy(al_tail(shl3)) ? al_sym("true") : al_sym("false"))),
        not_b1_m,
        def_m1,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(
          insts,
          i,
          xa_air_opt_l_b1_fold_inst(dsts, isrc, nullptr, al_tail(shl3)),
          acc,
          chg,
          true
        ),
        true
      );
    } else if (al_is_pair(shl3) && al_eq(al_head(shl3), al_sym("cmp"))) {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m1,
        subst,
        ext1,
        tmp_id,
        xa_air_opt_l_sr_acc(
          insts,
          i,
          xa_air_mk_inst(
            dsts,
            al_nth(int64_t{1}, shl3),
            al_list(al_nth(int64_t{2}, shl3), al_nth(int64_t{3}, shl3)),
            nullptr,
            isrc,
            nullptr
          ),
          acc,
          chg,
          true
        ),
        true
      );
    } else if (al_is_pair(as3)) {
      const auto tr = xa_air_opt_fresh_var("_sr_as_", tmp_id, valtbl);
      const auto tv = al_head(tr);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(tv, "i64")),
        "l.and",
        al_list(al_nth(int64_t{0}, as3), al_list(al_sym("imm-i"), al_nth(int64_t{1}, as3))),
        nullptr,
        isrc,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        dsts,
        opstr,
        al_list(al_list(al_sym("var"), tv), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        isrc,
        nullptr
      );
      const auto acc1 = xa_air_opt_l_sr_acc(insts, i, i1, acc, chg, true);
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m1,
        subst,
        ext1,
        al_tail(tr),
        al_cons(i2, acc1),
        true
      );
    } else {
      return xa_air_opt_l_sr_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m1,
        subst,
        ext1,
        tmp_id,
        acc_keep,
        nchg_keep
      );
    }
  }
}

/// Eliminates constant selects or records boolean and fit61 facts about their arms.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_select(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto ins, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto c_op = al_nth(int64_t{0}, args);
  const auto cv = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return al_get(cb1_m, xa_air_v_op_arg1(c_op)); }, [&]() { return nullptr; });
  if (!al_is_null(cv)) {
    const auto arm = al_if(al_eq(cv, al_sym("true")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
    const auto cr = xa_air_opt_l_copy_to_op(
      d0,
      arm,
      al_str(xa_air_v_dst_type(al_head(dsts))),
      valtbl,
      tag0_m,
      ci64_m,
      def_m,
      fit61_m,
      subst
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      cb1_m,
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else {
    const auto dty = al_str(xa_air_v_dst_type(al_head(dsts)));
    const auto tk = xa_air_opt_val_kind(al_nth(int64_t{1}, args), def_m);
    const auto fk = xa_air_opt_val_kind(al_nth(int64_t{2}, args), def_m);
    const auto ndef = [&]() -> AlVal {
      if ((!al_is_null(tk)) && (!al_is_null(fk)) && (!(al_eq(tk, fk)))) {
        return al_put(def_m, d0, al_list(al_sym("select-bool"), c_op, al_eq(tk, al_sym("k-nil"))));
      } else if (al_equal(dty, "i64")) {
        return al_put(def_m, d0, al_list(al_sym("select-i64"), c_op, al_nth(int64_t{1}, args), al_nth(int64_t{2}, args)));
      } else if (al_equal(dty, "val")) {
        return al_put(def_m, d0, al_list(al_sym("select-val"), c_op, al_nth(int64_t{1}, args), al_nth(int64_t{2}, args)));
      } else {
        return def_m;
      }
    }();
    const auto nfit = [&]() -> AlVal {
      if (al_equal(dty, "i64") &&
        al_truthy(xa_air_opt_l_op_fit61_p(al_nth(int64_t{1}, args), fit61_m, valtbl)) &&
        al_truthy(xa_air_opt_l_op_fit61_p(al_nth(int64_t{2}, args), fit61_m, valtbl))) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    }();
    const auto next = al_if(al_eq(nfit, fit61_m), [&]() { return ext1; }, [&]() { return al_list(nfit, alloc_m, fstore1); });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      next,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  }
}

/// Folds zero-extended b1 constants and tracks the width of narrow extensions.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_zext(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto d0, auto dsts, auto args, auto facts, auto isrc, auto attrs, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto s_op = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
  const auto cv = al_if(((!al_is_null(s_op)) && al_eq(xa_air_v_op_tag(s_op), al_sym("var"))), [&]() { return al_get(cb1_m, xa_air_v_op_arg1(s_op)); }, [&]() { return nullptr; });
  if (al_is_null(cv)) {
    const auto sty = al_if(al_is_null(s_op), [&]() { return nullptr; }, [&]() { return al_str(xa_air_v_op_type(s_op, valtbl)); });
    const auto is_small = (al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"));
    const auto nfit = al_if(al_truthy(is_small), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
    const auto ndef = al_if((al_equal(sty, "b1") && al_eq(xa_air_v_op_tag(s_op), al_sym("var"))), [&]() { return al_put(def_m, d0, al_list(al_sym("zext-b1"), s_op)); }, [&]() { return def_m; });
    const auto next = al_if(al_eq(nfit, fit61_m), [&]() { return ext1; }, [&]() { return al_list(nfit, alloc_m, fstore1); });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      ndef,
      subst,
      next,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  } else {
    const auto rv = (al_eq(cv, al_sym("true")) ? int64_t{1} : int64_t{0});
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(al_list(al_sym("imm-i"), rv), al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      attrs
    );
    const auto nsubst = al_put(subst, d0, al_list(al_sym("imm-i"), rv));
    const auto nci64 = al_put(ci64_m, d0, rv);
    const auto nfit = al_put(fit61_m, d0, true);
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      tag0_m,
      nci64,
      cb1_m,
      not_b1_m,
      def_m,
      nsubst,
      al_list(nfit, alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  }
}

/// Marks narrow sign extensions as fitting within a signed fixnum.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_sext(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc_keep, auto nchg_keep, auto d0, auto args, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto s_op = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
  const auto sty = al_if(al_is_null(s_op), [&]() { return nullptr; }, [&]() { return al_str(xa_air_v_op_type(s_op, valtbl)); });
  const auto is_small = (al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"));
  const auto nfit = al_if(al_truthy(is_small), [&]() { return al_put(fit61_m, d0, true); }, [&]() { return fit61_m; });
  const auto next = al_if(al_eq(nfit, fit61_m), [&]() { return ext1; }, [&]() { return al_list(nfit, alloc_m, fstore1); });
  return xa_air_opt_l_sr_insts(
    insts,
    al_fx_add(i, int64_t{1}),
    n,
    valtbl,
    blocks,
    tag0_m,
    ci64_m,
    cb1_m,
    not_b1_m,
    def_m,
    subst,
    next,
    tmp_id,
    acc_keep,
    nchg_keep
  );
}

/// Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps.
[[nodiscard]] AlVal xa_air_opt_l_sr_term(auto term, auto not_b1_m, auto cb1_m) {
  const auto t1 = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (al_len(not_b1_m) > int64_t{0})) {
      const auto args = xa_air_term_args(term);
      const auto c_op = al_nth(int64_t{0}, args);
      if (al_eq(xa_air_v_op_tag(c_op), al_sym("var"))) {
        const auto orig_c = al_get(not_b1_m, xa_air_v_op_arg1(c_op));
        if (al_is_null(orig_c)) {
          return term;
        } else {
          return xa_air_mk_term(
            "br",
            al_list(orig_c, al_nth(int64_t{2}, args), al_nth(int64_t{1}, args)),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          );
        }
      } else {
        return term;
      }
    } else {
      return term;
    }
  }();
  return xa_air_opt_cfold_term(t1, cb1_m);
}

/// Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local.
[[nodiscard]] AlVal xa_air_opt_l_sr_rpo_loop(auto rpo, auto blocks, auto valtbl, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto fit61_m, auto subst, auto tmp_id, auto blks_m, auto cfg_chg, auto has_hcase) {
  if (al_is_null(rpo)) {
    return al_list(subst, blks_m, cfg_chg, has_hcase);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto bparams = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto orig_term = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto ir = xa_air_opt_l_sr_insts(
      insts,
      int64_t{0},
      al_len(insts),
      valtbl,
      blocks,
      tag0_m,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      al_list(fit61_m, nullptr, nullptr),
      tmp_id,
      nullptr,
      nullptr
    );
    const auto ir1 = al_tail(ir);
    const auto nt0 = al_head(ir1);
    const auto ir2 = al_tail(ir1);
    const auto nci = al_head(ir2);
    const auto ir3 = al_tail(ir2);
    const auto ncb1 = al_head(ir3);
    const auto ir4 = al_tail(ir3);
    const auto nnotb1 = al_head(ir4);
    const auto ir5 = al_tail(ir4);
    const auto ndef = al_head(ir5);
    const auto ir6 = al_tail(ir5);
    const auto nsubst = al_head(ir6);
    const auto ir7 = al_tail(ir6);
    const auto nfit = al_head(ir7);
    const auto ir8 = al_tail(ir7);
    const auto ntmp = al_head(ir8);
    const auto ir9 = al_tail(ir8);
    const auto ichg = al_head(ir9);
    const auto nhcase = al_or(has_hcase, [&]() -> AlVal { return al_head(al_tail(ir9)); });
    const auto term0 = al_if((al_len(nsubst) == int64_t{0}), [&]() { return orig_term; }, [&]() { return xa_air_opt_subst_term(orig_term, nsubst); });
    const auto nterm = xa_air_opt_l_sr_term(term0, nnotb1, ncb1);
    const auto tchg = (!(al_eq(nterm, term0)));
    const auto bchg = al_or(ichg, [&]() -> AlVal { return (!(al_eq(nterm, orig_term))); });
    const auto nblks_m = al_if(al_truthy(bchg), [&]() { return al_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, al_nth(int64_t{0}, ir), nterm, battrs)); }, [&]() { return blks_m; });
    return xa_air_opt_l_sr_rpo_loop(
      al_tail(rpo),
      blocks,
      valtbl,
      nt0,
      nci,
      ncb1,
      nnotb1,
      ndef,
      nfit,
      nsubst,
      ntmp,
      nblks_m,
      al_or(cfg_chg, [&]() -> AlVal { return tchg; }),
      nhcase
    );
  }
}

/// Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
/// Returns (blocks changed rpo-pair has-hcase).
[[nodiscard]] AlVal xa_air_opt_l_sr_with_rpo_opt(auto blocks, auto valtbl, auto blkidx, auto has_hnd) {
  const auto nb = al_len(blocks);
  if (nb <= int64_t{0}) {
    return al_list(blocks, nullptr, nullptr, nullptr);
  } else {
    const auto rpo_pair = al_if((nb == int64_t{1}), [&]() { return al_cons(al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd); });
    const auto rpo = al_head(rpo_pair);
    const auto rr = xa_air_opt_l_sr_rpo_loop(
      rpo,
      blocks,
      valtbl,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      int64_t{0},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto subst = al_nth(int64_t{0}, rr);
    const auto blks_m = al_nth(int64_t{1}, rr);
    const auto cfg_chg = al_nth(int64_t{2}, rr);
    const auto has_hcase = al_nth(int64_t{3}, rr);
    if ((al_len(blks_m) == int64_t{0}) && (al_len(subst) == int64_t{0})) {
      return al_list(blocks, nullptr, rpo_pair, has_hcase);
    } else {
      const auto blks0 = al_if((al_len(blks_m) == int64_t{0}), [&]() { return blocks; }, [&]() { return xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr); });
      const auto all_vis = (xa_air_opt_rn_count(al_tail(rpo_pair)) == nb);
      const auto blks1 = al_if(((al_len(subst) == int64_t{0}) || al_truthy(all_vis)), [&]() { return blks0; }, [&]() { return xa_air_opt_apply_subst_blks(blks0, int64_t{0}, al_len(blks0), subst, nullptr); });
      return al_list(
        blks1,
        true,
        al_if(al_truthy(cfg_chg), [&]() { return nullptr; }, [&]() { return rpo_pair; }),
        has_hcase
      );
    }
  }
}

/// Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions.
[[nodiscard]] AlVal xa_air_opt_l_sr_with_rpo(auto blocks, auto valtbl, auto blkidx) {
  const auto nb = al_len(blocks);
  return xa_air_opt_l_sr_with_rpo_opt(
    blocks,
    valtbl,
    blkidx,
    al_if((nb <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_air_opt_has_handler_p(blocks, int64_t{0}, nb); })
  );
}

/// Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`.
[[nodiscard]] AlVal xa_air_opt_l_sr_core(auto blocks, auto valtbl, auto blkidx) {
  const auto sr = xa_air_opt_l_sr_with_rpo(blocks, valtbl, blkidx);
  return al_cons(al_nth(int64_t{0}, sr), al_nth(int64_t{1}, sr));
}

/// Standalone AIR-L strength-reduction and algebraic-simplification pass on a function.
[[nodiscard]] AlVal xa_air_opt_l_sr(auto fn) {
  const auto sr = xa_air_opt_l_sr_core(xa_air_fn_blocks(fn), xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn));
  if (al_is_null(al_tail(sr))) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(fn, al_head(sr));
  }
}

/// True when some entry block parameter of `ps` has type `"val"`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_val_param_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val")) {
    return true;
  } else {
    return xa_air_pwf_ptw_val_param_p(al_tail(ps));
  }
}

/// Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_elig_p(auto fn) {
  const auto nm = xa_air_fn_name(fn);
  const auto nl = al_len(nm);
  const auto at = xa_air_fn_attrs(fn);
  const auto bs = xa_air_fn_blocks(fn);
  return al_and(
    al_is_vec(bs),
    [&]() -> AlVal {
      return al_and(
        (al_len(bs) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xa_air_v_has_attr_p(at, "loop-opt"),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_truthy(xa_air_ptw_forbid_attr_p(fn))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!((nl >= int64_t{5}) && al_string_eq_at(nm, al_fx_sub(nl, int64_t{5}), "__pwf"))),
                                    [&]() -> AlVal {
                                      return xa_air_pwf_ptw_val_param_p(xa_air_blk_params(al_at_c<0>(bs)));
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

/// Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_scan_insts(auto insts, auto i, auto n, auto fb, auto cs) {
  if (i >= n) {
    return al_cons(fb, cs);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call.rt")) {
      const auto k = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
      return xa_air_pwf_ptw_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_or(fb, [&]() -> AlVal { return ((!al_is_null(k)) && (!(al_eq(k, al_sym("strbuf"))))); }),
        cs
      );
    } else if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "h.clo.new")) {
      const auto cn = xa_air_v_callee_name(args);
      return xa_air_pwf_ptw_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fb,
        al_if(al_is_str(cn), [&]() { return al_cons(cn, cs); }, [&]() { return cs; })
      );
    } else {
      return xa_air_pwf_ptw_scan_insts(insts, al_fx_add(i, int64_t{1}), n, fb, cs);
    }
  }
}

/// Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_scan_blks(auto blks, auto b, auto nb, auto fb, auto cs) {
  if (b >= nb) {
    return al_cons(fb, cs);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto ir = xa_air_pwf_ptw_scan_insts(ins, int64_t{0}, xa_air_v_ninsts(ins), fb, cs);
    const auto term = xa_air_blk_term(blk);
    const auto cn = al_if(((!al_is_null(term)) && al_truthy(xa_air_v_call_op_p(al_str(xa_air_term_op(term))))), [&]() { return xa_air_v_callee_name(xa_air_term_args(term)); }, [&]() { return nullptr; });
    return xa_air_pwf_ptw_scan_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(ir),
      al_if(al_is_str(cn), [&]() { return al_cons(cn, al_tail(ir)); }, [&]() { return al_tail(ir); })
    );
  }
}

/// Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_add_rev(auto cs, auto caller, auto rev) {
  if (al_is_null(cs)) {
    return rev;
  } else {
    const auto c = al_head(cs);
    const auto old = al_get(rev, c);
    return xa_air_pwf_ptw_add_rev(
      al_tail(cs),
      caller,
      al_put(rev, c, al_cons(caller, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; })))
    );
  }
}

/// Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_scan_all(auto fns, auto all_m, auto rev, auto seeds) {
  if (al_is_null(fns)) {
    return al_list(all_m, rev, seeds);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto am = al_put(all_m, nm, true);
    if (!al_truthy(xa_air_pwf_ptw_elig_p(fn))) {
      return xa_air_pwf_ptw_scan_all(al_tail(fns), am, rev, seeds);
    } else {
      const auto bs = xa_air_fn_blocks(fn);
      const auto sr = xa_air_pwf_ptw_scan_blks(bs, int64_t{0}, al_len(bs), nullptr, nullptr);
      return xa_air_pwf_ptw_scan_all(
        al_tail(fns),
        am,
        xa_air_pwf_ptw_add_rev(al_tail(sr), nm, rev),
        al_if(al_truthy(al_head(sr)), [&]() { return al_cons(nm, seeds); }, [&]() { return seeds; })
      );
    }
  }
}

/// Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_bfs(auto wl, auto rev, auto all_m, auto flm0, auto sel) {
  if (al_is_null(wl)) {
    return sel;
  } else {
    const auto x = al_head(wl);
    const auto tw = al_cat(x, "__pwf");
    if (al_has(sel, x) || al_has(all_m, tw) || (!(al_is_null(xa_sb_get(tw, flm0))))) {
      return xa_air_pwf_ptw_bfs(al_tail(wl), rev, all_m, flm0, sel);
    } else {
      return xa_air_pwf_ptw_bfs(
        xa_rev_prepend(al_get(rev, x), al_tail(wl)),
        rev,
        all_m,
        flm0,
        al_put(sel, x, true)
      );
    }
  }
}

/// Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_part(auto fns, auto sel, auto pacc, auto racc) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(pacc), al_reverse(racc));
  } else {
    const auto fn = al_head(fns);
    if (al_has(sel, xa_air_fn_name(fn))) {
      return xa_air_pwf_ptw_part(al_tail(fns), sel, al_cons(fn, pacc), racc);
    } else {
      return xa_air_pwf_ptw_part(al_tail(fns), sel, pacc, al_cons(fn, racc));
    }
  }
}

/// True when unique-param list `pu` names a packed-vector base type (or external `!any`).
// local
[[nodiscard]] AlVal xa_air_pwf_pu_pvec_p(auto pu) {
  if (!al_is_pair(pu)) {
    return nullptr;
  } else {
    const auto x = al_head(pu);
    if (al_is_str(x) &&
      (al_equal(x, "i64-vec") ||
        al_equal(x, "f64-vec") ||
        al_equal(x, "i32-vec") ||
        al_equal(x, "f32-vec") ||
        al_equal(x, "u8-vec") ||
        al_equal(x, "!any"))) {
      return true;
    } else {
      return xa_air_pwf_pu_pvec_p(al_tail(pu));
    }
  }
}

/// True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`.
// local
[[nodiscard]] AlVal xa_air_pwf_utbl_ks_p(auto ks, auto utbl) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto ent = xa_sb_get_val(al_head(ks), utbl);
    if (al_is_pair(ent) && al_truthy(xa_air_pwf_pu_pvec_p(al_head(ent)))) {
      return true;
    } else {
      return xa_air_pwf_utbl_ks_p(al_tail(ks), utbl);
    }
  }
}

/// True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules).
[[nodiscard]] AlVal xa_air_pwf_utbl_pvec_p(auto utbl) {
  if (!al_truthy(xa_uq_utbl_nonempty_p(utbl))) {
    return nullptr;
  } else {
    return xa_air_pwf_utbl_ks_p(
      al_if(al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl)), [&]() { return xa_sb_get_val(" ?uq_pfns", utbl); }, [&]() { return al_map_keys(utbl); }),
      utbl
    );
  }
}

/// Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_fn_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_pwf_ptw_fn_map(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(al_head(fns)), al_head(fns))
    );
  }
}

/// Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_mark_cs(auto cs, auto nm, auto twm, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto c = al_head(cs);
    return xa_air_pwf_ptw_mark_cs(
      al_tail(cs),
      nm,
      twm,
      al_if(al_has(twm, c), [&]() { return al_put(al_put(acc, nm, true), c, true); }, [&]() { return acc; })
    );
  }
}

/// Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_chained(auto fns, auto twm, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    if (!(al_has(twm, nm))) {
      return xa_air_pwf_ptw_chained(al_tail(fns), twm, acc);
    } else {
      const auto bs = xa_air_fn_blocks(fn);
      const auto sr = xa_air_pwf_ptw_scan_blks(bs, int64_t{0}, al_len(bs), nullptr, nullptr);
      return xa_air_pwf_ptw_chained(
        al_tail(fns),
        twm,
        xa_air_pwf_ptw_mark_cs(al_tail(sr), nm, twm, acc)
      );
    }
  }
}

/// Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
/// kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_filter_mark(auto fns, auto all_m, auto keep, auto prem, auto macc, auto tacc) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(macc), al_reverse(tacc));
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    if (al_has(all_m, nm)) {
      return xa_air_pwf_ptw_filter_mark(
        al_tail(fns),
        all_m,
        keep,
        prem,
        al_cons(al_if(al_has(keep, al_cat(nm, "__pwf")), [&]() { return fn; }, [&]() { return al_get(prem, nm); }), macc),
        tacc
      );
    } else if (!(al_has(keep, nm))) {
      return xa_air_pwf_ptw_filter_mark(al_tail(fns), all_m, keep, prem, macc, tacc);
    } else {
      const auto at = xa_air_fn_attrs(fn);
      const auto nl = al_len(nm);
      const auto fn1 = [&]() -> AlVal {
        if (al_is_null(xa_air_v_get_attr(at, "ipa-owner")) &&
          (nl > int64_t{5}) &&
          al_string_eq_at(nm, al_fx_sub(nl, int64_t{5}), "__pwf")) {
          return xa_air_mk_fn(
            nm,
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            al_cons(al_list("ipa-owner", al_sub(nm, int64_t{0}, al_fx_sub(nl, int64_t{5}))), at)
          );
        } else {
          return fn;
        }
      }();
      return xa_air_pwf_ptw_filter_mark(
        al_tail(fns),
        all_m,
        keep,
        prem,
        al_cons(fn1, macc),
        al_cons(fn1, tacc)
      );
    }
  }
}

/// Set of newly emitted twin names in `fns` (names absent from `all-m`).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_twin_set(auto fns, auto all_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto nm = xa_air_fn_name(al_head(fns));
    return xa_air_pwf_ptw_twin_set(
      al_tail(fns),
      all_m,
      al_if(al_has(all_m, nm), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`.
[[nodiscard]] AlVal xa_air_pwf_ptw_tag(auto lfns, auto acc) {
  if (al_is_null(lfns)) {
    return al_reverse(acc);
  } else {
    return xa_air_pwf_ptw_tag(al_tail(lfns), al_cons(al_cons(al_sym("ptw-l"), al_head(lfns)), acc));
  }
}

/// True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal.
[[nodiscard]] AlVal xa_qs_marker_p(auto hd) {
  return al_and(
    al_is_sym(hd),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(hd)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_str(hd);
            return (al_equal(s, "__xa_vec_lit") || al_equal(s, "__xa_map_lit"));
          }();
        }
      );
    }
  );
}

/// Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
/// `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
[[nodiscard]] AlVal xa_air_m4b_wproof_route(auto cmod, auto top_fn, auto prof, auto chk) {
  const auto sr = xa_air_l_scan_cmod(cmod, top_fn, nullptr);
  const auto sigs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      return al_nth(int64_t{0}, al_tail(sr));
    }
  }();
  const auto hd = xa_air_m4b_lower_defs_par(
    al_nth(int64_t{1}, al_tail(sr)),
    sigs,
    top_fn,
    xa_air_l_cmod_pure_clo_p(cmod, true)
  );
  const auto hf0 = [&]() -> AlVal {
    if (al_truthy(xa_cmod_o2_p(cmod)) &&
      (!(al_truthy(xa_air_m4b_no_inline_p(cmod, prof)))) &&
      (!al_truthy(xa_air_wproof_module_proposals_p(cmod)))) {
      return xa_air_opt_h_known_clo_local(al_head(hd));
    } else {
      return al_head(hd);
    }
  }();
  const auto hf = xa_air_l_tag_mod_locals(hf0, cmod, top_fn, nullptr);
  return xa_air_m4b_finish_hmod_par(cmod, top_fn, prof, hf, al_tail(hd), chk);
}

/// Record all `var` names appearing in operand list `ops` into `used-m`.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_ops(auto ops, auto used_m) {
  if (al_is_null(ops)) {
    return used_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_dbp_mark_ops(al_tail(ops), al_put(used_m, xa_air_v_op_arg1(op), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_dbp_mark_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), used_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_dbp_mark_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), used_m);
    } else {
      return xa_air_dbp_mark_ops(al_tail(ops), used_m);
    }
  }
}

/// Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`.
// local
[[nodiscard]] AlVal xa_air_dbp_inst_tgts_ops(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_dbp_inst_tgts_ops(
        xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)),
        al_put(m, al_str(xa_air_v_op_arg1(op)), true)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_dbp_inst_tgts_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), m);
    } else {
      return xa_air_dbp_inst_tgts_ops(al_tail(ops), m);
    }
  }
}

/// Scan all instructions of `blks` collecting instruction-referenced block names into `m`.
// local
[[nodiscard]] AlVal xa_air_dbp_inst_tgts_blks(auto blks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto m1 = xa_air_dbp_inst_tgts_is(insts, int64_t{0}, al_len(insts), m);
    return xa_air_dbp_inst_tgts_blks(blks, al_fx_add(b, int64_t{1}), nb, m1);
  }
}

/// Scan instructions `i..n-1` for instruction-level `blk-ref` targets.
// local
[[nodiscard]] AlVal xa_air_dbp_inst_tgts_is(auto insts, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_dbp_inst_tgts_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_dbp_inst_tgts_ops(xa_air_inst_args(al_vec_ref(insts, i)), m)
    );
  }
}

/// Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_facts(auto stk, auto used_m) {
  if (al_is_null(stk)) {
    return used_m;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (al_is_str(x)) {
      return xa_air_dbp_mark_facts(r, al_put(used_m, x, true));
    } else if (al_is_sym(x) && (!al_is_null(x))) {
      return xa_air_dbp_mark_facts(r, al_put(used_m, al_str(x), true));
    } else if (al_is_pair(x)) {
      return xa_air_dbp_mark_facts(al_cons(al_head(x), al_cons(al_tail(x), r)), used_m);
    } else {
      return xa_air_dbp_mark_facts(r, used_m);
    }
  }
}

/// Mark all var names in `insts` args and relational facts.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_insts(auto insts, int64_t i, int64_t n, auto used_m) {
  if (i >= n) {
    return used_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    [[maybe_unused]] const auto _x_th_1 = used_m;
    [[maybe_unused]] const auto _x_th_2 = xa_air_dbp_mark_ops(xa_air_inst_args(ins), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_dbp_mark_facts(xa_air_inst_facts(ins), _x_th_2);
    return xa_air_dbp_mark_insts(insts, al_fx_add(i, int64_t{1}), n, _x_th_3);
  }
}

/// Mark param facts of `ps` into `used-m`.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_pfacts(auto ps, auto used_m) {
  if (al_is_null(ps)) {
    return used_m;
  } else {
    return xa_air_dbp_mark_pfacts(
      al_tail(ps),
      xa_air_dbp_mark_facts(xa_air_v_param_facts(al_head(ps)), used_m)
    );
  }
}

/// Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_bref(auto targs, auto bps, auto used_m) {
  if (al_is_null(targs)) {
    return used_m;
  } else {
    const auto a = al_head(targs);
    const auto pn = al_if(al_is_pair(bps), [&]() { return xa_air_v_param_name(al_head(bps)); }, [&]() { return nullptr; });
    const auto self_id = ((!al_is_null(pn)) &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a), pn));
    return xa_air_dbp_mark_bref(
      al_tail(targs),
      al_if(al_is_pair(bps), [&]() { return al_tail(bps); }, [&]() { return nullptr; }),
      al_if(al_truthy(self_id), [&]() { return used_m; }, [&]() { return xa_air_dbp_mark_ops(al_list(a), used_m); })
    );
  }
}

/// Record non-self-identity var uses across terminator operands `ops`.
// local
[[nodiscard]] AlVal xa_air_dbp_mark_term(auto ops, auto blkidx, auto blks, auto used_m) {
  if (al_is_null(ops)) {
    return used_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tbi = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
      const auto bps = al_if(al_is_null(tbi), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(blks, tbi)); });
      return xa_air_dbp_mark_term(
        al_tail(ops),
        blkidx,
        blks,
        xa_air_dbp_mark_bref(al_nth(int64_t{2}, op), bps, used_m)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_dbp_mark_term(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        blkidx,
        blks,
        used_m
      );
    } else {
      return xa_air_dbp_mark_term(
        al_tail(ops),
        blkidx,
        blks,
        xa_air_dbp_mark_ops(al_list(op), used_m)
      );
    }
  }
}

/// Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts).
// local
[[nodiscard]] AlVal xa_air_dbp_used_blks(auto blks, int64_t b, int64_t nb, auto blkidx, auto used_m) {
  if (b >= nb) {
    return used_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto u0 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), used_m);
    const auto u1 = xa_air_dbp_mark_insts(insts, int64_t{0}, al_len(insts), u0);
    const auto tm = xa_air_blk_term(blk);
    const auto u2 = al_if(al_is_null(tm), [&]() { return u1; }, [&]() { return xa_air_dbp_mark_term(xa_air_term_args(tm), blkidx, blks, u1); });
    return xa_air_dbp_used_blks(blks, al_fx_add(b, int64_t{1}), nb, blkidx, u2);
  }
}

/// Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param.
// local
[[nodiscard]] AlVal xa_air_dbp_plan(auto blks, int64_t b, int64_t nb, auto used_m, auto inst_tgts, auto drop_m) {
  if (b >= nb) {
    return drop_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto bps = xa_air_blk_params(blk);
    if (al_is_null(bps) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      al_has(inst_tgts, bn)) {
      return xa_air_dbp_plan(blks, al_fx_add(b, int64_t{1}), nb, used_m, inst_tgts, drop_m);
    } else {
      const auto kr = xa_air_dbp_keep_list(bps, used_m, nullptr, nullptr);
      return xa_air_dbp_plan(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        used_m,
        inst_tgts,
        al_if(al_truthy(al_tail(kr)), [&]() { return al_put(drop_m, bn, al_head(kr)); }, [&]() { return drop_m; })
      );
    }
  }
}

/// Build parallel keep-flags list for `ps` against `used-m`.
// local
[[nodiscard]] AlVal xa_air_dbp_keep_list(auto ps, auto used_m, auto acc, auto any_drop) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), any_drop);
  } else {
    const auto k = (!(al_is_null(al_get(used_m, xa_air_v_param_name(al_head(ps))))));
    return xa_air_dbp_keep_list(
      al_tail(ps),
      used_m,
      al_cons(k, acc),
      al_or(any_drop, [&]() -> AlVal { return (!al_truthy(k)); })
    );
  }
}

/// Filter list `xs` by parallel boolean list `ks`.
// local
[[nodiscard]] AlVal xa_air_dbp_filter(auto xs, auto ks, auto acc) {
  if (al_is_null(xs) || al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_air_dbp_filter(
      al_tail(xs),
      al_tail(ks),
      al_if(al_truthy(al_head(ks)), [&]() { return al_cons(al_head(xs), acc); }, [&]() { return acc; })
    );
  }
}

/// Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`.
// local
[[nodiscard]] AlVal xa_air_dbp_rw_bref(auto op, auto drop_m) {
  const auto tbn = al_str(xa_air_v_op_arg1(op));
  const auto ks = al_get(drop_m, tbn);
  if (al_is_null(ks)) {
    return al_cons(op, nullptr);
  } else {
    return al_cons(al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(op),
      xa_air_dbp_filter(al_nth(int64_t{2}, op), ks, nullptr)
    ), true);
  }
}

/// Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`.
// local
[[nodiscard]] AlVal xa_air_dbp_rw_ops(auto ops, auto drop_m, auto acc, auto chg) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto rr = xa_air_dbp_rw_bref(op, drop_m);
      return xa_air_dbp_rw_ops(
        al_tail(ops),
        drop_m,
        al_cons(al_head(rr), acc),
        al_or(chg, [&]() -> AlVal { return al_tail(rr); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto rr = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref")), [&]() { return xa_air_dbp_rw_bref(al_nth(int64_t{2}, op), drop_m); }, [&]() { return al_cons(al_nth(int64_t{2}, op), nullptr); });
      return xa_air_dbp_rw_ops(
        al_tail(ops),
        drop_m,
        al_cons(al_if(al_truthy(al_tail(rr)), [&]() { return al_list(al_sym("sw-arm"), al_nth(int64_t{1}, op), al_head(rr)); }, [&]() { return op; }), acc),
        al_or(chg, [&]() -> AlVal { return al_tail(rr); })
      );
    } else {
      return xa_air_dbp_rw_ops(al_tail(ops), drop_m, al_cons(op, acc), chg);
    }
  }
}

/// Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers.
[[nodiscard]] AlVal xa_air_opt_drop_dead_bp_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if (nb <= int64_t{1}) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
    const auto used_m = xa_air_dbp_used_blks(
      blks,
      int64_t{0},
      nb,
      blkidx,
      xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
    );
    const auto drop_m = xa_air_dbp_plan(blks, int64_t{1}, nb, used_m, inst_tgts, AlMap{});
    if (al_len(drop_m) == int64_t{0}) {
      return fn;
    } else {
      const auto nblks = xa_air_dbp_rw_blks(blks, int64_t{0}, nb, drop_m, nullptr);
      return xa_air_opt_rebuild_fn(fn, nblks);
    }
  }
}

/// Rebuild all blocks applying `drop-m` to block params and terminator edges.
// local
[[nodiscard]] AlVal xa_air_dbp_rw_blks(auto blks, int64_t b, int64_t nb, auto drop_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto ks = al_get(drop_m, bn);
    const auto nbp = al_if(al_is_null(ks), [&]() { return xa_air_blk_params(blk); }, [&]() { return xa_air_dbp_filter(xa_air_blk_params(blk), ks, nullptr); });
    const auto tm = xa_air_blk_term(blk);
    const auto tr = al_if(al_is_null(tm), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_air_dbp_rw_ops(xa_air_term_args(tm), drop_m, nullptr, nullptr); });
    const auto ntm = [&]() -> AlVal {
      if (al_truthy(al_tail(tr))) {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          al_head(tr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    return xa_air_dbp_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      drop_m,
      al_cons([&]() -> AlVal {
        if ((!al_is_null(ks)) || al_truthy(al_tail(tr))) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            nbp,
            xa_air_blk_insts(blk),
            ntm,
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc)
    );
  }
}

/// Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`.
[[nodiscard]] AlVal xa_air_uiv_in_edges(auto blks, int64_t b, int64_t nb, auto hname, int64_t pos, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    return xa_air_uiv_in_edges(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      hname,
      pos,
      xa_air_uiv_in_ops(targs, b, hname, pos, acc)
    );
  }
}

/// Collect incoming edges to target block `hname` from terminator operands `ops`.
// local
[[nodiscard]] AlVal xa_air_uiv_in_ops(auto ops, int64_t b, auto hname, int64_t pos, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(op)), hname)) {
      return xa_air_uiv_in_ops(
        al_tail(ops),
        b,
        hname,
        pos,
        al_cons(al_cons(b, al_nth(pos, al_nth(int64_t{2}, op))), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_uiv_in_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), b, hname, pos, acc);
    } else {
      return xa_air_uiv_in_ops(al_tail(ops), b, hname, pos, acc);
    }
  }
}

/// True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
/// or is a constant immediate multiple of 8 (proven fit61).
// local
[[nodiscard]] AlVal xa_air_uiv_fix_bits_p(auto opnd, auto valtbl, auto blks) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    return (al_is_int(k) &&
      (!al_is_f64(k)) &&
      (al_mod(k, int64_t{8}) == int64_t{0}) &&
      (k >= int64_t{-4611686018427387904LL}) &&
      (k <= int64_t{4611686018427387903LL}));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto site = xa_air_opt_licm_site(vn, valtbl, blks);
    return al_and(
      (!al_is_null(site)),
      [&]() -> AlVal {
        return al_and(
          (!(al_is_null(al_nth(int64_t{1}, site)))),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ins = al_nth(int64_t{1}, site);
              const auto args = xa_air_inst_args(ins);
              return al_and(
                al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")),
                        [&]() -> AlVal {
                          return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(args)), valtbl), "fix");
                        }
                      );
                    }
                  );
                }
              );
            }();
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
/// returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
// local
[[nodiscard]] AlVal xa_air_uiv_check_uses(auto blks, int64_t nb, auto iv, auto iv_bits, auto back_var, auto valtbl) {
  return xa_air_uiv_chk_blks(
    blks,
    int64_t{0},
    nb,
    iv,
    iv_bits,
    back_var,
    valtbl,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`.
// local
[[nodiscard]] AlVal xa_air_uiv_chk_blks(auto blks, int64_t b, int64_t nb, auto iv, auto iv_bits, auto back_var, auto valtbl, auto step_op, auto sub8_m, auto cmps, auto sars) {
  if (b >= nb) {
    if ((!al_is_null(step_op)) && (al_is_pair(sub8_m) || al_is_pair(sars))) {
      return al_list(step_op, sub8_m, cmps, sars);
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_uiv_chk_insts(
      insts,
      int64_t{0},
      al_len(insts),
      iv,
      iv_bits,
      back_var,
      valtbl,
      blks,
      step_op,
      sub8_m,
      cmps,
      sars
    );
    if (al_is_null(ir)) {
      return nullptr;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      if (al_truthy(xa_air_uiv_ops_mention_p(targs, iv, iv_bits))) {
        return nullptr;
      } else {
        return xa_air_uiv_chk_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          iv,
          iv_bits,
          back_var,
          valtbl,
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          al_nth(int64_t{2}, ir),
          al_nth(int64_t{3}, ir)
        );
      }
    }
  }
}

/// True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`).
// local
[[nodiscard]] AlVal xa_air_uiv_ops_mention_p(auto ops, auto v1, auto v2) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    (al_equal(xa_air_v_op_arg1(al_head(ops)), v1) ||
      al_equal(xa_air_v_op_arg1(al_head(ops)), v2))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    return xa_air_uiv_ops_mention_p(
      xa_append_fast(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      v1,
      v2
    );
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_uiv_ops_mention_p(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      v1,
      v2
    );
  } else {
    return xa_air_uiv_ops_mention_p(al_tail(ops), v1, v2);
  }
}

/// Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use.
// local
[[nodiscard]] AlVal xa_air_uiv_chk_insts(auto insts, int64_t i, int64_t n, auto iv, auto iv_bits, auto back_var, auto valtbl, auto blks, auto step_op, auto sub8_m, auto cmps, auto sars) {
  if (i >= n) {
    return al_list(step_op, sub8_m, cmps, sars);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto has_iv = xa_air_uiv_ops_mention_p(args, iv, "__none__");
    const auto has_b = xa_air_uiv_ops_mention_p(args, iv_bits, "__none__");
    if ((!al_truthy(has_iv)) && (!al_truthy(has_b))) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        step_op,
        sub8_m,
        cmps,
        sars
      );
    } else if (al_truthy(has_iv) &&
      (!al_truthy(has_b)) &&
      al_truthy(one) &&
      al_equal(d0, iv_bits) &&
      al_equal(op, "l.val.bits")) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        step_op,
        sub8_m,
        cmps,
        sars
      );
    } else if (al_truthy(has_iv)) {
      return nullptr;
    } else if (al_truthy(one) &&
      (al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), iv_bits) &&
      al_truthy(xa_air_uiv_fix_bits_p(al_nth(int64_t{1}, args), valtbl, blks))) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        step_op,
        sub8_m,
        al_cons(al_cons(d0, al_nth(int64_t{1}, args)), cmps),
        sars
      );
    } else if (al_truthy(one) &&
      ((al_equal(op, "l.sub") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), iv_bits) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{8})) ||
        (al_equal(op, "l.add") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), iv_bits) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), iv_bits)))) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        step_op,
        al_cons(al_cons(d0, (al_equal(op, "l.add") ? al_sym("dbl") : al_sym("sub1"))), sub8_m),
        cmps,
        sars
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.sar") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), iv_bits) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{3})) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        step_op,
        sub8_m,
        cmps,
        al_cons(d0, sars)
      );
    } else if (al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_null(step_op) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), iv_bits) &&
      al_truthy(xa_air_uiv_fix_bits_p(al_nth(int64_t{1}, args), valtbl, blks)) &&
      al_truthy([&]() -> AlVal {
        const auto bsite = xa_air_opt_licm_site(back_var, valtbl, blks);
        return ((!al_is_null(bsite)) &&
          (!(al_is_null(al_nth(int64_t{1}, bsite)))) &&
          al_equal(al_str(xa_air_inst_op(al_nth(int64_t{1}, bsite))), "l.fix.word") &&
          al_is_pair(xa_air_inst_args(al_nth(int64_t{1}, bsite))) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(al_nth(int64_t{1}, bsite)))), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(al_nth(int64_t{1}, bsite)))), d0));
      }())) {
      return xa_air_uiv_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        back_var,
        valtbl,
        blks,
        al_cons(d0, al_nth(int64_t{1}, args)),
        sub8_m,
        cmps,
        sars
      );
    } else {
      return nullptr;
    }
  }
}

/// Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil.
// local
[[nodiscard]] AlVal xa_air_uiv_sub8_kind(auto vn, auto sub8_m) {
  if (al_is_null(sub8_m)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(sub8_m)), vn)) {
    return al_tail(al_head(sub8_m));
  } else {
    return xa_air_uiv_sub8_kind(vn, al_tail(sub8_m));
  }
}

// local
[[nodiscard]] AlVal xa_air_uiv_sub8_names(auto sub8_m, auto acc) {
  if (al_is_null(sub8_m)) {
    return acc;
  } else {
    return xa_air_uiv_sub8_names(al_tail(sub8_m), al_cons(al_head(al_head(sub8_m)), acc));
  }
}

/// Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses).
// local
[[nodiscard]] AlVal xa_air_uiv_check_sub8s(auto blks, int64_t b, int64_t nb, auto sub8_m, auto sar_m) {
  if (b >= nb) {
    return sar_m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_uiv_chk_sub8_insts(insts, int64_t{0}, al_len(insts), sub8_m, sar_m);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      if (al_truthy(xa_air_uiv_any_in_ops_p(targs, xa_air_uiv_sub8_names(sub8_m, nullptr)))) {
        return nullptr;
      } else {
        return xa_air_uiv_check_sub8s(blks, al_fx_add(b, int64_t{1}), nb, sub8_m, r);
      }
    }
  }
}

/// True when any variable name in list `vs` appears in operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_uiv_any_in_ops_p(auto ops, auto vs) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if (al_truthy(xa_air_uiv_ops_mention_p(ops, al_head(vs), "__none__"))) {
    return true;
  } else {
    return xa_air_uiv_any_in_ops_p(ops, al_tail(vs));
  }
}

/// Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`.
// local
[[nodiscard]] AlVal xa_air_uiv_chk_sub8_insts(auto insts, int64_t i, int64_t n, auto sub8_m, auto sar_m) {
  if (i >= n) {
    return sar_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto snames = xa_air_uiv_sub8_names(sub8_m, nullptr);
    if (!(al_truthy(xa_air_uiv_any_in_ops_p(args, snames)))) {
      return xa_air_uiv_chk_sub8_insts(insts, al_fx_add(i, int64_t{1}), n, sub8_m, sar_m);
    } else if (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(op, "l.sar") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      (!(al_is_null(xa_air_uiv_sub8_kind(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), sub8_m)))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) == int64_t{3})) {
      return xa_air_uiv_chk_sub8_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sub8_m,
        al_put(sar_m, xa_air_v_dst_name(al_head(dsts)), xa_air_uiv_sub8_kind(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), sub8_m))
      );
    } else {
      return nullptr;
    }
  }
}

/// Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`).
// local
[[nodiscard]] AlVal xa_air_uiv_count_ops(auto ops, auto vn, int64_t acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), vn)) {
      return xa_air_uiv_count_ops(al_tail(ops), vn, al_fx_add(acc, int64_t{1}));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_uiv_count_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), vn, acc);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_uiv_count_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), vn, acc);
    } else {
      return xa_air_uiv_count_ops(al_tail(ops), vn, acc);
    }
  }
}

/// Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`.
// local
[[nodiscard]] AlVal xa_air_uiv_single_use_p(auto blks, int64_t b, int64_t nb, auto vn, auto allow_dst, int64_t want_tc, int64_t tc) {
  if (b >= nb) {
    return (tc == want_tc);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    if (!(al_truthy(xa_air_uiv_su_insts(insts, int64_t{0}, al_len(insts), vn, allow_dst)))) {
      return nullptr;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto add_c = al_if(al_is_null(tm), [&]() { return int64_t{0}; }, [&]() { return xa_air_uiv_count_ops(xa_air_term_args(tm), vn, int64_t{0}); });
      if (al_fx_add(tc, add_c) > want_tc) {
        return nullptr;
      } else {
        return xa_air_uiv_single_use_p(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          vn,
          allow_dst,
          want_tc,
          al_fx_add(tc, add_c)
        );
      }
    }
  }
}

/// Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`.
// local
[[nodiscard]] AlVal xa_air_uiv_su_insts(auto insts, int64_t i, int64_t n, auto vn, auto allow_dst) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__")) &&
      (al_is_null(allow_dst) || (!(al_equal(d0, allow_dst))))) {
      return nullptr;
    } else {
      return xa_air_uiv_su_insts(insts, al_fx_add(i, int64_t{1}), n, vn, allow_dst);
    }
  }
}

/// Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil.
// local
[[nodiscard]] AlVal xa_air_uiv_src_rng(auto src, auto valtbl) {
  if (al_eq(al_head(src), al_sym("imm"))) {
    return al_cons(al_tail(src), al_tail(src));
  } else if (al_eq(al_head(src), al_sym("pre-val")) &&
    al_eq(xa_air_v_op_tag(al_tail(src)), al_sym("var"))) {
    return xa_air_opt_kb_param_rng(xa_air_v_val_facts(xa_air_v_op_arg1(al_tail(src)), valtbl));
  } else {
    return nullptr;
  }
}

/// True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry.
// local
[[nodiscard]] AlVal xa_air_uiv_has_dbl_p(auto sub8_m) {
  if (al_is_null(sub8_m)) {
    return nullptr;
  } else if (al_eq(al_tail(al_head(sub8_m)), al_sym("dbl"))) {
    return true;
  } else {
    return xa_air_uiv_has_dbl_p(al_tail(sub8_m));
  }
}

/// Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`).
// local
[[nodiscard]] AlVal xa_air_uiv_nowrap_p(auto iv_fs, auto step_src, auto valtbl, auto has_dbl) {
  const auto ir = xa_air_opt_kb_param_rng(iv_fs);
  const auto sr = xa_air_uiv_src_rng(step_src, valtbl);
  return (al_is_pair(ir) &&
    al_is_pair(sr) &&
    ((al_head(ir) - int64_t{1}) >= int64_t{-576460752303423488LL}) &&
    ((al_head(ir) + al_head(sr)) >= int64_t{-576460752303423488LL}) &&
    ((al_tail(ir) + al_tail(sr)) <= int64_t{576460752303423487LL}) &&
    ((al_head(ir) - al_tail(sr)) >= int64_t{-576460752303423488LL}) &&
    ((al_tail(ir) - al_head(sr)) <= int64_t{576460752303423487LL}) &&
    ((!al_truthy(has_dbl)) ||
      ((al_head(ir) >= int64_t{-576460752303423487LL}) &&
        (al_tail(ir) <= int64_t{576460752303423487LL}))));
}

/// True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
/// loop-invariant block param passed unchanged on the back-edge!).
// local
[[nodiscard]] AlVal xa_air_uiv_inv_src(auto opnd, auto pre_bid, auto hbid, auto blks, auto valtbl) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    return al_cons(al_sym("imm"), al_div(xa_air_v_op_arg1(opnd), int64_t{8}));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto site = xa_air_opt_licm_site(vn, valtbl, blks);
    if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
      return nullptr;
    } else {
      const auto ins = al_nth(int64_t{1}, site);
      const auto src_op = al_head(xa_air_inst_args(ins));
      const auto sbid = al_nth(int64_t{0}, site);
      if (!(al_eq(xa_air_v_op_tag(src_op), al_sym("var")))) {
        return nullptr;
      } else if (sbid == pre_bid) {
        return al_cons(al_sym("pre-bits"), vn);
      } else {
        const auto svn = xa_air_v_op_arg1(src_op);
        const auto hblk = al_vec_ref(blks, hbid);
        const auto hps = xa_air_blk_params(hblk);
        const auto idx = xa_air_uiv_bp_idx(hps, svn, int64_t{0});
        if (idx < int64_t{0}) {
          return nullptr;
        } else {
          const auto eds = xa_air_uiv_in_edges(
            blks,
            int64_t{0},
            al_len(blks),
            al_str(xa_air_blk_name(hblk)),
            idx,
            nullptr
          );
          if ((xa_list_len(eds) == int64_t{2}) &&
            (al_head(al_nth(int64_t{0}, eds)) == pre_bid) &&
            al_eq(xa_air_v_op_tag(al_tail(al_nth(int64_t{1}, eds))), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_tail(al_nth(int64_t{1}, eds))), svn)) {
            return al_cons(al_sym("pre-val"), al_tail(al_nth(int64_t{0}, eds)));
          } else {
            return nullptr;
          }
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Return 0-based index of parameter `nm` in `ps`, or -1 if absent.
// local
[[nodiscard]] AlVal xa_air_uiv_bp_idx(auto ps, auto nm, int64_t i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return i;
  } else {
    return xa_air_uiv_bp_idx(al_tail(ps), nm, al_fx_add(i, int64_t{1}));
  }
}

/// Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`.
// local
[[nodiscard]] AlVal xa_air_uiv_emit_pre(auto src, auto pfx, auto pre_rev) {
  if (al_eq(al_head(src), al_sym("imm"))) {
    return al_cons(al_list(al_sym("imm-i"), al_tail(src)), pre_rev);
  } else if (al_eq(al_head(src), al_sym("pre-bits"))) {
    const auto un = al_cat(pfx, "_u");
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(un, "i64")),
      "l.sar",
      al_list(al_list(al_sym("var"), al_tail(src)), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return al_cons(al_list(al_sym("var"), un), al_cons(i1, pre_rev));
  } else {
    const auto bn = al_cat(pfx, "_b");
    const auto un = al_cat(pfx, "_u");
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(bn, "i64")),
      "l.val.bits",
      al_list(al_tail(src)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      al_list(al_list(un, "i64")),
      "l.sar",
      al_list(al_list(al_sym("var"), bn), al_list(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return al_cons(al_list(al_sym("var"), un), al_cons(i2, al_cons(i1, pre_rev)));
  }
}

/// Rewrite instructions of one block for unboxed IV `iv_u`.
// local
[[nodiscard]] AlVal xa_air_uiv_rw_insts(auto insts, int64_t i, int64_t n, auto iv_bits, auto iv_u, auto add_var, auto step_u, auto back_var, auto sub8_m, auto sar_m, auto cmp_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_truthy(one) &&
      (al_equal(d0, iv_bits) ||
        al_equal(d0, back_var) ||
        (!(al_is_null(xa_air_uiv_sub8_kind(d0, sub8_m)))))) {
      return xa_air_uiv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        add_var,
        step_u,
        back_var,
        sub8_m,
        sar_m,
        cmp_m,
        acc
      );
    } else if (al_truthy(one) && al_equal(d0, add_var)) {
      const auto nins = xa_air_mk_inst(
        dsts,
        xa_air_inst_op(ins),
        al_list(al_list(al_sym("var"), iv_u), step_u),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_uiv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        add_var,
        step_u,
        back_var,
        sub8_m,
        sar_m,
        cmp_m,
        al_cons(nins, acc)
      );
    } else if (al_truthy(one) && (!(al_is_null(al_get(sar_m, d0))))) {
      const auto sk = al_get(sar_m, d0);
      const auto nins = [&]() -> AlVal {
        if (al_eq(sk, al_sym("id"))) {
          return xa_air_mk_inst(
            dsts,
            "l.or",
            al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          );
        } else if (al_eq(sk, al_sym("dbl"))) {
          return xa_air_mk_inst(
            dsts,
            "l.add",
            al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("var"), iv_u)),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          );
        } else {
          return xa_air_mk_inst(
            dsts,
            "l.sub",
            al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("imm-i"), int64_t{1})),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          );
        }
      }();
      return xa_air_uiv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        add_var,
        step_u,
        back_var,
        sub8_m,
        sar_m,
        cmp_m,
        al_cons(nins, acc)
      );
    } else if (al_truthy(one) && (!(al_is_null(al_get(cmp_m, d0))))) {
      const auto nins = xa_air_mk_inst(
        dsts,
        xa_air_inst_op(ins),
        al_list(al_list(al_sym("var"), iv_u), al_get(cmp_m, d0)),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_uiv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        add_var,
        step_u,
        back_var,
        sub8_m,
        sar_m,
        cmp_m,
        al_cons(nins, acc)
      );
    } else {
      return xa_air_uiv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        add_var,
        step_u,
        back_var,
        sub8_m,
        sar_m,
        cmp_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Replace element at 0-based index `pos` in list `xs` with `v`.
[[nodiscard]] AlVal xa_air_uiv_set_nth(auto xs, int64_t pos, auto v, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (pos == int64_t{0}) {
    return xa_air_uiv_set_nth(al_tail(xs), int64_t{-1}, v, al_cons(v, acc));
  } else {
    return xa_air_uiv_set_nth(
      al_tail(xs),
      al_fx_sub(pos, int64_t{1}),
      v,
      al_cons(al_head(xs), acc)
    );
  }
}

/// Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`.
// local
[[nodiscard]] AlVal xa_air_uiv_rw_term(auto tm, auto hname, int64_t pos, auto new_op) {
  if (al_is_null(tm)) {
    return tm;
  } else {
    return xa_air_mk_term(
      xa_air_term_op(tm),
      xa_air_uiv_rw_tops(xa_air_term_args(tm), hname, pos, new_op, nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
  }
}

/// Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`.
// local
[[nodiscard]] AlVal xa_air_uiv_rw_one_bref(auto op, auto hname, int64_t pos, auto new_op) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(op)), hname)) {
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(op),
      xa_air_uiv_set_nth(al_nth(int64_t{2}, op), pos, new_op, nullptr)
    );
  } else {
    return op;
  }
}

/// Rewrite terminator operand list `ops` updating edges targeting `hname`.
// local
[[nodiscard]] AlVal xa_air_uiv_rw_tops(auto ops, auto hname, int64_t pos, auto new_op, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_uiv_rw_tops(
        al_tail(ops),
        hname,
        pos,
        new_op,
        al_cons(xa_air_uiv_rw_one_bref(op, hname, pos, new_op), acc)
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_uiv_rw_tops(
        al_tail(ops),
        hname,
        pos,
        new_op,
        al_cons(al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, op),
          xa_air_uiv_rw_one_bref(al_nth(int64_t{2}, op), hname, pos, new_op)
        ), acc)
      );
    } else {
      return xa_air_uiv_rw_tops(al_tail(ops), hname, pos, new_op, al_cons(op, acc));
    }
  }
}

/// Collect all variable names referenced inside relational facts across `fn` (params + insts).
[[nodiscard]] AlVal xa_air_uiv_fact_refs(auto fn, auto blks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_uiv_fact_refs_is(insts, int64_t{0}, al_len(insts), _x_th_2);
    return xa_air_uiv_fact_refs(fn, blks, al_fx_add(b, int64_t{1}), nb, _x_th_3);
  }
}

/// Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`.
// local
[[nodiscard]] AlVal xa_air_uiv_fact_refs_is(auto insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_uiv_fact_refs_is(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_dbp_mark_facts(xa_air_inst_facts(al_vec_ref(insts, i)), acc)
    );
  }
}

/// True when none of the variable names in `vs` appear in fact-reference map `fm`.
// local
[[nodiscard]] AlVal xa_air_uiv_no_fact_refs_p(auto vs, auto fm) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_has(fm, al_head(vs))) {
    return nullptr;
  } else {
    return xa_air_uiv_no_fact_refs_p(al_tail(vs), fm);
  }
}

/// Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`.
// local
[[nodiscard]] AlVal xa_air_uiv_add_id_sars(auto sars, auto m) {
  if (al_is_null(sars)) {
    return m;
  } else {
    return xa_air_uiv_add_id_sars(al_tail(sars), al_put(m, al_head(sars), al_sym("id")));
  }
}

/// Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`.
// local
[[nodiscard]] AlVal xa_air_uiv_try_param(auto fn, auto blks, auto hbid, auto pre_bid, int64_t pos, auto valtbl) {
  const auto hblk = al_vec_ref(blks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto p = al_nth(pos, xa_air_blk_params(hblk));
  const auto iv = xa_air_v_param_name(p);
  const auto iv_fs = xa_air_v_param_facts(p);
  const auto eds = xa_air_uiv_in_edges(blks, int64_t{0}, al_len(blks), hname, pos, nullptr);
  if (!(al_equal(al_str(xa_air_v_param_type(p)), "val") &&
    al_truthy(xa_air_v_has_fact_p(iv_fs, "fix")) &&
    (!(al_has(valtbl, al_cat("uiv_", iv)))) &&
    (xa_list_len(eds) == int64_t{2}) &&
    (al_head(al_nth(int64_t{0}, eds)) == pre_bid) &&
    al_eq(xa_air_v_op_tag(al_tail(al_nth(int64_t{1}, eds))), al_sym("var")))) {
    return nullptr;
  } else {
    const auto init_op = al_tail(al_nth(int64_t{0}, eds));
    const auto back_bid = al_head(al_nth(int64_t{1}, eds));
    const auto back_var = xa_air_v_op_arg1(al_tail(al_nth(int64_t{1}, eds)));
    const auto hinsts = xa_air_blk_insts(hblk);
    const auto iv_bits = xa_air_uiv_find_vbits(hinsts, int64_t{0}, al_len(hinsts), iv);
    if (al_is_null(iv_bits) ||
      (!(al_truthy(xa_air_uiv_single_use_p(
        blks,
        int64_t{0},
        al_len(blks),
        back_var,
        nullptr,
        int64_t{1},
        int64_t{0}
      ))))) {
      return nullptr;
    } else {
      const auto ur = xa_air_uiv_check_uses(blks, al_len(blks), iv, iv_bits, back_var, valtbl);
      if (al_is_null(ur)) {
        return nullptr;
      } else {
        const auto add_var = al_head(al_nth(int64_t{0}, ur));
        const auto step_op = al_tail(al_nth(int64_t{0}, ur));
        const auto sub8_m = al_nth(int64_t{1}, ur);
        const auto cmps = al_nth(int64_t{2}, ur);
        const auto sars = al_nth(int64_t{3}, ur);
        const auto sar_m0 = xa_air_uiv_check_sub8s(blks, int64_t{0}, al_len(blks), sub8_m, AlMap{});
        const auto sar_m = al_if(al_is_null(sar_m0), [&]() { return nullptr; }, [&]() { return xa_air_uiv_add_id_sars(sars, sar_m0); });
        const auto step_src = xa_air_uiv_inv_src(step_op, pre_bid, hbid, blks, valtbl);
        const auto lim_r = xa_air_uiv_build_cmps(cmps, pre_bid, hbid, blks, valtbl, nullptr);
        const auto frefs = xa_air_uiv_fact_refs(
          fn,
          blks,
          int64_t{0},
          al_len(blks),
          xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
        );
        if (al_is_null(sar_m) ||
          al_is_null(step_src) ||
          al_is_null(lim_r) ||
          (!(al_truthy(xa_air_uiv_nowrap_p(iv_fs, step_src, valtbl, xa_air_uiv_has_dbl_p(sub8_m))))) ||
          (!(al_truthy(xa_air_uiv_no_fact_refs_p(
            al_cons(iv, al_cons(iv_bits, al_cons(add_var, al_cons(back_var, xa_air_uiv_sub8_names(sub8_m, nullptr))))),
            frefs
          )))) ||
          (!(al_truthy(xa_air_uiv_fresh_names_p(iv, al_tail(lim_r), valtbl)))) ||
          (!(al_truthy(xa_air_uiv_single_use_p(
            blks,
            int64_t{0},
            al_len(blks),
            add_var,
            back_var,
            int64_t{0},
            int64_t{0}
          ))))) {
          return nullptr;
        } else {
          return xa_air_uiv_apply(
            fn,
            blks,
            hbid,
            pre_bid,
            back_bid,
            pos,
            iv,
            iv_bits,
            init_op,
            add_var,
            step_src,
            back_var,
            sub8_m,
            sar_m,
            lim_r
          );
        }
      }
    }
  }
}

/// Verify none of the synthesized `uiv*` temp names already exist in `valtbl`.
// local
[[nodiscard]] AlVal xa_air_uiv_fresh_names_p(auto iv, auto lims, auto valtbl) {
  return al_and(
    (!(al_has(valtbl, al_cat("uivi_", al_cat(iv, "_b"))))),
    [&]() -> AlVal {
      return al_and(
        (!(al_has(valtbl, al_cat("uivi_", al_cat(iv, "_u"))))),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(valtbl, al_cat("uivs_", al_cat(iv, "_b"))))),
            [&]() -> AlVal {
              return al_and(
                (!(al_has(valtbl, al_cat("uivs_", al_cat(iv, "_u"))))),
                [&]() -> AlVal {
                  return xa_air_uiv_fresh_lims_p(iv, lims, int64_t{0}, valtbl);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`.
// local
[[nodiscard]] AlVal xa_air_uiv_fresh_lims_p(auto iv, auto lims, int64_t k, auto valtbl) {
  if (al_is_null(lims)) {
    return true;
  } else {
    const auto pfx = al_cat("uivl_", al_cat(iv, al_cat("_", al_str(k))));
    if (al_has(valtbl, al_cat(pfx, "_b")) || al_has(valtbl, al_cat(pfx, "_u"))) {
      return nullptr;
    } else {
      return xa_air_uiv_fresh_lims_p(iv, al_tail(lims), al_fx_add(k, int64_t{1}), valtbl);
    }
  }
}

/// Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`.
[[nodiscard]] AlVal xa_air_uiv_find_vbits(auto insts, int64_t i, int64_t n, auto iv) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(args)), iv)) {
      return xa_air_v_dst_name(al_head(dsts));
    } else {
      return xa_air_uiv_find_vbits(insts, al_fx_add(i, int64_t{1}), n, iv);
    }
  }
}

/// Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`.
// local
[[nodiscard]] AlVal xa_air_uiv_build_cmps(auto cmps, auto pre_bid, auto hbid, auto blks, auto valtbl, auto acc) {
  if (al_is_null(cmps)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto src = xa_air_uiv_inv_src(al_tail(al_head(cmps)), pre_bid, hbid, blks, valtbl);
    if (al_is_null(src)) {
      return nullptr;
    } else {
      return xa_air_uiv_build_cmps(
        al_tail(cmps),
        pre_bid,
        hbid,
        blks,
        valtbl,
        al_cons(al_cons(al_head(al_head(cmps)), src), acc)
      );
    }
  }
}

/// Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets.
// local
[[nodiscard]] AlVal xa_air_uiv_apply(auto fn, auto blks, auto hbid, auto pre_bid, auto back_bid, auto pos, auto iv, auto iv_bits, auto init_op, auto add_var, auto step_src, auto back_var, auto sub8_m, auto sar_m, auto lim_r) {
  const auto hblk = al_vec_ref(blks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto pblk = al_vec_ref(blks, pre_bid);
  const auto pinsts = xa_air_blk_insts(pblk);
  const auto iv_u = al_cat("uiv_", iv);
  const auto r0 = xa_air_uiv_emit_pre(
    al_cons(al_sym("pre-val"), init_op),
    al_cat("uivi_", iv),
    xa_air_opt_gvn_prefix(pinsts, int64_t{0}, al_len(pinsts), nullptr)
  );
  const auto init_u = al_head(r0);
  const auto r1 = xa_air_uiv_emit_pre(step_src, al_cat("uivs_", iv), al_tail(r0));
  const auto step_u = al_head(r1);
  const auto r2 = xa_air_uiv_emit_lims(al_tail(lim_r), iv, int64_t{0}, al_tail(r1), AlMap{});
  const auto pre_insts = xa_air_list_to_vec(al_reverse(al_head(r2)));
  const auto cmp_m = al_tail(r2);
  const auto nb = al_len(blks);
  const auto nblks = xa_air_uiv_rw_blks(
    blks,
    int64_t{0},
    nb,
    hbid,
    pre_bid,
    back_bid,
    hname,
    pos,
    pre_insts,
    init_u,
    iv_u,
    iv_bits,
    add_var,
    step_u,
    back_var,
    sub8_m,
    sar_m,
    cmp_m,
    nullptr
  );
  return xa_air_opt_l_fn_pre(xa_air_opt_rebuild_fn(fn, nblks));
}

/// Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names.
// local
[[nodiscard]] AlVal xa_air_uiv_emit_lims(auto lims, auto iv, int64_t k, auto pre_rev, auto cmp_m) {
  if (al_is_null(lims)) {
    return al_cons(pre_rev, cmp_m);
  } else {
    const auto r = xa_air_uiv_emit_pre(
      al_tail(al_head(lims)),
      al_cat("uivl_", al_cat(iv, al_cat("_", al_str(k)))),
      pre_rev
    );
    return xa_air_uiv_emit_lims(
      al_tail(lims),
      iv,
      al_fx_add(k, int64_t{1}),
      al_tail(r),
      al_put(cmp_m, al_head(al_head(lims)), al_head(r))
    );
  }
}

/// Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges.
// local
[[nodiscard]] AlVal xa_air_uiv_rw_blks(auto blks, int64_t b, int64_t nb, auto hbid, auto pre_bid, auto back_bid, auto hname, auto pos, auto pre_insts, auto init_u, auto iv_u, auto iv_bits, auto add_var, auto step_u, auto back_var, auto sub8_m, auto sar_m, auto cmp_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto nbp = [&]() -> AlVal {
      if (b == hbid) {
        return xa_air_uiv_set_nth(
          xa_air_blk_params(blk),
          al_narrow<int64_t>(pos),
          al_list(iv_u, "i64", nullptr),
          nullptr
        );
      } else {
        return xa_air_blk_params(blk);
      }
    }();
    const auto nins = [&]() -> AlVal {
      if (b == pre_bid) {
        return pre_insts;
      } else {
        return xa_air_uiv_rw_insts(
          xa_air_blk_insts(blk),
          int64_t{0},
          al_len(xa_air_blk_insts(blk)),
          iv_bits,
          iv_u,
          add_var,
          step_u,
          back_var,
          sub8_m,
          sar_m,
          cmp_m,
          nullptr
        );
      }
    }();
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (b == pre_bid) {
        return xa_air_uiv_rw_term(tm, hname, al_narrow<int64_t>(pos), init_u);
      } else if (b == back_bid) {
        return xa_air_uiv_rw_term(tm, hname, al_narrow<int64_t>(pos), al_list(al_sym("var"), add_var));
      } else {
        return tm;
      }
    }();
    return xa_air_uiv_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      pre_bid,
      back_bid,
      hname,
      pos,
      pre_insts,
      init_u,
      iv_u,
      iv_bits,
      add_var,
      step_u,
      back_var,
      sub8_m,
      sar_m,
      cmp_m,
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, nins, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

/// Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`).
[[nodiscard]] AlVal xa_air_opt_unbox_tag_iv_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if (nb < int64_t{3}) {
    return fn;
  } else {
    return xa_air_uiv_scan_blks(
      fn,
      blks,
      int64_t{1},
      nb,
      xa_air_fn_valtbl(fn),
      xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{})
    );
  }
}

/// Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV.
// local
[[nodiscard]] AlVal xa_air_uiv_scan_blks(auto fn, auto blks, int64_t b, int64_t nb, auto valtbl, auto inst_tgts) {
  if (b >= nb) {
    return fn;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto pblk = al_vec_ref(blks, al_fx_sub(b, int64_t{1}));
    const auto ptm = xa_air_blk_term(pblk);
    const auto pre_ok = al_and(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"),
      [&]() -> AlVal {
        return ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
          (!(al_has(inst_tgts, bn))) &&
          (!al_is_null(ptm)) &&
          al_equal(al_str(xa_air_term_op(ptm)), "jump") &&
          al_is_pair(xa_air_term_args(ptm)) &&
          al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(ptm)))), bn));
      }
    );
    const auto hit = [&]() -> AlVal {
      if (al_truthy(pre_ok)) {
        return xa_air_uiv_scan_ps(
          fn,
          blks,
          b,
          al_fx_sub(b, int64_t{1}),
          int64_t{0},
          xa_list_len(xa_air_blk_params(blk)),
          valtbl
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return xa_air_uiv_scan_blks(fn, blks, al_fx_add(b, int64_t{1}), nb, valtbl, inst_tgts);
    } else {
      return hit;
    }
  }
}

/// Try unboxing each parameter `p..np-1` of header `hbid`.
// local
[[nodiscard]] AlVal xa_air_uiv_scan_ps(auto fn, auto blks, auto hbid, auto pre_bid, int64_t p, int64_t np, auto valtbl) {
  if (p >= np) {
    return nullptr;
  } else {
    const auto r = xa_air_uiv_try_param(fn, blks, hbid, pre_bid, p, valtbl);
    if (al_is_null(r)) {
      return xa_air_uiv_scan_ps(fn, blks, hbid, pre_bid, al_fx_add(p, int64_t{1}), np, valtbl);
    } else {
      return r;
    }
  }
}

/// Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length.
// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_insts(auto insts, int64_t i, int64_t n, auto fname, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto keep = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return nullptr;
      } else if ((al_equal(op, "l.copy") || al_equal(op, "h.refine")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return al_has(st, xa_air_v_op_arg1(al_head(args)));
      } else if (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        al_truthy(xa_air_ipa_lr_set_rt_p(al_str(xa_air_v_op_arg1(al_head(args))))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
        return al_has(st, xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
      } else if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(args))), fname) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
        return al_has(st, xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
      } else {
        return nullptr;
      }
    }();
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(keep)) {
        return al_put(st, d0, true);
      } else if (al_is_null(d0)) {
        return st;
      } else if (al_has(st, d0)) {
        return al_del(st, d0);
      } else {
        return st;
      }
    }();
    return xa_air_ipa_lr_lpres_insts(insts, al_fx_add(i, int64_t{1}), n, fname, st1);
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_edge(auto ref, auto blks, auto blkidx, auto st, auto bmap) {
  if (!(al_is_pair(ref) && al_eq(al_head(ref), al_sym("blk-ref")))) {
    return bmap;
  } else {
    const auto ti = al_get(blkidx, al_nth(int64_t{1}, ref));
    const auto eargs = al_nth(int64_t{2}, ref);
    if (al_is_null(ti)) {
      return bmap;
    } else {
      return xa_air_ipa_lr_lpres_merge_bps(
        ti,
        xa_air_blk_params(al_vec_ref(blks, ti)),
        eargs,
        st,
        int64_t{0},
        bmap
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_merge_bps(auto ti, auto bps, auto eargs, auto st, int64_t j, auto bmap) {
  if (al_is_null(bps)) {
    return bmap;
  } else {
    const auto k = al_cat(al_str(ti), ":", al_str(j));
    const auto ok = (al_is_pair(eargs) &&
      al_eq(xa_air_v_op_tag(al_head(eargs)), al_sym("var")) &&
      al_has(st, xa_air_v_op_arg1(al_head(eargs))));
    const auto cur = al_get(bmap, k);
    const auto nv = [&]() -> AlVal {
      if (al_eq(cur, al_sym("bad"))) {
        return al_sym("bad");
      } else if (al_truthy(ok)) {
        return al_sym("ok");
      } else {
        return al_sym("bad");
      }
    }();
    return xa_air_ipa_lr_lpres_merge_bps(
      ti,
      al_tail(bps),
      al_if(al_is_pair(eargs), [&]() { return al_tail(eargs); }, [&]() { return nullptr; }),
      st,
      al_fx_add(j, int64_t{1}),
      al_put(bmap, k, nv)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_load_bps(auto ti, auto bps, int64_t j, auto bmap, auto st) {
  if (al_is_null(bps)) {
    return st;
  } else {
    const auto pn = xa_air_v_param_name(al_head(bps));
    const auto v = al_get(bmap, al_cat(al_str(ti), ":", al_str(j)));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(v, al_sym("ok"))) {
        return al_put(st, pn, true);
      } else if (al_has(st, pn)) {
        return al_del(st, pn);
      } else {
        return st;
      }
    }();
    return xa_air_ipa_lr_lpres_load_bps(ti, al_tail(bps), al_fx_add(j, int64_t{1}), bmap, st1);
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_pass(auto rpo, auto idom, auto blks, auto blkidx, auto fname, auto p0nm, auto bmap, auto ex_m, auto ok_p, auto ret_seen) {
  if (al_is_null(rpo) || (!al_truthy(ok_p))) {
    return al_list(ok_p, bmap, ret_seen);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blks, b);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
      return al_list(nullptr, bmap, nullptr);
    } else {
      const auto dom_st = [&]() -> AlVal {
        if (b == int64_t{0}) {
          if (al_eq(al_get(bmap, "0:0"), al_sym("bad"))) {
            return AlMap{};
          } else {
            return al_put(AlMap{}, p0nm, true);
          }
        } else {
          const auto d = al_get(idom, b);
          if (al_is_null(d)) {
            return AlMap{};
          } else {
            const auto s = al_get(ex_m, d);
            if (al_is_null(s)) {
              return AlMap{};
            } else {
              return s;
            }
          }
        }
      }();
      const auto st0 = al_if((b == int64_t{0}), [&]() { return dom_st; }, [&]() { return xa_air_ipa_lr_lpres_load_bps(b, xa_air_blk_params(blk), int64_t{0}, bmap, dom_st); });
      const auto insts = xa_air_blk_insts(blk);
      const auto st1 = xa_air_ipa_lr_lpres_insts(insts, int64_t{0}, al_len(insts), fname, st0);
      const auto ex1 = al_put(ex_m, b, st1);
      const auto term = xa_air_blk_term(blk);
      const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
      const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
      if (al_equal(top, "jump") && al_is_pair(targs)) {
        return xa_air_ipa_lr_lpres_pass(
          al_tail(rpo),
          idom,
          blks,
          blkidx,
          fname,
          p0nm,
          xa_air_ipa_lr_lpres_edge(al_head(targs), blks, blkidx, st1, bmap),
          ex1,
          true,
          ret_seen
        );
      } else if (al_equal(top, "br") && (xa_list_len(targs) >= int64_t{3})) {
        const auto bm1 = xa_air_ipa_lr_lpres_edge(al_nth(int64_t{1}, targs), blks, blkidx, st1, bmap);
        const auto bm2 = xa_air_ipa_lr_lpres_edge(al_nth(int64_t{2}, targs), blks, blkidx, st1, bm1);
        return xa_air_ipa_lr_lpres_pass(
          al_tail(rpo),
          idom,
          blks,
          blkidx,
          fname,
          p0nm,
          bm2,
          ex1,
          true,
          ret_seen
        );
      } else if (al_equal(top, "ret")) {
        const auto rok = (al_is_pair(targs) &&
          al_is_null(al_tail(targs)) &&
          al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
          al_has(st1, xa_air_v_op_arg1(al_head(targs))));
        return xa_air_ipa_lr_lpres_pass(
          al_tail(rpo),
          idom,
          blks,
          blkidx,
          fname,
          p0nm,
          bmap,
          ex1,
          rok,
          true
        );
      } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(targs) &&
        al_is_pair(al_tail(targs)) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), fname) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("var")) &&
        al_has(st1, xa_air_v_op_arg1(al_nth(int64_t{1}, targs)))) {
        return xa_air_ipa_lr_lpres_pass(
          al_tail(rpo),
          idom,
          blks,
          blkidx,
          fname,
          p0nm,
          bmap,
          ex1,
          true,
          ret_seen
        );
      } else if (al_equal(top, "trap") || al_equal(top, "unreachable")) {
        return xa_air_ipa_lr_lpres_pass(
          al_tail(rpo),
          idom,
          blks,
          blkidx,
          fname,
          p0nm,
          bmap,
          ex1,
          true,
          ret_seen
        );
      } else {
        return al_list(nullptr, bmap, nullptr);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ipa_lr_lpres_fp(auto rpo, auto idom, auto blks, auto blkidx, auto fname, auto p0nm, auto bmap, int64_t rem) {
  if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_air_ipa_lr_lpres_pass(
      rpo,
      idom,
      blks,
      blkidx,
      fname,
      p0nm,
      bmap,
      AlMap{},
      true,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{0}, r)))) {
      return nullptr;
    } else if (al_equal(al_nth(int64_t{1}, r), bmap)) {
      return al_nth(int64_t{2}, r);
    } else {
      return xa_air_ipa_lr_lpres_fp(
        rpo,
        idom,
        blks,
        blkidx,
        fname,
        p0nm,
        al_nth(int64_t{1}, r),
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_ipa_lr_lpres(auto fns, auto pris, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto blks = xa_air_fn_blocks(fn);
    const auto pi = al_get(pris, nm);
    const auto b0 = al_if((al_len(blks) > int64_t{0}), [&]() { return al_at_c<0>(blks); }, [&]() { return nullptr; });
    const auto ps = al_if(al_is_null(b0), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(b0); });
    const auto p0 = al_if(al_is_pair(ps), [&]() { return al_head(ps); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (!al_is_null(pi)),
      [&]() -> AlVal {
        return al_and(
          (al_len(al_nth(int64_t{3}, pi)) == int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(p0)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_dp_vec_kind_p(xa_air_v_param_facts(p0)),
                  [&]() -> AlVal {
                    return xa_air_ipa_lr_lpres_fp(
                      al_nth(int64_t{0}, pi),
                      al_nth(int64_t{1}, pi),
                      blks,
                      xa_air_fn_blkidx(fn),
                      nm,
                      xa_air_v_param_name(p0),
                      AlMap{},
                      int64_t{8}
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_ipa_lr_lpres(
      al_tail(fns),
      pris,
      al_if(al_truthy(ok), [&]() { return al_put(acc, nm, int64_t{0}); }, [&]() { return acc; })
    );
  }
}

/// Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values.
[[nodiscard]] AlVal xa_air_ipa_lr_stamp_insts(auto insts, int64_t i, int64_t n, auto rlen, auto rrng, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto fs0 = xa_air_inst_facts(ins);
    const auto is_dc = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
    const auto tgt = al_if(al_truthy(is_dc), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto lv = [&]() -> AlVal {
      if (al_truthy(is_dc) &&
        al_truthy(xa_air_dp_vec_kind_p(fs0)) &&
        al_is_null(xa_air_dp_len_is_fact(fs0))) {
        return al_get(rlen, tgt);
      } else {
        return nullptr;
      }
    }();
    const auto add_l = (al_is_pair(lv) && al_eq(al_head(lv), al_sym("len")));
    const auto fs1 = al_if(al_truthy(add_l), [&]() { return al_cons(al_list("len-is", al_tail(lv)), fs0); }, [&]() { return fs0; });
    const auto rv = al_if((al_truthy(is_dc) && al_truthy(xa_air_v_has_fact_p(fs1, "fix"))), [&]() { return al_get(rrng, tgt); }, [&]() { return nullptr; });
    const auto rr = [&]() -> AlVal {
      if (al_is_pair(rv)) {
        const auto rlo = al_if(al_is_null(al_head(rv)), [&]() { return int64_t{-1152921504606846976LL}; }, [&]() { return al_head(rv); });
        const auto rhi = al_if(al_is_null(al_tail(rv)), [&]() { return int64_t{1152921504606846975LL}; }, [&]() { return al_tail(rv); });
        if ((rlo <= rhi) &&
          ((rlo > int64_t{-1152921504606846976LL}) || (rhi < int64_t{1152921504606846975LL}))) {
          return xa_air_ipa_lr_add_rng(fs1, rlo, rhi);
        } else {
          return al_cons(fs1, nullptr);
        }
      } else {
        return al_cons(fs1, nullptr);
      }
    }();
    const auto ichg = al_or(add_l, [&]() -> AlVal { return al_tail(rr); });
    const auto nins = [&]() -> AlVal {
      if (al_truthy(ichg)) {
        return xa_air_mk_inst(
          dsts,
          xa_air_inst_op(ins),
          args,
          al_head(rr),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(nins, acc);
      } else if (al_truthy(ichg)) {
        return al_cons(nins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    return xa_air_ipa_lr_stamp_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      rlen,
      rrng,
      nacc,
      al_or(chg, [&]() -> AlVal { return ichg; })
    );
  }
}

/// Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`.
[[nodiscard]] AlVal xa_air_ipa_lr_narrow_inter(auto ks, auto m_old, auto m_new, auto out) {
  if (al_is_null(ks)) {
    return out;
  } else {
    const auto k = al_head(ks);
    const auto ov = al_get(m_old, k);
    const auto nv = al_get(m_new, k);
    if (al_is_null(ov) || al_eq(ov, al_sym("bot"))) {
      return xa_air_ipa_lr_narrow_inter(al_tail(ks), m_old, m_new, out);
    } else if (al_is_null(nv) || al_eq(nv, al_sym("bot"))) {
      return xa_air_ipa_lr_narrow_inter(al_tail(ks), m_old, m_new, al_put(out, k, ov));
    } else if (al_eq(nv, al_sym("top"))) {
      return xa_air_ipa_lr_narrow_inter(al_tail(ks), m_old, m_new, al_put(out, k, ov));
    } else if (al_eq(ov, al_sym("top"))) {
      return xa_air_ipa_lr_narrow_inter(al_tail(ks), m_old, m_new, al_put(out, k, nv));
    } else if (al_is_pair(ov) && al_is_pair(nv)) {
      const auto lo = [&]() -> AlVal {
        if (al_is_null(al_head(ov))) {
          return al_head(nv);
        } else if (al_is_null(al_head(nv))) {
          return al_head(ov);
        } else if (al_head(nv) > al_head(ov)) {
          return al_head(nv);
        } else {
          return al_head(ov);
        }
      }();
      const auto hi = [&]() -> AlVal {
        if (al_is_null(al_tail(ov))) {
          return al_tail(nv);
        } else if (al_is_null(al_tail(nv))) {
          return al_tail(ov);
        } else if (al_tail(nv) < al_tail(ov)) {
          return al_tail(nv);
        } else {
          return al_tail(ov);
        }
      }();
      if (al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi))) {
        return xa_air_ipa_lr_narrow_inter(al_tail(ks), m_old, m_new, al_put(out, k, al_cons(lo, hi)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
/// value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
/// (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
/// block the entry jumps to, so only the identity and proof rules can keep its box.
[[nodiscard]] AlVal xa_air_sroa_st_bx_src_a() {
  const auto hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto rb = "      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n";
  const auto e1 = al_cat("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n", rb);
  const auto e2 = "      (jump k v0))\n    (block k ((v val";
  return al_cat("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n", hd, "    (block entry ((x f64) (c b1))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n", e2, " ((kind f64))))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n", "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (ret b)))\n", "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (p val) (h.cons b v))\n      (ret p)))\n", "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (e b1) (h.eq b v))\n      (br e y n))\n", "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n", "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n", "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val) (w val ((kind f64))))\n", e2, "))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n");
}

/// Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
/// or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
/// value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
/// (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
[[nodiscard]] AlVal xa_air_sroa_st_bx_src_b() {
  const auto hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto arms = al_cat("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n", "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n");
  const auto chain = al_cat("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n", "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n", "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n");
  return al_cat("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n", hd, arms, "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n", "      (ret o)))\n", "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n", hd, arms, "    (block j ((p val))\n      (ret p)))\n", "  (func bx_alias ((x f64)) -> (f64)\n", hd, "    (block entry ((x f64))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n", "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n", "  (func bx_chain ((x f64)) -> (f64)\n", hd, chain, "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n", "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n", "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n", "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((p val) (w val ((kind f64))) (c b1))\n", "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n", "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n", chain);
}

/// Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`.
[[nodiscard]] AlVal xa_air_sroa_st_bx_chain(auto i, auto n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    return xa_air_sroa_st_bx_chain(
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, "      (= (u", al_str(i), " f64) (h.f64.unbox b", al_str(al_fx_sub(i, int64_t{1})), "))\n      (= (b", al_str(i), " val) (h.f64.box u", al_str(i), ") (facts (kind f64)))\n")
    );
  }
}

/// Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
/// deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
/// unique).
[[nodiscard]] AlVal xa_air_sroa_st_bx_src_c() {
  const auto hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n", xa_air_sroa_st_bx_chain(int64_t{1}, int64_t{65}, ""), "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n", "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n", "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n");
}

/// Instruction `op` of function `fname` reads variable `vn` in some operand.
[[nodiscard]] AlVal xa_air_sroa_st_reads_p(auto m, auto fname, auto op, auto vn) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  return al_and(
    (!al_is_null(fn)),
    [&]() -> AlVal {
      return xa_air_sroa_st_reads_blks(
        xa_air_fn_blocks(fn),
        int64_t{0},
        al_len(xa_air_fn_blocks(fn)),
        op,
        vn
      );
    }
  );
}

/// Block walk of `xa-air-sroa-st-reads-p`.
[[nodiscard]] AlVal xa_air_sroa_st_reads_blks(auto blocks, auto b, auto nb, auto op, auto vn) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_st_reads_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0}, op, vn))) {
    return true;
  } else {
    return xa_air_sroa_st_reads_blks(blocks, al_fx_add(b, int64_t{1}), nb, op, vn);
  }
}

/// Instruction walk of `xa-air-sroa-st-reads-p`.
[[nodiscard]] AlVal xa_air_sroa_st_reads_insts(auto insts, auto i, auto op, auto vn) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), op) &&
    al_truthy(xa_air_v_in_list_p(al_list(al_sym("var"), vn), xa_air_inst_args(al_vec_ref(insts, i))))) {
    return true;
  } else {
    return xa_air_sroa_st_reads_insts(insts, al_fx_add(i, int64_t{1}), op, vn);
  }
}

/// Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
/// xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
/// and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
// local
[[nodiscard]] AlVal xa_air_sroa_st_bx_src_d() {
  const auto hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n", "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n", "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n", "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n", "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n", "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n", "    (block done ((r val))\n      (ret r)))\n");
}

/// Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
/// tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
/// only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
// local
[[nodiscard]] AlVal xa_air_sroa_st_bx_src_e() {
  const auto hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto ex = "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n";
  return al_cat("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n", "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n", "    (block exit ((z val))\n      (ret z)))\n");
}

/// Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names.
[[nodiscard]] AlVal xa_air_sroa_bx_selftest() {
  const auto pr = xa_air_parse_str(al_cat("(air-module st_bx\n", xa_air_sroa_st_bx_src_a(), xa_air_sroa_st_bx_src_b(), xa_air_sroa_st_bx_src_c(), xa_air_sroa_st_bx_src_d(), xa_air_sroa_st_bx_src_e(), ")\n"));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("bx-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto m = xa_air_mk_mod(
      xa_air_mod_name(m0),
      xa_air_mod_data(m0),
      xa_air_sroa_st_map(xa_air_mod_funcs(m0), nullptr),
      xa_air_mod_attrs(m0)
    );
    const auto v0 = xa_air_verify_mod(m0);
    const auto v1 = xa_air_verify_mod(m);
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "bx-fixture-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "bx-out-verify"),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "bx_fwd", "h.f64.box") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "bx_fwd", "h.f64.unbox") == int64_t{0})),
          "bx-unbox-forwarded"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_rebox", "h.f64.box") == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (xa_air_sroa_st_n(m, "bx_rebox", "h.f64.unbox") == int64_t{0}),
                [&]() -> AlVal {
                  return xa_air_sroa_st_reads_p(m, "bx_rebox", "call.rt", "v");
                }
              );
            }
          ),
          "bx-rebox-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_ret", "h.f64.box") == int64_t{1}),
          "bx-returned-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_cons", "h.f64.box") == int64_t{1}),
          "bx-consed-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_eq", "h.f64.box") == int64_t{1}),
            [&]() -> AlVal {
              return xa_air_sroa_st_reads_p(m, "bx_eq", "h.eq", "b");
            }
          ),
          "bx-identity-kept"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "bx_unproven", "h.f64.box") == int64_t{1}) &&
            (xa_air_sroa_st_n(m, "bx_unproven", "h.f64.unbox") == int64_t{1})),
          "bx-unproven-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_join", "h.f64.box") == int64_t{0}),
          "bx-join-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_join_ret", "h.f64.box") == int64_t{2}),
          "bx-join-escape-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_alias", "h.f64.unbox") == int64_t{0}),
          "bx-alias-forwarded"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "bx_chain", "h.f64.box") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "bx_chain", "h.f64.unbox") == int64_t{0})),
          "bx-chain-forwarded"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "bx_retarget", "h.f64.box") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "bx_retarget", "h.f64.unbox") == int64_t{2}) &&
            (!(al_truthy(xa_air_sroa_st_reads_p(m, "bx_retarget", "h.f64.unbox", "b"))))),
          "bx-unbox-retargeted"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_loaded", "h.f64.box") == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                xa_air_sroa_st_reads_p(m, "bx_loaded", "h.f64.unbox", "b"),
                [&]() -> AlVal {
                  return xa_air_sroa_st_reads_p(m, "bx_loaded", "call.rt", "b");
                }
              );
            }
          ),
          "bx-loaded-rebox-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_deep", "h.f64.box") == int64_t{0}),
            [&]() -> AlVal {
              return xa_air_sroa_st_reads_p(m, "bx_deep", "call.rt", "b0");
            }
          ),
          "bx-deep-chain-resolved"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_unique", "h.f64.box") == int64_t{2}),
          "bx-unique-param-kept"
        ),
        xa_air_opt_licm_st_check(
          al_eq(xa_air_opt_licm_st_find_fn(m, "bx_noattr"), xa_air_opt_licm_st_find_fn(m0, "bx_noattr")),
          "bx-no-attr-untouched"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_dead_efp", "h.f64.box") == int64_t{1}),
          "bx-dead-efp-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_dead_cyc_efp", "h.f64.box") == int64_t{1}),
          "bx-dead-cyc-efp-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_refine_win", "h.f64.box") == int64_t{1}),
          "bx-refine-win-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_param_win", "h.f64.box") == int64_t{1}),
          "bx-param-win-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_efp_fset", "h.f64.box") == int64_t{0}),
            [&]() -> AlVal {
              return xa_air_sroa_st_reads_p(m, "bx_efp_fset", "call.rt", "p");
            }
          ),
          "bx-efp-fset-forwarded"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_f1_alias_kind", "h.f64.box") == int64_t{1}),
          "bx-f1-alias-kind-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_f2_pair_tag5", "h.f64.box") == int64_t{1}),
          "bx-f2-pair-tag5-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_f3_nofacts_tag2", "h.f64.box") == int64_t{1}),
          "bx-f3-nofacts-tag2-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "bx_f4_trans", "h.f64.box") == int64_t{1}),
            [&]() -> AlVal {
              return xa_air_sroa_st_reads_p(m, "bx_f4_trans", "l.load", "w");
            }
          ),
          "bx-f4-trans-inner-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "bx_f6_lane_alias", "h.f64.box") == int64_t{0}),
          "bx-f6-lane-alias-forwarded"
        )
      ),
      nullptr
    );
  }
}

/// Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling.
// local
[[nodiscard]] AlVal xa_air_opt_st_scan_iv_src() {
  return al_cat("(air-module st_scan_iv (attrs privileged)\n", "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n", "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n", "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n", "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n", "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n", "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n", "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n", "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n", "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n", "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n", "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n", "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n", "    (block miss () (ret (i -3)))\n", "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n", "    (block ok ((v2 i64)) (ret v2)))\n", "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n", "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n", "    (block ret0 () (ret (i 0)))\n", "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n", "    (block t2 () (ret (i 1)))\n", "    (block f2 () (ret (i 2))))\n", "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n", "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n", "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n", "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n", "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n", "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n", "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2))))\n", "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n", "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n", "    (block b1 () (br c2 t1 f1))\n", "    (block b2 () (ret (i 0)))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2)))))\n");
}

/// Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX.
// local
[[nodiscard]] AlVal xa_air_opt_st_srng_binop_checks() {
  const auto p62 = int64_t{4611686018427387904LL};
  const auto n62 = int64_t{-4611686018427387904LL};
  const auto imax = int64_t{9223372036854775807LL};
  const auto imin = int64_t{-9223372036854775807LL-1};
  return al_list(
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_l_dp_srng_binop(
        nullptr,
        al_cons(int64_t{0}, p62),
        al_cons(int64_t{0}, (p62 - int64_t{1}))
      ), al_cons(int64_t{0}, imax)),
      "srng-add-2p62-ok"
    ),
    xa_air_opt_licm_st_check(
      al_is_null(xa_air_opt_l_dp_srng_binop(nullptr, al_cons(int64_t{0}, p62), al_cons(int64_t{0}, p62))),
      "srng-add-2p62-ovf"
    ),
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_l_dp_srng_binop(nullptr, al_cons(n62, int64_t{0}), al_cons(n62, int64_t{0})), al_cons(imin, int64_t{0})),
      "srng-add-n2p62-ok"
    ),
    xa_air_opt_licm_st_check(
      al_is_null(xa_air_opt_l_dp_srng_binop(
        nullptr,
        al_cons(imin, int64_t{0}),
        al_cons(int64_t{-1}, int64_t{0})
      )),
      "srng-add-imin-ovf"
    ),
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_l_dp_srng_binop(true, al_cons(int64_t{-1}, int64_t{-1}), al_cons(imin, imin)), al_cons(imax, imax)),
      "srng-sub-imin-ok"
    ),
    xa_air_opt_licm_st_check(
      al_is_null(xa_air_opt_l_dp_srng_binop(true, al_cons(int64_t{0}, int64_t{0}), al_cons(imin, imin))),
      "srng-sub-imin-ovf"
    ),
    xa_air_opt_licm_st_check(
      al_is_null(xa_air_opt_l_dp_srng_binop(
        true,
        al_cons(int64_t{-2}, int64_t{0}),
        al_cons(int64_t{0}, imax)
      )),
      "srng-sub-imax-ovf"
    ),
    xa_air_opt_licm_st_check(
      al_is_null(xa_air_opt_l_dp_srng_binop(
        nullptr,
        al_cons(int64_t{10}, int64_t{5}),
        al_cons(int64_t{0}, int64_t{1})
      )),
      "srng-inv-lo-hi-reject"
    )
  );
}

/// Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling.
[[nodiscard]] AlVal xa_air_opt_st_scan_iv_selftest() {
  const auto pr = xa_air_parse_str(xa_air_opt_st_scan_iv_src());
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("scan-iv-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto v0 = xa_air_verify_mod_opts(m0, true);
    const auto lo = xa_air_opt_l_mod(m0);
    const auto m = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return nullptr; }, [&]() { return al_tail(lo); });
    const auto v1 = al_if(al_is_null(m), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod_opts(m, true); });
    const auto f_cse = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_i2p_cse"); });
    const auto f_sp = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_i2p_sp"); });
    const auto f_bce = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_iv_bce"); });
    const auto f_neg = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_iv_neg_keep"); });
    const auto f_ctz = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_ctz_nn"); });
    const auto f_gjt = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_gvn_le_jt"); });
    const auto f_u4 = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_scan_u4"); });
    const auto f_vol = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_scan_vol_keep"); });
    const auto f_irr = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_irred_keep"); });
    const auto f_same = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_same_tgt_keep"); });
    const auto f_attr = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn(m, "si_gvn_attr_keep"); });
    return xa_air_opt_licm_st_fails(
      al_append(al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "scan-iv-in-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "scan-iv-out-verify"),
        xa_air_opt_licm_st_check(
          al_and(
            f_cse,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_cse, "l.i64.to.ptr") == int64_t{1});
            }
          ),
          "scan-iv-i2p-cse"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_sp,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_sp, "l.i64.to.ptr") == int64_t{2});
            }
          ),
          "scan-iv-i2p-sp-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_bce,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_bce, "l.ugt") == int64_t{0});
            }
          ),
          "scan-iv-bce-folded"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_neg,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_neg, "l.ugt") == int64_t{1});
            }
          ),
          "scan-iv-neg-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_ctz,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_ctz, "l.lt") == int64_t{0});
            }
          ),
          "scan-iv-ctz-nn-folded"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_gjt,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_gjt, "l.le") == int64_t{1});
            }
          ),
          "scan-iv-gvn-le-jt"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_u4,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_u4, "l.load") == int64_t{10});
            }
          ),
          "scan-iv-unroll4"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_vol,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_vol, "l.load") == int64_t{1});
            }
          ),
          "scan-iv-vol-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_irr,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_irr, "l.ugt") == int64_t{1});
            }
          ),
          "scan-iv-irred-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_same,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_same, "l.lt") == int64_t{1});
            }
          ),
          "scan-iv-same-tgt-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_attr,
            [&]() -> AlVal {
              return (xa_air_opt_st_count_op(f_attr, "l.le") == int64_t{2});
            }
          ),
          "scan-iv-gvn-attr-kept"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_be_x64_drop_dead_blks(
            al_list(
              sexp(int64_t{0}, "fn"),
              sexp(int64_t{5}, "e", int64_t{10}),
              sexp(int64_t{4}, int64_t{0}, int64_t{1}),
              sexp(int64_t{21}),
              sexp(int64_t{4}, int64_t{0}, int64_t{99}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{10}),
              sexp(int64_t{4}, int64_t{0}, int64_t{2}),
              sexp(int64_t{21})
            ),
            nullptr
          ), al_list(
            sexp(int64_t{0}, "fn"),
            sexp(int64_t{5}, "e", int64_t{10}),
            sexp(int64_t{4}, int64_t{0}, int64_t{1}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{10}),
            sexp(int64_t{4}, int64_t{0}, int64_t{2}),
            sexp(int64_t{21})
          )),
          "x64-ddb-unlabeled-bs"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_be_x64_drop_dead_blks(
            al_list(
              sexp(int64_t{0}, "fn"),
              sexp(int64_t{5}, "e", int64_t{100000}),
              sexp(int64_t{0}, int64_t{1}),
              sexp(int64_t{4}, int64_t{0}, int64_t{1}),
              sexp(int64_t{21}),
              sexp(int64_t{4}, int64_t{0}, int64_t{99}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{100000}),
              sexp(int64_t{4}, int64_t{0}, int64_t{2}),
              sexp(int64_t{21})
            ),
            nullptr
          ), al_list(
            sexp(int64_t{0}, "fn"),
            sexp(int64_t{5}, "e", int64_t{100000}),
            sexp(int64_t{0}, int64_t{1}),
            sexp(int64_t{4}, int64_t{0}, int64_t{1}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{100000}),
            sexp(int64_t{4}, int64_t{0}, int64_t{2}),
            sexp(int64_t{21})
          )),
          "x64-ddb-unlabeled-map"
        ),
        xa_air_opt_licm_st_check(
          al_equal(xa_be_x64_drop_dead_blks(
            al_list(
              sexp(int64_t{0}, "fn"),
              sexp(int64_t{4}, int64_t{0}, int64_t{1}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, int64_t{70000}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            ),
            al_put(AlMap{}, int64_t{70000}, true)
          ), al_list(
            sexp(int64_t{0}, "fn"),
            sexp(int64_t{4}, int64_t{0}, int64_t{1}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, int64_t{70000}),
            sexp(int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{21})
          )),
          "x64-ddb-ref0-kept"
        ),
        xa_air_opt_licm_st_check(
          [&]() -> AlVal {
            const auto p = xa_air_parse_str(al_cat("(air-module o2fold ", "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) ", "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) ", "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) ", "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) ", "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) ", "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))"));
            const auto hm = al_if(al_is_null(al_head(p)), [&]() { return nullptr; }, [&]() { return al_tail(p); });
            const auto fs = al_if(al_is_null(hm), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), AlMap{}); });
            const auto fc = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn_loop(fs, "c"); });
            const auto vr = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("o2fold", nullptr, fs, nullptr)); });
            return al_and(
              (!al_is_null(fc)),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(vr)),
                  [&]() -> AlVal {
                    return al_and(
                      al_head(vr),
                      [&]() -> AlVal {
                        return ((xa_air_opt_st_count_callee(fc, "m") == int64_t{0}) &&
                          (xa_air_opt_st_count_callee(fc, "l") == int64_t{0}));
                      }
                    );
                  }
                );
              }
            );
          }(),
          "o2-interpass-fold-3hop-verified"
        ),
        xa_air_opt_st_hcheck_bp_check()
      ), xa_air_opt_st_srng_binop_checks()),
      al_append(xa_air_opt_su_selftest(), al_append(xa_air_opt_kd_selftest(), al_append(xa_air_opt_kd_rem_selftest(), xa_air_opt_r496_selftest())))
    );
  }
}

/// Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`.
// local
[[nodiscard]] AlVal xa_air_opt_st_hcheck_bp_check() {
  return xa_air_opt_licm_st_check(
    [&]() -> AlVal {
      const auto p = xa_air_parse_str(al_cat("(air-module o2hchk ", "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) ", "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) ", "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) ", "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) ", "(block bad () (trap (sym type))) ", "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) ", "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) ", "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) ", "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) ", "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))"));
      const auto hm = al_if(al_is_null(al_head(p)), [&]() { return nullptr; }, [&]() { return al_tail(p); });
      const auto fs = al_if(al_is_null(hm), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), AlMap{}); });
      const auto fl = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn_loop(fs, "lp"); });
      const auto bid = al_if(al_is_null(fl), [&]() { return nullptr; }, [&]() { return al_get(xa_air_fn_blkidx(fl), "body_0"); });
      const auto b0 = al_if(al_is_int(bid), [&]() { return al_vec_ref(xa_air_fn_blocks(fl), bid); }, [&]() { return nullptr; });
      const auto vr = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("o2hchk", nullptr, fs, nullptr)); });
      return al_and(
        (!al_is_null(b0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(vr)),
            [&]() -> AlVal {
              return al_and(
                al_head(vr),
                [&]() -> AlVal {
                  return ((xa_air_opt_st_count_callee(fl, "h") == int64_t{0}) &&
                    (xa_list_len(xa_air_blk_params(b0)) == int64_t{3}));
                }
              );
            }
          );
        }
      );
    }(),
    "o2-hcheck-hrefine-kind-bp-kept"
  );
}

/// W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
/// its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
/// substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
/// address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
/// peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
[[nodiscard]] AlVal xa_air_wproof_selftest() {
  const auto site = "      (tailcall (sym __air_u_f) a b d))";
  const auto w1 = al_list(
    al_list(
      int64_t{0},
      "w12",
      al_cons(int64_t{1}, al_list(al_cons(int64_t{1}, int64_t{1})))
    )
  );
  const auto w2 = al_list(
    al_list(
      int64_t{0},
      "w12",
      al_cons(int64_t{2}, al_list(al_cons(int64_t{1}, int64_t{1})))
    )
  );
  const auto tw = al_list(al_cons(int64_t{0}, al_cons(int64_t{1}, al_list(al_cons(int64_t{1}, int64_t{1})))));
  const auto f_ok = xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", site));
  const auto f3 = xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site));
  const auto w3 = al_list(al_list(int64_t{0}, "w3", al_cons(int64_t{1}, al_list(al_cons(int64_t{1}, int64_t{1})))));
  const auto cs = al_list(
    al_cons("pos", xa_air_wproof_st_case_p(f_ok, w1, nullptr, true, nullptr)),
    al_cons("other-value", xa_air_wproof_st_case_p(
      xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site)),
      w1,
      nullptr,
      nullptr,
      "f"
    )),
    al_cons("polarity", xa_air_wproof_st_case_p(
      xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "bad ok", "", site)),
      w1,
      nullptr,
      nullptr,
      "f"
    )),
    al_cons("constant", xa_air_wproof_st_case_p(f_ok, w2, nullptr, nullptr, "f")),
    al_cons("substitution", xa_air_wproof_st_case_p(
      xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
      w1,
      nullptr,
      nullptr,
      "f"
    )),
    al_cons("kill", xa_air_wproof_st_case_p(
      xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "      (= (k val) (call (sym g) a))\n", site)),
      w1,
      nullptr,
      nullptr,
      "f"
    )),
    al_cons("no-clause", xa_air_wproof_st_case_p(
      xa_air_wproof_st_strip(xa_air_wproof_st_attach(f_ok, w1)),
      nullptr,
      true,
      nullptr,
      "f"
    )),
    al_cons("user-name", [&]() -> AlVal {
      const auto l = xa_air_wproof_l_check(f_ok);
      return (al_equal(xa_air_wproof_st_callee(l, "ok"), "__air_u_f") &&
        al_is_null(xa_air_wproof_verify_mod(al_list(f_ok), nullptr)));
    }()),
    al_cons("w3-twin", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w3, nullptr, true, nullptr)),
    al_cons("w3-checked", xa_air_wproof_st_case_p(f3, w3, nullptr, nullptr, "f")),
    al_cons("w3-constant", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w2, nullptr, nullptr, "f")),
    al_cons("w3-peer", xa_air_wproof_st_case_p(
      xa_air_wproof_st_twin(
        f3,
        al_list(al_cons(int64_t{0}, al_cons(int64_t{1}, al_list(al_cons(int64_t{2}, int64_t{1})))))
      ),
      w3,
      nullptr,
      nullptr,
      "f"
    )),
    al_cons("partners", (al_equal(xa_air_wproof_partner("__air_u_f"), "f") &&
      al_equal(xa_air_wproof_partner("__air_lamu_f_f64"), "__air_lam_f_f64"))),
    al_cons("u2", al_is_pair(xa_air_wproof_verify_mod(
      al_list(
        xa_air_wproof_st_fn(
          xa_air_wproof_st_src(
            "s",
            "ok bad",
            "      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
            "      (ret k))"
          )
        ),
        xa_air_wproof_st_callee_twin()
      ),
      nullptr
    ))),
    al_cons("cert-parse", al_is_null(al_head(xa_air_parse_str(
      xa_air_wproof_st_src(
        "s",
        "ok bad",
        "      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
        "      (ret k))"
      )
    )))),
    al_cons("bounds", xa_air_wproof_st_bounds_p()),
    al_cons("peer-drop", xa_air_wproof_st_peer_drop_p()),
    al_cons("ipa-partner", xa_air_wproof_ipa_st_p())
  );
  return xa_air_wproof_st_fails(cs, nullptr);
}

/// Labels of the failing `(label . ok)` cases of `cs`.
[[nodiscard]] AlVal xa_air_wproof_st_fails(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (al_truthy(al_tail(al_head(cs)))) {
    return xa_air_wproof_st_fails(al_tail(cs), acc);
  } else {
    return xa_air_wproof_st_fails(al_tail(cs), al_cons(al_head(al_head(cs)), acc));
  }
}

