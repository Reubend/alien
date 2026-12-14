// [Alien pure view (cpp) | 228 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_ipa_insts_clo_new_p(auto insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_h_inline_insts_site_p(auto insts, int64_t i, int64_t n, auto cand_map, auto self);
[[nodiscard]] AlVal xa_air_opt_par_any_loop_opt_p(auto fns);
[[nodiscard]] AlVal xa_air_ipa_fix_op_p(auto opnd, auto blks, auto vt, auto inc_m, int64_t fuel);

/// True when `fn` carries the `-O2` `loop-opt` attribute.
[[nodiscard]] AlVal xa_air_ipa_loop_opt_p(auto fn) {
  return xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt");
}

/// True when any block of `blocks` from `b` carries a `handler` attribute.
[[nodiscard]] AlVal xa_air_ipa_has_handler_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
    return true;
  } else {
    return xa_air_ipa_has_handler_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when `fn` is eligible as an IPA callee within `max-insts` total instructions.
[[nodiscard]] AlVal xa_air_ipa_callee_ok_p(auto fn, int64_t max_insts) {
  if (al_is_null(fn) || al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) {
    return nullptr;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    return ((nb > int64_t{0}) &&
      (xa_list_len(xa_air_blk_params(al_at_c<0>(blks))) == xa_list_len(xa_air_fn_params(fn))) &&
      (!(al_truthy(xa_air_ipa_has_handler_p(blks, int64_t{0}, nb)))) &&
      (xa_air_opt_h_inline_count_insts_blks(blks, int64_t{0}, nb, int64_t{0}) <= max_insts));
  }
}

/// True when a `call` instruction has no attributes or facts blocking IPA specialization.
[[nodiscard]] AlVal xa_air_ipa_call_ok_p(auto ins, auto vt) {
  const auto attrs = xa_air_inst_attrs(ins);
  const auto facts = xa_air_inst_facts(ins);
  return ((!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "cap")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "caps")))) &&
    (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))) &&
    (!(al_truthy(xa_air_v_has_fact_p(facts, "consuming")))) &&
    (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))));
}

/// Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute.
[[nodiscard]] AlVal xa_air_ipa_origin_name(auto fn) {
  const auto a = xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner");
  if (al_is_pair(a) && al_is_str(al_tail(a))) {
    return al_tail(a);
  } else {
    return xa_air_fn_name(fn);
  }
}

/// Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
/// for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
[[nodiscard]] AlVal xa_air_ipa_strip_clone_attrs(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_head(attrs);
    return al_or(
      al_equal(a, "entry"),
      [&]() -> AlVal {
        return al_or(
          al_equal(a, "ffi-export"),
          [&]() -> AlVal {
            return al_or(
              al_equal(a, "sv-nomv"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(a, "sv-nomv-a64"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(a, "raw-mv"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(a, "raw-f64-v2"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(a, "closed-world"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_and(
                                    al_is_sym(a),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto s = al_str(a);
                                        return (al_equal(s, "raw-mv") ||
                                          al_equal(s, "raw-f64-v2") ||
                                          al_equal(s, "closed-world") ||
                                          al_equal(s, "sv-nomv") ||
                                          al_equal(s, "sv-nomv-a64"));
                                      }();
                                    }
                                  ),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_is_pair(a),
                                      [&]() -> AlVal {
                                        return [&]() -> AlVal {
                                          const auto k = al_str(al_head(a));
                                          return (al_equal(k, "entry") ||
                                            al_equal(k, "ffi-export") ||
                                            al_equal(k, "ipa-owner") ||
                                            al_equal(k, "sv-nomv") ||
                                            al_equal(k, "sv-nomv-a64") ||
                                            al_equal(k, "raw-mv") ||
                                            al_equal(k, "raw-f64-v2") ||
                                            al_equal(k, "closed-world"));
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
  }())) {
    return xa_air_ipa_strip_clone_attrs(al_tail(attrs), acc);
  } else {
    return xa_air_ipa_strip_clone_attrs(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
/// flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
/// sites keep their `(attr abi ...)` clause.
[[nodiscard]] AlVal xa_air_ipa_twin_attrs(auto attrs) {
  const auto a0 = xa_air_ipa_strip_clone_attrs(attrs, nullptr);
  const auto a1 = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "closed-world")), [&]() { return al_cons("closed-world", a0); }, [&]() { return a0; });
  const auto a2 = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")), [&]() { return al_cons("raw-mv", a1); }, [&]() { return a1; });
  if (al_truthy(xa_air_v_has_attr_p(attrs, "raw-f64-v2"))) {
    return al_cons("raw-f64-v2", a2);
  } else {
    return a2;
  }
}

/// Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
/// strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
[[nodiscard]] AlVal xa_air_ipa_clone_attrs(auto attrs, auto caller_attrs, auto own) {
  const auto base = xa_air_ipa_strip_clone_attrs(attrs, nullptr);
  const auto a1 = al_if(al_truthy(xa_air_opt_licm_tag_p(base, "loop-opt")), [&]() { return base; }, [&]() { return al_cons("loop-opt", base); });
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(xa_air_opt_licm_tag_p(caller_attrs, "no-loop-vec")) &&
      (!(al_truthy(xa_air_opt_licm_tag_p(a1, "no-loop-vec"))))) {
      return al_cons("no-loop-vec", a1);
    } else {
      return a1;
    }
  }();
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(xa_air_opt_licm_tag_p(caller_attrs, "acr-preempt")) &&
      (!(al_truthy(xa_air_opt_licm_tag_p(a2, "acr-preempt"))))) {
      return al_cons("acr-preempt", a2);
    } else {
      return a2;
    }
  }();
  return al_cons(al_list(al_sym("ipa-owner"), own), a3);
}

/// Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized).
[[nodiscard]] AlVal xa_air_ipa_drop_bmask(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), "bmask")) {
    return xa_air_ipa_drop_bmask(al_tail(attrs), acc);
  } else {
    return xa_air_ipa_drop_bmask(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`.
[[nodiscard]] AlVal xa_air_ipa_fresh_name(auto pfx, int64_t id, auto fm) {
  const auto cand = al_cat("__ipa_", al_cat(pfx, al_cat("_", al_str(id))));
  if (al_has(fm, cand)) {
    return xa_air_ipa_fresh_name(pfx, al_fx_add(id, int64_t{1}), fm);
  } else {
    return al_cons(cand, al_fx_add(id, int64_t{1}));
  }
}

/// True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`.
[[nodiscard]] AlVal xa_air_ipa_val_caps_ok_p(auto ops, auto vt) {
  if (al_is_null(ops)) {
    return true;
  } else if (!(al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(al_head(ops));
    const auto ty = xa_air_v_op_type(al_head(ops), vt);
    const auto fs = xa_air_v_val_facts(nm, vt);
    if ((!al_is_null(ty)) &&
      al_equal(al_str(ty), "val") &&
      (!(al_truthy(xa_air_v_has_fact_p(fs, "unique")))) &&
      (!(al_truthy(xa_air_v_has_fact_p(fs, "consuming"))))) {
      return xa_air_ipa_val_caps_ok_p(al_tail(ops), vt);
    } else {
      return nullptr;
    }
  }
}

/// True when every operand of `ops` has type `val` in `vt`.
[[nodiscard]] AlVal xa_air_ipa_ops_all_val_p(auto ops, auto vt) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto ty = xa_air_v_op_type(al_head(ops), vt);
    if ((!al_is_null(ty)) && al_equal(al_str(ty), "val")) {
      return xa_air_ipa_ops_all_val_p(al_tail(ops), vt);
    } else {
      return nullptr;
    }
  }
}

/// True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm).
[[nodiscard]] AlVal xa_air_ipa_ops_ref_p(auto ops, auto vset) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      if (al_has(vset, al_nth(int64_t{1}, op))) {
        return true;
      } else {
        return xa_air_ipa_ops_ref_p(al_tail(ops), vset);
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_ipa_ops_ref_p(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), vset);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_ipa_ops_ref_p(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), vset);
    } else {
      return xa_air_ipa_ops_ref_p(al_tail(ops), vset);
    }
  }
}

/// True when any operand of `ops` except index `skip` references a variable in `vset`.
[[nodiscard]] AlVal xa_air_ipa_ops_ref_except_p(auto ops, int64_t i, int64_t skip, auto vset) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (i == skip) {
    return xa_air_ipa_ops_ref_except_p(al_tail(ops), al_fx_add(i, int64_t{1}), skip, vset);
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_has(vset, xa_air_v_op_arg1(al_head(ops)))) {
    return true;
  } else {
    return xa_air_ipa_ops_ref_except_p(al_tail(ops), al_fx_add(i, int64_t{1}), skip, vset);
  }
}

/// Builds a list of `n` copies of `v`.
[[nodiscard]] AlVal xa_air_ipa_repeat(int64_t n, auto v, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_ipa_repeat(al_fx_sub(n, int64_t{1}), v, al_cons(v, acc));
  }
}

/// Gets the integer count for `k` in map `m`, defaulting to 0.
[[nodiscard]] AlVal xa_air_ipa_get_cnt(auto m, auto k) {
  const auto v = al_get(m, k);
  if (al_is_null(v)) {
    return int64_t{0};
  } else {
    return v;
  }
}

/// Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil.
[[nodiscard]] AlVal xa_air_ipa_clo_origin(auto opnd, auto caller, auto fm) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vt = xa_air_fn_valtbl(caller);
    const auto ve = al_get(vt, xa_air_v_op_arg1(opnd));
    if (al_is_null(ve) || (!(al_equal(al_nth(int64_t{5}, ve), "h.clo.new")))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
      const auto args = xa_air_inst_args(ins);
      const auto lname = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
      const auto lfn = al_if(al_is_null(lname), [&]() { return nullptr; }, [&]() { return al_get(fm, lname); });
      const auto caps = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
      const auto nc = xa_list_len(caps);
      if (al_is_null(lfn) ||
        (nc > int64_t{4}) ||
        (!al_truthy(xa_air_sroa_lam_ok_p(lfn))) ||
        (!(al_truthy(xa_air_ipa_val_caps_ok_p(caps, vt))))) {
        return nullptr;
      } else {
        const auto lblks = xa_air_fn_blocks(lfn);
        const auto lnb = al_len(lblks);
        const auto ok = ((nc == int64_t{0}) ? (al_len(xa_air_sroa_self_scan(lblks, int64_t{0}, lnb, AlMap{})) == int64_t{0}) : (!(al_truthy(xa_air_opt_h_inline_entry_has_pred_p(lblks, int64_t{0}, lnb, xa_air_fn_blkidx(lfn))))));
        if (al_truthy(ok)) {
          return al_list(lname, lfn, caps, nc);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Records incoming block-reference argument lists for each target block name into `inc`.
[[nodiscard]] AlVal xa_air_ipa_add_inc_ops(auto ops, auto inc) {
  if (al_is_null(ops)) {
    return inc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bn = al_nth(int64_t{1}, op);
      return xa_air_ipa_add_inc_ops(
        al_tail(ops),
        al_put(inc, bn, al_cons(al_nth(int64_t{2}, op), al_get(inc, bn)))
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_ipa_add_inc_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), inc);
    } else {
      return xa_air_ipa_add_inc_ops(al_tail(ops), inc);
    }
  }
}

/// Collects all incoming edge argument lists per block name across `blocks`.
[[nodiscard]] AlVal xa_air_ipa_collect_inc(auto blocks, int64_t b, int64_t nb, auto inc) {
  if (b >= nb) {
    return inc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_ipa_collect_inc(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return inc; }, [&]() { return xa_air_ipa_add_inc_ops(xa_air_term_args(term), inc); })
    );
  }
}

/// True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`.
[[nodiscard]] AlVal xa_air_ipa_edges_all_in_p(auto edges, int64_t pos, auto aset) {
  if (al_is_null(edges)) {
    return true;
  } else {
    const auto a = al_nth(pos, al_head(edges));
    if ((!al_is_null(a)) &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_has(aset, xa_air_v_op_arg1(a))) {
      return xa_air_ipa_edges_all_in_p(al_tail(edges), pos, aset);
    } else {
      return nullptr;
    }
  }
}

/// Seeds candidate alias set with `root` and every non-entry block parameter of type `val`.
[[nodiscard]] AlVal xa_air_ipa_seed_bp(auto params, int64_t j, auto bname, auto pinfo, auto aset) {
  if (al_is_null(params)) {
    return al_cons(pinfo, aset);
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    if (al_equal(ty, "val")) {
      return xa_air_ipa_seed_bp(
        al_tail(params),
        al_fx_add(j, int64_t{1}),
        bname,
        al_put(pinfo, nm, al_cons(bname, j)),
        al_put(aset, nm, true)
      );
    } else {
      return xa_air_ipa_seed_bp(al_tail(params), al_fx_add(j, int64_t{1}), bname, pinfo, aset);
    }
  }
}

/// Seeds candidate alias block parameters across blocks `1..nb-1`.
[[nodiscard]] AlVal xa_air_ipa_seed_blks(auto blocks, int64_t b, int64_t nb, auto pinfo, auto aset) {
  if (b >= nb) {
    return al_cons(pinfo, aset);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto r = xa_air_ipa_seed_bp(
      xa_air_blk_params(blk),
      int64_t{0},
      xa_air_blk_name(blk),
      pinfo,
      aset
    );
    return xa_air_ipa_seed_blks(blocks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// Prunes one round of candidate block parameters whose incoming edges are not all in `aset`.
[[nodiscard]] AlVal xa_air_ipa_prune_bp(auto ks, auto pinfo, auto inc, auto aset, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(aset, chg);
  } else {
    const auto nm = al_head(ks);
    const auto pj = al_get(pinfo, nm);
    const auto edges = al_get(inc, al_head(pj));
    const auto ok = al_and(
      al_is_pair(edges),
      [&]() -> AlVal {
        return xa_air_ipa_edges_all_in_p(edges, al_tail(pj), aset);
      }
    );
    if (al_truthy(ok)) {
      return xa_air_ipa_prune_bp(al_tail(ks), pinfo, inc, aset, chg);
    } else {
      return xa_air_ipa_prune_bp(al_tail(ks), pinfo, inc, al_del(aset, nm), true);
    }
  }
}

/// Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`.
[[nodiscard]] AlVal xa_air_ipa_alias_gfp(auto pinfo, auto inc, auto aset, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return aset;
  } else {
    const auto r = xa_air_ipa_prune_bp(al_map_keys(pinfo), pinfo, inc, aset, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_ipa_alias_gfp(pinfo, inc, al_head(r), al_fx_sub(fuel, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

/// Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it.
[[nodiscard]] AlVal xa_air_ipa_hof_aliases(auto hof, int64_t idx) {
  const auto blocks = xa_air_fn_blocks(hof);
  const auto nb = al_len(blocks);
  const auto e = al_at_c<0>(blocks);
  const auto p = al_nth(idx, xa_air_blk_params(e));
  if (al_is_null(p) || (!(al_equal(al_str(xa_air_v_param_type(p)), "val")))) {
    return nullptr;
  } else {
    const auto root = xa_air_v_param_name(p);
    const auto inc = xa_air_ipa_collect_inc(blocks, int64_t{0}, nb, AlMap{});
    const auto sd = xa_air_ipa_seed_blks(blocks, int64_t{1}, nb, AlMap{}, al_put(AlMap{}, root, true));
    const auto aset = xa_air_ipa_alias_gfp(
      al_head(sd),
      inc,
      al_tail(sd),
      al_fx_add(al_len(al_head(sd)), int64_t{2})
    );
    const auto e_edges = al_get(inc, xa_air_blk_name(e));
    if (al_is_null(e_edges) || al_truthy(xa_air_ipa_edges_all_in_p(e_edges, idx, aset))) {
      return aset;
    } else {
      return nullptr;
    }
  }
}

/// Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape.
[[nodiscard]] AlVal xa_air_ipa_hof_cls_inst(auto ins, auto key, auto hof_name, auto hof_params, auto hof_rets, int64_t idx, int64_t larity, auto vt, auto aset, auto sites) {
  const auto args = xa_air_inst_args(ins);
  if (!(al_truthy(xa_air_ipa_ops_ref_p(args, aset)))) {
    return sites;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_equal(op, "call.clo") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_has(aset, xa_air_v_op_arg1(al_head(args))) &&
      (!(al_truthy(xa_air_ipa_ops_ref_p(al_tail(args), aset)))) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "val") &&
      al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins))) &&
      (xa_list_len(al_tail(args)) == larity) &&
      al_truthy(xa_air_ipa_ops_all_val_p(al_tail(args), vt))) {
      return al_put(sites, key, al_sym("clo"));
    } else if (al_equal(op, "call.rt") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_equal(xa_air_v_callee_name(args), "rt_b_funcall") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
      al_has(aset, xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
      (!(al_truthy(xa_air_ipa_ops_ref_p(al_tail(al_tail(args)), aset)))) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "val") &&
      al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins))) &&
      (xa_list_len(al_tail(al_tail(args))) == larity) &&
      al_truthy(xa_air_ipa_ops_all_val_p(al_tail(al_tail(args)), vt))) {
      return al_put(sites, key, al_sym("fc"));
    } else if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_equal(xa_air_v_callee_name(args), hof_name) &&
      al_truthy(xa_air_ipa_call_ok_p(ins, vt)) &&
      al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), hof_params, vt)) &&
      al_truthy(xa_air_opt_h_inline_dsts_match_p(dsts, hof_rets)) &&
      al_truthy([&]() -> AlVal {
        const auto a = al_nth(idx, al_tail(args));
        return ((!al_is_null(a)) &&
          al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
          al_has(aset, xa_air_v_op_arg1(a)));
      }()) &&
      (!(al_truthy(xa_air_ipa_ops_ref_except_p(al_tail(args), int64_t{0}, idx, aset))))) {
      return al_put(sites, key, al_sym("self"));
    } else {
      return nullptr;
    }
  }
}

/// Classifies all instructions of block `b` inside `hof`.
[[nodiscard]] AlVal xa_air_ipa_hof_cls_insts(auto insts, int64_t i, int64_t n, int64_t b, auto hof_name, auto hof_params, auto hof_rets, int64_t idx, int64_t larity, auto vt, auto aset, auto sites) {
  if (al_is_null(sites)) {
    return nullptr;
  } else if (i >= n) {
    return sites;
  } else {
    const auto ns = xa_air_ipa_hof_cls_inst(
      al_vec_ref(insts, i),
      xa_air_sroa_key(b, i),
      hof_name,
      hof_params,
      hof_rets,
      idx,
      larity,
      vt,
      aset,
      sites
    );
    return xa_air_ipa_hof_cls_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      hof_name,
      hof_params,
      hof_rets,
      idx,
      larity,
      vt,
      aset,
      ns
    );
  }
}

/// Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`.
[[nodiscard]] AlVal xa_air_ipa_hof_edge_ok_p(auto bargs, auto tparams, auto aset) {
  if (al_is_null(bargs) && al_is_null(tparams)) {
    return true;
  } else if (al_is_null(bargs) || al_is_null(tparams)) {
    return nullptr;
  } else {
    const auto a = al_head(bargs);
    const auto tp = al_head(tparams);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_has(aset, xa_air_v_op_arg1(a)) &&
      (!(al_has(aset, xa_air_v_param_name(tp))))) {
      return nullptr;
    } else {
      return xa_air_ipa_hof_edge_ok_p(al_tail(bargs), al_tail(tparams), aset);
    }
  }
}

/// Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes.
[[nodiscard]] AlVal xa_air_ipa_hof_branch_ok_p(auto ops, auto blocks, auto blkidx, auto aset) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      if (al_has(aset, al_nth(int64_t{1}, op))) {
        return nullptr;
      } else {
        return xa_air_ipa_hof_branch_ok_p(al_tail(ops), blocks, blkidx, aset);
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bi = al_get(blkidx, al_nth(int64_t{1}, op));
      if (al_is_null(bi) ||
        (!(al_truthy(xa_air_ipa_hof_edge_ok_p(
          al_nth(int64_t{2}, op),
          xa_air_blk_params(al_vec_ref(blocks, bi)),
          aset
        ))))) {
        return nullptr;
      } else {
        return xa_air_ipa_hof_branch_ok_p(al_tail(ops), blocks, blkidx, aset);
      }
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_ipa_hof_branch_ok_p(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        blocks,
        blkidx,
        aset
      );
    } else {
      return xa_air_ipa_hof_branch_ok_p(al_tail(ops), blocks, blkidx, aset);
    }
  }
}

/// Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape.
[[nodiscard]] AlVal xa_air_ipa_hof_cls_term(auto term, int64_t b, auto blocks, auto blkidx, auto hof_name, auto hof_params, auto hof_rets, int64_t idx, int64_t larity, auto vt, auto aset, auto tsites) {
  if (al_is_null(term)) {
    return tsites;
  } else {
    const auto args = xa_air_term_args(term);
    if (!(al_truthy(xa_air_ipa_ops_ref_p(args, aset)))) {
      return tsites;
    } else {
      const auto op = al_str(xa_air_term_op(term));
      if (al_equal(op, "jump") || al_equal(op, "br") || al_equal(op, "switch")) {
        if (al_truthy(xa_air_ipa_hof_branch_ok_p(args, blocks, blkidx, aset))) {
          return tsites;
        } else {
          return nullptr;
        }
      } else if (al_equal(op, "tailcall.clo") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(aset, xa_air_v_op_arg1(al_head(args))) &&
        (!(al_truthy(xa_air_ipa_ops_ref_p(al_tail(args), aset)))) &&
        al_equal(hof_rets, al_list("val")) &&
        al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term))) &&
        (xa_list_len(al_tail(args)) == larity) &&
        al_truthy(xa_air_ipa_ops_all_val_p(al_tail(args), vt))) {
        return al_put(tsites, b, al_sym("tail-clo"));
      } else if (al_equal(op, "tailcall") &&
        al_is_pair(args) &&
        al_equal(xa_air_v_callee_name(args), hof_name) &&
        al_is_null(xa_air_term_attrs(term)) &&
        al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), hof_params, vt)) &&
        al_truthy([&]() -> AlVal {
          const auto a = al_nth(idx, al_tail(args));
          return ((!al_is_null(a)) &&
            al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
            al_has(aset, xa_air_v_op_arg1(a)));
        }()) &&
        (!(al_truthy(xa_air_ipa_ops_ref_except_p(al_tail(args), int64_t{0}, idx, aset))))) {
        return al_put(tsites, b, al_sym("tail-self"));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`).
[[nodiscard]] AlVal xa_air_ipa_has_invoke_p(auto ks, auto m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = al_get(m, al_head(ks));
    return (al_eq(v, al_sym("clo")) || al_eq(v, al_sym("fc")) || al_eq(v, al_sym("tail-clo")));
  }())) {
    return true;
  } else {
    return xa_air_ipa_has_invoke_p(al_tail(ks), m);
  }
}

/// Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil.
[[nodiscard]] AlVal xa_air_ipa_hof_scan_blks(auto blocks, int64_t b, int64_t nb, auto blkidx, auto hof_name, auto hof_params, auto hof_rets, int64_t idx, int64_t larity, auto vt, auto aset, auto sites, auto tsites) {
  if (b >= nb) {
    if (al_truthy(xa_air_ipa_has_invoke_p(al_map_keys(sites), sites)) ||
      al_truthy(xa_air_ipa_has_invoke_p(al_map_keys(tsites), tsites))) {
      return al_list(aset, sites, tsites);
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto s1 = xa_air_ipa_hof_cls_insts(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      hof_name,
      hof_params,
      hof_rets,
      idx,
      larity,
      vt,
      aset,
      sites
    );
    if (al_is_null(s1)) {
      return nullptr;
    } else {
      const auto t1 = xa_air_ipa_hof_cls_term(
        xa_air_blk_term(blk),
        b,
        blocks,
        blkidx,
        hof_name,
        hof_params,
        hof_rets,
        idx,
        larity,
        vt,
        aset,
        tsites
      );
      if (al_is_null(t1)) {
        return nullptr;
      } else {
        return xa_air_ipa_hof_scan_blks(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          hof_name,
          hof_params,
          hof_rets,
          idx,
          larity,
          vt,
          aset,
          s1,
          t1
        );
      }
    }
  }
}

/// Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`.
[[nodiscard]] AlVal xa_air_ipa_hof_analyze(auto hof, int64_t idx, int64_t larity) {
  const auto aset = xa_air_ipa_hof_aliases(hof, idx);
  if (al_is_null(aset)) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(hof);
    return xa_air_ipa_hof_scan_blks(
      blocks,
      int64_t{0},
      al_len(blocks),
      xa_air_fn_blkidx(hof),
      xa_air_fn_name(hof),
      xa_air_fn_params(hof),
      xa_air_fn_rets(hof),
      idx,
      larity,
      xa_air_fn_valtbl(hof),
      aset,
      AlMap{},
      AlMap{}
    );
  }
}

/// Drops parameters whose names belong to `aset` from `params`.
[[nodiscard]] AlVal xa_air_ipa_drop_alias_params(auto params, auto aset, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xa_air_ipa_drop_alias_params(
      al_tail(params),
      aset,
      al_if(al_has(aset, xa_air_v_param_name(p)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Drops edge arguments corresponding to target block parameters in `aset`.
[[nodiscard]] AlVal xa_air_ipa_drop_alias_args(auto bargs, auto tparams, auto aset, auto acc) {
  if (al_is_null(bargs) || al_is_null(tparams)) {
    return al_reverse(acc);
  } else {
    return xa_air_ipa_drop_alias_args(
      al_tail(bargs),
      al_tail(tparams),
      aset,
      al_if(al_has(aset, xa_air_v_param_name(al_head(tparams))), [&]() { return acc; }, [&]() { return al_cons(al_head(bargs), acc); })
    );
  }
}

/// Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_blk_ref(auto op, auto blocks, auto blkidx, auto entry_name, auto cap_vars, auto aset) {
  const auto bn = al_nth(int64_t{1}, op);
  const auto bi = al_get(blkidx, bn);
  const auto tparams = xa_air_blk_params(al_vec_ref(blocks, bi));
  const auto kept = xa_air_ipa_drop_alias_args(al_nth(int64_t{2}, op), tparams, aset, nullptr);
  const auto nargs = al_if(al_equal(bn, entry_name), [&]() { return xa_append_fast(cap_vars, kept); }, [&]() { return kept; });
  return al_list(al_sym("blk-ref"), bn, nargs);
}

/// Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_term_ops(auto ops, auto blocks, auto blkidx, auto entry_name, auto cap_vars, auto aset, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_ipa_hof_rw_term_ops(
        al_tail(ops),
        blocks,
        blkidx,
        entry_name,
        cap_vars,
        aset,
        al_cons(xa_air_ipa_hof_rw_blk_ref(op, blocks, blkidx, entry_name, cap_vars, aset), acc)
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto tgt = al_nth(int64_t{2}, op);
      const auto nr = al_if((al_is_pair(tgt) && al_eq(al_head(tgt), al_sym("blk-ref"))), [&]() { return xa_air_ipa_hof_rw_blk_ref(tgt, blocks, blkidx, entry_name, cap_vars, aset); }, [&]() { return tgt; });
      return xa_air_ipa_hof_rw_term_ops(
        al_tail(ops),
        blocks,
        blkidx,
        entry_name,
        cap_vars,
        aset,
        al_cons(al_list(al_sym("sw-arm"), al_nth(int64_t{1}, op), nr), acc)
      );
    } else {
      return xa_air_ipa_hof_rw_term_ops(
        al_tail(ops),
        blocks,
        blkidx,
        entry_name,
        cap_vars,
        aset,
        al_cons(op, acc)
      );
    }
  }
}

/// Rewrites one block's instructions for a specialized HOF clone.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_insts(auto insts, int64_t i, int64_t n, int64_t b, auto sites, auto lam_tgt, auto new_name, auto cap_vars, int64_t idx, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto s = al_get(sites, xa_air_sroa_key(b, i));
    const auto args = xa_air_inst_args(ins);
    const auto nins = [&]() -> AlVal {
      if (al_eq(s, al_sym("clo"))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call",
          al_cons(al_list(al_sym("imm-sym"), lam_tgt), xa_append_fast(cap_vars, al_tail(args))),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
      } else if (al_eq(s, al_sym("fc"))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call",
          al_cons(al_list(al_sym("imm-sym"), lam_tgt), xa_append_fast(cap_vars, al_tail(al_tail(args)))),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
      } else if (al_eq(s, al_sym("self"))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call",
          al_cons(al_list(al_sym("imm-sym"), new_name), xa_append_fast(cap_vars, xa_air_sroa_drop_nth(al_tail(args), idx, nullptr))),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), nullptr)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_ipa_hof_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      sites,
      lam_tgt,
      new_name,
      cap_vars,
      idx,
      al_cons(nins, acc)
    );
  }
}

/// Rewrites all blocks of `hof` into its specialized clone body.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_blks(auto blocks, int64_t b, int64_t nb, auto blkidx, auto entry_name, auto pre, auto cap_vars, int64_t idx, auto lam_tgt, auto new_name, auto aset, auto sites, auto tsites, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ninsts = xa_air_ipa_hof_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      sites,
      lam_tgt,
      new_name,
      cap_vars,
      idx,
      nullptr
    );
    const auto bparams0 = xa_air_ipa_drop_alias_params(xa_air_blk_params(blk), aset, nullptr);
    const auto nbparams = al_if((b == int64_t{0}), [&]() { return xa_append_fast(pre, bparams0); }, [&]() { return bparams0; });
    const auto t0 = xa_air_blk_term(blk);
    const auto ts = al_get(tsites, b);
    const auto nterm = [&]() -> AlVal {
      if (al_eq(ts, al_sym("tail-clo"))) {
        return xa_air_mk_term(
          "tailcall",
          al_cons(al_list(al_sym("imm-sym"), lam_tgt), xa_append_fast(cap_vars, al_tail(xa_air_term_args(t0)))),
          xa_air_term_src(t0),
          nullptr
        );
      } else if (al_eq(ts, al_sym("tail-self"))) {
        return xa_air_mk_term(
          "tailcall",
          al_cons(al_list(al_sym("imm-sym"), new_name), xa_append_fast(
            cap_vars,
            xa_air_sroa_drop_nth(al_tail(xa_air_term_args(t0)), idx, nullptr)
          )),
          xa_air_term_src(t0),
          nullptr
        );
      } else if (al_is_null(t0)) {
        return t0;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(t0),
          xa_air_ipa_hof_rw_term_ops(
            xa_air_term_args(t0),
            blocks,
            blkidx,
            entry_name,
            cap_vars,
            aset,
            nullptr
          ),
          xa_air_term_src(t0),
          xa_air_term_attrs(t0)
        );
      }
    }();
    return xa_air_ipa_hof_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      entry_name,
      pre,
      cap_vars,
      idx,
      lam_tgt,
      new_name,
      aset,
      sites,
      tsites,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        nbparams,
        ninsts,
        nterm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params.
[[nodiscard]] AlVal xa_air_ipa_hof_clone(auto hof, int64_t idx, auto new_name, auto lam_tgt, int64_t ncaps, auto an, auto caller_attrs) {
  const auto blocks = xa_air_fn_blocks(hof);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(hof);
  const auto entry_name = xa_air_blk_name(al_at_c<0>(blocks));
  const auto pre = xa_air_sroa_cap_params(
    ncaps,
    int64_t{0},
    xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{}),
    AlMap{},
    nullptr
  );
  const auto cap_vars = xa_air_sroa_param_vars(pre, nullptr);
  const auto nblks = xa_air_ipa_hof_rw_blks(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    entry_name,
    pre,
    cap_vars,
    idx,
    lam_tgt,
    new_name,
    al_nth(int64_t{0}, an),
    al_nth(int64_t{1}, an),
    al_nth(int64_t{2}, an),
    nullptr
  );
  const auto nparams = xa_append_fast(pre, xa_air_sroa_drop_nth(xa_air_fn_params(hof), idx, nullptr));
  const auto nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(hof), caller_attrs, xa_air_ipa_origin_name(hof));
  return xa_air_opt_rebuild_fn(
    xa_air_mk_fn(
      new_name,
      nparams,
      xa_air_fn_rets(hof),
      xa_air_fn_effects(hof),
      xa_air_fn_caps(hof),
      nblks,
      AlMap{},
      nullptr,
      AlMap{},
      nattrs
    ),
    nblks
  );
}

/// Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
/// Returns `(idx lam-name lam-fn caps nc an)` or nil.
[[nodiscard]] AlVal xa_air_ipa_pick_hof_arg(auto cargs, int64_t idx, auto caller, auto hof, auto fm) {
  if (al_is_null(cargs)) {
    return nullptr;
  } else {
    const auto orig = xa_air_ipa_clo_origin(al_head(cargs), caller, fm);
    if (al_is_null(orig)) {
      return xa_air_ipa_pick_hof_arg(al_tail(cargs), al_fx_add(idx, int64_t{1}), caller, hof, fm);
    } else {
      const auto lfn = al_nth(int64_t{1}, orig);
      const auto hcaps = [&]() -> AlVal {
        const auto c = xa_air_fn_caps(hof);
        if (al_is_int(c)) {
          return c;
        } else {
          return int64_t{0};
        }
      }();
      const auto lcaps = [&]() -> AlVal {
        const auto c = xa_air_fn_caps(lfn);
        if (al_is_int(c)) {
          return c;
        } else {
          return int64_t{0};
        }
      }();
      const auto an = al_if(al_truthy(xa_air_cap_allowed_p(lcaps, hcaps)), [&]() { return xa_air_ipa_hof_analyze(hof, idx, xa_list_len(xa_air_fn_params(lfn))); }, [&]() { return nullptr; });
      if (!al_is_null(an)) {
        return al_list(
          idx,
          al_nth(int64_t{0}, orig),
          lfn,
          al_nth(int64_t{2}, orig),
          al_nth(int64_t{3}, orig),
          an
        );
      } else {
        return xa_air_ipa_pick_hof_arg(al_tail(cargs), al_fx_add(idx, int64_t{1}), caller, hof, fm);
      }
    }
  }
}

/// Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
/// State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
[[nodiscard]] AlVal xa_air_ipa_get_lam_tgt(auto lname, auto lfn, int64_t nc, auto caller_attrs, auto st) {
  if (nc == int64_t{0}) {
    return al_cons(lname, st);
  } else {
    const auto lcache = al_nth(int64_t{1}, st);
    const auto lkey = al_cat(lname, al_cat(":", al_str(nc)));
    const auto hit = al_get(lcache, lkey);
    if (!al_is_null(hit)) {
      return al_cons(hit, st);
    } else {
      const auto fr = xa_air_ipa_fresh_name("lam", al_nth(int64_t{5}, st), al_nth(int64_t{0}, st));
      const auto enm = al_head(fr);
      const auto nid = al_tail(fr);
      const auto ef0 = xa_air_sroa_env_fn(lfn, nc, enm);
      if (al_is_null(ef0)) {
        return nullptr;
      } else {
        const auto ef = xa_air_mk_fn(
          xa_air_fn_name(ef0),
          xa_air_fn_params(ef0),
          xa_air_fn_rets(ef0),
          xa_air_fn_effects(ef0),
          xa_air_fn_caps(ef0),
          xa_air_fn_blocks(ef0),
          xa_air_fn_valtbl(ef0),
          xa_air_fn_valord(ef0),
          xa_air_fn_blkidx(ef0),
          xa_air_ipa_clone_attrs(xa_air_fn_attrs(ef0), caller_attrs, xa_air_ipa_origin_name(lfn))
        );
        const auto st2 = al_list(
          al_put(al_nth(int64_t{0}, st), enm, ef),
          al_put(lcache, lkey, enm),
          al_nth(int64_t{2}, st),
          al_nth(int64_t{3}, st),
          al_nth(int64_t{4}, st),
          nid,
          al_cons(ef, al_nth(int64_t{6}, st))
        );
        return al_cons(enm, st2);
      }
    }
  }
}

/// Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
/// Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
/// integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
[[nodiscard]] AlVal xa_air_ipa_get_hof_spec(auto hof, int64_t idx, auto lname, auto lfn, int64_t nc, auto an, auto caller_attrs, auto st) {
  const auto hname = xa_air_fn_name(hof);
  const auto hcache = al_nth(int64_t{2}, st);
  const auto hkey = al_cat(al_str(idx), al_cat(":", al_cat(al_str(nc), al_cat(":", al_cat(al_str(al_len(hname)), al_cat(":", al_cat(hname, lname)))))));
  const auto hit = al_get(hcache, hkey);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto pc = xa_air_ipa_get_cnt(al_nth(int64_t{3}, st), hname);
    const auto tc = al_nth(int64_t{4}, st);
    if ((pc >= int64_t{4}) || (tc >= int64_t{24})) {
      return nullptr;
    } else {
      const auto lr = xa_air_ipa_get_lam_tgt(lname, lfn, nc, caller_attrs, st);
      if (al_is_null(lr)) {
        return nullptr;
      } else {
        const auto ltgt = al_head(lr);
        const auto st1 = al_tail(lr);
        const auto fr = xa_air_ipa_fresh_name("hof", al_nth(int64_t{5}, st1), al_nth(int64_t{0}, st1));
        const auto snm = al_head(fr);
        const auto nid = al_tail(fr);
        const auto sfn = xa_air_ipa_hof_clone(hof, idx, snm, ltgt, nc, an, caller_attrs);
        const auto st2 = al_list(
          al_put(al_nth(int64_t{0}, st1), snm, sfn),
          al_nth(int64_t{1}, st1),
          al_put(al_nth(int64_t{2}, st1), hkey, snm),
          al_put(al_nth(int64_t{3}, st1), hname, al_fx_add(pc, int64_t{1})),
          al_fx_add(tc, int64_t{1}),
          nid,
          al_cons(sfn, al_nth(int64_t{6}, st1))
        );
        return al_cons(snm, st2);
      }
    }
  }
}

/// Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_call(auto ins, auto caller, auto caller_caps, auto st) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto vt = xa_air_fn_valtbl(caller);
  if (!(al_equal(op, "call") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_truthy(xa_air_ipa_call_ok_p(ins, vt)))) {
    return al_list(ins, st, nullptr);
  } else {
    const auto hname = al_str(xa_air_v_op_arg1(al_head(args)));
    const auto hof = al_if(al_equal(hname, xa_air_fn_name(caller)), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{0}, st), hname); });
    if (al_is_null(hof) ||
      (!(al_truthy(xa_air_ipa_callee_ok_p(hof, int64_t{180})))) ||
      (!(al_truthy(xa_air_cap_allowed_p(
        [&]() -> AlVal {
          const auto c = xa_air_fn_caps(hof);
          if (al_is_int(c)) {
            return c;
          } else {
            return int64_t{0};
          }
        }(),
        caller_caps
      )))) ||
      (!(al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), xa_air_fn_params(hof), vt)))) ||
      (!(al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hof)))))) {
      return al_list(ins, st, nullptr);
    } else {
      const auto pick = xa_air_ipa_pick_hof_arg(al_tail(args), int64_t{0}, caller, hof, al_nth(int64_t{0}, st));
      if (al_is_null(pick)) {
        return al_list(ins, st, nullptr);
      } else {
        const auto sr = xa_air_ipa_get_hof_spec(
          hof,
          al_nth(int64_t{0}, pick),
          al_nth(int64_t{1}, pick),
          al_nth(int64_t{2}, pick),
          al_nth(int64_t{4}, pick),
          al_nth(int64_t{5}, pick),
          xa_air_fn_attrs(caller),
          st
        );
        if (al_is_null(sr)) {
          return al_list(ins, st, nullptr);
        } else {
          const auto snm = al_head(sr);
          const auto nargs = al_cons(al_list(al_sym("imm-sym"), snm), xa_append_fast(
            al_nth(int64_t{3}, pick),
            xa_air_sroa_drop_nth(al_tail(args), al_nth(int64_t{0}, pick), nullptr)
          ));
          const auto nins = xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call",
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_ipa_drop_bmask(xa_air_inst_attrs(ins), nullptr)
          );
          return al_list(nins, al_tail(sr), true);
        }
      }
    }
  }
}

/// Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`.
[[nodiscard]] AlVal xa_air_ipa_hof_rw_tail(auto term, auto caller, auto caller_caps, auto st) {
  if (al_is_null(term) ||
    (!(al_equal(al_str(xa_air_term_op(term)), "tailcall"))) ||
    (!al_is_null(xa_air_term_attrs(term)))) {
    return al_list(term, st, nullptr);
  } else {
    const auto args = xa_air_term_args(term);
    const auto vt = xa_air_fn_valtbl(caller);
    if (!(al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")))) {
      return al_list(term, st, nullptr);
    } else {
      const auto hname = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto hof = al_if(al_equal(hname, xa_air_fn_name(caller)), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{0}, st), hname); });
      if (al_is_null(hof) ||
        (!(al_truthy(xa_air_ipa_callee_ok_p(hof, int64_t{180})))) ||
        (!(al_truthy(xa_air_cap_allowed_p(
          [&]() -> AlVal {
            const auto c = xa_air_fn_caps(hof);
            if (al_is_int(c)) {
              return c;
            } else {
              return int64_t{0};
            }
          }(),
          caller_caps
        )))) ||
        (!(al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), xa_air_fn_params(hof), vt)))) ||
        (!(al_equal(xa_air_fn_rets(hof), xa_air_fn_rets(caller))))) {
        return al_list(term, st, nullptr);
      } else {
        const auto pick = xa_air_ipa_pick_hof_arg(al_tail(args), int64_t{0}, caller, hof, al_nth(int64_t{0}, st));
        if (al_is_null(pick)) {
          return al_list(term, st, nullptr);
        } else {
          const auto sr = xa_air_ipa_get_hof_spec(
            hof,
            al_nth(int64_t{0}, pick),
            al_nth(int64_t{1}, pick),
            al_nth(int64_t{2}, pick),
            al_nth(int64_t{4}, pick),
            al_nth(int64_t{5}, pick),
            xa_air_fn_attrs(caller),
            st
          );
          if (al_is_null(sr)) {
            return al_list(term, st, nullptr);
          } else {
            const auto snm = al_head(sr);
            const auto nargs = al_cons(al_list(al_sym("imm-sym"), snm), xa_append_fast(
              al_nth(int64_t{3}, pick),
              xa_air_sroa_drop_nth(al_tail(args), al_nth(int64_t{0}, pick), nullptr)
            ));
            const auto nterm = xa_air_mk_term("tailcall", nargs, xa_air_term_src(term), nullptr);
            return al_list(nterm, al_tail(sr), true);
          }
        }
      }
    }
  }
}

/// Rewrites instructions of one caller block for HOF specialization.
[[nodiscard]] AlVal xa_air_ipa_hof_caller_insts(auto insts, int64_t i, int64_t n, auto caller, auto caller_caps, auto st, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      st,
      chg
    );
  } else {
    const auto r = xa_air_ipa_hof_rw_call(al_vec_ref(insts, i), caller, caller_caps, st);
    return xa_air_ipa_hof_caller_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      caller,
      caller_caps,
      al_nth(int64_t{1}, r),
      al_cons(al_nth(int64_t{0}, r), acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
    );
  }
}

/// Rewrites all blocks of `caller` for HOF specialization.
[[nodiscard]] AlVal xa_air_ipa_hof_caller_blks(auto blocks, int64_t b, int64_t nb, auto caller, auto caller_caps, auto st, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }),
      st,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa_hof_caller_insts(
      insts,
      int64_t{0},
      al_len(insts),
      caller,
      caller_caps,
      st,
      nullptr,
      nullptr
    );
    const auto tr = xa_air_ipa_hof_rw_tail(
      xa_air_blk_term(blk),
      caller,
      caller_caps,
      al_nth(int64_t{1}, ir)
    );
    const auto bchg = al_or(al_nth(int64_t{2}, ir), [&]() -> AlVal { return al_nth(int64_t{2}, tr); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{0}, tr),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_ipa_hof_caller_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      caller,
      caller_caps,
      al_nth(int64_t{1}, tr),
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Drops unused `h.clo.new` instructions in one block after HOF specialization.
[[nodiscard]] AlVal xa_air_ipa_drop_dead_clo_insts(auto insts, int64_t i, int64_t n, auto uses, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto dead = ((!al_is_null(d0)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.clo.new") &&
      (!(al_has(uses, d0))));
    return xa_air_ipa_drop_dead_clo_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      al_if(al_truthy(dead), [&]() { return acc; }, [&]() { return al_cons(ins, acc); }),
      al_or(chg, [&]() -> AlVal { return dead; })
    );
  }
}

/// Drops unused `h.clo.new` instructions across all blocks of a rewritten caller.
[[nodiscard]] AlVal xa_air_ipa_drop_dead_clo_blks(auto blocks, int64_t b, int64_t nb, auto uses, auto acc, auto chg) {
  if (b >= nb) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return blocks;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_ipa_drop_dead_clo_insts(insts, int64_t{0}, al_len(insts), uses, nullptr, nullptr);
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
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
    return xa_air_ipa_drop_dead_clo_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      uses,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`).
[[nodiscard]] AlVal xa_air_ipa_top_init_p(auto fn) {
  const auto nm = xa_air_fn_name(fn);
  const auto n = al_len(nm);
  return al_or(
    al_equal(nm, "__air_top_init"),
    [&]() -> AlVal {
      return ((n > int64_t{15}) && al_string_eq_at(nm, int64_t{0}, "__air_top_init_"));
    }
  );
}

/// True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
/// closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
[[nodiscard]] AlVal xa_air_ipa_blks_clo_new_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_ipa_insts_clo_new_p(insts, int64_t{0}, al_len(insts));
  }())) {
    return true;
  } else {
    return xa_air_ipa_blks_clo_new_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when an instruction of `insts` from `i` is an `h.clo.new`.
[[nodiscard]] AlVal xa_air_ipa_insts_clo_new_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "h.clo.new")) {
    return true;
  } else {
    return xa_air_ipa_insts_clo_new_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`.
[[nodiscard]] AlVal xa_air_ipa_hof_caller(auto fn, auto st) {
  if ((!al_truthy(xa_air_ipa_loop_opt_p(fn))) ||
    al_truthy(xa_air_ipa_top_init_p(fn)) ||
    (!(al_truthy(xa_air_ipa_blks_clo_new_p(
      xa_air_fn_blocks(fn),
      int64_t{0},
      al_len(xa_air_fn_blocks(fn))
    ))))) {
    return al_cons(fn, st);
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto ccaps = [&]() -> AlVal {
      const auto c = xa_air_fn_caps(fn);
      if (al_is_int(c)) {
        return c;
      } else {
        return int64_t{0};
      }
    }();
    const auto r = xa_air_ipa_hof_caller_blks(blocks, int64_t{0}, nb, fn, ccaps, st, nullptr, nullptr);
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return al_cons(fn, al_nth(int64_t{1}, r));
    } else {
      const auto b1 = al_nth(int64_t{0}, r);
      const auto uses = xa_air_opt_count_uses_blks(b1, int64_t{0}, nb, AlMap{});
      const auto b2 = xa_air_ipa_drop_dead_clo_blks(b1, int64_t{0}, nb, uses, nullptr, nullptr);
      return al_cons(xa_air_opt_rebuild_fn(fn, b2), al_nth(int64_t{1}, r));
    }
  }
}

/// Iterates Pass A across all module functions, returning `(funcs . final-st)`.
[[nodiscard]] AlVal xa_air_ipa_spec_hof_loop(auto fs, auto orig, auto st, auto acc, auto chg) {
  if (al_is_null(fs)) {
    if (!al_truthy(chg)) {
      return al_cons(orig, st);
    } else {
      return al_cons(xa_append_fast(al_reverse(acc), al_reverse(al_nth(int64_t{6}, st))), st);
    }
  } else {
    const auto fn = al_head(fs);
    const auto r = xa_air_ipa_hof_caller(fn, st);
    const auto nfn = al_head(r);
    return xa_air_ipa_spec_hof_loop(
      al_tail(fs),
      orig,
      al_tail(r),
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total).
[[nodiscard]] AlVal xa_air_ipa_spec_hof(auto funcs, [[maybe_unused]] auto data_kinds) {
  if ((!al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) ||
    (al_is_pair(funcs) &&
      (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(funcs)), "opt-size")) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(funcs)), "wasm-compact"))))) {
    return funcs;
  } else {
    const auto fm = xa_air_sroa_fn_map(funcs, AlMap{});
    const auto st = al_list(fm, AlMap{}, AlMap{}, AlMap{}, int64_t{0}, int64_t{0}, nullptr);
    const auto p1 = xa_air_ipa_spec_hof_loop(funcs, funcs, st, nullptr, nullptr);
    const auto r1 = al_head(p1);
    const auto st1 = al_tail(p1);
    const auto out = [&]() -> AlVal {
      if (al_eq(r1, funcs)) {
        return funcs;
      } else {
        const auto fm2 = xa_air_sroa_fn_map(r1, AlMap{});
        const auto st2 = al_list(
          fm2,
          al_nth(int64_t{1}, st1),
          al_nth(int64_t{2}, st1),
          al_nth(int64_t{3}, st1),
          al_nth(int64_t{4}, st1),
          al_nth(int64_t{5}, st1),
          nullptr
        );
        return al_head(xa_air_ipa_spec_hof_loop(r1, r1, st2, nullptr, nullptr));
      }
    }();
    return xa_air_ipa_mark_sv_nomv(out);
  }
}

/// The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
/// same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
/// `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
/// screened again. Returns `cands` itself when no function changed.
[[nodiscard]] AlVal xa_air_opt_h_inline_update_cands(auto old, auto new_, auto data_kinds, auto rets_map, auto cands) {
  if (al_is_null(old) || al_is_null(new_)) {
    return cands;
  } else if (al_eq(al_head(old), al_head(new_))) {
    return xa_air_opt_h_inline_update_cands(
      al_tail(old),
      al_tail(new_),
      data_kinds,
      rets_map,
      cands
    );
  } else {
    const auto fn = al_head(new_);
    const auto nm = xa_air_fn_name(fn);
    const auto r = xa_air_opt_h_inline_build_cands_loop(al_list(fn), data_kinds, rets_map, AlMap{});
    const auto nc = [&]() -> AlVal {
      if (al_has(r, nm)) {
        return al_put(cands, nm, al_get(r, nm));
      } else if (al_has(cands, nm)) {
        return al_del(cands, nm);
      } else {
        return cands;
      }
    }();
    return xa_air_opt_h_inline_update_cands(al_tail(old), al_tail(new_), data_kinds, rets_map, nc);
  }
}

/// True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
/// xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
[[nodiscard]] AlVal xa_air_opt_h_inline_has_site_p(auto blocks, int64_t b, int64_t nb, auto cand_map, auto self) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_h_inline_insts_site_p(insts, int64_t{0}, al_len(insts), cand_map, self);
  }())) {
    return true;
  } else {
    return xa_air_opt_h_inline_has_site_p(blocks, al_fx_add(b, int64_t{1}), nb, cand_map, self);
  }
}

/// True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`.
[[nodiscard]] AlVal xa_air_opt_h_inline_insts_site_p(auto insts, int64_t i, int64_t n, auto cand_map, auto self) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto cn = al_if(al_equal(al_str(xa_air_inst_op(ins)), "call"), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
    if (al_is_str(cn) && al_has(cand_map, cn) && (!(al_equal(cn, self)))) {
      return true;
    } else {
      return xa_air_opt_h_inline_insts_site_p(insts, al_fx_add(i, int64_t{1}), n, cand_map, self);
    }
  }
}

/// Runtime routines that read only the `f64` payload of their `val` arguments, never their identity.
[[nodiscard]] AlVal xa_air_sroa_bx_rt_p(auto rtn) {
  return (al_equal(rtn, "rt_b_f64_add") ||
    al_equal(rtn, "rt_b_f64_sub") ||
    al_equal(rtn, "rt_b_f64_mul") ||
    al_equal(rtn, "rt_b_f64_div") ||
    al_equal(rtn, "rt_b_f64_lt") ||
    al_equal(rtn, "rt_b_f64_gt") ||
    al_equal(rtn, "rt_b_f64_eq") ||
    al_equal(rtn, "rt_b_f64_sqrt") ||
    al_equal(rtn, "rt_b_f64_floor") ||
    al_equal(rtn, "rt_b_f64_ceil") ||
    al_equal(rtn, "rt_b_f64_trunc") ||
    al_equal(rtn, "rt_b_f64_to_bits") ||
    al_equal(rtn, "rt_b_f64_to_int") ||
    al_equal(rtn, "rt_b_f64_to_str"));
}

/// Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
/// 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
/// offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
[[nodiscard]] AlVal xa_air_sroa_bx_use_class(auto opstr, auto args) {
  if (al_equal(opstr, "h.f64.unbox") ||
    al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge")) {
    return al_sym("value");
  } else if (al_equal(opstr, "call.rt") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_truthy(xa_air_sroa_bx_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
    return al_sym("value");
  } else if (al_equal(opstr, "call.rt") &&
    (xa_list_len(args) == int64_t{4}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_truthy(xa_air_opt_fset_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
    return al_sym("lane");
  } else if (al_equal(opstr, "h.check") || al_equal(opstr, "h.refine")) {
    return al_sym("alias");
  } else if (al_equal(opstr, "l.load") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_sroa_imm_type(al_nth(int64_t{0}, args)), "f64") &&
    al_equal(xa_air_sroa_imm_int(al_nth(int64_t{2}, args)), int64_t{3})) {
    return al_sym("load");
  } else {
    return nullptr;
  }
}

/// True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
/// `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
[[nodiscard]] AlVal xa_air_sroa_bx_def_f64_p(auto ins, auto opstr, auto args, auto dk) {
  return al_or(
    xa_air_opt_h_facts_satisfy_p(xa_air_inst_facts(ins), "f64"),
    [&]() -> AlVal {
      return al_or(
        [&]() -> AlVal {
          const auto pf = xa_air_opt_h_def_proven_fact(opstr, args);
          return al_and((!al_is_null(pf)), [&]() -> AlVal { return xa_air_opt_h_fact_satisfy_p(pf, "f64"); });
        }(),
        [&]() -> AlVal {
          return (al_equal(opstr, "h.const") &&
            al_is_map(dk) &&
            al_is_pair(args) &&
            al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")) &&
            al_equal(al_get(dk, al_str(xa_air_v_op_arg1(al_head(args)))), "f64"));
        }
      );
    }
  );
}

/// True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
/// handler or across an arena exit keep the representation the region lowering expects).
[[nodiscard]] AlVal xa_air_sroa_bx_region_op_p(auto opstr) {
  return (al_equal(opstr, "h.catch.enter") ||
    al_equal(opstr, "h.catch.exit") ||
    al_equal(opstr, "h.arena.enter") ||
    al_equal(opstr, "h.arena.exit"));
}

/// Adds the parameters whose facts prove `f64` to the set `fs`.
[[nodiscard]] AlVal xa_air_sroa_bx_param_f64s(auto ps, auto fs) {
  if (al_is_null(ps)) {
    return fs;
  } else if (al_is_pair(al_tail(al_head(ps))) &&
    al_is_pair(al_tail(al_tail(al_head(ps)))) &&
    al_truthy(xa_air_opt_h_facts_satisfy_p(al_nth(int64_t{2}, al_head(ps)), "f64"))) {
    return xa_air_sroa_bx_param_f64s(
      al_tail(ps),
      al_put(fs, al_nth(int64_t{0}, al_head(ps)), true)
    );
  } else {
    return xa_air_sroa_bx_param_f64s(al_tail(ps), fs);
  }
}

/// Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
/// boxed function argument is reloaded) to the raw-available set `ra`.
[[nodiscard]] AlVal xa_air_sroa_bx_param_names(auto ps, auto ra) {
  if (al_is_null(ps)) {
    return ra;
  } else {
    return xa_air_sroa_bx_param_names(
      al_tail(ps),
      al_put(ra, al_nth(int64_t{0}, al_head(ps)), true)
    );
  }
}

/// True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
/// `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
/// (the box producers H-to-L may elide).
[[nodiscard]] AlVal xa_air_sroa_bx_raw_def_p(auto opstr, auto args, auto f64_p) {
  return al_or(
    al_equal(opstr, "h.const"),
    [&]() -> AlVal {
      return al_or(
        al_equal(opstr, "h.f64.box"),
        [&]() -> AlVal {
          return al_and(
            f64_p,
            [&]() -> AlVal {
              return al_and(
                al_equal(opstr, "call.rt"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
                            return (al_string_eq_at(rtn, int64_t{0}, "rt_b_f64") ||
                              al_string_eq_at(rtn, int64_t{0}, "rt_b_f32_vec"));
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

/// Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
/// sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
/// the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
[[nodiscard]] AlVal xa_air_sroa_bx_scan_insts(auto insts, auto i, auto n, auto dk, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto opstr = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto a0 = al_if(al_is_pair(args), [&]() { return xa_air_sroa_vname(al_head(args)); }, [&]() { return nullptr; });
    const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_sroa_vname(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    const auto one = ((!al_is_null(a0)) && al_is_null(al_tail(args)));
    const auto rg = al_or(al_nth(int64_t{4}, st), [&]() -> AlVal { return xa_air_sroa_bx_region_op_p(opstr); });
    const auto f64_p = al_and(
      (!al_is_null(d0)),
      [&]() -> AlVal {
        return xa_air_sroa_bx_def_f64_p(ins, opstr, args, dk);
      }
    );
    return xa_air_sroa_bx_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dk,
      [&]() -> AlVal {
        if (al_is_null(d0)) {
          return al_list(
            al_nth(int64_t{0}, st),
            al_nth(int64_t{1}, st),
            al_nth(int64_t{2}, st),
            al_nth(int64_t{3}, st),
            rg,
            al_nth(int64_t{5}, st)
          );
        } else {
          return al_list(
            al_if((al_truthy(one) && al_equal(opstr, "h.f64.box")), [&]() { return al_put(al_nth(int64_t{0}, st), d0, a0); }, [&]() { return al_nth(int64_t{0}, st); }),
            al_if((al_truthy(one) && al_equal(opstr, "h.f64.unbox")), [&]() { return al_put(al_nth(int64_t{1}, st), d0, a0); }, [&]() { return al_nth(int64_t{1}, st); }),
            [&]() -> AlVal {
              if (al_equal(opstr, "h.refine") && (!al_is_null(a0))) {
                return al_put(al_nth(int64_t{2}, st), d0, a0);
              } else if (al_equal(opstr, "h.check") && (!al_is_null(a1))) {
                return al_put(al_nth(int64_t{2}, st), d0, a1);
              } else {
                return al_nth(int64_t{2}, st);
              }
            }(),
            al_if(al_truthy(f64_p), [&]() { return al_put(al_nth(int64_t{3}, st), d0, true); }, [&]() { return al_nth(int64_t{3}, st); }),
            rg,
            al_if(al_truthy(xa_air_sroa_bx_raw_def_p(opstr, args, f64_p)), [&]() { return al_put(al_nth(int64_t{5}, st), d0, true); }, [&]() { return al_nth(int64_t{5}, st); })
          );
        }
      }()
    );
  }
}

/// Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
/// block name to its parameter list.
[[nodiscard]] AlVal xa_air_sroa_bx_scan(auto blocks, auto b, auto nb, auto dk, auto st, auto bps) {
  if (b >= nb) {
    return al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      al_nth(int64_t{3}, st),
      al_nth(int64_t{4}, st),
      bps,
      al_nth(int64_t{5}, st)
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto st1 = al_list(
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      xa_air_sroa_bx_param_f64s(ps, al_nth(int64_t{3}, st)),
      al_or(
        al_nth(int64_t{4}, st),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler");
        }
      ),
      al_if((b == int64_t{0}), [&]() { return al_nth(int64_t{5}, st); }, [&]() { return xa_air_sroa_bx_param_names(ps, al_nth(int64_t{5}, st)); })
    );
    return xa_air_sroa_bx_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      dk,
      xa_air_sroa_bx_scan_insts(insts, int64_t{0}, al_len(insts), dk, st1),
      al_put(bps, xa_air_blk_name(blk), ps)
    );
  }
}

/// Marks every variable of `ops` (block-reference arguments included) in the set `bad`.
[[nodiscard]] AlVal xa_air_sroa_bx_bad_ops(auto ops, auto bad) {
  if (al_is_null(ops)) {
    return bad;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      return xa_air_sroa_bx_bad_ops(al_tail(ops), al_put(bad, al_nth(int64_t{1}, op), true));
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_bx_bad_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), bad);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_bx_bad_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), bad);
    } else {
      return xa_air_sroa_bx_bad_ops(al_tail(ops), bad);
    }
  }
}

/// Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does).
[[nodiscard]] AlVal xa_air_sroa_bx_dep(auto deps, auto m, auto n) {
  return al_put(deps, m, al_cons(n, al_get(deps, m)));
}

/// True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
/// parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
[[nodiscard]] AlVal xa_air_sroa_bx_pinned_p(auto facts) {
  return al_or(
    xa_air_v_has_fact_p(facts, "unique"),
    [&]() -> AlVal {
      return xa_air_v_has_fact_p(facts, "young");
    }
  );
}

/// Marks the parameters of `ps` with pinned facts in the set `bad`.
[[nodiscard]] AlVal xa_air_sroa_bx_pinned_params(auto ps, auto bad) {
  if (al_is_null(ps)) {
    return bad;
  } else if (al_is_pair(al_tail(al_head(ps))) &&
    al_is_pair(al_tail(al_tail(al_head(ps)))) &&
    al_truthy(xa_air_sroa_bx_pinned_p(al_nth(int64_t{2}, al_head(ps))))) {
    return xa_air_sroa_bx_pinned_params(
      al_tail(ps),
      al_put(bad, al_nth(int64_t{0}, al_head(ps)), true)
    );
  } else {
    return xa_air_sroa_bx_pinned_params(al_tail(ps), bad);
  }
}

/// Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
/// identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
/// results).
[[nodiscard]] AlVal xa_air_sroa_bx_use_insts(auto insts, auto i, auto n, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto cls = xa_air_sroa_bx_use_class(opstr, args);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto w = [&]() -> AlVal {
      if (!(al_eq(cls, al_sym("alias")))) {
        return nullptr;
      } else if (al_equal(opstr, "h.refine")) {
        return xa_air_sroa_vname(al_head(args));
      } else {
        return xa_air_sroa_vname(al_nth(int64_t{1}, args));
      }
    }();
    const auto st1 = [&]() -> AlVal {
      if (al_eq(cls, al_sym("value")) || al_eq(cls, al_sym("load"))) {
        return st;
      } else if (al_eq(cls, al_sym("lane"))) {
        return al_cons(xa_air_sroa_bx_bad_ops(
          al_list(al_nth(int64_t{1}, args), al_nth(int64_t{2}, args)),
          al_head(st)
        ), al_tail(st));
      } else if (al_eq(cls, al_sym("alias")) && (!al_is_null(d0)) && (!al_is_null(w))) {
        return al_cons(al_head(st), xa_air_sroa_bx_dep(al_tail(st), d0, w));
      } else {
        return al_cons(xa_air_sroa_bx_bad_ops(args, al_head(st)), al_tail(st));
      }
    }();
    return xa_air_sroa_bx_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(((!al_is_null(d0)) && al_truthy(xa_air_sroa_bx_pinned_p(xa_air_inst_facts(ins)))), [&]() { return al_cons(al_put(al_head(st1), d0, true), al_tail(st1)); }, [&]() { return st1; })
    );
  }
}

/// One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
/// without a parameter is marked in `bad`.
[[nodiscard]] AlVal xa_air_sroa_bx_use_edge(auto args, auto ps, auto st) {
  if (al_is_null(args)) {
    return st;
  } else {
    const auto an = xa_air_sroa_vname(al_head(args));
    const auto rest = al_if(al_is_pair(ps), [&]() { return al_tail(ps); }, [&]() { return nullptr; });
    if (al_is_null(an)) {
      return xa_air_sroa_bx_use_edge(al_tail(args), rest, st);
    } else if (!al_is_pair(ps)) {
      return xa_air_sroa_bx_use_edge(
        al_tail(args),
        nullptr,
        al_cons(al_put(al_head(st), an, true), al_tail(st))
      );
    } else {
      return xa_air_sroa_bx_use_edge(
        al_tail(args),
        rest,
        al_cons(al_head(st), xa_air_sroa_bx_dep(al_tail(st), al_nth(int64_t{0}, al_head(ps)), an))
      );
    }
  }
}

/// Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
/// operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
[[nodiscard]] AlVal xa_air_sroa_bx_use_term(auto ops, auto bps, auto st) {
  if (al_is_null(ops)) {
    return st;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      return xa_air_sroa_bx_use_term(
        al_tail(ops),
        bps,
        al_cons(al_put(al_head(st), al_nth(int64_t{1}, op), true), al_tail(st))
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_bx_use_term(
        al_tail(ops),
        bps,
        xa_air_sroa_bx_use_edge(al_nth(int64_t{2}, op), al_get(bps, al_nth(int64_t{1}, op)), st)
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_bx_use_term(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), bps, st);
    } else {
      return xa_air_sroa_bx_use_term(al_tail(ops), bps, st);
    }
  }
}

/// Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`.
[[nodiscard]] AlVal xa_air_sroa_bx_uses(auto blocks, auto b, auto nb, auto bps, auto st) {
  if (b >= nb) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto st0 = al_cons(xa_air_sroa_bx_pinned_params(xa_air_blk_params(blk), al_head(st)), al_tail(st));
    const auto st1 = xa_air_sroa_bx_use_insts(insts, int64_t{0}, al_len(insts), st0);
    const auto term = xa_air_blk_term(blk);
    return xa_air_sroa_bx_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bps,
      al_if(al_is_null(term), [&]() { return st1; }, [&]() { return xa_air_sroa_bx_use_term(xa_air_term_args(term), bps, st1); })
    );
  }
}

/// Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
/// are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
[[nodiscard]] AlVal xa_air_sroa_bx_close(auto work, auto ns, auto bad, auto deps) {
  if (al_is_pair(ns)) {
    if (al_has(bad, al_head(ns))) {
      return xa_air_sroa_bx_close(work, al_tail(ns), bad, deps);
    } else {
      return xa_air_sroa_bx_close(
        al_cons(al_head(ns), work),
        al_tail(ns),
        al_put(bad, al_head(ns), true),
        deps
      );
    }
  } else if (al_is_null(work)) {
    return bad;
  } else {
    return xa_air_sroa_bx_close(al_tail(work), al_get(deps, al_head(work)), bad, deps);
  }
}

/// The names among `ks` that `bad` holds (the seeds of the closure).
[[nodiscard]] AlVal xa_air_sroa_bx_seeds(auto ks, auto bad, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_has(bad, al_head(ks))) {
    return xa_air_sroa_bx_seeds(al_tail(ks), bad, al_cons(al_head(ks), acc));
  } else {
    return xa_air_sroa_bx_seeds(al_tail(ks), bad, acc);
  }
}

/// Source of `w` through `h.check` / `h.refine` aliases (bounded walk).
[[nodiscard]] AlVal xa_air_sroa_bx_root(auto w, auto al, int64_t fuel) {
  const auto s = al_get(al, w);
  if (al_is_null(s) || (fuel <= int64_t{0})) {
    return w;
  } else {
    return xa_air_sroa_bx_root(s, al, al_fx_sub(fuel, int64_t{1}));
  }
}

/// True when `w` (or the source it aliases) is a proven `f64`.
[[nodiscard]] AlVal xa_air_sroa_bx_proven_p(auto w, auto ctx) {
  return ((!al_is_null(w)) &&
    (al_has(al_nth(int64_t{3}, ctx), w) ||
      al_has(al_nth(int64_t{3}, ctx), xa_air_sroa_bx_root(w, al_nth(int64_t{2}, ctx), int64_t{16}))));
}

/// True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload.
[[nodiscard]] AlVal xa_air_sroa_bx_raw_p(auto w, auto ctx) {
  return ((!al_is_null(w)) &&
    al_has(al_nth(int64_t{6}, ctx), xa_air_sroa_bx_root(w, al_nth(int64_t{2}, ctx), int64_t{16})));
}

/// Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
/// not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
/// instead, or nil when `b` is no box. `hit` says a box was already passed.
[[nodiscard]] AlVal xa_air_sroa_bx_chase(auto b, auto ctx, auto hit, int64_t fuel) {
  const auto x = al_get(al_nth(int64_t{0}, ctx), xa_air_sroa_bx_root(b, al_nth(int64_t{2}, ctx), int64_t{16}));
  if (al_is_null(x)) {
    if (al_truthy(hit)) {
      return al_cons(al_sym("op"), b);
    } else {
      return nullptr;
    }
  } else if ((fuel <= int64_t{0}) || (!(al_has(al_nth(int64_t{1}, ctx), x)))) {
    return al_cons(al_sym("raw"), x);
  } else {
    return xa_air_sroa_bx_chase(
      al_get(al_nth(int64_t{1}, ctx), x),
      ctx,
      true,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
/// ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
/// `(subst . uop)`.
[[nodiscard]] AlVal xa_air_sroa_bx_plan_ub(auto us, auto ctx, auto subst, auto uop) {
  if (al_is_null(us)) {
    return al_cons(subst, uop);
  } else {
    const auto f = xa_air_sroa_bx_chase(
      al_get(al_nth(int64_t{1}, ctx), al_head(us)),
      ctx,
      nullptr,
      int64_t{16}
    );
    return xa_air_sroa_bx_plan_ub(
      al_tail(us),
      ctx,
      al_if((al_is_pair(f) && al_eq(al_head(f), al_sym("raw"))), [&]() { return al_put(subst, al_head(us), al_list(al_sym("var"), al_tail(f))); }, [&]() { return subst; }),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_eq(al_head(f), al_sym("op")) &&
          al_truthy(xa_air_sroa_bx_raw_p(al_tail(f), ctx))) {
          return al_put(uop, al_head(us), al_tail(f));
        } else {
          return uop;
        }
      }()
    );
  }
}

/// Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value.
[[nodiscard]] AlVal xa_air_sroa_bx_plan_bx(auto bs, auto ctx, auto bad, auto subst) {
  if (al_is_null(bs)) {
    return subst;
  } else {
    const auto w = al_get(al_nth(int64_t{1}, ctx), al_get(al_nth(int64_t{0}, ctx), al_head(bs)));
    return xa_air_sroa_bx_plan_bx(
      al_tail(bs),
      ctx,
      bad,
      [&]() -> AlVal {
        if ((!al_is_null(w)) &&
          (!(al_has(bad, al_head(bs)))) &&
          al_truthy(xa_air_sroa_bx_proven_p(w, ctx)) &&
          al_truthy(xa_air_sroa_bx_raw_p(w, ctx))) {
          return al_put(subst, al_head(bs), al_list(al_sym("var"), w));
        } else {
          return subst;
        }
      }()
    );
  }
}

/// Maps every name of `path` to the operand `op` in `out`.
[[nodiscard]] AlVal xa_air_sroa_bx_flat_put(auto path, auto op, auto out) {
  if (al_is_null(path)) {
    return out;
  } else {
    return xa_air_sroa_bx_flat_put(al_tail(path), op, al_put(out, al_head(path), op));
  }
}

/// Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
/// substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
[[nodiscard]] AlVal xa_air_sroa_bx_flat_one(auto k, auto subst, auto out, auto path, int64_t fuel) {
  const auto op = al_get(subst, k);
  const auto nm = xa_air_sroa_vname(op);
  if (al_has(out, k)) {
    return xa_air_sroa_bx_flat_put(path, al_get(out, k), out);
  } else if (al_is_null(nm) || (!(al_has(subst, nm))) || (fuel <= int64_t{0})) {
    return xa_air_sroa_bx_flat_put(al_cons(k, path), op, out);
  } else {
    return xa_air_sroa_bx_flat_one(nm, subst, out, al_cons(k, path), al_fx_sub(fuel, int64_t{1}));
  }
}

/// `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
/// reads one step however long a chain of re-boxes is. Linear in the substituted names.
[[nodiscard]] AlVal xa_air_sroa_bx_flatten(auto ks, auto subst, auto out) {
  if (al_is_null(ks)) {
    return out;
  } else {
    return xa_air_sroa_bx_flatten(
      al_tail(ks),
      subst,
      xa_air_sroa_bx_flat_one(al_head(ks), subst, out, nullptr, al_len(subst))
    );
  }
}

/// Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`.
[[nodiscard]] AlVal xa_air_sroa_bx_loads_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto bn = al_if(al_eq(xa_air_sroa_bx_use_class(al_str(xa_air_inst_op(ins)), args), al_sym("load")), [&]() { return xa_air_sroa_vname(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    return xa_air_sroa_bx_loads_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(bn), [&]() { return acc; }, [&]() { return al_cons(bn, acc); })
    );
  }
}

/// Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`.
[[nodiscard]] AlVal xa_air_sroa_bx_loads(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_bx_loads(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_bx_loads_insts(insts, int64_t{0}, al_len(insts), acc)
    );
  }
}

/// True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
/// matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
[[nodiscard]] AlVal xa_air_sroa_bx_win_ok_p(auto kf, auto tf) {
  if (al_is_null(kf)) {
    return true;
  } else {
    const auto ki = xa_air_kind_info(al_tail(kf));
    if (al_is_null(ki)) {
      return true;
    } else {
      const auto tg = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return al_tail(tf); });
      return (((!al_is_int(tg)) || (tg == al_nth(int64_t{1}, ki))) &&
        (al_nth(int64_t{2}, ki) <= int64_t{3}) &&
        ((!(al_is_null(al_nth(int64_t{4}, ki)))) ||
          (int64_t{11} <= al_fx_add(al_nth(int64_t{3}, ki), int64_t{8}))));
    }
  }
}

/// Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
/// `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
/// crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
[[nodiscard]] AlVal xa_air_sroa_bx_walk(auto cur, auto vt, auto blocks, auto subst, auto kf, auto tf, auto crossed, auto vis, auto steps) {
  if (al_is_null(cur) || (steps >= int64_t{64}) || al_truthy(xa_sb_has_p(cur, vis))) {
    return al_list(kf, tf, crossed);
  } else {
    const auto vf = xa_air_v_val_facts(cur, vt);
    const auto kf1 = al_if(al_is_null(kf), [&]() { return xa_air_v_get_fact(vf, "kind"); }, [&]() { return kf; });
    const auto tf1 = al_if(al_is_null(tf), [&]() { return xa_air_v_get_fact(vf, "tag"); }, [&]() { return tf; });
    if ((!al_is_null(kf1)) && (!al_is_null(tf1))) {
      return al_list(kf1, tf1, crossed);
    } else {
      const auto ri = xa_air_v_refine_info(cur, vt, blocks);
      if (al_is_null(ri)) {
        const auto ve = al_if(al_is_null(kf1), [&]() { return xa_air_v_val_entry(cur, vt); }, [&]() { return nullptr; });
        return al_list(
          al_if(((!al_is_null(ve)) && al_equal(al_str(al_nth(int64_t{5}, ve)), "h.f64.box")), [&]() { return al_cons(true, "f64"); }, [&]() { return kf1; }),
          tf1,
          crossed
        );
      } else {
        const auto rf = al_tail(ri);
        const auto rfs = al_if(al_is_null(rf), [&]() { return nullptr; }, [&]() { return al_list(rf); });
        const auto kf2 = al_if((al_is_null(kf1) && (!al_list_empty(rfs))), [&]() { return xa_air_v_get_fact(rfs, "kind"); }, [&]() { return kf1; });
        const auto tf2 = al_if((al_is_null(tf1) && (!al_list_empty(rfs))), [&]() { return xa_air_v_get_fact(rfs, "tag"); }, [&]() { return tf1; });
        if ((!al_is_null(kf2)) && (!al_is_null(tf2))) {
          return al_list(kf2, tf2, crossed);
        } else {
          const auto p = al_head(ri);
          const auto hit = ((!al_is_null(p)) && al_has(subst, p));
          const auto nxt = al_if(al_truthy(hit), [&]() { return xa_air_sroa_vname(al_get(subst, p)); }, [&]() { return p; });
          const auto cr1 = al_if(al_truthy(hit), [&]() { return al_cons(p, crossed); }, [&]() { return crossed; });
          return xa_air_sroa_bx_walk(
            nxt,
            vt,
            blocks,
            subst,
            kf2,
            tf2,
            cr1,
            xa_sb_put(cur, true, vis),
            al_fx_add(steps, int64_t{1})
          );
        }
      }
    }
  }
}

/// Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
/// load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
[[nodiscard]] AlVal xa_air_sroa_bx_check_loads(auto lds, auto vt, auto blocks, auto subst, auto subst0, auto chg) {
  if (al_is_null(lds)) {
    return al_cons(subst0, chg);
  } else {
    const auto bn = al_head(lds);
    const auto hit = al_has(subst, bn);
    const auto cur = al_if(al_truthy(hit), [&]() { return xa_air_sroa_vname(al_get(subst, bn)); }, [&]() { return bn; });
    const auto cr0 = al_if(al_truthy(hit), [&]() { return al_list(bn); }, [&]() { return nullptr; });
    const auto res = xa_air_sroa_bx_walk(cur, vt, blocks, subst, nullptr, nullptr, cr0, AlMap{}, int64_t{0});
    const auto cr = al_nth(int64_t{2}, res);
    if (al_is_pair(cr) &&
      (!(al_truthy(xa_air_sroa_bx_win_ok_p(al_nth(int64_t{0}, res), al_nth(int64_t{1}, res)))))) {
      return xa_air_sroa_bx_check_loads(
        al_tail(lds),
        vt,
        blocks,
        subst,
        al_del(subst0, al_head(cr)),
        true
      );
    } else {
      return xa_air_sroa_bx_check_loads(al_tail(lds), vt, blocks, subst, subst0, chg);
    }
  }
}

/// Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
/// `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
[[nodiscard]] AlVal xa_air_sroa_bx_prune_loop(auto lds, auto vt, auto blocks, auto subst0) {
  const auto subst = xa_air_sroa_bx_flatten(al_map_keys(subst0), subst0, AlMap{});
  const auto chk = xa_air_sroa_bx_check_loads(lds, vt, blocks, subst, subst0, nullptr);
  if (al_truthy(al_tail(chk))) {
    return xa_air_sroa_bx_prune_loop(lds, vt, blocks, al_head(chk));
  } else {
    return subst;
  }
}

/// Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
/// through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
[[nodiscard]] AlVal xa_air_sroa_bx_prune_loads(auto blocks, auto nb, auto vt, auto subst0) {
  if ((al_len(subst0) == int64_t{0}) || (!al_is_map(vt))) {
    return xa_air_sroa_bx_flatten(al_map_keys(subst0), subst0, AlMap{});
  } else {
    const auto lds = xa_air_sroa_bx_loads(blocks, int64_t{0}, nb, nullptr);
    if (al_is_null(lds)) {
      return xa_air_sroa_bx_flatten(al_map_keys(subst0), subst0, AlMap{});
    } else {
      return xa_air_sroa_bx_prune_loop(lds, vt, blocks, subst0);
    }
  }
}

/// Remaining use count of `nm` in `cnt` (0 when absent).
[[nodiscard]] AlVal xa_air_sroa_bx_nuse(auto nm, auto cnt) {
  const auto c = al_get(cnt, nm);
  if (al_is_null(c)) {
    return int64_t{0};
  } else {
    return c;
  }
}

/// Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included).
[[nodiscard]] AlVal xa_air_sroa_bx_count_ops(auto ops, auto subst, auto cnt) {
  if (al_is_null(ops)) {
    return cnt;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      const auto nm = xa_air_sroa_vname(xa_air_sroa_resolve(op, subst, int64_t{64}));
      return xa_air_sroa_bx_count_ops(
        al_tail(ops),
        subst,
        al_if(al_is_null(nm), [&]() { return cnt; }, [&]() { return al_put(cnt, nm, al_fx_add(xa_air_sroa_bx_nuse(nm, cnt), int64_t{1})); })
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_bx_count_ops(
        xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)),
        subst,
        cnt
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_bx_count_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), subst, cnt);
    } else {
      return xa_air_sroa_bx_count_ops(al_tail(ops), subst, cnt);
    }
  }
}

/// Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
/// reads its new operand.
[[nodiscard]] AlVal xa_air_sroa_bx_inst_args(auto ins, auto d0, auto ctx) {
  const auto w = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{5}, ctx), d0); });
  if (al_is_null(w)) {
    return xa_air_inst_args(ins);
  } else {
    return al_list(al_list(al_sym("var"), w));
  }
}

/// Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results).
[[nodiscard]] AlVal xa_air_sroa_bx_count_insts(auto insts, auto i, auto n, auto ctx, auto subst, auto dd, auto cnt) {
  if (i >= n) {
    return cnt;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    return xa_air_sroa_bx_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ctx,
      subst,
      dd,
      al_if(((!al_is_null(d0)) && al_has(dd, d0)), [&]() { return cnt; }, [&]() { return xa_air_sroa_bx_count_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), subst, cnt); })
    );
  }
}

/// Use counts after substitution over all blocks, terminators included.
[[nodiscard]] AlVal xa_air_sroa_bx_count(auto blocks, auto b, auto nb, auto ctx, auto subst, auto dd, auto cnt) {
  if (b >= nb) {
    return cnt;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto c1 = xa_air_sroa_bx_count_insts(insts, int64_t{0}, al_len(insts), ctx, subst, dd, cnt);
    const auto term = xa_air_blk_term(blk);
    return xa_air_sroa_bx_count(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      ctx,
      subst,
      dd,
      al_if(al_is_null(term), [&]() { return c1; }, [&]() { return xa_air_sroa_bx_count_ops(xa_air_term_args(term), subst, c1); })
    );
  }
}

/// Substituted operand name of a box or unbox `nm` after the rewrite.
[[nodiscard]] AlVal xa_air_sroa_bx_src(auto nm, auto ctx, auto subst) {
  const auto s = [&]() -> AlVal {
    if (al_has(al_nth(int64_t{0}, ctx), nm)) {
      return al_get(al_nth(int64_t{0}, ctx), nm);
    } else if (al_has(al_nth(int64_t{5}, ctx), nm)) {
      return al_get(al_nth(int64_t{5}, ctx), nm);
    } else {
      return al_get(al_nth(int64_t{1}, ctx), nm);
    }
  }();
  if (al_is_null(s)) {
    return nullptr;
  } else {
    return xa_air_sroa_vname(xa_air_sroa_resolve(al_list(al_sym("var"), s), subst, int64_t{64}));
  }
}

/// True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted.
[[nodiscard]] AlVal xa_air_sroa_bx_deletable_p(auto nm, auto ctx, auto subst, auto dd) {
  return al_and(
    (!al_is_null(nm)),
    [&]() -> AlVal {
      return al_and(
        (!(al_has(dd, nm))),
        [&]() -> AlVal {
          return al_or(
            al_has(al_nth(int64_t{0}, ctx), nm),
            [&]() -> AlVal {
              return al_and(
                al_has(al_nth(int64_t{1}, ctx), nm),
                [&]() -> AlVal {
                  return xa_air_sroa_bx_proven_p(xa_air_sroa_bx_src(nm, ctx, subst), ctx);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// The names among `ks` that are deletable and have no uses left in `cnt`.
[[nodiscard]] AlVal xa_air_sroa_bx_dead_seeds(auto ks, auto ctx, auto subst, auto dd, auto cnt, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if ((xa_air_sroa_bx_nuse(al_head(ks), cnt) == int64_t{0}) &&
    al_truthy(xa_air_sroa_bx_deletable_p(al_head(ks), ctx, subst, dd))) {
    return xa_air_sroa_bx_dead_seeds(al_tail(ks), ctx, subst, dd, cnt, al_cons(al_head(ks), acc));
  } else {
    return xa_air_sroa_bx_dead_seeds(al_tail(ks), ctx, subst, dd, cnt, acc);
  }
}

/// Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
/// is left deletable and unused. Returns the deleted set.
[[nodiscard]] AlVal xa_air_sroa_bx_dead(auto work, auto ctx, auto subst, auto dd, auto cnt) {
  if (al_is_null(work)) {
    return dd;
  } else if (al_has(dd, al_head(work))) {
    return xa_air_sroa_bx_dead(al_tail(work), ctx, subst, dd, cnt);
  } else {
    const auto nm = al_head(work);
    const auto dd1 = al_put(dd, nm, true);
    const auto s = xa_air_sroa_bx_src(nm, ctx, subst);
    const auto c1 = al_if(al_is_null(s), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(xa_air_sroa_bx_nuse(s, cnt), int64_t{1}); });
    return xa_air_sroa_bx_dead(
      [&]() -> AlVal {
        if ((c1 == int64_t{0}) &&
          (!al_is_null(s)) &&
          al_truthy(xa_air_sroa_bx_deletable_p(s, ctx, subst, dd1))) {
          return al_cons(s, al_tail(work));
        } else {
          return al_tail(work);
        }
      }(),
      ctx,
      subst,
      dd1,
      al_if(al_is_null(s), [&]() { return cnt; }, [&]() { return al_put(cnt, s, al_if((c1 < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return c1; })); })
    );
  }
}

/// The deleted set: every substituted name, then the boxes and unboxes left without uses.
[[nodiscard]] AlVal xa_air_sroa_bx_dels(auto blocks, auto nb, auto ctx, auto subst) {
  const auto del0 = xa_air_sroa_bx_flat_put(al_map_keys(subst), true, AlMap{});
  const auto cnt = xa_air_sroa_bx_count(blocks, int64_t{0}, nb, ctx, subst, del0, AlMap{});
  const auto ks = xa_append_fast(
    al_map_keys(al_nth(int64_t{0}, ctx)),
    al_map_keys(al_nth(int64_t{1}, ctx))
  );
  return xa_air_sroa_bx_dead(
    xa_air_sroa_bx_dead_seeds(ks, ctx, subst, del0, cnt, nullptr),
    ctx,
    subst,
    del0,
    cnt
  );
}

/// Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
/// (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
[[nodiscard]] AlVal xa_air_sroa_bx_rw_insts(auto insts, auto i, auto n, auto ctx, auto tb, auto dd, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto re = ((!al_is_null(d0)) && al_has(al_nth(int64_t{5}, ctx), d0));
    return xa_air_sroa_bx_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ctx,
      tb,
      dd,
      [&]() -> AlVal {
        if ((!al_is_null(d0)) && al_has(dd, d0)) {
          return acc;
        } else {
          return al_cons(xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_sroa_subst_ops(xa_air_sroa_bx_inst_args(ins, d0, ctx), tb, nullptr),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            al_if(al_truthy(re), [&]() { return xa_air_opt_attrs_del(xa_air_inst_attrs(ins), "k0"); }, [&]() { return xa_air_inst_attrs(ins); })
          ), acc);
        }
      }()
    );
  }
}

/// Rewrites every block under the plan `tb`.
[[nodiscard]] AlVal xa_air_sroa_bx_rw_blocks(auto blocks, auto b, auto nb, auto ctx, auto tb, auto dd, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto nterm = [&]() -> AlVal {
      if (al_is_null(term)) {
        return term;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(term),
          xa_air_sroa_subst_ops(xa_air_term_args(term), tb, nullptr),
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        );
      }
    }();
    return xa_air_sroa_bx_rw_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      ctx,
      tb,
      dd,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_sroa_bx_rw_insts(insts, int64_t{0}, al_len(insts), ctx, tb, dd, nullptr),
        nterm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
/// `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
/// proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
/// through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
[[nodiscard]] AlVal xa_air_sroa_bx_apply(auto fn, auto blocks, auto nb, auto sc) {
  const auto us = xa_air_sroa_bx_uses(
    blocks,
    int64_t{0},
    nb,
    al_nth(int64_t{5}, sc),
    al_cons(AlMap{}, AlMap{})
  );
  const auto bad = xa_air_sroa_bx_close(
    xa_air_sroa_bx_seeds(al_map_keys(al_tail(us)), al_head(us), nullptr),
    nullptr,
    al_head(us),
    al_tail(us)
  );
  const auto fs = xa_air_opt_edge_fed_params(blocks, nb, al_nth(int64_t{5}, sc), al_nth(int64_t{3}, sc));
  const auto ctx0 = al_list(
    al_nth(int64_t{0}, sc),
    al_nth(int64_t{1}, sc),
    al_nth(int64_t{2}, sc),
    fs,
    al_nth(int64_t{5}, sc),
    AlMap{},
    al_nth(int64_t{6}, sc)
  );
  const auto pu = xa_air_sroa_bx_plan_ub(al_map_keys(al_nth(int64_t{1}, sc)), ctx0, AlMap{}, AlMap{});
  const auto ctx = al_list(
    al_nth(int64_t{0}, sc),
    al_nth(int64_t{1}, sc),
    al_nth(int64_t{2}, sc),
    fs,
    al_nth(int64_t{5}, sc),
    al_tail(pu),
    al_nth(int64_t{6}, sc)
  );
  const auto subst0 = xa_air_sroa_bx_plan_bx(al_map_keys(al_nth(int64_t{0}, sc)), ctx, bad, al_head(pu));
  const auto subst = xa_air_sroa_bx_prune_loads(blocks, nb, xa_air_fn_valtbl(fn), subst0);
  const auto dd = xa_air_sroa_bx_dels(blocks, nb, ctx, subst);
  if ((al_len(dd) == int64_t{0}) && (al_len(al_tail(pu)) == int64_t{0})) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_sroa_bx_rw_blocks(
        blocks,
        int64_t{0},
        nb,
        ctx,
        al_list(AlMap{}, subst, AlMap{}, AlMap{}, AlMap{}, nullptr),
        dd,
        nullptr
      )
    );
  }
}

/// True when an instruction of `insts` from `i` is an `h.f64.box`.
[[nodiscard]] AlVal xa_air_sroa_bx_has_box_insts(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "h.f64.box")) {
    return true;
  } else {
    return xa_air_sroa_bx_has_box_insts(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan).
[[nodiscard]] AlVal xa_air_sroa_bx_has_box_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_bx_has_box_insts(insts, int64_t{0}, al_len(insts));
  }())) {
    return true;
  } else {
    return xa_air_sroa_bx_has_box_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
/// the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
/// or nil.
[[nodiscard]] AlVal xa_air_sroa_bx_raw_box_op(auto insts, int64_t i, int64_t n, auto uses) {
  if (al_fx_add(i, int64_t{2}) >= n) {
    return nullptr;
  } else {
    const auto a = al_vec_ref(insts, i);
    const auto s = al_vec_ref(insts, al_fx_add(i, int64_t{1}));
    const auto t2 = al_vec_ref(insts, al_fx_add(i, int64_t{2}));
    const auto aa = xa_air_inst_args(a);
    const auto sa = xa_air_inst_args(s);
    const auto ta = xa_air_inst_args(t2);
    const auto p = xa_air_sroa_dst1(a);
    if ((!al_is_null(p)) &&
      al_equal(al_str(xa_air_inst_op(a)), "l.alloc") &&
      al_equal(xa_air_sroa_imm_int(al_nth(int64_t{0}, aa)), int64_t{16}) &&
      al_equal(xa_air_sroa_imm_int(al_nth(int64_t{1}, aa)), int64_t{4312}) &&
      (xa_air_ipa_get_cnt(uses, p) == int64_t{2}) &&
      al_equal(al_str(xa_air_inst_op(s)), "l.store") &&
      (xa_list_len(sa) == int64_t{4}) &&
      al_equal(xa_air_sroa_imm_type(al_nth(int64_t{0}, sa)), "f64") &&
      al_equal(xa_air_sroa_vname(al_nth(int64_t{1}, sa)), p) &&
      al_equal(xa_air_sroa_imm_int(al_nth(int64_t{2}, sa)), int64_t{8}) &&
      al_equal(al_str(xa_air_inst_op(t2)), "l.tag") &&
      (!al_is_null(xa_air_sroa_dst1(t2))) &&
      (xa_list_len(ta) == int64_t{2}) &&
      al_equal(xa_air_sroa_vname(al_nth(int64_t{0}, ta)), p) &&
      al_equal(xa_air_sroa_imm_int(al_nth(int64_t{1}, ta)), int64_t{5})) {
      return al_nth(int64_t{3}, sa);
    } else {
      return nullptr;
    }
  }
}

/// Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
/// `(insts-rev . changed)`.
[[nodiscard]] AlVal xa_air_sroa_bx_canon_insts(auto insts, int64_t i, int64_t n, auto uses, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(acc, chg);
  } else {
    const auto x = xa_air_sroa_bx_raw_box_op(insts, i, n, uses);
    if (al_is_null(x)) {
      return xa_air_sroa_bx_canon_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        uses,
        al_cons(al_vec_ref(insts, i), acc),
        chg
      );
    } else {
      const auto t2 = al_vec_ref(insts, al_fx_add(i, int64_t{2}));
      return xa_air_sroa_bx_canon_insts(
        insts,
        al_fx_add(i, int64_t{3}),
        n,
        uses,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(t2),
          "h.f64.box",
          al_list(x),
          al_list(al_list("kind", "f64")),
          xa_air_inst_src(t2),
          nullptr
        ), acc),
        true
      );
    }
  }
}

/// Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds.
[[nodiscard]] AlVal xa_air_sroa_bx_canon_blks(auto blocks, int64_t b, int64_t nb, auto uses, auto acc, auto chg) {
  if (b >= nb) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_sroa_bx_canon_insts(insts, int64_t{0}, al_len(insts), uses, nullptr, nullptr);
    return xa_air_sroa_bx_canon_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      uses,
      al_cons([&]() -> AlVal {
        if (al_truthy(al_tail(r))) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(al_reverse(al_head(r))),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them.
[[nodiscard]] AlVal xa_air_sroa_bx_canon(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto r = xa_air_sroa_bx_canon_blks(
    blocks,
    int64_t{0},
    nb,
    xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{}),
    nullptr,
    nullptr
  );
  if (al_is_null(r)) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(fn, r);
  }
}

/// f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
/// raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
/// arena region or a handler block, or nothing changes.
[[nodiscard]] AlVal xa_air_sroa_bx_fn(auto fn0, auto dk) {
  const auto fn = xa_air_sroa_bx_canon(fn0);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (!(al_truthy(xa_air_sroa_bx_has_box_p(blocks, int64_t{0}, nb)))) {
    return fn0;
  } else {
    const auto sc = xa_air_sroa_bx_scan(
      blocks,
      int64_t{0},
      nb,
      dk,
      al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}, nullptr, AlMap{}),
      AlMap{}
    );
    if ((al_len(al_nth(int64_t{0}, sc)) == int64_t{0}) || al_truthy(al_nth(int64_t{4}, sc))) {
      return fn0;
    } else {
      return xa_air_sroa_bx_apply(fn, blocks, nb, sc);
    }
  }
}

/// Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
/// function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
[[nodiscard]] AlVal xa_air_ipa_st_src_a() {
  const auto lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto nolo = "    (attrs (effects read write alloc move hp trap div))\n";
  return al_cat("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n", lo, "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n", "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n", "    (block bd ()\n      (= (iv val) (l.fix.word i))\n", "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n", "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n", "    (block ex ()\n      (ret a)))\n", "  (func hof_bad_arity ((f val) (a val)) -> (val)\n", lo, "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n", "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n", "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n", "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n", "      (= (y val) (h.fx.add a m))\n      (ret y)))\n", "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n", "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val))\n      (ret a)))\n", "  (func call_hof_cap ((n i64) (k val)) -> (val)\n", lo, "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n", "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n", "  (func call_hof_fn ((n i64)) -> (val)\n", lo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_noattr ((n i64)) -> (val)\n", nolo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_arity ((a val)) -> (val)\n", lo, "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n", "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n");
}

/// Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
/// returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
[[nodiscard]] AlVal xa_air_ipa_st_src_b() {
  const auto lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto nolo = "    (attrs (effects read write alloc move hp trap div))\n";
  return al_cat("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n", "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n", "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n", "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func mk_pair_loop ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n", "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n", "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n", "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n", "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n", "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n", "  (func use_pt ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n", "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n", "  (func use_pair ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n", "      (= (x val) (h.car r))\n      (ret x)))\n", "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n", "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n", nolo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n", "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n");
}

/// Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
/// mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
/// fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
[[nodiscard]] AlVal xa_air_ipa_selftest() {
  const auto pr = xa_air_parse_str(al_cat("(air-module st_ipa\n", al_cat(xa_air_ipa_st_src_a(), xa_air_ipa_st_src_b())));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("ipa-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto f1 = xa_air_ipa_spec_hof(xa_air_mod_funcs(m0), AlMap{});
    const auto f2 = xa_air_ipa_ret_sroa(f1, AlMap{});
    const auto f3 = xa_air_sroa_st_map(f2, nullptr);
    const auto m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f3, xa_air_mod_attrs(m0));
    const auto v0 = xa_air_verify_mod(m0);
    const auto v1 = xa_air_verify_mod(m);
    const auto h1 = xa_air_opt_licm_st_find_fn(m, "__ipa_hof_1");
    const auto l0 = xa_air_opt_licm_st_find_fn(m, "__ipa_lam_0");
    const auto r0 = xa_air_opt_licm_st_find_fn(m, "__ipa_ret_0");
    const auto ma = xa_air_ipa_clone_attrs(
      al_list("entry"),
      al_list("loop-opt", "no-loop-vec", "acr-preempt"),
      "orig_fn"
    );
    const auto bm = xa_air_ipa_drop_bmask(
      al_list(al_list("bmask", int64_t{3}), al_list("pure", true)),
      nullptr
    );
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "ipa-fixture-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "ipa-out-verify"),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "call_hof_cap", "h.clo.new") == int64_t{0}),
          "ipa-hof-cap-clo-gone"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "call_hof_fn", "h.clo.new") == int64_t{0}),
          "ipa-hof-fn-clo-gone"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "__ipa_hof_1", "call.rt") == int64_t{0}),
          "ipa-hof-spec1-direct"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "__ipa_hof_2", "call.rt") == int64_t{0}),
          "ipa-hof-spec2-direct"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "call_hof_noattr", "h.clo.new") == int64_t{1}),
          "ipa-hof-noattr-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "call_hof_arity", "h.clo.new") == int64_t{1}),
          "ipa-hof-wrong-arity-kept"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "use_pt", "l.alloc") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "__ipa_ret_0", "l.alloc") == int64_t{0})),
          "ipa-ret-pt-zero-alloc"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "use_pair", "h.cons") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "__ipa_ret_1", "h.cons") == int64_t{0})),
          "ipa-ret-pair-zero-alloc"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "use_pt_esc", "l.alloc") == int64_t{0}),
          "ipa-ret-esc-not-rewritten"
        ),
        xa_air_opt_licm_st_check(
          al_eq(xa_air_opt_licm_st_find_fn(m, "use_pt_noattr"), xa_air_opt_licm_st_find_fn(m0, "use_pt_noattr")),
          "ipa-ret-noattr-untouched"
        ),
        xa_air_opt_licm_st_check(
          al_is_null(xa_air_opt_licm_st_find_fn(m, "__ipa_ret_2")),
          "ipa-ret-mixed-not-cloned"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(h1)) &&
            al_equal(xa_air_v_get_attr(xa_air_fn_attrs(h1), "ipa-owner"), al_cons(true, "hof_loop")) &&
            (!al_is_null(l0)) &&
            al_equal(xa_air_v_get_attr(xa_air_fn_attrs(l0), "ipa-owner"), al_cons(true, "lam_cap")) &&
            (!al_is_null(r0)) &&
            al_equal(xa_air_v_get_attr(xa_air_fn_attrs(r0), "ipa-owner"), al_cons(true, "mk_pt_loop"))),
          "ipa-owner-attrs"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            xa_air_opt_licm_tag_p(ma, "loop-opt"),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_tag_p(ma, "no-loop-vec"),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_licm_tag_p(ma, "acr-preempt"),
                    [&]() -> AlVal {
                      return ((!(al_truthy(xa_air_opt_licm_tag_p(ma, "entry")))) &&
                        al_equal(xa_air_v_get_attr(ma, "ipa-owner"), al_cons(true, "orig_fn")));
                    }
                  );
                }
              );
            }
          ),
          "ipa-clone-mode-attrs"
        ),
        xa_air_opt_licm_st_check(
          (al_is_null(xa_air_v_get_attr(bm, "bmask")) &&
            (!(al_is_null(xa_air_v_get_attr(bm, "pure"))))),
          "ipa-drop-bmask"
        )
      ),
      xa_air_ipa_ret_selftest()
    );
  }
}

/// Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
/// `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
/// skip every other block, so walking only these finds the same first match without per-block name-clash scans.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_split_cands(auto rpo, auto blocks, auto preds, auto in_m, auto out_m, auto blkidx, auto info, auto acc) {
  if (al_is_null(rpo)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(rpo);
    const auto st = al_get(in_m, b);
    const auto ps = al_get(preds, b);
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto ok = ((!(b == int64_t{0})) &&
      (!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{0}, st)))) &&
      (!(al_eq(ps, al_sym("handler")))) &&
      al_is_pair(ps) &&
      al_is_pair(al_tail(ps)) &&
      (al_len(xa_air_blk_insts(blk)) <= int64_t{8}) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (!(al_is_null(xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, nullptr, nullptr)))));
    return xa_air_opt_l_sbpos_split_cands(
      al_tail(rpo),
      blocks,
      preds,
      in_m,
      out_m,
      blkidx,
      info,
      al_if(al_truthy(ok), [&]() { return al_cons(b, acc); }, [&]() { return acc; })
    );
  }
}

/// Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules).
[[nodiscard]] AlVal xa_air_opt_par_any_loop_opt_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy(xa_air_ipa_loop_opt_p(al_head(fns)))) {
    return true;
  } else {
    return xa_air_opt_par_any_loop_opt_p(al_tail(fns));
  }
}

/// Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`.
// local
[[nodiscard]] AlVal xa_air_opt_par_merge_idx2(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(a)) <= al_head(al_head(b))) {
    return xa_air_opt_par_merge_idx2(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_opt_par_merge_idx2(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge.
// local
[[nodiscard]] AlVal xa_air_opt_par_pass_idx(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_air_opt_par_pass_idx(
      al_tail(al_tail(runs)),
      al_cons(xa_air_opt_par_merge_idx2(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k).
[[nodiscard]] AlVal xa_air_opt_par_merge_runs_idx(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_opt_par_merge_runs_idx(xa_air_opt_par_pass_idx(runs, nullptr));
  }
}

/// Split list into singleton runs for bottom-up `idx`-ascending merge sort.
// local
[[nodiscard]] AlVal xa_air_opt_par_singletons(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_par_singletons(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`.
// local
[[nodiscard]] AlVal xa_air_opt_par_isort_asc(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_air_opt_par_merge_runs_idx(xa_air_opt_par_singletons(xs, nullptr));
  }
}

/// Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge.
// local
[[nodiscard]] AlVal xa_air_opt_par_sort_buckets(auto buckets, auto acc) {
  if (al_is_null(buckets)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_par_sort_buckets(
      al_tail(buckets),
      al_cons(xa_air_opt_par_isort_asc(al_head(buckets)), acc)
    );
  }
}

/// Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
/// with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
[[nodiscard]] AlVal xa_air_opt_par_lpt_buckets(auto witems, int64_t nchunks) {
  return xa_air_opt_par_sort_buckets(xa_air_lpt_partition(witems, nchunks), nullptr);
}

/// Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`.
// local
[[nodiscard]] AlVal xa_air_opt_par_collect_res(auto res_vec, int64_t i, int64_t n, auto chg, auto runs) {
  if (i >= n) {
    return al_cons(chg, al_reverse(runs));
  } else {
    const auto r = al_vec_ref(res_vec, i);
    const auto ps = al_tail(r);
    return xa_air_opt_par_collect_res(
      res_vec,
      al_fx_add(i, int64_t{1}),
      n,
      al_or(chg, [&]() -> AlVal { return al_head(r); }),
      al_if(al_is_null(ps), [&]() { return runs; }, [&]() { return al_cons(ps, runs); })
    );
  }
}

/// Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`.
[[nodiscard]] AlVal xa_air_opt_par_merge_res(auto res_vec) {
  const auto c = xa_air_opt_par_collect_res(res_vec, int64_t{0}, al_len(res_vec), nullptr, nullptr);
  return al_cons(al_head(c), xa_air_opt_par_merge_runs_idx(al_tail(c)));
}

/// Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order.
[[nodiscard]] AlVal xa_air_opt_par_strip_idx(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_par_strip_idx(al_tail(pairs), al_cons(al_tail(al_head(pairs)), acc));
  }
}

/// Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`.
[[nodiscard]] AlVal xa_air_opt_par_tag_all(auto fns, int64_t idx, auto acc, int64_t tw) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(acc), idx, tw);
  } else {
    const auto fn = al_head(fns);
    const auto w = xa_air_hfn_weight(fn);
    return xa_air_opt_par_tag_all(
      al_tail(fns),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(w, al_cons(idx, fn)), acc),
      al_fx_add(tw, w)
    );
  }
}

/// Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`.
[[nodiscard]] AlVal xa_air_opt_par_mk_tasks(auto buckets, auto sh, auto acc) {
  if (al_is_null(buckets)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_par_mk_tasks(
      al_tail(buckets),
      sh,
      al_cons(al_cons(al_head(buckets), sh), acc)
    );
  }
}

/// Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs.
// local
[[nodiscard]] AlVal xa_air_opt_par_h_loop(auto items, auto dk, auto literals, auto acc, auto chg) {
  if (al_is_null(items)) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto fn = al_tail(it);
    const auto nfn = xa_air_opt_h_fn_dk_lit(fn, dk, literals);
    return xa_air_opt_par_h_loop(
      al_tail(items),
      dk,
      literals,
      al_cons(al_cons(al_head(it), nfn), acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// `pmap-vec` worker for per-function AIR-H optimization.
[[nodiscard]] AlVal xa_air_opt_par_h_worker(auto task) {
  const auto sh = al_tail(task);
  return xa_air_opt_par_h_loop(al_head(task), al_head(sh), al_tail(sh), nullptr, nullptr);
}

/// Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`).
[[nodiscard]] AlVal xa_air_opt_par_h_fns_opts(auto fns, auto literals, auto dk, int64_t min_n, int64_t min_w) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto tg = xa_air_opt_par_tag_all(fns, int64_t{0}, nullptr, int64_t{0});
    const auto n = al_nth(int64_t{1}, tg);
    const auto tw = al_nth(int64_t{2}, tg);
    if ((n < min_n) || (tw < min_w)) {
      return xa_air_opt_h_fns_loop(fns, literals, dk, nullptr);
    } else {
      const auto buckets = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), xa_air_choose_nchunks(n, nullptr));
      const auto tasks = xa_air_opt_par_mk_tasks(buckets, al_cons(dk, literals), nullptr);
      const auto m = xa_air_opt_par_merge_res(al_pmap(xa_air_opt_par_h_worker, tasks));
      if (al_truthy(al_head(m))) {
        return xa_air_opt_par_strip_idx(al_tail(m), nullptr);
      } else {
        return fns;
      }
    }
  }
}

/// Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight).
[[nodiscard]] AlVal xa_air_opt_par_h_fns(auto fns, auto literals, auto dk) {
  return xa_air_opt_par_h_fns_opts(fns, literals, dk, int64_t{24}, int64_t{200});
}

/// Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs.
// local
[[nodiscard]] AlVal xa_air_opt_par_l_loop(auto items, auto acc, auto chg) {
  if (al_is_null(items)) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto fn = al_tail(it);
    const auto nfn = xa_air_opt_l_fn(fn);
    return xa_air_opt_par_l_loop(
      al_tail(items),
      al_cons(al_cons(al_head(it), nfn), acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload).
[[nodiscard]] AlVal xa_air_opt_par_l_worker(auto bucket) {
  return xa_air_opt_par_l_loop(bucket, nullptr, nullptr);
}

/// Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`).
[[nodiscard]] AlVal xa_air_opt_par_l_fns_opts(auto fns, int64_t min_n, int64_t min_w) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto tg = xa_air_opt_par_tag_all(fns, int64_t{0}, nullptr, int64_t{0});
    const auto n = al_nth(int64_t{1}, tg);
    const auto tw = al_nth(int64_t{2}, tg);
    if ((n < min_n) || (tw < min_w)) {
      return xa_air_opt_l_fns_loop(fns, nullptr);
    } else {
      const auto buckets = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), xa_air_choose_nchunks(n, nullptr));
      const auto m = xa_air_opt_par_merge_res(al_pmap(xa_air_opt_par_l_worker, xa_air_list_to_vec(buckets)));
      if (al_truthy(al_head(m))) {
        return xa_air_opt_par_strip_idx(al_tail(m), nullptr);
      } else {
        return fns;
      }
    }
  }
}

/// Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight).
[[nodiscard]] AlVal xa_air_opt_par_l_fns(auto fns) {
  return xa_air_opt_par_l_fns_opts(fns, int64_t{24}, int64_t{200});
}

/// Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`).
// local
[[nodiscard]] AlVal xa_air_opt_par_has_tc_site_p(auto blocks, int64_t b, int64_t nb, auto cand_map, auto self) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto cn = [&]() -> AlVal {
      if ((!al_is_null(term)) &&
        al_truthy([&]() -> AlVal {
          const auto op = al_str(xa_air_term_op(term));
          return (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
        }())) {
        return xa_air_v_callee_name(xa_air_term_args(term));
      } else {
        return nullptr;
      }
    }();
    if (al_is_str(cn) && (!(al_equal(cn, self))) && al_has(cand_map, cn)) {
      return true;
    } else {
      return xa_air_opt_par_has_tc_site_p(blocks, al_fx_add(b, int64_t{1}), nb, cand_map, self);
    }
  }
}

/// Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses).
// local
[[nodiscard]] AlVal xa_air_opt_par_tcd_fast_loop(auto fns, auto orig, auto cand_map, auto acc, auto chg) {
  if (al_is_null(fns)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nfn = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_par_has_tc_site_p(
        blks,
        int64_t{0},
        al_len(blks),
        cand_map,
        xa_air_fn_name(fn)
      ))) {
        return xa_air_opt_h_tc_devirt_fn(fn, cand_map);
      } else {
        return fn;
      }
    }();
    return xa_air_opt_par_tcd_fast_loop(
      al_tail(fns),
      orig,
      cand_map,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// Fast sparse tailcall-devirt driver preserving list identity when unchanged.
[[nodiscard]] AlVal xa_air_opt_par_tc_devirt_fns(auto fns, auto orig, auto cand_map) {
  return xa_air_opt_par_tcd_fast_loop(fns, orig, cand_map, nullptr, nullptr);
}

/// Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site.
// local
[[nodiscard]] AlVal xa_air_opt_par_has_kclo_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_equal(op, "call.clo") ||
      (al_equal(op, "call.rt") &&
        al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_b_funcall"))) {
      return true;
    } else {
      return xa_air_opt_par_has_kclo_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site.
// local
[[nodiscard]] AlVal xa_air_opt_par_has_kclo_blks_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_term_op(term); });
    if (al_equal(top, "tailcall.clo") ||
      ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_equal(xa_air_term_attrs(term), sexp(sexp("ret-guard", "any")))) ||
      al_truthy(xa_air_opt_par_has_kclo_insts_p(insts, int64_t{0}, al_len(insts)))) {
      return true;
    } else {
      return xa_air_opt_par_has_kclo_blks_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site.
// local
[[nodiscard]] AlVal xa_air_opt_par_kclo_fast_loop(auto funcs, auto orig, auto targets, auto acc, auto chg) {
  if (al_is_null(funcs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(funcs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nfn = al_if(al_truthy(xa_air_opt_par_has_kclo_blks_p(blks, int64_t{0}, al_len(blks))), [&]() { return xa_air_opt_h_known_clo_fn(fn, targets); }, [&]() { return fn; });
    return xa_air_opt_par_kclo_fast_loop(
      al_tail(funcs),
      orig,
      targets,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// Fast sparse known-closure driver preserving list identity when unchanged.
[[nodiscard]] AlVal xa_air_opt_par_known_clo_fns(auto funcs, auto targets) {
  return xa_air_opt_par_kclo_fast_loop(funcs, funcs, targets, nullptr, nullptr);
}

/// Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction.
// local
[[nodiscard]] AlVal xa_air_opt_par_any_sroa_clo_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto fn = al_head(fns);
    return al_and(
      xa_air_ipa_loop_opt_p(fn),
      [&]() -> AlVal {
        return xa_air_ipa_blks_clo_new_p(
          xa_air_fn_blocks(fn),
          int64_t{0},
          al_len(xa_air_fn_blocks(fn))
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_opt_par_any_sroa_clo_p(al_tail(fns));
  }
}

/// Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure.
[[nodiscard]] AlVal xa_air_opt_par_sroa_clo_fns(auto fns, auto dk) {
  if (!al_truthy(xa_air_opt_par_any_sroa_clo_p(fns))) {
    return fns;
  } else {
    return xa_air_sroa_clo_fns_loop(
      fns,
      fns,
      xa_air_sroa_fn_map(fns, AlMap{}),
      al_if(al_is_null(dk), [&]() { return AlMap{}; }, [&]() { return dk; }),
      nullptr,
      nullptr
    );
  }
}

/// Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes.
[[nodiscard]] AlVal xa_air_opt_par_det_check_str(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cat("ERR:parse:", al_str(al_tail(pr)));
  } else {
    const auto hmod = al_tail(pr);
    const auto mname = xa_air_mod_name(hmod);
    const auto mdata = xa_air_mod_data(hmod);
    const auto mattrs = xa_air_mod_attrs(hmod);
    const auto dk = xa_air_h2l_build_data_kinds(mdata, AlMap{});
    const auto kinds = xa_air_opt_h_inline_build_data_kinds(mdata, AlMap{});
    const auto lits = al_get(kinds, al_sym("literal-vecs"));
    const auto hfns = xa_air_mod_funcs(hmod);
    const auto hs_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, xa_air_opt_h_fns_loop(hfns, lits, dk, nullptr), mattrs));
    const auto hp = xa_air_opt_par_h_fns_opts(hfns, lits, dk, int64_t{2}, int64_t{1});
    const auto hp_s = xa_air_print_mod(xa_air_mk_mod(mname, mdata, hp, mattrs));
    const auto hls_s = xa_air_print_mod(
      xa_air_mk_mod(
        mname,
        mdata,
        xa_air_opt_hl_fns_opts(hfns, dk, mdata, int64_t{999999}, int64_t{999999}),
        mattrs
      )
    );
    const auto hlp_s = xa_air_print_mod(
      xa_air_mk_mod(
        mname,
        mdata,
        xa_air_opt_hl_fns_opts(hfns, dk, mdata, int64_t{2}, int64_t{1}),
        mattrs
      )
    );
    const auto hlr = xa_air_h2l_mod(xa_air_mk_mod(mname, mdata, hp, mattrs));
    if (!(al_equal(hs_s, hp_s))) {
      return "ERR:airh-mismatch";
    } else if (!(al_equal(hls_s, hlp_s))) {
      return "ERR:hl-mismatch";
    } else if (al_truthy(xa_air_err_p(hlr))) {
      return al_cat("ERR:h2l:", al_str(al_tail(hlr)));
    } else {
      const auto lmod = al_tail(hlr);
      const auto lfns = xa_air_mod_funcs(lmod);
      const auto ls_s = xa_air_print_mod(
        xa_air_mk_mod(
          xa_air_mod_name(lmod),
          xa_air_mod_data(lmod),
          xa_air_opt_l_fns_loop(lfns, nullptr),
          xa_air_mod_attrs(lmod)
        )
      );
      const auto lp_s = xa_air_print_mod(
        xa_air_mk_mod(
          xa_air_mod_name(lmod),
          xa_air_mod_data(lmod),
          xa_air_opt_par_l_fns_opts(lfns, int64_t{2}, int64_t{1}),
          xa_air_mod_attrs(lmod)
        )
      );
      if (al_equal(ls_s, lp_s)) {
        return "OK";
      } else {
        return "ERR:airl-mismatch";
      }
    }
  }
}

/// Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name.
[[nodiscard]] AlVal xa_air_opt_gvn_ref_root(auto v, auto ref_m) {
  const auto r = al_if((al_len(ref_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(ref_m, v); });
  if (al_is_null(r)) {
    return v;
  } else {
    return r;
  }
}

/// Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_ref_op(auto a, auto ref_m) {
  if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && (al_len(ref_m) > int64_t{0})) {
    const auto r = al_get(ref_m, xa_air_v_op_arg1(a));
    if (al_is_null(r)) {
      return a;
    } else {
      return al_list(al_sym("var"), r);
    }
  } else {
    return a;
  }
}

/// Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L.
[[nodiscard]] AlVal xa_air_opt_gvn_key_ref(auto op, auto args, auto attrs, auto hi, auto valtbl, auto ref_m) {
  if (al_truthy(hi) || (al_len(ref_m) == int64_t{0})) {
    return xa_air_opt_gvn_key(op, args, attrs, hi, valtbl);
  } else if (al_equal(op, "l.val.bits") && al_is_pair(args)) {
    const auto a0 = al_head(args);
    const auto na0 = xa_air_opt_gvn_ref_op(al_head(args), ref_m);
    return xa_air_opt_gvn_key(
      op,
      al_if(al_eq(na0, a0), [&]() { return args; }, [&]() { return al_cons(na0, al_tail(args)); }),
      attrs,
      hi,
      valtbl
    );
  } else if ((al_equal(op, "l.load") || al_equal(op, "l.load.imm")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto b0 = al_head(al_tail(args));
    const auto nb0 = xa_air_opt_gvn_ref_op(al_head(al_tail(args)), ref_m);
    return xa_air_opt_gvn_key(
      op,
      al_if(al_eq(nb0, b0), [&]() { return args; }, [&]() { return al_cons(al_head(args), al_cons(nb0, al_tail(al_tail(args)))); }),
      attrs,
      hi,
      valtbl
    );
  } else {
    return xa_air_opt_gvn_key(op, args, attrs, hi, valtbl);
  }
}

/// Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`).
[[nodiscard]] AlVal xa_air_opt_gvn_track_vdef(auto op, auto args, auto d0, auto facts, auto valtbl, auto vstate) {
  const auto ref_m = al_nth(int64_t{0}, vstate);
  const auto vb_m = al_nth(int64_t{1}, vstate);
  const auto vt_m = al_nth(int64_t{2}, vstate);
  const auto vtst = al_nth(int64_t{3}, vstate);
  if (al_equal(op, "h.refine") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    (al_is_null(facts) ||
      ((!(al_truthy(xa_air_opt_tags_has_p(facts, "unique")))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(facts, "young")))))) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_head(args), valtbl), "val"))) {
    return al_list(
      al_put(ref_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(al_head(args)), ref_m)),
      vb_m,
      vt_m,
      vtst
    );
  } else if (al_equal(op, "l.val.bits") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_head(args), valtbl), "val"))) {
    return al_list(
      ref_m,
      al_put(vb_m, d0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(al_head(args)), ref_m)),
      vt_m,
      vtst
    );
  } else if (al_equal(op, "l.and") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_len(vb_m) > int64_t{0})) {
    const auto a = al_head(args);
    const auto b = al_head(al_tail(args));
    const auto ta = xa_air_v_op_tag(a);
    const auto tb = xa_air_v_op_tag(b);
    const auto vn = [&]() -> AlVal {
      if (al_eq(ta, al_sym("var")) &&
        al_eq(tb, al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(b), int64_t{7})) {
        return xa_air_v_op_arg1(a);
      } else if (al_eq(tb, al_sym("var")) &&
        al_eq(ta, al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(a), int64_t{7})) {
        return xa_air_v_op_arg1(b);
      } else {
        return nullptr;
      }
    }();
    const auto vr = al_if(al_is_null(vn), [&]() { return nullptr; }, [&]() { return al_get(vb_m, vn); });
    if (al_is_null(vr)) {
      return vstate;
    } else {
      return al_list(ref_m, vb_m, al_put(vt_m, d0, vr), vtst);
    }
  } else {
    return vstate;
  }
}

/// Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`.
[[nodiscard]] AlVal xa_air_opt_gvn_vpred_info(auto op, auto args, auto attrs, auto vstate) {
  if ((!al_is_null(attrs)) ||
    (!(al_equal(op, "l.eq") || al_equal(op, "l.ne"))) ||
    (!(al_is_pair(args) && al_is_pair(al_tail(args))))) {
    return nullptr;
  } else {
    const auto vb_m = al_nth(int64_t{1}, vstate);
    const auto vt_m = al_nth(int64_t{2}, vstate);
    const auto a = al_head(args);
    const auto b = al_head(al_tail(args));
    const auto ta = xa_air_v_op_tag(a);
    const auto tb = xa_air_v_op_tag(b);
    const auto vn = [&]() -> AlVal {
      if (al_eq(ta, al_sym("var")) && al_eq(tb, al_sym("imm-i"))) {
        return xa_air_v_op_arg1(a);
      } else if (al_eq(tb, al_sym("var")) && al_eq(ta, al_sym("imm-i"))) {
        return xa_air_v_op_arg1(b);
      } else {
        return nullptr;
      }
    }();
    const auto kv = [&]() -> AlVal {
      if (al_eq(ta, al_sym("var")) && al_eq(tb, al_sym("imm-i"))) {
        return xa_air_v_op_arg1(b);
      } else if (al_eq(tb, al_sym("var")) && al_eq(ta, al_sym("imm-i"))) {
        return xa_air_v_op_arg1(a);
      } else {
        return nullptr;
      }
    }();
    const auto eq_p = al_equal(op, "l.eq");
    if (al_is_null(vn) || (!al_is_int(kv)) || al_is_f64(kv)) {
      return nullptr;
    } else {
      const auto tv = al_if(((al_len(vt_m) > int64_t{0}) && (kv >= int64_t{0}) && (kv <= int64_t{7})), [&]() { return al_get(vt_m, vn); }, [&]() { return nullptr; });
      if (!al_is_null(tv)) {
        return al_list(al_sym("vtag"), tv, kv, eq_p);
      } else if ((kv == int64_t{7}) && (al_len(vb_m) > int64_t{0})) {
        const auto bv = al_get(vb_m, vn);
        if (al_is_null(bv)) {
          return nullptr;
        } else {
          return al_list(al_sym("vnil"), bv, eq_p);
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`.
[[nodiscard]] AlVal xa_air_opt_gvn_vpred_lookup(auto vinfo, auto av_m) {
  if (al_is_null(vinfo) || (al_len(av_m) == int64_t{0})) {
    return nullptr;
  } else {
    const auto kind = al_head(vinfo);
    const auto v = al_nth(int64_t{1}, vinfo);
    if (al_eq(kind, al_sym("vtag"))) {
      const auto k = al_nth(int64_t{2}, vinfo);
      const auto eq_p = al_nth(int64_t{3}, vinfo);
      const auto tk = al_get(av_m, al_cat("?vtagk:", v));
      if (al_is_pair(tk)) {
        if (al_eq((al_nth(int64_t{3}, tk) == k), eq_p)) {
          return al_sym("true");
        } else {
          return al_sym("false");
        }
      } else {
        const auto tf = al_get(av_m, al_cat("?vtag:", al_str(k), ":", v));
        if (al_is_pair(tf) && al_eq(al_nth(int64_t{3}, tf), al_sym("false"))) {
          if (al_truthy(eq_p)) {
            return al_sym("false");
          } else {
            return al_sym("true");
          }
        } else {
          return nullptr;
        }
      }
    } else {
      const auto eq_p = al_nth(int64_t{2}, vinfo);
      const auto tn = al_get(av_m, al_cat("?vnil:", v));
      if (al_is_pair(tn)) {
        if (al_eq(al_eq(al_nth(int64_t{3}, tn), al_sym("true")), eq_p)) {
          return al_sym("true");
        } else {
          return al_sym("false");
        }
      } else {
        const auto tk = al_get(av_m, al_cat("?vtagk:", v));
        if (al_is_pair(tk) && (!(al_nth(int64_t{3}, tk) == int64_t{7}))) {
          if (al_truthy(eq_p)) {
            return al_sym("false");
          } else {
            return al_sym("true");
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge.
[[nodiscard]] AlVal xa_air_opt_gvn_vpred_edge(auto av, auto vinfo, auto edge_true) {
  if (al_is_null(vinfo)) {
    return av;
  } else {
    const auto kind = al_head(vinfo);
    const auto v = al_nth(int64_t{1}, vinfo);
    if (al_eq(kind, al_sym("vtag"))) {
      const auto k = al_nth(int64_t{2}, vinfo);
      const auto is_k = al_eq(edge_true, al_nth(int64_t{3}, vinfo));
      if (al_truthy(is_k)) {
        return xa_air_opt_gvn_av_put(av, al_cat("?vtagk:", v), al_list("", "b1", nullptr, k));
      } else {
        return xa_air_opt_gvn_av_put(
          av,
          al_cat("?vtag:", al_str(k), ":", v),
          al_list("", "b1", nullptr, al_sym("false"))
        );
      }
    } else {
      const auto is_nil = al_eq(edge_true, al_nth(int64_t{2}, vinfo));
      const auto av1 = xa_air_opt_gvn_av_put(
        av,
        al_cat("?vnil:", v),
        al_list("", "b1", nullptr, (al_truthy(is_nil) ? al_sym("true") : al_sym("false")))
      );
      if (al_truthy(is_nil)) {
        return xa_air_opt_gvn_av_put(av1, al_cat("?vtagk:", v), al_list("", "b1", nullptr, int64_t{7}));
      } else {
        return av1;
      }
    }
  }
}

/// True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`).
// local
[[nodiscard]] AlVal xa_air_opt_gvn_vpred_key_p(std::string k) {
  return (al_is_str(k) &&
    (al_len(k) >= int64_t{6}) &&
    (al_at_c<0>(k) == int64_t{63}) &&
    (al_at_c<1>(k) == int64_t{118}) &&
    (((al_at_c<2>(k) == int64_t{116}) &&
        (al_at_c<3>(k) == int64_t{97}) &&
        (al_at_c<4>(k) == int64_t{103})) ||
      ((al_at_c<2>(k) == int64_t{110}) &&
        (al_at_c<3>(k) == int64_t{105}) &&
        (al_at_c<4>(k) == int64_t{108}) &&
        (al_at_c<5>(k) == int64_t{58}))));
}

/// Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges).
// local
[[nodiscard]] AlVal xa_air_opt_gvn_keep_vpreds_loop(auto ks, auto m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_air_opt_gvn_keep_vpreds_loop(
      al_tail(ks),
      m,
      al_if(al_truthy(xa_air_opt_gvn_vpred_key_p(k)), [&]() { return xa_air_opt_gvn_av_put(acc, k, al_get(m, k)); }, [&]() { return acc; })
    );
  }
}

/// Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped).
[[nodiscard]] AlVal xa_air_opt_gvn_only_vpreds(auto av) {
  const auto m = al_at_c<0>(av);
  if (al_len(m) == int64_t{0}) {
    return av;
  } else {
    return xa_air_opt_gvn_keep_vpreds_loop(al_map_keys(m), m, xa_air_opt_gvn_av_empty());
  }
}

/// True when predecessor exit state `st` represents a dead edge into block `bname`.
[[nodiscard]] AlVal xa_air_opt_gvn_edge_dead_p(auto st, auto bname) {
  return (al_is_pair(st) &&
    (al_eq(al_tail(st), al_sym("dead")) ||
      (al_is_pair(al_tail(st)) &&
        al_eq(al_head(al_tail(st)), al_sym("only")) &&
        (!(al_equal(al_tail(al_tail(st)), bname))))));
}

/// Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`.
[[nodiscard]] AlVal xa_air_opt_gvn_live_preds(auto preds, auto exit_m, auto bname, auto live, auto had_dead) {
  if (al_is_null(preds)) {
    return al_cons(live, had_dead);
  } else {
    const auto st = al_get(exit_m, al_head(preds));
    if (al_is_null(st)) {
      return al_sym("unknown");
    } else if (al_truthy(xa_air_opt_gvn_edge_dead_p(st, bname))) {
      return xa_air_opt_gvn_live_preds(al_tail(preds), exit_m, bname, live, true);
    } else {
      return xa_air_opt_gvn_live_preds(
        al_tail(preds),
        exit_m,
        bname,
        al_cons(al_head(preds), live),
        had_dead
      );
    }
  }
}

/// Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
/// supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
[[nodiscard]] AlVal xa_air_opt_gvn_in_rest(auto preds, auto exit_m, auto bname, auto av) {
  if (al_is_null(preds) || (al_len(al_at_c<0>(av)) == int64_t{0})) {
    return av;
  } else {
    const auto state = al_get(exit_m, al_head(preds));
    if (al_is_null(state)) {
      return xa_air_opt_gvn_av_empty();
    } else {
      return xa_air_opt_gvn_in_rest(
        al_tail(preds),
        exit_m,
        bname,
        xa_air_opt_gvn_av_inter(av, xa_air_opt_gvn_in_edge(state, bname))
      );
    }
  }
}

/// Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
/// exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
[[nodiscard]] bool xa_air_opt_gvn_preds_ok_p(auto preds, auto exit_m) {
  if (al_is_null(preds)) {
    return true;
  } else {
    const auto st = al_get(exit_m, al_head(preds));
    if (al_is_null(st) ||
      (((!al_is_pair(al_tail(st))) || al_eq(al_head(al_tail(st)), al_sym("only"))) &&
        (al_at_c<2>(al_head(st)) == int64_t{0}))) {
      return false;
    } else {
      return xa_air_opt_gvn_preds_ok_p(al_tail(preds), exit_m);
    }
  }
}

/// Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block.
// local
[[nodiscard]] bool xa_air_opt_gvn_any_dead_p(auto preds, auto exit_m, auto bname) {
  if (al_is_null(preds)) {
    return false;
  } else {
    const auto st = al_get(exit_m, al_head(preds));
    if ((!al_is_null(st)) && al_truthy(xa_air_opt_gvn_edge_dead_p(st, bname))) {
      return true;
    } else {
      return xa_air_opt_gvn_any_dead_p(al_tail(preds), exit_m, bname);
    }
  }
}

/// Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead.
[[nodiscard]] AlVal xa_air_opt_gvn_in_multi(auto preds, auto exit_m, auto bname) {
  if (!(xa_air_opt_gvn_any_dead_p(preds, exit_m, bname))) {
    const auto s0 = al_get(exit_m, al_head(preds));
    if (al_is_null(s0)) {
      return xa_air_opt_gvn_av_empty();
    } else if (((!al_is_pair(al_tail(s0))) || al_eq(al_head(al_tail(s0)), al_sym("only"))) &&
      (al_at_c<2>(al_head(s0)) == int64_t{0})) {
      return xa_air_opt_gvn_av_empty();
    } else if (!(xa_air_opt_gvn_preds_ok_p(al_tail(preds), exit_m))) {
      return xa_air_opt_gvn_av_empty();
    } else {
      return xa_air_opt_gvn_in_rest(al_tail(preds), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname));
    }
  } else {
    const auto lp = xa_air_opt_gvn_live_preds(preds, exit_m, bname, nullptr, nullptr);
    if (al_eq(lp, al_sym("unknown"))) {
      return xa_air_opt_gvn_av_empty();
    } else if (al_is_null(al_head(lp))) {
      return al_sym("dead");
    } else {
      const auto lps = al_head(lp);
      const auto s0 = al_get(exit_m, al_head(lps));
      const auto av0 = [&]() -> AlVal {
        if (al_is_null(al_tail(lps))) {
          return xa_air_opt_gvn_in_edge(s0, bname);
        } else if (((!al_is_pair(al_tail(s0))) || al_eq(al_head(al_tail(s0)), al_sym("only"))) &&
          (al_at_c<2>(al_head(s0)) == int64_t{0})) {
          return xa_air_opt_gvn_av_empty();
        } else if (!(xa_air_opt_gvn_preds_ok_p(al_tail(lps), exit_m))) {
          return xa_air_opt_gvn_av_empty();
        } else {
          return xa_air_opt_gvn_in_rest(al_tail(lps), exit_m, bname, xa_air_opt_gvn_in_edge(s0, bname));
        }
      }();
      if (al_truthy(al_tail(lp))) {
        return xa_air_opt_gvn_only_vpreds(av0);
      } else {
        return av0;
      }
    }
  }
}

/// True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil).
// local
[[nodiscard]] AlVal xa_air_opt_sr_kind_match_p(auto facts, auto want_str) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "kind") &&
    al_is_pair(al_tail(al_head(facts)))) {
    const auto k = al_nth(int64_t{1}, al_head(facts));
    if (al_truthy([&]() -> AlVal {
      if (al_truthy(want_str)) {
        return al_equal(k, "string");
      } else {
        return (al_equal(k, "i64-vec") ||
          al_equal(k, "f64-vec") ||
          al_equal(k, "i32-vec") ||
          al_equal(k, "f32-vec") ||
          al_equal(k, "u8-vec") ||
          al_equal(k, "strbuf"));
      }
    }())) {
      return true;
    } else {
      return xa_air_opt_sr_kind_match_p(al_tail(facts), want_str);
    }
  } else {
    return xa_air_opt_sr_kind_match_p(al_tail(facts), want_str);
  }
}

/// True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61.
[[nodiscard]] AlVal xa_air_opt_l_sr_len_load_fit61_p(auto args, auto valtbl) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(args)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(args))),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
                    return al_and(
                      (al_equal(off, int64_t{6}) || al_equal(off, int64_t{3})),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("var")),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_v_type_is_p(xa_air_v_op_arg1(al_head(args)), "i64"),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(al_head(al_tail(args))), valtbl);
                                      return al_and(
                                        (!al_is_null(ve)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_air_v_type_is_p(al_nth(int64_t{1}, ve), "val"),
                                            [&]() -> AlVal {
                                              return xa_air_opt_sr_kind_match_p(al_nth(int64_t{2}, ve), al_equal(off, int64_t{6}));
                                            }
                                          );
                                        }
                                      );
                                    }();
                                  }
                                );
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
        }
      );
    }
  );
}

/// True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs).
[[nodiscard]] AlVal xa_air_opt_l_sr_cmp_attrs_ok_p(auto attrs) {
  if (al_is_null(attrs)) {
    return true;
  } else if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_head(al_head(attrs)));
      return (al_equal(k, "k0") || al_equal(k, "k1"));
    }())) {
    return xa_air_opt_l_sr_cmp_attrs_ok_p(al_tail(attrs));
  } else {
    return nullptr;
  }
}

/// Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_defs_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto shl_m) {
  if (i >= n) {
    return shl_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    return xa_air_opt_shl3_defs_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_is_null(al_tail(al_tail(args))) &&
          al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_head(al_tail(args))) == int64_t{3}) &&
          al_truthy([&]() -> AlVal {
            const auto op0 = xa_air_inst_op(ins);
            return al_equal(al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); }), "l.shl");
          }()) &&
          al_is_pair(xa_air_inst_dsts(ins)) &&
          al_is_null(al_tail(xa_air_inst_dsts(ins)))) {
          const auto d = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
          return al_put(shl_m, d, d);
        } else {
          return shl_m;
        }
      }()
    );
  }
}

/// Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_defs_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto shl_m) {
  if (b >= nb) {
    return shl_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_shl3_defs_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_shl3_defs_insts(insts, int64_t{0}, al_len(insts), shl_m)
    );
  }
}

/// Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_fw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto shl_m, auto fw_m) {
  if (i >= n) {
    return fw_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    return xa_air_opt_shl3_fw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      shl_m,
      [&]() -> AlVal {
        if (al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
          al_has(shl_m, xa_air_v_op_arg1(al_head(args))) &&
          al_truthy([&]() -> AlVal {
            const auto op0 = xa_air_inst_op(ins);
            return al_equal(al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); }), "l.fix.word");
          }()) &&
          al_is_pair(xa_air_inst_dsts(ins)) &&
          al_is_null(al_tail(xa_air_inst_dsts(ins)))) {
          return al_put(fw_m, xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), xa_air_v_op_arg1(al_head(args)));
        } else {
          return fw_m;
        }
      }()
    );
  }
}

/// Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_fw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto shl_m, auto fw_m) {
  if (b >= nb) {
    return fw_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_shl3_fw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      shl_m,
      xa_air_opt_shl3_fw_insts(insts, int64_t{0}, al_len(insts), shl_m, fw_m)
    );
  }
}

/// Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_vb_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fw_m, auto watch_m) {
  if (i >= n) {
    return watch_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    return xa_air_opt_shl3_vb_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fw_m,
      [&]() -> AlVal {
        if (al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
          al_has(fw_m, xa_air_v_op_arg1(al_head(args))) &&
          al_truthy([&]() -> AlVal {
            const auto op0 = xa_air_inst_op(ins);
            return al_equal(al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); }), "l.val.bits");
          }()) &&
          al_is_pair(xa_air_inst_dsts(ins)) &&
          al_is_null(al_tail(xa_air_inst_dsts(ins)))) {
          return al_put(watch_m, xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), al_get(fw_m, xa_air_v_op_arg1(al_head(args))));
        } else {
          return watch_m;
        }
      }()
    );
  }
}

/// Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_vb_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto fw_m, auto watch_m) {
  if (b >= nb) {
    return watch_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_shl3_vb_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fw_m,
      xa_air_opt_shl3_vb_insts(insts, int64_t{0}, al_len(insts), fw_m, watch_m)
    );
  }
}

/// Merges `ks` from `src-m` into `dst-m`.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_merge_m(auto ks, auto src_m, auto dst_m) {
  if (al_is_null(ks)) {
    return dst_m;
  } else {
    return xa_air_opt_shl3_merge_m(
      al_tail(ks),
      src_m,
      al_put(dst_m, al_head(ks), al_get(src_m, al_head(ks)))
    );
  }
}

/// Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_taint_flat(auto ops, auto watch_m, auto bad) {
  if (al_is_null(ops)) {
    return bad;
  } else {
    const auto a = al_head(ops);
    return xa_air_opt_shl3_taint_flat(
      al_tail(ops),
      watch_m,
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
          const auto root = al_get(watch_m, xa_air_v_op_arg1(a));
          if (al_is_null(root)) {
            return bad;
          } else {
            return al_put(bad, root, true);
          }
        } else {
          return bad;
        }
      }()
    );
  }
}

/// Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_taint_ops(auto ops, auto watch_m, auto bad) {
  if (al_is_null(ops)) {
    return bad;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    return xa_air_opt_shl3_taint_ops(
      al_tail(ops),
      watch_m,
      [&]() -> AlVal {
        if (al_eq(tg, al_sym("var"))) {
          const auto root = al_get(watch_m, xa_air_v_op_arg1(a));
          if (al_is_null(root)) {
            return bad;
          } else {
            return al_put(bad, root, true);
          }
        } else if (al_eq(tg, al_sym("blk-ref"))) {
          return xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(a), watch_m, bad);
        } else if (al_eq(tg, al_sym("sw-arm")) && al_is_pair(xa_air_v_op_arg2(a))) {
          return xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m, bad);
        } else {
          return bad;
        }
      }()
    );
  }
}

/// True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_any_watched_flat_p(auto ops, auto watch_m) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_has(watch_m, xa_air_v_op_arg1(al_head(ops)))) {
    return true;
  } else {
    return xa_air_opt_shl3_any_watched_flat_p(al_tail(ops), watch_m);
  }
}

/// Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_any_watched_p(auto ops, auto watch_m) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_has(watch_m, xa_air_v_op_arg1(a))) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref")) &&
      al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(a), watch_m))) {
      return true;
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(xa_air_v_op_arg2(a)) &&
      al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(xa_air_v_op_arg2(a)), watch_m))) {
      return true;
    } else {
      return xa_air_opt_shl3_any_watched_p(al_tail(ops), watch_m);
    }
  }
}

/// Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_bad_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto shl_m, auto watch_m, auto fw_m, auto bad) {
  if (i >= n) {
    return bad;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    if (!(al_truthy(xa_air_opt_shl3_any_watched_p(args, watch_m)))) {
      return xa_air_opt_shl3_bad_insts(insts, al_fx_add(i, int64_t{1}), n, shl_m, watch_m, fw_m, bad);
    } else {
      const auto op0 = xa_air_inst_op(ins);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto ds = xa_air_inst_dsts(ins);
      if ((al_equal(op, "l.eq") ||
          al_equal(op, "l.ne") ||
          al_equal(op, "l.lt") ||
          al_equal(op, "l.le") ||
          al_equal(op, "l.gt") ||
          al_equal(op, "l.ge")) &&
        al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins)))) {
        return xa_air_opt_shl3_bad_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          shl_m,
          watch_m,
          fw_m,
          al_if((al_len(fw_m) == int64_t{0}), [&]() { return bad; }, [&]() { return xa_air_opt_shl3_taint_flat(args, fw_m, bad); })
        );
      } else if (al_equal(op, "l.fix.word") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(shl_m, xa_air_v_op_arg1(al_head(args)))) {
        return xa_air_opt_shl3_bad_insts(insts, al_fx_add(i, int64_t{1}), n, shl_m, watch_m, fw_m, bad);
      } else if (al_equal(op, "l.val.bits") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(fw_m, xa_air_v_op_arg1(al_head(args)))) {
        return xa_air_opt_shl3_bad_insts(insts, al_fx_add(i, int64_t{1}), n, shl_m, watch_m, fw_m, bad);
      } else {
        return xa_air_opt_shl3_bad_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          shl_m,
          watch_m,
          fw_m,
          xa_air_opt_shl3_taint_ops(args, watch_m, bad)
        );
      }
    }
  }
}

/// Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use.
// local
[[nodiscard]] AlVal xa_air_opt_shl3_bad_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto shl_m, auto watch_m, auto fw_m, auto bad) {
  if (b >= nb) {
    return bad;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto b1 = al_if(al_is_null(tm), [&]() { return bad; }, [&]() { return xa_air_opt_shl3_taint_ops(xa_air_term_args(tm), watch_m, bad); });
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_shl3_bad_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      shl_m,
      watch_m,
      fw_m,
      xa_air_opt_shl3_bad_insts(insts, int64_t{0}, al_len(insts), shl_m, watch_m, fw_m, b1)
    );
  }
}

/// Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`).
[[nodiscard]] AlVal xa_air_opt_shl3_build_bad(std::vector<AlVal> blocks) {
  const auto nb = al_len(blocks);
  const auto shl_m = xa_air_opt_shl3_defs_blks(blocks, int64_t{0}, nb, AlMap{});
  if (al_len(shl_m) == int64_t{0}) {
    return nullptr;
  } else {
    const auto fw_m = xa_air_opt_shl3_fw_blks(blocks, int64_t{0}, nb, shl_m, AlMap{});
    const auto w0 = al_if((al_len(fw_m) == int64_t{0}), [&]() { return shl_m; }, [&]() { return xa_air_opt_shl3_merge_m(al_map_keys(fw_m), fw_m, shl_m); });
    const auto watch_m = al_if((al_len(fw_m) == int64_t{0}), [&]() { return w0; }, [&]() { return xa_air_opt_shl3_vb_blks(blocks, int64_t{0}, nb, fw_m, w0); });
    return al_cons(true, xa_air_opt_shl3_bad_blks(blocks, int64_t{0}, nb, shl_m, watch_m, fw_m, AlMap{}));
  }
}

/// O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`).
// local
[[nodiscard]] AlVal xa_air_opt_shl3_ok_p(auto bad, auto vn) {
  return (al_is_pair(bad) && (!(al_has(al_tail(bad), vn))));
}

/// Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans).
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_shl3_cand(auto opnd, auto def_m, auto valtbl) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto d = al_get(def_m, vn);
    if (al_is_pair(d) &&
      al_eq(al_head(d), al_sym("shl")) &&
      (al_nth(int64_t{2}, d) == int64_t{3}) &&
      al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_nth(int64_t{1}, d), valtbl), "i64"))) {
      return al_list(vn, al_nth(int64_t{1}, d));
    } else {
      return nullptr;
    }
  }
}

/// Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction.
// local
[[nodiscard]] AlVal xa_air_opt_floor_div8(auto c) {
  const auto q = al_div(c, int64_t{8});
  if ((q * int64_t{8}) > c) {
    return (q - int64_t{1});
  } else {
    return q;
  }
}

/// Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved.
// local
[[nodiscard]] AlVal xa_air_opt_l_sr_cmp_shl3_eval(auto opstr, auto c0, auto c1, auto ca, auto cb, auto fit61_m, auto valtbl, auto bad) {
  const auto s0 = al_if(((!al_is_null(c0)) && al_truthy(xa_air_opt_shl3_ok_p(bad, al_head(c0)))), [&]() { return al_cons(al_head(al_tail(c0)), xa_air_opt_l_op_fit61_p(al_head(al_tail(c0)), fit61_m, valtbl)); }, [&]() { return nullptr; });
  const auto s1 = al_if(((!al_is_null(c1)) && al_truthy(xa_air_opt_shl3_ok_p(bad, al_head(c1)))), [&]() { return al_cons(al_head(al_tail(c1)), xa_air_opt_l_op_fit61_p(al_head(al_tail(c1)), fit61_m, valtbl)); }, [&]() { return nullptr; });
  if ((!al_is_null(s0)) &&
    (!al_is_null(cb)) &&
    al_is_int(al_tail(cb)) &&
    (!al_is_f64(al_tail(cb))) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(cb)))) {
    const auto c = al_tail(cb);
    if (!(al_mod(c, int64_t{8}) == int64_t{0})) {
      const auto q = xa_air_opt_floor_div8(c);
      if (al_equal(opstr, "l.eq")) {
        return al_cons(al_sym("const"), nullptr);
      } else if (al_equal(opstr, "l.ne")) {
        return al_cons(al_sym("const"), true);
      } else if (!al_truthy(al_tail(s0))) {
        return nullptr;
      } else if (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le")) {
        return al_list(al_sym("cmp"), "l.le", al_head(s0), al_list(al_sym("imm-i"), q));
      } else {
        return al_list(al_sym("cmp"), "l.gt", al_head(s0), al_list(al_sym("imm-i"), q));
      }
    } else if (al_truthy(al_tail(s0))) {
      return al_list(
        al_sym("cmp"),
        opstr,
        al_head(s0),
        al_list(al_sym("imm-i"), al_div(c, int64_t{8}))
      );
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(s1)) &&
    (!al_is_null(ca)) &&
    al_is_int(al_tail(ca)) &&
    (!al_is_f64(al_tail(ca))) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(ca)))) {
    const auto c = al_tail(ca);
    if (!(al_mod(c, int64_t{8}) == int64_t{0})) {
      const auto q = xa_air_opt_floor_div8(c);
      if (al_equal(opstr, "l.eq")) {
        return al_cons(al_sym("const"), nullptr);
      } else if (al_equal(opstr, "l.ne")) {
        return al_cons(al_sym("const"), true);
      } else if (!al_truthy(al_tail(s1))) {
        return nullptr;
      } else if (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le")) {
        return al_list(al_sym("cmp"), "l.lt", al_list(al_sym("imm-i"), q), al_head(s1));
      } else {
        return al_list(al_sym("cmp"), "l.ge", al_list(al_sym("imm-i"), q), al_head(s1));
      }
    } else if (al_truthy(al_tail(s1))) {
      return al_list(
        al_sym("cmp"),
        opstr,
        al_list(al_sym("imm-i"), al_div(c, int64_t{8})),
        al_head(s1)
      );
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(s0)) && al_truthy(al_tail(s0)) && (!al_is_null(s1)) && al_truthy(al_tail(s1))) {
    return al_list(al_sym("cmp"), opstr, al_head(s0), al_head(s1));
  } else {
    return nullptr;
  }
}

/// Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
/// returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
[[nodiscard]] AlVal xa_air_opt_l_sr_cmp_shl3(auto opstr, auto a0, auto a1, auto ca, auto cb, auto attrs, auto def_m, auto fit61_m, auto valtbl, auto blocks) {
  const auto c0 = xa_air_opt_l_sr_shl3_cand(a0, def_m, valtbl);
  const auto c1 = xa_air_opt_l_sr_shl3_cand(a1, def_m, valtbl);
  if ((al_is_null(c0) && al_is_null(c1)) ||
    (al_is_null(cb) && al_is_null(ca) && (al_is_null(c0) || al_is_null(c1))) ||
    (!al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) ||
    (!(al_equal(opstr, "l.eq") ||
      al_equal(opstr, "l.ne") ||
      al_equal(opstr, "l.lt") ||
      al_equal(opstr, "l.le") ||
      al_equal(opstr, "l.gt") ||
      al_equal(opstr, "l.ge")))) {
    return nullptr;
  } else {
    const auto bad0 = al_get(def_m, "!shl3!");
    const auto bad = al_if(al_is_null(bad0), [&]() { return xa_air_opt_shl3_build_bad(al_narrow<std::vector<AlVal>>(blocks)); }, [&]() { return bad0; });
    const auto ndef = al_if((al_is_null(bad0) && (!al_is_null(bad))), [&]() { return al_put(def_m, "!shl3!", bad); }, [&]() { return def_m; });
    const auto res = al_if(al_is_null(bad), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sr_cmp_shl3_eval(opstr, c0, c1, ca, cb, fit61_m, valtbl, bad); });
    if (al_is_null(res) && al_eq(ndef, def_m)) {
      return nullptr;
    } else {
      return al_cons(ndef, res);
    }
  }
}

/// Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`.
[[nodiscard]] AlVal xa_air_opt_collapse_same_br(auto term) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")) {
    const auto args = xa_air_term_args(term);
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args))) &&
      al_equal(al_nth(int64_t{1}, args), al_nth(int64_t{2}, args))) {
      return xa_air_mk_term(
        "jump",
        al_list(al_nth(int64_t{1}, args)),
        xa_air_term_src(term),
        xa_air_term_attrs(term)
      );
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/// True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`.
[[nodiscard]] AlVal xa_air_opt_dp_srng_fit61_p(auto vn, auto srng) {
  const auto r = al_get(srng, vn);
  return (al_is_pair(r) &&
    (!al_is_null(al_head(r))) &&
    (!al_is_null(al_tail(r))) &&
    (al_head(r) >= int64_t{-1152921504606846976LL}) &&
    (al_tail(r) <= int64_t{1152921504606846975LL}));
}

/// Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit.
[[nodiscard]] AlVal xa_air_opt_dp_cmp_shl3(auto op, auto a0, auto a1, auto attrs, auto ptr_m, auto blocks) {
  if ((al_len(ptr_m) == int64_t{0}) ||
    (!(al_len(op) == int64_t{4})) ||
    (!al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))) ||
    (!(al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge")))) {
    return nullptr;
  } else {
    const auto v0 = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
    const auto v1 = al_if(al_eq(xa_air_v_op_tag(a1), al_sym("var")), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
    const auto x0 = al_if(al_is_null(v0), [&]() { return nullptr; }, [&]() { return al_get(ptr_m, al_cat("shl3:", v0)); });
    const auto x1 = al_if(al_is_null(v1), [&]() { return nullptr; }, [&]() { return al_get(ptr_m, al_cat("shl3:", v1)); });
    if (al_is_null(x0) && al_is_null(x1)) {
      return nullptr;
    } else {
      const auto bad0 = al_get(ptr_m, "!shl3!");
      const auto bad = al_if(al_is_null(bad0), [&]() { return xa_air_opt_shl3_build_bad(al_narrow<std::vector<AlVal>>(blocks)); }, [&]() { return bad0; });
      if ((!al_is_null(x0)) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto c = xa_air_v_op_arg1(a1);
          return al_and(
            al_is_int(c),
            [&]() -> AlVal {
              return al_and(
                (!al_is_f64(c)),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_kb_word_p(c),
                    [&]() -> AlVal {
                      return (al_mod(c, int64_t{8}) == int64_t{0});
                    }
                  );
                }
              );
            }
          );
        }()) &&
        al_truthy(xa_air_opt_shl3_ok_p(bad, v0))) {
        return al_list(
          op,
          al_list(al_sym("var"), x0),
          al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(a1), int64_t{8}))
        );
      } else if ((!al_is_null(x1)) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto c = xa_air_v_op_arg1(a0);
          return al_and(
            al_is_int(c),
            [&]() -> AlVal {
              return al_and(
                (!al_is_f64(c)),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_kb_word_p(c),
                    [&]() -> AlVal {
                      return (al_mod(c, int64_t{8}) == int64_t{0});
                    }
                  );
                }
              );
            }
          );
        }()) &&
        al_truthy(xa_air_opt_shl3_ok_p(bad, v1))) {
        return al_list(
          op,
          al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(a0), int64_t{8})),
          al_list(al_sym("var"), x1)
        );
      } else if ((!al_is_null(x0)) &&
        (!al_is_null(x1)) &&
        al_truthy(xa_air_opt_shl3_ok_p(bad, v0)) &&
        al_truthy(xa_air_opt_shl3_ok_p(bad, v1))) {
        return al_list(op, al_list(al_sym("var"), x0), al_list(al_sym("var"), x1));
      } else {
        return nullptr;
      }
    }
  }
}

/// Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`.
[[nodiscard]] AlVal xa_air_opt_dp_track_i64(auto d0, auto op, auto args, auto valtbl, auto ptr_m, auto srng) {
  if (al_equal(op, "l.load") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(al_head(al_tail(args)));
    const auto rv = xa_air_opt_dp_ref_get(v, ptr_m);
    const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (!(al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(v, valtbl), "val")))) {
      return nullptr;
    } else if (al_equal(off, int64_t{-5})) {
      return al_cons(al_put(ptr_m, al_cat("hdr:", d0), rv), srng);
    } else if (al_equal(off, int64_t{3}) &&
      (((al_len(ptr_m) > int64_t{0}) &&
          (al_has(ptr_m, al_cat("s104:", v)) || al_has(ptr_m, al_cat("s104:", rv)))) ||
        al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl)))) {
      return al_cons(ptr_m, al_put(srng, d0, al_cons(int64_t{0}, int64_t{1152921504606846975LL})));
    } else if (al_equal(off, int64_t{6}) && al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl))) {
      return al_cons(ptr_m, al_put(srng, d0, al_cons(int64_t{0}, int64_t{1152921504606846975LL})));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.and") &&
    (al_len(ptr_m) > int64_t{0}) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto a = al_head(args);
    const auto b = al_head(al_tail(args));
    const auto ta = xa_air_v_op_tag(a);
    const auto tb = xa_air_v_op_tag(b);
    const auto hn = [&]() -> AlVal {
      if (al_eq(ta, al_sym("var")) &&
        al_eq(tb, al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(b), int64_t{248})) {
        return xa_air_v_op_arg1(a);
      } else if (al_eq(tb, al_sym("var")) &&
        al_eq(ta, al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(a), int64_t{248})) {
        return xa_air_v_op_arg1(b);
      } else {
        return nullptr;
      }
    }();
    const auto v = al_if(al_is_null(hn), [&]() { return nullptr; }, [&]() { return al_get(ptr_m, al_cat("hdr:", hn)); });
    if (al_is_null(v)) {
      return nullptr;
    } else {
      return al_cons(al_put(ptr_m, al_cat("sub:", d0), v), srng);
    }
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_head(al_tail(args))), int64_t{3}) &&
    al_truthy(xa_air_opt_dp_srng_fit61_p(xa_air_v_op_arg1(al_head(args)), srng))) {
    return al_cons(al_put(ptr_m, al_cat("shl3:", d0), xa_air_v_op_arg1(al_head(args))), srng);
  } else {
    return nullptr;
  }
}

/// Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag.
[[nodiscard]] AlVal xa_air_opt_dp_sub104_edge(auto cinfo, auto ptr_m) {
  if ((al_len(ptr_m) == int64_t{0}) || (!al_is_pair(cinfo))) {
    return ptr_m;
  } else {
    const auto a = al_nth(int64_t{1}, cinfo);
    const auto b = al_nth(int64_t{2}, cinfo);
    const auto ta = xa_air_v_op_tag(a);
    const auto tb = xa_air_v_op_tag(b);
    const auto sn = [&]() -> AlVal {
      if (al_eq(ta, al_sym("var")) &&
        al_eq(tb, al_sym("imm-i")) &&
        al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(b)))) {
        return xa_air_v_op_arg1(a);
      } else if (al_eq(tb, al_sym("var")) &&
        al_eq(ta, al_sym("imm-i")) &&
        al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(a)))) {
        return xa_air_v_op_arg1(b);
      } else {
        return nullptr;
      }
    }();
    const auto v = al_if(al_is_null(sn), [&]() { return nullptr; }, [&]() { return al_get(ptr_m, al_cat("sub:", sn)); });
    if (al_is_null(v)) {
      return ptr_m;
    } else {
      return al_put(ptr_m, al_cat("s104:", v), true);
    }
  }
}

/// True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading.
[[nodiscard]] AlVal xa_air_opt_l_can_cascade_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) &&
      al_truthy([&]() -> AlVal {
        const auto top = al_str(xa_air_term_op(tm));
        return al_or(
          ((al_len(xa_air_blk_insts(blk)) == int64_t{0}) && al_equal(top, "jump")),
          [&]() -> AlVal {
            return al_and(
              al_equal(top, "br"),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto as = xa_air_term_args(tm);
                  return (al_is_pair(as) &&
                    al_is_pair(al_tail(as)) &&
                    al_is_pair(al_tail(al_tail(as))) &&
                    al_equal(al_nth(int64_t{1}, as), al_nth(int64_t{2}, as)));
                }();
              }
            );
          }
        );
      }())) {
      return true;
    } else {
      return xa_air_opt_l_can_cascade_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks.
[[nodiscard]] AlVal xa_air_opt_l_post_dce_cascade(auto blks, auto blkidx, auto chg, auto has_hnd, auto has_hcase, int64_t rem) {
  if (rem <= int64_t{0}) {
    return al_list(blks, blkidx, chg);
  } else {
    const auto tr = xa_air_opt_l_jump_thread_core_opt(blks, has_hcase);
    if (al_is_null(al_tail(tr))) {
      return al_list(blks, blkidx, chg);
    } else {
      const auto pr = xa_air_opt_prune_unreachable_with_rpo(al_head(tr), blkidx, nullptr);
      const auto dr = xa_air_opt_dce_after_prune(pr, al_or(has_hnd, [&]() -> AlVal { return has_hcase; }));
      return xa_air_opt_l_post_dce_cascade(
        al_head(dr),
        al_nth(int64_t{1}, pr),
        true,
        has_hnd,
        has_hcase,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150).
// local
[[nodiscard]] AlVal xa_be_x64_ovf_i32_p(auto v) {
  return (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (v >= int64_t{-2147483648}) &&
    (v <= int64_t{2147483647}));
}

/// Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_del_overlap(auto keys, auto off, auto m) {
  if (al_is_null(keys)) {
    return m;
  } else {
    const auto k = al_head(keys);
    const auto d = al_fx_sub(k, off);
    return xa_be_x64_ovf_del_overlap(
      al_tail(keys),
      off,
      al_if(((d > int64_t{-8}) && (d < int64_t{8})), [&]() { return al_del(m, k); }, [&]() { return m; })
    );
  }
}

/// Collect all local label definitions `(0 lbl)` in `xs` into map `defs`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_collect_defs(auto xs, auto defs) {
  if (al_is_null(xs)) {
    return defs;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_ovf_collect_defs(
      al_tail(xs),
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(defs, al_nth(int64_t{1}, ins), true); }, [&]() { return defs; })
    );
  }
}

/// True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input.
[[nodiscard]] AlVal xa_be_x64_r11_ext_clobber_p(auto tgt, auto defs) {
  return (al_is_str(tgt) &&
    (!(al_has(defs, tgt))) &&
    (!(al_equal(tgt, "rt_tail_guard"))) &&
    (!(al_equal(tgt, "rt_tail_guard_chk"))) &&
    (al_string_find(tgt, "_r11", int64_t{0}) < int64_t{0}));
}

/// True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read).
// local
[[nodiscard]] AlVal xa_be_x64_r11_dead_at_p(auto xs, auto defs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{2}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{11}))) {
      return true;
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{11}))) {
      return true;
    } else if (((op == int64_t{4}) || (op == int64_t{70})) && (al_nth(int64_t{1}, ins) == int64_t{11})) {
      return true;
    } else if (op == int64_t{21}) {
      return true;
    } else if ((op == int64_t{9}) || (op == int64_t{7})) {
      return xa_be_x64_r11_ext_clobber_p(al_nth(int64_t{1}, ins), defs);
    } else if ((op == int64_t{150}) ||
      ((op == int64_t{1}) && (!(al_nth(int64_t{2}, ins) == int64_t{11}))) ||
      ((op == int64_t{2}) &&
        (!(al_nth(int64_t{1}, ins) == int64_t{11})) &&
        (!(al_nth(int64_t{2}, ins) == int64_t{11}))) ||
      ((op == int64_t{4}) && (!(al_nth(int64_t{1}, ins) == int64_t{11}))) ||
      ((op == int64_t{70}) && (!(al_nth(int64_t{1}, ins) == int64_t{11}))) ||
      ((op == int64_t{71}) && (!(al_nth(int64_t{2}, ins) == int64_t{11}))) ||
      ((op == int64_t{3}) &&
        (!(al_nth(int64_t{1}, ins) == int64_t{11})) &&
        (!(al_nth(int64_t{3}, ins) == int64_t{11}))) ||
      ((op == int64_t{137}) && (!(al_nth(int64_t{1}, ins) == int64_t{11}))) ||
      ((op == int64_t{31}) && (!(al_nth(int64_t{1}, ins) == int64_t{11}))) ||
      ((op == int64_t{10}) && (!(al_nth(int64_t{1}, ins) == int64_t{11})))) {
      return xa_be_x64_r11_dead_at_p(al_tail(xs), defs);
    } else {
      return nullptr;
    }
  }
}

/// Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_take_r11_tcstores(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_head(xs);
      return ((al_head(ins) == int64_t{71}) &&
        (al_nth(int64_t{1}, ins) >= int64_t{512}) &&
        (al_nth(int64_t{2}, ins) == int64_t{11}));
    }())) {
    return xa_be_x64_ovf_take_r11_tcstores(
      al_tail(xs),
      al_cons(al_nth(int64_t{1}, al_head(xs)), acc)
    );
  } else {
    return al_cons(acc, xs);
  }
}

/// Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_emit_imm150s(auto offs, auto imm, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    return xa_be_x64_ovf_emit_imm150s(
      al_tail(offs),
      imm,
      al_cons(al_list(int64_t{150}, al_head(offs), imm), acc)
    );
  }
}

/// Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`.
// local
[[nodiscard]] AlVal xa_be_x64_ovf_slot_safe_p(auto op, auto ins) {
  const auto u = xa_be_x64_lv_sc_rw_mask(ins, int64_t{0});
  if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
    return (!(al_nth(int64_t{1}, ins) == int64_t{5}));
  } else if ((u >= int64_t{0}) && ((u & int64_t{32}) == int64_t{0})) {
    return true;
  } else if ((op == int64_t{75}) ||
    (op == int64_t{82}) ||
    (op == int64_t{83}) ||
    (op == int64_t{85}) ||
    (op == int64_t{86}) ||
    (op == int64_t{87}) ||
    (op == int64_t{88}) ||
    (op == int64_t{89}) ||
    (op == int64_t{90}) ||
    (op == int64_t{91}) ||
    (op == int64_t{94}) ||
    (op == int64_t{99}) ||
    (op == int64_t{100}) ||
    (op == int64_t{101}) ||
    (op == int64_t{102}) ||
    (op == int64_t{116}) ||
    (op == int64_t{117}) ||
    (op == int64_t{118}) ||
    (op == int64_t{119}) ||
    (op == int64_t{152}) ||
    (op == int64_t{168}) ||
    (op == int64_t{179}) ||
    (op == int64_t{180}) ||
    (op == int64_t{181}) ||
    (op == int64_t{184}) ||
    (op == int64_t{185}) ||
    (op == int64_t{186}) ||
    (op == int64_t{191}) ||
    (op == int64_t{192}) ||
    (op == int64_t{193}) ||
    (op == int64_t{194}) ||
    (op == int64_t{195}) ||
    ((op >= int64_t{198}) && (op <= int64_t{206})) ||
    (op == int64_t{208}) ||
    (op == int64_t{209}) ||
    ((op >= int64_t{212}) && (op <= int64_t{226})) ||
    (op == int64_t{262}) ||
    (op == int64_t{264}) ||
    (op == int64_t{265})) {
    return true;
  } else if ((op == int64_t{79}) ||
    (op == int64_t{81}) ||
    (op == int64_t{92}) ||
    (op == int64_t{95}) ||
    (op == int64_t{97}) ||
    (op == int64_t{114})) {
    return (!(al_nth(int64_t{2}, ins) == int64_t{5}));
  } else if ((op == int64_t{57}) ||
    (op == int64_t{58}) ||
    (op == int64_t{63}) ||
    (op == int64_t{64}) ||
    (op == int64_t{65}) ||
    (op == int64_t{66}) ||
    (op == int64_t{67}) ||
    (op == int64_t{80}) ||
    (op == int64_t{84}) ||
    (op == int64_t{93}) ||
    (op == int64_t{137}) ||
    (op == int64_t{138}) ||
    (op == int64_t{183}) ||
    (op == int64_t{207}) ||
    (op == int64_t{238})) {
    return (!(al_nth(int64_t{1}, ins) == int64_t{5}));
  } else {
    return nullptr;
  }
}

/// Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`.
// local
[[nodiscard]] AlVal xa_be_x64_fwd_imm_ovf_loop(auto xs, auto safe_slot_min, auto defs, auto reg_m, auto slot_m, auto acc, auto chg) {
  if (al_is_null(xs)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return al_reverse(acc); }, [&]() { return nullptr; }), chg);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{2}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      const auto imm = al_get(slot_m, al_nth(int64_t{3}, ins));
      const auto tk = xa_be_x64_ovf_take_r11_tcstores(r1, nullptr);
      const auto offs = al_head(tk);
      const auto rest = al_tail(tk);
      if (al_is_pair(offs) && al_truthy(xa_be_x64_r11_dead_at_p(rest, defs))) {
        return xa_be_x64_fwd_imm_ovf_loop(
          rest,
          safe_slot_min,
          defs,
          al_del(reg_m, int64_t{11}),
          slot_m,
          xa_be_x64_ovf_emit_imm150s(al_reverse(offs), imm, acc),
          true
        );
      } else {
        return xa_be_x64_fwd_imm_ovf_loop(
          r1,
          safe_slot_min,
          defs,
          al_put(reg_m, int64_t{11}, imm),
          slot_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0}) &&
      (al_nth(int64_t{2}, ins) >= safe_slot_min)) {
      const auto off = al_nth(int64_t{2}, ins);
      const auto imm = al_nth(int64_t{3}, ins);
      const auto sm0 = xa_be_x64_ovf_del_overlap(al_map_keys(slot_m), off, slot_m);
      const auto sm1 = al_if(al_truthy(xa_be_x64_ovf_i32_p(imm)), [&]() { return al_put(sm0, off, imm); }, [&]() { return sm0; });
      return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, al_cons(ins, acc), chg);
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0}) &&
      (al_nth(int64_t{2}, ins) >= safe_slot_min)) {
      const auto off = al_nth(int64_t{2}, ins);
      const auto src = al_nth(int64_t{3}, ins);
      const auto sm0 = xa_be_x64_ovf_del_overlap(al_map_keys(slot_m), off, slot_m);
      const auto sm1 = al_if(al_has(reg_m, src), [&]() { return al_put(sm0, off, al_get(reg_m, src)); }, [&]() { return sm0; });
      return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, reg_m, sm1, al_cons(ins, acc), chg);
    } else if ((op == int64_t{4}) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto imm = al_nth(int64_t{2}, ins);
      const auto rm1 = al_if(al_truthy(xa_be_x64_ovf_i32_p(imm)), [&]() { return al_put(reg_m, r, imm); }, [&]() { return al_del(reg_m, r); });
      return xa_be_x64_fwd_imm_ovf_loop(r1, safe_slot_min, defs, rm1, slot_m, al_cons(ins, acc), chg);
    } else if ((op == int64_t{163}) &&
      (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
      return xa_be_x64_fwd_imm_ovf_loop(
        r1,
        safe_slot_min,
        defs,
        al_put(reg_m, al_nth(int64_t{1}, ins), int64_t{0}),
        slot_m,
        al_cons(ins, acc),
        chg
      );
    } else if ((op == int64_t{71}) ||
      (op == int64_t{150}) ||
      (((op == int64_t{3}) || (op == int64_t{142})) && (!(al_nth(int64_t{1}, ins) == int64_t{5})))) {
      return xa_be_x64_fwd_imm_ovf_loop(
        r1,
        safe_slot_min,
        defs,
        reg_m,
        slot_m,
        al_cons(ins, acc),
        chg
      );
    } else if (al_truthy(xa_be_x64_ovf_slot_safe_p(op, ins))) {
      return xa_be_x64_fwd_imm_ovf_loop(
        r1,
        safe_slot_min,
        defs,
        AlMap{},
        slot_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_be_x64_fwd_imm_ovf_loop(
        r1,
        safe_slot_min,
        defs,
        AlMap{},
        AlMap{},
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs.
[[nodiscard]] AlVal xa_be_x64_fwd_imm_ovf_stores(auto ir, auto safe_slot_min) {
  if (al_is_null(ir) || (safe_slot_min >= int64_t{0})) {
    return ir;
  } else {
    const auto defs = xa_be_x64_ovf_collect_defs(ir, AlMap{});
    const auto r = xa_be_x64_fwd_imm_ovf_loop(ir, safe_slot_min, defs, AlMap{}, AlMap{}, nullptr, nullptr);
    if (al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return ir;
    }
  }
}

/// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_noreturn_p(auto lbl) {
  return (al_is_str(lbl) &&
    (!(al_equal(lbl, "rt_err_i64_msg"))) &&
    (((al_len(lbl) > int64_t{7}) && al_equal(al_sub(lbl, int64_t{0}, int64_t{7}), "rt_err_")) ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_prim_oob_val") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_fatal_str") ||
      al_equal(lbl, "rt_b_error")));
}

/// Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
/// canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_bad_rbp_op_p(auto op, auto ins) {
  const auto u = xa_be_x64_lv_sc_rw_mask(ins, int64_t{0});
  return (!(al_truthy([&]() -> AlVal {
    if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
      return true;
    } else if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      return ((!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
        (al_nth(int64_t{3}, ins) < int64_t{0}) &&
        ((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0}));
    } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      return ((!(al_nth(int64_t{3}, ins) == int64_t{5})) &&
        (al_nth(int64_t{2}, ins) < int64_t{0}) &&
        ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0}));
    } else if ((op == int64_t{142}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      return ((al_nth(int64_t{2}, ins) < int64_t{0}) &&
        ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0}));
    } else if ((u >= int64_t{0}) && ((u & int64_t{32}) == int64_t{0})) {
      return true;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{20}) ||
      (op == int64_t{21}) ||
      (op == int64_t{51}) ||
      (op == int64_t{52}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{68}) ||
      (op == int64_t{75}) ||
      (op == int64_t{82}) ||
      (op == int64_t{83}) ||
      (op == int64_t{85}) ||
      (op == int64_t{86}) ||
      (op == int64_t{87}) ||
      (op == int64_t{88}) ||
      (op == int64_t{89}) ||
      (op == int64_t{90}) ||
      (op == int64_t{91}) ||
      (op == int64_t{94}) ||
      (op == int64_t{99}) ||
      (op == int64_t{100}) ||
      (op == int64_t{101}) ||
      (op == int64_t{102}) ||
      (op == int64_t{116}) ||
      (op == int64_t{117}) ||
      (op == int64_t{118}) ||
      (op == int64_t{119}) ||
      (op == int64_t{152}) ||
      (op == int64_t{168}) ||
      (op == int64_t{179}) ||
      (op == int64_t{180}) ||
      (op == int64_t{181}) ||
      (op == int64_t{184}) ||
      (op == int64_t{185}) ||
      (op == int64_t{186}) ||
      (op == int64_t{191}) ||
      (op == int64_t{192}) ||
      (op == int64_t{193}) ||
      (op == int64_t{194}) ||
      (op == int64_t{195}) ||
      ((op >= int64_t{198}) && (op <= int64_t{206})) ||
      (op == int64_t{208}) ||
      (op == int64_t{209}) ||
      ((op >= int64_t{212}) && (op <= int64_t{226})) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (op == int64_t{262}) ||
      (op == int64_t{264}) ||
      (op == int64_t{265})) {
      return true;
    } else if ((op == int64_t{18}) ||
      (op == int64_t{19}) ||
      (op == int64_t{57}) ||
      (op == int64_t{58}) ||
      (op == int64_t{63}) ||
      (op == int64_t{64}) ||
      (op == int64_t{65}) ||
      (op == int64_t{66}) ||
      (op == int64_t{67}) ||
      (op == int64_t{80}) ||
      (op == int64_t{84}) ||
      (op == int64_t{93}) ||
      (op == int64_t{96}) ||
      (op == int64_t{98}) ||
      (op == int64_t{115}) ||
      (op == int64_t{137}) ||
      (op == int64_t{138}) ||
      (op == int64_t{151}) ||
      (op == int64_t{183}) ||
      (op == int64_t{207}) ||
      (op == int64_t{238})) {
      return (!(al_nth(int64_t{1}, ins) == int64_t{5}));
    } else if ((op == int64_t{17}) ||
      (op == int64_t{79}) ||
      (op == int64_t{81}) ||
      (op == int64_t{92}) ||
      (op == int64_t{95}) ||
      (op == int64_t{97}) ||
      (op == int64_t{114})) {
      return (!(al_nth(int64_t{2}, ins) == int64_t{5}));
    } else if ((op == int64_t{29}) ||
      (op == int64_t{30}) ||
      (op == int64_t{69}) ||
      (op == int64_t{78}) ||
      (op == int64_t{139}) ||
      (op == int64_t{189})) {
      return ((!(al_nth(int64_t{1}, ins) == int64_t{5})) && (!(al_nth(int64_t{2}, ins) == int64_t{5})));
    } else {
      return nullptr;
    }
  }())));
}

/// Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok).
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_cfg_build(auto xs, auto cur_lbl, auto defs, auto succs_m) {
  if (al_is_null(xs)) {
    return succs_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{0}) {
      const auto nlbl = al_nth(int64_t{1}, ins);
      const auto sm1 = al_if(al_is_null(cur_lbl), [&]() { return succs_m; }, [&]() { return al_put(succs_m, cur_lbl, al_cons(nlbl, al_get(succs_m, cur_lbl))); });
      return xa_be_x64_tc_ovf_cfg_build(r1, nlbl, defs, sm1);
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      const auto sm1 = al_if(((!al_is_null(cur_lbl)) && al_has(defs, tgt)), [&]() { return al_put(succs_m, cur_lbl, al_cons(tgt, al_get(succs_m, cur_lbl))); }, [&]() { return succs_m; });
      return xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1);
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto sm1 = al_if(((!al_is_null(cur_lbl)) && al_has(defs, tgt)), [&]() { return al_put(succs_m, cur_lbl, al_cons(tgt, al_get(succs_m, cur_lbl))); }, [&]() { return succs_m; });
      return xa_be_x64_tc_ovf_cfg_build(r1, nullptr, defs, sm1);
    } else if ((op == int64_t{21}) || (op == int64_t{9})) {
      return xa_be_x64_tc_ovf_cfg_build(r1, nullptr, defs, succs_m);
    } else {
      return xa_be_x64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m);
    }
  }
}

/// Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_dfs(auto stk, auto color, auto succs_m) {
  if (al_is_null(stk)) {
    return al_cons(true, color);
  } else {
    const auto top = al_head(stk);
    const auto u = al_head(top);
    const auto rem = al_tail(top);
    if (al_is_null(rem)) {
      return xa_be_x64_tc_ovf_dfs(al_tail(stk), al_put(color, u, int64_t{2}), succs_m);
    } else {
      const auto v = al_head(rem);
      const auto nstk = al_cons(al_cons(u, al_tail(rem)), al_tail(stk));
      const auto vc = al_get(color, v);
      if (al_equal(vc, int64_t{1})) {
        return al_cons(nullptr, color);
      } else if (al_equal(vc, int64_t{2})) {
        return xa_be_x64_tc_ovf_dfs(nstk, color, succs_m);
      } else {
        return xa_be_x64_tc_ovf_dfs(
          al_cons(al_cons(v, al_get(succs_m, v)), nstk),
          al_put(color, v, int64_t{1}),
          succs_m
        );
      }
    }
  }
}

/// Run three-color cycle detection across all local labels in `ks`.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_acyclic_p(auto ks, auto color, auto succs_m) {
  if (al_is_null(ks)) {
    return true;
  } else if (!(al_is_null(al_get(color, al_head(ks))))) {
    return xa_be_x64_tc_ovf_acyclic_p(al_tail(ks), color, succs_m);
  } else {
    const auto u = al_head(ks);
    const auto r = xa_be_x64_tc_ovf_dfs(
      al_list(al_cons(u, al_get(succs_m, u))),
      al_put(color, u, int64_t{1}),
      succs_m
    );
    if (al_is_null(al_head(r))) {
      return nullptr;
    } else {
      return xa_be_x64_tc_ovf_acyclic_p(al_tail(ks), al_tail(r), succs_m);
    }
  }
}

/// Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_scan(auto xs, auto seen_lbls, auto ref_lbls, auto wr_cnt, auto bad_slot, auto has_ovf) {
  if (al_is_null(xs)) {
    if (al_truthy(has_ovf)) {
      return al_list(seen_lbls, ref_lbls, wr_cnt, bad_slot);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{53}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{177}) ||
      (op == int64_t{178})) {
      return nullptr;
    } else if ((op == int64_t{9}) && (!(al_truthy(xa_be_x64_tc_ovf_noreturn_p(al_nth(int64_t{1}, ins)))))) {
      return nullptr;
    } else if (((op == int64_t{71}) || (op == int64_t{150})) && (al_nth(int64_t{1}, ins) >= int64_t{512})) {
      return nullptr;
    } else if ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) == int64_t{0})) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_tc_ovf_bad_rbp_op_p(op, ins))) {
      return nullptr;
    } else if (op == int64_t{0}) {
      return xa_be_x64_tc_ovf_scan(
        al_tail(xs),
        al_put(seen_lbls, al_nth(int64_t{1}, ins), true),
        ref_lbls,
        wr_cnt,
        bad_slot,
        has_ovf
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_be_x64_tc_ovf_scan(
        al_tail(xs),
        seen_lbls,
        al_put(ref_lbls, al_nth(int64_t{2}, ins), true),
        wr_cnt,
        bad_slot,
        has_ovf
      );
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      return xa_be_x64_tc_ovf_scan(
        al_tail(xs),
        seen_lbls,
        al_put(ref_lbls, al_nth(int64_t{1}, ins), true),
        wr_cnt,
        bad_slot,
        has_ovf
      );
    } else if ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) >= int64_t{512})) {
      return xa_be_x64_tc_ovf_scan(al_tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, true);
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0})) {
      const auto disp = al_nth(int64_t{2}, ins);
      if (!((disp & int64_t{7}) == int64_t{0})) {
        return nullptr;
      } else {
        const auto prev = al_get(wr_cnt, disp);
        return xa_be_x64_tc_ovf_scan(
          al_tail(xs),
          seen_lbls,
          ref_lbls,
          al_put(wr_cnt, disp, al_if(al_is_null(prev), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(prev, int64_t{1}); })),
          bad_slot,
          has_ovf
        );
      }
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      if (!((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_x64_tc_ovf_scan(al_tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf);
      }
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0})) {
      return xa_be_x64_tc_ovf_scan(
        al_tail(xs),
        seen_lbls,
        ref_lbls,
        wr_cnt,
        al_put(bad_slot, al_nth(int64_t{2}, ins), true),
        has_ovf
      );
    } else {
      return xa_be_x64_tc_ovf_scan(al_tail(xs), seen_lbls, ref_lbls, wr_cnt, bad_slot, has_ovf);
    }
  }
}

/// Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_find_slots(auto xs, auto ref_lbls, auto wr_cnt, auto bad_slot, auto reg_m, auto slot_m) {
  if (al_is_null(xs)) {
    return slot_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{21})) {
      return slot_m;
    } else if ((op == int64_t{0}) && al_has(ref_lbls, al_nth(int64_t{1}, ins))) {
      return slot_m;
    } else if ((op == int64_t{70}) && (al_nth(int64_t{2}, ins) >= int64_t{512})) {
      return xa_be_x64_tc_ovf_find_slots(
        al_tail(xs),
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_put(reg_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        slot_m
      );
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      return xa_be_x64_tc_ovf_find_slots(
        al_tail(xs),
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_put(reg_m, al_nth(int64_t{1}, ins), al_get(slot_m, al_nth(int64_t{3}, ins))),
        slot_m
      );
    } else if (op == int64_t{1}) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto src = al_nth(int64_t{2}, ins);
      const auto rm1 = al_if(al_has(reg_m, src), [&]() { return al_put(reg_m, dst, al_get(reg_m, src)); }, [&]() { return al_del(reg_m, dst); });
      return xa_be_x64_tc_ovf_find_slots(al_tail(xs), ref_lbls, wr_cnt, bad_slot, rm1, slot_m);
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{0})) {
      const auto disp = al_nth(int64_t{2}, ins);
      const auto src = al_nth(int64_t{3}, ins);
      const auto sm1 = [&]() -> AlVal {
        if ((!(al_has(bad_slot, disp))) &&
          al_equal(al_get(wr_cnt, disp), int64_t{1}) &&
          al_has(reg_m, src)) {
          return al_put(slot_m, disp, al_get(reg_m, src));
        } else {
          return slot_m;
        }
      }();
      return xa_be_x64_tc_ovf_find_slots(al_tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, sm1);
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{10}) ||
      (op == int64_t{22}) ||
      (op == int64_t{28}) ||
      (op == int64_t{150}) ||
      (op == int64_t{71}) ||
      (op == int64_t{18}) ||
      (op == int64_t{20}) ||
      (op == int64_t{142}) ||
      (op == int64_t{3})) {
      return xa_be_x64_tc_ovf_find_slots(al_tail(xs), ref_lbls, wr_cnt, bad_slot, reg_m, slot_m);
    } else if ((op == int64_t{2}) ||
      (op == int64_t{4}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{16}) ||
      (op == int64_t{70}) ||
      ((op >= int64_t{23}) && (op <= int64_t{27})) ||
      ((op >= int64_t{31}) && (op <= int64_t{36})) ||
      (op == int64_t{137}) ||
      (op == int64_t{163})) {
      return xa_be_x64_tc_ovf_find_slots(
        al_tail(xs),
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_del(reg_m, al_nth(int64_t{1}, ins)),
        slot_m
      );
    } else {
      return xa_be_x64_tc_ovf_find_slots(al_tail(xs), ref_lbls, wr_cnt, bad_slot, AlMap{}, slot_m);
    }
  }
}

/// Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`.
// local
[[nodiscard]] AlVal xa_be_x64_tc_ovf_rewrite(auto xs, auto slot_m, auto lbl_m, auto defs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{70}) &&
      (al_nth(int64_t{1}, ins) == int64_t{11}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{512}) &&
      al_is_pair(r1) &&
      al_truthy([&]() -> AlVal {
        const auto n1 = al_head(r1);
        return ((al_head(n1) == int64_t{3}) &&
          (al_nth(int64_t{1}, n1) == int64_t{5}) &&
          (al_nth(int64_t{3}, n1) == int64_t{11}) &&
          al_has(slot_m, al_nth(int64_t{2}, n1)));
      }()) &&
      (al_truthy(xa_be_x64_r11_dead_at_p(al_tail(r1), defs)) ||
        al_truthy(xa_be_x64_r11_dead_cfg_p(al_tail(r1), lbl_m, defs)))) {
      return xa_be_x64_tc_ovf_rewrite(al_tail(r1), slot_m, lbl_m, defs, acc);
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_has(slot_m, al_nth(int64_t{2}, ins))) {
      return xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, acc);
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      return xa_be_x64_tc_ovf_rewrite(
        r1,
        slot_m,
        lbl_m,
        defs,
        al_cons(al_list(int64_t{70}, al_nth(int64_t{1}, ins), al_get(slot_m, al_nth(int64_t{3}, ins))), acc)
      );
    } else {
      return xa_be_x64_tc_ovf_rewrite(r1, slot_m, lbl_m, defs, al_cons(ins, acc));
    }
  }
}

/// Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70).
[[nodiscard]] AlVal xa_be_x64_tc_ovf_leaf_fwd(auto ir) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto sc = xa_be_x64_tc_ovf_scan(ir, AlMap{}, AlMap{}, AlMap{}, AlMap{}, nullptr);
    if (al_is_null(sc)) {
      return ir;
    } else {
      const auto defs = al_nth(int64_t{0}, sc);
      const auto succs_m = xa_be_x64_tc_ovf_cfg_build(ir, nullptr, defs, AlMap{});
      if (!(al_truthy(xa_be_x64_tc_ovf_acyclic_p(al_map_keys(defs), AlMap{}, succs_m)))) {
        return ir;
      } else {
        const auto slot_m = xa_be_x64_tc_ovf_find_slots(
          ir,
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          al_nth(int64_t{3}, sc),
          AlMap{},
          AlMap{}
        );
        if (al_len(slot_m) == int64_t{0}) {
          return ir;
        } else {
          return xa_be_x64_tc_ovf_rewrite(ir, slot_m, xa_be_x64_tc_ovf_lbl_tails(ir), defs, nullptr);
        }
      }
    }
  }
}

/// Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`).
// local
[[nodiscard]] AlVal xa_air_ipa_fix_pidx_map(auto params, int64_t idx, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = al_str(xa_air_v_param_type(p));
    const auto pf = xa_air_v_param_facts(p);
    return xa_air_ipa_fix_pidx_map(
      al_tail(params),
      al_fx_add(idx, int64_t{1}),
      al_if((al_equal(ty, "val") && (!(al_truthy(xa_air_v_has_fact_p(pf, "fix"))))), [&]() { return al_put(acc, nm, idx); }, [&]() { return acc; })
    );
  }
}

/// Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_scan_entry(auto insts, int64_t i, int64_t n, auto pidx_m, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto nacc = [&]() -> AlVal {
      if (al_equal(op, "h.check") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind")) &&
        al_equal(xa_air_v_op_arg1(al_head(args)), "fix") &&
        al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("var"))) {
        const auto idx = al_get(pidx_m, xa_air_v_op_arg1(al_head(al_tail(args))));
        if (al_is_null(idx)) {
          return acc;
        } else {
          return al_put(acc, idx, true);
        }
      } else {
        return acc;
      }
    }();
    return xa_air_ipa_fix_scan_entry(insts, al_fx_add(i, int64_t{1}), n, pidx_m, nacc);
  }
}

/// Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_cands(auto funcs, auto acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto fn = al_head(funcs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact")))) &&
        (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}) &&
        (nb >= int64_t{1}) &&
        (!al_is_null(blkidx)) &&
        (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) &&
        (!(al_truthy(xa_air_ipa_has_handler_p(blks, int64_t{0}, nb)))) &&
        (!(al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blks, int64_t{0}, nb, blkidx))))) {
        const auto blk0 = al_at_c<0>(blks);
        const auto pidx_m = xa_air_ipa_fix_pidx_map(xa_air_blk_params(blk0), int64_t{0}, AlMap{});
        const auto min_fix = ((al_len(pidx_m) > int64_t{6}) ? int64_t{1} : int64_t{2});
        const auto insts = xa_air_blk_insts(blk0);
        const auto fm = al_if((al_len(pidx_m) < min_fix), [&]() { return AlMap{}; }, [&]() { return xa_air_ipa_fix_scan_entry(insts, int64_t{0}, al_len(insts), pidx_m, AlMap{}); });
        if (al_len(fm) >= min_fix) {
          return al_put(acc, xa_air_fn_name(fn), al_cons(fn, fm));
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xa_air_ipa_fix_cands(al_tail(funcs), nacc);
  }
}

/// Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_edges_ok_p(auto edges, int64_t pos, auto blks, auto vt, auto inc_m, int64_t fuel) {
  if (al_is_null(edges)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto args = al_head(edges);
    return al_and(
      (pos < xa_list_len(args)),
      [&]() -> AlVal {
        return xa_air_ipa_fix_op_p(al_nth(pos, args), blks, vt, inc_m, fuel);
      }
    );
  }())) {
    return xa_air_ipa_fix_edges_ok_p(al_tail(edges), pos, blks, vt, inc_m, fuel);
  } else {
    return nullptr;
  }
}

/// Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_bp_pos(auto bparams, auto nm, int64_t i) {
  if (al_is_null(bparams)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(bparams)), nm)) {
    return i;
  } else {
    return xa_air_ipa_fix_bp_pos(al_tail(bparams), nm, al_fx_add(i, int64_t{1}));
  }
}

/// True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi).
// local
[[nodiscard]] AlVal xa_air_ipa_fix_op_p(auto opnd, auto blks, auto vt, auto inc_m, int64_t fuel) {
  const auto tag = xa_air_v_op_tag(opnd);
  if (al_eq(tag, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    return al_and(
      al_is_int(v),
      [&]() -> AlVal {
        return al_and((!al_is_f64(v)), [&]() -> AlVal { return xa_air_l_fixnum_fits(v); });
      }
    );
  } else if (al_eq(tag, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    const auto ve = al_get(vt, vn);
    if (al_is_null(ve)) {
      return nullptr;
    } else if (al_truthy(xa_air_v_has_fact_p(al_nth(int64_t{2}, ve), "fix"))) {
      return true;
    } else if ((al_nth(int64_t{3}, ve) >= int64_t{0}) && (al_nth(int64_t{4}, ve) >= int64_t{0})) {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto args = xa_air_inst_args(ins);
      return (al_equal(xa_air_opt_h_def_proven_fact(op, args), "fix") ||
        (al_equal(op, "h.check") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind")) &&
          al_equal(xa_air_v_op_arg1(al_head(args)), "fix")));
    } else if ((fuel > int64_t{0}) &&
      (al_nth(int64_t{3}, ve) > int64_t{0}) &&
      (al_nth(int64_t{4}, ve) < int64_t{0})) {
      const auto blk = al_vec_ref(blks, al_nth(int64_t{3}, ve));
      const auto pos = xa_air_ipa_fix_bp_pos(xa_air_blk_params(blk), vn, int64_t{0});
      const auto eds = al_get(inc_m, xa_air_blk_name(blk));
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))),
        [&]() -> AlVal {
          return al_and(
            (pos >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(eds),
                [&]() -> AlVal {
                  return xa_air_ipa_fix_edges_ok_p(eds, pos, blks, vt, inc_m, al_fx_sub(fuel, int64_t{1}));
                }
              );
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`.
[[nodiscard]] AlVal xa_air_ipa_fix_args_ok_p(auto cargs, int64_t idx, auto fix_idx_m, auto blks, auto vt, auto inc_m) {
  if (al_is_null(cargs)) {
    return true;
  } else if (al_has(fix_idx_m, idx) &&
    (!(al_truthy(xa_air_ipa_fix_op_p(al_head(cargs), blks, vt, inc_m, int64_t{2}))))) {
    return nullptr;
  } else {
    return xa_air_ipa_fix_args_ok_p(
      al_tail(cargs),
      al_fx_add(idx, int64_t{1}),
      fix_idx_m,
      blks,
      vt,
      inc_m
    );
  }
}

/// Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_add_pfacts(auto params, int64_t idx, auto fix_idx_m, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto pf = xa_air_v_param_facts(p);
    const auto np = al_if((al_has(fix_idx_m, idx) && (!(al_truthy(xa_air_v_has_fact_p(pf, "fix"))))), [&]() { return al_list(nm, ty, al_cons("fix", pf)); }, [&]() { return p; });
    return xa_air_ipa_fix_add_pfacts(
      al_tail(params),
      al_fx_add(idx, int64_t{1}),
      fix_idx_m,
      al_cons(np, acc)
    );
  }
}

/// Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`).
[[nodiscard]] AlVal xa_air_ipa_fix_fresh_name(auto base, int64_t id, auto fm) {
  const auto cand = al_if((id == int64_t{0}), [&]() { return al_cat(base, "__fx"); }, [&]() { return al_cat(base, al_cat("__fx_", al_str(id))); });
  if (al_has(fm, cand)) {
    return xa_air_ipa_fix_fresh_name(base, al_fx_add(id, int64_t{1}), fm);
  } else {
    return cand;
  }
}

/// Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters.
[[nodiscard]] AlVal xa_air_ipa_fix_make_clone(auto fn, auto fix_idx_m, auto new_name) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto blk0 = al_at_c<0>(blks);
  const auto nparams = xa_air_ipa_fix_add_pfacts(xa_air_blk_params(blk0), int64_t{0}, fix_idx_m, nullptr);
  const auto nblk0 = xa_air_mk_blk(
    int64_t{0},
    xa_air_blk_name(blk0),
    nparams,
    xa_air_blk_insts(blk0),
    xa_air_blk_term(blk0),
    xa_air_blk_attrs(blk0)
  );
  const auto nblks = xa_air_opt_h_merge_blks(
    blks,
    int64_t{0},
    nb,
    al_put(AlMap{}, int64_t{0}, nblk0),
    nullptr
  );
  const auto nattrs = al_cons(al_list(al_sym("ipa-owner"), xa_air_ipa_origin_name(fn)), xa_air_ipa_strip_clone_attrs(xa_air_fn_attrs(fn), nullptr));
  const auto cfn = xa_air_mk_fn(
    new_name,
    nparams,
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    nblks,
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    nattrs
  );
  return xa_air_opt_rebuild_fn(cfn, nblks);
}

/// Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module).
// local
[[nodiscard]] AlVal xa_air_ipa_fix_rw_insts(auto insts, int64_t i, int64_t n, auto caller_nm, auto blks, auto vt, auto inc_m, auto cands, auto st, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      st,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto cn = [&]() -> AlVal {
      if (al_equal(op, "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "unique"))))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const auto ent = al_if((al_is_null(cn) || al_equal(cn, caller_nm)), [&]() { return nullptr; }, [&]() { return al_get(cands, cn); });
    if ((!al_is_null(ent)) &&
      (xa_list_len(al_tail(args)) == xa_list_len(xa_air_fn_params(al_head(ent)))) &&
      al_truthy(xa_air_ipa_fix_args_ok_p(al_tail(args), int64_t{0}, al_tail(ent), blks, vt, inc_m))) {
      const auto cl_m = al_nth(int64_t{0}, st);
      const auto fm = al_nth(int64_t{1}, st);
      const auto clones = al_nth(int64_t{2}, st);
      const auto cnt = al_nth(int64_t{3}, st);
      const auto existing = al_get(cl_m, cn);
      if (!al_is_null(existing)) {
        const auto nins = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_cons(al_list(al_sym("imm-sym"), existing), al_tail(args)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          attrs
        );
        return xa_air_ipa_fix_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_nm,
          blks,
          vt,
          inc_m,
          cands,
          st,
          al_cons(nins, acc),
          true
        );
      } else if (cnt >= int64_t{64}) {
        return xa_air_ipa_fix_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_nm,
          blks,
          vt,
          inc_m,
          cands,
          st,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto new_nm = xa_air_ipa_fix_fresh_name(cn, int64_t{0}, fm);
        const auto cfn = xa_air_ipa_fix_make_clone(al_head(ent), al_tail(ent), new_nm);
        const auto nst = al_list(
          al_put(cl_m, cn, new_nm),
          al_put(fm, new_nm, cfn),
          al_cons(cfn, clones),
          al_fx_add(cnt, int64_t{1})
        );
        const auto nins = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          al_cons(al_list(al_sym("imm-sym"), new_nm), al_tail(args)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          attrs
        );
        return xa_air_ipa_fix_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_nm,
          blks,
          vt,
          inc_m,
          cands,
          nst,
          al_cons(nins, acc),
          true
        );
      }
    } else {
      return xa_air_ipa_fix_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        caller_nm,
        blks,
        vt,
        inc_m,
        cands,
        st,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_rw_blks(auto blks, int64_t b, int64_t nb, auto caller_nm, auto vt, auto inc_m, auto cands, auto st, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }),
      st,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_ipa_fix_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      caller_nm,
      blks,
      vt,
      inc_m,
      cands,
      st,
      nullptr,
      nullptr
    );
    const auto rt = xa_air_ipa_fix_rw_term(
      xa_air_blk_term(blk),
      caller_nm,
      blks,
      vt,
      inc_m,
      cands,
      al_nth(int64_t{1}, r)
    );
    const auto bchg = al_or(al_nth(int64_t{2}, r), [&]() -> AlVal { return al_nth(int64_t{2}, rt); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          al_nth(int64_t{0}, rt),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_ipa_fix_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      caller_nm,
      vt,
      inc_m,
      cands,
      al_nth(int64_t{1}, rt),
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_has_site_p(auto blks, int64_t b, int64_t nb, auto caller_nm, auto cands) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_h_inline_insts_site_p(
      xa_air_blk_insts(al_vec_ref(blks, b)),
      int64_t{0},
      al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
      cands,
      caller_nm
    )) ||
    al_truthy(xa_air_ipa_fix_term_site_p(xa_air_blk_term(al_vec_ref(blks, b)), cands, caller_nm))) {
    return true;
  } else {
    return xa_air_ipa_fix_has_site_p(blks, al_fx_add(b, int64_t{1}), nb, caller_nm, cands);
  }
}

/// Loop over all module functions rewriting provably-`"fix"` calls to specialized clones.
// local
[[nodiscard]] AlVal xa_air_ipa_fix_fns_loop(auto fns, auto cands, auto st, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(acc), st, chg);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto nm = xa_air_fn_name(fn);
    if (!(al_truthy(xa_air_ipa_fix_has_site_p(blks, int64_t{0}, nb, nm, cands)))) {
      return xa_air_ipa_fix_fns_loop(al_tail(fns), cands, st, al_cons(fn, acc), chg);
    } else {
      const auto inc_m = xa_air_ipa_collect_inc(blks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_ipa_fix_rw_blks(
        blks,
        int64_t{0},
        nb,
        nm,
        xa_air_fn_valtbl(fn),
        inc_m,
        cands,
        st,
        nullptr,
        nullptr
      );
      const auto nfn = al_if(al_truthy(al_nth(int64_t{2}, r)), [&]() { return xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, r)); }, [&]() { return fn; });
      return xa_air_ipa_fix_fns_loop(
        al_tail(fns),
        cands,
        al_nth(int64_t{1}, r),
        al_cons(nfn, acc),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
      );
    }
  }
}

/// Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`.
[[nodiscard]] AlVal xa_air_opt_h_inline_const_args(auto cargs, auto vt, int64_t acc) {
  if (al_is_null(cargs)) {
    return acc;
  } else {
    const auto op = al_head(cargs);
    const auto tag = xa_air_v_op_tag(op);
    const auto is_c = [&]() -> AlVal {
      if (al_eq(tag, al_sym("imm-i")) ||
        al_eq(tag, al_sym("imm-nil")) ||
        al_eq(tag, al_sym("imm-t"))) {
        return true;
      } else if (al_eq(tag, al_sym("var"))) {
        const auto ve = al_get(vt, xa_air_v_op_arg1(op));
        return ((!al_is_null(ve)) && al_equal(al_nth(int64_t{5}, ve), "h.const"));
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_h_inline_const_args(
      al_tail(cargs),
      vt,
      al_if(al_truthy(is_c), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
/// private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
[[nodiscard]] AlVal xa_air_ipa_spec_fixnum(auto funcs) {
  const auto cands = xa_air_ipa_fix_cands(funcs, AlMap{});
  if (al_len(cands) == int64_t{0}) {
    return xa_air_ipa_mark_sv_nomv(funcs);
  } else {
    const auto fm = xa_air_sroa_fn_map(funcs, AlMap{});
    const auto r = xa_air_ipa_fix_fns_loop(
      funcs,
      cands,
      al_list(AlMap{}, fm, nullptr, int64_t{0}),
      nullptr,
      nullptr
    );
    const auto out = [&]() -> AlVal {
      if (!(al_truthy(al_nth(int64_t{2}, r)))) {
        return funcs;
      } else {
        return xa_append_fast(
          al_nth(int64_t{0}, r),
          al_reverse(al_nth(int64_t{2}, al_nth(int64_t{1}, r)))
        );
      }
    }();
    return xa_air_ipa_mark_sv_nomv(out);
  }
}

