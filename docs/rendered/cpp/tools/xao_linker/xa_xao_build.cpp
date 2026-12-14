// [Alien pure view (cpp) | 144 fns, 0 structs | 49 effectful]
// effects: sys-exec=7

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] XalStrlist xal_ref_mod_entries_loop(XalStrlist ks, std::unordered_map<std::string, std::string> mod_map, XalStrlist acc);
[[nodiscard]] AlVal xal_upre_put_mod_exps(std::string mnm, auto exps, auto pub_set);
[[nodiscard]] std::string xal_format_sexp_lines(auto xs, auto acc);
[[nodiscard]] std::vector<AlVal> xal_pre_push_vec(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> stk);
[[nodiscard]] AlVal xal_pre_put_syms(auto syms, auto acc);
[[nodiscard]] bool xal_pre_mod_exps_hit_p(std::string mnm, auto exps, XalStrset tok_set);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_extract_macro_prelude(XalStrlist srcs, std::string compiler_bin, std::string cache_dir, std::string ts);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_macro_fstats_from_prelude(std::string pre_txt, XalStrlist user_paths, XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw, std::string ts);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_prepare_macro_fstats_full(XalStrlist user_paths, XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw, std::string ts);
[[nodiscard]] AlVal xal_strip_trail_slashes(auto p);
[[nodiscard]] AlVal xal_split_segs(auto s);
[[nodiscard]] AlVal xal_abs_parent(auto cur);

/// Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning.
[[nodiscard]] int64_t xal_mac_tolower(int64_t c) {
  if ((c >= int64_t{65}) && (c <= int64_t{90})) {
    return al_fx_add(c, int64_t{32});
  } else {
    return c;
  }
}

/// Check whether a byte terminates a Lisp symbol token during defmacro prescanning.
[[nodiscard]] bool xal_mac_delim_p(int64_t c) {
  return ((c <= int64_t{32}) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{59}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{44}) ||
    (c == int64_t{96}));
}

/// Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search.
[[nodiscard]] int64_t xal_mac_skip_cmt(std::string s, int64_t i, int64_t n) {
  const auto nl = al_bytes_find_byte(s, i, int64_t{10});
  if (nl < int64_t{0}) {
    return n;
  } else {
    return nl;
  }
}

/// Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning.
[[nodiscard]] int64_t xal_mac_skip_str(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return al_fx_add(i, int64_t{1});
    } else if ((c == int64_t{92}) && (al_fx_add(i, int64_t{1}) < n)) {
      return xal_mac_skip_str(s, al_fx_add(i, int64_t{2}), n);
    } else {
      return xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword.
[[nodiscard]] bool xal_mac_match_at_p(std::string s, int64_t i, int64_t n) {
  return ((al_fx_add(i, int64_t{8}) <= n) &&
    (xal_mac_tolower(al_at(s, i)) == int64_t{100}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{1}))) == int64_t{101}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{2}))) == int64_t{102}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{3}))) == int64_t{109}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{4}))) == int64_t{97}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{5}))) == int64_t{99}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{6}))) == int64_t{114}) &&
    (xal_mac_tolower(al_at(s, al_fx_add(i, int64_t{7}))) == int64_t{111}) &&
    ((al_fx_add(i, int64_t{8}) == n) || xal_mac_delim_p(al_at(s, al_fx_add(i, int64_t{8})))));
}

/// Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning.
[[nodiscard]] int64_t xal_mac_bar_unesc(int64_t c) {
  if (c == int64_t{110}) {
    return int64_t{10};
  } else if (c == int64_t{116}) {
    return int64_t{9};
  } else if (c == int64_t{114}) {
    return int64_t{13};
  } else if (c == int64_t{34}) {
    return int64_t{34};
  } else if (c == int64_t{92}) {
    return int64_t{92};
  } else {
    return c;
  }
}

/// Return the expected lowercase ASCII byte at offset pos of 'defmacro'.
[[nodiscard]] int64_t xal_mac_defmacro_byte(int64_t pos) {
  if (pos == int64_t{0}) {
    return int64_t{100};
  } else if (pos == int64_t{1}) {
    return int64_t{101};
  } else if (pos == int64_t{2}) {
    return int64_t{102};
  } else if (pos == int64_t{3}) {
    return int64_t{109};
  } else if (pos == int64_t{4}) {
    return int64_t{97};
  } else if (pos == int64_t{5}) {
    return int64_t{99};
  } else if (pos == int64_t{6}) {
    return int64_t{114};
  } else if (pos == int64_t{7}) {
    return int64_t{111};
  } else {
    return int64_t{-1};
  }
}

/// Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'.
[[nodiscard]] std::pair<bool, int64_t> xal_mac_scan_bar(std::string s, int64_t idx, int64_t n, int64_t pos, bool ok) {
  if (idx >= n) {
    return std::pair<bool, int64_t>{nullptr, n};
  } else {
    const auto c = al_at(s, idx);
    if (c == int64_t{124}) {
      return std::pair<bool, int64_t>{al_and(ok, [&]() -> AlVal { return (pos == int64_t{8}); }), al_fx_add(idx, int64_t{1})};
    } else if (c == int64_t{92}) {
      if (al_fx_add(idx, int64_t{1}) >= n) {
        return std::pair<bool, int64_t>{nullptr, n};
      } else {
        const auto uc = xal_mac_bar_unesc(al_at(s, al_fx_add(idx, int64_t{1})));
        const auto nok = al_and(
          ok,
          [&]() -> AlVal {
            return ((pos < int64_t{8}) && (xal_mac_tolower(uc) == xal_mac_defmacro_byte(pos)));
          }
        );
        return xal_mac_scan_bar(
          s,
          al_fx_add(idx, int64_t{2}),
          n,
          al_fx_add(pos, int64_t{1}),
          al_truthy(nok)
        );
      }
    } else {
      const auto nok = al_and(
        ok,
        [&]() -> AlVal {
          return ((pos < int64_t{8}) && (xal_mac_tolower(c) == xal_mac_defmacro_byte(pos)));
        }
      );
      return xal_mac_scan_bar(
        s,
        al_fx_add(idx, int64_t{1}),
        n,
        al_fx_add(pos, int64_t{1}),
        al_truthy(nok)
      );
    }
  }
}

/// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro.
[[nodiscard]] bool xal_may_have_defmacro_loop(std::string s, int64_t i, int64_t n, bool prev_delim) {
  if (i >= n) {
    return false;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{59}) {
      return xal_may_have_defmacro_loop(s, xal_mac_skip_cmt(s, al_fx_add(i, int64_t{1}), n), n, true);
    } else if (c == int64_t{34}) {
      return xal_may_have_defmacro_loop(s, xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n), n, true);
    } else if (prev_delim && (c == int64_t{124})) {
      const auto res = xal_mac_scan_bar(s, al_fx_add(i, int64_t{1}), n, int64_t{0}, true);
      if (al_truthy(al_head(res))) {
        return true;
      } else {
        return xal_may_have_defmacro_loop(s, al_tail(res), n, true);
      }
    } else if (xal_mac_delim_p(c)) {
      return xal_may_have_defmacro_loop(s, al_fx_add(i, int64_t{1}), n, true);
    } else if (prev_delim && xal_mac_match_at_p(s, i, n)) {
      return true;
    } else {
      return xal_may_have_defmacro_loop(s, al_fx_add(i, int64_t{1}), n, false);
    }
  }
}

/// Rule out ordinary macro-free units with native byte search before the exact lexical scan.
/// A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
// local
[[nodiscard]] bool xal_may_have_defmacro_p(std::optional<std::string> s) {
  return (al_truthy(s) &&
    ((al_bytes_find_byte(s, int64_t{0}, int64_t{124}) >= int64_t{0}) ||
      (al_string_find(al_string_downcase(s), "defmacro", int64_t{0}) >= int64_t{0})) &&
    al_truthy([&]() -> AlVal {
      const auto n = al_len(s);
      return xal_may_have_defmacro_loop((*s), xal_skip_shebang(s, n), n, true);
    }()));
}

/// Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_any_has_defmacro_loop_with(auto fstats, auto src_map) {
  if (al_is_null(fstats)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto fs = al_head(fstats);
    const auto idx = al_at_c<0>(fs);
    const auto p = al_at_c<1>(fs);
    const auto h16 = al_at_c<4>(fs);
    const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
    const auto src = al_or(cached, [&]() -> AlVal { return xal_read_matching_source(p, h16); });
    if (al_is_null(src)) {
      return std::make_tuple(nullptr, al_cat("Source changed during XAO build: ", p));
    } else if (xal_may_have_defmacro_p(src)) {
      return std::make_tuple(true, nullptr);
    } else {
      return xal_any_has_defmacro_loop_with(al_tail(fstats), src_map);
    }
  }
}

/// Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_package_unit_srcs_loop_with(XalVeclist fstats, auto src_map, XalStrlist shas_rev, XalStrlist srcs_rev) {
  if (al_is_null(fstats)) {
    return std::make_tuple(al_reverse(shas_rev), al_reverse(srcs_rev), nullptr);
  } else {
    const auto fs = al_head(fstats);
    const auto idx = al_at_c<0>(fs);
    const auto p = al_at_c<1>(fs);
    const auto h16 = al_at_c<4>(fs);
    const auto cached = al_if(al_truthy(src_map), [&]() { return al_get(src_map, idx); }, [&]() { return nullptr; });
    const auto src = al_or(cached, [&]() -> AlVal { return xal_read_matching_source(p, h16); });
    if (al_is_null(src)) {
      return std::make_tuple(nullptr, nullptr, al_cat("Source changed during XAO build: ", p));
    } else {
      return xal_package_unit_srcs_loop_with(
        al_tail(fstats),
        src_map,
        al_cons(h16, shas_rev),
        al_cons(src, srcs_rev)
      );
    }
  }
}

/// Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_package_unit_srcs_loop(XalVeclist fstats, XalStrlist shas_rev, XalStrlist srcs_rev) {
  return xal_package_unit_srcs_loop_with(fstats, nullptr, shas_rev, srcs_rev);
}

/// Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items.
[[nodiscard]] AlVal xal_prelude_macro_names_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_is_sym(al_head(it))) {
      const auto tag = al_string_downcase(al_str(al_head(it)));
      if (al_equal(tag, "xao-pre-item") &&
        al_is_pair(al_tail(it)) &&
        al_is_pair(al_tail(al_tail(it))) &&
        al_is_null(al_tail(al_tail(al_tail(it))))) {
        const auto form = al_nth(int64_t{2}, it);
        if (al_is_pair(form) &&
          al_is_sym(al_head(form)) &&
          al_equal(al_string_downcase(al_str(al_head(form))), "defmacro") &&
          al_is_pair(al_tail(form)) &&
          al_is_sym(al_nth(int64_t{1}, form))) {
          return xal_prelude_macro_names_loop(
            al_tail(items),
            al_put(acc, al_string_downcase(al_str(al_nth(int64_t{1}, form))), true)
          );
        } else {
          return xal_prelude_macro_names_loop(al_tail(items), acc);
        }
      } else if (al_equal(tag, "xao-pre-alias") ||
        (al_equal(tag, "xao-pre-types") &&
          al_is_pair(al_tail(it)) &&
          al_is_null(al_tail(al_tail(it)))) ||
        (al_equal(tag, "xao-pre-mods") &&
          al_is_pair(al_tail(it)) &&
          al_is_null(al_tail(al_tail(it))))) {
        return xal_prelude_macro_names_loop(al_tail(items), acc);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion.
// effects: !try
[[nodiscard]] AlVal xal_prelude_macro_names(auto pre_txt) {
  const auto pr = xal_dup_parse(pre_txt);
  if (al_truthy(al_head(pr))) {
    return xal_prelude_macro_names_loop(al_tail(pr), AlMap{});
  } else {
    return nullptr;
  }
}

/// Conservatively scan a unit's source for defmacro/module/import/__xam_*/escapes/control bytes or any macro name in pmset.
[[nodiscard]] AlVal xal_unit_needs_mexp_loop(auto s, auto i, auto n, auto pmset) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_unit_needs_mexp_loop(s, al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})), n, pmset);
    } else if (c < int64_t{32}) {
      return true;
    } else if (c == int64_t{59}) {
      return xal_unit_needs_mexp_loop(
        s,
        xal_mac_skip_cmt(
          al_narrow<std::string>(s),
          al_fx_add(i, int64_t{1}),
          al_narrow<int64_t>(n)
        ),
        n,
        pmset
      );
    } else if (c == int64_t{34}) {
      return xal_unit_needs_mexp_loop(
        s,
        xal_mac_skip_str(
          al_narrow<std::string>(s),
          al_fx_add(i, int64_t{1}),
          al_narrow<int64_t>(n)
        ),
        n,
        pmset
      );
    } else if ((c == int64_t{124}) || (c == int64_t{92})) {
      return true;
    } else if (al_truthy(xal_prescan_delim_p(c))) {
      return xal_unit_needs_mexp_loop(s, al_fx_add(i, int64_t{1}), n, pmset);
    } else {
      const auto e = xal_prescan_atom_end(s, i, n);
      if ((e < n) &&
        ((al_at(s, e) == int64_t{124}) ||
          (al_at(s, e) == int64_t{92}) ||
          ((al_at(s, e) < int64_t{32}) &&
            (!((al_at(s, e) == int64_t{9}) ||
              (al_at(s, e) == int64_t{10}) ||
              (al_at(s, e) == int64_t{13})))))) {
        return true;
      } else {
        const auto tok = al_string_downcase(al_sub(s, i, e));
        const auto tl = al_len(tok);
        if (al_equal(tok, "defmacro") || al_equal(tok, "module") || al_equal(tok, "import")) {
          return true;
        } else if ((tl >= int64_t{6}) && al_string_eq_at(tok, int64_t{0}, "__xam_")) {
          return true;
        } else if (al_has(pmset, tok)) {
          return true;
        } else {
          return xal_unit_needs_mexp_loop(s, e, n, pmset);
        }
      }
    }
  }
}

/// Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true).
[[nodiscard]] AlVal xal_unit_needs_mexp_p(auto src, auto pmset) {
  if (al_is_null(pmset) || al_is_null(src)) {
    return true;
  } else {
    const auto n = al_len(src);
    return xal_unit_needs_mexp_loop(src, xal_skip_shebang(src, n), n, pmset);
  }
}

/// Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys.
[[nodiscard]] std::string xal_xme_path_narrow(std::string cache_dir, std::string comp_key, int64_t idx, std::string src_sha, std::string types_sha, std::string mac_sha, std::string mods_sha) {
  return xal_path_join(
    cache_dir,
    al_cat("xme_", xal_sha256_multi_hex(al_list(comp_key, "xme6", al_str(idx), src_sha, types_sha, mac_sha, mods_sha)), ".xme")
  );
}

/// Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`.
[[nodiscard]] AlVal xal_index_pre_mod_entries(auto ents, auto acc) {
  if (!al_is_pair(ents)) {
    return acc;
  } else {
    const auto e = al_head(ents);
    return xal_index_pre_mod_entries(
      al_tail(ents),
      al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_put(acc, al_string_downcase(al_head(e)), al_format_sexp(e)); }, [&]() { return acc; })
    );
  }
}

/// Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys.
[[nodiscard]] AlVal xal_split_prelude_parts(auto items, auto types_sha, auto mod_map, auto all_mods_sha, auto mac_acc) {
  if (!al_is_pair(items)) {
    return std::vector<AlVal>{
      types_sha,
      mod_map,
      all_mods_sha,
      xal_sha256_multi_hex(al_reverse(mac_acc)),
    };
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_is_sym(al_head(it))) {
      const auto tag = al_string_downcase(al_str(al_head(it)));
      if (al_equal(tag, "xao-pre-types") &&
        al_is_pair(al_tail(it)) &&
        al_is_null(al_tail(al_tail(it)))) {
        return xal_split_prelude_parts(
          al_tail(items),
          xal_sha256_hex(al_format_sexp(it)),
          mod_map,
          all_mods_sha,
          mac_acc
        );
      } else if (al_equal(tag, "xao-pre-mods") &&
        al_is_pair(al_tail(it)) &&
        al_is_null(al_tail(al_tail(it)))) {
        return xal_split_prelude_parts(
          al_tail(items),
          types_sha,
          xal_index_pre_mod_entries(al_head(al_tail(it)), mod_map),
          xal_sha256_hex(al_format_sexp(it)),
          mac_acc
        );
      } else {
        return xal_split_prelude_parts(
          al_tail(items),
          types_sha,
          mod_map,
          all_mods_sha,
          al_cons(al_format_sexp(it), mac_acc)
        );
      }
    } else {
      return xal_split_prelude_parts(
        al_tail(items),
        types_sha,
        mod_map,
        all_mods_sha,
        al_cons(al_format_sexp(it), mac_acc)
      );
    }
  }
}

/// Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable.
// effects: !try
[[nodiscard]] std::vector<AlVal> xal_split_prelude(std::string pre_txt, std::string pre_sha) {
  const auto pr = xal_dup_parse(pre_txt);
  if (al_truthy(al_head(pr))) {
    return xal_split_prelude_parts(al_tail(pr), "", AlMap{}, "", nullptr);
  } else {
    return std::vector<AlVal>{pre_sha, AlMap{}, pre_sha, pre_sha};
  }
}

/// Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
/// Returns `(values has-mod-imp ref-set conservative-p)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_unit_mod_refs_loop(std::string s, int64_t i, int64_t n, std::unordered_map<std::string, std::string> mod_map, bool after_lp, bool want_imp, bool has_mi, XalStrset refs) {
  if (i >= n) {
    return std::make_tuple(has_mi, refs, nullptr);
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_unit_mod_refs_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        mod_map,
        after_lp,
        want_imp,
        has_mi,
        refs
      );
    } else if (c < int64_t{32}) {
      return std::make_tuple(true, refs, true);
    } else if (c == int64_t{59}) {
      return xal_unit_mod_refs_loop(
        s,
        xal_mac_skip_cmt(s, al_fx_add(i, int64_t{1}), n),
        n,
        mod_map,
        after_lp,
        want_imp,
        has_mi,
        refs
      );
    } else if (c == int64_t{34}) {
      return xal_unit_mod_refs_loop(
        s,
        xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n),
        n,
        mod_map,
        false,
        false,
        has_mi,
        refs
      );
    } else if ((c == int64_t{124}) || (c == int64_t{92})) {
      return std::make_tuple(true, refs, true);
    } else if (c == int64_t{40}) {
      return xal_unit_mod_refs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        mod_map,
        true,
        false,
        has_mi,
        refs
      );
    } else if (al_truthy(xal_prescan_delim_p(c))) {
      return xal_unit_mod_refs_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        mod_map,
        false,
        false,
        has_mi,
        refs
      );
    } else {
      const auto e = xal_prescan_atom_end(s, i, n);
      if ((e < n) &&
        ((al_at(s, e) == int64_t{124}) ||
          (al_at(s, e) == int64_t{92}) ||
          ((al_at(s, e) < int64_t{32}) &&
            (!((al_at(s, e) == int64_t{9}) ||
              (al_at(s, e) == int64_t{10}) ||
              (al_at(s, e) == int64_t{13})))))) {
        return std::make_tuple(true, refs, true);
      } else {
        const auto tok = al_string_downcase(al_sub(s, i, e));
        const auto sl = al_string_find(tok, "/", int64_t{0});
        const auto pfx = al_if((sl > int64_t{0}), [&]() { return al_sub(tok, int64_t{0}, sl); }, [&]() { return ""; });
        const auto refs1 = al_if(want_imp, [&]() { return al_put(refs, tok, true); }, [&]() { return refs; });
        const auto refs2 = al_if(((sl > int64_t{0}) && al_has(mod_map, pfx)), [&]() { return al_put(refs1, pfx, true); }, [&]() { return refs1; });
        const auto is_imp = al_and(after_lp, [&]() -> AlVal { return al_equal(tok, "import"); });
        const auto is_mod = al_and(after_lp, [&]() -> AlVal { return al_equal(tok, "module"); });
        return xal_unit_mod_refs_loop(
          s,
          e,
          n,
          mod_map,
          false,
          al_truthy(is_imp),
          (has_mi || al_truthy(is_imp) || al_truthy(is_mod)),
          refs2
        );
      }
    }
  }
}

/// Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_unit_narrow_pre_shas(std::string src, std::vector<AlVal> pre_parts) {
  const auto types_sha = al_at_c<0>(pre_parts);
  const auto mod_map = al_at_c<1>(pre_parts);
  const auto all_mods_sha = al_at_c<2>(pre_parts);
  const auto n = al_len(src);
  const auto [has_mi, refs, cons_p] = xal_unit_mod_refs_loop(
    src,
    xal_skip_shebang(src, n),
    n,
    mod_map,
    false,
    false,
    false,
    AlMap{}
  );
  if (!al_truthy(has_mi)) {
    return std::make_tuple("", "");
  } else if (al_truthy(cons_p)) {
    return std::make_tuple(types_sha, all_mods_sha);
  } else {
    const auto ks = xal_sort_str_list(al_map_keys(refs));
    const auto ms = xal_ref_mod_entries_loop(ks, mod_map, nullptr);
    return std::make_tuple(types_sha, al_if(al_is_null(ms), [&]() { return ""; }, [&]() { return xal_sha256_multi_hex(ms); }));
  }
}

/// Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`.
[[nodiscard]] XalStrlist xal_ref_mod_entries_loop(XalStrlist ks, std::unordered_map<std::string, std::string> mod_map, XalStrlist acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xal_ref_mod_entries_loop(
      al_tail(ks),
      mod_map,
      al_cons(al_cat(k, ":", al_map_get_or(mod_map, k, "")), acc)
    );
  }
}

/// Return the index of the first `/` byte in `s[i..n)`, or -1 if absent.
// local
[[nodiscard]] int64_t xal_first_slash(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xal_first_slash(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`.
// local
[[nodiscard]] XalStrset xal_pre_add_mac_name(std::string nm, XalStrset acc) {
  const auto low = al_string_downcase(nm);
  const auto n = al_len(low);
  const auto a1 = al_put(acc, low, true);
  const auto sf = xal_first_slash(low, int64_t{0}, n);
  const auto a2 = al_if(((sf > int64_t{0}) && (al_fx_add(sf, int64_t{1}) < n)), [&]() { return al_put(a1, al_sub(low, al_fx_add(sf, int64_t{1}), n), true); }, [&]() { return a1; });
  const auto sl = xal_xif_last_slash(low, int64_t{0}, n, int64_t{-1});
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n) && (!(sl == sf))) {
    return al_put(a2, al_sub(low, al_fx_add(sl, int64_t{1}), n), true);
  } else {
    return a2;
  }
}

/// Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`).
// local
[[nodiscard]] XalStrset xal_pre_add_mod_macs(std::string mnm, auto macs, XalStrset acc) {
  if (!al_is_pair(macs)) {
    return acc;
  } else {
    const auto m = al_head(macs);
    return xal_pre_add_mod_macs(
      mnm,
      al_tail(macs),
      al_if(al_is_str(m), [&]() { return xal_pre_add_mac_name(al_cat(mnm, "/", m), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`.
// local
[[nodiscard]] XalStrset xal_pre_collect_mods_macs(auto ms, XalStrset acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    const auto e = al_head(ms);
    const auto mnm = al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_string_downcase(al_head(e)); }, [&]() { return ""; });
    const auto macs = al_if((al_is_pair(e) && (xal_list_len(e) >= int64_t{5})), [&]() { return al_nth(int64_t{4}, e); }, [&]() { return nullptr; });
    return xal_pre_collect_mods_macs(
      al_tail(ms),
      al_if(((al_len(mnm) > int64_t{0}) && al_is_pair(macs)), [&]() { return xal_pre_add_mod_macs(mnm, macs, acc); }, [&]() { return acc; })
    );
  }
}

/// Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
/// prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
/// or any unrecognized prelude form.
// local
[[nodiscard]] AlVal xal_pre_hdr_scan(auto items, auto hdr_rev, XalStrset mnames, bool has_items) {
  if (al_is_null(items)) {
    if (has_items && (!al_is_null(hdr_rev))) {
      return std::vector<AlVal>{xal_format_sexp_lines(al_reverse(hdr_rev), nullptr), mnames};
    } else {
      return nullptr;
    }
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_is_sym(al_head(it))) {
      const auto tag = al_string_downcase(al_str(al_head(it)));
      if (al_equal(tag, "xao-pre-types") &&
        al_is_pair(al_tail(it)) &&
        al_is_null(al_tail(al_tail(it)))) {
        return xal_pre_hdr_scan(al_tail(items), al_cons(it, hdr_rev), mnames, has_items);
      } else if (al_equal(tag, "xao-pre-mods") &&
        al_is_pair(al_tail(it)) &&
        al_is_null(al_tail(al_tail(it)))) {
        return xal_pre_hdr_scan(
          al_tail(items),
          al_cons(it, hdr_rev),
          xal_pre_collect_mods_macs(al_head(al_tail(it)), mnames),
          has_items
        );
      } else if (al_equal(tag, "xao-pre-item") &&
        al_is_pair(al_tail(it)) &&
        al_is_pair(al_tail(al_tail(it))) &&
        al_is_null(al_tail(al_tail(al_tail(it))))) {
        const auto fm = al_nth(int64_t{2}, it);
        if (al_is_pair(fm) &&
          al_is_sym(al_head(fm)) &&
          al_is_pair(al_tail(fm)) &&
          al_is_sym(al_nth(int64_t{1}, fm))) {
          const auto ft = al_string_downcase(al_str(al_head(fm)));
          const auto fn = al_string_downcase(al_str(al_nth(int64_t{1}, fm)));
          if (al_equal(ft, "defmacro")) {
            return xal_pre_hdr_scan(al_tail(items), hdr_rev, xal_pre_add_mac_name(fn, mnames), true);
          } else if ((al_equal(ft, "def") || al_equal(ft, "def-") || al_equal(ft, "defun")) &&
            (al_len(fn) >= int64_t{6}) &&
            al_string_eq_at(fn, int64_t{0}, "__xam_")) {
            return xal_pre_hdr_scan(al_tail(items), hdr_rev, mnames, true);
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

/// Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude.
// local
// effects: !try
[[nodiscard]] AlVal xal_pre_hdr_info(std::string pre_txt) {
  const auto pr = xal_dup_parse(pre_txt);
  if (al_truthy(al_head(pr))) {
    return xal_pre_hdr_scan(al_tail(pr), nullptr, AlMap{}, false);
  } else {
    return nullptr;
  }
}

/// Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`.
// local
[[nodiscard]] bool xal_tok_hits_mac_p(std::string tok, int64_t tl, XalStrset mnames) {
  if (al_has(mnames, tok)) {
    return true;
  } else {
    const auto sf = xal_first_slash(tok, int64_t{0}, tl);
    if (sf <= int64_t{0}) {
      return false;
    } else {
      return (((al_fx_add(sf, int64_t{1}) < tl) &&
          al_has(mnames, al_sub(tok, al_fx_add(sf, int64_t{1}), tl))) ||
        al_truthy([&]() -> AlVal {
          const auto sl = xal_xif_last_slash(tok, int64_t{0}, tl, int64_t{-1});
          return ((sl > sf) &&
            (al_fx_add(sl, int64_t{1}) < tl) &&
            al_has(mnames, al_sub(tok, al_fx_add(sl, int64_t{1}), tl)));
        }()));
    }
  }
}

/// Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
/// (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
/// `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
/// never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
// local
[[nodiscard]] bool xal_unit_uses_pre_macros_loop(std::string s, int64_t i, int64_t n, XalStrset mnames, bool after_lp, bool has_thr, bool any_hit) {
  if (i >= n) {
    return (has_thr && any_hit);
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xal_unit_uses_pre_macros_loop(
        s,
        al_bytes_skip_ws(s, al_fx_add(i, int64_t{1})),
        n,
        mnames,
        after_lp,
        has_thr,
        any_hit
      );
    } else if (c < int64_t{32}) {
      return true;
    } else if (c == int64_t{59}) {
      return xal_unit_uses_pre_macros_loop(
        s,
        xal_mac_skip_cmt(s, al_fx_add(i, int64_t{1}), n),
        n,
        mnames,
        after_lp,
        has_thr,
        any_hit
      );
    } else if (c == int64_t{34}) {
      return xal_unit_uses_pre_macros_loop(
        s,
        xal_mac_skip_str(s, al_fx_add(i, int64_t{1}), n),
        n,
        mnames,
        false,
        has_thr,
        any_hit
      );
    } else if ((c == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{124})) {
      return true;
    } else if ((c == int64_t{124}) || (c == int64_t{92})) {
      return true;
    } else if ((c == int64_t{44}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})) {
      return xal_unit_uses_pre_macros_loop(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        mnames,
        false,
        has_thr,
        any_hit
      );
    } else if (c == int64_t{40}) {
      return xal_unit_uses_pre_macros_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        mnames,
        true,
        has_thr,
        any_hit
      );
    } else if (al_truthy(xal_prescan_delim_p(c))) {
      return xal_unit_uses_pre_macros_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        mnames,
        false,
        has_thr,
        any_hit
      );
    } else {
      const auto e = xal_prescan_atom_end(s, i, n);
      if ((e < n) &&
        ((al_at(s, e) == int64_t{124}) ||
          (al_at(s, e) == int64_t{92}) ||
          ((al_at(s, e) < int64_t{32}) &&
            (!((al_at(s, e) == int64_t{9}) ||
              (al_at(s, e) == int64_t{10}) ||
              (al_at(s, e) == int64_t{13})))))) {
        return true;
      } else {
        const auto tok = al_string_downcase(al_sub(s, i, e));
        const auto tl = al_len(tok);
        const auto mhit = xal_tok_hits_mac_p(tok, tl, mnames);
        if (al_equal(tok, "defmacro") || al_equal(tok, "macroexpand")) {
          return true;
        } else if (after_lp &&
          (al_equal(tok, "load") || al_equal(tok, "include") || al_equal(tok, "require"))) {
          return true;
        } else if ((tl >= int64_t{6}) && al_string_eq_at(tok, int64_t{0}, "__xam_")) {
          return true;
        } else if (al_truthy(mhit) && (after_lp || has_thr)) {
          return true;
        } else if (after_lp && (al_equal(tok, "->>") || al_equal(tok, "progn"))) {
          if (any_hit) {
            return true;
          } else {
            return xal_unit_uses_pre_macros_loop(s, e, n, mnames, false, true, false);
          }
        } else {
          return xal_unit_uses_pre_macros_loop(
            s,
            e,
            n,
            mnames,
            false,
            has_thr,
            (any_hit || al_truthy(mhit))
          );
        }
      }
    }
  }
}

/// Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true).
// local
[[nodiscard]] bool xal_unit_uses_pre_macros_p(AlVal src, auto mnames) {
  if (al_is_null(mnames) || al_is_null(src)) {
    return true;
  } else {
    const auto n = al_len(src);
    return xal_unit_uses_pre_macros_loop(
      src,
      xal_skip_shebang(src, n),
      n,
      al_narrow<XalStrset>(mnames),
      false,
      false,
      false
    );
  }
}

/// Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
/// header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_xme_collect_loop_ex(XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, auto pmset, std::string pre_path, std::string pre_sha, std::vector<AlVal> pre_parts, auto hdr_ctx, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, XalStrset queued, XalVeclist jobs_rev, std::vector<AlVal> entries_rev, bool need_hdr) {
  if (al_is_null(fstats)) {
    return std::make_tuple(al_reverse(jobs_rev), al_reverse(entries_rev), need_hdr);
  } else {
    const auto fs = al_head(fstats);
    const auto idx = al_at_c<0>(fs);
    const auto p = al_at_c<1>(fs);
    const auto sz = al_at_c<2>(fs);
    const auto h16 = al_at_c<4>(fs);
    const auto src_sha = al_head(src_shas);
    const auto src = al_head(srcs);
    if (!(al_truthy(xal_unit_needs_mexp_p(src, pmset)))) {
      return xal_xme_collect_loop_ex(
        al_tail(fstats),
        al_tail(src_shas),
        al_tail(srcs),
        pmset,
        pre_path,
        pre_sha,
        pre_parts,
        hdr_ctx,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        queued,
        jobs_rev,
        al_cons(al_cons(nullptr, fs), entries_rev),
        need_hdr
      );
    } else {
      const auto [u_types_sha, u_mods_sha] = xal_unit_narrow_pre_shas(src, pre_parts);
      const auto use_hdr = ((!al_is_null(hdr_ctx)) && (!(xal_unit_uses_pre_macros_p(src, al_at_c<2>(hdr_ctx)))));
      const auto eff_mac_sha = al_if(al_truthy(use_hdr), [&]() { return "nomac"; }, [&]() { return al_at_c<3>(pre_parts); });
      const auto eff_pre_path = al_if(al_truthy(use_hdr), [&]() { return al_at_c<0>(hdr_ctx); }, [&]() { return pre_path; });
      const auto eff_pre_sha = al_if(al_truthy(use_hdr), [&]() { return al_at_c<1>(hdr_ctx); }, [&]() { return pre_sha; });
      const auto xp = xal_xme_path_narrow(
        cache_dir,
        comp_key,
        idx,
        src_sha,
        u_types_sha,
        eff_mac_sha,
        u_mods_sha
      );
      const auto need = ((!(al_has(queued, xp))) && (!(al_truthy(xal_authentic_p(secret, xp)))));
      const auto queued2 = al_if(al_truthy(need), [&]() { return al_put(queued, xp, true); }, [&]() { return queued; });
      const auto jobs2 = [&]() -> AlVal {
        if (al_truthy(need)) {
          return al_cons(std::vector<AlVal>{
            al_sym("mexp"),
            compiler_bin,
            p,
            eff_pre_path,
            std::vector<AlVal>{cache_dir, idx, h16, src_sha, eff_pre_sha, comp_key},
            xp,
            sz,
            secret,
          }, jobs_rev);
        } else {
          return jobs_rev;
        }
      }();
      return xal_xme_collect_loop_ex(
        al_tail(fstats),
        al_tail(src_shas),
        al_tail(srcs),
        pmset,
        pre_path,
        pre_sha,
        pre_parts,
        hdr_ctx,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        queued2,
        jobs2,
        al_cons(al_cons(true, xp), entries_rev),
        (need_hdr || (al_truthy(need) && al_truthy(use_hdr)))
      );
    }
  }
}

/// Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path).
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_xme_collect_loop(XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, auto pmset, std::string pre_path, std::string pre_sha, std::vector<AlVal> pre_parts, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, XalStrset queued, XalVeclist jobs_rev, std::vector<AlVal> entries_rev) {
  const auto [jobs, entries, _nh] = xal_xme_collect_loop_ex(
    fstats,
    src_shas,
    srcs,
    pmset,
    pre_path,
    pre_sha,
    pre_parts,
    nullptr,
    comp_key,
    cache_dir,
    compiler_bin,
    secret,
    queued,
    jobs_rev,
    entries_rev,
    false
  );
  return std::make_tuple(jobs, entries);
}

/// Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
/// import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xal_xme_load_fstats(std::vector<AlVal> entries, std::string secret, int64_t idx, XalStrlist paths_rev, XalVeclist fstats_rev, std::unordered_map<std::string, int64_t> mowners, std::unordered_map<std::string, int64_t> iowners) {
  if (al_list_empty(entries)) {
    return std::make_tuple(al_reverse(paths_rev), al_reverse(fstats_rev), mowners, iowners, nullptr);
  } else {
    const auto ent = al_head(entries);
    if (al_is_null(al_head(ent))) {
      const auto fs = al_tail(ent);
      return xal_xme_load_fstats(
        al_tail(entries),
        secret,
        al_fx_add(idx, int64_t{1}),
        al_cons(al_at_c<1>(fs), paths_rev),
        al_cons(fs, fstats_rev),
        mowners,
        iowners
      );
    } else {
      const auto xp = al_tail(ent);
      const auto txt = xal_read_authentic(secret, xp);
      if (al_is_null(txt)) {
        return std::make_tuple(nullptr, nullptr, AlMap{}, AlMap{}, al_cat("Cannot read cached macro expansion: ", xp));
      } else {
        const auto meta = xal_parse_xme_meta(txt);
        if (al_is_null(meta)) {
          return std::make_tuple(nullptr, nullptr, AlMap{}, AlMap{}, al_cat("Malformed cached macro expansion metadata: ", xp));
        } else {
          return xal_xme_load_fstats(
            al_tail(entries),
            secret,
            al_fx_add(idx, int64_t{1}),
            al_cons(xp, paths_rev),
            al_cons(std::vector<AlVal>{idx, xp, al_len(txt), int64_t{0}, xal_hash16(txt)}, fstats_rev),
            xal_put_owner(al_head(meta), idx, mowners),
            xal_put_owner(al_tail(meta), idx, iowners)
          );
        }
      }
    }
  }
}

/// Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear.
[[nodiscard]] std::string xal_upre_path(std::string cache_dir, std::string comp_key, int64_t idx, std::string src_sha, bool may_mac) {
  const auto parts = al_if(may_mac, [&]() { return al_list(comp_key, "xpu4", al_str(idx), src_sha); }, [&]() { return al_list(comp_key, "xpu4", src_sha); });
  return xal_path_join(cache_dir, al_cat("xpu_", xal_sha256_multi_hex(parts), ".xpu"));
}

/// Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record.
// effects: !try
[[nodiscard]] AlVal xal_parse_upre(std::string txt) {
  const auto r = al_try_parse_lisp(txt);
  if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    al_is_pair(al_at_c<1>(r)) &&
    al_is_null(al_tail(al_at_c<1>(r)))) {
    const auto f = al_head(al_at_c<1>(r));
    if (al_is_pair(f) &&
      al_truthy(xal_xif_proper_list_p(f)) &&
      (xal_list_len(f) == int64_t{8}) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "xao-unit-pre")) {
      return f;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Clean up temporary files created by a failed or aborted `'upre` job.
// effects: !fs
[[nodiscard]] AlVal xal_cleanup_upre_tmps(std::vector<AlVal> job, std::string ts) {
  const auto meta = al_at_c<4>(job);
  const auto cdir = al_at_c<0>(meta);
  const auto idx = al_at_c<1>(meta);
  const auto suffix = al_cat("p", al_str(idx), "_", ts, ".aln");
  (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_upresrc_", suffix))));
  (void)(al_sys_unlink(xal_path_join(cdir, al_cat(".tmp_upreout_", suffix))));
  return xal_cleanup_atomic_tmps(al_at_c<5>(job), al_cat("upre", al_str(idx)), ts);
}

/// Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xal_exec_upre_job_nt(std::vector<AlVal> job, std::string ts) {
  const auto comp = al_at_c<1>(job);
  const auto src_path = al_at_c<2>(job);
  const auto meta = al_at_c<4>(job);
  const auto out = al_at_c<5>(job);
  const auto secret = al_at_c<7>(job);
  const auto cdir = al_at_c<0>(meta);
  const auto idx = al_at_c<1>(meta);
  const auto src_h16 = al_at_c<2>(meta);
  const auto src_sha = al_at_c<3>(meta);
  const auto source = xal_read_matching_source_notry(src_path, src_h16);
  const auto suffix = al_cat("p", al_str(idx), "_", ts, ".aln");
  const auto src_tmp = xal_path_join(cdir, al_cat(".tmp_upresrc_", suffix));
  const auto out_tmp = xal_path_join(cdir, al_cat(".tmp_upreout_", suffix));
  if (al_is_null(source) || (!(al_equal(xal_sha256_hex(source), src_sha)))) {
    return al_cat("Source changed during XAO build: ", src_path);
  } else {
    (void)(bytes_write_file(source, src_tmp, int64_t{420}));
    const auto res = al_sys_exec(al_list(
      comp,
      "--call",
      "xa-xao-unit-prelude-slice",
      "--aln-file-arg",
      src_tmp,
      "--arg",
      al_str(idx),
      "--format-program",
      "--out",
      out_tmp
    ), "");
    const auto rc = al_head(res);
    (void)(al_sys_unlink(src_tmp));
    if (!(rc == int64_t{0})) {
      (void)(al_sys_unlink(out_tmp));
      if (al_truthy(xal_xao6_missing_err_p(al_head(al_tail(res)), al_nth(int64_t{2}, res)))) {
        return "__xal_upre_unsupported__";
      } else {
        return al_bytes_concat(al_list(
          "Compiler failed for ",
          src_path,
          " (prelude slice, rc=",
          al_str(rc),
          "):\nstdout: ",
          xal_tail_str(al_head(al_tail(res)), int64_t{800}),
          "\nstderr: ",
          xal_tail_str(al_nth(int64_t{2}, res), int64_t{800})
        ));
      }
    } else {
      const auto st = al_sys_stat(out_tmp);
      if (al_is_null(st) || (al_head(st) <= int64_t{0})) {
        (void)(al_sys_unlink(out_tmp));
        return al_cat("Compiler produced empty prelude slice for ", src_path);
      } else {
        const auto txt = al_read_file(out_tmp);
        (void)(al_sys_unlink(out_tmp));
        if (al_is_null(xal_parse_upre(txt))) {
          return al_cat("Compiler produced malformed prelude slice for ", src_path);
        } else if (al_truthy(xal_atomic_write_auth_ts(
          secret,
          txt,
          out,
          int64_t{420},
          al_cat("upre", al_str(idx)),
          ts
        ))) {
          return nullptr;
        } else {
          return al_cat("Failed writing prelude slice for ", src_path);
        }
      }
    }
  }
}

/// Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_upre_collect_loop(XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, XalStrset queued, XalVeclist jobs_rev, std::vector<AlVal> entries_rev) {
  if (al_is_null(fstats)) {
    return std::make_tuple(al_reverse(jobs_rev), al_reverse(entries_rev));
  } else {
    const auto fs = al_head(fstats);
    const auto idx = al_at_c<0>(fs);
    const auto p = al_at_c<1>(fs);
    const auto sz = al_at_c<2>(fs);
    const auto h16 = al_at_c<4>(fs);
    const auto src_sha = al_head(src_shas);
    const auto src = al_head(srcs);
    const auto xp = xal_upre_path(cache_dir, comp_key, idx, src_sha, xal_may_have_defmacro_p(src));
    const auto hit = xal_read_authentic(secret, xp);
    if (al_truthy(hit)) {
      return xal_upre_collect_loop(
        al_tail(fstats),
        al_tail(src_shas),
        al_tail(srcs),
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        queued,
        jobs_rev,
        al_cons(al_cons(al_sym("hit"), hit), entries_rev)
      );
    } else {
      const auto need = (!(al_has(queued, xp)));
      const auto queued2 = al_if(al_truthy(need), [&]() { return al_put(queued, xp, true); }, [&]() { return queued; });
      const auto jobs2 = [&]() -> AlVal {
        if (al_truthy(need)) {
          return al_cons(std::vector<AlVal>{
            al_sym("upre"),
            compiler_bin,
            p,
            nullptr,
            std::vector<AlVal>{cache_dir, idx, h16, src_sha},
            xp,
            sz,
            secret,
          }, jobs_rev);
        } else {
          return jobs_rev;
        }
      }();
      return xal_upre_collect_loop(
        al_tail(fstats),
        al_tail(src_shas),
        al_tail(srcs),
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        queued2,
        jobs2,
        al_cons(al_cons(al_sym("miss"), xp), entries_rev)
      );
    }
  }
}

/// Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`).
[[nodiscard]] AlVal xal_upre_merge_types(auto ts, auto tmap) {
  if (!al_is_pair(ts)) {
    return tmap;
  } else {
    const auto e = al_head(ts);
    const auto nm = al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_string_downcase(al_head(e)); }, [&]() { return ""; });
    return xal_upre_merge_types(
      al_tail(ts),
      al_if((al_len(nm) == int64_t{0}), [&]() { return tmap; }, [&]() { return al_put(tmap, nm, e); })
    );
  }
}

/// Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs.
[[nodiscard]] AlVal xal_upre_types_list(XalStrlist ks, auto tmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xal_upre_types_list(al_tail(ks), tmap, al_cons(al_get(tmap, al_head(ks)), acc));
  }
}

/// Insert a list of lowercase symbol names into a set map.
[[nodiscard]] AlVal xal_upre_put_strs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xal_upre_put_strs(
      al_tail(xs),
      al_if(al_is_str(al_head(xs)), [&]() { return al_put(acc, al_string_downcase(al_head(xs)), true); }, [&]() { return acc; })
    );
  }
}

/// Insert qualified `mname/exp` names for each module's export list into `pub-set`.
[[nodiscard]] AlVal xal_upre_put_mod_pubs(auto ms, auto pub_set) {
  if (!al_is_pair(ms)) {
    return pub_set;
  } else {
    const auto e = al_head(ms);
    const auto mnm = al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_string_downcase(al_head(e)); }, [&]() { return ""; });
    const auto exps = al_if((al_is_pair(e) && al_is_pair(al_tail(e))), [&]() { return al_head(al_tail(e)); }, [&]() { return nullptr; });
    return xal_upre_put_mod_pubs(
      al_tail(ms),
      al_if((al_len(mnm) == int64_t{0}), [&]() { return pub_set; }, [&]() { return xal_upre_put_mod_exps(mnm, exps, pub_set); })
    );
  }
}

/// Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`.
[[nodiscard]] AlVal xal_upre_put_mod_exps(std::string mnm, auto exps, auto pub_set) {
  if (!al_is_pair(exps)) {
    return pub_set;
  } else {
    return xal_upre_put_mod_exps(
      mnm,
      al_tail(exps),
      [&]() -> AlVal {
        if (al_is_str(al_head(exps))) {
          const auto q = al_cat(mnm, "/", al_string_downcase(al_head(exps)));
          return al_put(al_put(pub_set, q, true), al_cat("@t:", q), true);
        } else {
          return pub_set;
        }
      }()
    );
  }
}

/// Return true if any external macro reference in `refs` matches a public definition in `pub-set`.
[[nodiscard]] bool xal_upre_refs_hit_pub_p(XalStrlist refs, auto pub_set) {
  if (al_is_null(refs)) {
    return false;
  } else if (al_has(pub_set, al_head(refs))) {
    return true;
  } else {
    return xal_upre_refs_hit_pub_p(al_tail(refs), pub_set);
  }
}

/// Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_upre_merge_mods(auto ms, auto seen, auto acc_rev) {
  if (!al_is_pair(ms)) {
    return std::make_tuple(seen, acc_rev, nullptr);
  } else {
    const auto e = al_head(ms);
    const auto nm = al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_string_downcase(al_head(e)); }, [&]() { return ""; });
    if (al_len(nm) == int64_t{0}) {
      return xal_upre_merge_mods(al_tail(ms), seen, acc_rev);
    } else if (al_has(seen, nm)) {
      return std::make_tuple(seen, acc_rev, al_cat("Module error: duplicate module ", nm));
    } else {
      return xal_upre_merge_mods(al_tail(ms), al_put(seen, nm, true), al_cons(e, acc_rev));
    }
  }
}

/// Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_upre_merge_items(auto items, auto mseen, auto acc_rev, auto dup_p) {
  if (!al_is_pair(items)) {
    return std::make_tuple(mseen, acc_rev, dup_p);
  } else {
    const auto it = al_head(items);
    const auto is_mac = al_and(
      al_is_pair(it),
      [&]() -> AlVal {
        return al_and(
          al_is_sym(al_head(it)),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_string_downcase(al_str(al_head(it))), "xao-pre-item"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(it)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(al_tail(it))),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto fm = al_nth(int64_t{2}, it);
                          return (al_is_pair(fm) &&
                            al_is_sym(al_head(fm)) &&
                            al_equal(al_string_downcase(al_str(al_head(fm))), "defmacro") &&
                            al_is_pair(al_tail(fm)) &&
                            al_is_sym(al_nth(int64_t{1}, fm)));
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
    const auto mnm = al_if(al_truthy(is_mac), [&]() { return al_string_downcase(al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, it)))); }, [&]() { return ""; });
    if (al_truthy(is_mac) && al_has(mseen, mnm)) {
      return xal_upre_merge_items(al_tail(items), mseen, al_cons(it, acc_rev), true);
    } else {
      return xal_upre_merge_items(
        al_tail(items),
        al_if(al_truthy(is_mac), [&]() { return al_put(mseen, mnm, true); }, [&]() { return mseen; }),
        al_cons(it, acc_rev),
        dup_p
      );
    }
  }
}

/// Format a list of S-expressions separated by newlines.
[[nodiscard]] std::string xal_format_sexp_lines(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_format_sexp_lines(
      al_tail(xs),
      al_cons("\n", al_cons(al_format_sexp(al_head(xs)), acc))
    );
  }
}

/// Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
/// `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xal_upre_load_merge_ex(auto entries, auto secret, auto tmap, auto mseen, auto mods_rev, auto macseen, auto items_rev, auto pub_set, auto ext_set, auto has_exp, auto need_full, auto upres_rev) {
  if (al_is_null(entries)) {
    const auto types_list = al_if((al_len(tmap) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xal_upre_types_list(xal_sort_str_list(al_map_keys(tmap)), tmap, nullptr); });
    const auto mods_list = al_reverse(mods_rev);
    const auto hit_pub = xal_upre_refs_hit_pub_p(al_map_keys(ext_set), pub_set);
    if (al_truthy(need_full) || al_truthy(hit_pub)) {
      return std::make_tuple(al_sym("full"), "", nullptr, std::vector<AlVal>{al_reverse(upres_rev), types_list, mods_list});
    } else if (!al_truthy(has_exp)) {
      const auto i1 = al_if(al_is_null(mods_list), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_sym("xao-pre-mods"), mods_list)); });
      const auto i2 = al_if(al_is_null(types_list), [&]() { return i1; }, [&]() { return al_cons(al_list(al_sym("xao-pre-types"), types_list), i1); });
      if (al_list_empty(i2)) {
        return std::make_tuple(al_sym("empty"), "", nullptr, nullptr);
      } else {
        return std::make_tuple(al_sym("priv-only"), xal_format_sexp_lines(i2, nullptr), nullptr, nullptr);
      }
    } else {
      const auto i0 = al_reverse(items_rev);
      const auto i1 = al_if(al_is_null(mods_list), [&]() { return i0; }, [&]() { return al_cons(al_list(al_sym("xao-pre-mods"), mods_list), i0); });
      const auto i2 = al_if(al_is_null(types_list), [&]() { return i1; }, [&]() { return al_cons(al_list(al_sym("xao-pre-types"), types_list), i1); });
      return std::make_tuple(al_sym("ok"), xal_format_sexp_lines(i2, nullptr), nullptr, nullptr);
    }
  } else {
    const auto ent = al_head(entries);
    const auto txt = al_if(al_eq(al_head(ent), al_sym("hit")), [&]() { return al_tail(ent); }, [&]() { return xal_read_authentic(secret, al_tail(ent)); });
    if (al_is_null(txt)) {
      return std::make_tuple(al_sym("full"), "", al_cat("Cannot read cached prelude slice: ", al_if(al_eq(al_head(ent), al_sym("hit")), [&]() { return "<hit>"; }, [&]() { return al_tail(ent); })), nullptr);
    } else {
      const auto f = xal_parse_upre(txt);
      if (al_is_null(f)) {
        return std::make_tuple(al_sym("full"), "", "Malformed cached prelude slice", nullptr);
      } else {
        const auto tmap2 = xal_upre_merge_types(al_nth(int64_t{1}, f), tmap);
        const auto [mseen2, mods2, merr] = xal_upre_merge_mods(al_nth(int64_t{2}, f), mseen, mods_rev);
        if (al_truthy(merr)) {
          return std::make_tuple(al_sym("full"), "", merr, nullptr);
        } else {
          const auto [macseen2, items2, dup_p] = xal_upre_merge_items(al_nth(int64_t{4}, f), macseen, items_rev, nullptr);
          const auto pub2 = xal_upre_put_mod_pubs(
            al_nth(int64_t{2}, f),
            xal_upre_put_strs(al_nth(int64_t{6}, f), pub_set)
          );
          const auto ext2 = xal_upre_put_strs(al_nth(int64_t{7}, f), ext_set);
          return xal_upre_load_merge_ex(
            al_tail(entries),
            secret,
            tmap2,
            mseen2,
            mods2,
            macseen2,
            items2,
            pub2,
            ext2,
            al_or(has_exp, [&]() -> AlVal { return (!(al_is_null(al_nth(int64_t{3}, f)))); }),
            al_or(
              need_full,
              [&]() -> AlVal {
                return al_or((!(al_is_null(al_nth(int64_t{5}, f)))), [&]() -> AlVal { return dup_p; });
              }
            ),
            al_cons(f, upres_rev)
          );
        }
      }
    }
  }
}

/// Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_add_tok(std::string tok, XalStrset tok_set) {
  const auto low = al_string_downcase(tok);
  const auto s1 = al_put(al_put(tok_set, low, true), al_cat("@t:", low), true);
  const auto sl = al_string_find(low, "/", int64_t{0});
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < al_len(low))) {
    const auto mod = al_sub(low, int64_t{0}, sl);
    const auto mem = al_sub(low, al_fx_add(sl, int64_t{1}), al_len(low));
    return al_put(al_put(al_put(s1, mod, true), mem, true), al_cat("@t:", mem), true);
  } else {
    return s1;
  }
}

/// Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_scan_toks(std::string s, int64_t i, int64_t n, XalStrset tok_set) {
  if (i >= n) {
    return tok_set;
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(xal_is_lisp_ws(c))) {
      return xal_pre_scan_toks(s, al_bytes_skip_ws(s, i), n, tok_set);
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      if (nl < int64_t{0}) {
        return tok_set;
      } else {
        return xal_pre_scan_toks(s, al_fx_add(nl, int64_t{1}), n, tok_set);
      }
    } else if (c == int64_t{34}) {
      return xal_pre_scan_toks(s, xal_skip_lisp_str(s, al_fx_add(i, int64_t{1}), n), n, tok_set);
    } else if (c == int64_t{124}) {
      const auto e = xal_skip_bar_sym(s, al_fx_add(i, int64_t{1}), n);
      const auto raw = al_sub(s, i, e);
      const auto nm = xal_bar_name(raw);
      return xal_pre_scan_toks(
        s,
        e,
        n,
        al_if((al_len(nm) > int64_t{0}), [&]() { return xal_pre_add_tok(nm, tok_set); }, [&]() { return tok_set; })
      );
    } else if ((c == int64_t{44}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})) {
      return xal_pre_scan_toks(s, al_fx_add(i, int64_t{2}), n, tok_set);
    } else if (al_truthy(xal_is_lisp_delim(c))) {
      return xal_pre_scan_toks(s, al_fx_add(i, int64_t{1}), n, tok_set);
    } else {
      const auto [e, has_up] = xal_scan_lisp_atom(s, i, n, nullptr);
      const auto tok = al_sub(s, i, e);
      return xal_pre_scan_toks(
        s,
        e,
        n,
        [&]() -> AlVal {
          if (al_len(tok) > int64_t{0}) {
            return xal_pre_add_tok(
              (al_truthy(has_up) ? al_str(al_string_downcase(tok)) : al_str(tok)),
              tok_set
            );
          } else {
            return tok_set;
          }
        }()
      );
    }
  }
}

/// Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively).
// local
[[nodiscard]] bool xal_pre_ast_has_sym_p(std::vector<AlVal> stk, std::string target) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), target)) {
      return true;
    } else if (al_is_pair(x)) {
      return xal_pre_ast_has_sym_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), target);
    } else if (al_is_vec(x)) {
      return xal_pre_ast_has_sym_p(xal_pre_push_vec(x, int64_t{0}, al_len(x), rem), target);
    } else {
      return xal_pre_ast_has_sym_p(rem, target);
    }
  }
}

/// Push vector elements onto an iterative AST worklist.
// local
[[nodiscard]] std::vector<AlVal> xal_pre_push_vec(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> stk) {
  if (i >= n) {
    return stk;
  } else {
    return xal_pre_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_at(v, i), stk));
  }
}

/// Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard).
// local
[[nodiscard]] AlVal xal_pre_mod_exp_set(auto body, auto acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      const auto syms = al_tail(f);
      if (al_is_pair(syms) && al_is_sym(al_head(syms)) && al_equal(al_str(al_head(syms)), "*")) {
        return al_sym("star");
      } else {
        return xal_pre_mod_exp_set(al_tail(body), xal_pre_put_syms(syms, acc));
      }
    } else {
      return xal_pre_mod_exp_set(al_tail(body), acc);
    }
  }
}

/// Insert lowercased symbols from `syms` into `acc`.
// local
[[nodiscard]] AlVal xal_pre_put_syms(auto syms, auto acc) {
  if (!al_is_pair(syms)) {
    return acc;
  } else {
    const auto s = al_head(syms);
    return xal_pre_put_syms(
      al_tail(syms),
      al_if((al_is_sym(s) && (!al_is_null(s))), [&]() { return al_put(acc, al_string_downcase(al_str(s)), true); }, [&]() { return acc; })
    );
  }
}

/// Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads.
// local
[[nodiscard]] std::vector<AlVal> xal_pre_push_list(auto xs, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xal_pre_push_list(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time.
// local
[[nodiscard]] bool xal_pre_dyn_sym_fn_p(std::string hn) {
  return (al_equal(hn, "sym") ||
    al_equal(hn, "string-to-symbol") ||
    al_equal(hn, "parse-lisp") ||
    al_equal(hn, "try-parse-lisp"));
}

/// Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
/// (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
// local
[[nodiscard]] bool xal_pre_ast_calls_sym_p(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      const auto hd = al_head(x);
      if (al_is_sym(hd) && (!al_is_null(hd))) {
        const auto hn = al_string_downcase(al_str(hd));
        if (xal_pre_dyn_sym_fn_p(hn)) {
          return true;
        } else if (al_equal(hn, "funcall") || al_equal(hn, "apply")) {
          if (al_is_pair(al_tail(x)) &&
            al_is_sym(al_head(al_tail(x))) &&
            (!al_is_null(al_head(al_tail(x)))) &&
            xal_pre_dyn_sym_fn_p(al_string_downcase(al_str(al_head(al_tail(x)))))) {
            return true;
          } else {
            return xal_pre_ast_calls_sym_p(xal_pre_push_list(al_tail(x), rem));
          }
        } else {
          return xal_pre_ast_calls_sym_p(xal_pre_push_list(al_tail(x), rem));
        }
      } else {
        return xal_pre_ast_calls_sym_p(al_cons(hd, xal_pre_push_list(al_tail(x), rem)));
      }
    } else if (al_is_vec(x)) {
      return xal_pre_ast_calls_sym_p(xal_pre_push_vec(x, int64_t{0}, al_len(x), rem));
    } else {
      return xal_pre_ast_calls_sym_p(rem);
    }
  }
}

/// Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms.
// local
[[nodiscard]] std::pair<bool, std::pair<bool, bool>> xal_pre_forms_safe_p(auto forms, auto exp_set, bool in_mod, bool has_priv, bool has_sym) {
  if (!al_is_pair(forms)) {
    return std::pair<bool, std::pair<bool, bool>>{(!(has_priv && has_sym)), al_cons(has_priv, has_sym)};
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xal_pre_forms_safe_p(
        al_tail(forms),
        exp_set,
        in_mod,
        has_priv,
        (has_sym || xal_pre_ast_calls_sym_p(std::vector<AlVal>{f}))
      );
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(f))) {
        const auto es = xal_pre_mod_exp_set(al_tail(al_tail(f)), AlMap{});
        const auto sub = xal_pre_forms_safe_p(al_tail(al_tail(f)), es, true, false, false);
        const auto hp2 = al_or(has_priv, [&]() -> AlVal { return al_head(al_tail(sub)); });
        const auto hs2 = al_or(has_sym, [&]() -> AlVal { return al_tail(al_tail(sub)); });
        if ((!al_truthy(al_head(sub))) || (al_truthy(hp2) && al_truthy(hs2))) {
          return std::pair<bool, std::pair<bool, bool>>{nullptr, al_cons(true, true)};
        } else {
          return xal_pre_forms_safe_p(al_tail(forms), exp_set, in_mod, al_truthy(hp2), al_truthy(hs2));
        }
      } else if (al_equal(hn, "defmacro")) {
        const auto body = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return nullptr; });
        const auto mn = [&]() -> AlVal {
          if (al_is_pair(al_tail(f)) &&
            al_is_sym(al_head(al_tail(f))) &&
            (!al_is_null(al_head(al_tail(f))))) {
            return al_string_downcase(al_str(al_head(al_tail(f))));
          } else {
            return "";
          }
        }();
        const auto is_priv = al_and(
          in_mod,
          [&]() -> AlVal {
            return ((!(al_eq(exp_set, al_sym("star")))) && (!(al_has(exp_set, mn))));
          }
        );
        const auto hp2 = al_or(has_priv, [&]() -> AlVal { return is_priv; });
        const auto hs2 = al_or(has_sym, [&]() -> AlVal { return xal_pre_ast_calls_sym_p(std::vector<AlVal>{body}); });
        if (xal_pre_ast_has_sym_p(std::vector<AlVal>{body}, "defmacro") ||
          (al_truthy(hp2) && al_truthy(hs2))) {
          return std::pair<bool, std::pair<bool, bool>>{nullptr, al_cons(true, true)};
        } else {
          return xal_pre_forms_safe_p(al_tail(forms), exp_set, in_mod, al_truthy(hp2), al_truthy(hs2));
        }
      } else {
        const auto hs2 = al_or(has_sym, [&]() -> AlVal { return xal_pre_ast_calls_sym_p(std::vector<AlVal>{f}); });
        if (has_priv && al_truthy(hs2)) {
          return std::pair<bool, std::pair<bool, bool>>{nullptr, al_cons(true, true)};
        } else {
          return xal_pre_forms_safe_p(al_tail(forms), exp_set, in_mod, has_priv, al_truthy(hs2));
        }
      }
    }
  }
}

/// Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`.
// local
[[nodiscard]] std::pair<bool, std::pair<bool, bool>> xal_unit_pre_safety(std::string src) {
  if (xal_may_have_defmacro_p(src)) {
    const auto pr = al_try_parse_lisp(src);
    if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
      return xal_pre_forms_safe_p(al_at_c<1>(pr), al_sym("star"), false, false, false);
    } else {
      return std::pair<bool, std::pair<bool, bool>>{nullptr, al_cons(true, true)};
    }
  } else {
    const auto low = al_string_downcase(src);
    if ((al_string_find(low, "sym", int64_t{0}) < int64_t{0}) &&
      (al_string_find(low, "parse-lisp", int64_t{0}) < int64_t{0})) {
      return std::pair<bool, std::pair<bool, bool>>{true, al_cons(nullptr, nullptr)};
    } else {
      const auto pr = al_try_parse_lisp(src);
      if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
        return std::pair<bool, std::pair<bool, bool>>{true, al_cons(nullptr, xal_pre_ast_calls_sym_p(al_at_c<1>(pr)))};
      } else {
        return std::pair<bool, std::pair<bool, bool>>{nullptr, al_cons(true, true)};
      }
    }
  }
}

/// True when any `(name arity)` pair in `types` matches `tok-set`.
// local
[[nodiscard]] bool xal_pre_types_hit_p(auto ts, XalStrset tok_set) {
  if (!al_is_pair(ts)) {
    return false;
  } else if (al_is_pair(al_head(ts)) &&
    al_is_str(al_head(al_head(ts))) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_string_downcase(al_head(al_head(ts)));
      return (al_has(tok_set, nm) || al_has(tok_set, al_cat("@t:", nm)));
    }())) {
    return true;
  } else {
    return xal_pre_types_hit_p(al_tail(ts), tok_set);
  }
}

/// True when any module name or exported member in `mods` matches `tok-set`.
// local
[[nodiscard]] bool xal_pre_mods_hit_p(auto ms, XalStrset tok_set) {
  if (!al_is_pair(ms)) {
    return false;
  } else {
    const auto e = al_head(ms);
    const auto mnm = al_if((al_is_pair(e) && al_is_str(al_head(e))), [&]() { return al_string_downcase(al_head(e)); }, [&]() { return ""; });
    const auto exps = al_if((al_is_pair(e) && al_is_pair(al_tail(e))), [&]() { return al_head(al_tail(e)); }, [&]() { return nullptr; });
    if (((al_len(mnm) > int64_t{0}) && al_has(tok_set, mnm)) ||
      xal_pre_mod_exps_hit_p(mnm, exps, tok_set)) {
      return true;
    } else {
      return xal_pre_mods_hit_p(al_tail(ms), tok_set);
    }
  }
}

/// True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`.
// local
[[nodiscard]] bool xal_pre_mod_exps_hit_p(std::string mnm, auto exps, XalStrset tok_set) {
  if (!al_is_pair(exps)) {
    return false;
  } else if (al_is_str(al_head(exps)) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_string_downcase(al_head(exps));
      return (al_has(tok_set, nm) ||
        al_has(tok_set, al_cat(mnm, "/", nm)) ||
        al_has(tok_set, al_cat("@t:", mnm, "/", nm)));
    }())) {
    return true;
  } else {
    return xal_pre_mod_exps_hit_p(mnm, al_tail(exps), tok_set);
  }
}

/// True when any public definition name in `pdefs` hits `tok-set`.
// local
[[nodiscard]] bool xal_pre_pdefs_hit_p(auto pdefs, XalStrset tok_set) {
  if (!al_is_pair(pdefs)) {
    return false;
  } else if (al_is_str(al_head(pdefs)) && al_has(tok_set, al_string_downcase(al_head(pdefs)))) {
    return true;
  } else {
    return xal_pre_pdefs_hit_p(al_tail(pdefs), tok_set);
  }
}

/// True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`.
// local
[[nodiscard]] bool xal_upre_hits_toks_p(auto u, XalStrset tok_set) {
  return (xal_pre_types_hit_p(al_nth(int64_t{1}, u), tok_set) ||
    xal_pre_mods_hit_p(al_nth(int64_t{2}, u), tok_set) ||
    xal_pre_pdefs_hit_p(al_nth(int64_t{6}, u), tok_set));
}

/// Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices.
// local
[[nodiscard]] std::vector<AlVal> xal_pre_seed_active(XalStrlist srcs, std::vector<AlVal> upres, int64_t idx, std::unordered_map<int64_t, AlVal> umap, std::unordered_map<int64_t, bool> rset, XalIntlist wl) {
  if (al_is_null(srcs) || al_list_empty(upres)) {
    return std::vector<AlVal>{umap, rset, wl, idx};
  } else {
    const auto s = al_head(srcs);
    const auto u = al_head(upres);
    const auto act = ((!(al_is_null(al_nth(int64_t{3}, u)))) ||
      al_is_pair(al_nth(int64_t{4}, u)) ||
      (!(al_is_null(al_nth(int64_t{5}, u)))) ||
      al_is_pair(al_nth(int64_t{7}, u)));
    const auto umap1 = al_put(umap, idx, al_cons(s, u));
    const auto rset1 = al_if(al_truthy(act), [&]() { return al_put(rset, idx, true); }, [&]() { return rset; });
    const auto wl1 = al_if(al_truthy(act), [&]() { return al_cons(idx, wl); }, [&]() { return wl; });
    return xal_pre_seed_active(
      al_tail(srcs),
      al_tail(upres),
      al_fx_add(idx, int64_t{1}),
      umap1,
      rset1,
      wl1
    );
  }
}

/// Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_add_ext_refs(auto refs, XalStrset tok_set) {
  if (!al_is_pair(refs)) {
    return tok_set;
  } else {
    return xal_pre_add_ext_refs(
      al_tail(refs),
      al_if(al_is_str(al_head(refs)), [&]() { return xal_pre_add_tok(al_head(refs), tok_set); }, [&]() { return tok_set; })
    );
  }
}

/// Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_add_ast_syms(std::vector<AlVal> stk, XalStrset tok_set) {
  if (al_list_empty(stk)) {
    return tok_set;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      return xal_pre_add_ast_syms(rem, xal_pre_add_tok(al_str(x), tok_set));
    } else if (al_is_pair(x)) {
      return xal_pre_add_ast_syms(al_cons(al_head(x), al_cons(al_tail(x), rem)), tok_set);
    } else if (al_is_vec(x)) {
      return xal_pre_add_ast_syms(xal_pre_push_vec(x, int64_t{0}, al_len(x), rem), tok_set);
    } else {
      return xal_pre_add_ast_syms(rem, tok_set);
    }
  }
}

/// Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_add_form_imps_macs(auto forms, XalStrset tok_set) {
  if (!al_is_pair(forms)) {
    return tok_set;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "import") &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        return xal_pre_add_form_imps_macs(
          al_tail(forms),
          al_put(tok_set, al_string_downcase(al_str(al_head(al_tail(f)))), true)
        );
      } else if (al_equal(hn, "module")) {
        return xal_pre_add_form_imps_macs(
          al_tail(forms),
          xal_pre_add_form_imps_macs(al_tail(al_tail(f)), tok_set)
        );
      } else if (al_equal(hn, "defmacro") && al_is_pair(al_tail(al_tail(f)))) {
        return xal_pre_add_form_imps_macs(
          al_tail(forms),
          xal_pre_add_ast_syms(std::vector<AlVal>{al_tail(al_tail(al_tail(f)))}, tok_set)
        );
      } else {
        return xal_pre_add_form_imps_macs(al_tail(forms), tok_set);
      }
    } else {
      return xal_pre_add_form_imps_macs(al_tail(forms), tok_set);
    }
  }
}

/// Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`.
// local
[[nodiscard]] XalStrset xal_pre_add_src_imps(std::string s, XalStrset tok_set) {
  const auto pr = al_try_parse_lisp(s);
  if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
    return xal_pre_add_form_imps_macs(al_at_c<1>(pr), tok_set);
  } else {
    return tok_set;
  }
}

/// Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
/// Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
/// plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
// local
[[nodiscard]] std::vector<AlVal> xal_pre_scan_wl(XalIntlist wl, std::unordered_map<int64_t, AlVal> umap, XalStrset tok_set, bool seed_p, bool has_priv, bool has_sym) {
  if (al_is_null(wl)) {
    return std::vector<AlVal>{true, tok_set, has_priv, has_sym};
  } else {
    const auto ent = al_get(umap, al_head(wl));
    const auto s = al_head(ent);
    const auto u = al_tail(ent);
    const auto sf = xal_unit_pre_safety(s);
    const auto hp2 = al_or(has_priv, [&]() -> AlVal { return al_head(al_tail(sf)); });
    const auto hs2 = al_or(has_sym, [&]() -> AlVal { return al_tail(al_tail(sf)); });
    if ((!al_truthy(al_head(sf))) || (al_truthy(hp2) && al_truthy(hs2))) {
      return std::vector<AlVal>{nullptr, tok_set, true, true};
    } else {
      const auto ts1 = al_if((seed_p && al_is_null(al_nth(int64_t{5}, u))), [&]() { return xal_pre_add_src_imps(s, xal_pre_add_ext_refs(al_nth(int64_t{7}, u), tok_set)); }, [&]() { return xal_pre_scan_toks(s, xal_skip_shebang(s, al_len(s)), al_len(s), tok_set); });
      return xal_pre_scan_wl(al_tail(wl), umap, ts1, seed_p, al_truthy(hp2), al_truthy(hs2));
    }
  }
}

/// Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`.
// local
[[nodiscard]] std::pair<std::unordered_map<int64_t, bool>, XalIntlist> xal_pre_pull_deps(int64_t i, int64_t n, std::unordered_map<int64_t, AlVal> umap, XalStrset tok_set, std::unordered_map<int64_t, bool> rset, XalIntlist new_wl) {
  if (i >= n) {
    return std::pair<std::unordered_map<int64_t, bool>, XalIntlist>{rset, new_wl};
  } else if (al_has(rset, i)) {
    return xal_pre_pull_deps(al_fx_add(i, int64_t{1}), n, umap, tok_set, rset, new_wl);
  } else {
    const auto u = al_tail(al_get(umap, i));
    if (xal_upre_hits_toks_p(u, tok_set)) {
      return xal_pre_pull_deps(
        al_fx_add(i, int64_t{1}),
        n,
        umap,
        tok_set,
        al_put(rset, i, true),
        al_cons(i, new_wl)
      );
    } else {
      return xal_pre_pull_deps(al_fx_add(i, int64_t{1}), n, umap, tok_set, rset, new_wl);
    }
  }
}

/// Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present.
// local
[[nodiscard]] AlVal xal_pre_closure_loop(XalIntlist wl, int64_t n, std::unordered_map<int64_t, AlVal> umap, XalStrset tok_set, std::unordered_map<int64_t, bool> rset, bool seed_p, bool has_priv, bool has_sym) {
  if (al_is_null(wl)) {
    if (al_len(rset) < n) {
      return rset;
    } else {
      return nullptr;
    }
  } else {
    const auto sc = xal_pre_scan_wl(wl, umap, tok_set, seed_p, has_priv, has_sym);
    if (!al_truthy(al_at_c<0>(sc))) {
      return nullptr;
    } else {
      const auto pr = xal_pre_pull_deps(int64_t{0}, n, umap, al_at_c<1>(sc), rset, nullptr);
      return xal_pre_closure_loop(
        al_tail(pr),
        n,
        umap,
        al_at_c<1>(sc),
        al_head(pr),
        false,
        al_truthy(al_at_c<2>(sc)),
        al_truthy(al_at_c<3>(sc))
      );
    }
  }
}

/// Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1.
// local
[[nodiscard]] int64_t xal_pre_skip_balanced(std::string s, int64_t i, int64_t n, int64_t depth) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(xal_is_lisp_ws(c))) {
      return xal_pre_skip_balanced(s, al_bytes_skip_ws(s, i), n, depth);
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      if (nl < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xal_pre_skip_balanced(s, al_fx_add(nl, int64_t{1}), n, depth);
      }
    } else if (c == int64_t{34}) {
      return xal_pre_skip_balanced(s, xal_skip_lisp_str(s, al_fx_add(i, int64_t{1}), n), n, depth);
    } else if (c == int64_t{124}) {
      return xal_pre_skip_balanced(s, xal_skip_bar_sym(s, al_fx_add(i, int64_t{1}), n), n, depth);
    } else if (c == int64_t{40}) {
      return xal_pre_skip_balanced(s, al_fx_add(i, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
    } else if (c == int64_t{41}) {
      if (depth <= int64_t{1}) {
        return al_fx_add(i, int64_t{1});
      } else {
        return xal_pre_skip_balanced(s, al_fx_add(i, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
      }
    } else if ((c == int64_t{44}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})) {
      return xal_pre_skip_balanced(s, al_fx_add(i, int64_t{2}), n, depth);
    } else if (al_truthy(xal_is_lisp_delim(c))) {
      return xal_pre_skip_balanced(s, al_fx_add(i, int64_t{1}), n, depth);
    } else {
      const auto [e, _up] = xal_scan_lisp_atom(s, i, n, nullptr);
      return xal_pre_skip_balanced(
        s,
        al_if((e > i), [&]() { return e; }, [&]() { return al_fx_add(i, int64_t{1}); }),
        n,
        depth
      );
    }
  }
}

/// Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue.
// local
[[nodiscard]] AlVal xal_pre_strip_hdrs(std::string s, int64_t i, int64_t n) {
  const auto p = al_bytes_skip_ws(s, i);
  if (p >= n) {
    return "";
  } else if (((al_fx_add(p, int64_t{15}) <= n) && al_string_eq_at(s, p, "(xao-pre-types ")) ||
    ((al_fx_add(p, int64_t{14}) <= n) && al_string_eq_at(s, p, "(xao-pre-mods "))) {
    const auto end = xal_pre_skip_balanced(s, al_fx_add(p, int64_t{1}), n, int64_t{1});
    if (end < int64_t{0}) {
      return nullptr;
    } else {
      return xal_pre_strip_hdrs(s, end, n);
    }
  } else {
    return al_sub(s, p, n);
  }
}

/// Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts.
// local
[[nodiscard]] std::pair<XalStrlist, XalStrlist> xal_pre_filter_inputs(XalStrlist srcs, XalStrlist shas, int64_t idx, std::unordered_map<int64_t, bool> rset, XalStrlist fsrcs_rev, XalStrlist kparts_rev) {
  if (al_is_null(srcs)) {
    return std::pair<XalStrlist, XalStrlist>{al_reverse(fsrcs_rev), al_reverse(kparts_rev)};
  } else if (al_has(rset, idx)) {
    return xal_pre_filter_inputs(
      al_tail(srcs),
      al_tail(shas),
      al_fx_add(idx, int64_t{1}),
      rset,
      al_cons(al_head(srcs), fsrcs_rev),
      al_cons(al_cat(al_str(idx), ":", al_head(shas)), kparts_rev)
    );
  } else {
    return xal_pre_filter_inputs(
      al_tail(srcs),
      al_tail(shas),
      al_fx_add(idx, int64_t{1}),
      rset,
      al_cons("", fsrcs_rev),
      kparts_rev
    );
  }
}

/// Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers.
// local
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_prepare_macro_fstats_filtered(std::unordered_map<int64_t, bool> rset, std::vector<AlVal> all_types, std::vector<AlVal> all_mods, XalStrlist user_paths, XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw, std::string ts) {
  const auto fi = xal_pre_filter_inputs(srcs, src_shas, int64_t{0}, rset, nullptr, nullptr);
  const auto fsrcs = al_head(fi);
  const auto memo_path = xal_path_join(
    cache_dir,
    al_cat("xmq_", xal_sha256_multi_hex(al_cons(comp_key, al_cons("xmpq2", al_cons(al_str(xal_list_len(srcs)), al_tail(fi))))), ".xmq")
  );
  const auto memo = xal_read_authentic(secret, memo_path);
  const auto [raw_pre, perr] = [&]() -> std::tuple<AlVal, AlVal> {
    if (!al_is_null(memo)) {
      return std::make_tuple(memo, nullptr);
    } else {
      const auto [pt, err] = xal_extract_macro_prelude(fsrcs, compiler_bin, cache_dir, ts);
      if (al_truthy(err)) {
        return std::make_tuple(nullptr, err);
      } else {
        const auto mw = al_try([=]() -> AlVal {
          return xal_atomic_write_auth_ts(secret, pt, memo_path, int64_t{420}, "xmq", ts);
        });
        if (al_eq(al_at_c<0>(mw), al_sym("ok")) && al_truthy(al_at_c<1>(mw))) {
          (void)(nullptr);
        } else {
          (void)(xal_cleanup_atomic_tmps(memo_path, "xmq", ts));
        }
        return std::make_tuple(pt, nullptr);
      }
    }
  }();
  if (al_truthy(perr)) {
    return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, perr);
  } else if (al_len(raw_pre) == int64_t{0}) {
    return xal_macro_fstats_from_prelude(
      "",
      user_paths,
      fstats,
      src_shas,
      srcs,
      comp_key,
      cache_dir,
      compiler_bin,
      secret,
      nw,
      ts
    );
  } else {
    const auto items_txt = xal_pre_strip_hdrs(raw_pre, int64_t{0}, al_len(raw_pre));
    if (al_is_null(items_txt)) {
      return xal_prepare_macro_fstats_full(
        user_paths,
        fstats,
        src_shas,
        srcs,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        nw,
        ts
      );
    } else if (al_len(items_txt) == int64_t{0}) {
      return xal_macro_fstats_from_prelude(
        "",
        user_paths,
        fstats,
        src_shas,
        srcs,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        nw,
        ts
      );
    } else {
      const auto t_hdr = al_if(al_list_empty(all_types), [&]() { return ""; }, [&]() { return al_cat(al_format_sexp(al_list(al_sym("xao-pre-types"), all_types)), "\n"); });
      const auto m_hdr = al_if(al_list_empty(all_mods), [&]() { return ""; }, [&]() { return al_cat(al_format_sexp(al_list(al_sym("xao-pre-mods"), all_mods)), "\n"); });
      const auto pre_txt = al_bytes_concat(al_list(t_hdr, m_hdr, items_txt));
      return xal_macro_fstats_from_prelude(
        pre_txt,
        user_paths,
        fstats,
        src_shas,
        srcs,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        nw,
        ts
      );
    }
  }
}

/// When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
/// filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
/// and expand affected units in parallel (.xme).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_prepare_macro_fstats_with(auto user_paths, auto fstats, auto src_map, auto comp_key, auto cache_dir, auto compiler_bin, auto secret, auto nw) {
  const auto [has_mac, herr] = xal_any_has_defmacro_loop_with(fstats, src_map);
  if (al_truthy(herr)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "", AlMap{}, AlMap{}, herr);
  } else if (al_is_null(has_mac)) {
    return std::make_tuple(user_paths, fstats, src_map, "", AlMap{}, AlMap{}, nullptr);
  } else {
    const auto [src_shas, srcs, cerr] = xal_package_unit_srcs_loop_with(
      al_narrow<XalVeclist>(fstats),
      src_map,
      nullptr,
      nullptr
    );
    if (al_truthy(cerr)) {
      return std::make_tuple(nullptr, nullptr, nullptr, "", AlMap{}, AlMap{}, cerr);
    } else {
      const auto ts = al_str(al_sys_time_ns());
      const auto [ujobs, uentries] = xal_upre_collect_loop(
        al_narrow<XalVeclist>(fstats),
        src_shas,
        srcs,
        al_narrow<std::string>(comp_key),
        al_narrow<std::string>(cache_dir),
        al_narrow<std::string>(compiler_bin),
        al_narrow<std::string>(secret),
        AlMap{},
        nullptr,
        {}
      );
      const auto uerr = xal_run_compile_jobs(ujobs, nw);
      if (al_truthy(uerr) && al_equal(uerr, "__xal_upre_unsupported__")) {
        const auto [eff_p, eff_f, pre_txt, xme_m, xme_i, err] = xal_prepare_macro_fstats_full(
          al_narrow<XalStrlist>(user_paths),
          al_narrow<XalVeclist>(fstats),
          src_shas,
          srcs,
          al_narrow<std::string>(comp_key),
          al_narrow<std::string>(cache_dir),
          al_narrow<std::string>(compiler_bin),
          al_narrow<std::string>(secret),
          al_narrow<int64_t>(nw),
          ts
        );
        return std::make_tuple(eff_p, eff_f, al_if((al_len(pre_txt) == int64_t{0}), [&]() { return src_map; }, [&]() { return nullptr; }), pre_txt, xme_m, xme_i, err);
      } else if (al_truthy(uerr)) {
        return std::make_tuple(nullptr, nullptr, nullptr, "", AlMap{}, AlMap{}, uerr);
      } else {
        const auto [ust, pre_txt, merr, uinfo] = xal_upre_load_merge_ex(
          uentries,
          secret,
          AlMap{},
          AlMap{},
          nullptr,
          AlMap{},
          nullptr,
          AlMap{},
          AlMap{},
          nullptr,
          nullptr,
          nullptr
        );
        if (al_truthy(merr)) {
          return std::make_tuple(nullptr, nullptr, nullptr, "", AlMap{}, AlMap{}, merr);
        } else if (al_eq(ust, al_sym("empty"))) {
          return std::make_tuple(user_paths, fstats, src_map, "", AlMap{}, AlMap{}, nullptr);
        } else if (al_eq(ust, al_sym("ok")) || al_eq(ust, al_sym("priv-only"))) {
          const auto [eff_p, eff_f, pt, xme_m, xme_i, err] = xal_macro_fstats_from_prelude(
            pre_txt,
            al_narrow<XalStrlist>(user_paths),
            al_narrow<XalVeclist>(fstats),
            src_shas,
            srcs,
            al_narrow<std::string>(comp_key),
            al_narrow<std::string>(cache_dir),
            al_narrow<std::string>(compiler_bin),
            al_narrow<std::string>(secret),
            al_narrow<int64_t>(nw),
            ts
          );
          return std::make_tuple(eff_p, eff_f, nullptr, pt, xme_m, xme_i, err);
        } else {
          const auto seed = al_if(al_truthy(uinfo), [&]() { return xal_pre_seed_active(srcs, al_at_c<0>(uinfo), int64_t{0}, {}, {}, nullptr); }, [&]() { return nullptr; });
          const auto rset = [&]() -> AlVal {
            if (al_truthy(seed)) {
              return xal_pre_closure_loop(
                al_at_c<2>(seed),
                al_at_c<3>(seed),
                al_at_c<0>(seed),
                AlMap{},
                al_at_c<1>(seed),
                true,
                false,
                false
              );
            } else {
              return nullptr;
            }
          }();
          const auto [eff_p, eff_f, pt, xme_m, xme_i, err] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
            if (al_truthy(rset)) {
              return xal_prepare_macro_fstats_filtered(
                rset,
                al_at_c<1>(uinfo),
                al_at_c<2>(uinfo),
                al_narrow<XalStrlist>(user_paths),
                al_narrow<XalVeclist>(fstats),
                src_shas,
                srcs,
                al_narrow<std::string>(comp_key),
                al_narrow<std::string>(cache_dir),
                al_narrow<std::string>(compiler_bin),
                al_narrow<std::string>(secret),
                al_narrow<int64_t>(nw),
                ts
              );
            } else {
              return xal_prepare_macro_fstats_full(
                al_narrow<XalStrlist>(user_paths),
                al_narrow<XalVeclist>(fstats),
                src_shas,
                srcs,
                al_narrow<std::string>(comp_key),
                al_narrow<std::string>(cache_dir),
                al_narrow<std::string>(compiler_bin),
                al_narrow<std::string>(secret),
                al_narrow<int64_t>(nw),
                ts
              );
            }
          }();
          return std::make_tuple(eff_p, eff_f, al_if((al_len(pt) == int64_t{0}), [&]() { return src_map; }, [&]() { return nullptr; }), pt, xme_m, xme_i, err);
        }
      }
    }
  }
}

/// Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
/// extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
/// skips re-parsing every unit in a compiler process.
[[nodiscard]] std::string xal_prelude_memo_path(std::string cache_dir, std::string comp_key, XalStrlist src_shas) {
  return xal_path_join(
    cache_dir,
    al_cat("xmq_", xal_sha256_multi_hex(al_cons(comp_key, al_cons("xmpq1", src_shas))), ".xmq")
  );
}

/// Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input.
[[nodiscard]] std::string xal_package_all_src(XalStrlist srcs, XalStrlist acc) {
  if (al_is_null(srcs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_package_all_src(
      al_tail(srcs),
      al_cons("\n", al_cons(al_format_sexp(al_head(srcs)), acc))
    );
  }
}

/// Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
/// (values prelude-text nil) or (values nil error).
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_extract_macro_prelude(XalStrlist srcs, std::string compiler_bin, std::string cache_dir, std::string ts) {
  const auto all_tmp = xal_path_join(cache_dir, al_cat(".tmp_mall_", ts, ".aln"));
  const auto pre_tmp = xal_path_join(cache_dir, al_cat(".tmp_mpre_out_", ts, ".aln"));
  const auto wr = al_try([=]() -> AlVal {
    return bytes_write_file(xal_package_all_src(srcs, nullptr), all_tmp, int64_t{420});
  });
  if (!(al_eq(al_at_c<0>(wr), al_sym("ok")))) {
    (void)(al_sys_unlink(all_tmp));
    return std::make_tuple(nullptr, al_cat("Failed writing macro prelude input: ", al_at_c<1>(wr)));
  } else {
    const auto res = al_sys_exec(al_list(
      compiler_bin,
      "--call",
      "xa-xao-macro-prelude-srcs",
      "--aln-file-arg",
      all_tmp,
      "--format-program",
      "--out",
      pre_tmp
    ), "");
    const auto rc = al_head(res);
    (void)(al_sys_unlink(all_tmp));
    if (!(rc == int64_t{0})) {
      (void)(al_sys_unlink(pre_tmp));
      return std::make_tuple(nullptr, al_bytes_concat(al_list(
        "Compiler failed extracting manifest macro prelude (rc=",
        al_str(rc),
        "):\nstdout: ",
        xal_tail_str(al_head(al_tail(res)), int64_t{800}),
        "\nstderr: ",
        xal_tail_str(al_nth(int64_t{2}, res), int64_t{800})
      )));
    } else {
      const auto st = al_sys_stat(pre_tmp);
      if (al_is_null(st) || (al_head(st) < int64_t{0})) {
        (void)(al_sys_unlink(pre_tmp));
        return std::make_tuple(nullptr, "Compiler produced no macro prelude output");
      } else {
        const auto rd = [&]() -> AlVal {
          if (al_head(st) == int64_t{0}) {
            return std::vector<AlVal>{al_sym("ok"), ""};
          } else {
            return al_try([=]() -> AlVal {
              return al_read_file(pre_tmp);
            });
          }
        }();
        (void)(al_sys_unlink(pre_tmp));
        if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
          return std::make_tuple(nullptr, al_cat("Failed reading macro prelude output: ", al_at_c<1>(rd)));
        } else if (!(al_eq(al_at_c<0>(al_try_parse_lisp(al_at_c<1>(rd))), al_sym("ok")))) {
          return std::make_tuple(nullptr, "Compiler produced malformed manifest macro prelude");
        } else {
          return std::make_tuple(al_at_c<1>(rd), nullptr);
        }
      }
    }
  }
}

/// Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_macro_fstats_from_prelude(std::string pre_txt, XalStrlist user_paths, XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw, std::string ts) {
  if (al_len(pre_txt) == int64_t{0}) {
    return std::make_tuple(user_paths, fstats, "", AlMap{}, AlMap{}, nullptr);
  } else {
    const auto pre_sha = xal_sha256_multi_hex(al_list(comp_key, "xmac2", pre_txt));
    const auto pre_path = xal_path_join(cache_dir, al_cat("xmp_", pre_sha, ".xmp"));
    const auto existing_pre = xal_read_authentic(secret, pre_path);
    const auto pre_res = [&]() -> AlVal {
      if ((!al_is_null(existing_pre)) && al_equal(existing_pre, pre_txt)) {
        return std::vector<AlVal>{al_sym("ok"), true};
      } else {
        return al_try([=]() -> AlVal {
          return xal_atomic_write_auth_ts(secret, pre_txt, pre_path, int64_t{420}, "xmp", ts);
        });
      }
    }();
    if (!(al_eq(al_at_c<0>(pre_res), al_sym("ok")))) {
      (void)(xal_cleanup_atomic_tmps(pre_path, "xmp", ts));
      return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, al_cat("Failed writing macro prelude cache: ", pre_path, " (", al_at_c<1>(pre_res), ")"));
    } else if (!al_truthy(al_at_c<1>(pre_res))) {
      return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, al_cat("Failed writing macro prelude cache: ", pre_path));
    } else {
      const auto pmset = xal_prelude_macro_names(pre_txt);
      const auto pre_parts = xal_split_prelude(pre_txt, pre_sha);
      const auto hinfo = xal_pre_hdr_info(pre_txt);
      const auto hdr_ctx = [&]() -> AlVal {
        if (al_is_null(hinfo)) {
          return nullptr;
        } else {
          const auto htxt = al_at_c<0>(hinfo);
          const auto hsha = xal_sha256_multi_hex(al_list(comp_key, "xmac2", htxt));
          const auto hpath = xal_path_join(cache_dir, al_cat("xmp_", hsha, ".xmp"));
          return std::vector<AlVal>{hpath, hsha, al_at_c<1>(hinfo), htxt};
        }
      }();
      const auto [jobs, entries, need_hdr] = xal_xme_collect_loop_ex(
        fstats,
        src_shas,
        srcs,
        pmset,
        pre_path,
        pre_sha,
        pre_parts,
        hdr_ctx,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        AlMap{},
        nullptr,
        {},
        false
      );
      const auto hres = [&]() -> AlVal {
        if (al_truthy(need_hdr) && (!al_is_null(hdr_ctx))) {
          const auto hpath = al_at_c<0>(hdr_ctx);
          const auto htxt = al_at_c<3>(hdr_ctx);
          const auto ex_h = xal_read_authentic(secret, hpath);
          if ((!al_is_null(ex_h)) && al_equal(ex_h, htxt)) {
            return std::vector<AlVal>{al_sym("ok"), true};
          } else {
            return al_try([=]() -> AlVal {
              return xal_atomic_write_auth_ts(secret, htxt, hpath, int64_t{420}, "xmh", ts);
            });
          }
        } else {
          return std::vector<AlVal>{al_sym("ok"), true};
        }
      }();
      if ((!(al_eq(al_at_c<0>(hres), al_sym("ok")))) || (!al_truthy(al_at_c<1>(hres)))) {
        if (al_truthy(hdr_ctx)) {
          (void)(xal_cleanup_atomic_tmps(al_at_c<0>(hdr_ctx), "xmh", ts));
        }
        return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, "Failed writing header-only macro prelude cache");
      } else {
        const auto jerr = xal_run_compile_jobs(jobs, nw);
        if (al_truthy(jerr)) {
          return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, jerr);
        } else {
          const auto [eff_paths, eff_fstats, xme_m, xme_i, lerr] = xal_xme_load_fstats(entries, secret, int64_t{0}, nullptr, nullptr, {}, {});
          if (al_truthy(lerr)) {
            return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, lerr);
          } else {
            return std::make_tuple(eff_paths, eff_fstats, pre_txt, xme_m, xme_i, nullptr);
          }
        }
      }
    }
  }
}

/// Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_prepare_macro_fstats_full(XalStrlist user_paths, XalVeclist fstats, XalStrlist src_shas, XalStrlist srcs, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw, std::string ts) {
  const auto memo_path = xal_prelude_memo_path(cache_dir, comp_key, src_shas);
  const auto memo = xal_read_authentic(secret, memo_path);
  if (!al_is_null(memo)) {
    return xal_macro_fstats_from_prelude(
      memo,
      user_paths,
      fstats,
      src_shas,
      srcs,
      comp_key,
      cache_dir,
      compiler_bin,
      secret,
      nw,
      ts
    );
  } else {
    const auto [pre_txt, perr] = xal_extract_macro_prelude(srcs, compiler_bin, cache_dir, ts);
    if (al_truthy(perr)) {
      return std::make_tuple(nullptr, nullptr, "", AlMap{}, AlMap{}, perr);
    } else {
      const auto mw = al_try([=]() -> AlVal {
        return xal_atomic_write_auth_ts(secret, pre_txt, memo_path, int64_t{420}, "xmq", ts);
      });
      if (al_eq(al_at_c<0>(mw), al_sym("ok")) && al_truthy(al_at_c<1>(mw))) {
        (void)(nullptr);
      } else {
        (void)(xal_cleanup_atomic_tmps(memo_path, "xmq", ts));
      }
      return xal_macro_fstats_from_prelude(
        pre_txt,
        user_paths,
        fstats,
        src_shas,
        srcs,
        comp_key,
        cache_dir,
        compiler_bin,
        secret,
        nw,
        ts
      );
    }
  }
}

/// When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
/// affected units in parallel (.xme).
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xal_prepare_macro_fstats(XalStrlist user_paths, XalVeclist fstats, std::string comp_key, std::string cache_dir, std::string compiler_bin, std::string secret, int64_t nw) {
  const auto [eff_p, eff_f, _sm, pre_txt, xme_m, xme_i, err] = xal_prepare_macro_fstats_with(
    user_paths,
    fstats,
    nullptr,
    comp_key,
    cache_dir,
    compiler_bin,
    secret,
    nw
  );
  return std::make_tuple(eff_p, eff_f, pre_txt, xme_m, xme_i, err);
}

/// Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_plan_user_objs(auto orig_paths, auto paths, auto hashes, auto sizes, auto sums, auto idx, auto compiler_bin, auto compiler_key, auto cache_dir, auto secret, auto gmap, auto umap, auto cmap, auto mod_sig_map, auto global_decls_h16, auto ictx, auto tgt_tag, auto used_ids, auto x2paths_rev, auto jobs_rev, auto uhits, auto umisses, auto raws_map) {
  if (al_is_null(paths)) {
    return std::vector<AlVal>{
      al_reverse(x2paths_rev),
      al_reverse(jobs_rev),
      uhits,
      umisses,
      raws_map,
    };
  } else {
    const auto orig_path = al_head(orig_paths);
    const auto src_path = al_head(paths);
    const auto src_h16 = al_head(hashes);
    const auto src_sz = al_head(sizes);
    const auto sum = al_head(sums);
    const auto base_id = al_cat("o", xal_hash8(orig_path), "_");
    const auto obj_id = al_if(al_has(used_ids, base_id), [&]() { return al_cat(base_id, al_str(idx), "_"); }, [&]() { return base_id; });
    const auto nused = al_put(used_ids, obj_id, true);
    const auto cbin = al_at_c<5>(sum);
    const auto pbin = al_at_c<10>(sum);
    const auto ibin = al_at_c<6>(sum);
    const auto xms = xal_xif_mods_for(idx, cbin, pbin, ibin, ictx);
    const auto xcbin = al_if((al_len(al_at_c<2>(xms)) == int64_t{0}), [&]() { return cbin; }, [&]() { return al_cat(cbin, al_at_c<2>(xms)); });
    const auto exts_raw = [&]() -> AlVal {
      if (al_len(ibin) == int64_t{0}) {
        return xal_collect_externs_bin(xcbin, int64_t{0}, al_len(xcbin), gmap, umap, cmap, nullptr);
      } else {
        const auto self_sigs = xal_collect_tbin_set(al_at_c<4>(sum), int64_t{0}, al_len(al_at_c<4>(sum)), AlMap{});
        const XalUniqanymap em0 = xal_collect_externs_map(xcbin, int64_t{0}, al_len(xcbin), gmap, umap, cmap, AlMap{});
        const auto em1 = xal_collect_import_externs(ibin, int64_t{0}, al_len(ibin), mod_sig_map, self_sigs, em0);
        return xal_map_to_alist(al_map_keys(em1), em1, nullptr);
      }
    }();
    const auto selfrec = al_get(al_at_c<0>(ictx), idx);
    const auto exts = xal_sort_by_car_str(
      xal_xif_drop_self(
        xal_tgen_add_externs(exts_raw, al_at_c<3>(xms)),
        xal_xif_self_names(al_at_c<2>(selfrec), AlMap{}),
        nullptr
      )
    );
    const auto ext_bytes = al_cat(xal_format_externs(exts), xal_xif_items_with_pins(xal_xif_text_of(xms, xcbin, ictx), xal_xif_pin_for(ictx, idx)));
    const auto key_parts = al_if((al_len(global_decls_h16) == int64_t{0}), [&]() { return al_list(compiler_key, "xif5", obj_id, src_h16, ext_bytes); }, [&]() { return al_list(compiler_key, "xif5", obj_id, src_h16, ext_bytes, global_decls_h16); });
    const auto key16 = xal_hash16_multi(key_parts);
    const auto raw_stem = xal_strip_ext(xal_path_basename(orig_path));
    const auto stem = xal_safe_stem(raw_stem, al_cat("eng", al_str(idx)));
    const auto x2path = xal_path_join(cache_dir, al_cat(stem, "_", key16, ".xao2"));
    const auto raw_hit = xal_read_authentic(secret, x2path);
    if (al_truthy(raw_hit)) {
      return xal_plan_user_objs(
        al_tail(orig_paths),
        al_tail(paths),
        al_tail(hashes),
        al_tail(sizes),
        al_tail(sums),
        al_fx_add(idx, int64_t{1}),
        compiler_bin,
        compiler_key,
        cache_dir,
        secret,
        gmap,
        umap,
        cmap,
        mod_sig_map,
        global_decls_h16,
        ictx,
        tgt_tag,
        nused,
        al_cons(x2path, x2paths_rev),
        jobs_rev,
        al_fx_add(uhits, int64_t{1}),
        umisses,
        al_put(raws_map, x2path, raw_hit)
      );
    } else {
      const auto tc_mode = al_if(al_is_pair(tgt_tag), [&]() { return al_tail(tgt_tag); }, [&]() { return ""; });
      const auto real_tgt = al_if(al_is_pair(tgt_tag), [&]() { return al_head(tgt_tag); }, [&]() { return tgt_tag; });
      const auto job = std::vector<AlVal>{
        al_sym("user"),
        compiler_bin,
        src_path,
        obj_id,
        std::vector<AlVal>{
          stem,
          ext_bytes,
          cache_dir,
          idx,
          src_h16,
          orig_path,
          real_tgt,
          tc_mode,
        },
        x2path,
        src_sz,
        secret,
      };
      return xal_plan_user_objs(
        al_tail(orig_paths),
        al_tail(paths),
        al_tail(hashes),
        al_tail(sizes),
        al_tail(sums),
        al_fx_add(idx, int64_t{1}),
        compiler_bin,
        compiler_key,
        cache_dir,
        secret,
        gmap,
        umap,
        cmap,
        mod_sig_map,
        global_decls_h16,
        ictx,
        tgt_tag,
        nused,
        al_cons(x2path, x2paths_rev),
        al_cons(job, jobs_rev),
        uhits,
        al_fx_add(umisses, int64_t{1}),
        raws_map
      );
    }
  }
}

/// Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xal_plan_all_objs(auto orig_paths, auto paths, auto hashes, auto sizes, auto sums, auto cfg, auto raws_map) {
  const auto gmap = al_at_c<3>(cfg);
  const auto umap = al_at_c<4>(cfg);
  const auto cmap = al_at_c<5>(cfg);
  const auto tgt_tag = al_vec_get_or(cfg, int64_t{8}, nullptr);
  const auto mod_sig_map = xal_build_mod_sig_map(sums, gmap, umap, cmap);
  const auto gdecls = xal_collect_global_decls_h16(sums, nullptr, nullptr);
  const auto r = xal_plan_user_objs(
    orig_paths,
    paths,
    hashes,
    sizes,
    sums,
    int64_t{0},
    al_at_c<0>(cfg),
    al_at_c<1>(cfg),
    al_at_c<2>(cfg),
    al_at_c<6>(cfg),
    gmap,
    umap,
    cmap,
    mod_sig_map,
    gdecls,
    al_at_c<7>(cfg),
    tgt_tag,
    AlMap{},
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    raws_map
  );
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

/// Convert nanoseconds to rounded tenths of a millisecond for build timing summaries.
[[nodiscard]] int64_t xal_ns_to_ms10(int64_t ns) {
  return al_fx_div(al_fx_add(ns, int64_t{50000}), int64_t{100000});
}

/// Format tenths of a millisecond as '<whole>.<frac>'.
[[nodiscard]] std::string xal_fmt_ms10(int64_t ms10) {
  return al_cat(al_str(al_fx_div(ms10, int64_t{10})), ".", al_str(al_mod(ms10, int64_t{10})));
}

/// Clean up an unused preflight staging directory when a build aborts before ELF publication.
// effects: !exec
[[nodiscard]] AlVal xal_cleanup_stage_info(auto stage_info) {
  if (al_truthy(stage_info) && al_eq(al_at_c<0>(stage_info), al_sym("stage"))) {
    return xal_rm_empty_stage(al_at_c<1>(stage_info));
  } else {
    return nullptr;
  }
}

/// Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`.
// local
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xal_fail_staged(auto stage_info, auto err) {
  (void)(xal_cleanup_stage_info(stage_info));
  return std::make_tuple(nullptr, err);
}

/// Shared load+link tail for both plan-hit fast path and full incremental build path
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_finish_build_staged(auto all_x2s, auto verified_raws, auto raws_map, auto meta, auto t_tot0, auto scan_ns, auto comp_ns, auto stage_info) {
  const auto out_elf = al_at_c<0>(meta);
  const auto manifest_path = al_at_c<1>(meta);
  const auto compiler_bin = al_at_c<2>(meta);
  const auto cache_dir = al_at_c<3>(meta);
  const auto n_user = al_at_c<4>(meta);
  const auto include_stdlib = al_at_c<5>(meta);
  const auto hits = al_at_c<6>(meta);
  const auto misses_tot = al_at_c<7>(meta);
  const auto uhits = al_at_c<8>(meta);
  const auto umisses = al_at_c<9>(meta);
  const auto rt_hit = al_at_c<10>(meta);
  const auto std_hit = al_at_c<11>(meta);
  const auto nw = al_at_c<12>(meta);
  const auto bss_size = al_at_c<13>(meta);
  const auto t_load0 = al_sys_time_ns();
  const auto eff_stage = al_if((al_truthy(stage_info) && al_eq(al_at_c<0>(stage_info), al_sym("priv"))), [&]() { return std::vector<AlVal>{al_sym("priv"), al_at_c<1>(stage_info), al_str(al_sys_time_ns())}; }, [&]() { return stage_info; });
  const auto [loaded, lerr] = xal_load_xao2_seq_map(al_at_c<14>(meta), all_x2s, verified_raws, raws_map, nullptr);
  if (al_truthy(lerr)) {
    return xal_fail_staged(stage_info, lerr);
  } else {
    const auto rt_obj = al_put(al_head(loaded), int64_t{2}, true);
    const auto all_objs = al_cons(rt_obj, al_tail(loaded));
    const auto load_ns = al_fx_sub(al_sys_time_ns(), t_load0);
    const auto t_link0 = al_sys_time_ns();
    const auto [lstats, lkerr] = xal_link_xao_objects_staged(all_objs, out_elf, bss_size, nw, eff_stage);
    if (al_truthy(lkerr)) {
      return xal_fail_staged(stage_info, lkerr);
    } else {
      const auto link_ns = al_fx_sub(al_sys_time_ns(), t_link0);
      const auto tot_ns = al_fx_sub(al_sys_time_ns(), t_tot0);
      return std::make_tuple(std::vector<AlVal>{
        out_elf,
        manifest_path,
        compiler_bin,
        cache_dir,
        xal_list_len(all_objs),
        n_user,
        include_stdlib,
        hits,
        misses_tot,
        uhits,
        umisses,
        rt_hit,
        std_hit,
        xal_ns_to_ms10(al_narrow<int64_t>(scan_ns)),
        xal_ns_to_ms10(al_narrow<int64_t>(comp_ns)),
        xal_ns_to_ms10(load_ns),
        xal_ns_to_ms10(link_ns),
        xal_ns_to_ms10(tot_ns),
        al_at_c<1>(lstats),
        al_at_c<2>(lstats),
        al_at_c<3>(lstats),
        al_at_c<5>(lstats),
        al_at_c<6>(lstats),
        al_at_c<7>(lstats),
        al_at_c<8>(lstats),
      }, nullptr);
    }
  }
}

/// Main incremental build entry: returns (values stats-vec err-or-nil)
/// Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
/// `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
/// (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
[[nodiscard]] std::string xal_reap_stale_tmps_script() {
  return al_cat("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; ", "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else ", "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ");
}

/// Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
/// the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
/// key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
/// Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
/// old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
/// without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
/// Regular, user-owned, non-symlink files directly inside the validated cache dir only.
[[nodiscard]] std::string xal_reap_old_format_script() {
  return al_cat("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else ", "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; ", "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' ", "-exec /bin/sh -c 'for f; do case \"$f\" in ", "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; ", "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; ", "esac; done' _ {} +) 2>/dev/null || true; ");
}

/// Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`.
[[nodiscard]] AlVal xal_hex_run_p(auto s, auto i, auto rem) {
  if (rem <= int64_t{0}) {
    return true;
  } else {
    const auto b = al_at(s, i);
    if (((b >= int64_t{48}) && (b <= int64_t{57})) || ((b >= int64_t{97}) && (b <= int64_t{102}))) {
      return xal_hex_run_p(s, al_fx_add(i, int64_t{1}), al_fx_sub(rem, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys).
[[nodiscard]] AlVal xal_legacy_hex16_before_p(auto s, auto end) {
  return al_and(
    (end >= int64_t{18}),
    [&]() -> AlVal {
      return al_and(
        (al_at(s, al_fx_sub(end, int64_t{17})) == int64_t{95}),
        [&]() -> AlVal {
          return xal_hex_run_p(s, al_fx_sub(end, int64_t{16}), int64_t{16});
        }
      );
    }
  );
}

/// Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]).
[[nodiscard]] AlVal xal_may_be_legacy_entry_p(auto name) {
  const auto n = al_len(name);
  if ((n >= int64_t{12}) &&
    al_string_eq_at(name, int64_t{0}, "_sigs_v") &&
    (al_at_c<7>(name) >= int64_t{49}) &&
    (al_at_c<7>(name) <= int64_t{53})) {
    return true;
  } else if ((n >= int64_t{12}) && al_string_eq_at(name, int64_t{0}, "_plan_v1.bin")) {
    return true;
  } else if ((n >= int64_t{23}) && al_string_eq_at(name, al_fx_sub(n, int64_t{5}), ".xao2")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{5}));
  } else if ((n >= int64_t{27}) && al_string_eq_at(name, al_fx_sub(n, int64_t{9}), ".xao2.mac")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{9}));
  } else if ((n >= int64_t{22}) && al_string_eq_at(name, al_fx_sub(n, int64_t{4}), ".xif")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{4}));
  } else if ((n >= int64_t{26}) && al_string_eq_at(name, al_fx_sub(n, int64_t{8}), ".xif.mac")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{8}));
  } else if ((n >= int64_t{22}) && al_string_eq_at(name, al_fx_sub(n, int64_t{4}), ".xme")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{4}));
  } else if ((n >= int64_t{26}) && al_string_eq_at(name, al_fx_sub(n, int64_t{8}), ".xme.mac")) {
    return xal_legacy_hex16_before_p(name, al_fx_sub(n, int64_t{8}));
  } else {
    return nullptr;
  }
}

/// Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_scan_reap_needs_loop(auto ents, auto need_tmp, auto need_old) {
  if (al_is_null(ents) || (al_truthy(need_tmp) && al_truthy(need_old))) {
    return std::make_tuple(need_tmp, need_old);
  } else {
    const auto nm = al_head(ents);
    const auto nt = al_or(
      need_tmp,
      [&]() -> AlVal {
        return ((al_len(nm) >= int64_t{5}) && al_string_eq_at(nm, int64_t{0}, ".tmp_"));
      }
    );
    const auto no = al_or(need_old, [&]() -> AlVal { return xal_may_be_legacy_entry_p(nm); });
    return xal_scan_reap_needs_loop(al_tail(ents), nt, no);
  }
}

/// Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_cache_reap_needs(auto dir) {
  const auto rd = al_try([=]() -> AlVal {
    return sys_readdir(dir);
  });
  if (al_eq(al_at_c<0>(rd), al_sym("ok"))) {
    return xal_scan_reap_needs_loop(al_at_c<1>(rd), nullptr, nullptr);
  } else {
    return std::make_tuple(true, true);
  }
}

/// POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
/// using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
[[nodiscard]] AlVal xal_check_cache_entries_script() {
  return al_cat("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; ", "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; ", "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; ", "set -f; IFS=$_nl; for _ln in $_cs; do ", "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; ", "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && ", "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; ", "done; ); ", "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then ", "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ");
}

/// Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL).
[[nodiscard]] AlVal xal_has_bad_ctrl_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if ((al_at(s, i) < int64_t{32}) || (al_at(s, i) == int64_t{127})) {
    return true;
  } else {
    return xal_has_bad_ctrl_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return true if a path contains unsafe ASCII control bytes.
[[nodiscard]] AlVal xal_has_bad_ctrl_p(auto s) {
  if (al_is_null(s)) {
    return nullptr;
  } else {
    return xal_has_bad_ctrl_loop(s, int64_t{0}, al_len(s));
  }
}

/// Check whether a path is non-empty and begins with '/'.
[[nodiscard]] AlVal xal_abs_path_p(auto p) {
  return ((!al_is_null(p)) && (al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47}));
}

/// Check whether a path segment list contains "." or ".." dot segments.
[[nodiscard]] AlVal xal_has_dot_seg_p(auto segs) {
  if (al_is_null(segs)) {
    return nullptr;
  } else if (al_equal(al_head(segs), ".") || al_equal(al_head(segs), "..")) {
    return true;
  } else {
    return xal_has_dot_seg_p(al_tail(segs));
  }
}

/// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
/// (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_lstat_symlink_p(auto p) {
  const auto st = xal_lstat_or_err(p);
  return (al_eq(st, al_sym("err")) ||
    ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})));
}

/// Check via sys-stat whether a path exists and resolves to a directory.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_dir_p(auto p) {
  const auto st = xal_stat_quiet(p);
  return ((!al_is_null(st)) && (!(al_is_null(al_nth(int64_t{3}, st)))));
}

/// Compare needle bytes against haystack starting at byte offset pos.
[[nodiscard]] AlVal xal_match_at_loop(auto hay, auto pos, auto needle, auto j, auto nlen) {
  if (j >= nlen) {
    return true;
  } else if (al_at(hay, al_fx_add(pos, j)) == al_at(needle, j)) {
    return xal_match_at_loop(hay, pos, needle, al_fx_add(j, int64_t{1}), nlen);
  } else {
    return nullptr;
  }
}

/// Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match.
[[nodiscard]] AlVal xal_proc_env_find_loop(auto buf, auto pos, auto n, auto name, auto nlen) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    const auto end = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return nul; });
    const auto elen = al_fx_sub(end, pos);
    if ((elen > nlen) &&
      (al_at(buf, al_fx_add(pos, nlen)) == int64_t{61}) &&
      al_truthy(xal_match_at_loop(buf, pos, name, int64_t{0}, nlen))) {
      return al_cons(true, al_sub(buf, al_fx_add(pos, al_fx_add(nlen, int64_t{1})), end));
    } else {
      return xal_proc_env_find_loop(buf, al_fx_add(end, int64_t{1}), n, name, nlen);
    }
  }
}

/// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_getenv(auto name) {
  const auto pr = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/environ");
  });
  if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
    const auto buf = al_at_c<1>(pr);
    const auto hit = xal_proc_env_find_loop(buf, int64_t{0}, al_len(buf), name, al_len(name));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return al_tail(hit);
    }
  } else {
    const auto sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
    if (al_nth(int64_t{0}, ex) == int64_t{0}) {
      return al_nth(int64_t{1}, ex);
    } else {
      return nullptr;
    }
  }
}

/// Read physical current working directory via sys-getcwd under xa-try, returning nil on failure.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_current_dir() {
  const auto r = al_try([=]() -> AlVal {
    return sys_getcwd();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_truthy(xal_abs_path_p(al_at_c<1>(r)))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
/// a component that cannot be probed resolves to nil like a missing one.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_realpath_f_loop(auto cur, auto segs, auto hops, auto want_dir) {
  if (hops > int64_t{40}) {
    return nullptr;
  } else if (al_is_null(segs)) {
    if (al_truthy(want_dir) &&
      al_truthy([&]() -> AlVal {
        const auto st = xal_lstat_quiet(cur);
        return (al_is_null(st) || al_is_null(al_nth(int64_t{3}, st)));
      }())) {
      return nullptr;
    } else {
      return cur;
    }
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xal_realpath_f_loop(cur, rem, hops, want_dir);
    } else if (al_equal(seg, "..")) {
      const auto cst = xal_lstat_quiet(cur);
      if (al_is_null(cst) || al_is_null(al_nth(int64_t{3}, cst))) {
        return nullptr;
      } else {
        return xal_realpath_f_loop(xal_abs_parent(cur), rem, hops, want_dir);
      }
    } else {
      const auto next = al_if(al_equal(cur, "/"), [&]() { return al_cat("/", seg); }, [&]() { return al_cat(cur, "/", seg); });
      const auto st = xal_lstat_quiet(next);
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        const auto tgt = xal_readlink_quiet(next);
        if (al_is_null(tgt) || (al_len(tgt) == int64_t{0}) || al_truthy(xal_has_bad_ctrl_p(tgt))) {
          return nullptr;
        } else {
          const auto ttrail = ((al_len(tgt) > int64_t{1}) &&
            (al_at(tgt, al_fx_sub(al_len(tgt), int64_t{1})) == int64_t{47}));
          const auto nwant = al_if(al_is_null(rem), [&]() { return al_or(want_dir, [&]() -> AlVal { return ttrail; }); }, [&]() { return want_dir; });
          const auto tsegs = xal_split_segs(tgt);
          const auto base = al_if(al_truthy(xal_abs_path_p(tgt)), [&]() { return "/"; }, [&]() { return cur; });
          return xal_realpath_f_loop(base, al_append(tsegs, rem), al_fx_add(hops, int64_t{1}), nwant);
        }
      } else if (al_is_null(rem)) {
        if (al_truthy(want_dir) && (al_is_null(st) || al_is_null(al_nth(int64_t{3}, st)))) {
          return nullptr;
        } else {
          return next;
        }
      } else if ((!al_is_null(st)) && (!(al_is_null(al_nth(int64_t{3}, st))))) {
        return xal_realpath_f_loop(next, rem, hops, want_dir);
      } else {
        return nullptr;
      }
    }
  }
}

/// Resolve canonical absolute path via native syscalls without forking, or return nil on failure.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_realpath_f(auto path) {
  if (al_is_null(path) || (al_len(path) == int64_t{0}) || al_truthy(xal_has_bad_ctrl_p(path))) {
    return nullptr;
  } else {
    const auto want_dir = ((al_len(path) > int64_t{1}) &&
      (al_at(path, al_fx_sub(al_len(path), int64_t{1})) == int64_t{47}));
    const auto abs_p = [&]() -> AlVal {
      if (al_truthy(xal_abs_path_p(path))) {
        return path;
      } else {
        const auto cwd = xal_current_dir();
        if (al_is_null(cwd)) {
          return nullptr;
        } else {
          return xal_path_join(cwd, path);
        }
      }
    }();
    if (al_is_null(abs_p)) {
      return nullptr;
    } else {
      return xal_realpath_f_loop("/", xal_split_segs(abs_p), int64_t{0}, want_dir);
    }
  }
}

/// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_logical_cwd() {
  const auto phys = xal_current_dir();
  if (al_is_null(phys)) {
    return nullptr;
  } else {
    const auto pwd_raw = xal_getenv("PWD");
    if ((!al_is_null(pwd_raw)) &&
      al_truthy(xal_abs_path_p(pwd_raw)) &&
      (!al_truthy(xal_has_bad_ctrl_p(pwd_raw)))) {
      const auto pwd_clean = xal_strip_trail_slashes(pwd_raw);
      if ((!al_truthy(xal_has_dot_seg_p(xal_split_segs(pwd_clean)))) &&
        al_truthy(xal_dir_p(pwd_clean)) &&
        al_equal(xal_realpath_f(pwd_clean), phys)) {
        return pwd_clean;
      } else {
        return phys;
      }
    } else {
      return phys;
    }
  }
}

/// Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path.
// local
// effects: !exec
[[nodiscard]] bool xal_os_link_p(std::string path) {
  return ((al_equal(path, "/tmp") || al_equal(path, "/var")) &&
    (al_head(al_sys_exec(al_list("/bin/sh", "-c", al_cat(xal_bsd_host_script(), "os_lnk \"$1\""), "_", path), "")) == int64_t{0}));
}

/// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_walk_abs_symlink_stack(auto segs, auto stk) {
  if (al_is_null(segs)) {
    return nullptr;
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xal_walk_abs_symlink_stack(rem, stk);
    } else if (al_equal(seg, "..")) {
      return xal_walk_abs_symlink_stack(
        rem,
        al_if(al_is_null(stk), [&]() { return nullptr; }, [&]() { return al_tail(stk); })
      );
    } else {
      const auto next = al_if(al_is_null(stk), [&]() { return al_cat("/", seg); }, [&]() { return al_cat(al_head(stk), "/", seg); });
      if (!al_truthy(xal_lstat_symlink_p(next))) {
        return xal_walk_abs_symlink_stack(rem, al_cons(next, stk));
      } else if (xal_os_link_p(next)) {
        return xal_walk_abs_symlink_stack(rem, al_list(al_cat("/private", next), "/private"));
      } else {
        return next;
      }
    }
  }
}

/// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_check_abs_symlink_hit(auto abs_path) {
  return xal_walk_abs_symlink_stack(xal_split_segs(abs_path), nullptr);
}

/// Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_path_symlink_hit(auto path) {
  if (al_is_null(path) || (al_len(path) == int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xal_has_bad_ctrl_p(path))) {
    return path;
  } else {
    const auto p = xal_strip_trail_slashes(path);
    if (al_truthy(xal_abs_path_p(p))) {
      return xal_check_abs_symlink_hit(p);
    } else {
      const auto lcwd = xal_logical_cwd();
      if (al_is_null(lcwd)) {
        return path;
      } else {
        return xal_check_abs_symlink_hit(xal_path_join(lcwd, p));
      }
    }
  }
}

/// Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_prepare_cache_dir(auto path) {
  if (al_is_null(path) ||
    (al_len(path) == int64_t{0}) ||
    al_truthy(xal_has_bad_ctrl_p(path)) ||
    (!al_is_null(xal_path_symlink_hit(path)))) {
    return nullptr;
  } else {
    const auto cpath = xal_strip_trail_slashes(path);
    const auto lst = xal_lstat_or_err(cpath);
    if (al_eq(lst, al_sym("err")) ||
      (al_truthy(lst) && ((al_nth(int64_t{2}, lst) & int64_t{61440}) == int64_t{40960}))) {
      return nullptr;
    } else {
      const auto [need_tmp, need_old] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(lst) && al_truthy(al_nth(int64_t{3}, lst))) {
          return xal_cache_reap_needs(cpath);
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      }();
      const auto check = al_cat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), xal_chk_pfx_script(), "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; ", xal_sh_me_script(), xal_check_ancestors_script(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; ", "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; ", xal_check_cache_entries_script(), al_if(al_truthy(need_tmp), [&]() { return xal_reap_stale_tmps_script(); }, [&]() { return ""; }), al_if(al_truthy(need_old), [&]() { return xal_reap_old_format_script(); }, [&]() { return ""; }), "printf %s \"$directory\"");
      const auto res = al_sys_exec(al_list("/bin/sh", "-c", check, "_", cpath), "");
      if (al_head(res) == int64_t{0}) {
        return al_head(al_tail(res));
      } else {
        return nullptr;
      }
    }
  }
}

/// Strip trailing '/' bytes from a non-root path.
[[nodiscard]] AlVal xal_strip_trail_slashes_loop(auto p, auto hi) {
  if ((hi > int64_t{1}) && (al_at(p, al_fx_sub(hi, int64_t{1})) == int64_t{47})) {
    return xal_strip_trail_slashes_loop(p, al_fx_sub(hi, int64_t{1}));
  } else {
    return al_sub(p, int64_t{0}, hi);
  }
}

/// Return path with redundant trailing '/' characters removed while preserving "/".
[[nodiscard]] AlVal xal_strip_trail_slashes(auto p) {
  const auto n = al_len(p);
  if (n <= int64_t{1}) {
    return p;
  } else {
    return xal_strip_trail_slashes_loop(p, n);
  }
}

/// Tail-recursively split a POSIX path string on '/' into non-empty segments.
[[nodiscard]] AlVal xal_split_segs_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    return al_reverse(al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; }));
  } else if (al_at(s, i) == int64_t{47}) {
    const auto acc2 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
    return xal_split_segs_loop(s, al_fx_add(i, int64_t{1}), n, al_fx_add(i, int64_t{1}), acc2);
  } else {
    return xal_split_segs_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Split a POSIX path on '/' into non-empty components.
[[nodiscard]] AlVal xal_split_segs(auto s) {
  return xal_split_segs_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Pop the last segment of an absolute canonical path, clamping at "/".
[[nodiscard]] AlVal xal_abs_parent(auto cur) {
  const auto n = al_len(cur);
  if (n <= int64_t{1}) {
    return "/";
  } else {
    const auto idx = xal_rfind_byte(cur, int64_t{47}, al_fx_sub(n, int64_t{1}));
    if (idx <= int64_t{0}) {
      return "/";
    } else {
      return al_sub(cur, int64_t{0}, idx);
    }
  }
}

/// Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
/// component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_realpath_m_loop(auto cur, auto segs, auto hops) {
  if (hops > int64_t{40}) {
    return nullptr;
  } else if (al_is_null(segs)) {
    return cur;
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xal_realpath_m_loop(cur, rem, hops);
    } else if (al_equal(seg, "..")) {
      return xal_realpath_m_loop(xal_abs_parent(cur), rem, hops);
    } else {
      const auto next_p = al_if(al_equal(cur, "/"), [&]() { return al_cat("/", seg); }, [&]() { return al_cat(cur, "/", seg); });
      const auto st = xal_lstat_or_err(next_p);
      if (al_eq(st, al_sym("err"))) {
        return nullptr;
      } else if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        const auto target = xal_readlink_quiet(next_p);
        if (al_is_null(target) ||
          (al_len(target) == int64_t{0}) ||
          al_truthy(xal_has_nul_p(target, int64_t{0}, al_len(target)))) {
          return nullptr;
        } else {
          const auto base = al_if((al_at_c<0>(target) == int64_t{47}), [&]() { return "/"; }, [&]() { return cur; });
          return xal_realpath_m_loop(
            base,
            al_append(xal_split_segs(target), rem),
            al_fx_add(hops, int64_t{1})
          );
        }
      } else {
        return xal_realpath_m_loop(next_p, rem, hops);
      }
    }
  }
}

/// Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
/// an unreadable working directory, or a component that cannot be probed.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_realpath_missing(auto path) {
  if (al_is_null(path) ||
    (al_len(path) == int64_t{0}) ||
    al_truthy(xal_has_nul_p(path, int64_t{0}, al_len(path)))) {
    return nullptr;
  } else {
    const auto abs_p = [&]() -> AlVal {
      if (al_at_c<0>(path) == int64_t{47}) {
        return path;
      } else {
        const auto cwd = xal_current_dir();
        if (al_is_null(cwd) || (al_len(cwd) == int64_t{0})) {
          return nullptr;
        } else if (al_equal(cwd, "/")) {
          return al_cat("/", path);
        } else {
          return al_cat(cwd, "/", path);
        }
      }
    }();
    if (al_is_null(abs_p)) {
      return nullptr;
    } else {
      return xal_realpath_m_loop("/", xal_split_segs(abs_p), int64_t{0});
    }
  }
}

/// Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_resolve_out_native(auto out) {
  if (al_is_null(out) || (al_len(out) == int64_t{0})) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    const auto out_r = xal_realpath_missing(out);
    if (al_is_null(out_r)) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto tpath = xal_strip_trail_slashes(out);
      const auto tn = al_len(tpath);
      const auto sl = xal_rfind_byte(tpath, int64_t{47}, al_fx_sub(tn, int64_t{1}));
      if (al_equal(tpath, "/")) {
        return std::make_tuple(out_r, "/", "/");
      } else if (sl >= int64_t{0}) {
        const auto d = al_if((sl == int64_t{0}), [&]() { return "/"; }, [&]() { return al_sub(tpath, int64_t{0}, sl); });
        const auto b = al_sub(tpath, al_fx_add(sl, int64_t{1}), tn);
        const auto out_p = xal_realpath_missing(d);
        if (al_is_null(out_p)) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          const auto out_d = [&]() -> AlVal {
            if ((al_len(b) == int64_t{0}) || al_equal(b, ".")) {
              return out_p;
            } else if (al_equal(b, "..")) {
              return xal_realpath_missing(al_cat(out_p, "/.."));
            } else if (al_equal(out_p, "/")) {
              return al_cat("/", b);
            } else {
              return al_cat(out_p, "/", b);
            }
          }();
          if (al_is_null(out_d)) {
            return std::make_tuple(nullptr, nullptr, nullptr);
          } else {
            return std::make_tuple(out_r, out_p, out_d);
          }
        }
      } else if (al_equal(tpath, ".") || al_equal(tpath, "..")) {
        const auto out_p = xal_realpath_missing(".");
        if (al_is_null(out_p)) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          return std::make_tuple(out_r, out_p, out_r);
        }
      } else {
        const auto out_p = xal_realpath_missing(".");
        if (al_is_null(out_p)) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          return std::make_tuple(out_r, out_p, al_if(al_equal(out_p, "/"), [&]() { return al_cat("/", tpath); }, [&]() { return al_cat(out_p, "/", tpath); }));
        }
      }
    }
  }
}

/// Check whether canonical path a equals or lies inside canonical directory b.
[[nodiscard]] AlVal xal_in_dir_p(auto a, auto b) {
  const auto la = al_len(a);
  const auto lb = al_len(b);
  if (al_equal(a, b)) {
    return true;
  } else if (al_equal(b, "/")) {
    return true;
  } else if ((la > lb) && al_string_eq_at(a, int64_t{0}, b) && (al_at(a, lb) == int64_t{47})) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef).
[[nodiscard]] AlVal xal_stat_may_be_ef_p(auto st1, auto st2) {
  return ((!al_is_null(st1)) &&
    (!al_is_null(st2)) &&
    (al_head(st1) == al_head(st2)) &&
    (al_head(al_tail(st1)) == al_head(al_tail(st2))) &&
    (al_nth(int64_t{2}, st1) == al_nth(int64_t{2}, st2)) &&
    al_equal(al_nth(int64_t{3}, st1), al_nth(int64_t{3}, st2)));
}

/// Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_read_proc_env() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/environ");
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil.
[[nodiscard]] AlVal xal_env_get_loop(auto buf, auto pos, auto n, auto pfx, auto plen) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    const auto end = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return nul; });
    const auto nxt = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nul, int64_t{1}); });
    if ((al_fx_sub(end, pos) >= plen) && al_string_eq_at(buf, pos, pfx)) {
      return al_sub(buf, al_fx_add(pos, plen), end);
    } else {
      return xal_env_get_loop(buf, nxt, n, pfx, plen);
    }
  }
}

/// Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent.
[[nodiscard]] AlVal xal_env_get(auto env_buf, auto name) {
  if (al_is_null(env_buf)) {
    return nullptr;
  } else {
    const auto pfx = al_cat(name, "=");
    return xal_env_get_loop(env_buf, int64_t{0}, al_len(env_buf), pfx, al_len(pfx));
  }
}

/// Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_default_key_from_env(auto env_buf) {
  const auto akf = xal_env_get(env_buf, "ALIEN_XAO_KEY_FILE");
  if (al_truthy(akf) && (al_len(akf) > int64_t{0})) {
    return std::make_tuple(akf, true);
  } else {
    const auto xdg = xal_env_get(env_buf, "XDG_CONFIG_HOME");
    if (al_truthy(xdg) && (al_len(xdg) > int64_t{0})) {
      return std::make_tuple(al_cat(xdg, "/alien/xao-cache.key"), nullptr);
    } else {
      const auto hm = xal_env_get(env_buf, "HOME");
      if (al_truthy(hm) && (al_len(hm) > int64_t{0})) {
        return std::make_tuple(al_cat(hm, "/.config/alien/xao-cache.key"), nullptr);
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    }
  }
}

/// Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf").
[[nodiscard]] AlVal xal_trim_trail_lf(auto s, auto hi) {
  if ((hi > int64_t{0}) && (al_at(s, al_fx_sub(hi, int64_t{1})) == int64_t{10})) {
    return xal_trim_trail_lf(s, al_fx_sub(hi, int64_t{1}));
  } else {
    return al_sub(s, int64_t{0}, hi);
  }
}

/// Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d).
[[nodiscard]] std::string xal_sh_resolve_out_script() {
  return al_cat(xal_bsd_host_script(), xal_bsd_realpath_script(), "[ -n \"$out\" ] || exit 2; ", "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; ", "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; ", "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; ", ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ");
}

/// Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message.
[[nodiscard]] std::string xal_format_cache_alias(std::string raw) {
  if ((al_len(raw) >= int64_t{4}) && al_equal(al_sub(raw, int64_t{0}, int64_t{4}), "key:")) {
    return al_cat("XAO output aliases the XAO cache key file: ", al_sub(raw, int64_t{4}, al_len(raw)));
  } else if ((al_len(raw) >= int64_t{5}) && al_equal(al_sub(raw, int64_t{0}, int64_t{5}), "plan:")) {
    return al_cat("XAO output aliases the XAO cache plan file: ", al_sub(raw, int64_t{5}, al_len(raw)));
  } else if ((al_len(raw) >= int64_t{6}) && al_equal(al_sub(raw, int64_t{0}, int64_t{6}), "cache:")) {
    return al_cat("XAO output aliases the XAO cache directory or a file inside it: ", al_sub(raw, int64_t{6}, al_len(raw)));
  } else if ((al_len(raw) >= int64_t{6}) && al_equal(al_sub(raw, int64_t{0}, int64_t{6}), "stage:")) {
    return al_cat("XAO output aliases the XAO private staging directory: ", al_sub(raw, int64_t{6}, al_len(raw)));
  } else {
    return al_cat("XAO output aliases an XAO cache path: ", raw);
  }
}

/// Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xal_output_cache_alias_sh(auto output, auto cache_dir, auto key_path, auto plan_path, auto staging_dir) {
  const auto check = al_cat("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; ", xal_sh_resolve_out_script(), "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; ", "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; ", "if [ -z \"$kf\" ]; then ", "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; ", "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; ", "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; ", "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; ", "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; ", "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; ", "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; ", "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; ", "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; ", "exit 1");
  const auto res = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    check,
    "_",
    output,
    al_if(al_is_null(cache_dir), [&]() { return ""; }, [&]() { return cache_dir; }),
    al_if(al_is_null(key_path), [&]() { return ""; }, [&]() { return key_path; }),
    al_if(al_is_null(plan_path), [&]() { return ""; }, [&]() { return plan_path; }),
    al_if(al_is_null(staging_dir), [&]() { return ""; }, [&]() { return staging_dir; })
  ), "");
  if (al_head(res) == int64_t{0}) {
    return std::make_tuple(xal_format_cache_alias(al_head(al_tail(res))), nullptr);
  } else if (al_head(res) == int64_t{1}) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    return std::make_tuple(nullptr, "Cannot check XAO output against XAO cache paths");
  }
}

/// Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_native_same_p(auto out_r, auto out_d, auto out_st, auto target) {
  const auto tr = xal_realpath_missing(target);
  if (al_is_null(tr)) {
    return al_sym("fallback");
  } else if (al_equal(out_r, tr) || al_equal(out_d, tr)) {
    return al_sym("yes");
  } else if (al_truthy(out_st) && al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(target)))) {
    return al_sym("fallback");
  } else {
    return al_sym("no");
  }
}

/// Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)).
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_native_in_dir_p(auto out_r, auto out_p, auto out_d, auto out_st, auto dir) {
  const auto dr = xal_realpath_missing(dir);
  if (al_is_null(dr)) {
    return std::make_tuple(al_sym("fallback"), nullptr);
  } else if (al_truthy(xal_in_dir_p(out_r, dr)) ||
    al_truthy(xal_in_dir_p(out_d, dr)) ||
    al_truthy(xal_in_dir_p(out_p, dr))) {
    return std::make_tuple(al_sym("yes"), dr);
  } else if (al_truthy(out_st) && al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(dir)))) {
    return std::make_tuple(al_sym("fallback"), dr);
  } else {
    return std::make_tuple(al_sym("no"), dr);
  }
}

/// Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
/// or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_output_cache_alias(auto output, auto cache_dir, auto key_path, auto plan_path, auto staging_dir) {
  const auto [out_r, out_p, out_d] = xal_resolve_out_native(output);
  if (al_is_null(out_r)) {
    return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
  } else {
    const auto env_buf = al_if((al_is_null(key_path) || (al_len(key_path) == int64_t{0})), [&]() { return xal_read_proc_env(); }, [&]() { return nullptr; });
    const auto kf = [&]() -> AlVal {
      if (al_truthy(key_path) && (al_len(key_path) > int64_t{0})) {
        return key_path;
      } else if (al_is_null(env_buf)) {
        return nullptr;
      } else {
        const auto [dkf, _exp] = xal_default_key_from_env(env_buf);
        return al_or(dkf, [&]() -> AlVal { return ""; });
      }
    }();
    if (al_is_null(kf)) {
      return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
    } else {
      const auto out_st = xal_stat_quiet(output);
      const auto kres = al_if((al_len(kf) > int64_t{0}), [&]() { return xal_native_same_p(out_r, out_d, out_st, kf); }, [&]() { return al_sym("no"); });
      if (al_eq(kres, al_sym("yes"))) {
        return std::make_tuple(xal_format_cache_alias(al_cat("key:", kf)), nullptr);
      } else if (al_eq(kres, al_sym("fallback"))) {
        return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
      } else {
        const auto pres = al_if((al_truthy(plan_path) && (al_len(plan_path) > int64_t{0})), [&]() { return xal_native_same_p(out_r, out_d, out_st, plan_path); }, [&]() { return al_sym("no"); });
        if (al_eq(pres, al_sym("yes"))) {
          return std::make_tuple(xal_format_cache_alias(al_cat("plan:", plan_path)), nullptr);
        } else if (al_eq(pres, al_sym("fallback"))) {
          return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
        } else {
          const auto [cres, cr] = [&]() -> std::tuple<AlVal, AlVal> {
            if (al_truthy(cache_dir) && (al_len(cache_dir) > int64_t{0})) {
              return xal_native_in_dir_p(out_r, out_p, out_d, out_st, cache_dir);
            } else {
              return std::make_tuple(al_sym("no"), nullptr);
            }
          }();
          if (al_eq(cres, al_sym("yes"))) {
            return std::make_tuple(xal_format_cache_alias(al_cat("cache:", cr)), nullptr);
          } else if (al_eq(cres, al_sym("fallback"))) {
            return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
          } else {
            const auto [sres, sr] = [&]() -> std::tuple<AlVal, AlVal> {
              if (al_truthy(staging_dir) && (al_len(staging_dir) > int64_t{0})) {
                return xal_native_in_dir_p(out_r, out_p, out_d, out_st, staging_dir);
              } else {
                return std::make_tuple(al_sym("no"), nullptr);
              }
            }();
            if (al_eq(sres, al_sym("yes"))) {
              return std::make_tuple(xal_format_cache_alias(al_cat("stage:", sr)), nullptr);
            } else if (al_eq(sres, al_sym("fallback"))) {
              return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir);
            } else {
              return std::make_tuple(nullptr, nullptr);
            }
          }
        }
      }
    }
  }
}

/// Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xal_output_input_alias_loop(std::string output, XalStrlist inputs, int64_t batch_size) {
  if (al_is_null(inputs)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto [batch, remaining] = xal_split_prefix(inputs, batch_size, nullptr);
    const auto check = al_cat("out=$1; shift; ", xal_sh_resolve_out_script(), al_if(al_is_pair(al_tail(batch)), [&]() { return al_cat("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; ", "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; ", "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; ", "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; ", "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; ", "check_batch \"$@\"; "); }, [&]() { return ""; }), "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; ", "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1");
    const auto res = al_sys_exec(al_cons("/bin/sh", al_cons("-c", al_cons(check, al_cons("_", al_cons(output, batch))))), "");
    if (al_head(res) == int64_t{0}) {
      return std::make_tuple(al_head(al_tail(res)), nullptr);
    } else if (al_head(res) == int64_t{1}) {
      return xal_output_input_alias_loop(output, remaining, batch_size);
    } else if (al_is_pair(al_tail(batch))) {
      return xal_output_input_alias_loop(output, inputs, int64_t{1});
    } else {
      return std::make_tuple(nullptr, "Cannot check XAO output against build inputs");
    }
  }
}

/// Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_output_input_alias_native_loop(auto inputs, auto out_r, auto out_d, auto out_st, auto need_ef) {
  if (al_is_null(inputs)) {
    return std::make_tuple(nullptr, al_reverse(need_ef), nullptr);
  } else {
    const auto inp = al_head(inputs);
    const auto in_r = xal_realpath_missing(inp);
    if (al_is_null(in_r)) {
      return std::make_tuple(nullptr, inputs, true);
    } else if (al_equal(out_r, in_r) || al_equal(out_d, in_r)) {
      return std::make_tuple(inp, nullptr, nullptr);
    } else if (al_truthy(out_st) && al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(inp)))) {
      return xal_output_input_alias_native_loop(
        al_tail(inputs),
        out_r,
        out_d,
        out_st,
        al_cons(inp, need_ef)
      );
    } else {
      return xal_output_input_alias_native_loop(al_tail(inputs), out_r, out_d, out_st, need_ef);
    }
  }
}

/// Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop).
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xal_output_input_alias(auto output, auto inputs) {
  const auto [out_r, _out_p, out_d] = xal_resolve_out_native(output);
  if (al_is_null(out_r)) {
    return xal_output_input_alias_loop(
      al_narrow<std::string>(output),
      al_narrow<XalStrlist>(inputs),
      int64_t{16}
    );
  } else {
    const auto [hit, need_ef, full_fb] = xal_output_input_alias_native_loop(
      inputs,
      out_r,
      out_d,
      xal_stat_quiet(output),
      nullptr
    );
    if (al_truthy(hit)) {
      return std::make_tuple(hit, nullptr);
    } else if (al_truthy(full_fb)) {
      return xal_output_input_alias_loop(
        al_narrow<std::string>(output),
        al_narrow<XalStrlist>(inputs),
        int64_t{16}
      );
    } else if (al_is_null(need_ef)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xal_output_input_alias_loop(
        al_narrow<std::string>(output),
        al_narrow<XalStrlist>(inputs),
        int64_t{16}
      );
    }
  }
}

/// Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
/// aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
[[nodiscard]] AlVal xal_norm_target(std::string tgt) {
  if (al_equal(tgt, "x86_64-linux") || al_equal(tgt, "x86-64-linux")) {
    return "x86_64-linux";
  } else if (al_equal(tgt, "aarch64-linux") ||
    al_equal(tgt, "arm64-linux") ||
    al_equal(tgt, "aarch64") ||
    al_equal(tgt, "arm64")) {
    return "aarch64-linux";
  } else if (al_equal(tgt, "aarch64-apple-darwin") ||
    al_equal(tgt, "arm64-darwin") ||
    al_equal(tgt, "macos-arm64") ||
    al_equal(tgt, "arm64-apple-darwin")) {
    return "aarch64-apple-darwin";
  } else if (al_equal(tgt, "aarch64-apple-ios") ||
    al_equal(tgt, "arm64-ios") ||
    al_equal(tgt, "arm64-apple-ios")) {
    return "aarch64-apple-ios";
  } else if (al_equal(tgt, "aarch64-apple-ios-sim") ||
    al_equal(tgt, "arm64-ios-sim") ||
    al_equal(tgt, "arm64-apple-ios-sim")) {
    return "aarch64-apple-ios-sim";
  } else if (al_equal(tgt, "x86_64-pc-windows-msvc") ||
    al_equal(tgt, "x86-64-pc-windows-msvc") ||
    al_equal(tgt, "x86-64-windows") ||
    al_equal(tgt, "x86_64-windows") ||
    al_equal(tgt, "win64")) {
    return "x86_64-pc-windows-msvc";
  } else {
    return nullptr;
  }
}

