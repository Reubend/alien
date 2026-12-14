// [Alien pure view (cpp) | 347 fns, 0 structs | 0 effectful]

#include <any>
#include <concepts>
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] bool xar_t15_param_impl_p(auto f);
[[nodiscard]] AlVal xar_t15_record_field_loop(auto fs, std::string key);
[[nodiscard]] AlVal xar_t15_index_methods(auto ds, std::string key, std::string scope, auto rg);
[[nodiscard]] AlVal xar_t15_index_assocs(auto ds, std::string key, std::string scope, auto rg);
[[nodiscard]] AlVal xar_t15_register_projections_loop(auto as, auto owner, auto stbl);
[[nodiscard]] std::string xar_t15_projection_param(auto ty);
[[nodiscard]] AlVal xar_t15_infer(auto x, auto stbl);
[[nodiscard]] std::string xar_t15_bind_key(auto x);
[[nodiscard]] AlVal xar_t15_subst(auto ty, auto bs);
[[nodiscard]] AlVal xar_t15_find_binding(auto xs, auto name);
[[nodiscard]] bool xar_t15_quoted_p(auto x);
[[nodiscard]] AlVal xar_t15_match_record_fields(auto ps, auto as, auto vars, auto bs, auto st);
[[nodiscard]] AlVal xar_t15_match_list(auto ps, auto as, auto vars, auto bs, auto st);
[[nodiscard]] AlVal xar_t15_known_impls(std::string key, auto st);
[[nodiscard]] AlVal xar_t15_select_impl(auto fs, auto tuple, auto st, auto hit);
[[nodiscard]] AlVal xar_t15_call_info(std::string key, auto tuple, auto ret, auto st);
[[nodiscard]] AlVal xar_t15_quoted_key(auto x);
[[nodiscard]] AlVal xar_t15_witness_error(auto method, auto st);
[[nodiscard]] AlVal xar_t15_zip_bindings(auto ps, auto ts, auto bs);
[[nodiscard]] std::string xar_t15_trait_key(auto x, auto st);
[[nodiscard]] bool xar_t15_rust_needs_clone_p(auto x, auto later, auto st);
[[nodiscard]] bool xar_t15_rust_type_bounded_p(auto ty, auto cs);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_expr(auto x, auto want, auto st);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_branches(auto xs, auto want, auto st, auto acc, auto ty);
[[nodiscard]] AlVal xar_t15_ordinary_expr(auto x, auto want, auto st);
[[nodiscard]] AlVal xar_t15_shorthand_where(auto ps, auto acc);
[[nodiscard]] AlVal xar_t15_subst_default(auto d, auto sub);
[[nodiscard]] AlVal xar_t15_walk_forms(auto forms, auto st, auto acc);
[[nodiscard]] AlVal xar_t15_nat_find_assoc_loop(auto as, std::string want);
[[nodiscard]] AlVal xar_t15_nat_cons_where_loop(auto cs, auto acc);
[[nodiscard]] AlVal xar_t15_nat_find_impl_loop(auto impls, auto trait, std::string want);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_go_add_proj_params(auto assocs, auto cargs, auto eqm, auto seen, auto acc);
[[nodiscard]] bool xar_t15_go_any_seen_p(auto ms, auto seen);
[[nodiscard]] AlVal xar_t15_go_add_seen(auto ms, auto seen);
[[nodiscard]] AlVal xar_t15_go_record_param_atys(auto pnames, auto raw_params, auto stbl);
[[nodiscard]] std::string xar_t15_erl_fmt_constraint(auto c, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_t15_erl_where_params_loop(auto cs, int64_t i, auto acc);
[[nodiscard]] bool xar_t15_erl_any_field_uses_p(auto tp, auto fs);
[[nodiscard]] AlVal xar_t15_cpp_add_assoc_subst(auto as, auto cargs, auto bs);
[[nodiscard]] std::string xar_t15_cpp_method_req(std::string spec, auto m, auto bs, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_t15_cpp_match_ret_list(auto ps, auto as, auto vset, auto bs);
[[nodiscard]] AlVal xar_t15_sk_order_assocs_loop(auto decls, auto impl_assocs, auto acc);
[[nodiscard]] AlVal xar_t15_sk_req_parts(auto cs, auto tpset, auto acc);
[[nodiscard]] AlVal xar_t15_pjtr_tpset_from_zip(auto ks, auto vs, auto m);
[[nodiscard]] AlVal xar_t15_pjtr_seed_rust_loop(auto forms, std::string scope, auto stbl);
[[nodiscard]] AlVal xar_t15_pjtr_seed_ts_loop(auto forms, std::string scope, auto stbl);
[[nodiscard]] AlVal xar_t15_pjtr_let_tys_loop(auto bnds, auto env, auto outer_stbl, auto acc);
[[nodiscard]] AlVal xar_t15_pjtr_letstar_tys_loop(auto bnds, auto env, auto stbl);
[[nodiscard]] AlVal xar_t15_pjtr_row_ret_loop(auto fps, auto args, std::string rv, auto fallback, auto env, auto stbl);
[[nodiscard]] AlVal xar_t15_pjtr_infer_ty(auto e, auto env, auto stbl);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_ts_collect_expr(auto e, auto env, auto stbl, auto seen, auto acc);
[[nodiscard]] AlVal xar_t15_pjtr_split_csv(std::string s, int64_t i, int64_t n, int64_t st, auto acc);

/// xa_render_t15.aln: surface grammar, structural record types and static witness selection.
/// Identify a reserved keyword without confusing it with a type or declaration name.
// local
[[nodiscard]] bool xar_t15_keyword_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_string_eq_at(al_str(x), int64_t{0}, ":"));
}

/// Recognize all four definition spellings, including private impl methods.
// local
[[nodiscard]] bool xar_t15_def_head_p(auto x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = xar_key_base(al_string_downcase(al_str(x)));
      return al_or(
        xar_str_eq2(s, "def", "def-"),
        [&]() -> AlVal {
          return xar_str_eq2(s, "defun", "defun-local");
        }
      );
    }()));
}

/// Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers.
[[nodiscard]] AlVal xar_t15_impl_params(auto f) {
  if (xar_t15_param_impl_p(f)) {
    return xar_map_list(
      al_head(al_tail(f)),
      [=](auto p) -> AlVal {
        if (al_is_pair(p)) {
          return p;
        } else {
          return al_list(p);
        }
      }
    );
  } else {
    return nullptr;
  }
}

/// Distinguish parameterized headers from ordinary definition and associated-type entries.
[[nodiscard]] bool xar_t15_param_impl_p(auto f) {
  const auto h = al_nth(int64_t{2}, f);
  return (al_is_pair(h) &&
    al_truthy(xar_proper_list_p(h)) &&
    al_is_sym(al_head(h)) &&
    (!al_is_null(al_head(h))) &&
    (!xar_t15_keyword_p(al_head(h))) &&
    (!xar_t15_def_head_p(al_head(h))));
}

/// Stop header parameters at the first keyword, returning the separate constraint tail.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_split_where(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return std::make_tuple(al_reverse(acc), al_tail(xs));
  } else {
    return xar_t15_split_where(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Return just the old-style type parameter declarations in a function header.
[[nodiscard]] AlVal xar_t15_header_params(auto hdr) {
  if (al_is_pair(hdr)) {
    const auto [ps, _cs] = xar_t15_split_where(al_tail(hdr), nullptr);
    return ps;
  } else {
    return nullptr;
  }
}

/// Return explicit constraints without treating their heads as type parameters.
[[nodiscard]] AlVal xar_t15_where(auto hdr) {
  if (al_is_pair(hdr)) {
    const auto [_ps, cs] = xar_t15_split_where(al_tail(hdr), nullptr);
    return cs;
  } else {
    return nullptr;
  }
}

/// Check the whole header, including the optional, nonempty constraint tail.
[[nodiscard]] bool xar_t15_fn_hdr_tail_p(auto xs) {
  if (!al_is_pair(xs)) {
    return al_is_null(xs);
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return (al_is_pair(al_tail(xs)) &&
      al_truthy(xar_all_p(
        al_tail(xs),
        [=](auto c) -> AlVal {
          return al_and(
            al_is_pair(c),
            [&]() -> AlVal {
              return al_and(
                xar_proper_list_p(c),
                [&]() -> AlVal {
                  return (al_is_sym(al_head(c)) && al_is_pair(al_tail(c)));
                }
              );
            }
          );
        }
      )));
  } else if (xar_t15_keyword_p(al_head(xs))) {
    return false;
  } else if (al_is_sym(al_head(xs)) || al_truthy(xar_tparam_constrained_p(al_head(xs)))) {
    return xar_t15_fn_hdr_tail_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Keep native AST symbols in the declaration order used by the witness tuple.
[[nodiscard]] AlVal xar_t15_trait_params(auto f) {
  if (al_is_pair(al_head(al_tail(f)))) {
    return al_tail(al_head(al_tail(f)));
  } else {
    return nullptr;
  }
}

/// Keep all target positions; the legacy unary accessor exposes only the first.
[[nodiscard]] AlVal xar_t15_impl_types(auto f) {
  return al_tail(al_if(xar_t15_param_impl_p(f), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); }));
}

/// Find the trait name without throwing away the original casing.
[[nodiscard]] AlVal xar_t15_impl_trait(auto f) {
  return al_head(al_if(xar_t15_param_impl_p(f), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); }));
}

/// Recognize associated declarations and bindings independently of method headers.
[[nodiscard]] bool xar_t15_assoc_p(auto x) {
  return (al_is_pair(x) &&
    al_eq(al_head(x), al_sym(":type")) &&
    al_is_pair(al_tail(x)) &&
    al_is_sym(al_head(al_tail(x))));
}

/// Extract associated entries in source order, preserving declaration bounds or impl types.
[[nodiscard]] AlVal xar_t15_assocs(auto f) {
  return xar_filter(
    al_if((al_eq(al_head(f), al_sym("impl")) && xar_t15_param_impl_p(f)), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }),
    xar_t15_assoc_p
  );
}

/// Select the T15 path while keeping unary traits without associated types on the old path.
[[nodiscard]] bool xar_t15_trait_p(auto f) {
  return (al_truthy(xar_trait_form_p(f)) &&
    (al_is_pair(al_tail(xar_t15_trait_params(f))) || al_is_pair(xar_t15_assocs(f))));
}

/// Identify impls which must never use the unary dispatcher or unary mangling.
[[nodiscard]] bool xar_t15_impl_p(auto f, auto env, auto stbl) {
  return (al_is_pair(al_tail(xar_t15_impl_types(f))) ||
    al_is_pair(xar_t15_assocs(f)) ||
    (al_truthy(stbl) &&
      xar_t15_trait_p(
        xar_trait_form_of(
          xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(f)), env, stbl),
          stbl
        )
      )));
}

/// Label a constructor pattern by its head, not its local type variable names.
// local
[[nodiscard]] std::string xar_t15_pattern_label(auto ty) {
  return xar_label_ident(al_string_downcase(al_str(al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; }))));
}

/// Build a stable witness stem from every impl target position.
[[nodiscard]] std::string xar_t15_witness_raw(auto trait, auto patterns) {
  return al_cat(xar_label_ident(al_str(trait)), "_", al_string_join(xar_map_list(patterns, xar_t15_pattern_label), "_"));
}

/// Identify record type syntax before generic application handling or uniqueness erasure.
[[nodiscard]] bool xar_t15_record_p(auto ty) {
  return (al_is_pair(ty) &&
    (al_eq(al_head(ty), al_sym("record")) ||
      al_eq(al_head(ty), al_sym("!record")) ||
      al_eq(al_head(ty), al_sym("&record"))));
}

/// Distinguish an optional field from a required field whose value can be nil.
[[nodiscard]] bool xar_t15_record_optional_p(auto f) {
  return al_eq(al_head(al_tail(f)), al_sym(":opt"));
}

/// Return the field's value type without interpreting an optional marker as a type.
[[nodiscard]] AlVal xar_t15_record_field_type(auto f) {
  if (xar_t15_record_optional_p(f)) {
    return al_nth(int64_t{2}, f);
  } else {
    return al_head(al_tail(f));
  }
}

/// Compare keyword labels bytewise for a stable field order independent of input order.
// local
[[nodiscard]] bool xar_t15_key_less_p(std::string a, std::string b, int64_t i) {
  if (i >= al_len(a)) {
    return (i < al_len(b));
  } else if (i >= al_len(b)) {
    return false;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xar_t15_key_less_p(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// Insert one field into canonical order, rejecting repeated runtime key labels.
// local
[[nodiscard]] AlVal xar_t15_record_insert(auto f, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return xar_rev_append(acc, al_list(f));
  } else {
    const auto a = al_string_downcase(al_str(al_head(f)));
    const auto b = al_string_downcase(al_str(al_head(al_head(fields))));
    if (al_equal(a, b)) {
      throw std::runtime_error(al_str(al_cat("render: duplicate record key ", a)));
    } else if (xar_t15_key_less_p(a, b, int64_t{0})) {
      return xar_rev_append(acc, al_cons(f, fields));
    } else {
      return xar_t15_record_insert(f, al_tail(fields), al_cons(al_head(fields), acc));
    }
  }
}

/// Validate field shapes and split the optional row tail away from canonical field data.
// local
[[nodiscard]] AlVal xar_t15_record_parts(auto xs, auto fields, auto unique) {
  if (al_is_null(xs)) {
    return al_list(fields, nullptr, nullptr, unique);
  } else if (!al_is_pair(xs)) {
    throw std::runtime_error(al_str("render: improper record type"));
  } else if (al_eq(al_head(xs), al_sym("&open"))) {
    if (al_is_null(al_tail(xs)) ||
      (al_is_pair(al_tail(xs)) &&
        al_is_sym(al_head(al_tail(xs))) &&
        al_is_null(al_tail(al_tail(xs))))) {
      return al_list(fields, true, al_head(al_tail(xs)), unique);
    } else {
      throw std::runtime_error(al_str("render: &open must be the last record item, optionally followed by a row variable"));
    }
  } else {
    const auto f = al_head(xs);
    const auto n = xar_proper_list_len(f);
    if (al_is_pair(f) &&
      xar_t15_keyword_p(al_head(f)) &&
      (al_len(al_str(al_head(f))) > int64_t{1}) &&
      al_truthy((xar_t15_record_optional_p(f) ? (n == int64_t{3}) : (n == int64_t{2})))) {
      return xar_t15_record_parts(al_tail(xs), xar_t15_record_insert(f, fields, nullptr), unique);
    } else {
      throw std::runtime_error(al_str(al_cat("render: malformed record field ", al_format_sexp(f))));
    }
  }
}

/// Resolve record aliases and return (sorted-fields open-p row-symbol unique-p).
[[nodiscard]] AlVal xar_t15_record_info(auto ty, auto env, auto stbl) {
  const auto rt = al_if((al_truthy(stbl) && al_is_sym(ty)), [&]() { return xar_expand_ty_alias(ty, env, stbl, int64_t{8}); }, [&]() { return ty; });
  if (xar_t15_record_p(rt)) {
    return xar_t15_record_parts(al_tail(rt), nullptr, al_eq(al_head(rt), al_sym("!record")));
  } else {
    return nullptr;
  }
}

/// Find a canonical field by its literal keyword label, or nil for a missing field.
[[nodiscard]] AlVal xar_t15_record_field(auto info, auto key) {
  return xar_t15_record_field_loop(al_head(info), al_string_downcase(al_str(key)));
}

/// Walk the canonical shape without sending labels through identifier sanitization.
// local
[[nodiscard]] AlVal xar_t15_record_field_loop(auto fs, std::string key) {
  if (!al_is_pair(fs)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_str(al_head(al_head(fs)))), key)) {
    return al_head(fs);
  } else {
    return xar_t15_record_field_loop(al_tail(fs), key);
  }
}

/// Render a field value with the same type printer used for normal parameters on its target.
[[nodiscard]] std::string xar_t15_type_in(auto ty, std::string lang, auto kw, auto env, auto stbl, auto tpset) {
  if (al_equal(lang, "go")) {
    return xar_go_render_type_tp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "cpp")) {
    return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "erl")) {
    return xar_erl_render_type(ty, env, stbl, tpset);
  } else if (al_equal(lang, "swift")) {
    return xar_sw_render_type_tp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "kotlin")) {
    return xar_kt_render_type_tp(ty, kw, env, stbl, tpset);
  } else {
    return xar_render_type_in(ty, lang, kw, env, stbl);
  }
}

/// Keep embedded comment terminators, newlines and nested comments out of type comments.
// local
[[nodiscard]] std::string xar_t15_comment_safe(std::string s) {
  return xar_cpp_sanitize_comment(xar_strip_blk_cmts(s), true);
}

/// Format one field with target-specific required/optional notation.
// local
[[nodiscard]] std::string xar_t15_record_field_text(auto f, std::string lang, auto kw, auto env, auto stbl, auto tpset) {
  const auto key = al_str(al_head(f));
  const auto ty = xar_t15_record_field_type(f);
  const auto opt = xar_t15_record_optional_p(f);
  const auto rt = xar_t15_type_in(ty, lang, kw, env, stbl, tpset);
  if (al_equal(lang, "ts")) {
    return al_cat(xar_escape_str(key), (al_truthy(opt) ? "?: " : ": "), rt, ((al_truthy(opt) && (!al_truthy(xar_ty_opt_p(ty)))) ? " | null" : ""));
  } else if (al_equal(lang, "py")) {
    if (al_truthy(opt)) {
      return al_cat(xar_escape_str(key), "?: ", rt);
    } else {
      return al_cat(key, " ", al_format_sexp(ty));
    }
  } else if (al_equal(lang, "erl")) {
    return al_cat(xar_erl_escape_atom_q(key), (al_truthy(opt) ? " => " : " := "), rt);
  } else {
    return al_cat(xar_t15_comment_safe(key), [&]() -> AlVal {
      if (al_truthy(opt)) {
        return "?: ";
      } else if (al_equal(lang, "go")) {
        return " ";
      } else {
        return ": ";
      }
    }(), xar_t15_comment_safe(rt));
  }
}

/// Project structural information while retaining the target's native heterogeneous map ABI.
[[nodiscard]] std::string xar_t15_render_record(auto ty, std::string lang, auto kw, auto env, auto stbl, auto tpset) {
  const auto info = xar_t15_record_info(ty, env, stbl);
  const auto open = al_head(al_tail(info));
  const auto uq = al_nth(int64_t{3}, info);
  if (al_equal(lang, "js")) {
    return "Map<symbol, *>";
  } else if (al_equal(lang, "compact")) {
    return al_format_sexp(ty);
  } else if (al_equal(lang, "ts") && al_truthy(open)) {
    return al_cat((al_truthy(uq) ? "/** @unique */ " : ""), "ReadonlyMap<unknown, unknown>");
  } else {
    const auto base = [&]() -> AlVal {
      if (al_equal(lang, "go")) {
        return "map[any]any";
      } else if (al_equal(lang, "rust")) {
        return "HashMap<Val, Val>";
      } else if (al_equal(lang, "cpp")) {
        return "AlMap";
      } else if (al_equal(lang, "swift")) {
        return "[AnyHashable: Any]";
      } else {
        return "Map<Any, Any?>";
      }
    }();
    const auto fs = xar_map_list(
      al_head(info),
      [=](auto f) -> AlVal {
        return xar_t15_record_field_text(f, lang, kw, env, stbl, tpset);
      }
    );
    const auto s = al_string_join(fs, (al_truthy(xar_str_eq2(lang, "ts", "go")) ? "; " : ", "));
    if (al_equal(lang, "ts")) {
      return al_cat((al_truthy(uq) ? "/** @unique */ " : ""), "AlRecord<{ ", s, " }>");
    } else if (al_equal(lang, "erl")) {
      return al_cat("#{", s, [&]() -> AlVal {
        if (al_truthy(open)) {
          if (al_truthy(fs)) {
            return ", _ => term()";
          } else {
            return "_ => term()";
          }
        } else {
          return "";
        }
      }(), "}");
    } else if (al_equal(lang, "py")) {
      return al_cat("Annotated[dict[", (al_truthy(open) ? "Any" : "_AlSym"), ", Any], ", xar_escape_str(al_cat("record ", s, (al_truthy(open) ? " open" : ""), (al_truthy(uq) ? " @unique" : ""))), "]");
    } else {
      return al_cat(base, " /* record {", s, "}", (al_truthy(open) ? " open" : ""), ((al_truthy(uq) && al_equal(lang, "swift")) ? " inout" : ""), " */");
    }
  }
}

/// Collect row variables only from record row positions, never field labels or field types.
// local
[[nodiscard]] AlVal xar_t15_row_vars(auto todo, auto acc) {
  if (!al_is_pair(todo)) {
    return acc;
  } else {
    const auto x = al_head(todo);
    const auto rest = al_tail(todo);
    if (xar_t15_record_p(x)) {
      const auto info = xar_t15_record_parts(al_tail(x), nullptr, al_eq(al_head(x), al_sym("!record")));
      return xar_t15_row_vars(
        xar_rev_append(xar_map_list(al_head(info), xar_t15_record_field_type), rest),
        al_if(al_truthy(al_nth(int64_t{2}, info)), [&]() { return al_put(acc, al_str(al_nth(int64_t{2}, info)), true); }, [&]() { return acc; })
      );
    } else if (al_is_pair(x)) {
      return xar_t15_row_vars(xar_push_list_rev(x, rest), acc);
    } else {
      return xar_t15_row_vars(rest, acc);
    }
  }
}

/// Detect a row variable used in a value type before erasing its target-side generic.
// local
[[nodiscard]] AlVal xar_t15_row_value_use(auto xs, auto rows) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto rest = al_tail(xs);
    if (xar_t15_record_p(x)) {
      const auto fs = al_head(xar_t15_record_info(x, nullptr, nullptr));
      return xar_t15_row_value_use(
        xar_rev_append(xar_map_list(fs, xar_t15_record_field_type), rest),
        rows
      );
    } else if (al_is_pair(x)) {
      return xar_t15_row_value_use(xar_push_list_rev(x, rest), rows);
    } else if (al_is_sym(x) && al_has(rows, al_string_downcase(al_str(x)))) {
      return x;
    } else {
      return xar_t15_row_value_use(rest, rows);
    }
  }
}

/// Remove runtime-erased row variables without reordering type variables or constraints.
// local
[[nodiscard]] AlVal xar_t15_erase_row_header(auto hdr, auto typed_forms) {
  if (!al_is_pair(hdr)) {
    return hdr;
  } else {
    const auto rows = xar_t15_row_vars(typed_forms, AlMap{});
    const auto ps = xar_filter(
      xar_t15_header_params(hdr),
      [=](auto x) -> AlVal {
        return (!(al_has(rows, xar_tparam_elt_name(x))));
      }
    );
    const auto cs = xar_t15_where(hdr);
    const auto bad = al_if(al_is_pair(al_map_keys(rows)), [&]() { return xar_t15_row_value_use(typed_forms, rows); }, [&]() { return nullptr; });
    if (al_truthy(bad)) {
      throw std::runtime_error(al_str(al_cat("render: row variable ", al_str(bad), " also occurs as a value type")));
    } else if (al_truthy(cs)) {
      return al_cons(al_head(hdr), xar_append_fast(ps, al_cons(al_sym(":where"), cs)));
    } else if (al_truthy(ps)) {
      return al_cons(al_head(hdr), ps);
    } else {
      return al_head(hdr);
    }
  }
}

/// Extract a shallow application head for the inference and registry passes.
// local
[[nodiscard]] std::string xar_t15_head(auto x) {
  if (al_is_pair(x) && al_is_sym(al_head(x))) {
    return al_string_downcase(al_str(al_head(x)));
  } else {
    return "";
  }
}

/// Attach the lexical module to a local declaration key without double-qualifying imports.
// local
[[nodiscard]] std::string xar_t15_key(std::string scope, auto x) {
  const auto raw = al_string_downcase(al_str(x));
  if (al_equal(scope, "") || al_truthy(xar_key_mod(raw))) {
    return raw;
  } else {
    return al_cat(scope, "/", raw);
  }
}

/// Resolve the canonical declaration key through a scope's import aliases and unqualified imports.
// local
[[nodiscard]] std::string xar_t15_import_key(auto rg, std::string ns, auto x, std::string scope, auto ctx) {
  const auto raw = al_string_downcase(al_str(x));
  const auto home = xar_key_mod(raw);
  const auto local = xar_t15_key(scope, x);
  const auto member = xar_key_base(raw);
  if (al_truthy(home)) {
    return al_cat(al_map_get_or(ctx, al_cat("__al_", home), home), "/", member);
  } else if (al_has(rg, al_cat(ns, local))) {
    return local;
  } else {
    const auto from = al_get(ctx, al_cat("__uq_", raw));
    if (al_truthy(from) && al_has(rg, al_cat(ns, from, "/", raw))) {
      return al_cat(from, "/", raw);
    } else {
      return raw;
    }
  }
}

/// Look up a declaration in the current scope through one common import-resolution rule.
// local
[[nodiscard]] AlVal xar_t15_find(auto rg, std::string ns, auto x, std::string scope, auto ctx) {
  return al_get(rg, al_cat(ns, xar_t15_import_key(rg, ns, x, scope, ctx)));
}

/// Read annotated parameter types without dropping untyped entries and their argument positions.
// local
[[nodiscard]] AlVal xar_t15_formal_types(auto ps) {
  return xar_map_list(
    xar_strip_rest_marker(ps, nullptr),
    [=](auto p) -> AlVal {
      const auto [_nm, _ht, ty] = xar_split_typed_item(p);
      return ty;
    }
  );
}

/// Read return annotations even on bodyless method forms.
// local
[[nodiscard]] AlVal xar_t15_return(auto xs) {
  if (al_is_pair(xs) && al_eq(al_head(xs), al_sym("->")) && al_is_pair(al_tail(xs))) {
    return al_head(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Find a declaration header by method's unqualified source name.
// local
[[nodiscard]] AlVal xar_t15_method_decl(auto ds, std::string method) {
  if (!al_is_pair(ds)) {
    return nullptr;
  } else if (al_equal(xar_t15_bind_key(al_head(al_head(ds))), method)) {
    return al_head(ds);
  } else {
    return xar_t15_method_decl(al_tail(ds), method);
  }
}

/// Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records).
[[nodiscard]] AlVal xar_t15_call_formal_types(auto info, auto method, auto env, auto stbl) {
  const auto key = xar_resolve_trait_key_env(al_str(al_head(info)), env, stbl);
  const auto tf = xar_trait_form_of(key, stbl);
  const auto d = xar_t15_method_decl(xar_trait_methods(tf), xar_key_base(xar_t15_bind_key(method)));
  const auto vars = xar_t15_zip_bindings(xar_t15_trait_params(tf), al_nth(int64_t{2}, info), AlMap{});
  if (al_truthy(d)) {
    return xar_map_list(
      xar_t15_formal_types(al_head(al_tail(d))),
      [=](auto ty) -> AlVal {
        return xar_t15_subst(ty, vars);
      }
    );
  } else {
    return nullptr;
  }
}

/// Find a declaration's trait methods and the owner of each associated type for late resolution.
// local
[[nodiscard]] AlVal xar_t15_index_trait(auto f, std::string scope, auto rg) {
  const auto [raw, _tp] = xar_trait_hdr(f);
  const auto key = xar_t15_key(scope, raw);
  [[maybe_unused]] const auto _x_th_1 = f;
  [[maybe_unused]] const auto _x_th_2 = al_put(rg, al_cat("trait/", key), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xar_t15_index_methods(xar_trait_methods(f), key, scope, _x_th_2);
  return xar_t15_index_assocs(xar_t15_assocs(f), key, scope, _x_th_3);
}

/// Key trait methods separately from ordinary call sites.
// local
[[nodiscard]] AlVal xar_t15_index_methods(auto ds, std::string key, std::string scope, auto rg) {
  if (!al_is_pair(ds)) {
    return rg;
  } else {
    const auto d = al_head(ds);
    return xar_t15_index_methods(
      al_tail(ds),
      key,
      scope,
      al_put(rg, al_cat("method/", xar_t15_key(scope, al_head(d))), al_list(key, d))
    );
  }
}

/// Key associated types in the same lexical scope as their declaring trait.
// local
[[nodiscard]] AlVal xar_t15_index_assocs(auto ds, std::string key, std::string scope, auto rg) {
  if (!al_is_pair(ds)) {
    return rg;
  } else {
    return xar_t15_index_assocs(
      al_tail(ds),
      key,
      scope,
      al_put(rg, al_cat("assoc/", xar_t15_key(scope, al_head(al_tail(al_head(ds))))), key)
    );
  }
}

/// Index constructor parameter types so nested calls can use the enclosing field's expected type.
// local
[[nodiscard]] AlVal xar_t15_index_ctor(auto hdr, auto fs, std::string scope, auto rg) {
  const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
  const auto sig = al_list(hdr, xar_t15_formal_types(fs), hdr);
  const auto key = xar_t15_key(scope, nm);
  const auto mk = xar_t15_key(scope, al_cat("make-", al_str(nm)));
  return al_put(al_put(rg, al_cat("sig/", key), sig), al_cat("sig/", mk), sig);
}

/// Record each ADT constructor with the owner type's annotated result.
// local
[[nodiscard]] AlVal xar_t15_index_variants(auto xs, auto hdr, std::string scope, auto rg) {
  if (!al_is_pair(xs)) {
    return rg;
  } else {
    const auto v = al_head(xs);
    const auto nm = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto sig = al_list(
      hdr,
      al_if(al_is_pair(v), [&]() { return xar_t15_formal_types(al_tail(v)); }, [&]() { return nullptr; }),
      hdr
    );
    return xar_t15_index_variants(
      al_tail(xs),
      hdr,
      scope,
      al_put(rg, al_cat("sig/", xar_t15_key(scope, nm)), sig)
    );
  }
}

/// Index one scope before rewriting expressions, so forward references resolve identically.
// local
[[nodiscard]] AlVal xar_t15_index(auto forms, std::string scope, auto rg) {
  if (!al_is_pair(forms)) {
    return rg;
  } else {
    const auto f = al_head(forms);
    const auto h = xar_t15_head(f);
    const auto rg1 = [&]() -> AlVal {
      if (al_equal(h, "module") && al_is_sym(al_head(al_tail(f)))) {
        return xar_t15_index(al_tail(al_tail(f)), xar_t15_key(scope, al_head(al_tail(f))), rg);
      } else if (al_truthy(xar_trait_form_p(f))) {
        return xar_t15_index_trait(f, scope, rg);
      } else if (al_truthy(xar_impl_form_p(f))) {
        return rg;
      } else if (al_is_pair(f) &&
        xar_t15_def_head_p(al_head(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto hdr = al_head(al_tail(f));
        const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
        return al_put(rg, al_cat("sig/", xar_t15_key(scope, nm)), al_list(
          hdr,
          xar_t15_formal_types(al_nth(int64_t{2}, f)),
          xar_t15_return(al_tail(al_tail(al_tail(f))))
        ));
      } else if (al_equal(h, "type") && al_is_sym(al_head(al_tail(f))) && al_is_pair(al_tail(al_tail(f)))) {
        return al_put(rg, al_cat("alias/", xar_t15_key(scope, al_head(al_tail(f)))), al_nth(int64_t{2}, f));
      } else if (al_truthy(xar_str_eq2(h, "struct", "defstruct")) && al_is_pair(al_tail(f))) {
        return xar_t15_index_ctor(al_head(al_tail(f)), al_tail(al_tail(f)), scope, rg);
      } else if (al_truthy(xar_str_eq2(h, "data", "deftype")) && al_is_pair(al_tail(f))) {
        return xar_t15_index_variants(al_tail(al_tail(f)), al_head(al_tail(f)), scope, rg);
      } else {
        return rg;
      }
    }();
    return xar_t15_index(al_tail(forms), scope, rg1);
  }
}

/// Build the ordinary stbl projection-owner entry during the renderer's trait prescan.
[[nodiscard]] AlVal xar_t15_register_projections(auto f, std::string key, auto stbl) {
  return xar_t15_register_projections_loop(xar_t15_assocs(f), al_sym(key), stbl);
}

/// Preserve raw owner names in the lookup consumed by target type printers.
// local
[[nodiscard]] AlVal xar_t15_register_projections_loop(auto as, auto owner, auto stbl) {
  if (!al_is_pair(as)) {
    return stbl;
  } else {
    return xar_t15_register_projections_loop(
      al_tail(as),
      owner,
      [&]() -> AlVal {
        const auto name = xar_t15_bind_key(al_head(al_tail(al_head(as))));
        const auto home = xar_key_mod(al_str(owner));
        const auto table = al_put(stbl, al_cat("__t15_assoc_", name), owner);
        if (al_truthy(home)) {
          return al_put(table, al_cat("__t15_assoc_", home, "/", name), owner);
        } else {
          return table;
        }
      }()
    );
  }
}

/// Identify a projection in a type, leaving ordinary generic constructors alone.
[[nodiscard]] AlVal xar_t15_projection_trait(auto ty, auto stbl) {
  if (al_truthy(stbl) && al_is_pair(ty) && al_is_sym(al_head(ty))) {
    return al_get(stbl, al_cat("__t15_assoc_", al_string_downcase(al_str(al_head(ty)))));
  } else {
    return nullptr;
  }
}

/// Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`.
[[nodiscard]] std::string xar_t15_render_projection(auto ty, std::string lang, auto kw, auto env, auto stbl) {
  const auto owner = xar_t15_projection_trait(ty, stbl);
  const auto tpset = xar_eff_tpset(nullptr, stbl);
  const auto bound = al_if(al_is_null(tpset), [&]() { return nullptr; }, [&]() { return al_get(tpset, al_string_downcase(al_str(al_head(ty)))); });
  if (al_equal(lang, "rust") && al_is_pair(al_tail(ty))) {
    const auto params = xar_render_type_list_in(al_tail(ty), lang, kw, env, stbl, nullptr);
    const auto name = xar_trait_pascal_in(al_str(owner), env, stbl, kw, lang);
    const auto suffix = al_if(al_is_pair(al_tail(params)), [&]() { return al_cat("<", al_string_join(al_tail(params), ", "), ">"); }, [&]() { return ""; });
    return al_cat("<", al_head(params), " as ", name, suffix, ">::", xar_pascal_ident(al_str(al_head(ty)), kw));
  } else if (!al_is_null(bound)) {
    return bound;
  } else {
    return xar_t15_projection_param(ty);
  }
}

/// Name an unresolved abstract projection without confusing it with an application constructor.
[[nodiscard]] std::string xar_t15_projection_param(auto ty) {
  return al_bytes_concat(xar_map_list(
    ty,
    [=](auto p) -> AlVal {
      return xar_pascal_ident(xar_ty_expr_label(p), AlMap{});
    }
  ));
}

/// Infer a declared field after a literal-key read, retaining the distinction between absence and nil.
// local
[[nodiscard]] AlVal xar_t15_infer_field(auto x, std::string h, auto stbl) {
  const auto raw = xar_t15_infer(al_head(al_tail(x)), stbl);
  const auto info = xar_t15_record_info(raw, nullptr, stbl);
  const auto k = xar_t15_quoted_key(al_nth(int64_t{2}, x));
  const auto f = al_if((al_truthy(info) && al_truthy(k)), [&]() { return xar_t15_record_field(info, k); }, [&]() { return nullptr; });
  if (!al_truthy(f)) {
    return nullptr;
  } else {
    const auto ty = xar_t15_record_field_type(f);
    if (al_truthy(xar_str_eq2(h, "get", "map-get")) &&
      xar_t15_record_optional_p(f) &&
      (!al_truthy(xar_ty_opt_p(ty)))) {
      return al_list(al_sym("?"), ty);
    } else {
      return ty;
    }
  }
}

/// Read a native pair element type while preserving dynamic fallback for proper lists.
[[nodiscard]] AlVal xar_t15_pair_item_type(auto expr, int64_t i, auto stbl) {
  const auto ty = xar_infer_arg_ty(expr, stbl);
  if (al_equal(xar_t15_head(ty), "pair")) {
    return al_nth(al_fx_add(i, int64_t{1}), ty);
  } else {
    return nullptr;
  }
}

/// Read native returns and record field types for backends that need typed map operations.
[[nodiscard]] AlVal xar_t15_infer(auto x, auto stbl) {
  const auto h = xar_t15_head(x);
  if (al_equal(h, "__xar_t15_call")) {
    return al_nth(int64_t{5}, al_head(al_tail(x)));
  } else if (al_truthy(xar_str_eq2(h, "get", "map-get")) ||
    al_truthy(xar_str_eq2(h, "get-or", "map-get-or"))) {
    return xar_t15_infer_field(x, h, stbl);
  } else if (al_truthy(xar_str_eq2(h, "put", "map-put")) || al_truthy(xar_str_eq2(h, "del", "map-del"))) {
    return xar_t15_infer(al_head(al_tail(x)), stbl);
  } else if (al_is_pair(x) && al_is_sym(al_head(x))) {
    return al_or(
      xar_infer_arg_ty(x, stbl),
      [&]() -> AlVal {
        return al_if(al_truthy(stbl), [&]() { return al_get(stbl, al_cat("__t15_ret_", h)); }, [&]() { return nullptr; });
      }
    );
  } else {
    return xar_infer_arg_ty(x, stbl);
  }
}

/// Keep known record returns available to later nested field reads.
[[nodiscard]] AlVal xar_t15_register_record_return(auto f, auto rt, auto stbl) {
  if (al_truthy(rt) && al_truthy(xar_t15_record_info(rt, nullptr, stbl))) {
    const auto [_sym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
    return al_put(stbl, al_cat("__t15_ret_", al_string_downcase(raw)), rt);
  } else {
    return stbl;
  }
}

/// Extract a declared variable name from either a bare declaration or shorthand bounds.
// local
[[nodiscard]] AlVal xar_t15_tp_sym(auto x) {
  if (al_is_pair(x)) {
    return al_head(x);
  } else {
    return x;
  }
}

/// Keep bound lookup case-insensitive while preserving source AST on reconstruction.
// local
[[nodiscard]] std::string xar_t15_bind_key(auto x) {
  return al_string_downcase(al_str(x));
}

/// Treat dynamic and unparameterized container types as evidence-free, not as bindings.
// local
[[nodiscard]] bool xar_t15_imprecise_p(auto x) {
  return (al_is_null(x) ||
    (al_is_sym(x) &&
      al_truthy([&]() -> AlVal {
        const auto n = xar_t15_bind_key(x);
        return al_or(
          xar_str_eq2(n, "any", "val"),
          [&]() -> AlVal {
            return al_or(
              xar_str_eq2(n, "map", "vec"),
              [&]() -> AlVal {
                return al_or(xar_str_eq2(n, "list", "pvec"), [&]() -> AlVal { return al_equal(n, "pair"); });
              }
            );
          }
        );
      }())));
}

/// Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions.
// local
[[nodiscard]] std::string xar_t15_prim_key(auto x) {
  const auto n = xar_t15_bind_key(x);
  if (al_equal(n, "fixnum")) {
    return "i64";
  } else if (al_equal(n, "string")) {
    return "str";
  } else if (al_equal(n, "float")) {
    return "f64";
  } else if (al_equal(n, "boolean")) {
    return "bool";
  } else if (al_equal(n, "symbol")) {
    return "sym";
  } else {
    return n;
  }
}

/// Transform record fields while preserving the row tail as syntax.
// local
[[nodiscard]] AlVal xar_t15_map_record_items(auto xs, auto f) {
  if ((!al_is_pair(xs)) || al_eq(al_head(xs), al_sym("&open"))) {
    return xs;
  } else {
    return al_cons(f(al_head(xs)), xar_t15_map_record_items(al_tail(xs), f));
  }
}

/// Apply an instance substitution through nested type expressions without replacing constructors.
// local
[[nodiscard]] AlVal xar_t15_subst(auto ty, auto bs) {
  if (al_is_sym(ty)) {
    return al_map_get_or(bs, xar_t15_bind_key(ty), ty);
  } else if (xar_t15_quoted_p(ty)) {
    return ty;
  } else if (xar_t15_record_p(ty)) {
    return al_cons(al_head(ty), xar_t15_map_record_items(
      al_tail(ty),
      [=](auto x) -> AlVal {
        return xar_t15_subst(x, bs);
      }
    ));
  } else if (al_is_pair(ty)) {
    return al_cons(al_if(al_is_sym(al_head(ty)), [&]() { return al_head(ty); }, [&]() { return xar_t15_subst(al_head(ty), bs); }), xar_map_list(
      al_tail(ty),
      [=](auto x) -> AlVal {
        return xar_t15_subst(x, bs);
      }
    ));
  } else {
    return ty;
  }
}

/// Associate equal projections with their declared equality target.
// local
[[nodiscard]] AlVal xar_t15_equality(auto ty, auto cs) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(cs)), al_sym("=")) && al_equal(ty, al_head(al_tail(al_head(cs))))) {
    return al_nth(int64_t{2}, al_head(cs));
  } else {
    return xar_t15_equality(ty, al_tail(cs));
  }
}

/// Normalize aliases and explicit projection equalities before matching shapes.
// local
[[nodiscard]] AlVal xar_t15_resolve_type(auto ty, auto st, int64_t depth) {
  if (al_is_null(ty) || (depth >= int64_t{16})) {
    return ty;
  } else {
    const auto rg = al_get(st, "registry");
    const auto sc = al_get(st, "scope");
    const auto ctx = al_get(st, "imports");
    const auto alias = al_if(al_is_sym(ty), [&]() { return xar_t15_find(rg, "alias/", ty, sc, ctx); }, [&]() { return nullptr; });
    const auto eqty = al_if(al_is_pair(ty), [&]() { return xar_t15_equality(ty, al_get(st, "where")); }, [&]() { return nullptr; });
    const auto projection = al_if((al_is_pair(ty) && al_is_sym(al_head(ty))), [&]() { return xar_t15_find(rg, "assoc/", al_head(ty), sc, ctx); }, [&]() { return nullptr; });
    if (al_truthy(xar_t12_refine_p(ty, al_get(st, "renderer-stbl"), ctx))) {
      return xar_t15_resolve_type(xar_t12_refine_base(ty), st, al_fx_add(depth, int64_t{1}));
    } else if (al_truthy(eqty)) {
      return xar_t15_resolve_type(eqty, st, al_fx_add(depth, int64_t{1}));
    } else if (al_truthy(alias)) {
      return xar_t15_resolve_type(alias, st, al_fx_add(depth, int64_t{1}));
    } else if (al_truthy(projection) && (!(al_has(st, "match-impl")))) {
      const auto fs = xar_t15_known_impls(projection, st);
      const auto hit = xar_t15_select_impl(fs, al_tail(ty), st, nullptr);
      const auto binding = al_if(al_is_pair(hit), [&]() { return xar_t15_find_binding(xar_t15_assocs(al_head(hit)), al_head(ty)); }, [&]() { return nullptr; });
      if (al_truthy(binding)) {
        return xar_t15_resolve_type(
          xar_t15_subst(binding, al_head(al_tail(hit))),
          st,
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return ty;
      }
    } else if (xar_t15_record_p(ty)) {
      return al_cons(al_head(ty), xar_t15_map_record_items(
        al_tail(ty),
        [=](auto x) -> AlVal {
          return xar_t15_resolve_type(x, st, al_fx_add(depth, int64_t{1}));
        }
      ));
    } else if (al_is_pair(ty) &&
      (!(al_eq(al_head(ty), al_sym("quote")))) &&
      al_truthy(xar_proper_list_p(ty))) {
      return al_cons(al_if(al_is_sym(al_head(ty)), [&]() { return al_head(ty); }, [&]() { return xar_t15_resolve_type(al_head(ty), st, al_fx_add(depth, int64_t{1})); }), xar_map_list(
        al_tail(ty),
        [=](auto x) -> AlVal {
          return xar_t15_resolve_type(x, st, al_fx_add(depth, int64_t{1}));
        }
      ));
    } else {
      return ty;
    }
  }
}

/// Read an associated type's binding from a selected impl.
// local
[[nodiscard]] AlVal xar_t15_find_binding(auto xs, auto name) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_equal(xar_t15_bind_key(al_head(al_tail(al_head(xs)))), xar_key_base(xar_t15_bind_key(name)))) {
    return al_nth(int64_t{2}, al_head(xs));
  } else {
    return xar_t15_find_binding(al_tail(xs), name);
  }
}

/// True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
/// case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
// local
[[nodiscard]] bool xar_t15_quoted_p(auto x) {
  return (al_is_pair(x) && al_eq(al_head(x), al_sym("quote")));
}

/// Match checked constructor trees; nil is mismatch and a map is successful bindings.
// local
[[nodiscard]] AlVal xar_t15_match(auto p, auto actual, auto vars, auto bs, auto st) {
  const auto a = xar_t15_resolve_type(actual, st, int64_t{0});
  const auto p_2 = al_if((al_is_sym(p) && (!(al_has(vars, xar_t15_bind_key(p))))), [&]() { return xar_t15_resolve_type(p, st, int64_t{0}); }, [&]() { return p; });
  if (al_is_null(bs)) {
    return nullptr;
  } else if (xar_t15_imprecise_p(a) || al_is_null(p_2)) {
    return bs;
  } else if (xar_t15_quoted_p(p_2) || xar_t15_quoted_p(a)) {
    if (al_equal(p_2, a)) {
      return bs;
    } else {
      return nullptr;
    }
  } else if (al_is_sym(p_2) && al_has(vars, xar_t15_bind_key(p_2))) {
    const auto k = xar_t15_bind_key(p_2);
    const auto old = al_get(bs, k);
    if (al_is_null(old)) {
      return al_put(bs, k, a);
    } else {
      return xar_t15_match(old, a, AlMap{}, bs, st);
    }
  } else if (al_is_sym(p_2) && al_is_sym(a)) {
    if (al_equal(xar_t15_prim_key(p_2), xar_t15_prim_key(a))) {
      return bs;
    } else {
      return nullptr;
    }
  } else if (xar_t15_record_p(p_2) && xar_t15_record_p(a)) {
    const auto pi = xar_t15_record_info(p_2, nullptr, nullptr);
    const auto ai = xar_t15_record_info(a, nullptr, nullptr);
    if (al_eq(al_head(al_tail(pi)), al_head(al_tail(ai))) &&
      al_eq(al_nth(int64_t{3}, pi), al_nth(int64_t{3}, ai))) {
      return xar_t15_match_record_fields(al_head(pi), al_head(ai), vars, bs, st);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(p_2) &&
    al_truthy(xar_t15_find(
      al_get(st, "registry"),
      "assoc/",
      al_head(p_2),
      al_narrow<std::string>(al_get(st, "scope")),
      al_get(st, "imports")
    ))) {
    return bs;
  } else if (al_is_pair(p_2) && al_is_pair(a) && al_equal(xar_t15_head(p_2), xar_t15_head(a))) {
    return xar_t15_match_list(al_tail(p_2), al_tail(a), vars, bs, st);
  } else if (al_equal(p_2, a)) {
    return bs;
  } else {
    return nullptr;
  }
}

/// Match record fields canonically while ignoring the erased row and ownership metadata.
// local
[[nodiscard]] AlVal xar_t15_match_record_fields(auto ps, auto as, auto vars, auto bs, auto st) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_is_null(ps) && al_is_null(as)) {
    return bs;
  } else if (al_is_pair(ps) &&
    al_is_pair(as) &&
    al_equal(xar_t15_bind_key(al_head(al_head(ps))), xar_t15_bind_key(al_head(al_head(as)))) &&
    al_eq(xar_t15_record_optional_p(al_head(ps)), xar_t15_record_optional_p(al_head(as)))) {
    return xar_t15_match_record_fields(
      al_tail(ps),
      al_tail(as),
      vars,
      xar_t15_match(
        xar_t15_record_field_type(al_head(ps)),
        xar_t15_record_field_type(al_head(as)),
        vars,
        bs,
        st
      ),
      st
    );
  } else {
    return nullptr;
  }
}

/// Check constructor arity and propagate repeated variable bindings across arguments.
// local
[[nodiscard]] AlVal xar_t15_match_list(auto ps, auto as, auto vars, auto bs, auto st) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_is_null(ps) && al_is_null(as)) {
    return bs;
  } else if (al_is_pair(ps) && al_is_pair(as)) {
    return xar_t15_match_list(
      al_tail(ps),
      al_tail(as),
      vars,
      xar_t15_match(al_head(ps), al_head(as), vars, bs, st),
      st
    );
  } else {
    return nullptr;
  }
}

/// Build the type variable set shared by checked matching and expected-type substitution.
// local
[[nodiscard]] AlVal xar_t15_binding_set(auto tps) {
  return xar_tparam_strs_to_set(xar_tparam_strs(tps, nullptr), AlMap{});
}

/// Use the renderer's prescanned impl records so module imports and external impl sites agree.
// local
[[nodiscard]] AlVal xar_t15_known_impls(std::string key, auto st) {
  return xar_map_list(
    xar_trait_impl_recs(key, al_get(st, "renderer-stbl")),
    [=](auto r) -> AlVal {
      return al_at_c<0>(r);
    }
  );
}

/// Only one checked impl may be selected for a fully determined tuple.
// local
[[nodiscard]] AlVal xar_t15_select_impl(auto fs, auto tuple, auto st, auto hit) {
  if (!al_is_pair(fs)) {
    return hit;
  } else {
    const auto f = al_head(fs);
    const auto ps = xar_t15_impl_types(f);
    const auto vars = xar_t15_binding_set(xar_impl_cons(f));
    const auto bs = xar_t15_match_list(
      ps,
      tuple,
      vars,
      AlMap{},
      al_put(al_put(st, "where", nullptr), "match-impl", true)
    );
    if (!al_truthy(bs)) {
      return xar_t15_select_impl(al_tail(fs), tuple, st, hit);
    } else if (al_truthy(hit)) {
      return nullptr;
    } else {
      return xar_t15_select_impl(al_tail(fs), tuple, st, al_list(f, bs));
    }
  }
}

/// Assign deterministic witness argument names to actual trait constraints, skipping equalities.
// local
[[nodiscard]] AlVal xar_t15_scope_constraints(auto xs, int64_t i, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(al_head(xs)), al_sym("="))) {
    return xar_t15_scope_constraints(al_tail(xs), i, acc);
  } else {
    return xar_t15_scope_constraints(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      al_cons(al_cons(al_sym(al_cat("__xar_w", al_str(i))), al_head(xs)), acc)
    );
  }
}

/// Find a unique scope witness by checking every known tuple position against the constraint.
// local
[[nodiscard]] AlVal xar_t15_scope_match(auto xs, std::string key, auto tuple, auto st, auto hit) {
  if (!al_is_pair(xs)) {
    return hit;
  } else {
    const auto item = al_head(xs);
    const auto c = al_tail(item);
    if (al_equal(xar_t15_trait_key(al_head(c), st), key) &&
      al_truthy(xar_t15_match_list(al_tail(c), tuple, AlMap{}, AlMap{}, st))) {
      if (al_truthy(hit)) {
        return nullptr;
      } else {
        return xar_t15_scope_match(al_tail(xs), key, tuple, st, item);
      }
    } else {
      return xar_t15_scope_match(al_tail(xs), key, tuple, st, hit);
    }
  }
}

/// Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds.
// local
[[nodiscard]] AlVal xar_t15_impl_bound_info(auto cs, auto bs, auto st, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    const auto k = xar_t15_trait_key(al_head(c), st);
    const auto tuple = xar_map_list(
      al_tail(c),
      [=](auto x) -> AlVal {
        return xar_t15_subst(x, bs);
      }
    );
    const auto info = xar_t15_call_info(k, tuple, nullptr, st);
    if (al_truthy(info)) {
      return xar_t15_impl_bound_info(al_tail(cs), bs, st, al_cons(info, acc));
    } else {
      return xar_t15_witness_error(al_head(c), st);
    }
  }
}

/// Tell target emitters exactly which dictionary or specialization to name.
// local
[[nodiscard]] AlVal xar_t15_call_info(std::string key, auto tuple, auto ret, auto st) {
  const auto rg = al_get(st, "registry");
  const auto tf = al_get(rg, al_cat("trait/", key));
  const auto depth = al_map_get_or(st, "bound-depth", int64_t{0});
  const auto trait = [&]() -> AlVal {
    if (al_equal(al_get(st, "lang"), "cpp")) {
      return al_sym(key);
    } else if (al_is_pair(al_head(al_tail(tf)))) {
      return al_head(al_head(al_tail(tf)));
    } else {
      return al_head(al_tail(tf));
    }
  }();
  const auto scoped = xar_t15_scope_match(al_get(st, "dictionaries"), key, tuple, st, nullptr);
  const auto chosen = al_if(al_truthy(scoped), [&]() { return al_tail(al_tail(scoped)); }, [&]() { return tuple; });
  if (al_is_null(tf) || (depth >= int64_t{16})) {
    return nullptr;
  } else if (al_truthy(scoped) && al_truthy(al_head(scoped))) {
    return al_list(trait, chosen, chosen, nullptr, al_head(scoped), ret, nullptr);
  } else if (al_truthy(xar_all_p(
    chosen,
    [=](auto a) -> AlVal {
      return (!xar_t15_imprecise_p(a));
    }
  ))) {
    const auto hit = xar_t15_select_impl(xar_t15_known_impls(key, st), chosen, st, nullptr);
    if (al_truthy(hit)) {
      const auto f = al_head(hit);
      const auto bs = al_head(al_tail(hit));
      const auto ps = xar_impl_cons(f);
      const auto inst = xar_map_list(
        ps,
        [=](auto p) -> AlVal {
          return al_get(bs, xar_t15_bind_key(xar_t15_tp_sym(p)));
        }
      );
      const auto cs = xar_t15_shorthand_where(ps, nullptr);
      const auto sub = xar_t15_impl_bound_info(
        cs,
        bs,
        al_put(st, "bound-depth", al_fx_add(depth, int64_t{1})),
        nullptr
      );
      return al_list(trait, xar_t15_impl_types(f), chosen, inst, nullptr, ret, sub);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Preserve a literal keyword AST for record element selection.
// local
[[nodiscard]] AlVal xar_t15_quoted_key(auto x) {
  if (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("quote")) &&
    al_is_pair(al_tail(x)) &&
    xar_t15_keyword_p(al_head(al_tail(x)))) {
    return al_head(al_tail(x));
  } else {
    return nullptr;
  }
}

/// Supply every constructor argument's structural expected type where the syntax determines it.
// local
[[nodiscard]] AlVal xar_t15_ctor_want(std::string h, auto args, auto want, int64_t i) {
  const auto want_2 = al_if((al_truthy(xar_ty_opt_p(want)) && (!(al_equal(h, "?")))), [&]() { return al_head(al_tail(want)); }, [&]() { return want; });
  const auto wh = xar_t15_head(want_2);
  if (al_equal(h, "cons") && al_equal(wh, "pair")) {
    return al_nth(al_fx_add(i, int64_t{1}), want_2);
  } else if (al_equal(h, "cons") && al_equal(wh, "list")) {
    if (i == int64_t{0}) {
      return al_head(al_tail(want_2));
    } else {
      return want_2;
    }
  } else if ((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
    (al_equal(wh, "list") || al_equal(wh, "vec") || al_equal(wh, "pvec"))) {
    return al_head(al_tail(want_2));
  } else if ((al_equal(h, "vec") || al_equal(h, "values") || al_equal(h, "tuple")) &&
    (al_equal(wh, "tuple") || al_equal(wh, "values"))) {
    return al_nth(al_fx_add(i, int64_t{1}), want_2);
  } else if (al_equal(h, "map") && (al_mod(i, int64_t{2}) == int64_t{1}) && xar_t15_record_p(want_2)) {
    const auto k = xar_t15_quoted_key(al_nth(al_fx_sub(i, int64_t{1}), args));
    const auto f = al_if(al_truthy(k), [&]() { return xar_t15_record_field(xar_t15_record_info(want_2, nullptr, nullptr), k); }, [&]() { return nullptr; });
    if (al_truthy(f)) {
      return xar_t15_record_field_type(f);
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "map") && al_equal(wh, "map")) {
    return al_nth(al_fx_add(al_mod(i, int64_t{2}), int64_t{1}), want_2);
  } else if (al_equal(h, "?") && al_equal(wh, "?")) {
    return al_head(al_tail(want_2));
  } else {
    return nullptr;
  }
}

/// Erase a callee's unbound variables before exposing its parameter type to a nested call.
// local
[[nodiscard]] AlVal xar_t15_want_subst(auto ty, auto vars, auto bs) {
  if (al_is_sym(ty)) {
    const auto k = xar_t15_bind_key(ty);
    if (al_has(vars, k)) {
      if (al_is_map(bs)) {
        return al_get(bs, k);
      } else {
        return nullptr;
      }
    } else {
      return ty;
    }
  } else if (xar_t15_record_p(ty)) {
    return al_cons(al_head(ty), xar_t15_map_record_items(
      al_tail(ty),
      [=](auto x) -> AlVal {
        return xar_t15_want_subst(x, vars, bs);
      }
    ));
  } else if (al_is_pair(ty)) {
    return al_cons(al_head(ty), xar_map_list(
      al_tail(ty),
      [=](auto x) -> AlVal {
        return xar_t15_want_subst(x, vars, bs);
      }
    ));
  } else {
    return ty;
  }
}

/// Walk actual parameters once, checking each against the declared shape as information becomes available.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_walk_args(auto xs, auto fs, auto vars, auto bs, auto st, auto whole, auto want, int64_t i, auto ea, auto ta) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(ea), al_reverse(ta), bs);
  } else {
    const auto formal = al_if(al_is_pair(fs), [&]() { return al_head(fs); }, [&]() { return nullptr; });
    const auto raw_want = al_if(al_truthy(formal), [&]() { return xar_t15_want_subst(formal, vars, bs); }, [&]() { return xar_t15_ctor_want(xar_t15_head(whole), al_tail(whole), want, i); });
    const auto [e, ty] = xar_t15_expr(al_head(xs), raw_want, st);
    const auto bs1 = al_if(al_truthy(formal), [&]() { return xar_t15_match(formal, ty, vars, bs, st); }, [&]() { return bs; });
    const auto bs2 = al_if(al_is_map(bs1), [&]() { return bs1; }, [&]() { return bs; });
    return xar_t15_walk_args(
      al_tail(xs),
      al_if(al_is_pair(fs), [&]() { return al_tail(fs); }, [&]() { return nullptr; }),
      vars,
      bs2,
      st,
      whole,
      want,
      al_fx_add(i, int64_t{1}),
      al_cons(e, ea),
      al_cons(ty, ta)
    );
  }
}

/// Expose return-only errors at the renderer boundary instead of guessing from implementation count.
// local
[[nodiscard]] AlVal xar_t15_witness_error(auto method, auto st) {
  throw std::runtime_error(al_str(al_cat("render: return-only call to ", al_str(method), " needs an explicit witness in ", al_get(st, "lang"))));
}

/// Rewrite bare associated names in trait signatures into full projections before inference.
// local
[[nodiscard]] AlVal xar_t15_method_assocs(auto xs, auto tps, auto prefix, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto a = al_head(al_tail(al_head(xs)));
    const auto head = al_if(al_truthy(prefix), [&]() { return al_sym(al_cat(prefix, "/", al_str(a))); }, [&]() { return a; });
    return xar_t15_method_assocs(
      al_tail(xs),
      tps,
      prefix,
      al_put(acc, xar_t15_bind_key(a), al_cons(head, tps))
    );
  }
}

/// Resolve T15 methods using argument evidence, then return evidence, then scoped constraints.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_method(auto x, auto info, auto tf, auto want, auto st) {
  const auto key = al_head(info);
  const auto d = al_head(al_tail(info));
  const auto tps = xar_t15_trait_params(tf);
  const auto prefix = al_if(al_equal(al_get(st, "lang"), "cpp"), [&]() { return xar_key_mod(al_str(al_head(x))); }, [&]() { return nullptr; });
  const auto vars = xar_t15_binding_set(tps);
  const auto as = xar_t15_method_assocs(xar_t15_assocs(tf), tps, prefix, AlMap{});
  const auto r = xar_t15_subst(xar_t15_return(al_tail(al_tail(d))), as);
  const auto ps = xar_map_list(
    xar_t15_formal_types(al_head(al_tail(d))),
    [=](auto p) -> AlVal {
      return xar_t15_subst(p, as);
    }
  );
  const auto resolved_want = xar_t15_resolve_type(want, st, int64_t{0});
  const auto want_base = al_if(al_truthy(xar_ty_opt_p(resolved_want)), [&]() { return al_head(al_tail(resolved_want)); }, [&]() { return resolved_want; });
  const auto expected = al_if(((!al_truthy(xar_ty_opt_p(r))) && al_truthy(xar_ty_opt_p(resolved_want))), [&]() { return want_base; }, [&]() { return resolved_want; });
  const auto [es, _tys, bs0] = xar_t15_walk_args(
    al_tail(x),
    ps,
    vars,
    AlMap{},
    st,
    x,
    nullptr,
    int64_t{0},
    nullptr,
    nullptr
  );
  const auto bs = al_if((al_truthy(bs0) && al_truthy(expected)), [&]() { return xar_t15_match(r, expected, vars, bs0, st); }, [&]() { return bs0; });
  const auto tuple = [&]() -> AlVal {
    if (al_truthy(bs)) {
      return xar_map_list(
        tps,
        [=](auto p) -> AlVal {
          return al_get(bs, xar_t15_bind_key(p));
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto hit = al_if(al_truthy(bs), [&]() { return xar_t15_call_info(key, tuple, nullptr, st); }, [&]() { return nullptr; });
  if (al_truthy(hit)) {
    const auto chosen = al_nth(int64_t{2}, hit);
    const auto sub = xar_t15_zip_bindings(tps, chosen, AlMap{});
    const auto rr = xar_t15_resolve_type(xar_t15_subst(r, sub), st, int64_t{0});
    const auto meta = al_list(
      al_head(hit),
      al_head(al_tail(hit)),
      chosen,
      al_nth(int64_t{3}, hit),
      al_nth(int64_t{4}, hit),
      rr,
      al_nth(int64_t{6}, hit)
    );
    return std::make_tuple(al_cons(al_sym("__xar_t15_call"), al_cons(meta, al_cons(al_head(x), es))), rr);
  } else {
    return xar_t15_witness_error(al_head(x), st);
  }
}

/// Pair declaration-order parameters with their determined argument or return types.
// local
[[nodiscard]] AlVal xar_t15_zip_bindings(auto ps, auto ts, auto bs) {
  if (al_is_pair(ps) && al_is_pair(ts)) {
    return xar_t15_zip_bindings(
      al_tail(ps),
      al_tail(ts),
      al_put(bs, xar_t15_bind_key(al_head(ps)), al_head(ts))
    );
  } else {
    return bs;
  }
}

/// Determine every witness passed to a constrained generic without inventing a fallback.
// local
[[nodiscard]] AlVal xar_t15_generic_witnesses(auto cs, auto vars, auto bs, auto st, auto fn, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(al_head(cs)), al_sym("="))) {
    return xar_t15_generic_witnesses(al_tail(cs), vars, bs, st, fn, acc);
  } else {
    const auto c = al_head(cs);
    const auto key = xar_t15_trait_key(al_head(c), st);
    const auto tuple = xar_map_list(
      al_tail(c),
      [=](auto v) -> AlVal {
        return xar_t15_want_subst(v, vars, bs);
      }
    );
    const auto hit = xar_t15_call_info(key, tuple, nullptr, st);
    if (al_truthy(hit)) {
      return xar_t15_generic_witnesses(al_tail(cs), vars, bs, st, fn, al_cons(hit, acc));
    } else {
      return xar_t15_witness_error(fn, st);
    }
  }
}

/// Locate the owning trait key behind a local or qualified constraint head.
// local
[[nodiscard]] std::string xar_t15_trait_key(auto x, auto st) {
  return xar_t15_import_key(
    al_get(st, "registry"),
    "trait/",
    x,
    al_narrow<std::string>(al_get(st, "scope")),
    al_get(st, "imports")
  );
}

/// Classify backends which materialize runtime dictionary parameters on generic declarations.
// local
[[nodiscard]] bool xar_t15_dictionary_target_p(std::string lang) {
  return (!(al_truthy(xar_str_eq2(lang, "rust", "cpp"))));
}

/// Infer structural values and primitive operations not covered by the old local type inferencer.
// local
[[nodiscard]] AlVal xar_t15_application_result(auto x, auto tys, auto want, auto st) {
  const auto h = xar_t15_head(x);
  const auto cty = al_head(tys);
  const auto ch = xar_t15_head(cty);
  const auto ctype = xar_t15_resolve_type(cty, st, int64_t{0});
  if (al_equal(h, "cons")) {
    if (al_equal(xar_t15_head(want), "list")) {
      return want;
    } else if (al_truthy(al_head(tys)) && al_truthy(al_head(al_tail(tys)))) {
      return al_list(al_sym("pair"), al_head(tys), al_head(al_tail(tys)));
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "values")) {
    return al_cons(al_sym("values"), tys);
  } else if ((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
    al_truthy(al_head(tys)) &&
    al_truthy(xar_all_p(
      al_tail(tys),
      [=](auto ty) -> AlVal {
        return al_equal(ty, al_head(tys));
      }
    ))) {
    return al_list(al_sym(h), al_head(tys));
  } else if (al_equal(h, "car") && al_equal(ch, "pair")) {
    return al_head(al_tail(cty));
  } else if (al_equal(h, "cdr") && al_equal(ch, "pair")) {
    return al_nth(int64_t{2}, cty);
  } else if (al_equal(h, "has") || al_equal(h, "map-has") || al_equal(h, "mapp")) {
    return al_sym("bool");
  } else if (al_equal(h, "number-to-string") || al_equal(h, "str")) {
    return al_sym("str");
  } else if ((al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or")) &&
    xar_t15_record_p(ctype)) {
    const auto info = xar_t15_record_info(ctype, nullptr, nullptr);
    const auto k = xar_t15_quoted_key(al_nth(int64_t{2}, x));
    const auto f = al_if(al_truthy(k), [&]() { return xar_t15_record_field(info, k); }, [&]() { return nullptr; });
    if (al_truthy(f)) {
      const auto rt = xar_t15_record_field_type(f);
      const auto read = xar_str_eq2(h, "get", "map-get");
      const auto fallback = al_nth(int64_t{3}, x);
      const auto dt = al_nth(int64_t{2}, tys);
      if (xar_t15_record_optional_p(f) &&
        (!al_truthy(xar_ty_opt_p(rt))) &&
        (al_truthy(read) || al_truthy(xar_ty_nil_member_p(fallback)))) {
        return al_list(al_sym("?"), rt);
      } else if ((!al_truthy(read)) &&
        xar_t15_record_optional_p(f) &&
        al_truthy(dt) &&
        (!(al_equal(dt, rt)))) {
        return al_list(al_sym("or"), rt, dt);
      } else {
        return rt;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "map") && xar_t15_record_p(want)) {
    return want;
  } else {
    return xar_t15_infer(x, st);
  }
}

/// Materialize owned string literals before native deduction would infer a borrowed string type.
// local
[[nodiscard]] AlVal xar_t15_owned_args(auto es, auto formals, auto vars, auto bs, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto formal = al_if(al_is_pair(formals), [&]() { return al_head(formals); }, [&]() { return nullptr; });
    const auto ty = xar_t15_want_subst(formal, vars, bs);
    return xar_t15_owned_args(
      al_tail(es),
      al_if(al_is_pair(formals), [&]() { return al_tail(formals); }, [&]() { return nullptr; }),
      vars,
      bs,
      al_cons(al_if((al_is_str(e) && al_is_sym(ty) && al_equal(xar_t15_prim_key(ty), "str")), [&]() { return al_list(al_sym("str"), e); }, [&]() { return e; }), acc)
    );
  }
}

/// Keep an owned Rust value available when a later constructor argument also references it.
// local
[[nodiscard]] AlVal xar_t15_rust_clone_constructor(auto x, auto args, auto st) {
  const auto a = al_head(args);
  if (al_equal(al_get(st, "lang"), "rust") &&
    al_equal(xar_t15_head(x), "cons") &&
    al_is_sym(a) &&
    xar_t15_rust_needs_clone_p(a, al_head(al_tail(args)), st)) {
    return al_cons(al_sym("cons"), al_cons(al_list(al_sym("__xar_t15_clone"), a), al_tail(args)));
  } else {
    return al_cons(al_head(x), args);
  }
}

/// Clone only a generic receiver whose Rust where clause supplies Clone.
// local
[[nodiscard]] bool xar_t15_rust_needs_clone_p(auto x, auto later, auto st) {
  const auto ty = xar_infer_arg_ty(x, st);
  return (al_truthy(ty) &&
    al_is_pair(later) &&
    al_equal(xar_t15_head(later), "__xar_t15_call") &&
    al_truthy(al_member(x, al_tail(al_tail(al_tail(later))))) &&
    xar_t15_rust_type_bounded_p(ty, al_get(st, "where")));
}

/// Look for the receiver type in an explicit trait constraint rather than in an equality.
// local
[[nodiscard]] bool xar_t15_rust_type_bounded_p(auto ty, auto cs) {
  if (!al_is_pair(cs)) {
    return false;
  } else {
    return (((!(al_eq(al_head(al_head(cs)), al_sym("=")))) &&
        al_equal(ty, al_head(al_tail(al_head(cs))))) ||
      xar_t15_rust_type_bounded_p(ty, al_tail(cs)));
  }
}

/// Rewrite ordinary calls with instantiated argument expectations and optional witness arguments.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_call(auto x, auto sig, auto want, auto st) {
  const auto hdr = al_head(sig);
  const auto decl = al_nth(int64_t{2}, sig);
  const auto vars = xar_t15_binding_set(xar_t15_header_params(hdr));
  const auto needed = xar_t15_resolve_type(want, st, int64_t{0});
  const auto constraints = xar_t15_where(hdr);
  const auto bs0 = al_or(
    al_if((al_truthy(decl) && al_truthy(needed)), [&]() { return xar_t15_match(decl, needed, vars, AlMap{}, st); }, [&]() { return nullptr; }),
    [&]() -> AlVal {
      return AlMap{};
    }
  );
  const auto [es, tys, bs] = xar_t15_walk_args(
    al_tail(x),
    al_head(al_tail(sig)),
    vars,
    bs0,
    st,
    x,
    needed,
    int64_t{0},
    nullptr,
    nullptr
  );
  const auto native = al_and(
    constraints,
    [&]() -> AlVal {
      return xar_str_eq2(al_get(st, "lang"), "rust", "cpp");
    }
  );
  const auto es1 = [&]() -> AlVal {
    if (al_truthy(native)) {
      return xar_t15_owned_args(
        es,
        al_head(al_tail(sig)),
        vars,
        al_or(bs, [&]() -> AlVal { return bs0; }),
        nullptr
      );
    } else {
      return es;
    }
  }();
  const auto e = xar_t15_rust_clone_constructor(x, es1, st);
  const auto rt = [&]() -> AlVal {
    if (al_truthy(decl)) {
      return xar_t15_resolve_type(
        xar_t15_subst(decl, al_or(bs, [&]() -> AlVal { return bs0; })),
        st,
        int64_t{0}
      );
    } else {
      return xar_t15_application_result(e, tys, needed, st);
    }
  }();
  if (al_truthy(constraints) &&
    xar_t15_dictionary_target_p(al_narrow<std::string>(al_get(st, "lang")))) {
    const auto info = xar_t15_generic_witnesses(
      constraints,
      vars,
      al_or(bs, [&]() -> AlVal { return bs0; }),
      st,
      al_head(x),
      nullptr
    );
    return std::make_tuple(al_if(al_truthy(info), [&]() { return al_cons(al_sym("__xar_t15_generic"), al_cons(al_head(x), al_cons(info, es))); }, [&]() { return e; }), rt);
  } else {
    return std::make_tuple(e, rt);
  }
}

/// Rewrite a sequence with an expected type only at its tail position.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_body(auto xs, auto want, auto st, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else if (al_is_null(al_tail(xs))) {
    const auto [e, ty] = xar_t15_expr(al_head(xs), want, st);
    return std::make_tuple(al_reverse(al_cons(e, acc)), ty);
  } else {
    const auto [e, _ty] = xar_t15_expr(al_head(xs), nullptr, st);
    return xar_t15_walk_body(al_tail(xs), want, st, al_cons(e, acc));
  }
}

/// Record a new binder even when its annotation and inferred type are unknown.
// local
[[nodiscard]] AlVal xar_t15_var(auto st, auto name, auto ty) {
  const auto vt = al_map_get_or(st, "__cur_var_tys", AlMap{});
  return al_put(st, "__cur_var_tys", al_put(vt, xar_t15_bind_key(name), ty));
}

/// Type a parallel or sequential set of let initializers and preserve their original binder syntax.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_let(auto xs, auto outer, auto inner, auto star, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), inner);
  } else {
    const auto b = al_head(xs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xar_t15_walk_let(al_tail(xs), outer, inner, star, al_cons(b, acc));
    } else {
      const auto [nm, _ht, ty] = xar_split_let_lhs(al_head(b));
      const auto [e, inferred] = xar_t15_expr(
        al_head(al_tail(b)),
        ty,
        al_if(al_truthy(star), [&]() { return inner; }, [&]() { return outer; })
      );
      return xar_t15_walk_let(
        al_tail(xs),
        outer,
        xar_t15_var(inner, nm, al_or(ty, [&]() -> AlVal { return inferred; })),
        star,
        al_cons(al_list(al_head(b), e), acc)
      );
    }
  }
}

/// Project bind annotations onto the producer's result tuple without mistaking binders for expressions.
// local
[[nodiscard]] AlVal xar_t15_bind_vars(auto vs, auto tys, auto st) {
  if (!al_is_pair(vs)) {
    return st;
  } else {
    const auto [nm, _ht, ty] = xar_split_let_lhs(al_head(vs));
    return xar_t15_bind_vars(
      al_tail(vs),
      al_if(al_is_pair(tys), [&]() { return al_tail(tys); }, [&]() { return nullptr; }),
      xar_t15_var(st, nm, al_or(ty, [&]() -> AlVal { return al_head(tys); }))
    );
  }
}

/// Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders).
// local
[[nodiscard]] AlVal xar_t15_walk_clauses(auto xs, auto want, auto st, std::string mode, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(xs);
    if (!al_is_pair(c)) {
      return xar_t15_walk_clauses(al_tail(xs), want, st, mode, al_cons(c, acc));
    } else {
      const auto [hd, _ty] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_equal(mode, "cond")) {
          return xar_t15_expr(al_head(c), nullptr, st);
        } else {
          return std::make_tuple(al_head(c), nullptr);
        }
      }();
      const auto bst = al_if(al_equal(mode, "match"), [&]() { return xar_t15_match_pat_st(hd, st); }, [&]() { return st; });
      const auto [body, _rt] = xar_t15_walk_body(al_tail(c), want, bst, nullptr);
      return xar_t15_walk_clauses(al_tail(xs), want, st, mode, al_cons(al_cons(hd, body), acc));
    }
  }
}

/// Check lexical binding before using a global function or method with the same name.
// local
[[nodiscard]] bool xar_t15_shadowed_p(auto x, auto st) {
  return al_has(al_map_get_or(st, "__cur_var_tys", AlMap{}), xar_t15_bind_key(x));
}

/// Walk a typed lambda tail under its own parameters and return annotation.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_lambda(auto x, auto st) {
  const auto ps = al_head(al_tail(x));
  const auto rest = al_tail(al_tail(x));
  const auto r = xar_t15_return(rest);
  const auto bs = al_if(al_truthy(r), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto [es, rt] = xar_t15_walk_body(bs, r, xar_stbl_with_param_tys(st, ps), nullptr);
  return std::make_tuple(al_cons(al_head(x), al_cons(ps, al_if(al_truthy(r), [&]() { return al_cons(al_sym("->"), al_cons(r, es)); }, [&]() { return es; }))), al_list(al_sym("fn"), xar_t15_formal_types(ps), al_or(r, [&]() -> AlVal { return rt; })));
}

/// Carry constructor and lexical expected types without letting them leak to unrelated expressions.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_expr(auto x, auto want, auto st) {
  const auto h = xar_t15_head(x);
  if ((!al_is_pair(x)) || al_truthy(xar_str_eq2(h, "quote", "quasiquote"))) {
    return std::make_tuple(x, xar_t15_infer(x, st));
  } else if (!al_truthy(xar_proper_list_p(x))) {
    return std::make_tuple(x, nullptr);
  } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
    const auto [bs, inner] = xar_t15_walk_let(al_head(al_tail(x)), st, st, al_equal(h, "let*"), nullptr);
    const auto [es, ty] = xar_t15_walk_body(al_tail(al_tail(x)), want, inner, nullptr);
    return std::make_tuple(al_cons(al_head(x), al_cons(bs, es)), ty);
  } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
    const auto vs = al_head(al_tail(x));
    const auto ts = xar_map_list(
      vs,
      [=](auto v) -> AlVal {
        const auto [_n, _ht, ty] = xar_split_let_lhs(v);
        return ty;
      }
    );
    const auto wt = al_if((al_is_pair(ts) && al_is_null(al_tail(ts))), [&]() { return al_head(ts); }, [&]() { return al_cons(al_sym("values"), ts); });
    const auto [producer, pt] = xar_t15_expr(al_nth(int64_t{2}, x), wt, st);
    const auto inner = xar_t15_bind_vars(
      vs,
      al_if(al_equal(xar_t15_head(pt), "values"), [&]() { return al_tail(pt); }, [&]() { return al_list(pt); }),
      st
    );
    const auto [es, ty] = xar_t15_walk_body(al_tail(al_tail(al_tail(x))), want, inner, nullptr);
    return std::make_tuple(al_cons(al_head(x), al_cons(vs, al_cons(producer, es))), ty);
  } else if (al_truthy(xar_str_eq2(h, "lambda", "fn"))) {
    return xar_t15_lambda(x, st);
  } else if (al_equal(h, "progn")) {
    const auto [es, ty] = xar_t15_walk_body(al_tail(x), want, st, nullptr);
    return std::make_tuple(al_cons(al_head(x), es), ty);
  } else if (al_equal(h, "if")) {
    const auto [c, _ct] = xar_t15_expr(al_head(al_tail(x)), nullptr, st);
    const auto [es, ty] = xar_t15_walk_branches(al_tail(al_tail(x)), want, st, nullptr, nullptr);
    return std::make_tuple(al_cons(al_head(x), al_cons(c, es)), ty);
  } else if (al_equal(h, "cond")) {
    return std::make_tuple(al_cons(al_head(x), xar_t15_walk_clauses(al_tail(x), want, st, h, nullptr)), want);
  } else if (al_equal(h, "case") || al_equal(h, "match")) {
    const auto [e, _ty] = xar_t15_expr(al_head(al_tail(x)), nullptr, st);
    return std::make_tuple(al_cons(al_head(x), al_cons(e, xar_t15_walk_clauses(al_tail(al_tail(x)), want, st, h, nullptr))), want);
  } else if (al_truthy(xar_t18b_dyn_form_p(h))) {
    return xar_t18b_walk_t15_dyn(
      x,
      [=](auto e) -> AlVal {
        const auto [e2, _t] = xar_t15_expr(e, nullptr, st);
        return e2;
      }
    );
  } else {
    return xar_t15_ordinary_expr(x, want, st);
  }
}

/// Carry the same expected result into both branch values.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_walk_branches(auto xs, auto want, auto st, auto acc, auto ty) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), al_or(want, [&]() -> AlVal { return ty; }));
  } else {
    const auto [e, it] = xar_t15_expr(al_head(xs), want, st);
    return xar_t15_walk_branches(
      al_tail(xs),
      want,
      st,
      al_cons(e, acc),
      al_if((al_is_null(acc) || al_equal(ty, it)), [&]() { return it; }, [&]() { return nullptr; })
    );
  }
}

/// Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration.
// local
[[nodiscard]] AlVal xar_t15_ordinary_expr(auto x, auto want, auto st) {
  const auto rg = al_get(st, "registry");
  const auto scope = al_get(st, "scope");
  const auto fn = al_head(x);
  const auto free = (al_is_sym(fn) && (!(xar_t15_shadowed_p(fn, st))));
  const auto mi = al_if(al_truthy(free), [&]() { return xar_t15_find(rg, "method/", fn, scope, al_get(st, "imports")); }, [&]() { return nullptr; });
  const auto tf = al_if(al_truthy(mi), [&]() { return al_get(rg, al_cat("trait/", al_head(mi))); }, [&]() { return nullptr; });
  const auto fs = al_if(al_truthy(free), [&]() { return xar_t15_find(rg, "sig/", fn, scope, al_get(st, "imports")); }, [&]() { return nullptr; });
  if (al_truthy(mi) && xar_t15_trait_p(tf)) {
    return xar_t15_walk_method(x, mi, tf, want, st);
  } else {
    return xar_t15_walk_call(x, fs, want, st);
  }
}

/// Keep the legacy path unchanged unless this file actually contains T15 syntax.
// local
[[nodiscard]] bool xar_t15_active_p(auto todo) {
  if (!al_is_pair(todo)) {
    return false;
  } else {
    const auto x = al_head(todo);
    const auto h = xar_t15_head(x);
    if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
      return xar_t15_active_p(al_tail(todo));
    } else if (xar_t15_record_p(x) ||
      xar_t15_trait_p(x) ||
      (al_is_pair(x) &&
        xar_t15_def_head_p(al_head(x)) &&
        al_truthy(xar_t15_where(al_head(al_tail(x)))))) {
      return true;
    } else if (al_is_pair(x)) {
      return xar_t15_active_p(xar_push_list_rev(x, al_tail(todo)));
    } else {
      return xar_t15_active_p(al_tail(todo));
    }
  }
}

/// Apply a trait impl's bare associated-type aliases to annotated parameter types.
// local
[[nodiscard]] AlVal xar_t15_annotate_params(auto ps, auto aliases) {
  return xar_map_list(
    ps,
    [=](auto p) -> AlVal {
      if (al_is_pair(p) && al_is_pair(al_tail(p))) {
        return al_cons(al_head(p), al_cons(xar_t15_subst(al_head(al_tail(p)), aliases), al_tail(al_tail(p))));
      } else {
        return p;
      }
    }
  );
}

/// Index bare associated members within one impl without changing the declaration's bindings.
// local
[[nodiscard]] AlVal xar_t15_assoc_aliases(auto ds, auto out) {
  if (!al_is_pair(ds)) {
    return out;
  } else {
    const auto d = al_head(ds);
    return xar_t15_assoc_aliases(
      al_tail(ds),
      al_put(out, xar_t15_bind_key(al_head(al_tail(d))), al_nth(int64_t{2}, d))
    );
  }
}

/// Read explicit or shorthand constraints on a parameterized impl's own variables.
// local
[[nodiscard]] AlVal xar_t15_shorthand_where(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xar_t15_shorthand_where(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p)) {
          return xar_rev_append(
            xar_map_list(
              al_tail(p),
              [=](auto tr) -> AlVal {
                return al_list(tr, al_head(p));
              }
            ),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect concrete self and supertrait tuples available inside an impl/default copy.
// local
[[nodiscard]] AlVal xar_t15_impl_scope(auto f, auto tf) {
  if (!xar_t15_trait_p(tf)) {
    return nullptr;
  } else {
    const auto ps = xar_t15_trait_params(tf);
    const auto ts = xar_t15_impl_types(f);
    const auto bs = xar_t15_zip_bindings(ps, ts, AlMap{});
    const auto sup = xar_trait_supers(tf);
    return al_cons(al_cons(nullptr, al_cons(xar_t15_impl_trait(f), ts)), xar_map_list(
      sup,
      [=](auto s) -> AlVal {
        return al_cons(nullptr, xar_t15_subst(s, bs));
      }
    ));
  }
}

/// Rewrite definition tails with typed parameters, declared constraints and the annotated result.
// local
[[nodiscard]] AlVal xar_t15_walk_def(auto f, auto st, auto aliases, auto extra) {
  const auto hdr = al_head(al_tail(f));
  const auto ps = xar_t15_annotate_params(al_nth(int64_t{2}, f), aliases);
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto rt = xar_t15_return(rest);
  const auto r = xar_t15_subst(rt, aliases);
  const auto raw_cs = xar_t15_where(hdr);
  const auto cs = xar_append_fast(raw_cs, extra);
  const auto local = xar_stbl_with_param_tys(
    al_put(al_put(st, "where", cs), "dictionaries", xar_append_fast(
      xar_t15_scope_constraints(raw_cs, int64_t{0}, nullptr),
      al_get(st, "impl-scope")
    )),
    ps
  );
  const auto r2 = xar_t15_resolve_type(r, local, int64_t{0});
  const auto xs = al_if(al_truthy(rt), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto hd = xar_t15_erase_row_header(hdr, al_cons(r, xar_t15_formal_types(ps)));
  const auto [es, _tr] = xar_t15_walk_body(xs, r2, local, nullptr);
  return al_cons(al_head(f), al_cons(hd, al_cons(ps, al_if(al_truthy(rt), [&]() { return al_cons(al_sym("->"), al_cons(r, es)); }, [&]() { return es; }))));
}

/// Specialize omitted default definitions against the concrete impl tuple before resolving their calls.
// local
[[nodiscard]] AlVal xar_t15_fill_defaults(auto f, auto tf) {
  const auto ms = xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return al_string_downcase(xar_impl_member_name(d));
    }
  );
  const auto sub = xar_t15_zip_bindings(xar_t15_trait_params(tf), xar_t15_impl_types(f), AlMap{});
  const auto ds = xar_filter(
    xar_trait_defaults(tf),
    [=](auto d) -> AlVal {
      return (!(al_truthy(xar_str_in_list_p(xar_t15_bind_key(al_head(al_tail(d))), ms))));
    }
  );
  return xar_append_fast(
    f,
    xar_map_list(
      ds,
      [=](auto d) -> AlVal {
        return xar_t15_subst_default(d, sub);
      }
    )
  );
}

/// Bind type positions in a copied default without replacing unrelated variable references.
// local
[[nodiscard]] AlVal xar_t15_subst_default(auto d, auto sub) {
  const auto ps = xar_t15_annotate_params(al_nth(int64_t{2}, d), sub);
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto r = xar_t15_return(rest);
  return al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(ps, al_if(al_truthy(r), [&]() { return al_cons(al_sym("->"), al_cons(xar_t15_subst(r, sub), al_tail(al_tail(rest)))); }, [&]() { return rest; }))));
}

/// Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render.
// local
[[nodiscard]] AlVal xar_t15_walk_impl(auto f, auto st) {
  const auto key = xar_t15_trait_key(xar_t15_impl_trait(f), st);
  const auto tf = al_get(al_get(st, "registry"), al_cat("trait/", key));
  const auto full = al_if(xar_t15_trait_p(tf), [&]() { return xar_t15_fill_defaults(f, tf); }, [&]() { return f; });
  const auto aliases = xar_t15_assoc_aliases(xar_t15_assocs(f), AlMap{});
  const auto extra = xar_t15_shorthand_where(xar_impl_cons(f), nullptr);
  const auto inner = al_put(st, "impl-scope", xar_t15_impl_scope(f, tf));
  return al_cons(al_head(full), al_cons(al_head(al_tail(full)), xar_map_list(
    al_tail(al_tail(full)),
    [=](auto d) -> AlVal {
      if (al_is_pair(d) && xar_t15_def_head_p(al_head(d)) && al_is_pair(al_tail(al_tail(d)))) {
        return xar_t15_walk_def(d, inner, aliases, extra);
      } else {
        return d;
      }
    }
  )));
}

/// Erase row binders on data/type declaration headers while keeping full record shape annotations.
// local
[[nodiscard]] AlVal xar_t15_walk_type_decl(auto f) {
  return al_cons(al_head(f), al_cons(xar_t15_erase_row_header(al_head(al_tail(f)), al_tail(al_tail(f))), al_tail(al_tail(f))));
}

/// Rewrite one top-level form without mixing a module's imports into its parent scope.
// local
[[nodiscard]] AlVal xar_t15_walk_form(auto f, auto st) {
  const auto h = xar_t15_head(f);
  if (al_equal(h, "module") && al_is_sym(al_head(al_tail(f)))) {
    const auto scope = xar_t15_key(al_narrow<std::string>(al_get(st, "scope")), al_head(al_tail(f)));
    const auto inner = al_put(al_put(st, "scope", scope), "imports", xar_mod_ctx_empty(scope));
    return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_t15_walk_forms(al_tail(al_tail(f)), inner, nullptr)));
  } else if (al_is_pair(f) &&
    xar_t15_def_head_p(al_head(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
    return xar_t15_walk_def(f, st, AlMap{}, nullptr);
  } else if (al_truthy(xar_impl_form_p(f))) {
    return xar_t15_walk_impl(f, st);
  } else if (al_truthy(xar_str_eq2(h, "struct", "defstruct")) ||
    al_truthy(xar_str_eq2(h, "data", "deftype")) ||
    al_equal(h, "type")) {
    return xar_t15_walk_type_decl(f);
  } else if (al_truthy(xar_trait_form_p(f)) ||
    al_equal(h, "export") ||
    al_equal(h, "newtype") ||
    al_equal(h, "defmacro") ||
    al_truthy(xar_str_eq2(h, "defextern", "defvar"))) {
    return f;
  } else {
    const auto [e, _ty] = xar_t15_expr(f, nullptr, st);
    return e;
  }
}

/// Thread source-order imports while retaining declaration and docblock positions.
// local
[[nodiscard]] AlVal xar_t15_walk_forms(auto forms, auto st, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_equal(xar_t15_head(f), "import")) {
      return xar_t15_walk_forms(
        al_tail(forms),
        al_put(st, "imports", xar_mod_ctx_apply_import(al_get(st, "imports"), f, al_get(st, "renderer-stbl"))),
        al_cons(f, acc)
      );
    } else {
      return xar_t15_walk_forms(al_tail(forms), st, al_cons(xar_t15_walk_form(f, st), acc));
    }
  }
}

/// Compute language-sensitive signatures for native impls that lack explicit witness namespaces.
// local
[[nodiscard]] std::string xar_t15_erased_type(auto ty, auto vars, auto st) {
  const auto resolved = xar_t15_resolve_type(ty, st, int64_t{0});
  const auto lang = al_get(st, "lang");
  const auto r = xar_t15_type_in(
    resolved,
    lang,
    AlMap{},
    nullptr,
    xar_stbl_with_tpset(AlMap{}, vars),
    vars
  );
  return xar_strip_blk_cmts(r);
}

/// Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions.
// local
[[nodiscard]] std::string xar_t15_erased_impl_key(auto rec, std::string owner, auto st) {
  const auto f = xar_impl_rec_form(rec);
  const auto lang = al_get(st, "lang");
  const auto ts = xar_t15_impl_types(f);
  const auto stem = xar_t15_witness_raw(owner, ts);
  if (al_equal(lang, "cpp")) {
    return xar_cpp_erased_t15_impl_key(rec, owner, st);
  } else if (al_equal(lang, "rust")) {
    const auto vars = xar_t15_binding_set(xar_impl_cons(f));
    return al_cat(owner, "/", al_string_join(xar_map_list(
      ts,
      [=](auto ty) -> AlVal {
        return xar_t15_erased_type(ty, vars, st);
      }
    ), ","));
  } else if (al_equal(lang, "go") || al_equal(lang, "kotlin")) {
    return xar_name_norm(stem);
  } else {
    return al_string_downcase(stem);
  }
}

/// Describe both source tuples when a target declaration would overwrite or duplicate another.
// local
[[nodiscard]] AlVal xar_t15_erasure_error(auto f, auto other, [[maybe_unused]] std::string owner, auto st) {
  throw std::runtime_error(al_str(al_cat("render: impls ", al_str(xar_t15_impl_trait(other)), " ", al_format_sexp(xar_t15_impl_types(other)), " and ", al_str(xar_t15_impl_trait(f)), " ", al_format_sexp(xar_t15_impl_types(f)), " collide after erasure in ", al_get(st, "lang"))));
}

/// Reject helper-name collisions before Python or Erlang can bind two methods to the same body.
// local
[[nodiscard]] AlVal xar_t15_check_method_names(auto ds, auto f, std::string owner, auto st, auto seen) {
  const auto lang = al_get(st, "lang");
  if (al_is_pair(ds) && al_equal(lang, "py")) {
    const auto raw = xar_impl_member_name(al_head(ds));
    const auto n = xar_sanitize_ident_base(raw, "py", AlMap{});
    const auto previous = al_get(seen, n);
    if (al_truthy(previous)) {
      throw std::runtime_error(al_str(al_cat("render: impls ", owner, " ", al_format_sexp(xar_t15_impl_types(f)), ": helpers ", previous, " and ", raw, " collide after erasure in ", lang)));
    } else {
      return xar_t15_check_method_names(al_tail(ds), f, owner, st, al_put(seen, n, raw));
    }
  } else {
    return seen;
  }
}

/// Reject duplicate erased declarations before emitting code that cannot be compiled.
// local
[[nodiscard]] AlVal xar_t15_check_impls(auto fs, std::string owner, auto st, auto seen) {
  if (!al_is_pair(fs)) {
    return seen;
  } else {
    const auto f = xar_impl_rec_form(al_head(fs));
    const auto k = xar_t15_erased_impl_key(al_head(fs), owner, st);
    const auto old = al_get(seen, k);
    if (al_truthy(old)) {
      return xar_t15_erasure_error(f, old, owner, st);
    } else {
      const auto checked = xar_t15_check_method_names(xar_impl_members(f), f, owner, st, AlMap{});
      const auto next = al_if(al_truthy(checked), [&]() { return al_put(seen, k, f); }, [&]() { return seen; });
      return xar_t15_check_impls(
        al_tail(fs),
        owner,
        st,
        al_if(al_equal(al_get(st, "lang"), "cpp"), [&]() { return xar_cpp_check_t15_labels(f, owner, st, next); }, [&]() { return next; })
      );
    }
  }
}

/// Check T15 impl declarations by canonical owner while preserving legacy unary behavior.
// local
[[nodiscard]] AlVal xar_t15_check_erasure(auto ks, auto st, auto seen) {
  if (!al_is_pair(ks)) {
    return seen;
  } else {
    const auto k = al_head(ks);
    const auto rg = al_get(st, "registry");
    if (al_string_eq_at(k, int64_t{0}, "trait/")) {
      const auto owner = al_sub(k, int64_t{6}, al_len(k));
      const auto tf = al_get(rg, k);
      const auto fs = xar_trait_impl_recs(owner, al_get(st, "renderer-stbl"));
      const auto owner_st = al_put(st, "scope", al_or(xar_key_mod(owner), [&]() -> AlVal { return ""; }));
      return xar_t15_check_erasure(
        al_tail(ks),
        st,
        al_if(xar_t15_trait_p(tf), [&]() { return xar_t15_check_impls(fs, owner, owner_st, seen); }, [&]() { return seen; })
      );
    } else {
      return xar_t15_check_erasure(al_tail(ks), st, seen);
    }
  }
}

/// Resolve T15-only calls before language output; compact is intentionally not lowered.
[[nodiscard]] AlVal xar_t15_prepare(auto forms, std::string lang) {
  if (al_equal(lang, "compact") || (!xar_t15_active_p(forms))) {
    return forms;
  } else {
    const auto rg = xar_t15_index(forms, "", AlMap{});
    const auto stbl = al_at_c<7>(xar_prescan_with_cases(forms, AlMap{}));
    const auto st = al_put(al_put(al_put(al_put(al_put(AlMap{}, "scope", ""), "registry", rg), "lang", lang), "renderer-stbl", stbl), "imports", xar_mod_ctx_empty(nullptr));
    const auto checked = xar_t15_check_erasure(al_map_keys(rg), st, AlMap{});
    if (al_truthy(checked)) {
      return xar_t15_walk_forms(forms, st, nullptr);
    } else {
      return forms;
    }
  }
}

/// Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map.
[[nodiscard]] AlVal xar_t15_nat_eq_map(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else if (al_is_pair(al_head(cs)) &&
    al_eq(al_head(al_head(cs)), al_sym("=")) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_is_pair(al_tail(al_tail(al_head(cs)))) &&
    al_is_pair(al_head(al_tail(al_head(cs))))) {
    return xar_t15_nat_eq_map(
      al_tail(cs),
      al_put(acc, xar_t15_projection_param(al_head(al_tail(al_head(cs)))), al_nth(int64_t{2}, al_head(cs)))
    );
  } else {
    return xar_t15_nat_eq_map(al_tail(cs), acc);
  }
}

/// Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints.
[[nodiscard]] AlVal xar_t15_nat_non_eq_where(auto cs) {
  return xar_filter(
    cs,
    [=](auto c) -> AlVal {
      return (al_is_pair(c) && (!(al_eq(al_head(c), al_sym("=")))));
    }
  );
}

/// Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent.
[[nodiscard]] AlVal xar_t15_nat_trait_form(auto trait_sym, auto env, auto stbl) {
  if (al_is_null(stbl) || al_is_null(trait_sym)) {
    return nullptr;
  } else {
    const auto tkey = xar_resolve_trait_key_env(al_str(trait_sym), env, stbl);
    return xar_trait_form_of(tkey, stbl);
  }
}

/// Return the raw associated-type name symbols declared in a trait or impl form in source order.
[[nodiscard]] AlVal xar_t15_nat_trait_assoc_names(auto tf) {
  if (al_is_null(tf)) {
    return nullptr;
  } else {
    return xar_map_list(
      xar_t15_assocs(tf),
      [=](auto a) -> AlVal {
        return al_head(al_tail(a));
      }
    );
  }
}

/// Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound.
[[nodiscard]] AlVal xar_t15_nat_impl_assoc_binding(auto impl_form, auto assoc_raw) {
  const auto want = al_string_downcase(al_str(assoc_raw));
  return xar_t15_nat_find_assoc_loop(xar_t15_assocs(impl_form), want);
}

/// Tail-recursive search over raw `(:type Name T)` impl entries.
// local
[[nodiscard]] AlVal xar_t15_nat_find_assoc_loop(auto as, std::string want) {
  if (!al_is_pair(as)) {
    return nullptr;
  } else if (al_is_pair(al_head(as)) &&
    al_is_pair(al_tail(al_head(as))) &&
    al_is_pair(al_tail(al_tail(al_head(as)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(as))))), want)) {
    return al_nth(int64_t{2}, al_head(as));
  } else {
    return xar_t15_nat_find_assoc_loop(al_tail(as), want);
  }
}

/// Extract lowercased generic variable names declared on a parameterized impl in declaration order.
[[nodiscard]] AlVal xar_t15_nat_impl_cons_vars(auto f) {
  return xar_map_list(
    xar_impl_cons(f),
    [=](auto c) -> AlVal {
      return al_string_downcase(al_str(al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return c; })));
    }
  );
}

/// Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header.
[[nodiscard]] AlVal xar_t15_nat_impl_cons_where(auto f) {
  return xar_t15_nat_cons_where_loop(xar_impl_cons(f), nullptr);
}

/// Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`.
// local
[[nodiscard]] AlVal xar_t15_nat_cons_where_loop(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    return xar_t15_nat_cons_where_loop(
      al_tail(cs),
      [&]() -> AlVal {
        if (al_is_pair(c) && al_is_pair(al_tail(c))) {
          return xar_rev_append(
            xar_map_list(
              al_tail(c),
              [=](auto tr) -> AlVal {
                return al_list(tr, al_head(c));
              }
            ),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Label one impl target position by its head identifier for witness and Erlang helper naming.
[[nodiscard]] std::string xar_t15_nat_pattern_label(auto ty) {
  return xar_label_ident(al_string_downcase(al_str(al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; }))));
}

/// Pair lowercased variable names with replacement type ASTs into a substitution map.
[[nodiscard]] AlVal xar_t15_nat_zip_subst(auto vars, auto vals, auto acc) {
  if (al_is_pair(vars) && al_is_pair(vals)) {
    return xar_t15_nat_zip_subst(
      al_tail(vars),
      al_tail(vals),
      al_put(acc, al_string_downcase(al_str(al_head(vars))), al_head(vals))
    );
  } else {
    return acc;
  }
}

/// Substitute lowercased type variable symbols throughout a raw Alien type expression.
[[nodiscard]] AlVal xar_t15_nat_subst_ty(auto ty, auto bs) {
  if (al_is_null(bs)) {
    return ty;
  } else if (al_is_sym(ty)) {
    return al_map_get_or(bs, al_string_downcase(al_str(ty)), ty);
  } else if (al_is_pair(ty)) {
    return al_cons(al_if(al_is_sym(al_head(ty)), [&]() { return al_head(ty); }, [&]() { return xar_t15_nat_subst_ty(al_head(ty), bs); }), xar_map_list(
      al_tail(ty),
      [=](auto x) -> AlVal {
        return xar_t15_nat_subst_ty(x, bs);
      }
    ));
  } else {
    return ty;
  }
}

/// Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally.
[[nodiscard]] AlVal xar_t15_nat_find_impl_for(auto trait, auto patterns, auto env, auto stbl) {
  if (al_is_null(stbl) || al_is_null(trait)) {
    return nullptr;
  } else {
    const auto tkey = xar_resolve_trait_key_env(al_str(trait), env, stbl);
    const auto want = al_string_downcase(xar_t15_witness_raw(trait, patterns));
    return xar_t15_nat_find_impl_loop(xar_trait_impls(tkey, stbl), trait, want);
  }
}

/// Tail-recursive search over a trait's impl forms by canonical witness stem.
// local
[[nodiscard]] AlVal xar_t15_nat_find_impl_loop(auto impls, auto trait, std::string want) {
  if (!al_is_pair(impls)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(xar_t15_witness_raw(trait, xar_t15_impl_types(al_head(impls)))), want)) {
    return al_head(impls);
  } else {
    return xar_t15_nat_find_impl_loop(al_tail(impls), trait, want);
  }
}

/// Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`.
[[nodiscard]] AlVal xar_t15_nat_quoted_kw(auto x) {
  if (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("quote")) &&
    al_is_pair(al_tail(x)) &&
    al_is_sym(al_head(al_tail(x))) &&
    (al_len(al_str(al_head(al_tail(x)))) > int64_t{1}) &&
    (al_at_c<0>(al_str(al_head(al_tail(x)))) == int64_t{58})) {
    return al_head(al_tail(x));
  } else {
    return nullptr;
  }
}

/// Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`).
[[nodiscard]] std::string xar_t15_go_method_name(std::string mraw, auto kw) {
  return xar_go_field_name(mraw, kw);
}

/// Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`).
// local
[[nodiscard]] std::string xar_t15_go_camel_loop(std::string s, int64_t i, int64_t n, bool cap_next, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{95}) || (cc == int64_t{45})) {
      return xar_t15_go_camel_loop(s, al_fx_add(i, int64_t{1}), n, (!al_is_null(acc)), acc);
    } else if (al_is_null(acc)) {
      const auto ch = al_if(((cc >= int64_t{65}) && (cc <= int64_t{90})), [&]() { return al_bytes_byte(al_fx_add(cc, int64_t{32})); }, [&]() { return al_bytes_byte(cc); });
      return xar_t15_go_camel_loop(s, al_fx_add(i, int64_t{1}), n, false, al_cons(ch, acc));
    } else if (cap_next && (cc >= int64_t{97}) && (cc <= int64_t{122})) {
      return xar_t15_go_camel_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        false,
        al_cons(xar_cap_cc(cc), acc)
      );
    } else {
      return xar_t15_go_camel_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        false,
        al_cons(al_bytes_byte(cc), acc)
      );
    }
  }
}

/// Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`).
[[nodiscard]] std::string xar_t15_go_witness_name(auto trait, auto patterns, auto kw, auto stbl) {
  const auto raw = xar_t15_witness_raw(trait, patterns);
  const auto cam = xar_t15_go_camel_loop(raw, int64_t{0}, al_len(raw), false, nullptr);
  return xar_t11_fresh(xar_go_fix_head(cam, kw), stbl);
}

/// Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`.
[[nodiscard]] std::string xar_t15_go_proj_type(auto ty, auto kw, auto env, auto stbl, auto tpset) {
  const auto bound = al_if(al_is_null(tpset), [&]() { return nullptr; }, [&]() { return al_get(tpset, al_string_downcase(al_str(al_head(ty)))); });
  const auto pname = xar_t15_projection_param(ty);
  const auto eqm = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__t15_go_eqs"); });
  const auto rhs = al_if(al_is_null(eqm), [&]() { return nullptr; }, [&]() { return al_get(eqm, pname); });
  if (!al_is_null(bound)) {
    return bound;
  } else if (!al_is_null(rhs)) {
    return xar_go_render_type_tp(rhs, kw, env, stbl, tpset);
  } else {
    return pname;
  }
}

/// Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound.
[[nodiscard]] std::string xar_t15_go_constraint_type(auto c, auto kw, auto env, auto stbl, auto tpset) {
  const auto tr = al_head(c);
  const auto cargs = al_tail(c);
  const auto tname = xar_go_trait_name_in(al_str(tr), env, stbl, kw);
  const auto rargs = xar_strip_blk_cmts_list(
    xar_go_render_type_list(cargs, kw, env, stbl, tpset, nullptr),
    nullptr
  );
  const auto tf = xar_t15_nat_trait_form(tr, env, stbl);
  const auto assocs = xar_t15_nat_trait_assoc_names(tf);
  const auto aparms = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      return xar_t15_go_proj_type(al_cons(a, cargs), kw, env, stbl, tpset);
    }
  );
  const auto all = xar_append_fast(rargs, aparms);
  if (al_is_null(all)) {
    return tname;
  } else {
    return al_cat(tname, "[", al_string_join(all, ", "), "]");
  }
}

/// Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`.
[[nodiscard]] AlVal xar_t15_go_extra_proj_params(auto cs, auto env, auto stbl, auto eqm, auto seen, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    const auto tf = al_if((al_is_pair(c) && (!(al_eq(al_head(c), al_sym("="))))), [&]() { return xar_t15_nat_trait_form(al_head(c), env, stbl); }, [&]() { return nullptr; });
    const auto assocs = xar_t15_nat_trait_assoc_names(tf);
    const auto [seen2, acc2] = xar_t15_go_add_proj_params(assocs, al_tail(c), eqm, seen, acc);
    return xar_t15_go_extra_proj_params(al_tail(cs), env, stbl, eqm, seen2, acc2);
  }
}

/// Append unseen, non-equated projection parameter names for one trait constraint.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_go_add_proj_params(auto assocs, auto cargs, auto eqm, auto seen, auto acc) {
  if (!al_is_pair(assocs)) {
    return std::make_tuple(seen, acc);
  } else {
    const auto pn = xar_t15_projection_param(al_cons(al_head(assocs), cargs));
    if (al_has(eqm, pn) || al_has(seen, pn)) {
      return xar_t15_go_add_proj_params(al_tail(assocs), cargs, eqm, seen, acc);
    } else {
      return xar_t15_go_add_proj_params(
        al_tail(assocs),
        cargs,
        eqm,
        al_put(seen, pn, true),
        al_cons(pn, acc)
      );
    }
  }
}

/// Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_go_dict_params(auto cs, auto kw, auto env, auto stbl, auto tpset, int64_t idx, auto acc_n, auto acc_t) {
  if (!al_is_pair(cs)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t));
  } else {
    const auto c = al_head(cs);
    const auto nm = al_cat("__xar_w", al_str(idx));
    const auto ty = xar_t15_go_constraint_type(c, kw, env, stbl, tpset);
    return xar_t15_go_dict_params(
      al_tail(cs),
      kw,
      env,
      stbl,
      tpset,
      al_fx_add(idx, int64_t{1}),
      al_cons(nm, acc_n),
      al_cons(ty, acc_t)
    );
  }
}

/// Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_t15_go_defun_where(auto hdr, auto tvars, auto tpset, auto env, auto stbl) {
  const auto cs = xar_t15_where(hdr);
  if (al_is_null(cs)) {
    return std::make_tuple(tvars, nullptr, nullptr, stbl);
  } else {
    const auto kw = xar_env_kw(env);
    const auto eqm = xar_t15_nat_eq_map(cs, AlMap{});
    const auto stbl1 = al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__t15_go_eqs", eqm);
    const auto extras = xar_t15_go_extra_proj_params(cs, env, stbl1, eqm, AlMap{}, nullptr);
    const auto all_tvars = xar_append_fast(tvars, extras);
    const auto tcs = xar_t15_nat_non_eq_where(cs);
    const auto [dnames, dtypes] = xar_t15_go_dict_params(tcs, kw, env, stbl1, tpset, int64_t{0}, nullptr, nullptr);
    return std::make_tuple(all_tvars, dnames, dtypes, stbl1);
  }
}

/// Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets.
[[nodiscard]] AlVal xar_t15_go_bind_dicts_env(auto dnames, auto env) {
  if (!al_is_pair(dnames)) {
    return env;
  } else {
    const auto dn = al_head(dnames);
    const auto nrm = al_put(xar_env_rmap(env), dn, dn);
    const auto nused = al_put(xar_env_used(env), dn, true);
    const auto env2 = std::vector<AlVal>{
      nrm,
      nused,
      xar_env_kw(env),
      xar_env_curmod(env),
      xar_env_aliases(env),
      xar_env_unqual(env),
    };
    return xar_t15_go_bind_dicts_env(al_tail(dnames), env2);
  }
}

/// Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods.
// local
[[nodiscard]] AlVal xar_t15_go_bind_self_dicts(auto dnames, auto env) {
  if (!al_is_pair(dnames)) {
    return env;
  } else {
    const auto dn = al_head(dnames);
    const auto nrm = al_put(xar_env_rmap(env), dn, al_cat("__xar_self.", dn));
    const auto env2 = std::vector<AlVal>{
      nrm,
      xar_env_used(env),
      xar_env_kw(env),
      xar_env_curmod(env),
      xar_env_aliases(env),
      xar_env_unqual(env),
    };
    return xar_t15_go_bind_self_dicts(al_tail(dnames), env2);
  }
}

/// Emit PascalCase method signatures for a Go Wave-T15 trait interface.
// local
[[nodiscard]] std::string xar_t15_go_trait_methods(auto ms, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    return xar_t15_go_trait_methods(
      al_tail(ms),
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("\t", xar_t15_go_method_name(mraw, kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "any"; }), "\n"), acc)
    );
  }
}

/// Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects.
// local
[[nodiscard]] std::string xar_t15_go_trait_supers(auto supers, auto env, auto stbl, auto kw, auto tpset, auto seen_ms, auto acc) {
  if (!al_is_pair(supers)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto sup = al_head(supers);
    const auto stype = xar_t15_go_constraint_type(sup, kw, env, stbl, tpset);
    const auto stf = xar_t15_nat_trait_form(al_head(sup), env, stbl);
    const auto mlows = [&]() -> AlVal {
      if (al_is_null(stf)) {
        return nullptr;
      } else {
        return xar_map_list(
          xar_trait_methods(stf),
          [=](auto m) -> AlVal {
            return al_string_downcase(al_str(al_head(m)));
          }
        );
      }
    }();
    const auto clash = xar_t15_go_any_seen_p(mlows, seen_ms);
    const auto seen2 = al_if(al_truthy(clash), [&]() { return seen_ms; }, [&]() { return xar_t15_go_add_seen(mlows, seen_ms); });
    const auto line = al_if(al_truthy(clash), [&]() { return al_cat("\t// super: ", stype, "\n"); }, [&]() { return al_cat("\t", stype, "\n"); });
    return xar_t15_go_trait_supers(
      al_tail(supers),
      env,
      stbl,
      kw,
      tpset,
      seen2,
      al_cons(line, acc)
    );
  }
}

/// Check whether any method name in `ms` is already present in `seen`.
// local
[[nodiscard]] bool xar_t15_go_any_seen_p(auto ms, auto seen) {
  if (!al_is_pair(ms)) {
    return false;
  } else if (al_has(seen, al_head(ms))) {
    return true;
  } else {
    return xar_t15_go_any_seen_p(al_tail(ms), seen);
  }
}

/// Record a list of lowercased method names into `seen`.
// local
[[nodiscard]] AlVal xar_t15_go_add_seen(auto ms, auto seen) {
  if (!al_is_pair(ms)) {
    return seen;
  } else {
    return xar_t15_go_add_seen(al_tail(ms), al_put(seen, al_head(ms), true));
  }
}

/// Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface.
[[nodiscard]] std::string xar_t15_go_render_trait(auto f, auto env, auto stbl) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
  const auto tps = xar_map_list(
    xar_t15_trait_params(f),
    [=](auto p) -> AlVal {
      return al_string_downcase(al_str(p));
    }
  );
  const auto as = xar_map_list(
    xar_t15_nat_trait_assoc_names(f),
    [=](auto a) -> AlVal {
      return al_string_downcase(al_str(a));
    }
  );
  const auto all_raw = xar_append_fast(tps, as);
  const auto [tvars, tpset] = xar_disambig_tparams(all_raw, kw, true);
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto sups = xar_t15_go_trait_supers(xar_trait_supers(f), env, stbl_tp, kw, tpset, AlMap{}, nullptr);
  const auto body = xar_t15_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, nullptr);
  return al_cat("// Alien trait ", tname, xar_go_fmt_tparams_use(tvars), "\n", "type ", tname, tdecl, " interface {\n", sups, body, "}\n\n");
}

/// Render one T15 impl member directly as a Go method on the witness struct receiver.
// local
[[nodiscard]] std::string xar_t15_go_render_impl_method(auto d, std::string recv, auto dnames, auto env0, auto stbl) {
  const auto kw = xar_env_kw(env0);
  const auto mname = xar_t15_go_method_name(xar_impl_member_name(d), kw);
  const auto params = al_head(al_tail(al_tail(d)));
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto tpset = xar_eff_tpset(nullptr, stbl);
  const auto [has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, nullptr);
  const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto [pnames, ptypes, has_rest, param_reqs, _uniq, env1_raw] = xar_go_bind_params(params, nullptr, env0, stbl);
  const auto env1 = xar_t15_go_bind_self_dicts(dnames, env1_raw);
  const auto stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl);
  const auto stbl_fn = xar_t15_go_record_param_atys(pnames, params, stbl_fn0);
  const auto reqs = xar_append_fast(param_reqs, reqs0);
  const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
  const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_go_body_values_arity(body); });
  const auto multi_ret = al_or(
    al_and(has_ret, [&]() -> AlVal { return xar_go_multi_ret_ty_p(ret_ty_expr); }),
    [&]() -> AlVal {
      return (inferred_mv >= int64_t{2});
    }
  );
  const auto ret_ann = [&]() -> AlVal {
    if (al_truthy(has_ret)) {
      return xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset);
    } else if (inferred_mv >= int64_t{2}) {
      return xar_go_any_tuple(inferred_mv, nullptr);
    } else {
      return "any";
    }
  }();
  const auto ret_mode = ((al_equal(ret_ann, "any") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
  const auto stbl_body = al_if((al_equal(ret_mode, "ret-typed") && (!al_truthy(multi_ret))), [&]() { return al_put(stbl_fn, "__go_cur_ret_ty", ret_ann); }, [&]() { return al_put(stbl_fn, "__go_cur_ret_ty", nullptr); });
  const auto ret_sp = al_if((al_len(ret_ann) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", ret_ann); });
  const auto dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, nullptr);
  const auto req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, nullptr);
  const auto pstr = xar_go_fmt_params(pnames, ptypes, has_rest, nullptr);
  const auto bstr = xar_go_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr);
  return al_cat("func (", recv, ") ", mname, "(", pstr, ")", ret_sp, " {\n", dec_s, req_s, al_if(al_is_null(ens), [&]() { return ""; }, [&]() { return xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, nullptr); }), bstr, "}\n\n");
}

/// Render all methods of a Go T15 witness struct in declaration order.
// local
[[nodiscard]] std::string xar_t15_go_render_impl_methods(auto ds, std::string recv, auto dnames, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_t15_go_render_impl_methods(
      al_tail(ds),
      recv,
      dnames,
      env,
      stbl,
      al_cons(xar_t15_go_render_impl_method(al_head(ds), recv, dnames, env, stbl), acc)
    );
  }
}

/// Render `// type Elem = int64` comments for an impl's associated type bindings in Go.
// local
[[nodiscard]] std::string xar_t15_go_assoc_comments(auto as, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(as)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(as);
    const auto anm = xar_go_pascal_ident(al_str(al_head(al_tail(a))), kw);
    const auto aty = xar_go_render_type_tp(al_nth(int64_t{2}, a), kw, env, stbl, tpset);
    return xar_t15_go_assoc_comments(
      al_tail(as),
      kw,
      env,
      stbl,
      tpset,
      al_cons(al_cat("// type ", anm, " = ", xar_sanitize_comment(aty, nullptr), "\n"), acc)
    );
  }
}

/// Format dictionary fields inside a parameterized Go witness struct.
// local
[[nodiscard]] std::string xar_t15_go_dict_fields(auto dnames, auto dtypes, auto acc) {
  if (!al_is_pair(dnames)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_t15_go_dict_fields(
      al_tail(dnames),
      al_tail(dtypes),
      al_cons(al_cat("\t", al_head(dnames), " ", al_head(dtypes), "\n"), acc)
    );
  }
}

/// Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check.
[[nodiscard]] std::string xar_t15_go_render_impl(auto f, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto trait = xar_t15_impl_trait(f);
  const auto patterns = xar_t15_impl_types(f);
  const auto tname = xar_go_trait_name_in(al_str(trait), env, stbl, kw);
  const auto wname = xar_t15_go_witness_name(trait, patterns, kw, stbl);
  const auto ivars = xar_t15_nat_impl_cons_vars(f);
  const auto icons = xar_t15_nat_impl_cons_where(f);
  const auto tf = xar_t15_nat_trait_form(trait, env, stbl);
  const auto [tvars0, tpset] = xar_disambig_tparams(ivars, kw, true);
  const auto stbl_ip = xar_stbl_with_tpset(stbl, tpset);
  const auto extras = xar_t15_go_extra_proj_params(icons, env, stbl_ip, AlMap{}, AlMap{}, nullptr);
  const auto tvars = xar_append_fast(tvars0, extras);
  const auto [dnames, dtypes] = xar_t15_go_dict_params(icons, kw, env, stbl_ip, tpset, int64_t{0}, nullptr, nullptr);
  const auto tdecl = xar_go_fmt_tparams_decl(tvars, nullptr);
  const auto tuse = xar_go_fmt_tparams_use(tvars);
  const auto recv = al_if(al_is_null(dnames), [&]() { return al_cat(wname, tuse); }, [&]() { return al_cat("__xar_self ", wname, tuse); });
  const auto sdef = al_if(al_is_null(dnames), [&]() { return al_cat("type ", wname, tdecl, " struct{}\n\n"); }, [&]() { return al_cat("type ", wname, tdecl, " struct {\n", xar_t15_go_dict_fields(dnames, dtypes, nullptr), "}\n\n"); });
  const auto acmt = xar_t15_go_assoc_comments(xar_t15_assocs(f), kw, env, stbl_ip, tpset, nullptr);
  const auto mcode = xar_t15_go_render_impl_methods(xar_impl_members(f), recv, dnames, env, stbl_ip, nullptr);
  const auto conf = [&]() -> AlVal {
    if (al_is_null(tf) || (!al_is_null(tvars))) {
      return "";
    } else {
      const auto ptys = xar_strip_blk_cmts_list(
        xar_go_render_type_list(patterns, kw, env, stbl_ip, tpset, nullptr),
        nullptr
      );
      const auto atys = xar_map_list(
        xar_t15_nat_trait_assoc_names(tf),
        [=](auto a) -> AlVal {
          const auto b = xar_t15_nat_impl_assoc_binding(f, a);
          if (al_is_null(b)) {
            return "any";
          } else {
            return xar_strip_blk_cmts(xar_go_render_type_tp(b, kw, env, stbl_ip, tpset));
          }
        }
      );
      const auto all = xar_append_fast(ptys, atys);
      return al_cat("var _ ", tname, "[", al_string_join(all, ", "), "] = ", wname, "{}\n\n");
    }
  }();
  return al_cat("// Alien impl (", tname, " ", xar_sanitize_comment(
    al_string_join(xar_map_list(patterns, xar_ty_expr_label), " "),
    nullptr
  ), ")\n", acmt, sdef, mcode, conf);
}

/// Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument.
// local
[[nodiscard]] std::string xar_t15_go_iface_for_meta(auto meta, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto trait = al_head(meta);
  const auto patterns = al_head(al_tail(meta));
  const auto tuple = al_nth(int64_t{2}, meta);
  const auto impl_types = al_nth(int64_t{3}, meta);
  const auto tname = xar_go_trait_name_in(al_str(trait), env, stbl, kw);
  const auto ttys = xar_strip_blk_cmts_list(
    xar_go_render_type_list(tuple, kw, env, stbl, nullptr, nullptr),
    nullptr
  );
  const auto tf = xar_t15_nat_trait_form(trait, env, stbl);
  const auto assocs = xar_t15_nat_trait_assoc_names(tf);
  const auto impl_f = al_if(al_is_null(assocs), [&]() { return nullptr; }, [&]() { return xar_t15_nat_find_impl_for(trait, patterns, env, stbl); });
  const auto bs = al_if(((!al_is_null(impl_f)) && (!al_is_null(impl_types))), [&]() { return xar_t15_nat_zip_subst(xar_t15_nat_impl_cons_vars(impl_f), impl_types, AlMap{}); }, [&]() { return nullptr; });
  const auto atys = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      const auto b = al_if(al_is_null(impl_f), [&]() { return nullptr; }, [&]() { return xar_t15_nat_impl_assoc_binding(impl_f, a); });
      if (al_is_null(b)) {
        return xar_t15_go_proj_type(al_cons(a, tuple), kw, env, stbl, nullptr);
      } else {
        return xar_strip_blk_cmts(xar_go_render_type_tp(xar_t15_nat_subst_ty(b, bs), kw, env, stbl, nullptr));
      }
    }
  );
  const auto all = xar_append_fast(ttys, atys);
  if (al_is_null(all)) {
    return tname;
  } else {
    return al_cat(tname, "[", al_string_join(all, ", "), "]");
  }
}

/// Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple.
[[nodiscard]] std::string xar_t15_go_witness_expr(auto meta, auto env, auto stbl, bool wrap_iface) {
  const auto kw = xar_env_kw(env);
  const auto trait = al_head(meta);
  const auto patterns = al_head(al_tail(meta));
  const auto impl_types = al_nth(int64_t{3}, meta);
  const auto dict = al_nth(int64_t{4}, meta);
  if (!al_is_null(dict)) {
    return xar_go_env_lookup(al_str(dict), env, stbl);
  } else {
    const auto tf = xar_t15_nat_trait_form(trait, env, stbl);
    const auto is_t15 = (xar_t15_trait_p(tf) || al_is_pair(al_tail(patterns)));
    const auto wname = [&]() -> AlVal {
      if (al_truthy(is_t15)) {
        return xar_t15_go_witness_name(trait, patterns, kw, stbl);
      } else {
        return xar_t11_fresh(
          xar_go_fix_head(
            al_cat(xar_go_trait_name_in(al_str(trait), env, stbl, kw), xar_go_pascal_ident(xar_go_impl_ty_label(al_head(patterns), env, stbl), kw)),
            kw
          ),
          stbl
        );
      }
    }();
    const auto targs = [&]() -> AlVal {
      if (al_is_null(impl_types)) {
        return "";
      } else {
        return al_cat("[", al_string_join(xar_strip_blk_cmts_list(
          xar_go_render_type_list(impl_types, kw, env, stbl, nullptr, nullptr),
          nullptr
        ), ", "), "]");
      }
    }();
    const auto wits = al_if((xar_proper_list_len(meta) >= int64_t{7}), [&]() { return al_nth(int64_t{6}, meta); }, [&]() { return nullptr; });
    const auto wstrs = [&]() -> AlVal {
      if (al_is_null(wits)) {
        return nullptr;
      } else {
        return xar_map_list(
          wits,
          [=](auto w) -> AlVal {
            return xar_t15_go_witness_expr(w, env, stbl, false);
          }
        );
      }
    }();
    const auto lit = al_cat(wname, targs, "{", al_string_join(wstrs, ", "), "}");
    if (wrap_iface) {
      return al_cat(xar_t15_go_iface_for_meta(meta, env, stbl), "(", lit, ")");
    } else {
      return lit;
    }
  }
}

/// Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`).
[[nodiscard]] std::string xar_t15_go_render_typed_arg(auto arg, std::string gty, auto env, auto stbl) {
  const auto gc = xar_strip_blk_cmts(gty);
  if (al_string_eq_at(gc, int64_t{0}, "struct{ Head ") &&
    al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    al_equal(al_str(al_head(arg)), "cons") &&
    (xar_proper_list_len(al_tail(arg)) == int64_t{2})) {
    return al_cat(gc, "{Head: ", xar_go_render_expr(al_head(al_tail(arg)), env, stbl), ", Tail: ", xar_go_render_expr(al_head(al_tail(al_tail(arg))), env, stbl), "}");
  } else if (al_string_eq_at(gc, int64_t{0}, "[]") &&
    (!(al_equal(gc, "[]any"))) &&
    al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    (al_equal(al_str(al_head(arg)), "list") ||
      al_equal(al_str(al_head(arg)), "vec") ||
      al_equal(al_str(al_head(arg)), "__xa_vec_lit"))) {
    const auto vals = xar_go_render_expr_list(al_tail(arg), env, stbl, nullptr);
    return xar_fmt_delim(al_cat(gc, "{"), "}", vals, "\t", true, int64_t{96});
  } else {
    return xar_go_render_expr(arg, env, stbl);
  }
}

/// Render a list of Go call arguments against optional expected Go type strings.
// local
[[nodiscard]] AlVal xar_t15_go_render_typed_args(auto args, auto gtys, auto env, auto stbl, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto gt = al_if(al_is_pair(gtys), [&]() { return al_head(gtys); }, [&]() { return nullptr; });
    const auto s = al_if((al_is_str(gt) && (al_len(gt) > int64_t{0})), [&]() { return xar_t15_go_render_typed_arg(al_head(args), gt, env, stbl); }, [&]() { return xar_go_render_expr(al_head(args), env, stbl); });
    return xar_t15_go_render_typed_args(
      al_tail(args),
      al_if(al_is_pair(gtys), [&]() { return al_tail(gtys); }, [&]() { return nullptr; }),
      env,
      stbl,
      al_cons(s, acc)
    );
  }
}

/// Look up the declaring trait method's formal parameter types substituted with the call's `tuple`.
[[nodiscard]] AlVal xar_t15_nat_method_formal_tys(auto trait, auto tuple, auto method, auto env, auto stbl) {
  const auto tf = xar_t15_nat_trait_form(trait, env, stbl);
  const auto mlow = al_string_downcase(al_str(method));
  const auto decls = [&]() -> AlVal {
    if (al_is_null(tf)) {
      return nullptr;
    } else {
      return xar_filter(
        xar_trait_methods(tf),
        [=](auto d) -> AlVal {
          return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
        }
      );
    }
  }();
  if (al_is_null(decls)) {
    return nullptr;
  } else {
    const auto [_mr, params, _hr, _rt] = xar_trait_method_parts(al_head(decls));
    const auto bs = xar_t15_nat_zip_subst(xar_t15_trait_params(tf), tuple, AlMap{});
    return xar_map_list(
      params,
      [=](auto p) -> AlVal {
        const auto [_ps, has_ty, ty] = xar_split_typed_item(p);
        if (al_truthy(has_ty)) {
          return xar_t15_nat_subst_ty(ty, bs);
        } else {
          return nullptr;
        }
      }
    );
  }
}

/// Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver.
[[nodiscard]] std::string xar_t15_go_render_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto method = al_head(al_tail(args));
  const auto cargs = al_tail(al_tail(args));
  const auto kw = xar_env_kw(env);
  const auto trait = al_head(meta);
  const auto patterns = al_head(al_tail(meta));
  const auto tuple = al_nth(int64_t{2}, meta);
  const auto tf = xar_t15_nat_trait_form(trait, env, stbl);
  const auto is_t15 = (xar_t15_trait_p(tf) || al_is_pair(al_tail(patterns)));
  const auto wexpr = xar_t15_go_witness_expr(meta, env, stbl, false);
  const auto mname = al_if(al_truthy(is_t15), [&]() { return xar_t15_go_method_name(al_str(method), kw); }, [&]() { return xar_go_sanitize_ident(al_str(method), kw); });
  const auto ftys = xar_t15_nat_method_formal_tys(trait, tuple, method, env, stbl);
  const auto gtys = xar_map_list(
    ftys,
    [=](auto ty) -> AlVal {
      if (al_is_null(ty)) {
        return "";
      } else {
        return xar_go_render_type_tp(ty, kw, env, stbl, nullptr);
      }
    }
  );
  const auto vals = xar_t15_go_render_typed_args(cargs, gtys, env, stbl, nullptr);
  return al_cat(wexpr, ".", mname, "(", al_string_join(vals, ", "), ")");
}

/// Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`.
// local
[[nodiscard]] AlVal xar_t15_nat_generic_subst(auto where_cs, auto dinfos, auto bs) {
  if ((!al_is_pair(where_cs)) || (!al_is_pair(dinfos))) {
    return bs;
  } else {
    const auto c = al_head(where_cs);
    const auto di = al_head(dinfos);
    const auto tuple = al_nth(int64_t{2}, di);
    return xar_t15_nat_generic_subst(
      al_tail(where_cs),
      al_tail(dinfos),
      xar_t15_nat_zip_subst(al_tail(c), tuple, bs)
    );
  }
}

/// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first.
[[nodiscard]] std::string xar_t15_go_render_generic(auto args, auto env, auto stbl) {
  const auto fn = al_head(args);
  const auto dinfos = al_head(al_tail(args));
  const auto oargs = al_tail(al_tail(args));
  const auto kw = xar_env_kw(env);
  const auto wexprs = xar_map_list(
    dinfos,
    [=](auto di) -> AlVal {
      return xar_t15_go_witness_expr(di, env, stbl, true);
    }
  );
  const auto cm = xar_env_curmod(env);
  const auto low = al_string_downcase(al_str(fn));
  const auto ptys = [&]() -> AlVal {
    if (al_is_null(stbl)) {
      return nullptr;
    } else {
      return al_or(
        al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__go_fn_ptys_", cm, "/", low)); }),
        [&]() -> AlVal {
          return al_get(stbl, al_cat("__go_fn_ptys_", low));
        }
      );
    }
  }();
  const auto wcs = [&]() -> AlVal {
    if (al_is_null(stbl)) {
      return nullptr;
    } else {
      return al_or(
        al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__go_fn_where_", cm, "/", low)); }),
        [&]() -> AlVal {
          return al_get(stbl, al_cat("__go_fn_where_", low));
        }
      );
    }
  }();
  const auto bs = xar_t15_nat_generic_subst(xar_t15_nat_non_eq_where(wcs), dinfos, AlMap{});
  const auto gtys = xar_map_list(
    ptys,
    [=](auto ty) -> AlVal {
      if (al_is_null(ty)) {
        return "";
      } else {
        return xar_go_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, nullptr);
      }
    }
  );
  const auto vals = xar_t15_go_render_typed_args(oargs, gtys, env, stbl, nullptr);
  const auto fn_str = xar_go_env_lookup(al_str(fn), env, stbl);
  return xar_fmt_delim(
    al_cat(fn_str, "("),
    ")",
    xar_append_fast(wexprs, vals),
    "\t",
    true,
    int64_t{96}
  );
}

/// Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types.
[[nodiscard]] AlVal xar_t15_go_record_param_atys(auto pnames, auto raw_params, auto stbl) {
  if ((!al_is_pair(pnames)) || (!al_is_pair(raw_params)) || al_is_null(stbl)) {
    return stbl;
  } else if (al_is_sym(al_head(raw_params)) &&
    al_equal(al_string_downcase(al_str(al_head(raw_params))), "&rest")) {
    return xar_t15_go_record_param_atys(pnames, al_tail(raw_params), stbl);
  } else {
    const auto [_ps, has_ty, ty, _hp, _pr] = xar_split_typed_param(al_head(raw_params));
    const auto nm = al_head(pnames);
    return xar_t15_go_record_param_atys(
      al_tail(pnames),
      al_tail(raw_params),
      al_if((al_truthy(has_ty) && (!(al_equal(nm, "_")))), [&]() { return al_put(stbl, al_cat("__go_aty_", nm), ty); }, [&]() { return stbl; })
    );
  }
}

/// Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding.
[[nodiscard]] AlVal xar_t15_go_record_op_ty(std::string hn, auto args, auto env, auto stbl) {
  if (al_is_null(stbl) ||
    (!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    (!al_is_sym(al_head(args)))) {
    return nullptr;
  } else {
    const auto vnm = xar_go_env_lookup(al_str(al_head(args)), env, stbl);
    const auto aty = al_get(stbl, al_cat("__go_aty_", vnm));
    const auto info = al_if(al_is_null(aty), [&]() { return nullptr; }, [&]() { return xar_t15_record_info(aty, env, stbl); });
    const auto kw_sym = al_if(al_is_null(info), [&]() { return nullptr; }, [&]() { return xar_t15_nat_quoted_kw(al_head(al_tail(args))); });
    const auto fld = al_if(al_is_null(kw_sym), [&]() { return nullptr; }, [&]() { return xar_t15_record_field(info, kw_sym); });
    if (al_is_null(fld)) {
      return nullptr;
    } else {
      const auto ft = xar_t15_record_field_type(fld);
      const auto opt = xar_t15_record_optional_p(fld);
      const auto is_get = xar_str_eq2(hn, "get", "map-get");
      const auto def_nil = ((!al_truthy(is_get)) &&
        al_is_pair(al_tail(al_tail(args))) &&
        al_is_null(al_head(al_tail(al_tail(args)))));
      const auto res_ty = [&]() -> AlVal {
        if (al_truthy(opt) &&
          (al_truthy(is_get) || al_truthy(def_nil)) &&
          (!al_truthy(xar_ty_opt_p(ft)))) {
          return al_list(al_sym("?"), ft);
        } else {
          return ft;
        }
      }();
      const auto gty = xar_strip_blk_cmts(xar_go_render_type_tp(res_ty, xar_env_kw(env), env, stbl, nullptr));
      if (al_equal(gty, "any") || (al_len(gty) == int64_t{0})) {
        return nullptr;
      } else {
        return gty;
      }
    }
  }
}

/// Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records.
[[nodiscard]] std::string xar_t15_go_render_map_read(std::string hn, auto args, auto env, auto stbl) {
  const auto is_get = xar_str_eq2(hn, "get", "map-get");
  const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
  const auto lt = al_if((al_truthy(is_get) && al_is_pair(args) && al_is_sym(al_head(args)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__go_ltype_", xar_go_env_lookup(al_str(al_head(args)), env, stbl))); }, [&]() { return nullptr; });
  const auto lt_c = al_if(al_is_str(lt), [&]() { return xar_strip_blk_cmts(lt); }, [&]() { return ""; });
  if (al_string_eq_at(lt_c, int64_t{0}, "map[") && (!(al_equal(lt_c, "map[any]any")))) {
    return al_cat(al_head(vals), "[", al_head(al_tail(vals)), "]");
  } else {
    const auto helper = (al_truthy(is_get) ? "alGet" : "alMapGetOr");
    const auto base = al_cat(helper, "(", al_string_join(vals, ", "), ")");
    const auto gty = xar_t15_go_record_op_ty(hn, args, env, stbl);
    if (al_is_null(gty)) {
      return base;
    } else {
      return al_cat("alNarrow[", gty, "](", base, ")");
    }
  }
}

/// Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops.
[[nodiscard]] AlVal xar_t15_go_render_ret_hook(auto expr, std::string rty, auto env, auto stbl) {
  const auto rty_c = xar_strip_blk_cmts(rty);
  if (al_string_eq_at(rty_c, int64_t{0}, "struct{ Head ") &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "cons") &&
    (xar_proper_list_len(al_tail(expr)) == int64_t{2})) {
    return al_cat(rty_c, "{Head: ", xar_go_render_expr(al_head(al_tail(expr)), env, stbl), ", Tail: ", xar_go_render_expr(al_head(al_tail(al_tail(expr))), env, stbl), "}");
  } else if (al_string_eq_at(rty_c, int64_t{0}, "map[") &&
    (!(al_equal(rty_c, "map[any]any"))) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "map")) {
    if (al_is_null(al_tail(expr))) {
      return al_cat(rty_c, "{}");
    } else {
      const auto vals = xar_go_render_expr_list(al_tail(expr), env, stbl, nullptr);
      const auto pairs = xar_go_render_map_pairs(vals, nullptr);
      return xar_fmt_delim(al_cat(rty_c, "{"), "}", pairs, "\t", true, int64_t{96});
    }
  } else if (al_is_sym(expr) && (!al_is_null(stbl))) {
    const auto vnm = xar_go_env_lookup(al_str(expr), env, stbl);
    const auto lt = al_get(stbl, al_cat("__go_ltype_", vnm));
    if (al_is_str(lt) && al_equal(lt, al_cat("*", rty_c))) {
      return al_cat("*", vnm);
    } else {
      return nullptr;
    }
  } else if (al_string_eq_at(rty_c, int64_t{0}, "*") &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "car") &&
    (xar_proper_list_len(al_tail(expr)) == int64_t{1}) &&
    al_is_sym(al_head(al_tail(expr))) &&
    (!al_is_null(stbl)) &&
    al_truthy([&]() -> AlVal {
      const auto lt = al_get(stbl, al_cat("__go_ltype_", xar_go_env_lookup(al_str(al_head(al_tail(expr))), env, stbl)));
      return (al_is_str(lt) && al_string_eq_at(lt, int64_t{0}, "[]"));
    }())) {
    return al_cat("alSliceHeadOpt(", xar_go_render_expr(al_head(al_tail(expr)), env, stbl), ")");
  } else if ((al_len(rty_c) > int64_t{0}) &&
    (!(al_equal(rty_c, "any"))) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_str(al_head(expr));
      return al_or(
        xar_str_eq2(hn, "get", "map-get"),
        [&]() -> AlVal {
          return al_or(
            xar_str_eq2(hn, "get-or", "map-get-or"),
            [&]() -> AlVal {
              return al_or(
                xar_str_eq2(hn, "put", "map-put"),
                [&]() -> AlVal {
                  return al_or(
                    xar_str_eq2(hn, "del", "map-del"),
                    [&]() -> AlVal {
                      return (al_string_eq_at(rty_c, int64_t{0}, "*") &&
                        (al_equal(hn, "at") || al_equal(hn, "byte") || al_equal(hn, "char-code-at")));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }())) {
    const auto s = xar_go_render_expr(expr, env, stbl);
    if (al_string_eq_at(s, int64_t{0}, "alNarrow[") ||
      al_string_eq_at(s, int64_t{0}, "alTypedGetOr(") ||
      ((!(al_string_eq_at(s, int64_t{0}, "alGet("))) &&
        (!(al_string_eq_at(s, int64_t{0}, "alMapGetOr("))) &&
        (!(al_string_eq_at(s, int64_t{0}, "alPut("))) &&
        (!(al_string_eq_at(s, int64_t{0}, "alDel("))) &&
        (!(al_string_eq_at(s, int64_t{0}, "alAt("))))) {
      return s;
    } else {
      return al_cat("alNarrow[", rty_c, "](", s, ")");
    }
  } else {
    return nullptr;
  }
}

/// Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`.
[[nodiscard]] AlVal xar_t15_go_let_inferred_ty(auto rhs, auto env, auto stbl) {
  if (al_is_pair(rhs) &&
    al_is_sym(al_head(rhs)) &&
    al_equal(al_str(al_head(rhs)), "__xar_t15_call") &&
    al_is_pair(al_tail(rhs)) &&
    al_is_pair(al_head(al_tail(rhs)))) {
    const auto rt = al_nth(int64_t{5}, al_head(al_tail(rhs)));
    if (al_is_null(rt)) {
      return nullptr;
    } else {
      return xar_strip_blk_cmts(xar_go_render_type_tp(rt, xar_env_kw(env), env, stbl, nullptr));
    }
  } else {
    return nullptr;
  }
}

/// Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables.
[[nodiscard]] AlVal xar_t15_go_pair_field_access(std::string hn, auto arg, auto env, auto stbl) {
  if (al_is_sym(arg) && (!al_is_null(stbl))) {
    const auto vnm = xar_go_env_lookup(al_str(arg), env, stbl);
    const auto lt = al_get(stbl, al_cat("__go_ltype_", vnm));
    if (al_is_str(lt) && al_string_eq_at(lt, int64_t{0}, "struct{ Head ")) {
      return al_cat(vnm, (al_equal(hn, "car") ? ".Head" : ".Tail"));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method.
[[nodiscard]] std::string xar_t15_erl_impl_fn_raw(auto method, auto patterns, auto kw, auto stbl) {
  return xar_t11_fresh(
    al_cat(xar_erl_atom_ident(al_str(method), kw), "_", al_string_join(xar_map_list(patterns, xar_t15_nat_pattern_label), "_")),
    stbl
  );
}

/// Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions.
[[nodiscard]] std::string xar_t15_erl_where_comment(auto hdr, auto env, auto stbl) {
  const auto cs = xar_t15_where(hdr);
  if (al_is_null(cs)) {
    return "";
  } else {
    return al_cat("% where ", xar_sanitize_comment(
      al_string_join(xar_map_list(
        cs,
        [=](auto c) -> AlVal {
          return xar_t15_erl_fmt_constraint(c, env, stbl, nullptr);
        }
      ), ", "),
      nullptr
    ), "\n");
  }
}

/// Format one `:where` constraint for an Erlang `% where` or `% requires` comment.
// local
[[nodiscard]] std::string xar_t15_erl_fmt_constraint(auto c, auto env, auto stbl, auto tpset) {
  if (al_is_pair(c) &&
    al_eq(al_head(c), al_sym("=")) &&
    al_is_pair(al_tail(c)) &&
    al_is_pair(al_tail(al_tail(c)))) {
    const auto lhs = al_head(al_tail(c));
    const auto rhs = al_nth(int64_t{2}, c);
    return al_cat([&]() -> AlVal {
      if (al_is_pair(lhs)) {
        return al_cat(xar_pascal_ident(al_str(al_head(lhs)), AlMap{}), "(", al_string_join(xar_map_list(
          al_tail(lhs),
          [=](auto x) -> AlVal {
            return xar_erl_render_type(x, env, stbl, tpset);
          }
        ), ", "), ")");
      } else {
        return xar_erl_render_type(lhs, env, stbl, tpset);
      }
    }(), " = ", xar_erl_render_type(rhs, env, stbl, tpset));
  } else {
    return al_cat(xar_pascal_ident(al_str(al_head(c)), AlMap{}), "(", al_string_join(xar_map_list(
      al_tail(c),
      [=](auto x) -> AlVal {
        return xar_erl_render_type(x, env, stbl, tpset);
      }
    ), ", "), ")");
  }
}

/// Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments.
[[nodiscard]] std::string xar_t15_erl_render_trait(auto f, auto env, auto stbl, auto doc, auto annotate) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_erl_env_kw(env);
  const auto cm = xar_erl_env_curmod(env);
  const auto tkey = xar_resolve_trait_key_raw(
    traw,
    cm,
    xar_erl_env_aliases(env),
    xar_erl_env_unqual(env),
    stbl
  );
  const auto tbase = al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
  const auto tname = al_if(((!al_is_null(cm)) && (!(al_truthy(xar_erl_is_single_mod_p(cm, stbl))))), [&]() { return al_cat(xar_erl_mod_atom(cm, kw), "__", tbase); }, [&]() { return tbase; });
  const auto tps = xar_map_list(
    xar_t15_trait_params(f),
    [=](auto p) -> AlVal {
      return al_string_downcase(al_str(p));
    }
  );
  const auto as = xar_map_list(
    xar_t15_nat_trait_assoc_names(f),
    [=](auto a) -> AlVal {
      return al_string_downcase(al_str(a));
    }
  );
  const auto tvs = xar_map_list(tps, xar_erl_tvar_name);
  const auto tpset = xar_tparam_strs_to_set(xar_append_fast(tps, as), AlMap{});
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(f); }, [&]() { return ""; });
  const auto acmt = al_bytes_concat(xar_map_list(
    xar_t15_nat_trait_assoc_names(f),
    [=](auto a) -> AlVal {
      return al_cat("% type ", xar_erl_tvar_name(al_string_downcase(al_str(a))), "\n");
    }
  ));
  return al_cat(doc, ann, "% trait ", tname, "(", al_string_join(tvs, ", "), ")\n", xar_erl_trait_supers_note(f, tname, stbl), acmt, xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, nullptr), "\n");
}

/// Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting.
[[nodiscard]] AlVal xar_t15_erl_impl_renamed_members(auto f, auto kw, auto stbl) {
  const auto patterns = xar_t15_impl_types(f);
  const auto ivars = xar_map_list(xar_t15_nat_impl_cons_vars(f), sym);
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      const auto nsym = al_sym(xar_t15_erl_impl_fn_raw(xar_impl_member_name(d), patterns, kw, stbl));
      const auto nhdr = al_if(al_is_null(ivars), [&]() { return nsym; }, [&]() { return al_cons(nsym, ivars); });
      return al_cons(al_head(d), al_cons(nhdr, al_tail(al_tail(d))));
    }
  );
}

/// Count non-equality `:where` constraints on a function header for Erlang witness parameter arity.
[[nodiscard]] int64_t xar_t15_erl_where_arity(auto hdr) {
  return xar_proper_list_len(xar_t15_nat_non_eq_where(xar_t15_where(hdr)));
}

/// Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint.
[[nodiscard]] AlVal xar_t15_erl_where_params(auto hdr) {
  return xar_t15_erl_where_params_loop(
    xar_t15_nat_non_eq_where(xar_t15_where(hdr)),
    int64_t{0},
    nullptr
  );
}

/// Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries.
// local
[[nodiscard]] AlVal xar_t15_erl_where_params_loop(auto cs, int64_t i, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    return xar_t15_erl_where_params_loop(
      al_tail(cs),
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(al_sym(al_cat("__xar_w", al_str(i))), al_sym("map")), acc)
    );
  }
}

/// Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_erl_collect_impl_funs(auto f, [[maybe_unused]] auto _tkey, [[maybe_unused]] auto _curmod, auto kw, auto stbl) {
  return std::make_tuple(xar_t15_erl_impl_renamed_members(f, kw, stbl), nullptr);
}

/// Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions.
[[nodiscard]] std::string xar_t15_erl_render_impl(auto f, auto env, auto stbl, auto doc, auto annotate) {
  const auto cm = xar_erl_env_curmod(env);
  const auto kw = xar_erl_env_kw(env);
  const auto trait = xar_t15_impl_trait(f);
  const auto patterns = xar_t15_impl_types(f);
  const auto tkey = xar_resolve_trait_key_raw(
    al_str(trait),
    cm,
    xar_erl_env_aliases(env),
    xar_erl_env_unqual(env),
    stbl
  );
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
  const auto tname = al_if(((!al_is_null(tmod)) && (!(al_truthy(xar_erl_is_single_mod_p(tmod, stbl))))), [&]() { return al_cat(xar_erl_mod_atom(tmod, kw), "__", tbase); }, [&]() { return tbase; });
  const auto ann = al_if(al_truthy(annotate), [&]() { return xar_erl_annotate_line(f); }, [&]() { return ""; });
  const auto mems = xar_t15_erl_impl_renamed_members(f, kw, stbl);
  const auto ivars = xar_t15_nat_impl_cons_vars(f);
  const auto tpset = al_if(al_is_null(ivars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(ivars, AlMap{}); });
  const auto icons = xar_t15_nat_impl_cons_where(f);
  const auto req_cmt = [&]() -> AlVal {
    if (al_is_null(icons)) {
      return "";
    } else {
      return al_cat("% requires: ", xar_sanitize_comment(
        al_string_join(xar_map_list(
          icons,
          [=](auto c) -> AlVal {
            return xar_t15_erl_fmt_constraint(c, env, stbl, tpset);
          }
        ), ", "),
        nullptr
      ), "\n");
    }
  }();
  const auto acmt = al_bytes_concat(xar_map_list(
    xar_t15_assocs(f),
    [=](auto a) -> AlVal {
      return al_cat("% type ", xar_erl_tvar_name(al_string_downcase(al_str(al_head(al_tail(a))))), " = ", xar_sanitize_comment(
        xar_erl_render_type(al_nth(int64_t{2}, a), env, stbl, tpset),
        nullptr
      ), "\n");
    }
  ));
  return al_cat(doc, ann, "% Alien impl (", tname, " ", xar_sanitize_comment(
    al_string_join(xar_map_list(patterns, xar_ty_expr_label), " "),
    nullptr
  ), ") [", al_string_downcase(xar_t15_witness_raw(trait, patterns)), "]\n", req_cmt, acmt, xar_erl_render_impl_defs(mems, env, stbl, annotate, nullptr));
}

/// Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`.
// local
[[nodiscard]] AlVal xar_t15_erl_find_impl_rec(auto recs, auto trait, std::string want) {
  if (!al_is_pair(recs)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(xar_t15_witness_raw(trait, xar_t15_impl_types(xar_impl_rec_form(al_head(recs))))), want)) {
    return al_head(recs);
  } else {
    return xar_t15_erl_find_impl_rec(al_tail(recs), trait, want);
  }
}

/// Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary.
// local
[[nodiscard]] AlVal xar_t15_erl_witness_entries(auto ds, std::string tkey, auto imod, auto patterns, bool is_t15, auto kw, auto stbl, auto acc) {
  if (!al_is_pair(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto mraw = xar_impl_member_name(d);
    const auto matom = xar_erl_atom_ident(mraw, kw);
    const auto arity = xar_erl_count_params_loop(al_head(al_tail(al_tail(d))), nullptr, int64_t{0});
    const auto fn_raw = al_if(is_t15, [&]() { return xar_t15_erl_impl_fn_raw(mraw, patterns, kw, stbl); }, [&]() { return al_cat(xar_impl_base_raw_in(tkey, imod, al_head(patterns)), "-", al_string_downcase(mraw)); });
    const auto fn_name = xar_erl_flat_fn_name(fn_raw, imod, kw, stbl);
    return xar_t15_erl_witness_entries(
      al_tail(ds),
      tkey,
      imod,
      patterns,
      is_t15,
      kw,
      stbl,
      al_cons(al_cat(matom, " => fun ", fn_name, "/", al_str(arity)), acc)
    );
  }
}

/// Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`.
[[nodiscard]] std::string xar_t15_erl_witness_expr(auto meta, auto env, auto stbl) {
  const auto kw = xar_erl_env_kw(env);
  const auto cm = xar_erl_env_curmod(env);
  const auto trait = al_head(meta);
  const auto patterns = al_head(al_tail(meta));
  const auto dict = al_nth(int64_t{4}, meta);
  if (!al_is_null(dict)) {
    const auto lhit = al_get(xar_erl_env_rmap(env), al_str(dict));
    if (!al_is_null(lhit)) {
      return lhit;
    } else {
      return xar_erl_var_base(al_str(dict));
    }
  } else {
    const auto tkey = xar_resolve_trait_key_raw(
      al_str(trait),
      cm,
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env),
      stbl
    );
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto is_t15 = (xar_t15_trait_p(tf) || al_is_pair(al_tail(patterns)));
    const auto want = al_string_downcase(xar_t15_witness_raw(trait, patterns));
    const auto rec = xar_t15_erl_find_impl_rec(xar_trait_impl_recs(tkey, stbl), trait, want);
    const auto impl_f = al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return xar_impl_rec_form(rec); });
    const auto imod = al_if(al_is_null(rec), [&]() { return cm; }, [&]() { return xar_impl_rec_mod(rec); });
    const auto entries = [&]() -> AlVal {
      if (!al_is_null(impl_f)) {
        return xar_t15_erl_witness_entries(
          xar_impl_members(impl_f),
          tkey,
          imod,
          patterns,
          al_truthy(is_t15),
          kw,
          stbl,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return al_cat("#{", al_string_join(entries, ", "), "}");
  }
}

/// Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_erl_render_call(auto args, auto env, auto stbl, auto lvl) {
  const auto meta = al_head(args);
  const auto method = al_head(al_tail(args));
  const auto cargs = al_tail(al_tail(args));
  const auto kw = xar_erl_env_kw(env);
  const auto patterns = al_head(al_tail(meta));
  const auto dict = al_nth(int64_t{4}, meta);
  const auto [avals, u1] = xar_erl_expr_list(cargs, env, stbl, nullptr);
  if (al_is_null(dict)) {
    const auto target = xar_erl_resolve_call_target(
      xar_t15_erl_impl_fn_raw(method, patterns, kw, stbl),
      env,
      stbl
    );
    return std::make_tuple(xar_erl_fmt_delim(al_cat(target, "("), ")", avals, lvl, int64_t{100}), u1);
  } else {
    const auto lhit = al_get(xar_erl_env_rmap(env), al_str(dict));
    const auto dvar = al_if((!al_is_null(lhit)), [&]() { return lhit; }, [&]() { return xar_erl_var_base(al_str(dict)); });
    const auto matom = xar_erl_atom_ident(al_str(method), kw);
    return std::make_tuple(xar_erl_fmt_delim(
      al_cat("(maps:get(", matom, ", ", dvar, "))("),
      ")",
      avals,
      lvl,
      int64_t{100}
    ), u1);
  }
}

/// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_erl_render_generic(auto args, auto env, auto stbl, auto lvl) {
  const auto fn = al_head(args);
  const auto dinfos = al_head(al_tail(args));
  const auto oargs = al_tail(al_tail(args));
  const auto wvals = xar_map_list(
    dinfos,
    [=](auto di) -> AlVal {
      return xar_t15_erl_witness_expr(di, env, stbl);
    }
  );
  const auto target = xar_erl_resolve_call_target(al_str(fn), env, stbl);
  const auto [avals, u1] = xar_erl_expr_list(oargs, env, stbl, nullptr);
  return std::make_tuple(xar_erl_fmt_delim(
    al_cat(target, "("),
    ")",
    xar_append_fast(wvals, avals),
    lvl,
    int64_t{100}
  ), u1);
}

/// Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute.
[[nodiscard]] bool xar_t15_erl_record_safe_p(auto ty, auto env, auto stbl, auto tpset, auto safe_set) {
  const auto info = xar_t15_record_info(ty, env, stbl);
  if (al_is_null(info)) {
    return false;
  } else {
    return al_truthy(xar_all_p(
      al_head(info),
      [=](auto f) -> AlVal {
        return xar_erl_type_safe_p(xar_t15_record_field_type(f), env, stbl, tpset, safe_set);
      }
    ));
  }
}

/// Check whether a generic type parameter appears inside any field value type of an Alien record type.
[[nodiscard]] bool xar_t15_erl_record_tvar_used_p(auto tp, auto ty) {
  const auto info = xar_t15_record_info(ty, nullptr, nullptr);
  if (al_is_null(info)) {
    return false;
  } else {
    return xar_t15_erl_any_field_uses_p(tp, al_head(info));
  }
}

/// Tail-recursive check over record fields for type variable usage.
// local
[[nodiscard]] bool xar_t15_erl_any_field_uses_p(auto tp, auto fs) {
  if (!al_is_pair(fs)) {
    return false;
  } else if (al_truthy(xar_erl_tvar_used_p(tp, xar_t15_record_field_type(al_head(fs))))) {
    return true;
  } else {
    return xar_t15_erl_any_field_uses_p(tp, al_tail(fs));
  }
}

/// Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`.
[[nodiscard]] std::string xar_t15_cpp_render_trait(auto f, auto env, auto stbl) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
  const auto tps = xar_map_list(
    xar_t15_trait_params(f),
    [=](auto p) -> AlVal {
      return al_string_downcase(al_str(p));
    }
  );
  const auto as = xar_t15_nat_trait_assoc_names(f);
  const auto [tvars, _tpset] = xar_cpp_disambig_tparams(tps, kw, env, stbl, al_list(cname));
  const auto acmt = [&]() -> AlVal {
    if (al_is_null(as)) {
      return "";
    } else {
      return al_cat(" (associated types: ", al_string_join(xar_map_list(
        as,
        [=](auto a) -> AlVal {
          return xar_cpp_pascal_ident(al_str(a), kw);
        }
      ), ", "), ")");
    }
  }();
  return al_cat("// Alien trait ", cname, xar_cpp_fmt_tparams_use(tvars), acmt, "\n", xar_cpp_fmt_tparams_decl(tvars, nullptr), "struct ", cname, ";\n\n");
}

/// Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`.
// local
[[nodiscard]] std::string xar_t15_cpp_t15_constraint_req(auto c, auto tf, auto kw, auto env, auto stbl, auto tpset) {
  const auto tname = xar_cpp_trait_name_in(al_str(al_head(c)), env, stbl, kw);
  const auto cargs = al_tail(c);
  const auto rargs = xar_strip_blk_cmts_list(
    xar_cpp_render_type_list(cargs, kw, env, stbl, tpset, nullptr),
    nullptr
  );
  const auto spec = al_cat(tname, "<", al_string_join(rargs, ", "), ">");
  const auto tps = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_t15_trait_params(tf); });
  const auto as = xar_t15_nat_trait_assoc_names(tf);
  const auto bs0 = xar_t15_nat_zip_subst(tps, cargs, AlMap{});
  const auto bs = xar_t15_cpp_add_assoc_subst(as, cargs, bs0);
  const auto areqs = xar_map_list(
    as,
    [=](auto a) -> AlVal {
      return al_cat("typename ", spec, "::", xar_cpp_pascal_ident(al_str(a), kw), ";");
    }
  );
  const auto mreqs = [&]() -> AlVal {
    if (al_is_null(tf)) {
      return nullptr;
    } else {
      return xar_map_list(
        xar_trait_methods(tf),
        [=](auto m) -> AlVal {
          return xar_t15_cpp_method_req(spec, m, bs, kw, env, stbl, tpset);
        }
      );
    }
  }();
  const auto all = xar_append_fast(areqs, mreqs);
  if (al_is_null(all)) {
    return al_cat("requires { sizeof(", spec, ") > 0; }");
  } else {
    return al_cat("requires { ", al_string_join(all, " "), " }");
  }
}

/// Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly.
// local
[[nodiscard]] AlVal xar_t15_cpp_add_assoc_subst(auto as, auto cargs, auto bs) {
  if (!al_is_pair(as)) {
    return bs;
  } else {
    return xar_t15_cpp_add_assoc_subst(
      al_tail(as),
      cargs,
      al_put(bs, al_string_downcase(al_str(al_head(as))), al_cons(al_head(as), cargs))
    );
  }
}

/// Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression.
// local
[[nodiscard]] std::string xar_t15_cpp_method_req(std::string spec, auto m, auto bs, auto kw, auto env, auto stbl, auto tpset) {
  const auto [mraw, params, _hr, _rt] = xar_trait_method_parts(m);
  const auto mnm = xar_cpp_sanitize_ident(mraw, kw);
  const auto dargs = xar_map_list(
    params,
    [=](auto p) -> AlVal {
      const auto [_ps, has_ty, ty] = xar_split_typed_item(p);
      const auto ct = al_if(al_truthy(has_ty), [&]() { return xar_strip_blk_cmts(xar_cpp_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, tpset)); }, [&]() { return "AlVal"; });
      return al_cat("std::declval<", ct, ">()");
    }
  );
  return al_cat(spec, "::", mnm, "(", al_string_join(dargs, ", "), ");");
}

/// Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term.
// local
[[nodiscard]] std::string xar_t15_cpp_where_term(auto c, auto kw, auto env, auto stbl, auto tpset) {
  if (al_is_pair(c) &&
    al_eq(al_head(c), al_sym("=")) &&
    al_is_pair(al_tail(c)) &&
    al_is_pair(al_tail(al_tail(c)))) {
    return al_cat("std::same_as<", xar_strip_blk_cmts(xar_cpp_render_type_tp(al_head(al_tail(c)), kw, env, stbl, tpset)), ", ", xar_strip_blk_cmts(xar_cpp_render_type_tp(al_nth(int64_t{2}, c), kw, env, stbl, tpset)), ">");
  } else if (al_is_pair(c)) {
    const auto tf = xar_t15_nat_trait_form(al_head(c), env, stbl);
    if (xar_t15_trait_p(tf) || al_is_pair(al_tail(al_tail(c)))) {
      return xar_t15_cpp_t15_constraint_req(c, tf, kw, env, stbl, tpset);
    } else {
      return al_cat(xar_cpp_trait_name_in(al_str(al_head(c)), env, stbl, kw), "<", xar_strip_blk_cmts(xar_cpp_render_type_tp(al_head(al_tail(c)), kw, env, stbl, tpset)), ">");
    }
  } else {
    return "true";
  }
}

/// Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition.
[[nodiscard]] std::string xar_t15_cpp_tparams_decl(auto hdr, auto tvars, auto bounds, auto env, auto stbl, auto kw, auto tpset) {
  const auto cs = xar_t15_where(hdr);
  const auto bterms = al_if(al_truthy(xar_any_bounds_p(bounds)), [&]() { return xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, nullptr); }, [&]() { return nullptr; });
  const auto wterms = xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      return xar_t15_cpp_where_term(c, kw, env, stbl, tpset);
    }
  );
  const auto all_terms = xar_append_fast(bterms, wterms);
  const auto tdecl = xar_cpp_fmt_tparams_decl(tvars, nullptr);
  if (al_is_null(all_terms)) {
    return tdecl;
  } else {
    return al_cat(tdecl, "requires (", al_string_join(all_terms, " && "), ")\n");
  }
}

/// Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_t15_cpp_impl_parts(auto f, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  const auto trait = xar_t15_impl_trait(f);
  const auto patterns = xar_t15_impl_types(f);
  const auto tkey = xar_resolve_trait_key_env(al_str(trait), env, stbl);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto ns_wrap = al_if((al_is_null(cm) && (!al_is_null(tmod))), [&]() { return xar_cpp_fmt_mod_path(tmod, kw); }, [&]() { return nullptr; });
  const auto tname = [&]() -> AlVal {
    if (!al_is_null(ns_wrap)) {
      return xar_pascal_ident(
        al_map_get_or(stbl, al_cat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl)),
        kw
      );
    } else {
      return xar_cpp_trait_name_in(al_str(trait), env, stbl, kw);
    }
  }();
  const auto ivars = xar_t15_nat_impl_cons_vars(f);
  const auto icons = xar_t15_nat_impl_cons_where(f);
  const auto [tvars, tpset] = xar_cpp_disambig_tparams(ivars, kw, env, stbl, al_list(tname));
  const auto stbl_ip = xar_stbl_with_tpset(stbl, tpset);
  const auto rterms = [&]() -> AlVal {
    if (al_is_null(icons)) {
      return nullptr;
    } else {
      return xar_map_list(
        icons,
        [=](auto c) -> AlVal {
          return xar_t15_cpp_where_term(c, kw, env, stbl_ip, tpset);
        }
      );
    }
  }();
  const auto tpl_hdr = [&]() -> AlVal {
    if (al_is_null(tvars)) {
      return "template <>\n";
    } else if (al_is_null(rterms)) {
      return xar_cpp_fmt_tparams_decl(tvars, nullptr);
    } else {
      return al_cat(xar_cpp_fmt_tparams_decl(tvars, nullptr), "requires (", al_string_join(rterms, " && "), ")\n");
    }
  }();
  const auto ptys = xar_strip_blk_cmts_list(
    xar_cpp_render_type_list(patterns, kw, env, stbl_ip, tpset, nullptr),
    nullptr
  );
  const auto spec_ty = al_cat(tname, "<", al_string_join(ptys, ", "), ">");
  return std::make_tuple(tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap);
}

/// Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct.
// local
[[nodiscard]] std::string xar_t15_cpp_impl_member_proto(auto d, auto env, auto stbl, auto tpset) {
  const auto kw = xar_env_kw(env);
  const auto mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw);
  const auto params = al_head(al_tail(al_tail(d)));
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto mod_ctx = xar_env_to_mod_ctx(env);
  const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body] = xar_split_defun_parts_ev(rest, nullptr);
  const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto [pnames, ptypes, has_rest, _pr, _up, env1] = xar_cpp_bind_params(params, nullptr, env, stbl);
  const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_cpp_body_values_arity(body); });
  const auto ret_ann = [&]() -> AlVal {
    if (al_truthy(has_ret)) {
      return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, tpset);
    } else if (inferred_mv >= int64_t{2}) {
      return xar_cpp_tuple_alval_loop(inferred_mv, nullptr);
    } else {
      return "AlVal";
    }
  }();
  const auto pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, nullptr);
  return al_cat("  [[nodiscard]] static ", ret_ann, " ", mnm, "(", pstr, ");\n");
}

/// Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`.
[[nodiscard]] std::string xar_t15_cpp_impl_decl(auto f, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto [tpl_hdr, spec_ty, _tvars, tpset, stbl_ip, ns_wrap] = xar_t15_cpp_impl_parts(f, env, stbl);
  const auto usings = al_bytes_concat(xar_map_list(
    xar_t15_assocs(f),
    [=](auto a) -> AlVal {
      return al_cat("  using ", xar_cpp_pascal_ident(al_str(al_head(al_tail(a))), kw), " = ", xar_cpp_render_type_tp(al_nth(int64_t{2}, a), kw, env, stbl_ip, tpset), ";\n");
    }
  ));
  const auto protos = al_bytes_concat(xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_t15_cpp_impl_member_proto(d, env, stbl_ip, tpset);
    }
  ));
  const auto blk = al_cat(tpl_hdr, "struct ", spec_ty, " {\n", usings, protos, "};\n\n");
  if (al_is_null(ns_wrap)) {
    return blk;
  } else {
    return al_cat("namespace ", ns_wrap, " {\n\n", blk, "}  // namespace ", ns_wrap, "\n\n");
  }
}

/// Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls.
[[nodiscard]] std::string xar_t15_cpp_collect_impl_decls(auto forms, auto env, auto stbl, auto acc) {
  if (!al_is_pair(forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    return xar_t15_cpp_collect_impl_decls(
      al_tail(forms),
      env,
      stbl,
      al_if((al_truthy(xar_impl_form_p(f)) && xar_t15_impl_p(f, env, stbl)), [&]() { return al_cons(xar_t15_cpp_impl_decl(f, env, stbl), acc); }, [&]() { return acc; })
    );
  }
}

/// Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl.
// local
[[nodiscard]] std::string xar_t15_cpp_impl_member_def(auto d, std::string tpl_hdr, std::string spec_ty, bool is_param, auto env0, auto stbl, auto tpset) {
  const auto kw = xar_env_kw(env0);
  const auto mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw);
  const auto params = al_head(al_tail(al_tail(d)));
  const auto rest = al_tail(al_tail(al_tail(d)));
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto [has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, nullptr);
  const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto [pnames, ptypes, has_rest, param_reqs, _uniq, env1] = xar_cpp_bind_params(params, nullptr, env0, stbl);
  const auto reqs = xar_append_fast(param_reqs, reqs0);
  const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
  const auto want_ps = al_if(al_is_null(params), [&]() { return nullptr; }, [&]() { return xar_cpp_param_raw_set(params, nullptr, AlMap{}); });
  const auto [muts0, used0] = xar_cpp_collect_muts_and_used(body, want_ps, AlMap{}, AlMap{});
  const auto muts = al_if((al_len(al_map_keys(muts0)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return muts0; });
  const auto stbl_in = al_put(al_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts), "__cpp_cur_ret_ty", nullptr);
  const auto stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in);
  const auto stbl_fn = xar_cpp_record_param_lists(pnames, params, nullptr, env1, stbl_fn0);
  const auto inferred_mv = al_if(al_truthy(has_ret), [&]() { return int64_t{0}; }, [&]() { return xar_cpp_body_values_arity(body); });
  const auto multi_ret = al_or(
    al_and(has_ret, [&]() -> AlVal { return xar_cpp_multi_ret_ty_p(ret_ty_expr); }),
    [&]() -> AlVal {
      return (inferred_mv >= int64_t{2});
    }
  );
  const auto ret_ann = [&]() -> AlVal {
    if (al_truthy(has_ret)) {
      return xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset);
    } else if (inferred_mv >= int64_t{2}) {
      return xar_cpp_tuple_alval_loop(inferred_mv, nullptr);
    } else {
      return "AlVal";
    }
  }();
  const auto ret_mode = ((al_equal(ret_ann, "AlVal") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
  const auto stbl_body = al_if(al_equal(ret_mode, "ret-typed"), [&]() { return al_put(stbl_fn, "__cpp_cur_ret_ty", ret_ann); }, [&]() { return al_put(stbl_fn, "__cpp_cur_ret_ty", nullptr); });
  const auto used1 = al_if((al_is_null(want_ps) || al_is_null(reqs)), [&]() { return used0; }, [&]() { return xar_cpp_collect_form_refs_in(reqs, want_ps, used0); });
  const auto used2 = al_if((al_is_null(want_ps) || al_is_null(ens)), [&]() { return used1; }, [&]() { return xar_cpp_collect_form_refs_in(ens, want_ps, used1); });
  const auto used_syms = al_if((al_is_null(want_ps) || al_is_null(decs)), [&]() { return used2; }, [&]() { return xar_cpp_collect_form_refs_in(decs, want_ps, used2); });
  const auto dec_s = xar_cpp_render_contract_comments(decs, "decreases", env1, stbl_fn, nullptr);
  const auto req_s = xar_cpp_render_contract_asserts(reqs, "requires", env1, stbl_fn, nullptr);
  const auto pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, nullptr);
  const auto bstr = xar_cpp_render_stmts(body, ret_mode, int64_t{1}, env1, stbl_body, multi_ret, nullptr);
  const auto hdr_pfx = al_if(is_param, [&]() { return tpl_hdr; }, [&]() { return ""; });
  return al_cat(hdr_pfx, "[[nodiscard]] inline ", ret_ann, " ", spec_ty, "::", mnm, "(", pstr, ") {\n", dec_s, req_s, al_if(al_is_null(ens), [&]() { return ""; }, [&]() { return xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, nullptr); }), bstr, "}\n\n");
}

/// Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization.
[[nodiscard]] std::string xar_t15_cpp_render_impl(auto f, auto env, auto stbl) {
  const auto [tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap] = xar_t15_cpp_impl_parts(f, env, stbl);
  const auto is_param = (!al_is_null(tvars));
  const auto defs = al_bytes_concat(xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_t15_cpp_impl_member_def(
        d,
        tpl_hdr,
        spec_ty,
        al_truthy(is_param),
        env,
        stbl_ip,
        tpset
      );
    }
  ));
  if (al_is_null(ns_wrap)) {
    return defs;
  } else {
    return al_cat("namespace ", ns_wrap, " {\n\n", defs, "}  // namespace ", ns_wrap, "\n\n");
  }
}

/// Render a C++20 call argument list against expected raw Alien types when known.
// local
[[nodiscard]] AlVal xar_t15_cpp_render_typed_args(auto args, auto ftys, auto env, auto stbl, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto ft = al_if(al_is_pair(ftys), [&]() { return al_head(ftys); }, [&]() { return nullptr; });
    const auto rty = al_if(al_is_null(ft), [&]() { return nullptr; }, [&]() { return xar_cpp_render_type(ft, xar_env_kw(env), env, stbl); });
    const auto s = al_if((al_is_str(rty) && (al_len(rty) > int64_t{0})), [&]() { return xar_cpp_render_typed_expr(al_head(args), rty, env, stbl); }, [&]() { return xar_cpp_render_expr(al_head(args), env, stbl); });
    return xar_t15_cpp_render_typed_args(
      al_tail(args),
      al_if(al_is_pair(ftys), [&]() { return al_tail(ftys); }, [&]() { return nullptr; }),
      env,
      stbl,
      al_cons(s, acc)
    );
  }
}

/// Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`.
[[nodiscard]] std::string xar_t15_cpp_render_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto method = al_head(al_tail(args));
  const auto cargs = al_tail(al_tail(args));
  const auto kw = xar_env_kw(env);
  const auto trait = al_head(meta);
  const auto tuple = al_nth(int64_t{2}, meta);
  const auto tname = xar_cpp_trait_name_in(al_str(trait), env, stbl, kw);
  const auto ttys = xar_strip_blk_cmts_list(
    xar_cpp_render_type_list(tuple, kw, env, stbl, nullptr, nullptr),
    nullptr
  );
  const auto raw = xar_key_base(al_str(method));
  const auto mname = xar_cpp_sanitize_ident(raw, kw);
  const auto ftys = xar_t15_nat_method_formal_tys(trait, tuple, raw, env, stbl);
  const auto vals = xar_t15_cpp_render_typed_args(cargs, ftys, env, stbl, nullptr);
  return al_cat(tname, "<", al_string_join(ttys, ", "), ">::", mname, "(", al_string_join(vals, ", "), ")");
}

/// Match a declared return type AST against a rendered C++20 type string to bind template type variables.
// local
[[nodiscard]] AlVal xar_t15_cpp_match_ret_ty(auto pat, std::string actual, auto vset, auto bs) {
  const auto ac = xar_strip_blk_cmts(actual);
  if (al_is_sym(pat) && al_has(vset, al_string_downcase(al_str(pat)))) {
    return al_put(bs, al_string_downcase(al_str(pat)), ac);
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    const auto lb = al_string_find(ac, "<", int64_t{0});
    if ((lb > int64_t{0}) && (al_at(ac, al_fx_sub(al_len(ac), int64_t{1})) == int64_t{62})) {
      return xar_t15_cpp_match_ret_list(
        al_tail(pat),
        xar_cpp_split_targs(al_sub(ac, lb, al_len(ac))),
        vset,
        bs
      );
    } else {
      return bs;
    }
  } else {
    return bs;
  }
}

/// Pairwise match of return-type AST arguments against split C++20 template argument strings.
// local
[[nodiscard]] AlVal xar_t15_cpp_match_ret_list(auto ps, auto as, auto vset, auto bs) {
  if (al_is_pair(ps) && al_is_pair(as)) {
    return xar_t15_cpp_match_ret_list(
      al_tail(ps),
      al_tail(as),
      vset,
      xar_t15_cpp_match_ret_ty(al_head(ps), al_head(as), vset, bs)
    );
  } else {
    return bs;
  }
}

/// Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params.
[[nodiscard]] AlVal xar_t15_cpp_generic_targs(std::string hn, std::string rty_res, auto env, auto stbl) {
  if (al_is_null(stbl) || (!al_is_str(rty_res)) || (al_len(rty_res) == int64_t{0})) {
    return nullptr;
  } else {
    const auto rmap = al_get(stbl, "__cpp_fn_t15_ret");
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    const auto low = al_string_downcase(hn);
    const auto entry = [&]() -> AlVal {
      if (al_is_null(rmap)) {
        return nullptr;
      } else {
        return al_or(
          al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(rmap, al_cat(cm, "/", low)); }),
          [&]() -> AlVal {
            return al_get(rmap, low);
          }
        );
      }
    }();
    if (al_is_null(entry)) {
      return nullptr;
    } else {
      const auto vtps = al_at_c<0>(entry);
      const auto ret_ast = al_at_c<1>(entry);
      const auto vset = xar_tparam_strs_to_set(vtps, AlMap{});
      const auto bs = xar_t15_cpp_match_ret_ty(ret_ast, rty_res, vset, AlMap{});
      const auto resolved = xar_map_list(
        vtps,
        [=](auto v) -> AlVal {
          return al_get(bs, v);
        }
      );
      if (al_truthy(xar_all_p(
        resolved,
        [=](auto x) -> AlVal {
          return (al_is_str(x) && (al_len(x) > int64_t{0}));
        }
      ))) {
        return al_cat("<", al_string_join(resolved, ", "), ">");
      } else {
        return nullptr;
      }
    }
  }
}

/// ---- Shared Swift/Kotlin Wave-T15 Helpers ----
/// Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
// local
[[nodiscard]] int64_t xar_t15_sk_last_dot(std::string s, int64_t i, int64_t n, int64_t best) {
  if (i >= n) {
    return best;
  } else {
    return xar_t15_sk_last_dot(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      ((al_at(s, i) == int64_t{46}) ? i : best)
    );
  }
}

/// Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_sk_split_qual(std::string s) {
  const auto n = al_len(s);
  const auto d = xar_t15_sk_last_dot(s, int64_t{0}, n, int64_t{-1});
  if (d < int64_t{0}) {
    return std::make_tuple("", s);
  } else {
    return std::make_tuple(al_sub(s, int64_t{0}, al_fx_add(d, int64_t{1})), al_sub(s, al_fx_add(d, int64_t{1}), n));
  }
}

/// Join leading witness parameter declarations with an optional rendered user parameter string.
[[nodiscard]] std::string xar_t15_sk_join_params(auto wparams, std::string ustr) {
  if (al_is_null(wparams)) {
    return ustr;
  } else if (al_len(ustr) == int64_t{0}) {
    return al_string_join(wparams, ", ");
  } else {
    return al_cat(al_string_join(wparams, ", "), ", ", ustr);
  }
}

/// Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`.
// local
[[nodiscard]] std::string xar_t15_sk_trim_trail_nl(std::string s) {
  const auto n = al_len(s);
  if ((n >= int64_t{2}) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) &&
    (al_at(s, al_fx_sub(n, int64_t{2})) == int64_t{10})) {
    return al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1}));
  } else {
    return s;
  }
}

/// Count non-equality trait constraints in a `:where` tail to size witness names cleanly.
// local
[[nodiscard]] int64_t xar_t15_sk_count_where_traits(auto cs, int64_t acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else if (al_eq(al_head(al_head(cs)), al_sym("="))) {
    return xar_t15_sk_count_where_traits(al_tail(cs), acc);
  } else {
    return xar_t15_sk_count_where_traits(al_tail(cs), al_fx_add(acc, int64_t{1}));
  }
}

/// Collect lowercased raw parameter names of a function so witness value params never shadow them.
// local
[[nodiscard]] AlMap xar_t15_sk_raw_param_set(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return al_narrow<AlMap>(acc);
  } else if (al_is_sym(al_head(params)) &&
    al_equal(al_string_downcase(al_str(al_head(params))), "&rest")) {
    return xar_t15_sk_raw_param_set(al_tail(params), acc);
  } else {
    const auto [psym, _ht, _ty, _hp, _pr] = xar_split_typed_param(al_head(params));
    return xar_t15_sk_raw_param_set(
      al_tail(params),
      al_if(al_is_sym(psym), [&]() { return al_put(acc, al_string_downcase(al_str(psym)), true); }, [&]() { return acc; })
    );
  }
}

/// Pick the first numbered candidate `<base><k>` absent from `taken`.
// local
[[nodiscard]] std::string xar_t15_sk_fresh_num(std::string base, int64_t k, auto taken) {
  const auto cand = al_cat(base, al_str(k));
  if (al_has(taken, cand)) {
    return xar_t15_sk_fresh_num(base, al_fx_add(k, int64_t{1}), taken);
  } else {
    return cand;
  }
}

/// Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`).
// local
[[nodiscard]] std::string xar_t15_sk_fresh_w(std::string base, int64_t wi, int64_t nw, auto taken) {
  if ((nw == int64_t{1}) && (!(al_has(taken, base)))) {
    return base;
  } else {
    return xar_t15_sk_fresh_num(base, wi, taken);
  }
}

/// Compare two raw Alien type ASTs structurally with case-insensitive symbol matching.
// local
[[nodiscard]] bool xar_t15_sk_ty_eq_p(auto a, auto b) {
  if (al_is_sym(a) && al_is_sym(b)) {
    return al_equal(al_string_downcase(al_str(a)), al_string_downcase(al_str(b)));
  } else if (al_is_pair(a) && al_is_pair(b)) {
    return (xar_t15_sk_ty_eq_p(al_head(a), al_head(b)) && xar_t15_sk_ty_eq_p(al_tail(a), al_tail(b)));
  } else {
    return al_equal(a, b);
  }
}

/// Collect `(= proj target)` equality pairs from a `:where` constraint list.
// local
[[nodiscard]] AlVal xar_t15_sk_collect_eqs(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(cs)) &&
    al_eq(al_head(al_head(cs)), al_sym("=")) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_is_pair(al_tail(al_tail(al_head(cs))))) {
    return xar_t15_sk_collect_eqs(
      al_tail(cs),
      al_cons(al_cons(al_head(al_tail(al_head(cs))), al_nth(int64_t{2}, al_head(cs))), acc)
    );
  } else {
    return xar_t15_sk_collect_eqs(al_tail(cs), acc);
  }
}

/// Look up an equality constraint binding for projection AST `ty`, or return `nil`.
// local
[[nodiscard]] AlVal xar_t15_sk_find_eq(auto ty, auto eqs) {
  if (!al_is_pair(eqs)) {
    return nullptr;
  } else if (xar_t15_sk_ty_eq_p(ty, al_head(al_head(eqs)))) {
    return al_tail(al_head(eqs));
  } else {
    return xar_t15_sk_find_eq(ty, al_tail(eqs));
  }
}

/// Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins).
[[nodiscard]] AlVal xar_t15_sk_merge_tpset(auto outer, auto inner) {
  if (al_is_null(outer)) {
    return inner;
  } else if (al_is_null(inner)) {
    return outer;
  } else {
    return xar_merge_map(outer, inner);
  }
}

/// Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`.
[[nodiscard]] AlVal xar_t15_sk_bind_var_ty(auto stbl, auto sym, auto has_ty, auto ty, auto rhs) {
  if (al_is_null(stbl) || (!al_is_sym(sym)) || al_equal(al_str(sym), "_")) {
    return stbl;
  } else {
    const auto ity = al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return xar_t15_infer(rhs, stbl); });
    const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
    return al_put(stbl, "__cur_var_tys", al_put(vt, al_string_downcase(al_str(sym)), ity));
  }
}

/// Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases.
[[nodiscard]] AlVal xar_t15_sk_record_field_for(auto m_expr, auto k_expr, auto env, auto stbl) {
  if (!(al_is_pair(k_expr) &&
    al_eq(al_head(k_expr), al_sym("quote")) &&
    al_is_pair(al_tail(k_expr)) &&
    al_is_sym(al_head(al_tail(k_expr))) &&
    al_string_eq_at(al_str(al_head(al_tail(k_expr))), int64_t{0}, ":"))) {
    return nullptr;
  } else {
    const auto mty0 = xar_t15_infer(m_expr, stbl);
    const auto mty = al_if((al_truthy(stbl) && al_is_sym(mty0)), [&]() { return xar_expand_ty_alias(mty0, env, stbl, int64_t{8}); }, [&]() { return mty0; });
    const auto rinfo = al_if(al_is_null(mty), [&]() { return nullptr; }, [&]() { return xar_t15_record_info(mty, env, stbl); });
    if (al_is_null(rinfo)) {
      return nullptr;
    } else {
      return xar_t15_record_field(rinfo, al_head(al_tail(k_expr)));
    }
  }
}

/// Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist.
// local
[[nodiscard]] std::string xar_t15_sk_supers_cmt(auto supers, std::string pad) {
  if (al_is_null(supers)) {
    return "";
  } else {
    const auto items = xar_map_list(
      supers,
      [=](auto s) -> AlVal {
        return al_cat(al_str(al_head(s)), "(", al_string_join(xar_map_list(
          al_tail(s),
          [=](auto x) -> AlVal {
            return al_str(x);
          }
        ), ", "), ")");
      }
    );
    return al_cat(pad, "// supertraits: ", xar_sanitize_comment(al_string_join(items, ", "), nullptr), "\n");
  }
}

/// Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`.
// local
[[nodiscard]] AlVal xar_t15_sk_find_assoc_entry(std::string alow, auto entries) {
  if (!al_is_pair(entries)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(entries))))), alow)) {
    return al_head(entries);
  } else {
    return xar_t15_sk_find_assoc_entry(alow, al_tail(entries));
  }
}

/// Order an impl's associated type bindings to match its trait's declaration order.
// local
[[nodiscard]] AlVal xar_t15_sk_ordered_assocs(auto tf, auto impl_assocs) {
  const auto decls = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_t15_assocs(tf); });
  if (al_is_null(decls)) {
    return impl_assocs;
  } else {
    return xar_t15_sk_order_assocs_loop(decls, impl_assocs, nullptr);
  }
}

/// Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`.
// local
[[nodiscard]] AlVal xar_t15_sk_order_assocs_loop(auto decls, auto impl_assocs, auto acc) {
  if (!al_is_pair(decls)) {
    return al_reverse(acc);
  } else {
    const auto hit = xar_t15_sk_find_assoc_entry(
      al_string_downcase(al_str(al_head(al_tail(al_head(decls))))),
      impl_assocs
    );
    return xar_t15_sk_order_assocs_loop(
      al_tail(decls),
      impl_assocs,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(hit, acc); })
    );
  }
}

/// Seed a set map from a list of string keys.
// local
[[nodiscard]] AlMap xar_t15_sk_str_set(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_narrow<AlMap>(acc);
  } else {
    return xar_t15_sk_str_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one.
// local
[[nodiscard]] std::string xar_t15_sk_method_mod_pfx(auto method, std::string lang, auto env, auto kw) {
  if (!al_is_sym(method)) {
    return "";
  } else {
    const auto ms = al_str(method);
    const auto sl = xar_last_slash_loop(ms, int64_t{0}, al_len(ms), int64_t{-1});
    if (sl <= int64_t{0}) {
      return "";
    } else {
      const auto mlow = al_string_downcase(al_sub(ms, int64_t{0}, sl));
      const auto cm = xar_env_curmod(env);
      if ((!al_is_null(cm)) && al_equal(cm, mlow)) {
        return "";
      } else {
        return al_cat(al_if(al_equal(lang, "swift"), [&]() { return xar_sw_mod_ns(mlow, kw); }, [&]() { return xar_kt_mod_ns(mlow, kw); }), ".");
      }
    }
  }
}

/// Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`).
// local
[[nodiscard]] AlVal xar_t15_sk_cons_sym(auto c) {
  if (al_is_pair(c)) {
    return al_head(c);
  } else {
    return c;
  }
}

/// Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained.
// local
[[nodiscard]] std::string xar_t15_sk_requires_cmt(auto cons_list, auto tpset, std::string pad) {
  const auto parts = xar_t15_sk_req_parts(cons_list, tpset, nullptr);
  if (al_is_null(parts)) {
    return "";
  } else {
    return al_cat(pad, "// requires: ", xar_sanitize_comment(al_string_join(parts, ", "), nullptr), "\n");
  }
}

/// Collect `A: Show` constraint strings from a parameterized impl's constraint list.
// local
[[nodiscard]] AlVal xar_t15_sk_req_parts(auto cs, auto tpset, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && al_is_pair(al_tail(c))) {
      const auto tv = al_map_get_or(tpset, al_string_downcase(al_str(al_head(c))), al_str(al_head(c)));
      const auto bs = al_string_join(xar_map_list(
        al_tail(c),
        [=](auto b) -> AlVal {
          return al_str(b);
        }
      ), " & ");
      return xar_t15_sk_req_parts(al_tail(cs), tpset, al_cons(al_cat(tv, ": ", bs), acc));
    } else {
      return xar_t15_sk_req_parts(al_tail(cs), tpset, acc);
    }
  }
}

/// ---- Swift Wave-T15 Support ----
/// Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
[[nodiscard]] AlVal xar_t15_sw_record_get(auto m_expr, auto k_expr, auto env, auto stbl) {
  const auto fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
  if (al_is_null(fld)) {
    return nullptr;
  } else {
    const auto opt = xar_t15_record_optional_p(fld);
    const auto fty = xar_t15_record_field_type(fld);
    const auto is_opt_ty = xar_ty_opt_p(fty);
    const auto bty = al_if(al_truthy(is_opt_ty), [&]() { return al_head(al_tail(fty)); }, [&]() { return fty; });
    const auto rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, nullptr));
    const auto recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl));
    const auto ks = xar_sw_render_expr(k_expr, env, stbl);
    const auto base = al_cat(recv, "[", ks, "]");
    if (al_equal(rty, "Any") || al_equal(rty, "Any?")) {
      return base;
    } else if (al_truthy(opt) || al_truthy(is_opt_ty)) {
      return al_cat("(", base, " as? ", rty, ")");
    } else {
      return al_cat("(", base, " as! ", rty, ")");
    }
  }
}

/// Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`.
[[nodiscard]] AlVal xar_t15_sw_record_get_or(auto m_expr, auto k_expr, auto d_expr, auto env, auto stbl) {
  const auto fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
  if (al_is_null(fld)) {
    return nullptr;
  } else {
    const auto fty = xar_t15_record_field_type(fld);
    const auto is_opt_ty = xar_ty_opt_p(fty);
    const auto bty = al_if(al_truthy(is_opt_ty), [&]() { return al_head(al_tail(fty)); }, [&]() { return fty; });
    const auto rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, nullptr));
    const auto recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl));
    const auto ks = xar_sw_render_expr(k_expr, env, stbl);
    const auto ds = xar_sw_render_expr(d_expr, env, stbl);
    if (al_equal(rty, "Any") || al_equal(rty, "Any?")) {
      return nullptr;
    } else if (al_truthy(is_opt_ty)) {
      return al_cat("(", recv, ".index(forKey: ", ks, ") != nil ? (", recv, "[", ks, "] as? ", rty, ") : ", ds, ")");
    } else {
      return al_cat("(", recv, "[", ks, "] as? ", rty, " ?\? ", ds, ")");
    }
  }
}

/// Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix.
// local
[[nodiscard]] std::string xar_t15_sw_witness_name(auto trait, auto patterns, bool is_param, bool decl_p, auto method, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto bare_tr = al_sym(xar_key_base(al_str(trait)));
  const auto tqual = xar_sw_lookup_pascal(al_str(trait), env, stbl, kw);
  const auto raw = xar_t15_witness_raw(bare_tr, patterns);
  const auto [mpfx0, bare] = xar_t15_sk_split_qual(tqual);
  const auto mpfx = [&]() -> AlVal {
    if (decl_p) {
      return "";
    } else if (al_len(mpfx0) > int64_t{0}) {
      return mpfx0;
    } else {
      return xar_t15_sk_method_mod_pfx(method, "swift", env, kw);
    }
  }();
  if (is_param) {
    return al_cat(mpfx, xar_sw_pascal_ident(raw, kw));
  } else {
    const auto plen = al_len(xar_label_ident(al_str(bare_tr)));
    const auto suf = al_if((plen < al_len(raw)), [&]() { return al_sub(raw, plen, al_len(raw)); }, [&]() { return ""; });
    return al_cat(mpfx, bare, suf);
  }
}

/// Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`).
// local
[[nodiscard]] std::string xar_t15_sw_witness_type(auto trait, auto patterns, auto impl_types, auto method, auto env, auto stbl) {
  const auto base = xar_t15_sw_witness_name(
    trait,
    patterns,
    al_is_pair(impl_types),
    false,
    method,
    env,
    stbl
  );
  if (al_is_pair(impl_types)) {
    const auto targs = xar_sw_render_type_list(impl_types, xar_env_kw(env), env, stbl, nullptr, nullptr);
    return al_cat(base, "<", al_string_join(targs, ", "), ">");
  } else {
    return base;
  }
}

/// Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`.
// local
[[nodiscard]] AlVal xar_t15_sw_match_witness(auto wlist, std::string owner, auto proj_args, auto exact_only) {
  if (!al_is_pair(wlist)) {
    return nullptr;
  } else {
    const auto w = al_head(wlist);
    const auto wkey = al_at_c<1>(w);
    const auto same_tr = (al_equal(wkey, owner) || al_equal(xar_key_base(wkey), xar_key_base(owner)));
    if (al_truthy(same_tr) &&
      ((!al_truthy(exact_only)) || xar_t15_sk_ty_eq_p(al_at_c<2>(w), proj_args))) {
      return al_at_c<0>(w);
    } else {
      return xar_t15_sw_match_witness(al_tail(wlist), owner, proj_args, exact_only);
    }
  }
}

/// Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope).
[[nodiscard]] std::string xar_t15_sw_render_projection(auto ty, auto kw, [[maybe_unused]] auto env, auto stbl, auto eff_tp) {
  const auto alow = xar_key_base(al_string_downcase(al_str(al_head(ty))));
  const auto apas = xar_sw_pascal_ident(xar_key_base(al_str(al_head(ty))), kw);
  if ((!al_is_null(eff_tp)) && al_has(eff_tp, alow)) {
    return al_narrow<std::string>(al_get(eff_tp, alow));
  } else {
    const auto owner = xar_t15_projection_trait(ty, stbl);
    const auto okey = al_if(al_is_null(owner), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(owner)); });
    const auto wlist = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__sw_t15_wlist"); });
    const auto hit = al_or(
      xar_t15_sw_match_witness(wlist, okey, al_tail(ty), true),
      [&]() -> AlVal {
        return xar_t15_sw_match_witness(wlist, okey, al_tail(ty), nullptr);
      }
    );
    if (!al_is_null(hit)) {
      return al_cat(hit, ".", apas);
    } else {
      return xar_t15_projection_param(ty);
    }
  }
}

/// Emit `associatedtype` lines for a Swift T15 protocol's own type parameters.
// local
[[nodiscard]] std::string xar_t15_sw_tp_assoc_lines(auto tvars, int64_t lvl, auto acc) {
  if (!al_is_pair(tvars)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_t15_sw_tp_assoc_lines(
      al_tail(tvars),
      lvl,
      al_cons(al_cat(xar_sw_indent(lvl), "associatedtype ", al_head(tvars), "\n"), acc)
    );
  }
}

/// Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries.
// local
[[nodiscard]] std::string xar_t15_sw_assoc_lines(auto assocs, int64_t lvl, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(assocs);
    const auto aname = xar_sw_pascal_ident(al_str(al_head(al_tail(a))), kw);
    const auto bs = xar_map_list(
      al_tail(al_tail(a)),
      [=](auto b) -> AlVal {
        return xar_sw_lookup_pascal(al_str(b), env, stbl, kw);
      }
    );
    const auto bsuf = al_if(al_is_null(bs), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(bs, " & ")); });
    return xar_t15_sw_assoc_lines(
      al_tail(assocs),
      lvl,
      env,
      stbl,
      kw,
      al_cons(al_cat(xar_sw_indent(lvl), "associatedtype ", aname, bsuf, "\n"), acc)
    );
  }
}

/// Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures.
// local
[[nodiscard]] AlMap xar_t15_sw_bind_assocs_tp(auto assocs, auto kw, auto tpset) {
  if (!al_is_pair(assocs)) {
    return al_narrow<AlMap>(tpset);
  } else {
    const auto nm = al_str(al_head(al_tail(al_head(assocs))));
    const auto apas = xar_sw_pascal_ident(nm, kw);
    return xar_t15_sw_bind_assocs_tp(
      al_tail(assocs),
      kw,
      al_put(tpset, al_string_downcase(nm), apas)
    );
  }
}

/// Render `static func` requirement lines for a Swift T15 witness protocol.
// local
[[nodiscard]] std::string xar_t15_sw_trait_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto [pn, pt, _hr, _pr, _uq, _e2] = xar_sw_bind_params(params, nullptr, env, stbl);
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_sw_render_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "Any"; });
    return xar_t15_sw_trait_methods(
      al_tail(ms),
      lvl,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(xar_sw_indent(lvl), "static func ", xar_sw_sanitize_ident(mraw, kw), "(", xar_sw_fmt_fn_params(pn, pt, nullptr, nullptr), ") -> ", rty, "\n"), acc)
    );
  }
}

/// Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`.
[[nodiscard]] std::string xar_t15_sw_render_trait(auto f, int64_t lvl, auto env, auto stbl) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto pad = xar_sw_indent(lvl);
  const auto tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
  const auto tps = xar_tparam_strs(xar_t15_trait_params(f), nullptr);
  const auto assocs = xar_t15_assocs(f);
  const auto scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad);
  const auto [tvars, tpset0] = xar_disambig_tparams(tps, kw, true);
  const auto tpset = xar_t15_sw_bind_assocs_tp(
    assocs,
    kw,
    al_if(al_is_null(tpset0), [&]() { return AlMap{}; }, [&]() { return tpset0; })
  );
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto blvl = al_fx_add(lvl, int64_t{1});
  return al_cat(scmt, pad, "protocol ", tname, " {\n", xar_t15_sw_tp_assoc_lines(tvars, blvl, nullptr), xar_t15_sw_assoc_lines(assocs, blvl, env, stbl, kw, nullptr), xar_t15_sw_trait_methods(xar_trait_methods(f), blvl, env, stbl_tp, kw, tpset, nullptr), pad, "}\n\n");
}

/// Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`).
// local
[[nodiscard]] AlVal xar_t15_sw_filter_proto_bounds(auto bs, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(bs)) {
    return al_reverse(acc);
  } else {
    const auto braw = al_str(al_head(bs));
    const auto tf = xar_trait_form_of(xar_resolve_trait_key_env(braw, env, stbl), stbl);
    return xar_t15_sw_filter_proto_bounds(
      al_tail(bs),
      env,
      stbl,
      kw,
      al_if(((!al_is_null(tf)) && xar_t15_trait_p(tf)), [&]() { return acc; }, [&]() { return al_cons(xar_sw_lookup_pascal(braw, env, stbl, kw), acc); })
    );
  }
}

/// Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_sw_impl_tparams_loop(auto cs, auto taken, auto kw, auto env, auto stbl, auto acc_d, auto acc_tp) {
  if (!al_is_pair(cs)) {
    return std::make_tuple(al_reverse(acc_d), acc_tp);
  } else {
    const auto c = al_head(cs);
    const auto low = al_string_downcase(al_str(xar_t15_sk_cons_sym(c)));
    const auto base = xar_sw_pascal_ident(low, kw);
    const auto tv = al_if(al_has(taken, base), [&]() { return xar_tparam_fresh(base, int64_t{2}, taken); }, [&]() { return base; });
    const auto bs = al_if((al_is_pair(c) && al_is_pair(al_tail(c))), [&]() { return xar_t15_sw_filter_proto_bounds(al_tail(c), env, stbl, kw, nullptr); }, [&]() { return nullptr; });
    const auto decl = al_if(al_is_null(bs), [&]() { return tv; }, [&]() { return al_cat(tv, ": ", al_string_join(bs, " & ")); });
    return xar_t15_sw_impl_tparams_loop(
      al_tail(cs),
      al_put(taken, tv, true),
      kw,
      env,
      stbl,
      al_cons(decl, acc_d),
      al_put(acc_tp, low, tv)
    );
  }
}

/// Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types.
// local
[[nodiscard]] std::string xar_t15_sw_typealias_lines(auto anames, auto tys, int64_t lvl, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if ((!al_is_pair(anames)) || (!al_is_pair(tys))) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rhs = xar_sw_render_type_tp(al_head(tys), kw, env, stbl, tpset);
    return xar_t15_sw_typealias_lines(
      al_tail(anames),
      al_tail(tys),
      lvl,
      kw,
      env,
      stbl,
      tpset,
      al_cons(al_cat(xar_sw_indent(lvl), "typealias ", al_head(anames), " = ", rhs, "\n"), acc)
    );
  }
}

/// Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings.
// local
[[nodiscard]] std::string xar_t15_sw_assoc_bindings(auto assocs, int64_t lvl, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(assocs);
    const auto aname = xar_sw_pascal_ident(al_str(al_head(al_tail(a))), kw);
    const auto rhs = xar_sw_render_type_tp(al_nth(int64_t{2}, a), kw, env, stbl, tpset);
    return xar_t15_sw_assoc_bindings(
      al_tail(assocs),
      lvl,
      kw,
      env,
      stbl,
      tpset,
      al_cons(al_cat(xar_sw_indent(lvl), "typealias ", aname, " = ", rhs, "\n"), acc)
    );
  }
}

/// Render each method of a Swift T15 witness `enum`/`struct` as a `static func`.
// local
[[nodiscard]] std::string xar_t15_sw_impl_methods(auto ds, int64_t lvl, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ds)) {
    return xar_t15_sk_trim_trail_nl(al_bytes_concat(al_reverse(acc)));
  } else {
    return xar_t15_sw_impl_methods(
      al_tail(ds),
      lvl,
      env,
      stbl,
      al_cons(xar_sw_render_defun_env(al_head(ds), "pub", lvl, true, env, stbl), acc)
    );
  }
}

/// Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized).
[[nodiscard]] std::string xar_t15_sw_render_impl(auto f, int64_t lvl, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto pad = xar_sw_indent(lvl);
  const auto trait_sym = xar_t15_impl_trait(f);
  const auto tname = xar_sw_lookup_pascal(al_str(trait_sym), env, stbl, kw);
  const auto tf = xar_trait_form_of(xar_resolve_trait_key_env(al_str(trait_sym), env, stbl), stbl);
  const auto impl_tys = xar_t15_impl_types(f);
  const auto cons_list = xar_impl_cons(f);
  const auto is_param = al_is_pair(cons_list);
  const auto wname = xar_t15_sw_witness_name(
    trait_sym,
    impl_tys,
    al_truthy(is_param),
    true,
    nullptr,
    env,
    stbl
  );
  const auto tf_tps = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_tparam_strs(xar_t15_trait_params(tf), nullptr); });
  const auto assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f));
  const auto blvl = al_fx_add(lvl, int64_t{1});
  const auto [proto_tvs, _ptm] = xar_disambig_tparams(tf_tps, kw, true);
  const auto taken0 = xar_t15_sk_str_set(
    xar_append_fast(
      proto_tvs,
      xar_map_list(
        assocs,
        [=](auto a) -> AlVal {
          return xar_sw_pascal_ident(al_str(al_head(al_tail(a))), kw);
        }
      )
    ),
    AlMap{}
  );
  const auto [idecls, impl_tp] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(is_param)) {
      return xar_t15_sw_impl_tparams_loop(cons_list, taken0, kw, env, stbl, nullptr, AlMap{});
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  }();
  const auto tdecl = al_if(al_is_null(idecls), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(idecls, ", "), ">"); });
  const auto kw_decl = (al_truthy(is_param) ? "struct " : "enum ");
  const auto stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
  return al_cat(pad, kw_decl, wname, tdecl, ": ", tname, " {\n", xar_t15_sw_typealias_lines(
    proto_tvs,
    impl_tys,
    blvl,
    kw,
    env,
    stbl_im,
    impl_tp,
    nullptr
  ), xar_t15_sw_assoc_bindings(assocs, blvl, kw, env, stbl_im, impl_tp, nullptr), xar_t15_sw_impl_methods(xar_impl_members(f), blvl, env, stbl_im, nullptr), pad, "}\n\n");
}

/// Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args.
// local
[[nodiscard]] AlVal xar_t15_sw_where_trait_eqs(std::string wname, auto proto_tvs, auto cargs, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if ((!al_is_pair(proto_tvs)) || (!al_is_pair(cargs))) {
    return al_reverse(acc);
  } else {
    const auto rhs = xar_sw_render_type_tp(al_head(cargs), kw, env, stbl, tpset);
    return xar_t15_sw_where_trait_eqs(
      wname,
      al_tail(proto_tvs),
      al_tail(cargs),
      kw,
      env,
      stbl,
      tpset,
      al_cons(al_cat(wname, ".", al_head(proto_tvs), " == ", rhs), acc)
    );
  }
}

/// Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_t15_sw_prep_where_loop(auto cs, int64_t wi, int64_t nw, auto taken_t, auto taken_v, auto tpset, auto env, auto stbl, auto wtps, auto wps, auto wcls, auto dmap, auto wlist) {
  if (!al_is_pair(cs)) {
    return std::make_tuple(al_reverse(wtps), al_reverse(wps), al_reverse(wcls), dmap, al_reverse(wlist));
  } else {
    const auto c = al_head(cs);
    if (al_eq(al_head(c), al_sym("="))) {
      return xar_t15_sw_prep_where_loop(
        al_tail(cs),
        wi,
        nw,
        taken_t,
        taken_v,
        tpset,
        env,
        stbl,
        wtps,
        wps,
        wcls,
        dmap,
        wlist
      );
    } else {
      const auto kw = xar_env_kw(env);
      const auto traw = al_str(al_head(c));
      const auto pname = xar_sw_lookup_pascal(traw, env, stbl, kw);
      const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
      const auto tf = xar_trait_form_of(tkey, stbl);
      const auto wty = xar_t15_sk_fresh_w("W", wi, nw, taken_t);
      const auto wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v);
      const auto tf_tps = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_tparam_strs(xar_t15_trait_params(tf), nullptr); });
      const auto [proto_tvs, _ptm] = xar_disambig_tparams(tf_tps, kw, true);
      const auto eqs = xar_t15_sw_where_trait_eqs(wty, proto_tvs, al_tail(c), kw, env, stbl, tpset, nullptr);
      const auto wcls2 = xar_rev_append(eqs, wcls);
      const auto dmap2 = al_put(dmap, al_cat("__xar_w", al_str(wi)), std::vector<AlVal>{wty, wval});
      const auto wlist2 = al_cons(std::vector<AlVal>{wty, tkey, al_tail(c)}, wlist);
      return xar_t15_sw_prep_where_loop(
        al_tail(cs),
        al_fx_add(wi, int64_t{1}),
        nw,
        al_put(taken_t, wty, true),
        al_put(taken_v, wval, true),
        tpset,
        env,
        stbl,
        al_cons(al_cat(wty, ": ", pname), wtps),
        al_cons(al_cat("_ ", wval, ": ", wty, ".Type"), wps),
        wcls2,
        dmap2,
        wlist2
      );
    }
  }
}

/// Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list.
// local
[[nodiscard]] AlVal xar_t15_sw_eq_clauses(auto eqs, auto kw, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(eqs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(eqs);
    const auto ls = xar_sw_render_type_tp(al_head(p), kw, env, stbl, tpset);
    const auto rs = xar_sw_render_type_tp(al_tail(p), kw, env, stbl, tpset);
    return xar_t15_sw_eq_clauses(
      al_tail(eqs),
      kw,
      env,
      stbl,
      tpset,
      al_cons(al_cat(ls, " == ", rs), acc)
    );
  }
}

/// Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_t15_sw_prep_where(auto where_cs, auto tvars, auto raw_params, auto tpset, auto env, auto stbl) {
  if (al_is_null(where_cs)) {
    return std::make_tuple(tvars, nullptr, "", stbl);
  } else {
    const auto nw = xar_t15_sk_count_where_traits(where_cs, int64_t{0});
    const auto taken_t = xar_t15_sk_str_set(tvars, AlMap{});
    const auto taken_v = xar_t15_sk_raw_param_set(raw_params, AlMap{});
    const auto [wtps, wps, wcls0, dmap, wlist] = xar_t15_sw_prep_where_loop(
      where_cs,
      int64_t{0},
      nw,
      taken_t,
      taken_v,
      tpset,
      env,
      stbl,
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      nullptr
    );
    const auto stbl_w = al_put(al_put(stbl, "__sw_t15_dict_map", dmap), "__sw_t15_wlist", wlist);
    const auto eqs = xar_t15_sk_collect_eqs(where_cs, nullptr);
    const auto eq_cls = xar_t15_sw_eq_clauses(eqs, xar_env_kw(env), env, stbl_w, tpset, nullptr);
    const auto all_cls = xar_append_fast(wcls0, eq_cls);
    const auto wstr = al_if(al_is_null(all_cls), [&]() { return ""; }, [&]() { return al_cat(" where ", al_string_join(all_cls, ", ")); });
    return std::make_tuple(xar_append_fast(tvars, wtps), wps, wstr, stbl_w);
  }
}

/// Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`).
[[nodiscard]] std::string xar_t15_sw_render_call(auto args, auto env, auto stbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return "nil";
  } else {
    const auto info = al_head(args);
    const auto method = al_head(al_tail(args));
    const auto cargs = xar_sw_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
    const auto kw = xar_env_kw(env);
    const auto mname = xar_sw_sanitize_ident(xar_key_base(al_str(method)), kw);
    const auto dict = al_nth(int64_t{4}, info);
    const auto dmap = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__sw_t15_dict_map"); });
    const auto recv = [&]() -> AlVal {
      if (!al_is_null(dict)) {
        const auto hit = al_if(al_is_null(dmap), [&]() { return nullptr; }, [&]() { return al_get(dmap, al_str(dict)); });
        if (!al_is_null(hit)) {
          return al_at_c<0>(hit);
        } else {
          return xar_sw_pascal_ident(al_str(dict), kw);
        }
      } else {
        return xar_t15_sw_witness_type(
          al_nth(int64_t{0}, info),
          al_nth(int64_t{1}, info),
          al_nth(int64_t{3}, info),
          method,
          env,
          stbl
        );
      }
    }();
    return xar_fmt_delim(al_cat(recv, ".", mname, "("), ")", cargs, "    ", nullptr, int64_t{96});
  }
}

/// Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`).
// local
[[nodiscard]] std::string xar_t15_sw_witness_arg(auto wi, auto fn, auto env, auto stbl) {
  const auto dict = al_nth(int64_t{4}, wi);
  const auto dmap = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__sw_t15_dict_map"); });
  if (!al_is_null(dict)) {
    const auto hit = al_if(al_is_null(dmap), [&]() { return nullptr; }, [&]() { return al_get(dmap, al_str(dict)); });
    if (!al_is_null(hit)) {
      return al_at_c<1>(hit);
    } else {
      return xar_sw_sanitize_ident(al_str(dict), xar_env_kw(env));
    }
  } else {
    return al_cat(xar_t15_sw_witness_type(
      al_nth(int64_t{0}, wi),
      al_nth(int64_t{1}, wi),
      al_nth(int64_t{3}, wi),
      fn,
      env,
      stbl
    ), ".self");
  }
}

/// Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments.
[[nodiscard]] std::string xar_t15_sw_render_generic_call(auto args, auto env, auto stbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return "nil";
  } else {
    const auto fn = al_head(args);
    const auto infos = al_head(al_tail(args));
    const auto wargs = xar_map_list(
      infos,
      [=](auto wi) -> AlVal {
        return xar_t15_sw_witness_arg(wi, fn, env, stbl);
      }
    );
    const auto uargs = xar_sw_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
    const auto fname = xar_sw_env_lookup(al_str(fn), env, stbl);
    return xar_fmt_delim(
      al_cat(fname, "("),
      ")",
      xar_append_fast(wargs, uargs),
      "    ",
      nullptr,
      int64_t{96}
    );
  }
}

/// ---- Kotlin Wave-T15 Support ----
/// Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
[[nodiscard]] bool xar_t15_kt_len_call_p(auto expr) {
  return (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    (xar_proper_list_len(al_tail(expr)) == int64_t{1}) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_str(al_head(expr));
      return (al_equal(hn, "len") ||
        al_equal(hn, "string-length") ||
        al_equal(hn, "vec-len") ||
        al_equal(hn, "map-len") ||
        al_equal(hn, "length") ||
        al_equal(hn, "i64-vec-len") ||
        al_equal(hn, "f64-vec-len") ||
        al_equal(hn, "i32-vec-len") ||
        al_equal(hn, "f32-vec-len") ||
        al_equal(hn, "u8-vec-len"));
    }()));
}

/// Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`.
[[nodiscard]] AlVal xar_t15_kt_record_get(auto m_expr, auto k_expr, auto env, auto stbl) {
  const auto fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
  if (al_is_null(fld)) {
    return nullptr;
  } else {
    const auto opt = xar_t15_record_optional_p(fld);
    const auto fty = xar_t15_record_field_type(fld);
    const auto is_opt_ty = xar_ty_opt_p(fty);
    const auto bty = al_if(al_truthy(is_opt_ty), [&]() { return al_head(al_tail(fty)); }, [&]() { return fty; });
    const auto rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, nullptr));
    const auto recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl));
    const auto ks = xar_kt_render_expr(k_expr, env, stbl);
    const auto base = al_cat(recv, "[", ks, "]");
    if (al_equal(rty, "Any") || al_equal(rty, "Any?")) {
      return base;
    } else if (al_truthy(opt) || al_truthy(is_opt_ty)) {
      return al_cat("(", base, " as? ", rty, ")");
    } else {
      return al_cat("(", base, " as ", rty, ")");
    }
  }
}

/// Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`.
[[nodiscard]] AlVal xar_t15_kt_record_get_or(auto m_expr, auto k_expr, auto d_expr, auto env, auto stbl) {
  const auto fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
  if (al_is_null(fld)) {
    return nullptr;
  } else {
    const auto fty = xar_t15_record_field_type(fld);
    const auto is_opt_ty = xar_ty_opt_p(fty);
    const auto bty = al_if(al_truthy(is_opt_ty), [&]() { return al_head(al_tail(fty)); }, [&]() { return fty; });
    const auto rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, nullptr));
    const auto recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl));
    const auto ks = xar_kt_render_expr(k_expr, env, stbl);
    const auto ds = xar_kt_render_expr(d_expr, env, stbl);
    if (al_equal(rty, "Any") || al_equal(rty, "Any?")) {
      return nullptr;
    } else if (al_truthy(is_opt_ty)) {
      return al_cat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as? ", rty, ") else ", ds, ")");
    } else {
      return al_cat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as ", rty, ") else ", ds, ")");
    }
  }
}

/// Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix.
// local
[[nodiscard]] std::string xar_t15_kt_witness_name(auto trait, auto patterns, bool decl_p, auto method, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto bare_tr = al_sym(xar_key_base(al_str(trait)));
  const auto tqual = xar_kt_lookup_pascal(al_str(trait), env, stbl, kw);
  const auto raw = xar_t15_witness_raw(bare_tr, patterns);
  const auto [mpfx0, _bare] = xar_t15_sk_split_qual(tqual);
  const auto mpfx = [&]() -> AlVal {
    if (decl_p) {
      return "";
    } else if (al_len(mpfx0) > int64_t{0}) {
      return mpfx0;
    } else {
      return xar_t15_sk_method_mod_pfx(method, "kotlin", env, kw);
    }
  }();
  return al_cat(mpfx, xar_kt_pascal_ident(raw, kw));
}

/// Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`).
// local
[[nodiscard]] std::string xar_t15_kt_witness_expr(auto wi, auto method, auto env, auto stbl) {
  const auto dict = al_nth(int64_t{4}, wi);
  const auto kw = xar_env_kw(env);
  const auto dmap = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__kt_t15_dict_map"); });
  if (!al_is_null(dict)) {
    const auto hit = al_if(al_is_null(dmap), [&]() { return nullptr; }, [&]() { return al_get(dmap, al_str(dict)); });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xar_kt_sanitize_ident(al_str(dict), kw);
    }
  } else {
    const auto base = xar_t15_kt_witness_name(
      al_nth(int64_t{0}, wi),
      al_nth(int64_t{1}, wi),
      false,
      method,
      env,
      stbl
    );
    const auto ity = al_nth(int64_t{3}, wi);
    if (al_is_pair(ity)) {
      const auto targs = xar_kt_render_type_list(ity, kw, env, stbl, nullptr, nullptr);
      return al_cat(base, "<", al_string_join(targs, ", "), ">()");
    } else {
      return base;
    }
  }
}

/// Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`).
[[nodiscard]] std::string xar_t15_kt_render_projection(auto ty, auto kw, auto env, auto stbl, auto eff_tp) {
  const auto alow = xar_key_base(al_string_downcase(al_str(al_head(ty))));
  if ((!al_is_null(eff_tp)) && al_has(eff_tp, alow)) {
    return al_narrow<std::string>(al_get(eff_tp, alow));
  } else {
    const auto eqs = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__kt_t15_eqs"); });
    const auto hit = al_if(al_is_null(eqs), [&]() { return nullptr; }, [&]() { return xar_t15_sk_find_eq(ty, eqs); });
    if (!al_is_null(hit)) {
      return xar_kt_render_type_tp(hit, kw, env, stbl, eff_tp);
    } else {
      return xar_t15_projection_param(ty);
    }
  }
}

/// Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin.
// local
[[nodiscard]] std::string xar_t15_kt_assoc_bounds_cmt(auto assocs, std::string pad, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(assocs);
    const auto bs = al_tail(al_tail(a));
    return xar_t15_kt_assoc_bounds_cmt(
      al_tail(assocs),
      pad,
      [&]() -> AlVal {
        if (al_is_null(bs)) {
          return acc;
        } else {
          return al_cons(al_cat(pad, "// assoc ", xar_sanitize_comment(al_str(al_head(al_tail(a))), nullptr), ": ", xar_sanitize_comment(
            al_string_join(xar_map_list(
              bs,
              [=](auto b) -> AlVal {
                return al_str(b);
              }
            ), ", "),
            nullptr
          ), "\n"), acc);
        }
      }()
    );
  }
}

/// Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`.
[[nodiscard]] std::string xar_t15_kt_render_trait(auto f, int64_t lvl, auto env, auto stbl) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
  const auto tps = xar_tparam_strs(xar_t15_trait_params(f), nullptr);
  const auto assocs = xar_t15_assocs(f);
  const auto atps = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      return al_string_downcase(al_str(al_head(al_tail(a))));
    }
  );
  const auto scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad);
  const auto acmt = xar_t15_kt_assoc_bounds_cmt(assocs, pad, nullptr);
  const auto [tvars, tpset] = xar_disambig_tparams(xar_append_fast(tps, atps), kw, true);
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto tdecl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  return al_cat(scmt, acmt, pad, "interface ", tname, tdecl, " {\n", xar_kt_trait_methods(
    xar_trait_methods(f),
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl_tp,
    kw,
    tpset,
    nullptr
  ), pad, "}\n\n");
}

/// Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`.
// local
[[nodiscard]] std::string xar_t15_kt_impl_methods(auto ds, int64_t lvl, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ds)) {
    return xar_t15_sk_trim_trail_nl(al_bytes_concat(al_reverse(acc)));
  } else {
    return xar_t15_kt_impl_methods(
      al_tail(ds),
      lvl,
      env,
      stbl,
      al_cons(xar_kt_render_defun_env(al_head(ds), "override", lvl, env, stbl), acc)
    );
  }
}

/// Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized).
[[nodiscard]] std::string xar_t15_kt_render_impl(auto f, int64_t lvl, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto trait_sym = xar_t15_impl_trait(f);
  const auto tname = xar_kt_lookup_pascal(al_str(trait_sym), env, stbl, kw);
  const auto tf = xar_trait_form_of(xar_resolve_trait_key_env(al_str(trait_sym), env, stbl), stbl);
  const auto impl_tys = xar_t15_impl_types(f);
  const auto cons_list = xar_impl_cons(f);
  const auto is_param = al_is_pair(cons_list);
  const auto wname = xar_t15_kt_witness_name(trait_sym, impl_tys, true, nullptr, env, stbl);
  const auto assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f));
  const auto atys = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      return al_nth(int64_t{2}, a);
    }
  );
  const auto raw_tps = al_if(al_truthy(is_param), [&]() { return xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), nullptr); }, [&]() { return nullptr; });
  const auto [tvars, impl_tp] = xar_disambig_tparams(raw_tps, kw, true);
  const auto stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
  const auto iargs = xar_kt_render_type_list(
    xar_append_fast(impl_tys, atys),
    kw,
    env,
    stbl_im,
    impl_tp,
    nullptr
  );
  const auto tdecl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  const auto rcmt = [&]() -> AlVal {
    if (al_truthy(is_param)) {
      return xar_t15_sk_requires_cmt(
        cons_list,
        al_if(al_is_null(impl_tp), [&]() { return AlMap{}; }, [&]() { return impl_tp; }),
        pad
      );
    } else {
      return "";
    }
  }();
  const auto kw_decl = (al_truthy(is_param) ? "class " : "object ");
  return al_cat(rcmt, pad, kw_decl, wname, tdecl, " : ", tname, "<", al_string_join(iargs, ", "), "> {\n", xar_t15_kt_impl_methods(
    xar_impl_members(f),
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl_im,
    nullptr
  ), pad, "}\n\n");
}

/// Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_kt_constraint_assocs(auto assocs, auto cargs, auto eqs, auto taken_t, auto kw, auto env, auto stbl, auto tpset, auto acc_args, auto acc_extra) {
  if (!al_is_pair(assocs)) {
    return std::make_tuple(al_reverse(acc_args), al_reverse(acc_extra), taken_t);
  } else {
    const auto asym = al_head(al_tail(al_head(assocs)));
    const auto proj = al_cons(asym, cargs);
    const auto eq_hit = xar_t15_sk_find_eq(proj, eqs);
    if (!al_is_null(eq_hit)) {
      const auto ts = xar_kt_render_type_tp(eq_hit, kw, env, stbl, tpset);
      return xar_t15_kt_constraint_assocs(
        al_tail(assocs),
        cargs,
        eqs,
        taken_t,
        kw,
        env,
        stbl,
        tpset,
        al_cons(ts, acc_args),
        acc_extra
      );
    } else {
      const auto sp = xar_t15_projection_param(proj);
      const auto add_p = (!(al_has(taken_t, sp)));
      return xar_t15_kt_constraint_assocs(
        al_tail(assocs),
        cargs,
        eqs,
        al_put(taken_t, sp, true),
        kw,
        env,
        stbl,
        tpset,
        al_cons(sp, acc_args),
        al_if(al_truthy(add_p), [&]() { return al_cons(sp, acc_extra); }, [&]() { return acc_extra; })
      );
    }
  }
}

/// Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_kt_prep_where_loop(auto cs, int64_t wi, int64_t nw, auto eqs, auto taken_t, auto taken_v, auto tpset, auto env, auto stbl, auto extra_t, auto wps, auto dmap) {
  if (!al_is_pair(cs)) {
    return std::make_tuple(al_reverse(extra_t), al_reverse(wps), dmap);
  } else {
    const auto c = al_head(cs);
    if (al_eq(al_head(c), al_sym("="))) {
      return xar_t15_kt_prep_where_loop(
        al_tail(cs),
        wi,
        nw,
        eqs,
        taken_t,
        taken_v,
        tpset,
        env,
        stbl,
        extra_t,
        wps,
        dmap
      );
    } else {
      const auto kw = xar_env_kw(env);
      const auto traw = al_str(al_head(c));
      const auto tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
      const auto tf = xar_trait_form_of(xar_resolve_trait_key_env(traw, env, stbl), stbl);
      const auto assocs = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_t15_assocs(tf); });
      const auto wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v);
      const auto rargs = xar_kt_render_type_list(al_tail(c), kw, env, stbl, tpset, nullptr);
      const auto [aargs, ex2, taken_t2] = xar_t15_kt_constraint_assocs(
        assocs,
        al_tail(c),
        eqs,
        taken_t,
        kw,
        env,
        stbl,
        tpset,
        nullptr,
        nullptr
      );
      const auto all_args = xar_append_fast(rargs, aargs);
      const auto wdecl = al_cat(wval, ": ", tname, "<", al_string_join(all_args, ", "), ">");
      const auto dmap2 = al_put(dmap, al_cat("__xar_w", al_str(wi)), wval);
      return xar_t15_kt_prep_where_loop(
        al_tail(cs),
        al_fx_add(wi, int64_t{1}),
        nw,
        eqs,
        taken_t2,
        al_put(taken_v, wval, true),
        tpset,
        env,
        stbl,
        xar_rev_append(ex2, extra_t),
        al_cons(wdecl, wps),
        dmap2
      );
    }
  }
}

/// Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_kt_prep_where(auto where_cs, auto tvars, auto raw_params, auto tpset, auto env, auto stbl) {
  if (al_is_null(where_cs)) {
    return std::make_tuple(tvars, nullptr, stbl);
  } else {
    const auto nw = xar_t15_sk_count_where_traits(where_cs, int64_t{0});
    const auto eqs = xar_t15_sk_collect_eqs(where_cs, nullptr);
    const auto taken_t = xar_t15_sk_str_set(tvars, AlMap{});
    const auto taken_v = xar_t15_sk_raw_param_set(raw_params, AlMap{});
    const auto [extra_t, wps, dmap] = xar_t15_kt_prep_where_loop(
      where_cs,
      int64_t{0},
      nw,
      eqs,
      taken_t,
      taken_v,
      tpset,
      env,
      stbl,
      nullptr,
      nullptr,
      AlMap{}
    );
    const auto stbl_w = al_put(al_put(stbl, "__kt_t15_dict_map", dmap), "__kt_t15_eqs", eqs);
    return std::make_tuple(xar_append_fast(tvars, extra_t), wps, stbl_w);
  }
}

/// Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`).
[[nodiscard]] std::string xar_t15_kt_render_call(auto args, auto env, auto stbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return "null";
  } else {
    const auto info = al_head(args);
    const auto method = al_head(al_tail(args));
    const auto cargs = xar_kt_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
    const auto mname = xar_kt_sanitize_ident(xar_key_base(al_str(method)), xar_env_kw(env));
    const auto recv = xar_t15_kt_witness_expr(info, method, env, stbl);
    return xar_fmt_delim(al_cat(recv, ".", mname, "("), ")", cargs, "    ", nullptr, int64_t{96});
  }
}

/// Render a call to a Kotlin constrained generic injecting witness arguments before user arguments.
[[nodiscard]] std::string xar_t15_kt_render_generic_call(auto args, auto env, auto stbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return "null";
  } else {
    const auto fn = al_head(args);
    const auto infos = al_head(al_tail(args));
    const auto wargs = xar_map_list(
      infos,
      [=](auto wi) -> AlVal {
        return xar_t15_kt_witness_expr(wi, fn, env, stbl);
      }
    );
    const auto uargs = xar_kt_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
    const auto fname = xar_kt_env_lookup(al_str(fn), env, stbl);
    return xar_fmt_delim(
      al_cat(fname, "("),
      ")",
      xar_append_fast(wargs, uargs),
      "    ",
      nullptr,
      int64_t{96}
    );
  }
}

/// Extract the lowercase identifier stem of one impl pattern position (constructor head or type).
// local
[[nodiscard]] std::string xar_t15_pjtr_pat_label(auto ty) {
  return xar_label_ident(al_string_downcase(al_str(al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; }))));
}

/// Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
/// module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
[[nodiscard]] std::string xar_t15_pjtr_witness_name(std::string traw, auto patterns, auto env, auto stbl, auto kw, std::string lang) {
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = xar_trait_key_base(tkey, stbl);
  const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
  const auto stem = [&]() -> AlVal {
    if (al_equal(lang, "ts") && (!al_is_null(tmod)) && (!(al_equal(xar_env_curmod(env), tmod)))) {
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_pascal_", tkey)); });
      const auto pbase = xar_fix_ident_head(
        al_if(al_is_null(hit), [&]() { return xar_pascal_loop(tbase, int64_t{0}, al_len(tbase), true, nullptr); }, [&]() { return hit; }),
        kw
      );
      return xar_fix_ident_head(al_cat(xar_mod_pascal_pfx(tmod, kw), "__", pbase), kw);
    } else {
      return tname;
    }
  }();
  const auto psfx = al_string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "_");
  return xar_t11_fresh(al_cat(stem, "_", psfx), stbl);
}

/// Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers.
// local
[[nodiscard]] std::string xar_t15_pjtr_impl_fn_base(std::string tkey, auto imod, auto patterns) {
  const auto tmod = xar_key_mod(tkey);
  const auto tbase = xar_key_base(tkey);
  const auto tstem = al_if((al_is_null(tmod) || al_equal(tmod, imod)), [&]() { return tbase; }, [&]() { return xar_slash_to_dash(tkey); });
  const auto psfx = al_string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "-");
  return al_cat(tstem, "-", psfx);
}

/// Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
/// `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
// local
[[nodiscard]] AlVal xar_t15_pjtr_trait_supers_loop(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_sym(al_head(xs)) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":super") &&
    al_is_pair(al_tail(xs))) {
    const auto s = al_head(al_tail(xs));
    if (al_is_pair(s) && al_is_pair(al_head(s))) {
      return s;
    } else if (al_is_pair(s)) {
      return al_list(s);
    } else {
      return nullptr;
    }
  } else {
    return xar_t15_pjtr_trait_supers_loop(al_tail(xs));
  }
}

/// Return the list of `:super` trait applications declared on trait form `f`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_trait_supers(auto f) {
  if (al_is_pair(al_tail(al_tail(f)))) {
    return xar_t15_pjtr_trait_supers_loop(al_tail(al_tail(f)));
  } else {
    return nullptr;
  }
}

/// Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`).
// local
[[nodiscard]] std::string xar_t15_pjtr_impl_tp_low(auto c) {
  return al_string_downcase(al_str(al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return c; })));
}

/// Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`).
// local
[[nodiscard]] AlVal xar_t15_pjtr_impl_tp_bounds(auto c) {
  if (al_is_pair(c)) {
    return xar_map_list(
      al_tail(c),
      [=](auto b) -> AlVal {
        return al_string_downcase(al_str(b));
      }
    );
  } else {
    return nullptr;
  }
}

/// Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
/// constrained type variables uniformly.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_t15_pjtr_impl_tparams(auto f, auto stbl, auto kw) {
  const auto cs = xar_impl_cons(f);
  const auto tvars = xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      return xar_pascal_ident(xar_t15_pjtr_impl_tp_low(c), kw);
    }
  );
  const auto bounds = xar_map_list(cs, xar_t15_pjtr_impl_tp_bounds);
  const auto tpset = xar_t15_pjtr_tpset_from_zip(xar_map_list(cs, xar_t15_pjtr_impl_tp_low), tvars, AlMap{});
  return std::make_tuple(tvars, bounds, al_if(al_is_null(cs), [&]() { return stbl; }, [&]() { return xar_stbl_with_tpset(stbl, tpset); }), tpset);
}

/// Insert paired lowercase keys and rendered type names into a `tpset` map.
// local
[[nodiscard]] AlVal xar_t15_pjtr_tpset_from_zip(auto ks, auto vs, auto m) {
  if ((!al_is_pair(ks)) || (!al_is_pair(vs))) {
    return m;
  } else {
    return xar_t15_pjtr_tpset_from_zip(
      al_tail(ks),
      al_tail(vs),
      al_put(m, al_head(ks), al_head(vs))
    );
  }
}

/// Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
/// to unconstrained generic factory signatures.
// local
[[nodiscard]] AlVal xar_t15_pjtr_bare_cons(auto cs) {
  return xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      if (al_is_pair(c)) {
        return al_head(c);
      } else {
        return c;
      }
    }
  );
}

/// Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide.
// local
[[nodiscard]] AlVal xar_t15_pjtr_renamed_members(auto f, std::string tkey, auto cm, std::string lang, auto kw, auto stbl) {
  const auto base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f));
  const auto cs0 = xar_impl_cons(f);
  const auto cs = al_if(al_equal(lang, "ts"), [&]() { return xar_t15_pjtr_bare_cons(cs0); }, [&]() { return cs0; });
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      const auto raw = al_cat(base, "-", al_string_downcase(xar_impl_member_name(d)));
      const auto fnm = xar_impl_fn_name_for(raw, cm, cm, lang, kw);
      const auto safe = xar_t11_fresh(fnm, stbl);
      return xar_impl_member_rename(
        al_if(al_equal(safe, fnm), [&]() { return base; }, [&]() { return al_cat(base, "-xat"); }),
        d,
        cs
      );
    }
  );
}

/// Build the collision-free rendered helper function names corresponding to a T15 impl's members.
// local
[[nodiscard]] XarStrlist xar_t15_pjtr_member_names(auto f, std::string tkey, auto env, std::string lang, auto kw, auto stbl) {
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  const auto base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f));
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      const auto mlow = al_string_downcase(xar_impl_member_name(d));
      const auto fnm = xar_impl_fn_name_for(al_cat(base, "-", mlow), cm, cm, lang, kw);
      const auto safe = xar_t11_fresh(fnm, stbl);
      if (al_equal(safe, fnm)) {
        return fnm;
      } else {
        return xar_impl_fn_name_for(al_cat(base, "-xat-", mlow), cm, cm, lang, kw);
      }
    }
  );
}

/// Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_pjtr_trait_scope(auto raw_tps, auto assocs, std::string lang, auto kw) {
  const auto is_rs = al_equal(lang, "rust");
  const auto tp_lows = xar_map_list(
    raw_tps,
    [=](auto s) -> AlVal {
      return al_string_downcase(al_str(s));
    }
  );
  const auto tvars = [&]() -> AlVal {
    if (al_truthy(is_rs) && al_is_pair(tp_lows)) {
      return al_cons("Self", xar_map_list(
        al_tail(tp_lows),
        [=](auto s) -> AlVal {
          return xar_pascal_ident(s, kw);
        }
      ));
    } else {
      return xar_map_list(
        tp_lows,
        [=](auto s) -> AlVal {
          return xar_pascal_ident(s, kw);
        }
      );
    }
  }();
  const auto a_lows = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      return al_string_downcase(al_str(al_head(al_tail(a))));
    }
  );
  const auto avars = xar_map_list(
    a_lows,
    [=](auto s) -> AlVal {
      return xar_pascal_ident(s, kw);
    }
  );
  const auto a_vals = [&]() -> AlVal {
    if (al_truthy(is_rs)) {
      return xar_map_list(
        avars,
        [=](auto v) -> AlVal {
          return al_cat("Self::", v);
        }
      );
    } else {
      return avars;
    }
  }();
  const auto m0 = xar_t15_pjtr_tpset_from_zip(tp_lows, tvars, AlMap{});
  const auto m1 = xar_t15_pjtr_tpset_from_zip(a_lows, a_vals, m0);
  return std::make_tuple(tvars, avars, m1);
}

/// Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`).
// local
[[nodiscard]] std::string xar_t15_pjtr_render_super_app(auto sup, auto env, auto stbl_tp, auto kw, std::string lang) {
  const auto sname = xar_trait_pascal_in(al_str(al_head(sup)), env, stbl_tp, kw, lang);
  const auto args = xar_render_type_list_in(al_tail(sup), lang, kw, env, stbl_tp, nullptr);
  const auto op = (al_equal(lang, "py") ? "[" : "<");
  const auto cl = (al_equal(lang, "py") ? "]" : ">");
  if (al_is_null(args)) {
    return sname;
  } else {
    return al_cat(sname, op, al_string_join(args, ", "), cl);
  }
}

/// Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_rust_supers(auto sups, auto env, auto stbl_tp, auto kw, auto self_acc, auto where_acc) {
  if (!al_is_pair(sups)) {
    return std::make_tuple(al_reverse(self_acc), al_reverse(where_acc));
  } else {
    const auto sup = al_head(sups);
    const auto sname = xar_trait_pascal_in(al_str(al_head(sup)), env, stbl_tp, kw, "rust");
    const auto args = xar_render_type_list_in(al_tail(sup), "rust", kw, env, stbl_tp, nullptr);
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return "Self"; });
    const auto arest = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
    const auto tapp = al_if(al_is_null(arest), [&]() { return sname; }, [&]() { return al_cat(sname, "<", al_string_join(arest, ", "), ">"); });
    if (al_equal(a0, "Self")) {
      return xar_t15_pjtr_rust_supers(
        al_tail(sups),
        env,
        stbl_tp,
        kw,
        al_cons(tapp, self_acc),
        where_acc
      );
    } else {
      return xar_t15_pjtr_rust_supers(
        al_tail(sups),
        env,
        stbl_tp,
        kw,
        self_acc,
        al_cons(al_cat(a0, ": ", tapp), where_acc)
      );
    }
  }
}

/// Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
/// (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_ts_distinct_supers(auto sups, auto seen, auto acc) {
  if (!al_is_pair(sups)) {
    return al_reverse(acc);
  } else {
    const auto k = al_string_downcase(al_str(al_head(al_head(sups))));
    if (al_has(seen, k)) {
      return xar_t15_pjtr_ts_distinct_supers(al_tail(sups), seen, acc);
    } else {
      return xar_t15_pjtr_ts_distinct_supers(
        al_tail(sups),
        al_put(seen, k, true),
        al_cons(al_head(sups), acc)
      );
    }
  }
}

/// Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types.
// local
[[nodiscard]] std::string xar_t15_pjtr_rust_assoc_decls(auto assocs, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(assocs);
    const auto aname = xar_pascal_ident(al_string_downcase(al_str(al_head(al_tail(a)))), kw);
    const auto bnds = xar_map_list(
      al_tail(al_tail(a)),
      [=](auto b) -> AlVal {
        return xar_trait_pascal_in(al_str(b), env, stbl, kw, "rust");
      }
    );
    const auto line = al_cat("    type ", aname, al_if(al_is_null(bnds), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(bnds, " + ")); }), ";\n");
    return xar_t15_pjtr_rust_assoc_decls(al_tail(assocs), env, stbl, kw, al_cons(line, acc));
  }
}

/// Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types.
// local
[[nodiscard]] std::string xar_t15_pjtr_ts_trait_tparams(auto tvars, auto avars) {
  const auto all = xar_append_fast(
    tvars,
    xar_map_list(
      avars,
      [=](auto v) -> AlVal {
        return al_cat(v, " = unknown");
      }
    )
  );
  if (al_is_null(all)) {
    return "";
  } else {
    return al_cat("<", al_string_join(all, ", "), ">");
  }
}

/// Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust.
[[nodiscard]] std::string xar_t15_pjtr_trait(auto f, auto env, auto stbl, std::string lang) {
  const auto kw = xar_env_kw(env);
  const auto traw = al_str(al_head(al_head(al_tail(f))));
  const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
  const auto raw_tps = xar_t15_trait_params(f);
  const auto assocs = xar_t15_assocs(f);
  const auto ms = xar_trait_methods(f);
  const auto sups = xar_t15_pjtr_trait_supers(f);
  const auto note = xar_sanitize_comment(xar_trait_note(tname), true);
  const auto [tvars, avars, tpset] = xar_t15_pjtr_trait_scope(raw_tps, assocs, lang, kw);
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto tp0_low = al_if(al_is_pair(raw_tps), [&]() { return al_string_downcase(al_str(al_head(raw_tps))); }, [&]() { return ""; });
  const auto body = xar_pjtr_m_trait_methods(ms, tp0_low, env, stbl_tp, lang, kw, nullptr);
  const auto all_tvs = xar_append_fast(tvars, avars);
  if (al_equal(lang, "py")) {
    const auto sup_s = xar_map_list(
      sups,
      [=](auto s) -> AlVal {
        return xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "py");
      }
    );
    const auto proto = al_cat("Protocol[", al_string_join(all_tvs, ", "), "]");
    const auto bases = al_string_join(xar_append_fast(sup_s, al_list(proto)), ", ");
    return al_cat("# ", note, "\nclass ", tname, "(", bases, "):\n", al_if((al_len(body) == int64_t{0}), [&]() { return "    pass\n"; }, [&]() { return body; }), "\n");
  } else if (al_equal(lang, "js")) {
    const auto sup_lines = al_bytes_concat(xar_map_list(
      sups,
      [=](auto s) -> AlVal {
        const auto sn = xar_trait_pascal_in(al_str(al_head(s)), env, stbl_tp, kw, "js");
        const auto sa = xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "js");
        return al_cat(" * @see ", sn, " supertrait: every ", tname, " impl also implements ", xar_sanitize_comment(sa, true), "\n");
      }
    ));
    return al_cat("/**\n * ", note, "\n", al_if(al_is_null(all_tvs), [&]() { return ""; }, [&]() { return al_cat(" * @template ", al_string_join(all_tvs, ", "), "\n"); }), " * @typedef {Object} ", tname, "\n", sup_lines, body, " */\n\n");
  } else if (al_equal(lang, "ts")) {
    const auto uniq_sups = xar_t15_pjtr_ts_distinct_supers(sups, AlMap{}, nullptr);
    const auto ext_s = [&]() -> AlVal {
      if (al_is_null(uniq_sups)) {
        return "";
      } else {
        return al_cat(" extends ", al_string_join(xar_map_list(
          uniq_sups,
          [=](auto s) -> AlVal {
            return xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "ts");
          }
        ), ", "));
      }
    }();
    return al_cat("/** ", note, " */\nexport interface ", tname, xar_t15_pjtr_ts_trait_tparams(tvars, avars), ext_s, " {\n", body, "}\n\n");
  } else {
    const auto [rs_sups, rs_wheres] = xar_t15_pjtr_rust_supers(sups, env, stbl_tp, kw, nullptr, nullptr);
    const auto rtps = al_if(al_is_pair(tvars), [&]() { return al_tail(tvars); }, [&]() { return nullptr; });
    const auto tgen = al_if(al_is_null(rtps), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(rtps, ", "), ">"); });
    const auto sup_p = al_if(al_is_null(rs_sups), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(rs_sups, " + ")); });
    const auto wh_p = al_if(al_is_null(rs_wheres), [&]() { return ""; }, [&]() { return al_cat(" where ", al_string_join(rs_wheres, ", ")); });
    const auto adecls = xar_t15_pjtr_rust_assoc_decls(assocs, env, stbl_tp, kw, nullptr);
    return al_cat("// ", note, "\npub trait ", tname, tgen, sup_p, wh_p, " {\n", adecls, body, "}\n\n");
  }
}

/// Order an impl's associated-type bindings to match its trait's declaration order when available.
// local
[[nodiscard]] AlVal xar_t15_pjtr_ordered_assocs(auto f, auto tf) {
  const auto iassocs = xar_t15_assocs(f);
  if (al_is_null(tf)) {
    return iassocs;
  } else {
    const auto tassocs = xar_t15_assocs(tf);
    return xar_filter(
      xar_map_list(
        tassocs,
        [=](auto ta) -> AlVal {
          const auto want = al_string_downcase(al_str(al_head(al_tail(ta))));
          return al_head(xar_filter(
            iassocs,
            [=](auto ia) -> AlVal {
              return al_equal(al_string_downcase(al_str(al_head(al_tail(ia)))), want);
            }
          ));
        }
      ),
      [=](auto x) -> AlVal {
        return (!al_is_null(x));
      }
    );
  }
}

/// Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block.
// local
[[nodiscard]] std::string xar_t15_pjtr_rust_assoc_impls(auto assocs, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto a = al_head(assocs);
    const auto aname = xar_pascal_ident(al_string_downcase(al_str(al_head(al_tail(a)))), kw);
    const auto ty_s = xar_render_type_in(
      al_nth(int64_t{2}, a),
      "rust",
      kw,
      env,
      xar_stbl_rust_dyn(stbl, "rust")
    );
    return xar_t15_pjtr_rust_assoc_impls(
      al_tail(assocs),
      env,
      stbl,
      kw,
      al_cons(al_cat("    type ", aname, " = ", ty_s, ";\n"), acc)
    );
  }
}

/// Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings).
// local
[[nodiscard]] XarStrlist xar_t15_pjtr_impl_targs(auto patterns, auto assocs, auto env, auto stbl_ip, auto kw, std::string lang) {
  const auto st = xar_stbl_rust_dyn(stbl_ip, lang);
  const auto tlist = xar_render_type_list_in(patterns, lang, kw, env, st, nullptr);
  const auto alist = xar_map_list(
    assocs,
    [=](auto a) -> AlVal {
      return xar_render_type_in(al_nth(int64_t{2}, a), lang, kw, env, st);
    }
  );
  return xar_append_fast(tlist, alist);
}

/// Format the human-readable comment header describing a T15 impl's full target tuple.
// local
[[nodiscard]] std::string xar_t15_pjtr_impl_note(std::string tname, auto patterns) {
  return xar_sanitize_comment(
    al_cat("Alien impl (", tname, " ", al_string_join(xar_map_list(
      patterns,
      [=](auto p) -> AlVal {
        return al_format_sexp(p);
      }
    ), " "), ")"),
    true
  );
}

/// Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
/// unary forwarders.
[[nodiscard]] std::string xar_t15_pjtr_impl(auto f, auto env, auto stbl, std::string lang) {
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto traw = al_str(xar_t15_impl_trait(f));
  const auto patterns = xar_t15_impl_types(f);
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto has_trait = (!al_is_null(tf));
  const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
  const auto label = xar_t15_pjtr_witness_name(traw, patterns, env, stbl, kw, lang);
  const auto ds = xar_impl_members(f);
  const auto renamed = xar_t15_pjtr_renamed_members(f, tkey, cm, lang, kw, stbl);
  const auto nms = xar_t15_pjtr_member_names(f, tkey, env, lang, kw, stbl);
  const auto tbl = xar_impl_member_table(ds, nms, lang, kw, nullptr);
  const auto assocs = xar_t15_pjtr_ordered_assocs(f, tf);
  const auto note = xar_t15_pjtr_impl_note(tname, patterns);
  const auto [tvars, bounds, stbl_ip, _tpset] = xar_t15_pjtr_impl_tparams(f, stbl, kw);
  const auto targs = xar_t15_pjtr_impl_targs(patterns, assocs, env, stbl_ip, kw, lang);
  const auto targs_s = al_string_join(targs, ", ");
  const auto cnote = al_if(((!al_is_null(tvars)) && al_truthy(xar_any_bounds_p(bounds))), [&]() { return al_cat(" requires ", xar_bounds_note_in(tvars, bounds, env, stbl, kw, lang, nullptr)); }, [&]() { return ""; });
  if (al_equal(lang, "py")) {
    const auto bodies = xar_render_impl_bodies(renamed, env, stbl, "py", nullptr);
    const auto hdr = al_if(al_is_null(tvars), [&]() { return al_cat("class ", label, al_if(al_truthy(has_trait), [&]() { return al_cat("(", tname, "[", targs_s, "])"); }, [&]() { return ""; }), ":\n"); }, [&]() { return al_cat("class ", label, xar_py_tgen(tvars, bounds, env, stbl, kw, nullptr), ":\n"); });
    return al_cat(bodies, "# ", note, cnote, "\n", hdr, al_if(al_is_null(tbl), [&]() { return "    pass\n"; }, [&]() { return xar_impl_py_binds(tbl, nullptr); }), "\n");
  } else if (al_equal(lang, "js")) {
    const auto bodies = xar_render_impl_bodies(renamed, env, stbl, "js", nullptr);
    const auto obj = al_cat("Object.freeze({", al_if(al_is_null(tbl), [&]() { return ""; }, [&]() { return al_cat(" ", xar_impl_obj_entries(tbl, nullptr), " "); }), "})");
    if (al_is_null(tvars)) {
      return al_cat(bodies, "/** ", note, " @type {", tname, "<", xar_sanitize_comment(targs_s, true), ">} */\n", "const ", label, " = ", obj, ";\n\n");
    } else {
      return al_cat(bodies, "/** ", note, xar_sanitize_comment(cnote, true), " @template ", al_string_join(tvars, ", "), " @returns {", tname, "<", xar_sanitize_comment(targs_s, true), ">} */\n", "const ", label, " = () => ", obj, ";\n\n");
    }
  } else if (al_equal(lang, "ts")) {
    const auto bodies = xar_render_impl_bodies(renamed, env, stbl, "ts", nullptr);
    const auto ents = al_if(al_is_null(tbl), [&]() { return ""; }, [&]() { return al_cat(" ", xar_impl_obj_entries(tbl, nullptr), " "); });
    const auto tann = al_if(al_truthy(has_trait), [&]() { return al_cat(": ", tname, "<", targs_s, ">"); }, [&]() { return ""; });
    if (al_is_null(tvars)) {
      return al_cat(bodies, "/** ", note, " */\nexport const ", label, tann, " = {", ents, "};\n\n");
    } else {
      return al_cat(bodies, "/** ", note, xar_sanitize_comment(cnote, true), " */\nexport const ", label, " = <", al_string_join(tvars, ", "), ">()", tann, " => ({", ents, "});\n\n");
    }
  } else if (al_truthy(has_trait)) {
    const auto st_d = xar_stbl_rust_dyn(stbl_ip, "rust");
    const auto self_ty = xar_render_type_in(al_head(patterns), "rust", kw, env, st_d);
    const auto rest_tys = xar_render_type_list_in(al_tail(patterns), "rust", kw, env, st_d, nullptr);
    const auto tapp = al_if(al_is_null(rest_tys), [&]() { return tname; }, [&]() { return al_cat(tname, "<", al_string_join(rest_tys, ", "), ">"); });
    const auto aitems = xar_t15_pjtr_rust_assoc_impls(assocs, env, stbl_ip, kw, nullptr);
    const auto cs = xar_impl_cons(f);
    const auto st_m = al_if(al_is_null(cs), [&]() { return stbl; }, [&]() { return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__outer_tparams", cs); });
    const auto mitems = xar_render_impl_rust_items(ds, env, st_m, nullptr);
    return al_cat("// ", note, "\nimpl", xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", nullptr), " ", tapp, " for ", self_ty, " {\n", aitems, xar_trim_trailing_blank(mitems), "}\n\n");
  } else {
    return al_cat("// ", note, " (trait ", tname, " not declared in this unit)\n", xar_render_impl_bodies(renamed, env, stbl, "rust", nullptr));
  }
}

/// Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
/// `(= (Assoc T...) Target)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_split_where_cs(auto cs, auto tr_acc, auto eq_acc) {
  if (!al_is_pair(cs)) {
    return std::make_tuple(al_reverse(tr_acc), al_reverse(eq_acc));
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && al_eq(al_head(c), al_sym("="))) {
      return xar_t15_pjtr_split_where_cs(al_tail(cs), tr_acc, al_cons(c, eq_acc));
    } else {
      return xar_t15_pjtr_split_where_cs(al_tail(cs), al_cons(c, tr_acc), eq_acc);
    }
  }
}

/// Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_find_eq(auto proj, auto eq_cs) {
  if (!al_is_pair(eq_cs)) {
    return nullptr;
  } else if (al_equal(al_head(al_tail(al_head(eq_cs))), proj)) {
    return al_nth(int64_t{2}, al_head(eq_cs));
  } else {
    return xar_t15_pjtr_find_eq(proj, al_tail(eq_cs));
  }
}

/// Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
/// constraint `(Trait T1 ... Tn)` in Py/JS/TS.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_dict_assocs(auto assocs, auto cargs, auto eq_cs, auto env, auto stbl, auto kw, std::string lang, auto arg_acc, auto synth_acc) {
  if (!al_is_pair(assocs)) {
    return std::make_tuple(al_reverse(arg_acc), al_reverse(synth_acc));
  } else {
    const auto aname = al_head(al_tail(al_head(assocs)));
    const auto proj = al_cons(aname, cargs);
    const auto eqty = xar_t15_pjtr_find_eq(proj, eq_cs);
    if (al_truthy(eqty)) {
      return xar_t15_pjtr_dict_assocs(
        al_tail(assocs),
        cargs,
        eq_cs,
        env,
        stbl,
        kw,
        lang,
        al_cons(xar_render_type_in(eqty, lang, kw, env, stbl), arg_acc),
        synth_acc
      );
    } else {
      const auto synth = xar_t15_projection_param(proj);
      return xar_t15_pjtr_dict_assocs(
        al_tail(assocs),
        cargs,
        eq_cs,
        env,
        stbl,
        kw,
        lang,
        al_cons(synth, arg_acc),
        al_cons(synth, synth_acc)
      );
    }
  }
}

/// Append elements of `xs` into `acc` only when not already present, preserving order.
// local
[[nodiscard]] AlVal xar_t15_pjtr_dedup_add(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xar_t15_pjtr_dedup_add(
      al_tail(xs),
      al_if(al_truthy(xar_str_in_list_p(al_head(xs), acc)), [&]() { return acc; }, [&]() { return xar_append_fast(acc, al_list(al_head(xs))); })
    );
  }
}

/// Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
/// trait constraints on Py, JS, and TS.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_pjtr_where_dicts(auto tr_cs, auto eq_cs, int64_t idx, auto env, auto stbl, auto kw, std::string lang, auto p_acc, auto doc_acc, auto synth_acc) {
  if (!al_is_pair(tr_cs)) {
    return std::make_tuple(al_reverse(p_acc), al_reverse(doc_acc), synth_acc);
  } else {
    const auto c = al_head(tr_cs);
    const auto traw = al_str(al_head(c));
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    const auto cargs = al_tail(c);
    const auto targs = xar_render_type_list_in(cargs, lang, kw, env, stbl, nullptr);
    const auto assocs = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_t15_assocs(tf); });
    const auto wname = al_cat("__xar_w", al_str(idx));
    const auto [aargs, synths] = xar_t15_pjtr_dict_assocs(assocs, cargs, eq_cs, env, stbl, kw, lang, nullptr, nullptr);
    const auto all_args = xar_append_fast(targs, aargs);
    const auto op = (al_equal(lang, "py") ? "[" : "<");
    const auto cl = (al_equal(lang, "py") ? "]" : ">");
    const auto dty = al_if(al_is_null(all_args), [&]() { return tname; }, [&]() { return al_cat(tname, op, al_string_join(all_args, ", "), cl); });
    const auto param = al_if(al_equal(lang, "js"), [&]() { return wname; }, [&]() { return al_cat(wname, ": ", dty); });
    const auto doc = al_cat("@param {", dty, "} ", wname);
    return xar_t15_pjtr_where_dicts(
      al_tail(tr_cs),
      eq_cs,
      al_fx_add(idx, int64_t{1}),
      env,
      stbl,
      kw,
      lang,
      al_cons(param, p_acc),
      al_cons(doc, doc_acc),
      xar_t15_pjtr_dedup_add(synths, synth_acc)
    );
  }
}

/// Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_rust_eq_binds(auto assocs, auto cargs, auto eq_cs, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(assocs)) {
    return al_reverse(acc);
  } else {
    const auto aname = al_head(al_tail(al_head(assocs)));
    const auto eqty = xar_t15_pjtr_find_eq(al_cons(aname, cargs), eq_cs);
    return xar_t15_pjtr_rust_eq_binds(
      al_tail(assocs),
      cargs,
      eq_cs,
      env,
      stbl,
      kw,
      al_if(al_truthy(eqty), [&]() { return al_cons(al_cat(xar_pascal_ident(al_string_downcase(al_str(aname)), kw), " = ", xar_render_type_in(eqty, "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"))), acc); }, [&]() { return acc; })
    );
  }
}

/// Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints.
// local
[[nodiscard]] std::string xar_t15_pjtr_rust_where(auto tr_cs, auto eq_cs, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (!al_is_pair(tr_cs)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat(" where ", al_string_join(al_reverse(acc), ", "));
    }
  } else {
    const auto c = al_head(tr_cs);
    const auto traw = al_str(al_head(c));
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
    const auto cargs = al_tail(c);
    const auto st_d = xar_stbl_rust_dyn(stbl, "rust");
    const auto a0_raw = al_head(cargs);
    const auto a0 = xar_render_type_in(a0_raw, "rust", kw, env, st_d);
    const auto is_tv = (al_is_sym(a0_raw) &&
      (!al_is_null(tpset)) &&
      al_has(tpset, al_string_downcase(al_str(a0_raw))));
    const auto rest_tys = xar_render_type_list_in(al_tail(cargs), "rust", kw, env, st_d, nullptr);
    const auto eq_binds = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_t15_pjtr_rust_eq_binds(xar_t15_assocs(tf), cargs, eq_cs, env, stbl, kw, nullptr); });
    const auto targs = xar_append_fast(rest_tys, eq_binds);
    const auto tapp = al_if(al_is_null(targs), [&]() { return tname; }, [&]() { return al_cat(tname, "<", al_string_join(targs, ", "), ">"); });
    const auto pred = al_cat(a0, ": ", tapp, (al_truthy(is_tv) ? " + Clone" : ""));
    return xar_t15_pjtr_rust_where(al_tail(tr_cs), eq_cs, env, stbl, kw, tpset, al_cons(pred, acc));
  }
}

/// Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header.
// local
[[nodiscard]] std::string xar_t15_pjtr_append_tgen(std::string tgen, auto synths, std::string lang) {
  if (al_is_null(synths)) {
    return tgen;
  } else {
    const auto op = (al_equal(lang, "py") ? "[" : "<");
    const auto cl = (al_equal(lang, "py") ? "]" : ">");
    const auto extra = al_string_join(synths, ", ");
    if (al_len(tgen) == int64_t{0}) {
      return al_cat(op, extra, cl);
    } else {
      return al_cat(al_sub(tgen, int64_t{0}, al_fx_sub(al_len(tgen), int64_t{1})), ", ", extra, cl);
    }
  }
}

/// Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`.
[[nodiscard]] std::string xar_t15_pjtr_prepend_params(auto w_ps, std::string pstr) {
  if (al_is_null(w_ps)) {
    return pstr;
  } else {
    const auto ws = al_string_join(w_ps, ", ");
    if (al_len(pstr) == int64_t{0}) {
      return ws;
    } else {
      return al_cat(ws, ", ", pstr);
    }
  }
}

/// Return true when any parameter annotation in `params` uses a `(pair ...)` type.
// local
[[nodiscard]] bool xar_t15_pjtr_params_pair_p(auto params) {
  if (!al_is_pair(params)) {
    return false;
  } else {
    const auto [_s, has_ty, ty] = xar_split_typed_item(al_head(params));
    if (al_truthy(has_ty) &&
      al_is_pair(ty) &&
      al_is_sym(al_head(ty)) &&
      al_equal(al_string_downcase(al_str(al_head(ty))), "pair")) {
      return true;
    } else {
      return xar_t15_pjtr_params_pair_p(al_tail(params));
    }
  }
}

/// Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
/// lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_t15_pjtr_defun_where(auto hdr, auto params, auto env, auto stbl, std::string lang, auto kw, std::string tgen_py, std::string tgen_ts, auto tpset) {
  const auto wcs = xar_t15_where(hdr);
  const auto stbl2 = [&]() -> AlVal {
    if (al_equal(lang, "ts") ||
      (!al_is_null(wcs)) ||
      (al_equal(lang, "rust") && (!al_is_null(stbl)) && al_has(stbl, "__in_trait_impl")) ||
      xar_t15_pjtr_params_pair_p(params)) {
      return xar_stbl_with_param_tys(stbl, params);
    } else {
      return stbl;
    }
  }();
  if (al_is_null(wcs)) {
    return std::make_tuple(tgen_py, tgen_ts, nullptr, nullptr, "", stbl2);
  } else {
    const auto [tr_cs, eq_cs] = xar_t15_pjtr_split_where_cs(wcs, nullptr, nullptr);
    if (al_equal(lang, "rust")) {
      return std::make_tuple(tgen_py, tgen_ts, nullptr, nullptr, xar_t15_pjtr_rust_where(tr_cs, eq_cs, env, stbl2, kw, tpset, nullptr), stbl2);
    } else {
      const auto [w_ps, w_docs, synths] = xar_t15_pjtr_where_dicts(
        tr_cs,
        eq_cs,
        int64_t{0},
        env,
        stbl2,
        kw,
        lang,
        nullptr,
        nullptr,
        nullptr
      );
      return std::make_tuple(xar_t15_pjtr_append_tgen(tgen_py, synths, "py"), xar_t15_pjtr_append_tgen(tgen_ts, synths, "ts"), w_ps, al_if(al_is_null(synths), [&]() { return w_docs; }, [&]() { return al_cons(al_cat("@template ", al_string_join(synths, ", ")), w_docs); }), "", stbl2);
    }
  }
}

/// Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list.
[[nodiscard]] std::string xar_t15_pjtr_witness_expr(auto meta, auto env, auto stbl, std::string lang) {
  const auto trait = al_nth(int64_t{0}, meta);
  const auto patterns = al_nth(int64_t{1}, meta);
  const auto impl_types = al_nth(int64_t{3}, meta);
  const auto dict = al_nth(int64_t{4}, meta);
  if (!al_is_null(dict)) {
    return al_str(dict);
  } else {
    const auto kw = xar_env_kw(env);
    const auto wname = xar_t15_pjtr_witness_name(al_str(trait), patterns, env, stbl, kw, lang);
    if (al_is_null(impl_types)) {
      return wname;
    } else if (al_equal(lang, "py")) {
      return wname;
    } else if (al_equal(lang, "js")) {
      return al_cat(wname, "()");
    } else {
      return al_cat(wname, "<", al_string_join(xar_render_type_list_in(impl_types, "ts", kw, env, stbl, nullptr), ", "), ">()");
    }
  }
}

/// Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
/// `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
// local
[[nodiscard]] XarStrlist xar_t15_pjtr_rust_call_args(auto raw_args, auto vals, bool is_scoped, auto stbl, auto acc) {
  if (!al_is_pair(vals)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vals);
    const auto has_r = al_is_pair(raw_args);
    const auto r = al_if(al_truthy(has_r), [&]() { return al_head(raw_args); }, [&]() { return nullptr; });
    const auto rty = al_if(al_truthy(has_r), [&]() { return xar_infer_arg_ty(r, stbl); }, [&]() { return nullptr; });
    const auto tpset = xar_eff_tpset(nullptr, stbl);
    const auto is_tp = (al_is_sym(rty) && (!al_is_null(tpset)) && al_has(tpset, al_string_downcase(al_str(rty))));
    const auto out = [&]() -> AlVal {
      if (al_truthy(has_r) && al_is_str(r)) {
        return al_cat(v, ".to_string()");
      } else if (is_scoped && al_truthy(xar_ident_like_p(v)) && al_truthy(xar_ty_is_fn_p(rty))) {
        return al_cat("&", v);
      } else if (is_scoped && al_truthy(xar_ident_like_p(v)) && al_truthy(is_tp)) {
        return al_cat(v, ".clone()");
      } else {
        return v;
      }
    }();
    return xar_t15_pjtr_rust_call_args(
      al_if(al_truthy(has_r), [&]() { return al_tail(raw_args); }, [&]() { return nullptr; }),
      al_tail(vals),
      is_scoped,
      stbl,
      al_cons(out, acc)
    );
  }
}

/// Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
/// `<SelfTy as Trait<...>>::<method>(...)` in Rust.
[[nodiscard]] std::string xar_t15_pjtr_call(auto args, auto env, auto stbl, std::string lang) {
  const auto meta = al_head(args);
  const auto method = al_head(al_tail(args));
  const auto margs = al_tail(al_tail(args));
  const auto kw = xar_env_kw(env);
  const auto mnm = xar_sanitize_ident(al_str(method), lang, kw);
  const auto vals0 = xar_render_expr_list(margs, env, stbl, lang, nullptr);
  if (al_equal(lang, "rust")) {
    const auto trait = al_nth(int64_t{0}, meta);
    const auto tuple = al_nth(int64_t{2}, meta);
    const auto is_scoped = (!(al_is_null(al_nth(int64_t{4}, meta))));
    const auto st_d = xar_stbl_rust_dyn(stbl, "rust");
    const auto t0 = xar_render_type_in(al_head(tuple), "rust", kw, env, st_d);
    const auto trest = xar_render_type_list_in(al_tail(tuple), "rust", kw, env, st_d, nullptr);
    const auto tname = xar_trait_pascal_in(al_str(trait), env, stbl, kw, "rust");
    const auto tapp = al_if(al_is_null(trest), [&]() { return tname; }, [&]() { return al_cat(tname, "<", al_string_join(trest, ", "), ">"); });
    const auto vals = xar_t15_pjtr_rust_call_args(margs, vals0, al_truthy(is_scoped), stbl, nullptr);
    return xar_fmt_delim(
      al_cat("<", t0, " as ", tapp, ">::", mnm, "("),
      ")",
      vals,
      xar_lang_unit("rust"),
      nullptr,
      int64_t{100}
    );
  } else {
    const auto wexpr = xar_t15_pjtr_witness_expr(meta, env, stbl, lang);
    return xar_fmt_delim(
      al_cat(wexpr, ".", mnm, "("),
      ")",
      vals0,
      xar_lang_unit(lang),
      nullptr,
      int64_t{100}
    );
  }
}

/// Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
/// the call's original arguments.
[[nodiscard]] std::string xar_t15_pjtr_generic(auto args, auto env, auto stbl, std::string lang) {
  const auto fn_sym = al_head(args);
  const auto infos = al_head(al_tail(args));
  const auto cargs = al_tail(al_tail(args));
  const auto fn_str = xar_env_lookup_in_opt(al_str(fn_sym), env, stbl, lang, nullptr);
  const auto wstrs = xar_map_list(
    infos,
    [=](auto m) -> AlVal {
      return xar_t15_pjtr_witness_expr(m, env, stbl, lang);
    }
  );
  const auto astrs = xar_render_expr_list(cargs, env, stbl, lang, nullptr);
  return xar_fmt_delim(
    al_cat(fn_str, "("),
    ")",
    xar_append_fast(wstrs, astrs),
    xar_lang_unit(lang),
    nullptr,
    int64_t{100}
  );
}

/// Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8.
// local
[[nodiscard]] AlVal xar_t15_pjtr_rec_info(auto ty, auto env, auto stbl) {
  const auto rt = al_if((al_truthy(stbl) && al_is_sym(ty)), [&]() { return xar_expand_ty_alias(ty, env, stbl, int64_t{8}); }, [&]() { return ty; });
  return xar_t15_record_info(rt, env, stbl);
}

/// Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion.
[[nodiscard]] AlVal xar_t15_pjtr_seed_rust_stbl(auto forms, auto stbl) {
  return xar_t15_pjtr_seed_rust_loop(
    forms,
    "",
    al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; })
  );
}

/// Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function.
// local
[[nodiscard]] AlVal xar_t15_pjtr_seed_rust_loop(auto forms, std::string scope, auto stbl) {
  if (!al_is_pair(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    const auto st2 = [&]() -> AlVal {
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto ns = al_if(al_equal(scope, ""), [&]() { return al_string_downcase(al_str(al_head(al_tail(f)))); }, [&]() { return al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(f))))); });
        return xar_t15_pjtr_seed_rust_loop(al_tail(al_tail(f)), ns, stbl);
      } else if ((al_truthy(xar_str_eq2(hn, "def", "def-")) ||
          al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f)))) &&
        al_truthy(xar_t15_where(al_head(al_tail(f))))) {
        const auto nm = al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
        const auto k = al_if(al_equal(scope, ""), [&]() { return nm; }, [&]() { return al_cat(scope, "/", nm); });
        return al_put(stbl, al_cat("__t15_wfn_", k), true);
      } else {
        return stbl;
      }
    }();
    return xar_t15_pjtr_seed_rust_loop(al_tail(forms), scope, st2);
  }
}

/// Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`.
[[nodiscard]] bool xar_t15_pjtr_rust_where_fn_p(std::string raw_hd, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return false;
  } else {
    const auto low = al_string_downcase(raw_hd);
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    return (((!al_is_null(cm)) && al_has(stbl, al_cat("__t15_wfn_", cm, "/", low))) ||
      al_has(stbl, al_cat("__t15_wfn_", low)));
  }
}

/// Seed function parameter and return type annotations into `stbl` for TypeScript record-type
/// inference across function calls and row-preserving updates.
[[nodiscard]] AlVal xar_t15_pjtr_seed_ts_stbl(auto forms, auto stbl) {
  return xar_t15_pjtr_seed_ts_loop(
    forms,
    "",
    al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; })
  );
}

/// Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_seed_ts_loop(auto forms, std::string scope, auto stbl) {
  if (!al_is_pair(forms)) {
    return stbl;
  } else {
    const auto f = al_head(forms);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    const auto st2 = [&]() -> AlVal {
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto ns = al_if(al_equal(scope, ""), [&]() { return al_string_downcase(al_str(al_head(al_tail(f)))); }, [&]() { return al_cat(scope, "/", al_string_downcase(al_str(al_head(al_tail(f))))); });
        return xar_t15_pjtr_seed_ts_loop(al_tail(al_tail(f)), ns, stbl);
      } else if ((al_truthy(xar_str_eq2(hn, "def", "def-")) ||
          al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto hdr = al_head(al_tail(f));
        const auto nm = al_string_downcase(al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })));
        const auto k = al_if(al_equal(scope, ""), [&]() { return nm; }, [&]() { return al_cat(scope, "/", nm); });
        const auto ps = xar_map_list(
          xar_strip_rest_marker(al_nth(int64_t{2}, f), nullptr),
          [=](auto p) -> AlVal {
            const auto [_n, _h, ty] = xar_split_typed_item(p);
            return ty;
          }
        );
        const auto rest = al_tail(al_tail(al_tail(f)));
        const auto rt = al_if((al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest))), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
        if (al_truthy(rt)) {
          return al_put(al_put(stbl, al_cat("__t15_fn_ret_", k), rt), al_cat("__t15_fn_ps_", k), ps);
        } else {
          return stbl;
        }
      } else {
        return stbl;
      }
    }();
    return xar_t15_pjtr_seed_ts_loop(al_tail(forms), scope, st2);
  }
}

/// Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
/// `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
[[nodiscard]] AlVal xar_t15_pjtr_let_tys(auto stbl, auto bnds, bool is_star, auto env, std::string lang) {
  if (al_equal(lang, "ts") && (!al_is_null(stbl))) {
    if (is_star) {
      return xar_t15_pjtr_letstar_tys_loop(bnds, env, stbl);
    } else {
      const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
      return al_put(stbl, "__cur_var_tys", xar_t15_pjtr_let_tys_loop(bnds, env, stbl, vt));
    }
  } else {
    return xar_stbl_let_tys(stbl, bnds, is_star, lang);
  }
}

/// Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference.
// local
[[nodiscard]] AlVal xar_t15_pjtr_let_tys_loop(auto bnds, auto env, auto outer_stbl, auto acc) {
  if (!al_is_pair(bnds)) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ity = al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return xar_t15_pjtr_infer_ty(rhs, env, outer_stbl); });
    return xar_t15_pjtr_let_tys_loop(
      al_tail(bnds),
      env,
      outer_stbl,
      al_put(acc, al_string_downcase(al_str(sym)), ity)
    );
  }
}

/// Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference.
// local
[[nodiscard]] AlVal xar_t15_pjtr_letstar_tys_loop(auto bnds, auto env, auto stbl) {
  if (!al_is_pair(bnds)) {
    return stbl;
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto ity = al_if(al_truthy(has_ty), [&]() { return ty; }, [&]() { return xar_t15_pjtr_infer_ty(rhs, env, stbl); });
    const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
    const auto st2 = al_put(stbl, "__cur_var_tys", al_put(vt, al_string_downcase(al_str(sym)), ity));
    return xar_t15_pjtr_letstar_tys_loop(al_tail(bnds), env, st2);
  }
}

/// Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust.
[[nodiscard]] AlVal xar_t15_pjtr_mvlet_tys(auto stbl, auto vars, auto prod, std::string lang) {
  if (al_equal(lang, "ts") && (!al_is_null(stbl)) && al_truthy(xar_proper_list_p(vars))) {
    const auto vals = [&]() -> AlVal {
      if (al_is_pair(prod) &&
        al_is_sym(al_head(prod)) &&
        al_equal(al_string_downcase(al_str(al_head(prod))), "values")) {
        return al_tail(prod);
      } else if (al_is_pair(vars) && al_is_null(al_tail(vars))) {
        return al_list(prod);
      } else {
        return nullptr;
      }
    }();
    const auto vt = al_map_get_or(stbl, "__cur_var_tys", AlMap{});
    return al_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt));
  } else {
    return xar_stbl_mvlet_tys(stbl, vars, prod, lang);
  }
}

/// Track lambda parameter types in `stbl` for TypeScript alongside Rust.
[[nodiscard]] AlVal xar_t15_pjtr_lambda_tys(auto stbl, auto params, std::string lang) {
  if (al_equal(lang, "ts") && (!al_is_null(stbl))) {
    return xar_stbl_with_param_tys(stbl, params);
  } else {
    return xar_stbl_lambda_tys(stbl, params, lang);
  }
}

/// Match a row-polymorphic function return against an actual argument sharing the same row variable.
// local
[[nodiscard]] AlVal xar_t15_pjtr_row_ret(auto rty, auto formal_ps, auto actual_args, auto env, auto stbl) {
  const auto rinfo = xar_t15_pjtr_rec_info(rty, env, stbl);
  if (al_truthy(rinfo) && al_truthy(al_nth(int64_t{2}, rinfo))) {
    const auto rv = al_string_downcase(al_str(al_nth(int64_t{2}, rinfo)));
    return xar_t15_pjtr_row_ret_loop(formal_ps, actual_args, rv, rty, env, stbl);
  } else {
    return rty;
  }
}

/// Scan formal/actual parameter pairs to inherit a concrete record type when row variables match.
// local
[[nodiscard]] AlVal xar_t15_pjtr_row_ret_loop(auto fps, auto args, std::string rv, auto fallback, auto env, auto stbl) {
  if ((!al_is_pair(fps)) || (!al_is_pair(args))) {
    return fallback;
  } else {
    const auto pinfo = xar_t15_pjtr_rec_info(al_head(fps), env, stbl);
    if (al_truthy(pinfo) &&
      al_truthy(al_nth(int64_t{2}, pinfo)) &&
      al_equal(al_string_downcase(al_str(al_nth(int64_t{2}, pinfo))), rv)) {
      const auto aty = xar_t15_pjtr_infer_ty(al_head(args), env, stbl);
      if (al_truthy(aty) && al_truthy(xar_t15_pjtr_rec_info(aty, env, stbl))) {
        return aty;
      } else {
        return fallback;
      }
    } else {
      return xar_t15_pjtr_row_ret_loop(al_tail(fps), al_tail(args), rv, fallback, env, stbl);
    }
  }
}

/// Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
/// seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_infer_ty(auto e, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_is_pair(e) && al_is_sym(al_head(e))) {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    if (al_equal(hn, "__xar_t15_call")) {
      return al_nth(int64_t{5}, al_head(al_tail(e)));
    } else if ((al_truthy(xar_str_eq2(hn, "put", "map-put")) ||
        al_truthy(xar_str_eq2(hn, "del", "map-del"))) &&
      al_is_pair(args)) {
      return xar_t15_pjtr_infer_ty(al_head(args), env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "get", "map-get")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto mty = xar_t15_pjtr_infer_ty(al_head(args), env, stbl);
      const auto info = al_if(al_truthy(mty), [&]() { return xar_t15_pjtr_rec_info(mty, env, stbl); }, [&]() { return nullptr; });
      const auto k = al_head(al_tail(args));
      if (al_truthy(info) &&
        al_is_pair(k) &&
        al_eq(al_head(k), al_sym("quote")) &&
        al_is_pair(al_tail(k)) &&
        al_is_sym(al_head(al_tail(k)))) {
        const auto fld = xar_t15_record_field(info, al_head(al_tail(k)));
        if (al_truthy(fld)) {
          return xar_t15_record_field_type(fld);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "if") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      return al_or(
        xar_t15_pjtr_infer_ty(al_head(al_tail(args)), env, stbl),
        [&]() -> AlVal {
          return al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return xar_t15_pjtr_infer_ty(al_head(al_tail(al_tail(args))), env, stbl); }, [&]() { return nullptr; });
        }
      );
    } else if (al_equal(hn, "progn") && al_is_pair(args)) {
      return xar_t15_pjtr_infer_ty(xar_list_last(args), env, stbl);
    } else {
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      const auto k1 = al_if(al_is_null(cm), [&]() { return hn; }, [&]() { return al_cat(cm, "/", hn); });
      const auto rt = al_or(
        al_get(stbl, al_cat("__t15_fn_ret_", k1)),
        [&]() -> AlVal {
          return al_get(stbl, al_cat("__t15_fn_ret_", hn));
        }
      );
      const auto ps = al_or(
        al_get(stbl, al_cat("__t15_fn_ps_", k1)),
        [&]() -> AlVal {
          return al_get(stbl, al_cat("__t15_fn_ps_", hn));
        }
      );
      if (al_truthy(rt)) {
        return xar_t15_pjtr_row_ret(rt, ps, args, env, stbl);
      } else {
        return xar_t15_infer(e, stbl);
      }
    }
  } else {
    return xar_t15_infer(e, stbl);
  }
}

/// Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions.
// local
[[nodiscard]] int64_t xar_t15_pjtr_fnv_loop(std::string s, int64_t i, int64_t n, int64_t h) {
  if (i >= n) {
    return h;
  } else {
    return xar_t15_pjtr_fnv_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      (al_fx_mul((h ^ al_at(s, i)), int64_t{16777619}) & int64_t{4294967295LL})
    );
  }
}

/// Format one 4-bit nibble as a lowercase hex digit.
// local
[[nodiscard]] std::string xar_t15_pjtr_hex1(int64_t d) {
  return al_sub("0123456789abcdef", d, al_fx_add(d, int64_t{1}));
}

/// Convert a 32-bit hash integer into an 8-character lowercase hex string.
// local
[[nodiscard]] std::string xar_t15_pjtr_hex8(int64_t h, int64_t k, auto acc) {
  if (k <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xar_t15_pjtr_hex8(
      al_shr(h, int64_t{4}),
      al_fx_sub(k, int64_t{1}),
      al_cons(xar_t15_pjtr_hex1((h & int64_t{15})), acc)
    );
  }
}

/// Compute an 8-character lowercase hex digest for `s`.
// local
[[nodiscard]] std::string xar_t15_pjtr_hash8(std::string s) {
  return xar_t15_pjtr_hex8(
    xar_t15_pjtr_fnv_loop(s, int64_t{0}, al_len(s), int64_t{2166136261LL}),
    int64_t{8},
    nullptr
  );
}

/// Test whether a raw type expression mentions any active generic type variable in `tpset`.
// local
[[nodiscard]] bool xar_t15_pjtr_has_tvar_p(auto ty, auto tpset) {
  if (al_is_null(tpset)) {
    return false;
  } else if (al_is_sym(ty)) {
    return al_has(tpset, al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty)) {
    return (xar_t15_pjtr_has_tvar_p(al_head(ty), tpset) || xar_t15_pjtr_has_tvar_p(al_tail(ty), tpset));
  } else {
    return false;
  }
}

/// Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
/// for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
// local
[[nodiscard]] AlVal xar_t15_pjtr_ts_get_spec(auto args, auto env, auto stbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return nullptr;
  } else {
    const auto karg = al_head(al_tail(args));
    if (!(al_is_pair(karg) &&
      al_eq(al_head(karg), al_sym("quote")) &&
      al_is_pair(al_tail(karg)) &&
      al_is_sym(al_head(al_tail(karg))) &&
      al_string_eq_at(al_str(al_head(al_tail(karg))), int64_t{0}, ":"))) {
      return nullptr;
    } else {
      const auto mty = xar_t15_pjtr_infer_ty(al_head(args), env, stbl);
      const auto info = al_if(al_truthy(mty), [&]() { return xar_t15_pjtr_rec_info(mty, env, stbl); }, [&]() { return nullptr; });
      const auto ksym = al_head(al_tail(karg));
      const auto fld = al_if(al_truthy(info), [&]() { return xar_t15_record_field(info, ksym); }, [&]() { return nullptr; });
      if (al_is_null(fld)) {
        return nullptr;
      } else {
        const auto kw = xar_env_kw(env);
        const auto kstr = al_str(ksym);
        const auto klow = al_string_downcase(kstr);
        const auto kstem0 = xar_pascal_ident(al_sub(kstr, int64_t{1}, al_len(kstr)), kw);
        const auto kcoll = xar_t15_kstem_coll_p(al_head(info), klow, kstem0, kw);
        const auto kstem = al_if(al_truthy(kcoll), [&]() { return al_cat(kstem0, "_", al_sub(xar_t15_pjtr_hash8(klow), int64_t{0}, int64_t{4})); }, [&]() { return kstem0; });
        const auto fty = xar_t15_record_field_type(fld);
        const auto opt = xar_t15_record_optional_p(fld);
        const auto is_null = al_or(opt, [&]() -> AlVal { return xar_ty_opt_p(fty); });
        const auto rt0 = xar_render_type_in(fty, "ts", kw, env, stbl);
        const auto ret_ts = [&]() -> AlVal {
          if (al_truthy(opt) && (!al_truthy(xar_ty_opt_p(fty)))) {
            if (al_truthy(xar_str_contains_p(rt0, "=>")) && (!al_truthy(xar_paren_wrapped_p(rt0)))) {
              return al_cat("(", rt0, ") | null");
            } else {
              return al_cat(rt0, " | null");
            }
          } else {
            return rt0;
          }
        }();
        const auto in_mod = (!al_is_null(xar_env_curmod(env)));
        const auto rec_ts = al_if((al_is_sym(mty) && (!al_truthy(in_mod))), [&]() { return xar_render_type_in(mty, "ts", kw, env, stbl); }, [&]() { return xar_t15_render_record(mty, "ts", kw, env, stbl, nullptr); });
        const auto tpset = xar_eff_tpset(nullptr, stbl);
        const auto is_gen = (xar_t15_pjtr_has_tvar_p(fty, tpset) || xar_t15_pjtr_has_tvar_p(mty, tpset));
        const auto nm0 = al_if((al_is_sym(mty) && (!al_truthy(in_mod))), [&]() { return al_cat(xar_sanitize_ident(al_str(mty), "ts", kw), "Get", kstem); }, [&]() { return al_cat("alRec", xar_t15_pjtr_hash8(al_cat(rec_ts, "|", klow, "|", ret_ts)), "Get", kstem); });
        const auto nm = xar_t11_fresh(nm0, stbl);
        return std::vector<AlVal>{is_gen, nm, rec_ts, kstr, ret_ts, is_null};
      }
    }
  }
}

/// Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
/// when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
[[nodiscard]] std::string xar_t15_pjtr_render_carcdr(std::string hn, auto arg, auto env, auto stbl, std::string lang) {
  const auto e = xar_render_expr(arg, env, stbl, lang);
  const auto ty = xar_infer_arg_ty(arg, stbl);
  const auto is_pair = (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "pair"));
  if (al_truthy(is_pair) && al_equal(lang, "rust")) {
    return al_cat(xar_wrap_recv(e), (al_equal(hn, "car") ? ".0" : ".1"));
  } else if (al_truthy(is_pair)) {
    return al_cat(xar_wrap_recv(e), (al_equal(hn, "car") ? "[0]" : "[1]"));
  } else {
    return al_cat((al_equal(hn, "car") ? "head(" : "tail("), e, ")");
  }
}

/// Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
/// statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
[[nodiscard]] std::string xar_t15_pjtr_render_get(auto args, auto env, auto stbl, std::string lang) {
  const auto spec = al_if(al_equal(lang, "ts"), [&]() { return xar_t15_pjtr_ts_get_spec(args, env, stbl); }, [&]() { return nullptr; });
  if (!al_is_null(spec)) {
    const auto mstr = xar_render_expr(al_head(args), env, stbl, "ts");
    if (al_truthy(al_at_c<0>(spec))) {
      const auto acc_expr = al_cat(xar_wrap_recv(mstr), ".get(sym(", xar_escape_str(al_at_c<3>(spec)), "))");
      if (al_truthy(al_at_c<5>(spec))) {
        return al_cat("((", acc_expr, " ?\? null) as ", al_at_c<4>(spec), ")");
      } else {
        return al_cat("(", acc_expr, " as ", al_at_c<4>(spec), ")");
      }
    } else {
      return al_cat(al_at_c<1>(spec), "(", mstr, ")");
    }
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat("(", xar_wrap_recv(xar_render_expr(al_head(args), env, stbl, lang)), ".get(", xar_render_expr(al_head(al_tail(args)), env, stbl, lang), ") ?\? null)");
  } else {
    return al_cat(xar_wrap_recv(xar_render_expr(al_head(args), env, stbl, lang)), ".get(", xar_render_expr(al_head(al_tail(args)), env, stbl, lang), ")");
  }
}

/// Emit one TypeScript typed record accessor function from its descriptor vector.
// local
[[nodiscard]] std::string xar_t15_pjtr_fmt_ts_accessor(std::vector<AlVal> spec) {
  const auto nm = al_at_c<1>(spec);
  const auto rec_ts = al_at_c<2>(spec);
  const auto kstr = al_at_c<3>(spec);
  const auto ret_ts = al_at_c<4>(spec);
  const auto is_null = al_at_c<5>(spec);
  const auto get_e = al_cat("r.get(sym(", xar_escape_str(kstr), "))");
  const auto body = al_if(al_truthy(is_null), [&]() { return al_cat("(", get_e, " ?\? null) as ", ret_ts); }, [&]() { return al_cat(get_e, " as ", ret_ts); });
  return al_cat("function ", nm, "(r: ", rec_ts, "): ", ret_ts, " {\n  return ", body, ";\n}\n\n");
}

/// Walk a list of expressions collecting deduplicated TS typed record accessor descriptors.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_ts_collect_list(auto xs, auto env, auto stbl, auto seen, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(seen, acc);
  } else {
    const auto [s1, a1] = xar_t15_pjtr_ts_collect_expr(al_head(xs), env, stbl, seen, acc);
    return xar_t15_pjtr_ts_collect_list(al_tail(xs), env, stbl, s1, a1);
  }
}

/// Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_t15_pjtr_ts_collect_let(auto bnds, bool is_star, auto env, auto outer, auto cur, auto seen, auto acc) {
  if (!al_is_pair(bnds)) {
    return std::make_tuple(cur, seen, acc);
  } else {
    const auto b = al_head(bnds);
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto eval_st = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    const auto [s1, a1] = xar_t15_pjtr_ts_collect_expr(rhs, env, eval_st, seen, acc);
    const auto cur2 = xar_t15_pjtr_let_tys(cur, al_list(b), true, env, "ts");
    return xar_t15_pjtr_ts_collect_let(al_tail(bnds), is_star, env, outer, cur2, s1, a1);
  }
}

/// Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_ts_collect_clauses(auto cls, bool is_cond, auto env, auto stbl, auto seen, auto acc) {
  if (!al_is_pair(cls)) {
    return std::make_tuple(seen, acc);
  } else {
    const auto c = al_head(cls);
    if (!al_is_pair(c)) {
      return xar_t15_pjtr_ts_collect_clauses(al_tail(cls), is_cond, env, stbl, seen, acc);
    } else {
      const auto [s1, a1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (is_cond) {
          return xar_t15_pjtr_ts_collect_expr(al_head(c), env, stbl, seen, acc);
        } else {
          return std::make_tuple(seen, acc);
        }
      }();
      const auto [s2, a2] = xar_t15_pjtr_ts_collect_list(al_tail(c), env, stbl, s1, a1);
      return xar_t15_pjtr_ts_collect_clauses(al_tail(cls), is_cond, env, stbl, s2, a2);
    }
  }
}

/// Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_ts_collect_expr(auto e, auto env, auto stbl, auto seen, auto acc) {
  if ((!al_is_pair(e)) || (!al_is_sym(al_head(e)))) {
    if (al_is_pair(e)) {
      return xar_t15_pjtr_ts_collect_list(e, env, stbl, seen, acc);
    } else {
      return std::make_tuple(seen, acc);
    }
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    if (al_truthy(xar_str_eq2(hn, "quote", "quasiquote"))) {
      return std::make_tuple(seen, acc);
    } else if (al_truthy(xar_str_eq2(hn, "get", "map-get")) && (xar_proper_list_len(args) == int64_t{2})) {
      const auto spec = xar_t15_pjtr_ts_get_spec(args, env, stbl);
      const auto add = al_and(
        spec,
        [&]() -> AlVal {
          return ((!al_truthy(al_at_c<0>(spec))) && (!(al_has(seen, al_at_c<1>(spec)))));
        }
      );
      const auto s1 = al_if(al_truthy(add), [&]() { return al_put(seen, al_at_c<1>(spec), true); }, [&]() { return seen; });
      const auto a1 = al_if(al_truthy(add), [&]() { return al_cons(spec, acc); }, [&]() { return acc; });
      return xar_t15_pjtr_ts_collect_list(args, env, stbl, s1, a1);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(args)) {
      const auto [st2, s1, a1] = xar_t15_pjtr_ts_collect_let(
        al_head(args),
        al_equal(hn, "let*"),
        env,
        stbl,
        stbl,
        seen,
        acc
      );
      return xar_t15_pjtr_ts_collect_list(al_tail(args), env, st2, s1, a1);
    } else if (al_truthy(xar_str_eq2(hn, "bind", "mv-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto [s1, a1] = xar_t15_pjtr_ts_collect_expr(al_head(al_tail(args)), env, stbl, seen, acc);
      const auto st2 = xar_t15_pjtr_mvlet_tys(stbl, al_head(args), al_head(al_tail(args)), "ts");
      return xar_t15_pjtr_ts_collect_list(al_tail(al_tail(args)), env, st2, s1, a1);
    } else if (al_truthy(xar_str_eq2(hn, "lambda", "fn")) && al_is_pair(args)) {
      const auto st2 = xar_t15_pjtr_lambda_tys(stbl, al_head(args), "ts");
      return xar_t15_pjtr_ts_collect_list(al_tail(args), env, st2, seen, acc);
    } else if (al_equal(hn, "cond")) {
      return xar_t15_pjtr_ts_collect_clauses(args, true, env, stbl, seen, acc);
    } else if (al_truthy(xar_str_eq2(hn, "case", "match")) && al_is_pair(args)) {
      const auto [s1, a1] = xar_t15_pjtr_ts_collect_expr(al_head(args), env, stbl, seen, acc);
      return xar_t15_pjtr_ts_collect_clauses(al_tail(args), false, env, stbl, s1, a1);
    } else if (al_equal(hn, "__xar_t15_call")) {
      return xar_t15_pjtr_ts_collect_list(al_tail(al_tail(args)), env, stbl, seen, acc);
    } else if (al_equal(hn, "__xar_t15_generic")) {
      return xar_t15_pjtr_ts_collect_list(al_tail(al_tail(args)), env, stbl, seen, acc);
    } else {
      return xar_t15_pjtr_ts_collect_list(args, env, stbl, seen, acc);
    }
  }
}

/// Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types.
// local
[[nodiscard]] AlVal xar_t15_pjtr_ts_collect_def(auto f, auto env, auto stbl, auto seen, auto acc) {
  const auto [_fs, _fr, tparams0] = xar_split_fn_hdr(al_head(al_tail(f)));
  const auto [tparams, _ev] = xar_partition_tparams(tparams0);
  const auto [_tvs, tpset] = xar_disambig_tparams(tparams, xar_env_kw(env), nullptr);
  const auto st1 = xar_stbl_with_param_tys(xar_stbl_with_tpset(stbl, tpset), al_nth(int64_t{2}, f));
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto body = al_if((al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest))), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  return xar_t15_pjtr_ts_collect_list(body, env, st1, seen, acc);
}

/// Collect TS record accessors across top-level forms, inline modules, and impl member bodies.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t15_pjtr_ts_collect_forms(auto forms, auto env, auto stbl, auto seen, auto acc) {
  if (!al_is_pair(forms)) {
    return std::make_tuple(seen, acc);
  } else {
    const auto f = al_head(forms);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    const auto [s1, a1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        const auto cm = xar_env_curmod(env);
        const auto nm = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto nmod = al_if(al_is_null(cm), [&]() { return nm; }, [&]() { return al_cat(cm, "/", nm); });
        const auto menv = xar_env_with_mod(env, nmod, xar_env_aliases(env), xar_env_unqual(env));
        return xar_t15_pjtr_ts_collect_forms(al_tail(al_tail(f)), menv, stbl, seen, acc);
      } else if ((al_truthy(xar_str_eq2(hn, "def", "def-")) ||
          al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        return xar_t15_pjtr_ts_collect_def(f, env, stbl, seen, acc);
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_t15_pjtr_ts_collect_forms(xar_impl_members(f), env, stbl, seen, acc);
      } else if (al_truthy(xar_trait_form_p(f)) ||
        al_truthy(xar_str_eq2(hn, "struct", "defstruct")) ||
        al_truthy(xar_str_eq2(hn, "data", "type")) ||
        al_truthy(xar_str_eq2(hn, "import", "export"))) {
        return std::make_tuple(seen, acc);
      } else {
        return xar_t15_pjtr_ts_collect_expr(f, env, stbl, seen, acc);
      }
    }();
    return xar_t15_pjtr_ts_collect_forms(al_tail(forms), env, stbl, s1, a1);
  }
}

/// Emit all deduplicated TypeScript typed record accessor functions needed by `forms`.
[[nodiscard]] std::string xar_t15_pjtr_ts_accessors(auto forms, auto env, auto stbl) {
  const auto [_seen, specs] = xar_t15_pjtr_ts_collect_forms(forms, env, stbl, AlMap{}, nullptr);
  if (al_is_null(specs)) {
    return "";
  } else {
    return al_bytes_concat(xar_map_list(al_reverse(specs), xar_t15_pjtr_fmt_ts_accessor));
  }
}

/// Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference.
// local
[[nodiscard]] AlVal xar_t15_pjtr_py_proto_tvars_loop(std::string body, int64_t pos, auto acc) {
  const auto i = al_string_find(body, "Protocol[", pos);
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto j = al_string_find(body, "]", al_fx_add(i, int64_t{9}));
    if (j < int64_t{0}) {
      return acc;
    } else {
      const auto inner = al_sub(body, al_fx_add(i, int64_t{9}), j);
      const auto parts = xar_t15_pjtr_split_csv(inner, int64_t{0}, al_len(inner), int64_t{0}, nullptr);
      return xar_t15_pjtr_py_proto_tvars_loop(
        body,
        al_fx_add(j, int64_t{1}),
        xar_t15_pjtr_dedup_add(parts, acc)
      );
    }
  }
}

/// Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces.
// local
[[nodiscard]] std::string xar_t15_pjtr_ltrim(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return "";
  } else if (al_at(s, i) <= int64_t{32}) {
    return xar_t15_pjtr_ltrim(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return al_sub(s, i, n);
  }
}

/// Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry.
// local
[[nodiscard]] AlVal xar_t15_pjtr_split_csv(std::string s, int64_t i, int64_t n, int64_t st, auto acc) {
  if (i >= n) {
    const auto tok = xar_trim(xar_t15_pjtr_ltrim(al_sub(s, st, n), int64_t{0}, al_fx_sub(n, st)));
    return al_reverse(al_if((al_len(tok) > int64_t{0}), [&]() { return al_cons(tok, acc); }, [&]() { return acc; }));
  } else if (al_at(s, i) == int64_t{44}) {
    const auto tok = xar_trim(xar_t15_pjtr_ltrim(al_sub(s, st, i), int64_t{0}, al_fx_sub(i, st)));
    return xar_t15_pjtr_split_csv(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_if((al_len(tok) > int64_t{0}), [&]() { return al_cons(tok, acc); }, [&]() { return acc; })
    );
  } else {
    return xar_t15_pjtr_split_csv(s, al_fx_add(i, int64_t{1}), n, st, acc);
  }
}

/// Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`.
// local
[[nodiscard]] std::string xar_t15_pjtr_prelude_py(std::string body) {
  const auto tvs = xar_t15_pjtr_py_proto_tvars_loop(body, int64_t{0}, nullptr);
  const auto has_rec = xar_str_contains_p(body, "Annotated[dict[");
  const auto has_t15 = al_or(
    (!al_is_null(tvs)),
    [&]() -> AlVal {
      return al_or(has_rec, [&]() -> AlVal { return xar_str_contains_p(body, "__xar_w0"); });
    }
  );
  const auto tv_s = [&]() -> AlVal {
    if (al_is_null(tvs)) {
      return "";
    } else {
      return al_cat("from typing import TypeVar\n", al_bytes_concat(xar_map_list(
        tvs,
        [=](auto v) -> AlVal {
          return al_cat(v, " = TypeVar(\"", v, "\")\n");
        }
      )));
    }
  }();
  const auto ann_s = (al_truthy(has_rec) ? "from typing import Annotated, Any\n" : "");
  const auto mput = [&]() -> AlVal {
    if (al_truthy(has_rec) &&
      al_truthy(xar_str_contains_p(body, "map_put(")) &&
      (!(al_truthy(xar_str_contains_p(body, "def map_put("))))) {
      return "def map_put(m, k, v): return {**m, k: v}\n";
    } else {
      return "";
    }
  }();
  const auto mdel = [&]() -> AlVal {
    if (al_truthy(has_rec) &&
      al_truthy(xar_str_contains_p(body, "map_del(")) &&
      (!(al_truthy(xar_str_contains_p(body, "def map_del("))))) {
      return "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n";
    } else {
      return "";
    }
  }();
  const auto cons_s = [&]() -> AlVal {
    if (al_truthy(has_t15) &&
      al_truthy(xar_str_contains_p(body, "cons(")) &&
      (!(al_truthy(xar_str_contains_p(body, "def cons("))))) {
      return "def cons(a, b): return (a, b)\n";
    } else {
      return "";
    }
  }();
  return al_cat(tv_s, ann_s, mput, mdel, cons_s);
}

/// Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced.
// local
[[nodiscard]] std::string xar_t15_pjtr_prelude_jsts(std::string body, bool is_ts) {
  const auto has_alrec = al_and(is_ts, [&]() -> AlVal { return xar_str_contains_p(body, "AlRecord<"); });
  const auto has_rec = al_or(
    has_alrec,
    [&]() -> AlVal {
      return al_or(
        al_and(
          is_ts,
          [&]() -> AlVal {
            return xar_str_contains_p(body, "ReadonlyMap<unknown, unknown>");
          }
        ),
        [&]() -> AlVal {
          return al_and((!is_ts), [&]() -> AlVal { return xar_str_contains_p(body, "Map<symbol, *>"); });
        }
      );
    }
  );
  const auto has_t15 = al_or(
    has_rec,
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(body, "__xar_w0"),
        [&]() -> AlVal {
          return al_or(
            xar_str_contains_p(body, "Object.freeze({"),
            [&]() -> AlVal {
              return xar_str_contains_p(body, "export const ");
            }
          );
        }
      );
    }
  );
  const auto alrec_s = (al_truthy(has_alrec) ? "type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n" : "");
  const auto a = (is_ts ? ": any" : "");
  const auto mput = [&]() -> AlVal {
    if (al_truthy(has_rec) &&
      al_truthy(xar_str_contains_p(body, "mapPut(")) &&
      (!(al_truthy(xar_str_contains_p(body, "function mapPut("))))) {
      return al_cat("function mapPut(m", a, ", k", a, ", v", a, ")", a, " { const out = new Map(m); out.set(k, v); return out; }\n");
    } else {
      return "";
    }
  }();
  const auto mdel = [&]() -> AlVal {
    if (al_truthy(has_rec) &&
      al_truthy(xar_str_contains_p(body, "mapDel(")) &&
      (!(al_truthy(xar_str_contains_p(body, "function mapDel("))))) {
      return al_cat("function mapDel(m", a, ", k", a, ")", a, " { const out = new Map(m); out.delete(k); return out; }\n");
    } else {
      return "";
    }
  }();
  const auto cons_s = [&]() -> AlVal {
    if (al_truthy(has_t15) &&
      al_truthy(xar_str_contains_p(body, "cons(")) &&
      (!(al_truthy(xar_str_contains_p(body, "function cons"))))) {
      if (is_ts) {
        return "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n";
      } else {
        return "function cons(a, b) { return [a, b]; }\n";
      }
    } else {
      return "";
    }
  }();
  return al_cat(alrec_s, mput, mdel, cons_s);
}

/// Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them.
// local
[[nodiscard]] std::string xar_t15_pjtr_prelude_rust(std::string body) {
  const auto has_t15 = al_or(
    xar_str_contains_p(body, " where "),
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(body, "> for "),
        [&]() -> AlVal {
          return xar_str_contains_p(body, ">::");
        }
      );
    }
  );
  const auto cons_s = [&]() -> AlVal {
    if (al_truthy(has_t15) &&
      al_truthy(xar_str_contains_p(body, "cons(")) &&
      (!(al_truthy(xar_str_contains_p(body, "fn cons"))))) {
      return "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n";
    } else {
      return "";
    }
  }();
  const auto cat_s = [&]() -> AlVal {
    if (al_truthy(has_t15) &&
      al_truthy(xar_str_contains_p(body, "concat(")) &&
      (!(al_truthy(xar_str_contains_p(body, "fn concat"))))) {
      return "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n";
    } else {
      return "";
    }
  }();
  return al_cat(cons_s, cat_s);
}

/// Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`).
[[nodiscard]] std::string xar_t15_pjtr_prelude(std::string body, std::string lang) {
  if (al_equal(lang, "py")) {
    return xar_t15_pjtr_prelude_py(body);
  } else if (al_equal(lang, "ts")) {
    return xar_t15_pjtr_prelude_jsts(body, true);
  } else if (al_equal(lang, "js")) {
    return xar_t15_pjtr_prelude_jsts(body, false);
  } else if (al_equal(lang, "rust")) {
    return xar_t15_pjtr_prelude_rust(body);
  } else {
    return "";
  }
}

/// Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end.
// local
[[nodiscard]] std::string xar_t15_compact_record_items(auto items, int64_t col, std::string sep, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else if (al_eq(al_head(items), al_sym("&open")) && al_is_pair(al_tail(items))) {
    return al_bytes_concat(al_reverse(al_cons(al_cat(sep, "&open ", xar_fmt_compact_flat(al_head(al_tail(items)))), acc)));
  } else {
    return xar_t15_compact_record_items(
      al_tail(items),
      col,
      sep,
      al_cons(xar_fmt_compact_node(al_head(items), col), al_cons(sep, acc))
    );
  }
}

/// Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping.
// local
[[nodiscard]] std::string xar_t15_go_prelude_narrow(AlMap used) {
  return xar_cge_m_prelude(
    used,
    "alNarrow"("func alNarrow[T any](x any) T {\n", "\tvar zero T\n", "\tif x == nil { return zero }\n", "\tif v, ok := x.(T); ok { return v }\n", "\tswitch any(zero).(type) {\n", "\tcase int64:\n", "\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n", "\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n", "\tcase *int64:\n", "\t\tswitch n := x.(type) {\n", "\t\tcase int64: return any(&n).(T)\n", "\t\tcase int: v := int64(n); return any(&v).(T)\n", "\t\t}\n", "\tcase *string:\n", "\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n", "\tcase *bool:\n", "\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n", "\tcase *float64:\n", "\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n", "\t}\n", "\treturn x.(T)\n", "}\n"),
    "alSliceHeadOpt"("func alSliceHeadOpt[T any](xs []T) *T {\n", "\tif len(xs) == 0 { return nil }\n", "\tv := xs[0]\n", "\treturn &v\n", "}\n")
  );
}

