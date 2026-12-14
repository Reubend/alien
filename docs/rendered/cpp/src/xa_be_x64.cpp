// [Alien pure view (cpp) | 196 fns, 0 structs | 0 effectful]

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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

/// List of x86-64 register names, labels, or symbol strings.
using XaBeX64StrList = std::vector<std::string>;

/// List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen.
using XaBeX64I64List = std::vector<int64_t>;

/// Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs.
using XaBeX64I64Pair = std::pair<int64_t, int64_t>;

/// Map from integer vreg or slot indices to 64-bit stack frame offsets.
using XaBeX64SlotMap = std::unordered_map<int64_t, int64_t>;

/// Association list pairing physical register names with saved stack offsets.
using XaBeX64RegOffList = std::vector<std::pair<std::string, int64_t>>;

/// Generic association list mapping keys of type `k` to values of type `v`.
template <typename K = AlVal, typename V = AlVal>
using XaBeX64Alist = std::vector<std::pair<K, V>>;

[[nodiscard]] AlVal xa_be_x64_norm_qval_take(auto k, auto rem, auto valstk, auto acc);
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_2(auto rt_name);
[[nodiscard]] AlVal xa_be_x64_switch_jtbl_info(auto args, auto valtbl);
[[nodiscard]] AlVal xa_be_x64_insts_have_call_p(auto insts, auto i, auto n);
[[nodiscard]] XaBeX64I64List xa_be_x64_fr_xmm_cands(auto fr);
[[nodiscard]] AlVal xa_be_x64_vec_to_list(auto v);
[[nodiscard]] AlVal xa_be_x64_load_const_reg(auto op, auto reg, auto box_int_p, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_x64_vreg_loc_slow(auto vname, auto vid, auto loc_map, auto fr);
[[nodiscard]] AlVal xa_be_x64_mir_inst_op(auto ins, auto opstr, auto c0, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto nogc_fns);
[[nodiscard]] AlVal xa_be_x64_insts_open_region_p(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_be_x64_mir_cold_call(auto op, auto mi, auto nogc_only_p);
[[nodiscard]] AlVal xa_be_x64_noreturn_rt_p(auto nm);
[[nodiscard]] AlVal xa_be_x64_fpx_soft_nogc_p(auto nm);

/// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
/// ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
[[nodiscard]] AlVal xa_be_x64_fixnum_fits(auto n) {
  return ((n >= int64_t{-1152921504606846976LL}) && (n <= int64_t{1152921504606846975LL}));
}

/// Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
/// encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
[[nodiscard]] AlVal xa_be_x64_i32_fits(auto n) {
  return ((n >= int64_t{-2147483648}) && (n <= int64_t{2147483647}));
}

/// Round a non-negative byte size up to the next multiple of the alignment
/// boundary for stack frames, SIMD spill slots, and static data objects.
[[nodiscard]] int64_t xa_be_x64_align_up(int64_t n, int64_t align) {
  if ((align <= int64_t{1}) || (n <= int64_t{0})) {
    if (n < int64_t{0}) {
      return int64_t{0};
    } else {
      return n;
    }
  } else {
    const auto rem = al_mod(n, align);
    if (rem == int64_t{0}) {
      return n;
    } else {
      return al_fx_add(n, al_fx_sub(align, rem));
    }
  }
}

/// Return the larger of two fixnums; used when sizing per-function staging slots.
[[nodiscard]] int64_t xa_be_x64_max2(int64_t a, int64_t b) {
  if (a >= b) {
    return a;
  } else {
    return b;
  }
}

/// Structural membership predicate over a list; used to avoid forbidden scratch
/// registers when picking temporary GPRs or XMM registers.
template <typename A = AlVal>
[[nodiscard]] bool xa_be_x64_in_list_p(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_be_x64_in_list_p(x, al_tail(xs));
  }
}

/// Tail-recursive accumulator that joins diagnostic items with "; " separators.
[[nodiscard]] AlVal xa_be_x64_join_errs_loop(auto errs, auto acc) {
  if (al_is_null(errs)) {
    return acc;
  } else if (al_is_pair(errs)) {
    const auto s = al_if(al_is_str(al_head(errs)), [&]() { return al_head(errs); }, [&]() { return al_format_sexp(al_head(errs)); });
    return xa_be_x64_join_errs_loop(
      al_tail(errs),
      al_if(al_equal(acc, ""), [&]() { return s; }, [&]() { return xa_cat3(acc, "; ", s); })
    );
  } else {
    if (al_is_str(errs)) {
      return errs;
    } else {
      return al_format_sexp(errs);
    }
  }
}

/// Format a list of verification or checker error objects into one diagnostic string.
[[nodiscard]] AlVal xa_be_x64_join_errs(auto errs) {
  return xa_be_x64_join_errs_loop(errs, "");
}

/// Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1.
[[nodiscard]] int64_t xa_be_x64_hex_digit(int64_t cc) {
  if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
    return al_fx_sub(cc, int64_t{48});
  } else if ((cc >= int64_t{97}) && (cc <= int64_t{102})) {
    return al_fx_add(int64_t{10}, al_fx_sub(cc, int64_t{97}));
  } else if ((cc >= int64_t{65}) && (cc <= int64_t{70})) {
    return al_fx_add(int64_t{10}, al_fx_sub(cc, int64_t{65}));
  } else {
    return int64_t{-1};
  }
}

/// Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
[[nodiscard]] AlVal xa_be_x64_parse_hex_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto d = xa_be_x64_hex_digit(al_at(s, i));
    if (d < int64_t{0}) {
      return acc;
    } else {
      return xa_be_x64_parse_hex_loop(s, al_fx_add(i, int64_t{1}), n, ((acc * int64_t{16}) + d));
    }
  }
}

/// Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64.
[[nodiscard]] AlVal xa_be_x64_u64_to_i64(auto u) {
  if (u > int64_t{9223372036854775807LL}) {
    return (u - al_big_int("18446744073709551616"));
  } else {
    return u;
  }
}

/// Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern.
[[nodiscard]] AlVal xa_be_x64_parse_hex_i64(auto s) {
  return xa_be_x64_u64_to_i64(xa_be_x64_parse_hex_loop(s, int64_t{2}, al_len(s), int64_t{0}));
}

/// Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
/// signed 64-bit bit patterns for static f64 boxing and immediate loads.
[[nodiscard]] AlVal xa_be_x64_float_special_bits(auto s) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "inf") || al_equal(low, "+inf")) {
    return int64_t{9218868437227405312LL};
  } else if (al_equal(low, "-inf")) {
    return int64_t{-4503599627370496LL};
  } else if (al_equal(low, "nan")) {
    return int64_t{9221120237041090560LL};
  } else {
    return nullptr;
  }
}

/// Push vector elements in reverse index order onto the quote-normalizer work stack.
[[nodiscard]] AlVal xa_be_x64_norm_qval_push_vec(auto v, auto i, auto n, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xa_be_x64_norm_qval_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      n,
      al_cons(al_list(al_sym("eval"), al_vec_ref(v, i)), stk)
    );
  }
}

/// Convert a compile-time map literal into an association list for quote serialization.
template <typename Tk = AlVal, typename Tv = AlVal>
[[nodiscard]] XaBeX64Alist<Tk, Tv> xa_be_x64_norm_qval_map_alist(std::vector<Tk> ks, std::unordered_map<Tk, Tv> m, XaBeX64Alist<Tk, Tv> acc) {
  if (al_list_empty(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_be_x64_norm_qval_map_alist(al_tail(ks), m, al_cons(al_cons(k, al_get(m, k)), acc));
  }
}

/// Iterative stack machine that rewrites maps and vectors inside quoted AIR data
/// into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
[[nodiscard]] AlVal xa_be_x64_norm_qval_loop(auto stk, auto valstk) {
  if (al_is_null(stk)) {
    if (al_is_pair(valstk)) {
      return al_head(valstk);
    } else {
      return nullptr;
    }
  } else {
    const auto cmd = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(cmd);
    if (al_eq(tag, al_sym("eval"))) {
      const auto x = al_nth(int64_t{1}, cmd);
      if (al_is_map(x)) {
        const auto alist = xa_be_x64_norm_qval_map_alist(al_map_keys(x), x, nullptr);
        return xa_be_x64_norm_qval_loop(
          al_cons(al_list(al_sym("eval"), alist), al_cons(al_list(al_sym("mkmap")), rem)),
          valstk
        );
      } else if (al_is_vec(x)) {
        const auto n = al_len(x);
        return xa_be_x64_norm_qval_loop(
          xa_be_x64_norm_qval_push_vec(
            x,
            al_fx_sub(n, int64_t{1}),
            n,
            al_cons(al_list(al_sym("mkvec"), n), rem)
          ),
          valstk
        );
      } else if (al_is_pair(x)) {
        return xa_be_x64_norm_qval_loop(
          al_cons(al_list(al_sym("eval"), al_head(x)), al_cons(al_list(al_sym("eval"), al_tail(x)), al_cons(al_list(al_sym("mkcons")), rem))),
          valstk
        );
      } else {
        return xa_be_x64_norm_qval_loop(rem, al_cons(x, valstk));
      }
    } else if (al_eq(tag, al_sym("mkcons"))) {
      const auto d = al_head(valstk);
      const auto a = al_head(al_tail(valstk));
      return xa_be_x64_norm_qval_loop(rem, al_cons(al_cons(a, d), al_tail(al_tail(valstk))));
    } else if (al_eq(tag, al_sym("mkmap"))) {
      return xa_be_x64_norm_qval_loop(
        rem,
        al_cons(al_cons(al_sym("__xa_map_lit"), al_head(valstk)), al_tail(valstk))
      );
    } else if (al_eq(tag, al_sym("mkvec"))) {
      return xa_be_x64_norm_qval_take(al_nth(int64_t{1}, cmd), rem, valstk, nullptr);
    } else {
      return xa_be_x64_norm_qval_loop(rem, valstk);
    }
  }
}

/// Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form.
[[nodiscard]] AlVal xa_be_x64_norm_qval_take(auto k, auto rem, auto valstk, auto acc) {
  if (k <= int64_t{0}) {
    return xa_be_x64_norm_qval_loop(rem, al_cons(al_cons(al_sym("__xa_vec_lit"), acc), valstk));
  } else {
    return xa_be_x64_norm_qval_take(
      al_fx_sub(k, int64_t{1}),
      rem,
      al_tail(valstk),
      al_cons(al_head(valstk), acc)
    );
  }
}

/// Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning.
[[nodiscard]] AlVal xa_be_x64_norm_qval(auto x) {
  return xa_be_x64_norm_qval_loop(al_list(al_list(al_sym("eval"), x)), nullptr);
}

/// Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>".
[[nodiscard]] AlVal xa_be_x64_fn_lbl(auto fname, auto fn_lbl_map) {
  const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
  if (al_is_null(h)) {
    return al_cat("xfn_", fname);
  } else {
    return al_nth(int64_t{0}, h);
  }
}

/// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
/// builtin closure lookup immune to user-function label map hijacking.
[[nodiscard]] AlVal xa_be_x64_clo_lbl(auto fname, auto fn_lbl_map) {
  if ((al_len(fname) >= int64_t{7}) &&
    al_equal(al_sub(fname, int64_t{0}, int64_t{7}), "__xa_b_")) {
    const auto bi = xa_builtin_info(al_sub(fname, int64_t{7}, al_len(fname)));
    if (!al_is_null(bi)) {
      return al_nth(int64_t{2}, bi);
    } else {
      return nullptr;
    }
  } else {
    const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
    if (!al_is_null(h)) {
      return al_nth(int64_t{1}, h);
    } else {
      const auto bi = xa_builtin_info(fname);
      if (!al_is_null(bi)) {
        return al_nth(int64_t{2}, bi);
      } else {
        return al_cat("xclo_", fname);
      }
    }
  }
}

/// Look up a compiled function's declared fixed arity in the function label table, or -1.
[[nodiscard]] AlVal xa_be_x64_fn_arity(auto fname, auto fn_lbl_map) {
  const auto h = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
  if (al_is_null(h)) {
    return int64_t{-1};
  } else {
    return al_nth(int64_t{2}, h);
  }
}

/// Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
/// across C/runtime ABI calls.
[[nodiscard]] XaBeX64StrList xa_be_x64_c_clobbers() {
  return sexp(
    "rax",
    "rcx",
    "rdx",
    "rsi",
    "rdi",
    "r8",
    "r9",
    "r10",
    "r11",
    "xmm0",
    "xmm1",
    "xmm2",
    "xmm3",
    "xmm4",
    "xmm5",
    "xmm6",
    "xmm7",
    "xmm8",
    "xmm9",
    "xmm10",
    "xmm11",
    "xmm12",
    "xmm13",
    "xmm14",
    "xmm15"
  );
}

/// Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
/// instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
[[nodiscard]] bool xa_be_x64_rt_variadic_p(std::string rt_name) {
  if ((al_len(rt_name) < int64_t{8}) ||
    (!(al_at_c<3>(rt_name) == int64_t{98})) ||
    (!(al_at_c<4>(rt_name) == int64_t{95}))) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<5>(rt_name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return (al_equal(rt_name, "rt_b_append") ||
            al_equal(rt_name, "rt_b_apply") ||
            al_equal(rt_name, "rt_b_add"));
        }
        case int64_t{101}:
        {
          return al_equal(rt_name, "rt_b_error");
        }
        case int64_t{102}:
        {
          return (al_equal(rt_name, "rt_b_funcall") || al_equal(rt_name, "rt_b_fx_sub_v"));
        }
        case int64_t{108}:
        {
          return al_equal(rt_name, "rt_b_list");
        }
        case int64_t{109}:
        {
          return (al_equal(rt_name, "rt_b_mul") || al_equal(rt_name, "rt_b_map_new"));
        }
        case int64_t{112}:
        {
          return (al_equal(rt_name, "rt_b_print") || al_equal(rt_name, "rt_b_print_err"));
        }
        case int64_t{115}:
        {
          return (al_equal(rt_name, "rt_b_string_append") || al_equal(rt_name, "rt_b_sub"));
        }
        case int64_t{118}:
        {
          return al_equal(rt_name, "rt_b_vec");
        }
        case int64_t{120}:
        {
          return (al_equal(rt_name, "rt_b_xa_jit_sandbox") ||
            al_equal(rt_name, "rt_b_xa_jit_sandbox_stats") ||
            al_equal(rt_name, "rt_b_xa_jit_sandbox_isolated"));
        }
        default: break;
      }
    }
    return false;
  }
}

/// Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves.
// local
[[nodiscard]] AlVal xa_be_x64_ffi_nogc_p(auto nm) {
  return al_or(
    xa_air_ffi_nogc_p(nm),
    [&]() -> AlVal {
      return (al_equal(nm, "rt_ffi_bmi2_probe") ||
        al_equal(nm, "rt_ffi_leb128_dec_bmi2") ||
        al_equal(nm, "rt_ffi_leb128_enc_bmi2"));
    }
  );
}

/// Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
/// safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
[[nodiscard]] bool xa_be_x64_rt_nogc_p(std::string rt_name) {
  if (al_len(rt_name) < int64_t{6}) {
    return false;
  } else if (al_equal(rt_name, "rt_w1d_in_nursery") ||
    al_equal(rt_name, "rt_w1d_vec_writable") ||
    al_equal(rt_name, "rt_w1d_hash_seed") ||
    al_equal(rt_name, "rt_err_i32_rng") ||
    al_equal(rt_name, "rt_err_u8_rng")) {
    return true;
  } else if (al_truthy(xa_be_x64_fpx_soft_nogc_p(rt_name))) {
    return true;
  } else if (al_truthy(xa_word_rt_nogc_p(rt_name))) {
    return true;
  } else if ((al_at_c<3>(rt_name) == int64_t{98}) && (al_at_c<4>(rt_name) == int64_t{95})) {
    const auto xar_case_k = al_at_c<5>(rt_name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{98}:
        {
          return (al_equal(rt_name, "rt_b_bytes_byte") ||
            al_equal(rt_name, "rt_b_bytes_u32_at") ||
            al_equal(rt_name, "rt_b_bytes_find_byte") ||
            al_equal(rt_name, "rt_b_bytes_find_non_ascii") ||
            al_equal(rt_name, "rt_b_bytes_skip_ws") ||
            al_equal(rt_name, "rt_b_bytes_find_html_special") ||
            al_equal(rt_name, "rt_b_bytes_find_byte_in") ||
            al_equal(rt_name, "rt_b_bytes_scan_atom") ||
            al_equal(rt_name, "rt_b_bytes_find_json_special") ||
            al_equal(rt_name, "rt_b_bytes_skip_json_ws"));
        }
        case int64_t{99}:
        {
          return (al_equal(rt_name, "rt_b_char_code") || al_equal(rt_name, "rt_b_char_code_at"));
        }
        case int64_t{101}:
        {
          return (al_equal(rt_name, "rt_b_eq") || al_equal(rt_name, "rt_b_equal"));
        }
        case int64_t{102}:
        {
          return (al_equal(rt_name, "rt_b_fx_add") ||
            al_equal(rt_name, "rt_b_fx_sub") ||
            al_equal(rt_name, "rt_b_fx_mul") ||
            al_equal(rt_name, "rt_b_fx_div") ||
            al_equal(rt_name, "rt_b_fx_mod") ||
            al_equal(rt_name, "rt_b_fx_lt") ||
            al_equal(rt_name, "rt_b_fx_gt") ||
            al_equal(rt_name, "rt_b_fx_le") ||
            al_equal(rt_name, "rt_b_fx_ge") ||
            al_equal(rt_name, "rt_b_fx_eq") ||
            al_equal(rt_name, "rt_b_fxand") ||
            al_equal(rt_name, "rt_b_fxor") ||
            al_equal(rt_name, "rt_b_fxxor") ||
            al_equal(rt_name, "rt_b_fxshl") ||
            al_equal(rt_name, "rt_b_fxshr") ||
            al_equal(rt_name, "rt_b_fx_sub_v") ||
            al_equal(rt_name, "rt_b_functionp") ||
            al_equal(rt_name, "rt_b_futurep") ||
            al_equal(rt_name, "rt_b_f64p") ||
            al_equal(rt_name, "rt_b_f64_vecp") ||
            al_equal(rt_name, "rt_b_f32_vecp") ||
            al_equal(rt_name, "rt_b_f64_vec_len") ||
            al_equal(rt_name, "rt_b_f32_vec_len") ||
            al_equal(rt_name, "rt_b_f64_lt") ||
            al_equal(rt_name, "rt_b_f64_gt") ||
            al_equal(rt_name, "rt_b_f64_eq") ||
            al_equal(rt_name, "rt_b_f64_vec_sum_u") ||
            al_equal(rt_name, "rt_b_f64_vec_dot_u"));
        }
        case int64_t{103}:
        {
          return (al_equal(rt_name, "rt_b_gt") || al_equal(rt_name, "rt_b_ge"));
        }
        case int64_t{105}:
        {
          return (al_equal(rt_name, "rt_b_i64_vecp") ||
            al_equal(rt_name, "rt_b_i32_vecp") ||
            al_equal(rt_name, "rt_b_i64_vec_len") ||
            al_equal(rt_name, "rt_b_i32_vec_len") ||
            al_equal(rt_name, "rt_b_i32_vec_ref"));
        }
        case int64_t{108}:
        {
          return (al_equal(rt_name, "rt_b_len") ||
            al_equal(rt_name, "rt_b_length") ||
            al_equal(rt_name, "rt_b_lt") ||
            al_equal(rt_name, "rt_b_le"));
        }
        case int64_t{109}:
        {
          return (al_equal(rt_name, "rt_b_map_get") ||
            al_equal(rt_name, "rt_b_map_has") ||
            al_equal(rt_name, "rt_b_map_len") ||
            al_equal(rt_name, "rt_b_mapp") ||
            al_equal(rt_name, "rt_b_map_get_raw") ||
            al_equal(rt_name, "rt_b_map_has_raw") ||
            al_equal(rt_name, "rt_b_map_get_sym_raw") ||
            al_equal(rt_name, "rt_b_map_has_sym_raw") ||
            al_equal(rt_name, "rt_b_map_get_id_sub") ||
            al_equal(rt_name, "rt_b_map_get_str_sub"));
        }
        case int64_t{110}:
        {
          return (al_equal(rt_name, "rt_b_null") ||
            al_equal(rt_name, "rt_b_not") ||
            al_equal(rt_name, "rt_b_numberp") ||
            al_equal(rt_name, "rt_b_num_eq") ||
            al_equal(rt_name, "rt_b_nth"));
        }
        case int64_t{112}:
        {
          return (al_equal(rt_name, "rt_b_pairp") || al_equal(rt_name, "rt_b_pidp"));
        }
        case int64_t{114}:
        {
          return (al_equal(rt_name, "rt_b_recv_stash_take") ||
            al_equal(rt_name, "rt_b_recv_stash_put") ||
            al_equal(rt_name, "rt_b_recv_deadline"));
        }
        case int64_t{115}:
        {
          return (al_equal(rt_name, "rt_b_symbolp") ||
            al_equal(rt_name, "rt_b_stringp") ||
            al_equal(rt_name, "rt_b_slicep") ||
            al_equal(rt_name, "rt_b_string_length") ||
            al_equal(rt_name, "rt_b_slice_len") ||
            al_equal(rt_name, "rt_b_string_eq_at") ||
            al_equal(rt_name, "rt_b_string_find") ||
            al_equal(rt_name, "rt_b_slice_ref") ||
            al_equal(rt_name, "rt_b_slice_eq") ||
            al_equal(rt_name, "rt_b_shm_ring_attach") ||
            al_equal(rt_name, "rt_b_shm_ring_close"));
        }
        case int64_t{117}:
        {
          return (al_equal(rt_name, "rt_b_u8_vecp") ||
            al_equal(rt_name, "rt_b_u8_vec_len") ||
            al_equal(rt_name, "rt_b_u8_vec_ref") ||
            al_equal(rt_name, "rt_b_u8_vec_find") ||
            al_equal(rt_name, "rt_b_u8_vec_sum") ||
            al_equal(rt_name, "rt_b_unix_close"));
        }
        case int64_t{118}:
        {
          return (al_equal(rt_name, "rt_b_vecp") || al_equal(rt_name, "rt_b_vec_len"));
        }
        default: break;
      }
    }
    return false;
  } else {
    const auto xar_case_k = al_at_c<3>(rt_name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return (al_equal(rt_name, "rt_arena_enter") ||
            al_equal(rt_name, "rt_arena_exit_mv") ||
            al_equal(rt_name, "rt_arena_unwind_to") ||
            al_equal(rt_name, "rt_arena_unwind_to_depth"));
        }
        case int64_t{98}:
        {
          return al_equal(rt_name, "rt_big_cmp_abs");
        }
        case int64_t{99}:
        {
          return (al_equal(rt_name, "rt_cmp") ||
            al_equal(rt_name, "rt_cmp_i") ||
            al_equal(rt_name, "rt_crc32c_hw"));
        }
        case int64_t{101}:
        {
          return (al_equal(rt_name, "rt_equal_bool") || al_equal(rt_name, "rt_el_core"));
        }
        case int64_t{102}:
        {
          return (al_equal(rt_name, "rt_f64_unbox") ||
            al_equal(rt_name, "rt_f64_from_i64_u") ||
            al_equal(rt_name, "rt_f64_both") ||
            al_equal(rt_name, "rt_fatal_str") ||
            al_truthy(xa_be_x64_ffi_nogc_p(rt_name)));
        }
        case int64_t{109}:
        {
          return al_equal(rt_name, "rt_map_get_str_range");
        }
        case int64_t{114}:
        {
          return (al_equal(rt_name, "rt_rem_slot") || al_equal(rt_name, "rt_ryu_ent_mv"));
        }
        case int64_t{115}:
        {
          return (al_equal(rt_name, "rt_slice_chk") ||
            al_equal(rt_name, "rt_str_range_eq") ||
            al_equal(rt_name, "rt_sha256_blocks_shani") ||
            al_equal(rt_name, "rt_sha1_blocks_shani"));
        }
        case int64_t{118}:
        {
          return (al_equal(rt_name, "rt_val_to_i64") || al_equal(rt_name, "rt_val_to_raw_i64"));
        }
        case int64_t{120}:
        {
          return (al_equal(rt_name, "rt_x64_detect_avx2_fma") ||
            al_equal(rt_name, "rt_x64_detect_avx512vl_dq") ||
            al_equal(rt_name, "rt_x64_detect_sse41") ||
            al_equal(rt_name, "rt_x64_detect_sha_ni"));
        }
        default: break;
      }
    }
    return false;
  }
}

/// `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i').
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_b_lo(auto rt_name, auto c5) {
  const auto xar_case_k = c5;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{97}:
      {
        if (al_equal(rt_name, "rt_b_at") ||
          al_equal(rt_name, "rt_b_assoc") ||
          al_equal(rt_name, "rt_b_append_file")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{98}:
      {
        if (al_equal(rt_name, "rt_b_bytes_byte") ||
          al_equal(rt_name, "rt_b_bytes_u32") ||
          al_equal(rt_name, "rt_b_bytes_u64") ||
          al_equal(rt_name, "rt_b_bytes_concat")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_bytes_u32_at") ||
          al_equal(rt_name, "rt_b_bytes_u64_at") ||
          al_equal(rt_name, "rt_b_bytes_i64_at") ||
          al_equal(rt_name, "rt_b_bytes_skip_ws") ||
          al_equal(rt_name, "rt_b_bytes_find_non_ascii") ||
          al_equal(rt_name, "rt_b_bytes_find_html_special") ||
          al_equal(rt_name, "rt_b_bytes_scan_atom")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_bytes_patch_u32") ||
          al_equal(rt_name, "rt_b_bytes_write_file") ||
          al_equal(rt_name, "rt_b_bytes_find_byte")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{99}:
      {
        if (al_equal(rt_name, "rt_b_cons")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_car") ||
          al_equal(rt_name, "rt_b_cdr") ||
          al_equal(rt_name, "rt_b_cadr") ||
          al_equal(rt_name, "rt_b_cddr") ||
          al_equal(rt_name, "rt_b_caar") ||
          al_equal(rt_name, "rt_b_cdar") ||
          al_equal(rt_name, "rt_b_char_code")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_char_code_at")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_cli_args")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{101}:
      {
        if (al_equal(rt_name, "rt_b_eq") ||
          al_equal(rt_name, "rt_b_equal") ||
          al_equal(rt_name, "rt_b_elt")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{102}:
      {
        if (al_equal(rt_name, "rt_b_fx_add") ||
          al_equal(rt_name, "rt_b_fx_sub") ||
          al_equal(rt_name, "rt_b_fx_mul") ||
          al_equal(rt_name, "rt_b_fx_div") ||
          al_equal(rt_name, "rt_b_fx_mod") ||
          al_equal(rt_name, "rt_b_fx_lt") ||
          al_equal(rt_name, "rt_b_fx_gt") ||
          al_equal(rt_name, "rt_b_fx_le") ||
          al_equal(rt_name, "rt_b_fx_ge") ||
          al_equal(rt_name, "rt_b_fx_eq") ||
          al_equal(rt_name, "rt_b_fxand") ||
          al_equal(rt_name, "rt_b_fxor") ||
          al_equal(rt_name, "rt_b_fxxor") ||
          al_equal(rt_name, "rt_b_fxshl") ||
          al_equal(rt_name, "rt_b_fxshr") ||
          al_equal(rt_name, "rt_b_f64_add") ||
          al_equal(rt_name, "rt_b_f64_sub") ||
          al_equal(rt_name, "rt_b_f64_mul") ||
          al_equal(rt_name, "rt_b_f64_div") ||
          al_equal(rt_name, "rt_b_f64_lt") ||
          al_equal(rt_name, "rt_b_f64_gt") ||
          al_equal(rt_name, "rt_b_f64_eq") ||
          al_equal(rt_name, "rt_b_f64_vec_ref") ||
          al_equal(rt_name, "rt_b_f64_vec_dot") ||
          al_equal(rt_name, "rt_b_f64_vec_dot_u") ||
          al_equal(rt_name, "rt_b_f64_vec_add") ||
          al_equal(rt_name, "rt_b_f64_vec_mul") ||
          al_equal(rt_name, "rt_b_f64_vec_scale") ||
          al_equal(rt_name, "rt_b_f32_vec_make") ||
          al_equal(rt_name, "rt_b_f32_vec_ref") ||
          al_equal(rt_name, "rt_b_f32_vec_dot") ||
          al_equal(rt_name, "rt_b_f32_vec_add") ||
          al_equal(rt_name, "rt_b_f32_vec_scale")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_functionp") ||
          al_equal(rt_name, "rt_b_futurep") ||
          al_equal(rt_name, "rt_b_f64p") ||
          al_equal(rt_name, "rt_b_f64_vecp") ||
          al_equal(rt_name, "rt_b_f32_vecp") ||
          al_equal(rt_name, "rt_b_f64") ||
          al_equal(rt_name, "rt_b_f64_i64") ||
          al_equal(rt_name, "rt_b_f64_to_int") ||
          al_equal(rt_name, "rt_b_f64_to_str") ||
          al_equal(rt_name, "rt_b_f64_sqrt") ||
          al_equal(rt_name, "rt_b_f64_floor") ||
          al_equal(rt_name, "rt_b_f64_ceil") ||
          al_equal(rt_name, "rt_b_f64_trunc") ||
          al_equal(rt_name, "rt_b_format_sexp") ||
          al_equal(rt_name, "rt_b_format_program") ||
          al_equal(rt_name, "rt_b_force") ||
          al_equal(rt_name, "rt_b_future") ||
          al_equal(rt_name, "rt_b_f64_vec_from_list") ||
          al_equal(rt_name, "rt_b_f64_vec_len") ||
          al_equal(rt_name, "rt_b_f64_vec_sum") ||
          al_equal(rt_name, "rt_b_f64_vec_sum_u") ||
          al_equal(rt_name, "rt_b_f64_vec_scale_u") ||
          al_equal(rt_name, "rt_b_f32_vec_from_list") ||
          al_equal(rt_name, "rt_b_f32_vec_len") ||
          al_equal(rt_name, "rt_b_f32_vec_sum")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_f64_vec_axpy_u")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_f64_vec_axpy") ||
          al_equal(rt_name, "rt_b_f64_vec_set") ||
          al_equal(rt_name, "rt_b_f32_vec_set")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{103}:
      {
        if (al_equal(rt_name, "rt_b_gt") || al_equal(rt_name, "rt_b_ge")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{104}:
      {
        if (al_equal(rt_name, "rt_b_hmac_sha256")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{105}:
      {
        if (al_equal(rt_name, "rt_b_int") ||
          al_equal(rt_name, "rt_b_i64_vecp") ||
          al_equal(rt_name, "rt_b_i32_vecp") ||
          al_equal(rt_name, "rt_b_i64_vec_from_list") ||
          al_equal(rt_name, "rt_b_i64_vec_len") ||
          al_equal(rt_name, "rt_b_i64_vec_sum") ||
          al_equal(rt_name, "rt_b_i32_vec_from_list") ||
          al_equal(rt_name, "rt_b_i32_vec_len") ||
          al_equal(rt_name, "rt_b_i32_vec_sum")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_i64_vec_make") ||
          al_equal(rt_name, "rt_b_i64_vec_ref") ||
          al_equal(rt_name, "rt_b_i32_vec_make") ||
          al_equal(rt_name, "rt_b_i32_vec_ref") ||
          al_equal(rt_name, "rt_b_i32_vec_add") ||
          al_equal(rt_name, "rt_b_i32_vec_dot")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_i64_vec_set") || al_equal(rt_name, "rt_b_i32_vec_set")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x').
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_b_hi(auto rt_name, auto c5) {
  const auto xar_case_k = c5;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{108}:
      {
        if (al_equal(rt_name, "rt_b_len") || al_equal(rt_name, "rt_b_length")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_lt") || al_equal(rt_name, "rt_b_le")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{109}:
      {
        if (al_equal(rt_name, "rt_b_map_get") ||
          al_equal(rt_name, "rt_b_map_has") ||
          al_equal(rt_name, "rt_b_map_del") ||
          al_equal(rt_name, "rt_b_map_get_raw") ||
          al_equal(rt_name, "rt_b_map_has_raw") ||
          al_equal(rt_name, "rt_b_map_get_sym_raw") ||
          al_equal(rt_name, "rt_b_map_has_sym_raw") ||
          al_equal(rt_name, "rt_b_map_merge") ||
          al_equal(rt_name, "rt_b_member") ||
          al_equal(rt_name, "rt_b_make_pid")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_map_put") ||
          al_equal(rt_name, "rt_b_map_fold") ||
          al_equal(rt_name, "rt_b_map_get_id_sub") ||
          al_equal(rt_name, "rt_b_map_get_str_sub")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_b_mapp") ||
          al_equal(rt_name, "rt_b_map_len") ||
          al_equal(rt_name, "rt_b_map_keys") ||
          al_equal(rt_name, "rt_b_map_from_pairs") ||
          al_equal(rt_name, "rt_b_mmap_file") ||
          al_equal(rt_name, "rt_b_monitor")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_make_map")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{110}:
      {
        if (al_equal(rt_name, "rt_b_nth")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_null") ||
          al_equal(rt_name, "rt_b_not") ||
          al_equal(rt_name, "rt_b_numberp") ||
          al_equal(rt_name, "rt_b_number_to_string")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_num_eq") || al_equal(rt_name, "rt_b_node_listen")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_node_connect")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{112}:
      {
        if (al_equal(rt_name, "rt_b_pairp") ||
          al_equal(rt_name, "rt_b_pidp") ||
          al_equal(rt_name, "rt_b_parse_lisp") ||
          al_equal(rt_name, "rt_b_par_run") ||
          al_equal(rt_name, "rt_b_print_str") ||
          al_equal(rt_name, "rt_b_print_err_str") ||
          al_equal(rt_name, "rt_b_proc_spawn") ||
          al_equal(rt_name, "rt_b_proc_read_line") ||
          al_equal(rt_name, "rt_b_proc_wait")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_pmap") ||
          al_equal(rt_name, "rt_b_pmap_vec") ||
          al_equal(rt_name, "rt_b_proc_write")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_put")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_b_pfold")) {
          return int64_t{4};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{114}:
      {
        if (al_equal(rt_name, "rt_b_reverse") ||
          al_equal(rt_name, "rt_b_read_file") ||
          al_equal(rt_name, "rt_b_recv_timeout") ||
          al_equal(rt_name, "rt_b_recv_deadline") ||
          al_equal(rt_name, "rt_b_recv_mbox_raw") ||
          al_equal(rt_name, "rt_b_recv_stash_put")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_read_line") ||
          al_equal(rt_name, "rt_b_recv") ||
          al_equal(rt_name, "rt_b_recv_stash_take")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{115}:
      {
        if (al_equal(rt_name, "rt_b_symbolp") ||
          al_equal(rt_name, "rt_b_stringp") ||
          al_equal(rt_name, "rt_b_slicep") ||
          al_equal(rt_name, "rt_b_string_length") ||
          al_equal(rt_name, "rt_b_slice_len") ||
          al_equal(rt_name, "rt_b_str") ||
          al_equal(rt_name, "rt_b_sym") ||
          al_equal(rt_name, "rt_b_string_downcase") ||
          al_equal(rt_name, "rt_b_string_to_symbol") ||
          al_equal(rt_name, "rt_b_symbol_to_string") ||
          al_equal(rt_name, "rt_b_string_to_number") ||
          al_equal(rt_name, "rt_b_sha256") ||
          al_equal(rt_name, "rt_b_sys_stat") ||
          al_equal(rt_name, "rt_b_sys_lstat") ||
          al_equal(rt_name, "rt_b_sys_readlink") ||
          al_equal(rt_name, "rt_b_sys_mkdir") ||
          al_equal(rt_name, "rt_b_sys_unlink") ||
          al_equal(rt_name, "rt_b_sys_readdir") ||
          al_equal(rt_name, "rt_b_sys_random_bytes") ||
          al_equal(rt_name, "rt_b_slice_to_string") ||
          al_equal(rt_name, "rt_b_slice_to_symbol") ||
          al_equal(rt_name, "rt_b_shm_ring_attach") ||
          al_equal(rt_name, "rt_b_shm_ring_close")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_string_ref") ||
          al_equal(rt_name, "rt_b_string_join") ||
          al_equal(rt_name, "rt_b_spawn") ||
          al_equal(rt_name, "rt_b_send") ||
          al_equal(rt_name, "rt_b_sys_rename") ||
          al_equal(rt_name, "rt_b_sys_exec") ||
          al_equal(rt_name, "rt_b_sys_fd_read_bytes") ||
          al_equal(rt_name, "rt_b_slice_ref") ||
          al_equal(rt_name, "rt_b_slice_eq")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_substring") ||
          al_equal(rt_name, "rt_b_string_eq_at") ||
          al_equal(rt_name, "rt_b_string_find") ||
          al_equal(rt_name, "rt_b_slice") ||
          al_equal(rt_name, "rt_b_shm_ring_call") ||
          al_equal(rt_name, "rt_b_sys_fd_read_ptr") ||
          al_equal(rt_name, "rt_b_sys_fd_read_exact_ptr") ||
          al_equal(rt_name, "rt_b_sys_fd_write_ptr")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_b_sys_fd_write_bytes")) {
          return int64_t{4};
        } else if (al_equal(rt_name, "rt_b_sys_argv") ||
          al_equal(rt_name, "rt_b_sys_time_ns") ||
          al_equal(rt_name, "rt_b_sys_wall_seconds") ||
          al_equal(rt_name, "rt_b_sys_getcwd") ||
          al_equal(rt_name, "rt_b_self")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{117}:
      {
        if (al_equal(rt_name, "rt_b_unix_listen") ||
          al_equal(rt_name, "rt_b_unix_accept") ||
          al_equal(rt_name, "rt_b_unix_connect") ||
          al_equal(rt_name, "rt_b_unix_read_line") ||
          al_equal(rt_name, "rt_b_unix_close") ||
          al_equal(rt_name, "rt_b_u8_vecp") ||
          al_equal(rt_name, "rt_b_u8_vec_from_list") ||
          al_equal(rt_name, "rt_b_u8_vec_len") ||
          al_equal(rt_name, "rt_b_u8_vec_sum")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_unix_write") ||
          al_equal(rt_name, "rt_b_u8_vec_make") ||
          al_equal(rt_name, "rt_b_u8_vec_ref")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_unix_read_line_bounded") ||
          al_equal(rt_name, "rt_b_unix_write_bounded") ||
          al_equal(rt_name, "rt_b_u8_vec_set") ||
          al_equal(rt_name, "rt_b_u8_vec_find")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{118}:
      {
        if (al_equal(rt_name, "rt_b_vec_ref")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_b_vecp") || al_equal(rt_name, "rt_b_vec_len")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_vec_set")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{119}:
      {
        if (al_equal(rt_name, "rt_b_write_stdout")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_write_file") || al_equal(rt_name, "rt_b_write_elf_raw")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{120}:
      {
        if (al_equal(rt_name, "rt_b_xa_try")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_b_xa_jit_call")) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
/// Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_b(auto rt_name) {
  const auto c5 = al_at_c<5>(rt_name);
  if (c5 < int64_t{108}) {
    return xa_be_x64_rt_fixed_arity_b_lo(rt_name, c5);
  } else {
    return xa_be_x64_rt_fixed_arity_b_hi(rt_name, c5);
  }
}

/// Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown).
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_1(auto rt_name) {
  if (al_len(rt_name) < int64_t{6}) {
    return int64_t{-1};
  } else if (al_truthy(xa_word_rt_arity2_p(rt_name))) {
    return int64_t{2};
  } else if (al_truthy(xa_word_rt_arity1_p(rt_name))) {
    return int64_t{1};
  } else if (al_truthy(xa_word_rt_arity4_p(rt_name))) {
    return int64_t{4};
  } else if (al_truthy(xa_word_rt_arity3_p(rt_name))) {
    return int64_t{3};
  } else if (al_truthy(xa_word_rt_arity5_p(rt_name))) {
    return int64_t{5};
  } else if (al_truthy(xa_word_rt_arity6_p(rt_name))) {
    return int64_t{6};
  } else if (al_truthy(xa_word_rt_arity7_p(rt_name))) {
    return int64_t{7};
  } else if (al_truthy(xa_word_rt_arity8_p(rt_name))) {
    return int64_t{8};
  } else if (al_truthy(xa_word_rt_arity9_p(rt_name))) {
    return int64_t{9};
  } else if ((al_at_c<3>(rt_name) == int64_t{98}) && (al_at_c<4>(rt_name) == int64_t{95})) {
    return xa_be_x64_rt_fixed_arity_b(rt_name);
  } else {
    return xa_be_x64_rt_fixed_arity_2(rt_name);
  }
}

/// Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown.
[[nodiscard]] AlVal xa_be_x64_rt_fixed_arity_2(auto rt_name) {
  const auto xar_case_k = al_at_c<3>(rt_name);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{97}:
      {
        if (al_equal(rt_name, "rt_alloc")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_add2") || al_equal(rt_name, "rt_add2_fold")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_alloc_clo")) {
          return int64_t{4};
        } else if (al_equal(rt_name, "rt_arena_enter") || al_equal(rt_name, "rt_arena_exit_mv")) {
          return int64_t{0};
        } else if (al_equal(rt_name, "rt_arena_exit")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_arena_unwind_to") || al_equal(rt_name, "rt_arena_unwind_to_depth")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{99}:
      {
        if (al_equal(rt_name, "rt_cmp") ||
          al_equal(rt_name, "rt_cmp_i") ||
          al_equal(rt_name, "rt_cstr_to_num") ||
          al_equal(rt_name, "rt_call_clo_vec")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_call_clo") || al_equal(rt_name, "rt_crc32c_hw")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_clone_thread")) {
          return int64_t{4};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{100}:
      {
        if (al_equal(rt_name, "rt_div2")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{101}:
      {
        if (al_equal(rt_name, "rt_equal_bool")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_err_i32_rng") || al_equal(rt_name, "rt_err_u8_rng")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{102}:
      {
        if (al_equal(rt_name, "rt_ffi_state_get")) {
          return int64_t{0};
        } else if (al_equal(rt_name, "rt_f64_unbox") ||
          al_equal(rt_name, "rt_f64_from_i64_u") ||
          al_equal(rt_name, "rt_f64_box") ||
          al_equal(rt_name, "rt_f64_box_slow") ||
          al_equal(rt_name, "rt_f64_to_str_raw") ||
          al_equal(rt_name, "rt_fbip_reverse") ||
          al_equal(rt_name, "rt_ffi_alloc_buf") ||
          al_equal(rt_name, "rt_ffi_state_set") ||
          al_equal(rt_name, "rt_ffi_secret_alloc") ||
          al_equal(rt_name, "rt_ffi_handle_new") ||
          al_equal(rt_name, "rt_ffi_handle_get") ||
          al_equal(rt_name, "rt_ffi_handle_take") ||
          al_equal(rt_name, "rt_ffi_handle_poison") ||
          al_equal(rt_name, "rt_ffi_handle_free") ||
          al_equal(rt_name, "rt_ffi_handle_valid_p") ||
          al_equal(rt_name, "rt_ffi_bmi2_probe")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_ffi_free_buf") ||
          al_equal(rt_name, "rt_ffi_zeroize") ||
          al_equal(rt_name, "rt_ffi_cbytes_to_val") ||
          al_equal(rt_name, "rt_ffi_cmutbytes_to_val") ||
          al_equal(rt_name, "rt_ffi_handle_set") ||
          al_equal(rt_name, "rt_ffi_handle_put")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_fbip_vec_set") ||
          al_equal(rt_name, "rt_fbip_map_put") ||
          al_equal(rt_name, "rt_fbip_ffi_read_f64_vec_into") ||
          al_equal(rt_name, "rt_ffi_f64_dot_ptr_u")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_fbip_f64_vec_axpy_u")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_ffi_leb128_dec_bmi2") || al_equal(rt_name, "rt_ffi_leb128_enc_bmi2")) {
          return int64_t{5};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{105}:
      {
        if (al_equal(rt_name, "rt_i64_to_val")) {
          return int64_t{1};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{106}:
      {
        if (al_equal(rt_name, "rt_jit_invoke_tramp")) {
          return int64_t{7};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{109}:
      {
        if (al_equal(rt_name, "rt_mul2") ||
          al_equal(rt_name, "rt_mod2") ||
          al_equal(rt_name, "rt_mul2_fold")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_map_get_str_range")) {
          return int64_t{4};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{110}:
      {
        if (al_equal(rt_name, "rt_neg")) {
          return int64_t{1};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{112}:
      {
        if (al_equal(rt_name, "rt_prim_oob") || al_equal(rt_name, "rt_prim_oob_val")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{114}:
      {
        if (al_equal(rt_name, "rt_rem_slot")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{115}:
      {
        if (al_equal(rt_name, "rt_sub2") ||
          al_equal(rt_name, "rt_str_append2") ||
          al_equal(rt_name, "rt_sub2_fold")) {
          return int64_t{2};
        } else if (al_equal(rt_name, "rt_sb_longjmp")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_slice_chk") ||
          al_equal(rt_name, "rt_str_range_to_str") ||
          al_equal(rt_name, "rt_str_range_to_sym") ||
          al_equal(rt_name, "rt_sha256_blocks_shani") ||
          al_equal(rt_name, "rt_sha1_blocks_shani")) {
          return int64_t{3};
        } else if (al_equal(rt_name, "rt_str_range_eq")) {
          return int64_t{4};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{117}:
      {
        if (al_equal(rt_name, "rt_unwind_return") || al_equal(rt_name, "rt_u64_to_val")) {
          return int64_t{1};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{118}:
      {
        if (al_equal(rt_name, "rt_val_to_i64") || al_equal(rt_name, "rt_val_to_raw_i64")) {
          return int64_t{1};
        } else if (al_equal(rt_name, "rt_vref_f64s") || al_equal(rt_name, "rt_vref_i64s")) {
          return int64_t{2};
        } else {
          return int64_t{-1};
        }
      }
      case int64_t{120}:
      {
        if (al_equal(rt_name, "rt_x64_detect_avx2_fma") ||
          al_equal(rt_name, "rt_x64_detect_avx512vl_dq") ||
          al_equal(rt_name, "rt_x64_detect_sse41") ||
          al_equal(rt_name, "rt_x64_detect_sha_ni")) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
/// driving MIR safepoint flags and call.rt / tailcall.rt lowering.
[[nodiscard]] AlVal xa_be_x64_rt_abi(auto rt_name) {
  const auto var_p = xa_be_x64_rt_variadic_p(al_narrow<std::string>(rt_name));
  const auto arity = al_if(al_truthy(var_p), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_rt_fixed_arity_1(rt_name); });
  const auto gc_p = (!xa_be_x64_rt_nogc_p(al_narrow<std::string>(rt_name)));
  const auto clobs = xa_be_x64_c_clobbers();
  const auto kind = (al_truthy(var_p) ? al_sym("variadic") : al_sym("fixed"));
  return al_list(rt_name, arity, var_p, gc_p, clobs, kind);
}

/// Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1.
[[nodiscard]] AlVal xa_be_x64_gpr_id(auto rname) {
  if (!al_is_str(rname)) {
    return int64_t{-1};
  } else {
    const auto n = al_len(rname);
    if (n == int64_t{3}) {
      if (!(al_at_c<0>(rname) == int64_t{114})) {
        return int64_t{-1};
      } else {
        const auto xar_case_k = al_at_c<1>(rname);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{97}:
            {
              if (al_at_c<2>(rname) == int64_t{120}) {
                return int64_t{0};
              } else {
                return int64_t{-1};
              }
            }
            case int64_t{99}:
            {
              if (al_at_c<2>(rname) == int64_t{120}) {
                return int64_t{1};
              } else {
                return int64_t{-1};
              }
            }
            case int64_t{100}:
            {
              const auto xar_case_k_2 = al_at_c<2>(rname);
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{120}:
                  {
                    return int64_t{2};
                  }
                  case int64_t{105}:
                  {
                    return int64_t{7};
                  }
                  default: break;
                }
              }
              return int64_t{-1};
            }
            case int64_t{98}:
            {
              const auto xar_case_k_2 = al_at_c<2>(rname);
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{120}:
                  {
                    return int64_t{3};
                  }
                  case int64_t{112}:
                  {
                    return int64_t{5};
                  }
                  default: break;
                }
              }
              return int64_t{-1};
            }
            case int64_t{115}:
            {
              const auto xar_case_k_2 = al_at_c<2>(rname);
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{112}:
                  {
                    return int64_t{4};
                  }
                  case int64_t{105}:
                  {
                    return int64_t{6};
                  }
                  default: break;
                }
              }
              return int64_t{-1};
            }
            case int64_t{49}:
            {
              const auto c2 = al_at_c<2>(rname);
              if ((c2 >= int64_t{48}) && (c2 <= int64_t{53})) {
                return al_fx_add(int64_t{10}, al_fx_sub(c2, int64_t{48}));
              } else {
                return int64_t{-1};
              }
            }
            default: break;
          }
        }
        return int64_t{-1};
      }
    } else if (n == int64_t{2}) {
      if (!(al_at_c<0>(rname) == int64_t{114})) {
        return int64_t{-1};
      } else {
        const auto xar_case_k = al_at_c<1>(rname);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{56}:
            {
              return int64_t{8};
            }
            case int64_t{57}:
            {
              return int64_t{9};
            }
            default: break;
          }
        }
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1.
[[nodiscard]] AlVal xa_be_x64_xmm_id(auto rname) {
  if (!al_is_str(rname)) {
    return int64_t{-1};
  } else {
    const auto n = al_len(rname);
    if ((n == int64_t{4}) &&
      (al_at_c<0>(rname) == int64_t{120}) &&
      (al_at_c<1>(rname) == int64_t{109}) &&
      (al_at_c<2>(rname) == int64_t{109})) {
      const auto c3 = al_at_c<3>(rname);
      if ((c3 >= int64_t{48}) && (c3 <= int64_t{57})) {
        return al_fx_sub(c3, int64_t{48});
      } else {
        return int64_t{-1};
      }
    } else if ((n == int64_t{5}) &&
      (al_at_c<0>(rname) == int64_t{120}) &&
      (al_at_c<1>(rname) == int64_t{109}) &&
      (al_at_c<2>(rname) == int64_t{109}) &&
      (al_at_c<3>(rname) == int64_t{49})) {
      const auto c4 = al_at_c<4>(rname);
      if ((c4 >= int64_t{48}) && (c4 <= int64_t{53})) {
        return al_fx_add(int64_t{10}, al_fx_sub(c4, int64_t{48}));
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
/// register id, or -1.
[[nodiscard]] AlVal xa_be_x64_ymm_id(auto rname) {
  if (!al_is_str(rname)) {
    return int64_t{-1};
  } else {
    const auto n = al_len(rname);
    if ((n == int64_t{4}) &&
      (al_at_c<0>(rname) == int64_t{121}) &&
      (al_at_c<1>(rname) == int64_t{109}) &&
      (al_at_c<2>(rname) == int64_t{109})) {
      const auto c3 = al_at_c<3>(rname);
      if ((c3 >= int64_t{48}) && (c3 <= int64_t{57})) {
        return al_fx_sub(c3, int64_t{48});
      } else {
        return int64_t{-1};
      }
    } else if ((n == int64_t{5}) &&
      (al_at_c<0>(rname) == int64_t{121}) &&
      (al_at_c<1>(rname) == int64_t{109}) &&
      (al_at_c<2>(rname) == int64_t{109}) &&
      (al_at_c<3>(rname) == int64_t{49})) {
      const auto c4 = al_at_c<4>(rname);
      if ((c4 >= int64_t{48}) && (c4 <= int64_t{53})) {
        return al_fx_add(int64_t{10}, al_fx_sub(c4, int64_t{48}));
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
/// 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
[[nodiscard]] AlVal xa_be_x64_ymm_loc(auto loc) {
  const auto xid = xa_be_x64_xmm_id(loc);
  if (xid >= int64_t{0}) {
    return al_cat("ymm", al_str(xid));
  } else {
    throw std::runtime_error(al_str(al_cat("x64 SIMD: 256-bit vector not register-resident at a block edge: ", al_format_sexp(loc))));
  }
}

/// Frame descriptor:
/// (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
///      stage-start saved-roots-regs saved-raw-offs raw-off-map
///      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
///      prof-fid prof-off alloca-base alloca-map
///      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
/// Frame accessor: whether the prologue emits a GC-scanned counted slot header.
[[nodiscard]] AlVal xa_be_x64_fr_counted_p(auto fr) {
  return al_at_c<1>(fr);
}

/// Frame accessor: whether the function omits push rbp / mov rbp, rsp completely.
[[nodiscard]] AlVal xa_be_x64_fr_frameless_p(auto fr) {
  return al_at_c<2>(fr);
}

/// Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots.
[[nodiscard]] AlVal xa_be_x64_fr_n_gc_ra(auto fr) {
  return al_at_c<3>(fr);
}

/// Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function.
[[nodiscard]] AlVal xa_be_x64_fr_max_stage(auto fr) {
  return al_at_c<4>(fr);
}

/// Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots).
[[nodiscard]] AlVal xa_be_x64_fr_n_tot(auto fr) {
  return al_at_c<5>(fr);
}

/// Frame accessor: starting GC-slot index of the reusable call/closure staging area.
[[nodiscard]] AlVal xa_be_x64_fr_stage_start(auto fr) {
  return al_at_c<6>(fr);
}

/// Frame accessor: ordered list of callee-saved root GPR names preserved across the call.
[[nodiscard]] AlVal xa_be_x64_fr_saved_roots(auto fr) {
  return al_at_c<7>(fr);
}

/// Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames.
[[nodiscard]] AlVal xa_be_x64_fr_saved_raw_offs(auto fr) {
  return al_at_c<8>(fr);
}

/// Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement.
[[nodiscard]] AlVal xa_be_x64_fr_raw_map(auto fr) {
  return al_at_c<9>(fr);
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0.
[[nodiscard]] AlVal xa_be_x64_fr_tmp0(auto fr) {
  return al_at_c<10>(fr);
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1.
[[nodiscard]] AlVal xa_be_x64_fr_tmp1(auto fr) {
  return al_at_c<11>(fr);
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2.
[[nodiscard]] AlVal xa_be_x64_fr_tmp2(auto fr) {
  return al_at_c<12>(fr);
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3.
[[nodiscard]] AlVal xa_be_x64_fr_tmp3(auto fr) {
  return al_at_c<13>(fr);
}

/// Frame accessor: bytes to subtract from rsp below the pushed GC header+slots.
[[nodiscard]] AlVal xa_be_x64_fr_raw_sub(auto fr) {
  return al_at_c<14>(fr);
}

/// Frame accessor: total 16B-aligned frame bytes allocated below saved rbp.
[[nodiscard]] AlVal xa_be_x64_fr_tot_bytes(auto fr) {
  return al_at_c<15>(fr);
}

/// Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
/// vreg id or a map; read it through xa-air-ra-vrep-get.
[[nodiscard]] AlVal xa_be_x64_fr_vrep_m(auto fr) {
  return al_at_c<16>(fr);
}

/// Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore.
[[nodiscard]] AlVal xa_be_x64_fr_has_simd(auto fr) {
  return al_at_c<17>(fr);
}

/// Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params).
[[nodiscard]] AlVal xa_be_x64_fr_live_m(auto fr) {
  return al_at_c<18>(fr);
}

/// Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled.
[[nodiscard]] AlVal xa_be_x64_fr_prof_fid(auto fr) {
  return al_at_c<19>(fr);
}

/// Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled.
[[nodiscard]] AlVal xa_be_x64_fr_prof_off(auto fr) {
  return al_at_c<20>(fr);
}

/// Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers.
[[nodiscard]] AlVal xa_be_x64_fr_alloca_base(auto fr) {
  return al_at_c<21>(fr);
}

/// Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base.
[[nodiscard]] AlVal xa_be_x64_fr_alloca_map(auto fr) {
  return al_at_c<22>(fr);
}

/// Frame accessor: frame byte offset immediately after the optional profiler timestamp slot.
[[nodiscard]] AlVal xa_be_x64_fr_pos_after_prof(auto fr) {
  return al_at_c<23>(fr);
}

/// Frame accessor: total bytes occupied by GC header and slots above the raw frame area.
[[nodiscard]] AlVal xa_be_x64_fr_top_used(auto fr) {
  return al_at_c<24>(fr);
}

/// Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
/// AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
[[nodiscard]] AlVal xa_be_x64_fr_xloc_map(auto fr) {
  return al_at_c<25>(fr);
}

/// Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
/// frame trimming and compaction never shrink it.
[[nodiscard]] AlVal xa_be_x64_fr_tier2_out_bytes(auto fr) {
  if (al_len(fr) > int64_t{27}) {
    return al_at_c<27>(fr);
  } else {
    return int64_t{0};
  }
}

/// Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)).
[[nodiscard]] AlVal xa_be_x64_attr_flag_p(auto attrs, auto key) {
  const auto h = xa_air_v_get_attr(attrs, key);
  if (al_is_null(h)) {
    return xa_air_v_has_attr_p(attrs, key);
  } else {
    return (!al_is_null(al_tail(h)));
  }
}

/// True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
/// already zero, so an `l.fix.word` tag mask on it is a no-op.
[[nodiscard]] AlVal xa_be_x64_op_shl3_p(auto op, auto air_fn) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(op), xa_air_fn_valtbl(air_fn));
    if (al_is_null(ve) ||
      (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "l.shl"))) ||
      (!(al_is_int(al_nth(int64_t{3}, ve)))) ||
      (!(al_is_int(al_nth(int64_t{4}, ve)))) ||
      (al_nth(int64_t{3}, ve) < int64_t{0}) ||
      (al_nth(int64_t{4}, ve) < int64_t{0}) ||
      (al_nth(int64_t{3}, ve) >= xa_air_v_nblks(xa_air_fn_blocks(air_fn)))) {
      return nullptr;
    } else {
      const auto blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), al_nth(int64_t{3}, ve));
      const auto insts = xa_air_blk_insts(blk);
      const auto dins = al_if((al_nth(int64_t{4}, ve) < xa_air_v_ninsts(insts)), [&]() { return xa_air_v_inst_at(insts, al_nth(int64_t{4}, ve)); }, [&]() { return nullptr; });
      const auto dds = al_if(al_is_null(dins), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(dins); });
      const auto a = al_if(al_is_null(dins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(dins); });
      return ((!al_is_null(dins)) &&
        al_equal(al_str(xa_air_inst_op(dins)), "l.shl") &&
        al_is_pair(dds) &&
        al_is_null(al_tail(dds)) &&
        al_equal(xa_air_v_dst_name(al_head(dds)), xa_air_v_op_arg1(op)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dds))), "i64") &&
        al_is_pair(a) &&
        al_is_pair(al_tail(a)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, a))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, a)) >= int64_t{3}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, a)) < int64_t{64}));
    }
  }
}

/// Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds.
[[nodiscard]] AlVal xa_be_x64_switch_jtbl_scan(auto arms, auto scrut_val_p, auto mn, auto mx, auto n) {
  if (al_is_null(arms)) {
    return al_list(n, mn, mx);
  } else {
    const auto key = xa_air_v_op_arg1(al_head(arms));
    if ((!al_is_int(key)) || al_is_f64(key) || (!al_truthy(xa_be_x64_fixnum_fits(key)))) {
      return nullptr;
    } else {
      const auto nmn = al_if((al_is_null(mn) || (key < mn)), [&]() { return key; }, [&]() { return mn; });
      const auto nmx = al_if((al_is_null(mx) || (key > mx)), [&]() { return key; }, [&]() { return mx; });
      return xa_be_x64_switch_jtbl_scan(
        al_tail(arms),
        scrut_val_p,
        nmn,
        nmx,
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
[[nodiscard]] AlVal xa_be_x64_switch_jtbl_info_fn(auto air_fn, auto args, auto valtbl) {
  return xa_be_leaf_nojt_jinfo(
    xa_be_leaf_nojt_p(air_fn),
    xa_be_x64_switch_jtbl_info(args, valtbl)
  );
}

/// Decide whether a switch terminator qualifies for dense jump-table lowering
/// (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
[[nodiscard]] AlVal xa_be_x64_switch_jtbl_info(auto args, auto valtbl) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto op_scrut = al_head(args);
    const auto sty = xa_air_v_op_type(op_scrut, valtbl);
    const auto scrut_val_p = xa_air_v_type_is_p(sty, "val");
    const auto rev_rest = al_reverse(al_tail(args));
    const auto def_bref = al_head(rev_rest);
    const auto arms = al_reverse(al_tail(rev_rest));
    const auto sc = xa_be_x64_switch_jtbl_scan(arms, scrut_val_p, nullptr, nullptr, int64_t{0});
    if (al_is_null(sc)) {
      return nullptr;
    } else {
      const auto n = al_nth(int64_t{0}, sc);
      const auto mn = al_nth(int64_t{1}, sc);
      const auto mx = al_nth(int64_t{2}, sc);
      const auto span = ((mx - mn) + int64_t{1});
      if ((n >= int64_t{4}) &&
        (span > int64_t{0}) &&
        (span <= int64_t{256}) &&
        (span <= (al_fx_mul(int64_t{2}, n) + int64_t{8}))) {
        return al_list(op_scrut, scrut_val_p, mn, span, arms, def_bref);
      } else {
        return nullptr;
      }
    }
  }
}

/// Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
/// using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
// local
[[nodiscard]] AlVal xa_be_x64_scan_raw_slots(auto vregs, auto i, auto n, auto loc_map, auto loc_vec, auto simd_m, auto max_idx, auto has_simd, auto locs) {
  if (i >= n) {
    return std::vector<AlVal>{simd_m, max_idx, locs, has_simd};
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto simd_p = al_equal(xa_air_ra_vreg_rep(vr), "simd");
    const auto loc = al_if(al_truthy(loc_vec), [&]() { return al_vec_ref(loc_vec, i); }, [&]() { return al_get(loc_map, xa_air_ra_vreg_id(vr)); });
    if (al_truthy(xa_air_ra_raw_slot_p(loc))) {
      const auto sidx = al_nth(int64_t{1}, loc);
      const auto nmax = al_if((sidx > max_idx), [&]() { return sidx; }, [&]() { return max_idx; });
      const auto nsm = al_if(al_truthy(simd_p), [&]() { return al_put(simd_m, sidx, true); }, [&]() { return simd_m; });
      return xa_be_x64_scan_raw_slots(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_map,
        loc_vec,
        nsm,
        nmax,
        al_or(has_simd, [&]() -> AlVal { return simd_p; }),
        al_cons(loc, locs)
      );
    } else {
      return xa_be_x64_scan_raw_slots(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_map,
        loc_vec,
        simd_m,
        max_idx,
        al_or(has_simd, [&]() -> AlVal { return simd_p; }),
        al_cons(loc, locs)
      );
    }
  }
}

/// Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
[[nodiscard]] std::pair<XaBeX64I64List, XaBeX64I64List> xa_be_x64_split_raw_slots(int64_t i, int64_t max_idx, auto simd_m, XaBeX64I64List s16_acc, XaBeX64I64List s8_acc) {
  if (i > max_idx) {
    return std::pair<XaBeX64I64List, XaBeX64I64List>{al_reverse(s16_acc), al_reverse(s8_acc)};
  } else if (al_has(simd_m, i)) {
    return xa_be_x64_split_raw_slots(
      al_fx_add(i, int64_t{1}),
      max_idx,
      simd_m,
      al_cons(i, s16_acc),
      s8_acc
    );
  } else {
    return xa_be_x64_split_raw_slots(
      al_fx_add(i, int64_t{1}),
      max_idx,
      simd_m,
      s16_acc,
      al_cons(i, s8_acc)
    );
  }
}

/// Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot.
[[nodiscard]] XaBeX64SlotMap xa_be_x64_map_16b_slots(XaBeX64I64List slots, int64_t base_pos, XaBeX64SlotMap m) {
  if (al_list_empty(slots)) {
    return m;
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{16});
    return xa_be_x64_map_16b_slots(
      al_tail(slots),
      npos,
      al_put(m, al_head(slots), al_fx_sub(int64_t{0}, npos))
    );
  }
}

/// Assign 8-byte negative rbp offsets to each scalar raw spill slot.
[[nodiscard]] XaBeX64SlotMap xa_be_x64_map_8b_slots(XaBeX64I64List slots, int64_t base_pos, XaBeX64SlotMap m) {
  if (al_list_empty(slots)) {
    return m;
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{8});
    return xa_be_x64_map_8b_slots(
      al_tail(slots),
      npos,
      al_put(m, al_head(slots), al_fx_sub(int64_t{0}, npos))
    );
  }
}

/// Unwrap RA saved-root entries into a plain list of callee-saved GPR names.
[[nodiscard]] XaBeX64StrList xa_be_x64_extract_root_regs(auto saved_roots, XaBeX64StrList acc) {
  if (al_is_null(saved_roots)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(saved_roots);
    const auto r = al_if(al_is_pair(it), [&]() { return al_tail(it); }, [&]() { return it; });
    return xa_be_x64_extract_root_regs(al_tail(saved_roots), al_cons(r, acc));
  }
}

/// Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames.
[[nodiscard]] XaBeX64RegOffList xa_be_x64_map_saved_regs(XaBeX64StrList regs, int64_t base_pos, XaBeX64RegOffList acc) {
  if (al_list_empty(regs)) {
    return al_reverse(acc);
  } else {
    const auto npos = al_fx_add(base_pos, int64_t{8});
    return xa_be_x64_map_saved_regs(
      al_tail(regs),
      npos,
      al_cons(al_cons(al_head(regs), al_fx_sub(int64_t{0}, npos)), acc)
    );
  }
}

/// Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6).
// local
[[nodiscard]] AlVal xa_be_x64_nhr_hdr_scan(auto pairs, auto q12, auto q13) {
  if (al_is_null(pairs)) {
    if ((q12 == int64_t{0}) && (q13 == int64_t{0})) {
      return int64_t{0};
    } else {
      return (int64_t{1515870720} | (al_shl(q12, int64_t{4}) | q13));
    }
  } else {
    const auto p = al_head(pairs);
    const auto rn = al_head(p);
    const auto q = al_shr(al_fx_sub(int64_t{0}, al_tail(p)), int64_t{3});
    if (al_equal(rn, "r12")) {
      if ((q >= int64_t{2}) && (q <= int64_t{6})) {
        return xa_be_x64_nhr_hdr_scan(al_tail(pairs), q, q13);
      } else {
        throw std::runtime_error(al_str("x64: r12 save slot out of compact no-heap-regs range"));
      }
    } else if (al_equal(rn, "r13")) {
      if ((q >= int64_t{2}) && (q <= int64_t{6})) {
        return xa_be_x64_nhr_hdr_scan(al_tail(pairs), q12, q);
      } else {
        throw std::runtime_error(al_str("x64: r13 save slot out of compact no-heap-regs range"));
      }
    } else {
      return xa_be_x64_nhr_hdr_scan(al_tail(pairs), q12, q13);
    }
  }
}

/// Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
/// are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
[[nodiscard]] AlVal xa_be_x64_nhr_hdr_tag(auto saved_raw_offs) {
  return xa_be_x64_nhr_hdr_scan(saved_raw_offs, int64_t{0}, int64_t{0});
}

/// True when a register name list contains either nursery heap register (`r12` or `r13`).
// local
[[nodiscard]] AlVal xa_be_x64_has_heap_reg_p(auto regs) {
  if (al_is_null(regs)) {
    return nullptr;
  } else if (al_equal(al_head(regs), "r12") || al_equal(al_head(regs), "r13")) {
    return true;
  } else {
    return xa_be_x64_has_heap_reg_p(al_tail(regs));
  }
}

/// Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM).
[[nodiscard]] XaBeX64I64Pair xa_be_x64_count_params_kinds(auto params, int64_t gcnt, int64_t fcnt) {
  if (al_is_null(params)) {
    return XaBeX64I64Pair{gcnt, fcnt};
  } else {
    const auto pty = xa_air_v_param_type(al_head(params));
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(pty), [&]() { return "val"; }, [&]() { return pty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_x64_count_params_kinds(al_tail(params), gcnt, al_fx_add(fcnt, int64_t{1}));
    } else {
      return xa_be_x64_count_params_kinds(al_tail(params), al_fx_add(gcnt, int64_t{1}), fcnt);
    }
  }
}

/// Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs.
[[nodiscard]] XaBeX64I64Pair xa_be_x64_count_args_kinds(auto args, int64_t gcnt, int64_t fcnt, auto valtbl) {
  if (al_is_null(args)) {
    return XaBeX64I64Pair{gcnt, fcnt};
  } else {
    const auto oty = xa_air_v_op_type(al_head(args), valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_x64_count_args_kinds(al_tail(args), gcnt, al_fx_add(fcnt, int64_t{1}), valtbl);
    } else {
      return xa_be_x64_count_args_kinds(al_tail(args), al_fx_add(gcnt, int64_t{1}), fcnt, valtbl);
    }
  }
}

/// Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers.
[[nodiscard]] AlVal xa_be_x64_extra_args_need_p(auto args, auto valtbl) {
  const auto kc = xa_be_x64_count_args_kinds(args, int64_t{0}, int64_t{0}, valtbl);
  return ((al_head(kc) > int64_t{6}) || (al_tail(kc) > int64_t{8}));
}

/// Check whether a resolved parallel-copy sequence touches frame-relative scratch slots.
[[nodiscard]] AlVal xa_be_x64_movs_need_tmp_p(auto movs) {
  if (al_is_null(movs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_nth(int64_t{1}, al_head(movs));
    const auto s = al_nth(int64_t{2}, al_head(movs));
    return ((al_is_pair(d) &&
        (al_eq(al_head(d), al_sym("scratch-slot")) ||
          al_eq(al_head(d), al_sym("fp-tmp")) ||
          al_eq(al_head(d), al_sym("fp-tmp2")) ||
          al_eq(al_head(d), al_sym("simd-tmp")) ||
          al_eq(al_head(d), al_sym("simd-tmp2")) ||
          al_eq(al_head(d), al_sym("ymm-tmp")))) ||
      (al_is_pair(s) &&
        (al_eq(al_head(s), al_sym("scratch-slot")) ||
          al_eq(al_head(s), al_sym("fp-tmp")) ||
          al_eq(al_head(s), al_sym("fp-tmp2")) ||
          al_eq(al_head(s), al_sym("simd-tmp")) ||
          al_eq(al_head(s), al_sym("simd-tmp2")) ||
          al_eq(al_head(s), al_sym("ymm-tmp")))));
  }())) {
    return true;
  } else {
    return xa_be_x64_movs_need_tmp_p(al_tail(movs));
  }
}

/// Check whether any RA-generated parallel copy in the function requires frame scratch slots.
[[nodiscard]] AlVal xa_be_x64_parcopies_need_tmp_p(auto pcs) {
  if (al_is_null(pcs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_movs_need_tmp_p(al_nth(int64_t{2}, al_head(pcs))))) {
    return true;
  } else {
    return xa_be_x64_parcopies_need_tmp_p(al_tail(pcs));
  }
}

/// Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
/// (disqualifying frameless leaf emission).
[[nodiscard]] AlVal xa_be_x64_fn_has_any_call_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto term = xa_air_blk_term(blk);
    const auto tm_op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if (al_truthy(xa_be_x64_insts_have_call_p(insts, int64_t{0}, ni)) ||
      al_equal(tm_op, "tailcall.clo") ||
      al_equal(tm_op, "tailcall.rt") ||
      al_equal(tm_op, "h.catch-ret") ||
      (al_equal(tm_op, "trap") &&
        al_is_pair(xa_air_term_args(term)) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(term)))), "user"))) {
      return true;
    } else {
      return xa_be_x64_fn_has_any_call_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op.
[[nodiscard]] AlVal xa_be_x64_insts_have_call_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.ext") ||
      al_equal(op, "call.ext.raw") ||
      al_equal(op, "h.mv.call") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.fill") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "l.memset") ||
      (al_equal(op, "h.clo.new") && (xa_list_len(args) > int64_t{1}))) {
      return true;
    } else {
      return xa_be_x64_insts_have_call_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Compute how many GC-rooted staging qwords one instruction needs across a safepoint
/// (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
[[nodiscard]] AlVal xa_be_x64_inst_stage_need(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
  } else if (al_equal(op, "call.rt")) {
    const auto rt_name = xa_air_v_callee_name(args);
    if (al_is_str(rt_name) && xa_be_x64_rt_variadic_p(rt_name)) {
      return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "h.arena.exit")) {
    if (xa_list_len(dsts) > int64_t{1}) {
      return xa_list_len(args);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "h.clo.new") && (xa_list_len(args) > int64_t{1})) {
    return xa_list_len(args);
  } else if (al_equal(op, "l.alloc.fill")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap.
[[nodiscard]] AlVal xa_be_x64_term_stage_need(auto term) {
  if (al_is_null(term)) {
    return int64_t{0};
  } else {
    const auto op = al_str(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    if (al_equal(op, "tailcall.clo")) {
      return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
    } else if (al_equal(op, "tailcall.rt")) {
      const auto rt_name = xa_air_v_callee_name(args);
      if (al_is_str(rt_name) && xa_be_x64_rt_variadic_p(rt_name)) {
        return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(op, "trap")) {
      if (al_is_pair(args) && al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")) {
        return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  }
}

/// Compute the maximum staging slot requirement across a single block's instructions.
[[nodiscard]] AlVal xa_be_x64_blk_max_stage(auto insts, auto i, auto n, auto mx) {
  if (i >= n) {
    return mx;
  } else {
    const auto need = xa_be_x64_inst_stage_need(xa_air_v_inst_at(insts, i));
    return xa_be_x64_blk_max_stage(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_max2(al_narrow<int64_t>(mx), need)
    );
  }
}

/// True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
/// so no fixed-register clobbers and no rbx save slot).
[[nodiscard]] AlVal xa_be_x64_cpu_has_flag_p(auto args) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_head(args)),
        [&]() -> AlVal {
          return al_and(
            al_is_str(xa_air_v_op_arg1(al_head(args))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto f = al_string_downcase(xa_air_v_op_arg1(al_head(args)));
                return (al_equal(f, "avx2-fma") || al_equal(f, "f16c") || al_equal(f, "sse41"));
              }();
            }
          );
        }
      );
    }
  );
}

/// Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3].
[[nodiscard]] AlVal xa_be_x64_inst_may_use_tmp_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  return (al_equal(op, "l.bswap") ||
    al_equal(op, "l.rotr32") ||
    (al_equal(op, "l.cpu.has") && (!al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(ins))))) ||
    al_equal(op, "l.fence") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.xchg") ||
    al_equal(op, "l.xadd") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax") ||
    al_equal(op, "l.fcmp") ||
    al_equal(op, "l.cvt.i64.f64") ||
    al_equal(op, "l.cvt.f64.i64") ||
    al_equal(op, "l.cvt.f32.f64") ||
    al_equal(op, "l.cvt.f64.f32") ||
    al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf") ||
    al_equal(op, "l.mul.ovf") ||
    al_equal(op, "l.add.c") ||
    al_equal(op, "l.sub.c") ||
    al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.tc.load") ||
    al_equal(op, "l.tc.store") ||
    al_equal(op, "v.load") ||
    al_equal(op, "v.store") ||
    al_equal(op, "v.add") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "v.cmpeq") ||
    al_equal(op, "v.cmpgt") ||
    al_equal(op, "v.movemask") ||
    al_equal(op, "v.broadcast") ||
    al_equal(op, "v.pack") ||
    al_equal(op, "v.packh") ||
    al_equal(op, "v.reduce") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
}

/// Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
/// that may require rbp-relative scratch slots.
[[nodiscard]] AlVal xa_be_x64_term_may_use_tmp_p(auto tm, auto valtbl, auto nojt) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    return al_or(
      al_and(
        (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto kc = xa_be_x64_count_args_kinds(al_tail(args), int64_t{0}, int64_t{0}, valtbl);
                return ((al_head(kc) > int64_t{6}) || (al_tail(kc) >= int64_t{2}));
              }();
            }
          );
        }
      ),
      [&]() -> AlVal {
        return ((al_equal(op, "switch") &&
            al_is_pair(args) &&
            ((!(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")))) ||
              (!(al_is_null(xa_be_leaf_nojt_jinfo(nojt, xa_be_x64_switch_jtbl_info(args, valtbl))))))) ||
          (al_equal(op, "ret") && (xa_list_len(args) > int64_t{1})));
      }
    );
  }
}

/// Check whether any instruction in a block may use frame scratch slots.
[[nodiscard]] AlVal xa_be_x64_blk_uses_tmp_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_inst_may_use_tmp_p(xa_air_v_inst_at(insts, i)))) {
    return true;
  } else {
    return xa_be_x64_blk_uses_tmp_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
/// whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
[[nodiscard]] AlVal xa_be_x64_fn_uses_tmp_p(auto blks, auto i, auto n, auto valtbl, auto nojt) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    if (al_truthy(xa_be_x64_blk_uses_tmp_p(insts, int64_t{0}, xa_air_v_ninsts(insts))) ||
      al_truthy(xa_be_x64_term_may_use_tmp_p(xa_air_blk_term(blk), valtbl, nojt))) {
      return true;
    } else {
      return xa_be_x64_fn_uses_tmp_p(blks, al_fx_add(i, int64_t{1}), n, valtbl, nojt);
    }
  }
}

/// Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
[[nodiscard]] AlVal xa_be_x64_fn_max_stage(auto blks, auto i, auto n, auto mx) {
  if (i >= n) {
    return mx;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_be_x64_blk_max_stage(insts, int64_t{0}, xa_air_v_ninsts(insts), mx);
    const auto m2 = xa_be_x64_term_stage_need(xa_air_blk_term(blk));
    return xa_be_x64_fn_max_stage(blks, al_fx_add(i, int64_t{1}), n, xa_be_x64_max2(m1, m2));
  }
}

/// Single-pass scan for (cons max-stage flags) over a block's instructions;
/// flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
[[nodiscard]] AlVal xa_be_x64_scan_blk_frame(auto insts, auto i, auto n, auto mx, auto fl) {
  if (i >= n) {
    return al_cons(mx, fl);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = [&]() -> AlVal {
      if (al_is_str(op0)) {
        return op0;
      } else if (al_is_sym(op0)) {
        return al_str(op0);
      } else {
        return al_str(op0);
      }
    }();
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    if (c0 == int64_t{108}) {
      const auto c2 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
      if (c2 == int64_t{97}) {
        if (al_equal(op, "l.alloc.fill")) {
          return xa_be_x64_scan_blk_frame(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            xa_be_x64_max2(al_narrow<int64_t>(mx), int64_t{1}),
            (fl | int64_t{1})
          );
        } else if (al_equal(op, "l.alloc")) {
          return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{1}));
        } else if (al_equal(op, "l.alloca")) {
          return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{2}));
        } else {
          return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, fl);
        }
      } else if ((c2 == int64_t{115}) && al_equal(op, "l.store.wb")) {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{1}));
      } else if ((c2 == int64_t{109}) && al_equal(op, "l.memset")) {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{1}));
      } else if ((c2 == int64_t{102}) && al_equal(op, "l.fp.get")) {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{4}));
      } else {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, fl);
      }
    } else if (c0 == int64_t{99}) {
      const auto need = [&]() -> AlVal {
        if (al_equal(op, "call.clo")) {
          return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(xa_air_inst_args(ins)), int64_t{1}));
        } else if (al_equal(op, "call.rt")) {
          const auto args = xa_air_inst_args(ins);
          const auto rt_name = xa_air_v_callee_name(args);
          if (al_is_str(rt_name) && xa_be_x64_rt_variadic_p(rt_name)) {
            return xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
          } else {
            return int64_t{0};
          }
        } else {
          return int64_t{0};
        }
      }();
      return xa_be_x64_scan_blk_frame(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_be_x64_max2(al_narrow<int64_t>(mx), need),
        (fl | int64_t{1})
      );
    } else if (c0 == int64_t{104}) {
      if (al_equal(op, "h.mv.call")) {
        const auto need = xa_be_x64_max2(int64_t{0}, al_fx_sub(xa_list_len(xa_air_inst_args(ins)), int64_t{1}));
        return xa_be_x64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_x64_max2(al_narrow<int64_t>(mx), need),
          (fl | int64_t{1})
        );
      } else if (al_equal(op, "h.arena.exit")) {
        const auto need = al_if((xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1}), [&]() { return xa_list_len(xa_air_inst_args(ins)); }, [&]() { return int64_t{0}; });
        return xa_be_x64_scan_blk_frame(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_x64_max2(al_narrow<int64_t>(mx), need),
          (fl | int64_t{1})
        );
      } else if (al_equal(op, "h.clo.new")) {
        const auto na = xa_list_len(xa_air_inst_args(ins));
        if (na > int64_t{1}) {
          return xa_be_x64_scan_blk_frame(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            xa_be_x64_max2(al_narrow<int64_t>(mx), na),
            (fl | int64_t{1})
          );
        } else {
          return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, fl);
        }
      } else if (al_equal(op, "h.arena.enter") || al_equal(op, "h.catch.enter")) {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, (fl | int64_t{1}));
      } else {
        return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, fl);
      }
    } else {
      return xa_be_x64_scan_blk_frame(insts, al_fx_add(i, int64_t{1}), n, mx, fl);
    }
  }
}

/// Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch.
[[nodiscard]] AlVal xa_be_x64_scan_fn_frame(auto blks, auto i, auto n, auto mx, auto fl) {
  if (i >= n) {
    return al_cons(mx, fl);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_be_x64_scan_blk_frame(insts, int64_t{0}, xa_air_v_ninsts(insts), mx, fl);
    const auto mx1 = al_head(r1);
    const auto fl1 = al_tail(r1);
    const auto term = xa_air_blk_term(blk);
    if (al_is_null(term)) {
      return xa_be_x64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, fl1);
    } else {
      const auto tm_op0 = xa_air_term_op(term);
      const auto tm_op = [&]() -> AlVal {
        if (al_is_str(tm_op0)) {
          return tm_op0;
        } else if (al_is_sym(tm_op0)) {
          return al_str(tm_op0);
        } else {
          return al_str(tm_op0);
        }
      }();
      const auto c0 = al_if((al_len(tm_op) > int64_t{0}), [&]() { return al_at_c<0>(tm_op); }, [&]() { return int64_t{0}; });
      if (c0 == int64_t{116}) {
        const auto targs = xa_air_term_args(term);
        const auto tneed = xa_be_x64_term_stage_need(term);
        const auto thc = (al_equal(tm_op, "tailcall.clo") ||
          al_equal(tm_op, "tailcall.rt") ||
          (al_equal(tm_op, "trap") &&
            al_is_pair(targs) &&
            al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), "user")));
        const auto tdtc = (al_equal(tm_op, "tailcall") || al_equal(tm_op, "tailcall.u"));
        const auto fl2 = al_if(al_truthy(thc), [&]() { return (fl1 | int64_t{1}); }, [&]() { return fl1; });
        const auto fl3 = al_if(al_truthy(tdtc), [&]() { return (fl2 | int64_t{16}); }, [&]() { return fl2; });
        return xa_be_x64_scan_fn_frame(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          xa_be_x64_max2(mx1, tneed),
          fl3
        );
      } else if ((c0 == int64_t{115}) && al_equal(tm_op, "switch")) {
        return xa_be_x64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, (fl1 | int64_t{8}));
      } else if ((c0 == int64_t{104}) && al_equal(tm_op, "h.catch-ret")) {
        return xa_be_x64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, (fl1 | int64_t{1}));
      } else {
        return xa_be_x64_scan_fn_frame(blks, al_fx_add(i, int64_t{1}), n, mx1, fl1);
      }
    }
  }
}

/// Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
/// `xa-be-x64-vreg-loc` falls back to its checked slow path).
[[nodiscard]] AlVal xa_be_x64_xloc_of_loc(auto loc, auto vr, auto rmap1, auto tmp0, auto tmp1) {
  if (al_is_str(loc)) {
    const auto gid = xa_be_x64_gpr_id(loc);
    if (gid >= int64_t{0}) {
      return al_cons(al_sym("gpr"), gid);
    } else {
      const auto xid = xa_be_x64_xmm_id(loc);
      if (xid >= int64_t{0}) {
        return al_cons(al_sym("xmm"), xid);
      } else {
        return nullptr;
      }
    }
  } else if (al_is_pair(loc)) {
    const auto tag = al_head(loc);
    if (al_eq(tag, al_sym("gc-slot"))) {
      return al_cons(al_sym("mem"), al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, al_nth(int64_t{1}, loc))));
    } else if (al_eq(tag, al_sym("raw-slot"))) {
      const auto off = al_get(rmap1, al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        return nullptr;
      } else {
        return al_cons((al_equal(xa_air_ra_vreg_rep(vr), "simd") ? al_sym("mem-simd") : al_sym("mem")), off);
      }
    } else if (al_eq(tag, al_sym("simd-slot"))) {
      const auto off = al_get(rmap1, al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        return nullptr;
      } else {
        return al_cons(al_sym("mem-simd"), off);
      }
    } else if (al_eq(tag, al_sym("scratch-slot"))) {
      return al_cons(al_sym("mem"), tmp0);
    } else if (al_eq(tag, al_sym("fp-tmp"))) {
      return al_cons(al_sym("mem-16tmp"), tmp0);
    } else if (al_eq(tag, al_sym("fp-tmp2"))) {
      return al_cons(al_sym("mem-16tmp"), tmp1);
    } else if (al_eq(tag, al_sym("simd-tmp"))) {
      return al_cons(al_sym("mem-simd"), tmp0);
    } else if (al_eq(tag, al_sym("simd-tmp2"))) {
      return al_cons(al_sym("mem-simd"), tmp1);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
/// (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
[[nodiscard]] AlVal xa_be_x64_build_xloc_map(auto vregs, auto i, auto n, auto loc_map, auto rmap1, auto tmp0, auto tmp1, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = xa_air_ra_vreg_id(vr);
    const auto loc = al_get(loc_map, vid);
    if (al_is_null(loc)) {
      return xa_be_x64_build_xloc_map(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_map,
        rmap1,
        tmp0,
        tmp1,
        acc
      );
    } else {
      const auto xloc = xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1);
      const auto nacc = al_if(al_is_null(xloc), [&]() { return acc; }, [&]() { return al_put(acc, xa_air_ra_vreg_name(vr), xloc); });
      return xa_be_x64_build_xloc_map(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_map,
        rmap1,
        tmp0,
        tmp1,
        nacc
      );
    }
  }
}

/// Resolve the reverse-order allocation list into forward vreg order without a list reversal.
/// Sparse vreg ids keep the existing name-keyed fallback.
// local
[[nodiscard]] AlVal xa_be_x64_build_xloc_vec(auto vregs, auto i, auto locs, auto rmap1, auto tmp0, auto tmp1, auto acc) {
  if (i < int64_t{0}) {
    return xa_air_list_to_vec(acc);
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = xa_air_ra_vreg_id(vr);
    if (!(al_is_int(vid) && (vid == i))) {
      return nullptr;
    } else {
      const auto loc = al_head(locs);
      return xa_be_x64_build_xloc_vec(
        vregs,
        al_fx_sub(i, int64_t{1}),
        al_tail(locs),
        rmap1,
        tmp0,
        tmp1,
        al_cons(al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1); }), acc)
      );
    }
  }
}

/// Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
/// GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
[[nodiscard]] AlVal xa_be_x64_build_frame_opts(auto air_fn, auto mfn, auto ra_res, auto vrep_m, auto frameless_mode) {
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto vregs = xa_air_ra_mfn_vregs(mfn);
  const auto nv = al_len(vregs);
  const auto loc_map = xa_air_ra_res_loc_map(ra_res);
  const auto ra_counted = xa_air_ra_res_counted_p(ra_res);
  const auto ra_ngc = xa_air_ra_res_n_gc_slots(ra_res);
  const auto fscan = xa_be_x64_scan_fn_frame(blks, int64_t{0}, nb, int64_t{0}, int64_t{0});
  const auto max_stage = al_head(fscan);
  const auto fscan_fl = al_tail(fscan);
  const auto has_call = (!((fscan_fl & int64_t{1}) == int64_t{0}));
  const auto live_m = xa_be_x64_live_vids(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(ra_res)), nv);
  const auto pc_tmp = xa_be_x64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(ra_res));
  const auto saved_roots = xa_be_x64_extract_root_regs(xa_air_ra_res_saved_roots(ra_res), {});
  const auto k_roots = xa_list_len(saved_roots);
  const auto eff_counted = al_or(ra_counted, [&]() -> AlVal { return (max_stage > int64_t{0}); });
  [[maybe_unused]] const auto _nhr_chk = [&]() -> AlVal {
    if (al_truthy(eff_counted) && al_truthy(xa_be_x64_has_heap_reg_p(saved_roots))) {
      throw std::runtime_error(al_str("x64: r12/r13 cannot be allocated in a counted GC frame"));
    } else {
      return nullptr;
    }
  }();
  const auto eff_ngc_ra = [&]() -> AlVal {
    if (al_truthy(eff_counted)) {
      if (al_truthy(ra_counted)) {
        return ra_ngc;
      } else {
        return k_roots;
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto n_tot = al_if(al_truthy(eff_counted), [&]() { return al_fx_add(eff_ngc_ra, max_stage); }, [&]() { return int64_t{0}; });
  const auto stage_start = eff_ngc_ra;
  const auto rscan = xa_be_x64_scan_raw_slots(
    vregs,
    int64_t{0},
    nv,
    loc_map,
    xa_air_ra_res_loc_vec(ra_res),
    AlMap{},
    int64_t{-1},
    nullptr,
    nullptr
  );
  const auto has_simd = al_at_c<3>(rscan);
  const auto simd_m = al_at_c<0>(rscan);
  const auto max_raw_idx = xa_be_x64_plan_max_raw(xa_air_ra_res_save_plan(ra_res), al_at_c<1>(rscan));
  const auto has_raw = (max_raw_idx >= int64_t{0});
  const auto prof_h = xa_air_v_get_attr(xa_air_fn_attrs(air_fn), "prof-fid");
  const auto prof_fid = al_if(((!al_is_null(prof_h)) && al_is_int(al_tail(prof_h))), [&]() { return al_tail(prof_h); }, [&]() { return nullptr; });
  const auto alloca_scan = al_if(((fscan_fl & int64_t{2}) == int64_t{0}), [&]() { return al_cons(int64_t{0}, AlMap{}); }, [&]() { return xa_air_ra_scan_allocas(air_fn); });
  const auto total_alloca_bytes = al_head(alloca_scan);
  const auto alloca_offs_map = al_tail(alloca_scan);
  const auto has_alloca = (total_alloca_bytes > int64_t{0});
  const auto has_mv_extras = (xa_list_len(xa_air_fn_rets(air_fn)) > int64_t{4});
  const auto isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "isr");
  const auto t2_out = xa_be_x64_tier2_out_bytes(air_fn);
  const auto can_frameless_base = ((!al_truthy(eff_counted)) &&
    (t2_out == int64_t{0}) &&
    (!al_truthy(xa_be_x64_tier2_in_p(air_fn))) &&
    (!al_truthy(isr_p)) &&
    (!al_truthy(has_call)) &&
    al_list_empty(saved_roots) &&
    (!al_truthy(has_raw)) &&
    al_is_null(prof_fid) &&
    (!al_truthy(has_alloca)) &&
    (!al_truthy(has_mv_extras)));
  const auto frameless_p = [&]() -> AlVal {
    if (al_eq(frameless_mode, al_sym("force-frame"))) {
      return nullptr;
    } else if (al_eq(frameless_mode, al_sym("try-frameless"))) {
      return al_and(can_frameless_base, [&]() -> AlVal { return (!al_truthy(pc_tmp)); });
    } else {
      return al_and(
        can_frameless_base,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(pc_tmp)),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(has_simd)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto pk = xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), int64_t{0}, int64_t{0});
                      return ((al_head(pk) <= int64_t{6}) && (al_tail(pk) < int64_t{2}));
                    }(),
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_x64_fn_uses_tmp_p(blks, int64_t{0}, nb, valtbl, xa_be_leaf_nojt_p(air_fn)))));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  }();
  const auto rsplit = al_if(al_truthy(has_raw), [&]() { return xa_be_x64_split_raw_slots(int64_t{0}, max_raw_idx, simd_m, {}, {}); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto s16 = al_head(rsplit);
  const auto s8 = al_tail(rsplit);
  const auto n16 = xa_list_len(s16);
  const auto n8 = xa_list_len(s8);
  const auto top_used = al_fx_mul(int64_t{8}, al_fx_add(int64_t{1}, n_tot));
  const auto saved_raw_regs = [&]() -> AlVal {
    if (al_truthy(eff_counted)) {
      return nullptr;
    } else if (al_truthy(isr_p)) {
      return xa_append_fast(saved_roots, sexp("rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"));
    } else {
      return saved_roots;
    }
  }();
  const auto n_saved_raw = xa_list_len(saved_raw_regs);
  const auto saved_raw_offs = xa_be_x64_map_saved_regs(saved_raw_regs, top_used, {});
  const auto pos_after_saved = al_fx_add(top_used, al_fx_mul(int64_t{8}, n_saved_raw));
  const auto pos_after_16 = [&]() -> AlVal {
    if (n16 > int64_t{0}) {
      const auto first16 = xa_be_x64_align_up(pos_after_saved, int64_t{16});
      return al_fx_add(first16, al_fx_mul(int64_t{16}, n16));
    } else {
      return pos_after_saved;
    }
  }();
  const auto rmap0 = al_if((n16 > int64_t{0}), [&]() { return xa_be_x64_map_16b_slots(s16, xa_be_x64_align_up(pos_after_saved, int64_t{16}), {}); }, [&]() { return AlMap{}; });
  const auto rmap1 = xa_be_x64_map_8b_slots(s8, pos_after_16, rmap0);
  const auto pos_after_8 = al_fx_add(pos_after_16, al_fx_mul(int64_t{8}, n8));
  const auto prof_off = al_if(al_is_null(prof_fid), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(int64_t{0}, al_fx_add(pos_after_8, int64_t{8})); });
  const auto pos_after_prof = al_if(al_is_null(prof_fid), [&]() { return pos_after_8; }, [&]() { return al_fx_add(pos_after_8, int64_t{8}); });
  const auto tmp_base = xa_be_x64_align_up(pos_after_prof, int64_t{16});
  const auto tmp0_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{16}));
  const auto tmp1_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{32}));
  const auto tmp2_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{48}));
  const auto tmp3_off = al_fx_sub(int64_t{0}, al_fx_add(tmp_base, int64_t{64}));
  const auto alloca_start_pos = xa_be_x64_align_up(al_fx_add(tmp_base, int64_t{64}), int64_t{16});
  const auto alloca_end_pos = xa_be_x64_align_up(al_fx_add(alloca_start_pos, total_alloca_bytes), int64_t{16});
  const auto alloca_base_rbp_off = al_if(al_truthy(has_alloca), [&]() { return al_fx_sub(int64_t{0}, alloca_end_pos); }, [&]() { return int64_t{0}; });
  const auto total_below = [&]() -> AlVal {
    if (al_truthy(frameless_p)) {
      return int64_t{0};
    } else if (al_truthy(has_alloca)) {
      return al_fx_add(alloca_end_pos, t2_out);
    } else {
      return al_fx_add(xa_be_x64_align_up(al_fx_add(tmp_base, int64_t{64}), int64_t{16}), t2_out);
    }
  }();
  const auto raw_sub = al_if(al_truthy(frameless_p), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(total_below, top_used); });
  const auto xloc_v = xa_be_x64_build_xloc_vec(
    vregs,
    al_fx_sub(nv, int64_t{1}),
    al_at_c<2>(rscan),
    rmap1,
    tmp0_off,
    tmp1_off,
    nullptr
  );
  const auto xloc_map = [&]() -> AlVal {
    if (al_is_null(xloc_v)) {
      return xa_be_x64_build_xloc_map(
        vregs,
        int64_t{0},
        nv,
        loc_map,
        rmap1,
        tmp0_off,
        tmp1_off,
        AlMap{}
      );
    } else {
      return xloc_v;
    }
  }();
  return std::vector<AlVal>{
    al_sym("x64-frame"),
    eff_counted,
    frameless_p,
    eff_ngc_ra,
    max_stage,
    n_tot,
    stage_start,
    saved_roots,
    saved_raw_offs,
    rmap1,
    tmp0_off,
    tmp1_off,
    tmp2_off,
    tmp3_off,
    raw_sub,
    total_below,
    vrep_m,
    has_simd,
    live_m,
    prof_fid,
    prof_off,
    alloca_base_rbp_off,
    alloca_offs_map,
    pos_after_prof,
    top_used,
    xloc_map,
    fscan_fl,
    t2_out,
  };
}

/// Build the default x86-64 frame descriptor using conservative frameless eligibility.
[[nodiscard]] AlVal xa_be_x64_build_frame(auto air_fn, auto mfn, auto ra_res, auto vrep_m) {
  return xa_be_x64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, nullptr);
}

/// Convert RA loc -> concrete x64 operand:
/// (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
[[nodiscard]] AlVal xa_be_x64_resolve_loc_typed(auto loc, auto simd_p, auto fr) {
  if (al_is_str(loc)) {
    const auto gid = xa_be_x64_gpr_id(loc);
    if (gid >= int64_t{0}) {
      return al_cons(al_sym("gpr"), gid);
    } else {
      const auto xid = xa_be_x64_xmm_id(loc);
      if (xid >= int64_t{0}) {
        return al_cons(al_sym("xmm"), xid);
      } else {
        const auto yid = xa_be_x64_ymm_id(loc);
        if (yid >= int64_t{0}) {
          return al_cons(al_sym("ymm"), yid);
        } else {
          throw std::runtime_error(al_str(al_cat("Unknown x64 register: ", loc)));
        }
      }
    }
  } else if (al_is_pair(loc)) {
    const auto tag = al_head(loc);
    if (al_eq(tag, al_sym("gc-slot"))) {
      return al_cons(al_sym("mem"), al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, al_nth(int64_t{1}, loc))));
    } else if (al_eq(tag, al_sym("raw-slot"))) {
      const auto off = al_get(xa_be_x64_fr_raw_map(fr), al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        throw std::runtime_error(al_str(al_cat("Missing raw-slot offset: ", al_str(al_nth(int64_t{1}, loc)))));
      } else {
        return al_cons((al_truthy(simd_p) ? al_sym("mem-simd") : al_sym("mem")), off);
      }
    } else if (al_eq(tag, al_sym("simd-slot"))) {
      const auto off = al_get(xa_be_x64_fr_raw_map(fr), al_nth(int64_t{1}, loc));
      if (al_is_null(off)) {
        throw std::runtime_error(al_str(al_cat("Missing simd-slot offset: ", al_str(al_nth(int64_t{1}, loc)))));
      } else {
        return al_cons(al_sym("mem-simd"), off);
      }
    } else if (al_eq(tag, al_sym("scratch-slot"))) {
      return al_cons(al_sym("mem"), xa_be_x64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("fp-tmp"))) {
      return al_cons(al_sym("mem-16tmp"), xa_be_x64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("fp-tmp2"))) {
      return al_cons(al_sym("mem-16tmp"), xa_be_x64_fr_tmp1(fr));
    } else if (al_eq(tag, al_sym("simd-tmp"))) {
      return al_cons(al_sym("mem-simd"), xa_be_x64_fr_tmp0(fr));
    } else if (al_eq(tag, al_sym("simd-tmp2"))) {
      return al_cons(al_sym("mem-simd"), xa_be_x64_fr_tmp1(fr));
    } else if (al_eq(tag, al_sym("ymm-tmp"))) {
      return al_cons(al_sym("mem-ymm"), xa_be_x64_fr_tmp3(fr));
    } else {
      throw std::runtime_error(al_str(al_cat("Unsupported loc: ", al_format_sexp(loc))));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Invalid loc: ", al_format_sexp(loc))));
  }
}

/// Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem).
[[nodiscard]] AlVal xa_be_x64_resolve_loc(auto loc, auto fr) {
  return xa_be_x64_resolve_loc_typed(loc, nullptr, fr);
}

/// Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header).
[[nodiscard]] AlVal xa_be_x64_gc_slot_off(auto s) {
  return al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, s));
}

/// Compute the rbp displacement for reusable GC staging slot idx.
[[nodiscard]] AlVal xa_be_x64_stage_slot_off(auto fr, auto idx) {
  return xa_be_x64_gc_slot_off(al_fx_add(xa_be_x64_fr_stage_start(fr), idx));
}

/// Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends.
[[nodiscard]] AlVal xa_be_x64_stage_argv_off(auto fr, auto argc) {
  return xa_be_x64_gc_slot_off(al_fx_add(xa_be_x64_fr_stage_start(fr), al_fx_sub(argc, int64_t{1})));
}

/// State threaded through codegen:
/// (list acc cold-acc cmod)
/// Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
[[nodiscard]] AlVal xa_be_x64_emit(auto ins, auto st) {
  return al_cons(al_cons(ins, al_head(st)), al_tail(st));
}

/// Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain).
[[nodiscard]] AlVal xa_be_x64_emit_if(auto p, auto ins, auto st) {
  if (al_truthy(p)) {
    return xa_be_x64_emit(ins, st);
  } else {
    return st;
  }
}

/// Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator.
[[nodiscard]] AlVal xa_be_x64_emit_cold(auto ins, auto st) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_cons(ins, al_nth(int64_t{1}, st)),
    al_nth(int64_t{2}, st)
  );
}

/// Allocate a fresh local code label from the module state while preserving accumulators.
[[nodiscard]] AlVal xa_be_x64_new_lbl(auto pfx, auto st) {
  const auto lp = xa_cmod_label(pfx, al_nth(int64_t{2}, st));
  return al_cons(al_head(lp), al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(lp)));
}

/// Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM.
[[nodiscard]] AlVal xa_be_x64_op_gpr_id(auto xloc) {
  if (al_is_pair(xloc) && al_eq(al_head(xloc), al_sym("gpr"))) {
    return al_tail(xloc);
  } else {
    return int64_t{-1};
  }
}

/// Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR.
[[nodiscard]] AlVal xa_be_x64_op_xmm_id(auto xloc) {
  if (al_is_pair(xloc) && al_eq(al_head(xloc), al_sym("xmm"))) {
    return al_tail(xloc);
  } else {
    return int64_t{-1};
  }
}

/// Return the first candidate register id not present in the forbidden set.
[[nodiscard]] int64_t xa_be_x64_pick_temp_loop(XaBeX64I64List cands, XaBeX64I64List forbid) {
  if (al_list_empty(cands)) {
    return int64_t{0};
  } else if (xa_be_x64_in_list_p(al_head(cands), forbid)) {
    return xa_be_x64_pick_temp_loop(al_tail(cands), forbid);
  } else {
    return al_head(cands);
  }
}

/// Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use.
[[nodiscard]] int64_t xa_be_x64_pick_gpr_temp(XaBeX64I64List forbid) {
  return xa_be_x64_pick_temp_loop(
    sexp(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10}
    ),
    forbid
  );
}

/// Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
/// frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
/// lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
[[nodiscard]] int64_t xa_be_x64_pick_xmm_temp(auto fr, XaBeX64I64List forbid) {
  return xa_be_x64_pick_temp_loop(xa_be_x64_fr_xmm_cands(fr), forbid);
}

/// XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`).
[[nodiscard]] XaBeX64I64List xa_be_x64_fr_xmm_cands(auto fr) {
  if (al_is_vec(fr) && (al_len(fr) > int64_t{29}) && al_is_pair(al_at_c<29>(fr))) {
    return al_at_c<29>(fr);
  } else {
    return sexp(int64_t{15}, int64_t{14}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3});
  }
}

/// Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil).
[[nodiscard]] AlVal xa_be_x64_fr_with_xmm_cands(auto fr, auto cands) {
  if (al_is_null(cands) || (!(al_len(fr) == int64_t{29}))) {
    return fr;
  } else {
    return xa_air_list_to_vec(al_append(xa_be_x64_vec_to_list(fr), al_list(cands)));
  }
}

/// Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
/// (nil) location is a no-op and any other location fails closed.
[[nodiscard]] AlVal xa_be_x64_load_gpr(auto xloc, auto reg, auto st) {
  const auto tag = al_if(al_is_pair(xloc), [&]() { return al_head(xloc); }, [&]() { return nullptr; });
  const auto val = al_if(al_is_pair(xloc), [&]() { return al_tail(xloc); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("gpr"))) {
    if (val == reg) {
      return st;
    } else {
      return xa_be_x64_emit(al_list(int64_t{1}, reg, val), st);
    }
  } else if (al_eq(tag, al_sym("mem")) ||
    al_eq(tag, al_sym("mem-simd")) ||
    al_eq(tag, al_sym("mem-16tmp")) ||
    al_eq(tag, al_sym("mem-ymm"))) {
    return xa_be_x64_emit(al_list(int64_t{2}, reg, int64_t{5}, val), st);
  } else if (al_eq(tag, al_sym("xmm"))) {
    return xa_be_x64_emit(al_list(int64_t{80}, reg, val), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("x64: GPR load from unsupported location ", al_format_sexp(xloc))));
  }
}

/// Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
/// (nil) location is a no-op and any other location fails closed.
[[nodiscard]] AlVal xa_be_x64_store_gpr(auto xloc, auto reg, auto st) {
  const auto tag = al_if(al_is_pair(xloc), [&]() { return al_head(xloc); }, [&]() { return nullptr; });
  const auto val = al_if(al_is_pair(xloc), [&]() { return al_tail(xloc); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("gpr"))) {
    if (val == reg) {
      return st;
    } else {
      return xa_be_x64_emit(al_list(int64_t{1}, val, reg), st);
    }
  } else if (al_eq(tag, al_sym("mem")) ||
    al_eq(tag, al_sym("mem-simd")) ||
    al_eq(tag, al_sym("mem-16tmp")) ||
    al_eq(tag, al_sym("mem-ymm"))) {
    return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, val, reg), st);
  } else if (al_eq(tag, al_sym("xmm"))) {
    return xa_be_x64_emit(al_list(int64_t{79}, val, reg), st);
  } else if (al_is_null(tag)) {
    return st;
  } else {
    throw std::runtime_error(al_str(al_cat("x64: GPR store to unsupported location ", al_format_sexp(xloc))));
  }
}

/// Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
/// uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
[[nodiscard]] AlVal xa_be_x64_load_xmm(auto xloc, auto xreg, auto fr, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("xmm"))) {
    if (val == xreg) {
      return st;
    } else if (al_truthy(xa_be_x64_fr_has_simd(fr))) {
      return xa_be_x64_emit(al_list(int64_t{152}, xreg, val), st);
    } else {
      return xa_be_x64_emit(al_list(int64_t{94}, xreg, val), st);
    }
  } else if (al_eq(tag, al_sym("mem"))) {
    return xa_be_x64_emit(al_list(int64_t{95}, xreg, int64_t{5}, val), st);
  } else if (al_eq(tag, al_sym("mem-simd")) || al_eq(tag, al_sym("mem-16tmp"))) {
    return xa_be_x64_emit(al_list(int64_t{97}, xreg, int64_t{5}, val), st);
  } else if (al_eq(tag, al_sym("gpr"))) {
    return xa_be_x64_emit(al_list(int64_t{79}, xreg, val), st);
  } else if (al_eq(tag, al_sym("ymm")) || al_eq(tag, al_sym("mem-ymm"))) {
    throw std::runtime_error(al_str(al_cat("x64 SIMD: 128-bit load from a 256-bit location ", al_format_sexp(xloc))));
  } else {
    return st;
  }
}

/// Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd).
[[nodiscard]] AlVal xa_be_x64_xmm_save_ins(auto fr, auto base, auto disp, auto xreg) {
  return al_list(
    (al_truthy(xa_be_x64_fr_has_simd(fr)) ? int64_t{98} : int64_t{96}),
    base,
    disp,
    xreg
  );
}

/// Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd).
[[nodiscard]] AlVal xa_be_x64_xmm_rest_ins(auto fr, auto xreg, auto base, auto disp) {
  return al_list(
    (al_truthy(xa_be_x64_fr_has_simd(fr)) ? int64_t{97} : int64_t{95}),
    xreg,
    base,
    disp
  );
}

/// True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
/// assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
[[nodiscard]] AlVal xa_be_x64_xmm_free_p(auto fr, auto x) {
  return ((x == int64_t{15}) && (al_len(fr) > int64_t{28}) && (!al_is_null(al_at_c<28>(fr))));
}

/// Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch.
[[nodiscard]] AlVal xa_be_x64_emit_xmm_tmp_save(auto fr, auto base, auto disp, auto x, auto st) {
  if (al_truthy(xa_be_x64_xmm_free_p(fr, x))) {
    return st;
  } else {
    return xa_be_x64_emit(xa_be_x64_xmm_save_ins(fr, base, disp, x), st);
  }
}

/// Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch.
[[nodiscard]] AlVal xa_be_x64_emit_xmm_tmp_rest(auto fr, auto x, auto base, auto disp, auto st) {
  if (al_truthy(xa_be_x64_xmm_free_p(fr, x))) {
    return st;
  } else {
    return xa_be_x64_emit(xa_be_x64_xmm_rest_ins(fr, x, base, disp), st);
  }
}

/// Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch.
[[nodiscard]] AlVal xa_be_x64_emit_xmm_tmp_save_op(auto fr, auto op, auto disp, auto x, auto st) {
  if (al_truthy(xa_be_x64_xmm_free_p(fr, x))) {
    return st;
  } else {
    return xa_be_x64_emit(al_list(op, int64_t{5}, disp, x), st);
  }
}

/// Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch.
[[nodiscard]] AlVal xa_be_x64_emit_xmm_tmp_rest_op(auto fr, auto op, auto x, auto disp, auto st) {
  if (al_truthy(xa_be_x64_xmm_free_p(fr, x))) {
    return st;
  } else {
    return xa_be_x64_emit(al_list(op, x, int64_t{5}, disp), st);
  }
}

/// Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
/// hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
[[nodiscard]] AlVal xa_be_x64_fr_with_scratch(auto fr, auto target) {
  if (al_len(fr) > int64_t{28}) {
    return fr;
  } else {
    const auto pad = [&]() -> AlVal {
      if (al_len(fr) == int64_t{26}) {
        return al_list(nullptr, int64_t{0});
      } else if (al_len(fr) == int64_t{27}) {
        return al_list(int64_t{0});
      } else {
        return nullptr;
      }
    }();
    return xa_air_list_to_vec(al_append(xa_be_x64_vec_to_list(fr), al_append(pad, al_list(xa_air_ra_tgt_is_reserved_p(target, "xmm15")))));
  }
}

/// Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active.
[[nodiscard]] AlVal xa_be_x64_store_xmm(auto xloc, auto xreg, auto fr, auto st) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  if (al_eq(tag, al_sym("xmm"))) {
    if (val == xreg) {
      return st;
    } else if (al_truthy(xa_be_x64_fr_has_simd(fr))) {
      const auto tmp3 = xa_be_x64_fr_tmp3(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, tmp3, xreg), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{97}, val, int64_t{5}, tmp3), _x_th_2);
    } else {
      return xa_be_x64_emit(al_list(int64_t{94}, val, xreg), st);
    }
  } else if (al_eq(tag, al_sym("mem"))) {
    return xa_be_x64_emit(al_list(int64_t{96}, int64_t{5}, val, xreg), st);
  } else if (al_eq(tag, al_sym("mem-simd")) || al_eq(tag, al_sym("mem-16tmp"))) {
    return xa_be_x64_emit(al_list(int64_t{98}, int64_t{5}, val, xreg), st);
  } else if (al_eq(tag, al_sym("gpr"))) {
    return xa_be_x64_emit(al_list(int64_t{80}, val, xreg), st);
  } else if (al_eq(tag, al_sym("ymm")) || al_eq(tag, al_sym("mem-ymm"))) {
    throw std::runtime_error(al_str(al_cat("x64 SIMD: 128-bit store to a 256-bit location ", al_format_sexp(xloc))));
  } else {
    return st;
  }
}

/// Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`.
[[nodiscard]] AlVal xa_be_x64_narrow_xloc(auto xloc) {
  if (al_eq(al_head(xloc), al_sym("ymm"))) {
    return al_cons(al_sym("xmm"), al_tail(xloc));
  } else if (al_eq(al_head(xloc), al_sym("mem-ymm"))) {
    return al_cons(al_sym("mem-simd"), al_tail(xloc));
  } else {
    return xloc;
  }
}

/// Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
/// unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
/// (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
[[nodiscard]] AlVal xa_be_x64_mov_xloc(auto dst_xloc, auto src_xloc, auto fr, auto st) {
  if (al_equal(dst_xloc, src_xloc)) {
    return st;
  } else {
    const auto dt = al_head(dst_xloc);
    const auto dv = al_tail(dst_xloc);
    const auto s_t = al_head(src_xloc);
    const auto sv = al_tail(src_xloc);
    if (al_eq(dt, al_sym("ymm")) ||
      al_eq(s_t, al_sym("ymm")) ||
      al_eq(dt, al_sym("mem-ymm")) ||
      al_eq(s_t, al_sym("mem-ymm"))) {
      if (al_eq(dt, al_sym("ymm")) && al_eq(s_t, al_sym("ymm"))) {
        return xa_be_x64_emit(al_list(int64_t{164}, dv, sv), st);
      } else if (al_eq(dt, al_sym("ymm")) && al_eq(s_t, al_sym("mem-ymm"))) {
        return xa_be_x64_emit(al_list(int64_t{106}, dv, int64_t{5}, sv), st);
      } else if (al_eq(dt, al_sym("mem-ymm")) && al_eq(s_t, al_sym("ymm"))) {
        return xa_be_x64_emit(al_list(int64_t{107}, int64_t{5}, dv, sv), st);
      } else if (al_eq(dt, al_sym("mem-ymm")) && al_eq(s_t, al_sym("mem-ymm"))) {
        throw std::runtime_error(al_str("x64 SIMD: 256-bit cycle temp copied onto itself"));
      } else {
        return xa_be_x64_mov_xloc(
          xa_be_x64_narrow_xloc(dst_xloc),
          xa_be_x64_narrow_xloc(src_xloc),
          fr,
          st
        );
      }
    } else if (al_eq(dt, al_sym("gpr"))) {
      return xa_be_x64_load_gpr(src_xloc, dv, st);
    } else if (al_eq(s_t, al_sym("gpr"))) {
      return xa_be_x64_store_gpr(dst_xloc, sv, st);
    } else if (al_eq(dt, al_sym("xmm"))) {
      return xa_be_x64_load_xmm(src_xloc, dv, fr, st);
    } else if (al_eq(s_t, al_sym("xmm"))) {
      return xa_be_x64_store_xmm(dst_xloc, sv, fr, st);
    } else if ((al_eq(dt, al_sym("mem-simd")) || al_eq(dt, al_sym("mem-16tmp"))) &&
      (al_eq(s_t, al_sym("mem-simd")) || al_eq(s_t, al_sym("mem-16tmp")))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, sv), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, dv, int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_add(sv, int64_t{8})),
        _x_th_3
      );
      return xa_be_x64_emit(
        al_list(int64_t{3}, int64_t{5}, al_fx_add(dv, int64_t{8}), int64_t{11}),
        _x_th_4
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, sv), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, dv, int64_t{11}), _x_th_2);
    }
  }
}

/// Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions.
[[nodiscard]] AlVal xa_be_x64_emit_parcopy_movs(auto movs, auto fr, auto st) {
  if (al_is_null(movs)) {
    return st;
  } else {
    const auto m = al_head(movs);
    const auto dloc = xa_be_x64_resolve_loc(al_nth(int64_t{1}, m), fr);
    const auto sloc = xa_be_x64_resolve_loc(al_nth(int64_t{2}, m), fr);
    return xa_be_x64_emit_parcopy_movs(al_tail(movs), fr, xa_be_x64_mov_xloc(dloc, sloc, fr, st));
  }
}

/// Allocate a parallel-safe, unique static data label prefixed with the module's object prefix.
[[nodiscard]] AlVal xa_be_x64_new_data_lbl(auto pfx, auto st) {
  const auto lp = xa_cmod_next_id(al_nth(int64_t{2}, st));
  const auto cm1 = al_tail(lp);
  return al_cons(xa_obj_sym(pfx, al_head(lp), cm1), al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), cm1));
}

/// Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
/// and load its tag-5 pointer into reg.
[[nodiscard]] AlVal xa_be_x64_emit_static_f64_box(auto bits, auto reg, auto st) {
  const auto lp = xa_be_x64_new_data_lbl("xbx_df64_", st);
  const auto lbl = al_head(lp);
  const auto st1 = al_tail(lp);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
    [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, int64_t{4312}), _x_th_3);
    return xa_cmod_emit_data(al_list(int64_t{46}, bits), _x_th_4);
  }();
  [[maybe_unused]] const auto _x_th_2 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{15}, reg, lbl), _x_th_2);
  return xa_be_x64_emit(al_list(int64_t{11}, reg, int64_t{5}), _x_th_3);
}

/// Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
/// 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
[[nodiscard]] AlVal xa_be_x64_emit_raw_str_data(auto lbl, auto payload, auto cm) {
  const auto n = al_len(payload);
  [[maybe_unused]] const auto _x_th_1 = cm;
  [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{48}, payload), _x_th_3);
  return xa_cmod_emit_data(
    al_list(
      int64_t{49},
      al_fx_sub(xa_be_x64_align_up(al_fx_add(n, int64_t{1}), int64_t{8}), n)
    ),
    _x_th_4
  );
}

/// Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
/// out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
[[nodiscard]] AlVal xa_be_x64_raw_str_align_ok_p(auto n) {
  if (n < int64_t{0}) {
    return true;
  } else {
    const auto dm = al_put(AlMap{}, "rs", al_list("raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", int64_t{0}, n)));
    const auto st = xa_be_x64_load_const_reg(
      al_list(al_sym("imm-data"), "rs"),
      int64_t{0},
      nullptr,
      dm,
      al_list(nullptr, nullptr, xa_cmod_new())
    );
    const auto items = al_reverse(xa_cmod_xcmdata(al_nth(int64_t{2}, st)));
    const auto p1 = xa_pass1_loop(items, int64_t{3}, int64_t{0}, nullptr);
    const auto li = al_nth(int64_t{1}, items);
    if ((al_head(li) == int64_t{0}) &&
      (xa_lookup_label(al_nth(int64_t{1}, li), al_tail(p1)) == int64_t{8}) &&
      (al_head(p1) == al_fx_add(int64_t{8}, xa_be_x64_align_up(al_fx_add(n, int64_t{1}), int64_t{8})))) {
      return xa_be_x64_raw_str_align_ok_p(al_fx_sub(n, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
/// tagged value is address + 4) and span exactly 40 bytes.
[[nodiscard]] AlVal xa_be_x64_bclo_align_ok_p() {
  const auto p1 = xa_pass1_loop(
    al_reverse(xa_rt_data_bclo("c", "f", int64_t{1}, nullptr)),
    int64_t{3},
    int64_t{0},
    nullptr
  );
  return ((xa_lookup_label("c", al_tail(p1)) == int64_t{8}) && (al_head(p1) == int64_t{48}));
}

/// Pack a list of byte values little-endian into 64-bit data words in the module data section.
[[nodiscard]] AlVal xa_be_x64_emit_byte_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto b0 = (al_head(xs) & int64_t{255});
    const auto r1 = al_tail(xs);
    const auto b1 = al_if(al_is_pair(r1), [&]() { return (al_head(r1) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto b2 = al_if(al_is_pair(r2), [&]() { return (al_head(r2) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r3 = al_if(al_is_pair(r2), [&]() { return al_tail(r2); }, [&]() { return nullptr; });
    const auto b3 = al_if(al_is_pair(r3), [&]() { return (al_head(r3) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r4 = al_if(al_is_pair(r3), [&]() { return al_tail(r3); }, [&]() { return nullptr; });
    const auto b4 = al_if(al_is_pair(r4), [&]() { return (al_head(r4) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r5 = al_if(al_is_pair(r4), [&]() { return al_tail(r4); }, [&]() { return nullptr; });
    const auto b5 = al_if(al_is_pair(r5), [&]() { return (al_head(r5) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r6 = al_if(al_is_pair(r5), [&]() { return al_tail(r5); }, [&]() { return nullptr; });
    const auto b6 = al_if(al_is_pair(r6), [&]() { return (al_head(r6) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto r7 = al_if(al_is_pair(r6), [&]() { return al_tail(r6); }, [&]() { return nullptr; });
    const auto b7 = al_if(al_is_pair(r7), [&]() { return (al_head(r7) & int64_t{255}); }, [&]() { return int64_t{0}; });
    const auto rest = al_if(al_is_pair(r7), [&]() { return al_tail(r7); }, [&]() { return nullptr; });
    const auto lo32 = (b0 + ((b1 * int64_t{256}) + ((b2 * int64_t{65536}) + (b3 * int64_t{16777216}))));
    const auto hi32 = (b4 + ((b5 * int64_t{256}) + ((b6 * int64_t{65536}) + (b7 * int64_t{16777216}))));
    const auto qw = xa_be_x64_u64_to_i64((lo32 + (hi32 * int64_t{4294967296LL})));
    return xa_be_x64_emit_byte_list_data(rest, xa_cmod_emit_data(al_list(int64_t{46}, qw), cm));
  }
}

/// Emit a sequence of 64-bit integer words into the module data section.
[[nodiscard]] AlVal xa_be_x64_emit_i64_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    return xa_be_x64_emit_i64_list_data(
      al_tail(xs),
      xa_cmod_emit_data(al_list(int64_t{46}, al_head(xs)), cm)
    );
  }
}

/// Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
[[nodiscard]] AlVal xa_be_x64_emit_i32_list_data(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto w0 = al_mod((al_head(xs) + int64_t{4294967296LL}), int64_t{4294967296LL});
    const auto w1 = al_if(al_is_pair(al_tail(xs)), [&]() { return al_mod((al_head(al_tail(xs)) + int64_t{4294967296LL}), int64_t{4294967296LL}); }, [&]() { return int64_t{0}; });
    const auto rest = al_if(al_is_pair(al_tail(xs)), [&]() { return al_tail(al_tail(xs)); }, [&]() { return nullptr; });
    const auto qw = xa_be_x64_u64_to_i64((w0 + (w1 * int64_t{4294967296LL})));
    return xa_be_x64_emit_i32_list_data(rest, xa_cmod_emit_data(al_list(int64_t{46}, qw), cm));
  }
}

/// Tail-recursively convert a vector slice to a list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xa_be_x64_vec_to_list_loop(std::vector<A> v, int64_t i, int64_t n, std::vector<A> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_vec_to_list_loop(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(v, i), acc)
    );
  }
}

/// Normalize a compile-time vector or list datum into a plain list for static data emission.
[[nodiscard]] AlVal xa_be_x64_vec_to_list(auto v) {
  if (al_is_vec(v)) {
    return xa_be_x64_vec_to_list_loop(v, int64_t{0}, al_len(v), {});
  } else {
    return v;
  }
}

/// Load constant operand into GPR `reg`, updating `cmod` in `st`
[[nodiscard]] AlVal xa_be_x64_load_const_reg(auto op, auto reg, auto box_int_p, auto data_map, auto st) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-nil"))) {
    return xa_be_x64_emit(al_list(int64_t{4}, reg, int64_t{7}), st);
  } else if (al_eq(tag, al_sym("imm-t"))) {
    return xa_be_x64_emit(al_list(int64_t{16}, reg, "rt_val_t"), st);
  } else if (al_eq(tag, al_sym("imm-i"))) {
    if (al_truthy(box_int_p)) {
      if (al_truthy(xa_be_x64_fixnum_fits(a1))) {
        return xa_be_x64_emit(al_list(int64_t{4}, reg, (a1 * int64_t{8})), st);
      } else {
        const auto pair = xa_cmod_intern_big(al_str(a1), al_nth(int64_t{2}, st));
        const auto lbl = xa_obj_sym("xbig_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
      }
    } else {
      return xa_be_x64_emit(al_list(int64_t{4}, reg, a1), st);
    }
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    const auto low = al_string_downcase(a1);
    if (al_equal(low, "t")) {
      return xa_be_x64_emit(al_list(int64_t{16}, reg, "rt_val_t"), st);
    } else {
      const auto pair = xa_cmod_intern_sym(low, al_nth(int64_t{2}, st));
      const auto lbl = xa_obj_sym("xsym_", al_head(pair), al_tail(pair));
      const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
      return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
    }
  } else if (al_eq(tag, al_sym("imm-str"))) {
    if (al_len(a1) == int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{16}, reg, "rt_val_empty_str"), st);
    } else {
      const auto pair = xa_cmod_intern_str(a1, al_nth(int64_t{2}, st));
      const auto lbl = xa_obj_sym("xstr_", al_head(pair), al_tail(pair));
      const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, reg, lbl), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{11}, reg, int64_t{2}), _x_th_2);
    }
  } else if (al_eq(tag, al_sym("imm-f"))) {
    const auto spbits = xa_be_x64_float_special_bits(a1);
    if (!al_is_null(spbits)) {
      if (al_truthy(box_int_p)) {
        return xa_be_x64_emit_static_f64_box(spbits, reg, st);
      } else {
        return xa_be_x64_emit(al_list(int64_t{4}, reg, spbits), st);
      }
    } else if (al_truthy(xa_air_hex_imm_p(a1))) {
      const auto hbits = xa_be_x64_parse_hex_i64(a1);
      if (al_truthy(box_int_p)) {
        return xa_be_x64_emit_static_f64_box(hbits, reg, st);
      } else {
        return xa_be_x64_emit(al_list(int64_t{4}, reg, hbits), st);
      }
    } else {
      const auto fv = al_f64(a1);
      const auto pair = xa_cmod_add_quote(fv, al_nth(int64_t{2}, st));
      const auto lbl = xa_obj_sym("xq_", al_head(pair), al_tail(pair));
      const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
      if (al_truthy(box_int_p)) {
        return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{2}, reg, reg, int64_t{3}), _x_th_2);
      }
    }
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto entry = al_if(al_is_null(data_map), [&]() { return nullptr; }, [&]() { return al_get(data_map, a1); });
    if (al_is_null(entry)) {
      return xa_be_x64_emit(al_list(int64_t{4}, reg, int64_t{7}), st);
    } else {
      const auto kind = al_nth(int64_t{0}, entry);
      const auto payload = al_nth(int64_t{1}, entry);
      if (al_equal(kind, "string")) {
        return xa_be_x64_load_const_reg(
          al_list(al_sym("imm-str"), payload),
          reg,
          box_int_p,
          data_map,
          st
        );
      } else if (al_equal(kind, "bytes")) {
        if (al_is_str(payload)) {
          return xa_be_x64_load_const_reg(
            al_list(al_sym("imm-str"), payload),
            reg,
            box_int_p,
            data_map,
            st
          );
        } else {
          const auto lp = xa_be_x64_new_data_lbl("xbx_db_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto bs = xa_be_x64_vec_to_list(payload);
          const auto n = xa_list_len(bs);
          const auto aligned = xa_be_x64_align_up((int64_t{17} + n), int64_t{8});
          const auto hdr = (int64_t{16} + (aligned * int64_t{256}));
          const auto cm0 = [&]() -> AlVal {
            [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
            [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
            [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, hdr), _x_th_3);
            [[maybe_unused]] const auto _x_th_5 = xa_cmod_emit_data(al_list(int64_t{46}, n), _x_th_4);
            return xa_be_x64_emit_byte_list_data(bs, _x_th_5);
          }();
          const auto cm1 = al_if((al_mod(n, int64_t{8}) == int64_t{0}), [&]() { return xa_cmod_emit_data(al_list(int64_t{46}, int64_t{0}), cm0); }, [&]() { return cm0; });
          [[maybe_unused]] const auto _x_th_1 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1);
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{15}, reg, lbl), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{11}, reg, int64_t{2}), _x_th_2);
        }
      } else if (al_equal(kind, "raw")) {
        if (al_is_int(payload)) {
          return xa_be_x64_emit(al_list(int64_t{4}, reg, payload), st);
        } else if (al_is_str(payload)) {
          const auto lp = xa_be_x64_new_data_lbl("xbx_dr_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto cm1 = xa_be_x64_emit_raw_str_data(lbl, payload, al_nth(int64_t{2}, st1));
          return xa_be_x64_emit(
            al_list(int64_t{15}, reg, lbl),
            al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
          );
        } else if (al_is_pair(payload) || al_is_vec(payload)) {
          const auto lp = xa_be_x64_new_data_lbl("xbx_dr_", st);
          const auto lbl = al_head(lp);
          const auto st1 = al_tail(lp);
          const auto bs = xa_be_x64_vec_to_list(payload);
          const auto cm1 = xa_be_x64_emit_byte_list_data(
            bs,
            xa_cmod_emit_data(
              al_list(int64_t{0}, lbl),
              xa_cmod_emit_data(al_list(int64_t{50}), al_nth(int64_t{2}, st1))
            )
          );
          return xa_be_x64_emit(
            al_list(int64_t{15}, reg, lbl),
            al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
          );
        } else {
          return xa_be_x64_emit(al_list(int64_t{4}, reg, int64_t{0}), st);
        }
      } else if (al_equal(kind, "symbol")) {
        return xa_be_x64_load_const_reg(
          al_list(al_sym("imm-sym"), al_str(payload)),
          reg,
          box_int_p,
          data_map,
          st
        );
      } else if (al_equal(kind, "bigint")) {
        const auto dec = al_if(al_is_str(payload), [&]() { return payload; }, [&]() { return al_str(payload); });
        const auto pair = xa_cmod_intern_big(dec, al_nth(int64_t{2}, st));
        const auto lbl = xa_obj_sym("xbig_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
      } else if (al_equal(kind, "f64")) {
        const auto s = al_if(al_is_f64(payload), [&]() { return al_str(payload); }, [&]() { return al_str(payload); });
        if (al_is_f64(payload) && al_is_null(xa_be_x64_float_special_bits(s))) {
          const auto pair = xa_be_x64_data_quote(kind, a1, payload, al_nth(int64_t{2}, st));
          const auto lbl = xa_obj_sym("xq_", al_head(pair), al_tail(pair));
          const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
          if (al_truthy(box_int_p)) {
            return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
          } else {
            [[maybe_unused]] const auto _x_th_1 = st1;
            [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), _x_th_1);
            return xa_be_x64_emit(al_list(int64_t{2}, reg, reg, int64_t{3}), _x_th_2);
          }
        } else {
          return xa_be_x64_load_const_reg(al_list(al_sym("imm-f"), s), reg, box_int_p, data_map, st);
        }
      } else if (al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec")) {
        const auto lp = xa_be_x64_new_data_lbl("xbx_dtv_", st);
        const auto lbl = al_head(lp);
        const auto st1 = al_tail(lp);
        const auto xs = al_if(al_is_null(payload), [&]() { return nullptr; }, [&]() { return xa_be_x64_vec_to_list(payload); });
        const auto n = xa_list_len(xs);
        const auto knum = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return int64_t{248};
          } else if (al_equal(kind, "i32-vec")) {
            return int64_t{184};
          } else {
            return int64_t{136};
          }
        }();
        const auto eb = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return int64_t{1};
          } else if (al_equal(kind, "i32-vec")) {
            return int64_t{4};
          } else {
            return int64_t{8};
          }
        }();
        const auto aligned = xa_be_x64_align_up((int64_t{16} + (n * eb)), int64_t{8});
        const auto hdr = (knum + (aligned * int64_t{256}));
        const auto cm1 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
          [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, hdr), _x_th_3);
          return xa_cmod_emit_data(al_list(int64_t{46}, n), _x_th_4);
        }();
        [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
          if (al_equal(kind, "u8-vec")) {
            return xa_be_x64_emit_byte_list_data(xs, cm1);
          } else if (al_equal(kind, "i32-vec")) {
            return xa_be_x64_emit_i32_list_data(xs, cm1);
          } else {
            return xa_be_x64_emit_i64_list_data(xs, cm1);
          }
        }();
        [[maybe_unused]] const auto _x_th_2 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{15}, reg, lbl), _x_th_2);
        return xa_be_x64_emit(al_list(int64_t{11}, reg, int64_t{5}), _x_th_3);
      } else if (al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map")) {
        const auto cm = al_nth(int64_t{2}, st);
        const auto pair = xa_be_x64_data_quote(kind, a1, payload, cm);
        const auto lbl = xa_obj_sym("xq_", al_head(pair), al_tail(pair));
        const auto st1 = al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_tail(pair));
        return xa_be_x64_emit(al_list(int64_t{16}, reg, lbl), st1);
      } else {
        return xa_be_x64_emit(al_list(int64_t{4}, reg, int64_t{7}), st);
      }
    }
  } else {
    return xa_be_x64_emit(al_list(int64_t{4}, reg, int64_t{7}), st);
  }
}

/// Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
/// `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
[[nodiscard]] AlVal xa_be_x64_vreg_loc(auto vname, auto loc_map, auto vmap, auto fr) {
  const auto xm = al_at_c<25>(fr);
  if (al_is_vec(xm)) {
    const auto vid = xa_air_ra_vmap_get(vmap, vname);
    const auto xloc = al_if((al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(xm))), [&]() { return al_vec_ref(xm, vid); }, [&]() { return nullptr; });
    if (al_is_null(xloc)) {
      return xa_be_x64_vreg_loc_slow(vname, vid, loc_map, fr);
    } else {
      return xloc;
    }
  } else {
    const auto xloc = al_get(xm, vname);
    if (al_is_null(xloc)) {
      return xa_be_x64_vreg_loc_slow(vname, xa_air_ra_vmap_get(vmap, vname), loc_map, fr);
    } else {
      return xloc;
    }
  }
}

/// Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand.
[[nodiscard]] AlVal xa_be_x64_vreg_loc_slow(auto vname, auto vid, auto loc_map, auto fr) {
  if (al_is_null(vid)) {
    throw std::runtime_error(al_str(al_cat("Unknown AIR vreg: ", vname)));
  } else {
    const auto loc = al_get(loc_map, vid);
    if (al_is_null(loc)) {
      throw std::runtime_error(al_str(al_cat("Unallocated AIR vreg: ", vname)));
    } else if (al_is_str(loc)) {
      const auto gid = xa_be_x64_gpr_id(loc);
      if (gid >= int64_t{0}) {
        return al_cons(al_sym("gpr"), gid);
      } else {
        const auto xid = xa_be_x64_xmm_id(loc);
        if (xid >= int64_t{0}) {
          return al_cons(al_sym("xmm"), xid);
        } else {
          throw std::runtime_error(al_str(al_cat("Unknown x64 register: ", loc)));
        }
      }
    } else {
      const auto rep = xa_air_ra_vrep_get(xa_be_x64_fr_vrep_m(fr), vid);
      const auto simd_p = ((!al_is_null(rep)) && al_equal(rep, "simd"));
      return xa_be_x64_resolve_loc_typed(loc, simd_p, fr);
    }
  }
}

/// Load either a vreg or a constant AIR operand into a target GPR.
[[nodiscard]] AlVal xa_be_x64_load_op_gpr(auto op, auto reg, auto loc_map, auto vmap, auto fr, auto box_int_p, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_x64_load_gpr(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), reg, st);
  } else {
    return xa_be_x64_load_const_reg(op, reg, box_int_p, data_map, st);
  }
}

/// Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq).
[[nodiscard]] AlVal xa_be_x64_load_op_xmm(auto op, auto xreg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return xa_be_x64_load_xmm(
      xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr),
      xreg,
      fr,
      st
    );
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_const_reg(op, int64_t{11}, nullptr, data_map, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{79}, xreg, int64_t{11}), _x_th_2);
  }
}

/// Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable.
[[nodiscard]] AlVal xa_be_x64_const_i32_if_ok(auto op, auto box_int_p, auto data_map) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("imm-nil"))) {
    return int64_t{7};
  } else if (al_eq(tag, al_sym("imm-i"))) {
    if (al_truthy(box_int_p)) {
      if (al_truthy(xa_be_x64_fixnum_fits(a1))) {
        const auto v = (a1 * int64_t{8});
        if (al_truthy(xa_be_x64_i32_fits(v))) {
          return v;
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_x64_i32_fits(a1))) {
      return a1;
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto entry = al_if(al_is_null(data_map), [&]() { return nullptr; }, [&]() { return al_get(data_map, a1); });
    if ((!al_is_null(entry)) &&
      al_equal(al_nth(int64_t{0}, entry), "raw") &&
      al_is_int(al_nth(int64_t{1}, entry)) &&
      al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{1}, entry)))) {
      return al_nth(int64_t{1}, entry);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits).
[[nodiscard]] AlVal xa_be_x64_store_const_xloc(auto dst_xloc, auto op, auto box_int_p, auto data_map, auto st) {
  if (al_eq(al_head(dst_xloc), al_sym("gpr"))) {
    return xa_be_x64_load_const_reg(op, al_tail(dst_xloc), box_int_p, data_map, st);
  } else {
    const auto imm32 = al_if(al_eq(al_head(dst_xloc), al_sym("mem")), [&]() { return xa_be_x64_const_i32_if_ok(op, box_int_p, data_map); }, [&]() { return nullptr; });
    if (!al_is_null(imm32)) {
      return xa_be_x64_emit(al_list(int64_t{142}, int64_t{5}, al_tail(dst_xloc), imm32), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_const_reg(op, int64_t{11}, box_int_p, data_map, _x_th_1);
      return xa_be_x64_store_gpr(dst_xloc, int64_t{11}, _x_th_2);
    }
  }
}

/// Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory).
[[nodiscard]] AlVal xa_be_x64_move_op_to_xloc(auto dst_xloc, auto op, auto loc_map, auto vmap, auto fr, auto box_int_p, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto sloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
    return xa_be_x64_mov_xloc(dst_xloc, sloc, fr, st);
  } else if (al_eq(al_head(dst_xloc), al_sym("xmm"))) {
    return xa_be_x64_load_op_xmm(op, al_tail(dst_xloc), loc_map, vmap, fr, data_map, st);
  } else {
    return xa_be_x64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st);
  }
}

/// Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
/// 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
// local
[[nodiscard]] AlVal xa_be_x64_mir_l_constraints(auto op, auto c2) {
  const auto xar_case_k = c2;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{97}:
      {
        if (al_equal(op, "l.add") ||
          al_equal(op, "l.and") ||
          al_equal(op, "l.add.ovf") ||
          al_equal(op, "l.add.c")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{115}:
      {
        if (al_equal(op, "l.sdiv")) {
          return int64_t{17};
        } else if (al_equal(op, "l.srem")) {
          return int64_t{33};
        } else if (al_equal(op, "l.sys")) {
          return int64_t{21};
        } else if (al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar")) {
          return int64_t{10};
        } else if (al_equal(op, "l.sub") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.sub.c")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{117}:
      {
        if (al_equal(op, "l.udiv")) {
          return int64_t{17};
        } else if (al_equal(op, "l.urem") || al_equal(op, "l.umulh")) {
          return int64_t{33};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{109}:
      {
        if (al_equal(op, "l.mulh")) {
          return int64_t{33};
        } else if (al_equal(op, "l.memcpy")) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{99}:
      {
        if (al_equal(op, "l.cas")) {
          return int64_t{19};
        } else if (al_equal(op, "l.cycles")) {
          return int64_t{16};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{111}:
      {
        if (al_equal(op, "l.or")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{120}:
      {
        if (al_equal(op, "l.xor")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{102}:
      {
        if (al_equal(op, "l.fadd") ||
          al_equal(op, "l.fsub") ||
          al_equal(op, "l.fmul") ||
          al_equal(op, "l.fdiv") ||
          al_equal(op, "l.fmin") ||
          al_equal(op, "l.fmax")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      case int64_t{112}:
      {
        if (al_equal(op, "l.ptr.add")) {
          return int64_t{8};
        } else {
          return int64_t{0};
        }
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
/// or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
// local
[[nodiscard]] AlVal xa_be_x64_mir_call_use_cfg(auto target, auto ret_p, auto lay) {
  const auto regs = al_if(al_truthy(ret_p), [&]() { return xa_air_ra_tgt_rets(target); }, [&]() { return xa_air_ra_tgt_args(target); });
  return al_list(
    int64_t{0},
    regs,
    xa_air_ra_tgt_fp(target),
    true,
    int64_t{2},
    xa_list_len(regs),
    lay,
    ret_p
  );
}

/// Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
/// When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
[[nodiscard]] AlVal xa_be_x64_mir_add_uses_nofixed_int(auto raw_args, auto vmap, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_x64_mir_add_uses_nofixed_int(al_tail(raw_args), vmap, acc);
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_x64_mir_add_uses_nofixed_int(al_tail(raw_args), vmap, acc);
      } else {
        return xa_be_x64_mir_add_uses_nofixed_int(
          al_tail(raw_args),
          vmap,
          al_cons(xa_air_ra_mk_use(vid, al_sym("any")), acc)
        );
      }
    }
  }
}

/// Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs.
[[nodiscard]] AlVal xa_be_x64_mir_add_uses_nofixed(auto raw_args, auto vmap, auto vrep_m, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_x64_mir_add_uses_nofixed(al_tail(raw_args), vmap, vrep_m, acc);
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_x64_mir_add_uses_nofixed(al_tail(raw_args), vmap, vrep_m, acc);
      } else {
        const auto rep0 = xa_air_ra_vrep_get(vrep_m, vid);
        const auto con = [&]() -> AlVal {
          if ((!al_is_null(rep0)) &&
            (al_equal(rep0, "f64") || al_equal(rep0, "f32") || al_equal(rep0, "simd"))) {
            return al_sym("fp");
          } else {
            return al_sym("any");
          }
        }();
        return xa_be_x64_mir_add_uses_nofixed(
          al_tail(raw_args),
          vmap,
          vrep_m,
          al_cons(xa_air_ra_mk_use(vid, con), acc)
        );
      }
    }
  }
}

/// Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups.
[[nodiscard]] AlVal xa_be_x64_vregs_has_fp_p(auto vregs, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto rep = xa_air_ra_vreg_rep(al_vec_ref(vregs, i));
    if (al_equal(rep, "f64") || al_equal(rep, "f32") || al_equal(rep, "simd")) {
      return true;
    } else {
      return xa_be_x64_vregs_has_fp_p(vregs, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
/// rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
[[nodiscard]] AlVal xa_be_x64_mir_add_uses_raw(auto raw_args, auto raw_idx, auto vmap, auto vrep_m, auto ucfg, auto gidx, auto fidx, auto fixed_seen, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_be_x64_mir_add_uses_raw(
        al_tail(raw_args),
        al_fx_add(raw_idx, int64_t{1}),
        vmap,
        vrep_m,
        ucfg,
        gidx,
        fidx,
        fixed_seen,
        acc
      );
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_be_x64_mir_add_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          ucfg,
          gidx,
          fidx,
          fixed_seen,
          acc
        );
      } else {
        const auto rep0 = al_if(al_is_null(vrep_m), [&]() { return nullptr; }, [&]() { return xa_air_ra_vrep_get(vrep_m, vid); });
        const auto fp_or_simd = ((!al_is_null(rep0)) &&
          (al_equal(rep0, "f64") || al_equal(rep0, "f32") || al_equal(rep0, "simd")));
        const auto ukind = al_nth(int64_t{0}, ucfg);
        const auto targs = al_nth(int64_t{1}, ucfg);
        const auto tfp = al_nth(int64_t{2}, ucfg);
        const auto fixed_call_p = al_nth(int64_t{3}, ucfg);
        const auto cas_old_idx = al_nth(int64_t{4}, ucfg);
        const auto n_targs = al_nth(int64_t{5}, ucfg);
        const auto con_raw = [&]() -> AlVal {
          if (al_truthy(fixed_call_p)) {
            if (al_truthy(fp_or_simd)) {
              if (al_truthy(al_if(al_truthy(al_nth(int64_t{7}, ucfg)), [&]() { return xa_air_int_fp_ret_reg_p(al_nth(int64_t{6}, ucfg), fidx); }, [&]() { return xa_air_int_fp_arg_reg_p(al_nth(int64_t{6}, ucfg), fidx); }))) {
                return al_list(al_sym("fixed"), al_nth(fidx, tfp));
              } else {
                return al_sym("fp");
              }
            } else {
              if (gidx < n_targs) {
                return al_list(al_sym("fixed"), al_nth(gidx, targs));
              } else {
                return al_sym("any");
              }
            }
          } else if ((ukind == int64_t{1}) && (raw_idx == int64_t{0})) {
            return al_list(al_sym("fixed"), "rax");
          } else if ((ukind == int64_t{2}) && (raw_idx == int64_t{1})) {
            return al_list(al_sym("fixed"), "rcx");
          } else if ((ukind == int64_t{3}) && (raw_idx == cas_old_idx)) {
            return al_list(al_sym("fixed"), "rax");
          } else if ((ukind == int64_t{4}) && (raw_idx == int64_t{0})) {
            return al_list(al_sym("fixed"), "rdi");
          } else if ((ukind == int64_t{4}) && (raw_idx == int64_t{1})) {
            return al_list(al_sym("fixed"), "rsi");
          } else if ((ukind == int64_t{4}) && (raw_idx == int64_t{2})) {
            return al_list(al_sym("fixed"), "rdx");
          } else if ((ukind == int64_t{5}) && (raw_idx < int64_t{7})) {
            return al_list(
              al_sym("fixed"),
              al_nth(raw_idx, sexp("rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"))
            );
          } else if (al_truthy(fp_or_simd)) {
            return al_sym("fp");
          } else {
            return al_sym("any");
          }
        }();
        const auto is_fixed = (al_is_pair(con_raw) && al_eq(al_head(con_raw), al_sym("fixed")));
        const auto dup_fixed = al_and(
          is_fixed,
          [&]() -> AlVal {
            return ((!al_is_null(fixed_seen)) && al_has(fixed_seen, vid));
          }
        );
        const auto con = [&]() -> AlVal {
          if (al_truthy(dup_fixed)) {
            if (al_truthy(fp_or_simd)) {
              return al_sym("fp");
            } else {
              return al_sym("any");
            }
          } else {
            return con_raw;
          }
        }();
        const auto fseen1 = al_if((al_truthy(is_fixed) && (!al_truthy(dup_fixed))), [&]() { return al_put(al_if(al_is_null(fixed_seen), [&]() { return AlMap{}; }, [&]() { return fixed_seen; }), vid, true); }, [&]() { return fixed_seen; });
        const auto gidx1 = al_if((al_truthy(fixed_call_p) && (!al_truthy(fp_or_simd))), [&]() { return al_fx_add(gidx, int64_t{1}); }, [&]() { return gidx; });
        const auto fidx1 = al_if((al_truthy(fixed_call_p) && al_truthy(fp_or_simd)), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
        return xa_be_x64_mir_add_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          ucfg,
          gidx1,
          fidx1,
          fseen1,
          al_cons(xa_air_ra_mk_use(vid, con), acc)
        );
      }
    }
  }
}

/// Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
/// addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
/// and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
[[nodiscard]] AlVal xa_be_x64_mir_v_tie_idx(auto opstr, auto raw_args, auto dsts) {
  if (al_equal(opstr, "v.fma")) {
    if ((xa_list_len(raw_args) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, raw_args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, raw_args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, raw_args)), al_sym("var"))) {
      return int64_t{2};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.div")) {
    if (al_is_pair(raw_args) &&
      al_eq(xa_air_v_op_tag(al_head(raw_args)), al_sym("var")) &&
      al_is_pair(dsts) &&
      (xa_air_type_bytes(xa_air_v_dst_type(al_head(dsts))) <= int64_t{16})) {
      return int64_t{0};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.extract") ||
    al_equal(opstr, "v.widen") ||
    al_equal(opstr, "v.sqrt") ||
    al_equal(opstr, "v.pack") ||
    al_equal(opstr, "v.packh")) {
    const auto src = al_if((al_is_pair(raw_args) && al_eq(xa_air_v_op_tag(al_head(raw_args)), al_sym("imm-type"))), [&]() { return al_tail(raw_args); }, [&]() { return raw_args; });
    if (al_is_pair(src) && al_eq(xa_air_v_op_tag(al_head(src)), al_sym("var"))) {
      return int64_t{0};
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups).
[[nodiscard]] AlVal xa_be_x64_mir_build_defs_int(auto dvids, auto idx, auto fixed0, auto trets, auto n_trets, auto call_or_ret, auto tied0_ok, auto gidx, auto acc) {
  if (al_is_null(dvids)) {
    return al_reverse(acc);
  } else {
    const auto vid = al_head(dvids);
    const auto con = [&]() -> AlVal {
      if ((idx == int64_t{0}) && (!al_is_null(fixed0))) {
        return al_list(al_sym("fixed"), fixed0);
      } else if ((idx == int64_t{0}) && al_truthy(tied0_ok)) {
        return al_list(
          al_sym("tied"),
          al_if(al_is_int(tied0_ok), [&]() { return tied0_ok; }, [&]() { return int64_t{0}; })
        );
      } else if (al_truthy(call_or_ret)) {
        if (gidx < n_trets) {
          return al_list(al_sym("fixed"), al_nth(gidx, trets));
        } else {
          return al_sym("any");
        }
      } else {
        return al_sym("any");
      }
    }();
    const auto gidx1 = al_if(al_truthy(call_or_ret), [&]() { return al_fx_add(gidx, int64_t{1}); }, [&]() { return gidx; });
    return xa_be_x64_mir_build_defs_int(
      al_tail(dvids),
      al_fx_add(idx, int64_t{1}),
      fixed0,
      trets,
      n_trets,
      call_or_ret,
      tied0_ok,
      gidx1,
      al_cons(xa_air_ra_mk_def(vid, con), acc)
    );
  }
}

/// Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs.
[[nodiscard]] AlVal xa_be_x64_mir_build_defs_loop(auto dvids, auto idx, auto vrep_m, auto fixed0, auto trets, auto n_trets, auto tfp, auto call_or_ret, auto tied0_ok, auto gidx, auto fidx, auto acc, auto lay) {
  if (al_is_null(vrep_m)) {
    return xa_be_x64_mir_build_defs_int(
      dvids,
      idx,
      fixed0,
      trets,
      n_trets,
      call_or_ret,
      tied0_ok,
      gidx,
      acc
    );
  } else if (al_is_null(dvids)) {
    return al_reverse(acc);
  } else {
    const auto vid = al_head(dvids);
    const auto rep0 = xa_air_ra_vrep_get(vrep_m, vid);
    const auto fp_or_simd = ((!al_is_null(rep0)) &&
      (al_equal(rep0, "f64") || al_equal(rep0, "f32") || al_equal(rep0, "simd")));
    const auto con = [&]() -> AlVal {
      if ((idx == int64_t{0}) && (!al_is_null(fixed0))) {
        return al_list(al_sym("fixed"), fixed0);
      } else if ((idx == int64_t{0}) && al_truthy(tied0_ok)) {
        return al_list(
          al_sym("tied"),
          al_if(al_is_int(tied0_ok), [&]() { return tied0_ok; }, [&]() { return int64_t{0}; })
        );
      } else if (al_truthy(call_or_ret)) {
        if (al_truthy(fp_or_simd)) {
          if (al_truthy(xa_air_int_fp_ret_reg_p(lay, fidx))) {
            return al_list(al_sym("fixed"), al_nth(fidx, tfp));
          } else {
            return al_sym("fp");
          }
        } else {
          if (gidx < n_trets) {
            return al_list(al_sym("fixed"), al_nth(gidx, trets));
          } else {
            return al_sym("any");
          }
        }
      } else if (al_truthy(fp_or_simd)) {
        return al_sym("fp");
      } else {
        return al_sym("any");
      }
    }();
    const auto gidx1 = al_if((al_truthy(call_or_ret) && (!al_truthy(fp_or_simd))), [&]() { return al_fx_add(gidx, int64_t{1}); }, [&]() { return gidx; });
    const auto fidx1 = al_if((al_truthy(call_or_ret) && al_truthy(fp_or_simd)), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
    return xa_be_x64_mir_build_defs_loop(
      al_tail(dvids),
      al_fx_add(idx, int64_t{1}),
      vrep_m,
      fixed0,
      trets,
      n_trets,
      tfp,
      call_or_ret,
      tied0_ok,
      gidx1,
      fidx1,
      al_cons(xa_air_ra_mk_def(vid, con), acc),
      lay
    );
  }
}

/// Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
/// convention), or default constraints for other non-l instructions.
// local
[[nodiscard]] AlVal xa_be_x64_mir_build_call_defs(auto dvids, auto vrep_m, auto target, auto call_p, auto lay) {
  const auto trets = al_if(al_truthy(call_p), [&]() { return xa_air_ra_tgt_rets(target); }, [&]() { return nullptr; });
  return xa_be_x64_mir_build_defs_loop(
    dvids,
    int64_t{0},
    vrep_m,
    nullptr,
    trets,
    xa_list_len(trets),
    al_if(al_truthy(call_p), [&]() { return xa_air_ra_tgt_fp(target); }, [&]() { return nullptr; }),
    call_p,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    lay
  );
}

/// Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
/// flags, hardware clobber sets, and fixed/tied operand constraints.
[[nodiscard]] AlVal xa_be_x64_mir_inst(auto ins, auto vmap, auto vrep_m, auto target, auto all_caller_clobs) {
  const auto op0 = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto c0 = al_if((al_len(opstr) > int64_t{0}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
  return xa_be_x64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs, nullptr);
}

/// Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR).
[[nodiscard]] AlVal xa_be_x64_mir_l_clobbers_con(auto opstr, int64_t c2, int64_t con, auto raw_args, auto all_caller_clobs) {
  const auto ukind = (con & int64_t{7});
  if ((c2 == int64_t{97}) && al_equal(opstr, "l.alloc")) {
    return sexp("rax", "rcx");
  } else if (((c2 == int64_t{97}) && al_equal(opstr, "l.alloc.fill")) ||
    ((c2 == int64_t{115}) && al_equal(opstr, "l.store.wb")) ||
    ((c2 == int64_t{109}) && al_equal(opstr, "l.memset"))) {
    return all_caller_clobs;
  } else if ((c2 == int64_t{105}) && al_equal(opstr, "l.isa")) {
    return sexp("rax", "rcx", "rdx", "flags");
  } else if ((c2 == int64_t{99}) &&
    al_equal(opstr, "l.cpu.has") &&
    (!al_truthy(xa_be_x64_cpu_has_flag_p(raw_args)))) {
    return sexp("rax", "rcx", "rdx");
  } else if ((ukind == int64_t{1}) || (con == int64_t{16})) {
    return sexp("rax", "rdx");
  } else if ((ukind == int64_t{2}) &&
    al_is_pair(al_tail(raw_args)) &&
    (!(al_eq(xa_air_v_op_tag(al_head(al_tail(raw_args))), al_sym("imm-i"))))) {
    return sexp("rcx");
  } else if (ukind == int64_t{3}) {
    return sexp("rax");
  } else if (ukind == int64_t{4}) {
    return sexp("rdi", "rsi", "rdx", "rcx");
  } else if (ukind == int64_t{5}) {
    return sexp("rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9");
  } else {
    return nullptr;
  }
}

/// Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`).
[[nodiscard]] AlVal xa_be_x64_mir_l_clobbers(auto opstr, int64_t c2, auto raw_args, auto all_caller_clobs) {
  return xa_be_x64_mir_l_clobbers_con(
    opstr,
    c2,
    xa_be_x64_mir_l_constraints(opstr, c2),
    raw_args,
    all_caller_clobs
  );
}

/// Lower an instruction using the opcode already decoded by the MIR block walk.
// local
[[nodiscard]] AlVal xa_be_x64_mir_inst_op(auto ins, auto opstr, auto c0, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto nogc_fns) {
  const auto raw_args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto def_vids = [&]() -> AlVal {
    if (al_is_null(dsts)) {
      return nullptr;
    } else if (al_is_null(al_tail(dsts))) {
      const auto dv = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(al_head(dsts)));
      if (al_is_null(dv)) {
        return nullptr;
      } else {
        return al_list(dv);
      }
    } else {
      return xa_air_ra_bridge_dst_vids(dsts, vmap, nullptr);
    }
  }();
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((al_len(opstr) > int64_t{2}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
    const auto alloc_p = ((c2 == int64_t{97}) && (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")));
    const auto cold_alloc_p = al_and(alloc_p, [&]() -> AlVal { return al_equal(opstr, "l.alloc"); });
    const auto flags = [&]() -> AlVal {
      if (al_truthy(cold_alloc_p)) {
        return int64_t{257};
      } else if (al_truthy(alloc_p)) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }();
    const auto con = xa_be_x64_mir_l_constraints(opstr, c2);
    const auto ukind = (con & int64_t{7});
    const auto clobbers = xa_be_x64_mir_l_clobbers_con(opstr, c2, con, raw_args, all_caller_clobs);
    const auto uses = [&]() -> AlVal {
      if (ukind == int64_t{0}) {
        if (al_is_null(vrep_m)) {
          return xa_be_x64_mir_add_uses_nofixed_int(raw_args, vmap, nullptr);
        } else {
          return xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
        }
      } else {
        const auto cas_old_idx = [&]() -> AlVal {
          if ((ukind == int64_t{3}) &&
            al_is_pair(raw_args) &&
            al_eq(xa_air_v_op_tag(al_head(raw_args)), al_sym("imm-type"))) {
            return int64_t{3};
          } else {
            return int64_t{2};
          }
        }();
        return xa_be_x64_mir_add_uses_raw(
          raw_args,
          int64_t{0},
          vmap,
          vrep_m,
          al_list(ukind, nullptr, nullptr, nullptr, cas_old_idx, int64_t{0}),
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    const auto tied0_ok = al_and(
      ((con & int64_t{8}) == int64_t{8}),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(uses),
          [&]() -> AlVal {
            return xa_air_ra_bridge_raw_arg0_var_p(raw_args);
          }
        );
      }
    );
    const auto fixed0 = [&]() -> AlVal {
      const auto xar_case_k = (con & int64_t{48});
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{16}:
          {
            return "rax";
          }
          case int64_t{32}:
          {
            return "rdx";
          }
          default: break;
        }
      }
      return nullptr;
    }();
    const auto defs = [&]() -> AlVal {
      if (al_is_null(def_vids)) {
        return nullptr;
      } else if ((c2 == int64_t{99}) && al_equal(opstr, "l.clo.self")) {
        return nullptr;
      } else if (al_is_null(vrep_m) && al_is_null(al_tail(def_vids))) {
        return al_list(
          xa_air_ra_mk_def(
            al_head(def_vids),
            [&]() -> AlVal {
              if (!al_is_null(fixed0)) {
                return al_list(al_sym("fixed"), fixed0);
              } else if (al_truthy(tied0_ok)) {
                return sexp(al_sym("tied"), int64_t{0});
              } else {
                return al_sym("any");
              }
            }()
          )
        );
      } else {
        return xa_be_x64_mir_build_defs_loop(
          def_vids,
          int64_t{0},
          vrep_m,
          fixed0,
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          tied0_ok,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags);
  } else if (c0 == int64_t{118}) {
    const auto uses = xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, nullptr);
    const auto tie = al_if((al_is_pair(uses) && al_is_pair(def_vids)), [&]() { return xa_be_x64_mir_v_tie_idx(opstr, raw_args, xa_air_inst_dsts(ins)); }, [&]() { return nullptr; });
    const auto defs = [&]() -> AlVal {
      if (al_is_null(def_vids)) {
        return nullptr;
      } else {
        return xa_be_x64_mir_build_defs_loop(
          def_vids,
          int64_t{0},
          vrep_m,
          nullptr,
          nullptr,
          int64_t{0},
          nullptr,
          nullptr,
          tie,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      }
    }();
    return xa_air_ra_mk_minst(opstr, uses, defs, nullptr, int64_t{0});
  } else {
    const auto attrs = xa_air_inst_attrs(ins);
    const auto rt_call_p = ((c0 == int64_t{99}) && al_equal(opstr, "call.rt"));
    const auto ext_call_p = ((c0 == int64_t{99}) && al_equal(opstr, "call.ext"));
    const auto ext_raw_p = ((c0 == int64_t{99}) && al_equal(opstr, "call.ext.raw"));
    const auto rt_callee = al_if((al_truthy(rt_call_p) && al_is_pair(raw_args)), [&]() { return xa_air_v_callee_name(raw_args); }, [&]() { return nullptr; });
    const auto seed_p = al_and(
      rt_call_p,
      [&]() -> AlVal {
        return (al_equal(rt_callee, "rt_w1d_hash_seed") &&
          (xa_list_len(raw_args) == int64_t{1}) &&
          (xa_list_len(def_vids) == int64_t{1}));
      }
    );
    const auto in_nurs_p = al_and(
      rt_call_p,
      [&]() -> AlVal {
        return ((al_equal(rt_callee, "rt_w1d_in_nursery") || al_equal(rt_callee, "rt_w1d_vec_writable")) &&
          (xa_list_len(raw_args) == int64_t{2}) &&
          (xa_list_len(def_vids) == int64_t{1}));
      }
    );
    const auto call_p = [&]() -> AlVal {
      if (al_truthy(in_nurs_p) || al_truthy(seed_p)) {
        return nullptr;
      } else if (c0 == int64_t{99}) {
        return (al_equal(opstr, "call") ||
          al_equal(opstr, "call.u") ||
          al_equal(opstr, "call.clo") ||
          al_equal(opstr, "call.rt") ||
          al_equal(opstr, "call.ext") ||
          al_equal(opstr, "call.ext.raw"));
      } else {
        return al_equal(opstr, "h.mv.call");
      }
    }();
    const auto clo_call_p = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
    const auto rt_gc_p = (al_is_null(rt_callee) ? true : (!xa_be_x64_rt_nogc_p(rt_callee)));
    const auto nogc_call_p = al_or(
      ext_raw_p,
      [&]() -> AlVal {
        return al_or(
          al_and(
            rt_call_p,
            [&]() -> AlVal {
              return al_and(
                al_or(
                  (!al_truthy(rt_gc_p)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(attrs),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto ng_attr = xa_air_v_get_attr(attrs, "nogc");
                          return ((!al_is_null(ng_attr)) &&
                            (!al_is_null(al_tail(ng_attr))) &&
                            ((al_tail(xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr)) & int64_t{28}) == int64_t{0}));
                        }();
                      }
                    );
                  }
                ),
                [&]() -> AlVal {
                  return (al_is_null(attrs) || al_is_null(xa_air_v_has_attr_p(attrs, "safepoint")));
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              nogc_fns,
              [&]() -> AlVal {
                return al_and(
                  call_p,
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_v_call_op_p(opstr),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto callee = xa_air_v_callee_name(raw_args);
                              return al_and(callee, [&]() -> AlVal { return al_has(nogc_fns, callee); });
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
    const auto arena_enter_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.arena.enter"));
    const auto arena_exit_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.arena.exit"));
    const auto catch_enter_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.catch.enter"));
    const auto catch_exit_p = ((c0 == int64_t{104}) && al_equal(opstr, "h.catch.exit"));
    const auto clo_new_sp_p = ((c0 == int64_t{104}) &&
      al_equal(opstr, "h.clo.new") &&
      (xa_list_len(raw_args) > int64_t{1}));
    const auto safepoint_p = al_or(
      al_and(call_p, [&]() -> AlVal { return (!al_truthy(nogc_call_p)); }),
      [&]() -> AlVal {
        return al_or(
          arena_exit_p,
          [&]() -> AlVal {
            return al_or(
              catch_enter_p,
              [&]() -> AlVal {
                return al_or(
                  clo_new_sp_p,
                  [&]() -> AlVal {
                    return al_and(
                      (c0 == int64_t{104}),
                      [&]() -> AlVal {
                        return xa_air_ra_bridge_is_h_gc_op_p(opstr);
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
    const auto f0 = (al_truthy(safepoint_p) ? int64_t{1} : int64_t{0});
    const auto f1 = al_if(al_truthy(call_p), [&]() { return (f0 | int64_t{2}); }, [&]() { return f0; });
    const auto f4 = al_if(al_truthy(arena_enter_p), [&]() { return (f1 | int64_t{16}); }, [&]() { return f1; });
    const auto f5 = al_if(al_truthy(arena_exit_p), [&]() { return (f4 | int64_t{32}); }, [&]() { return f4; });
    const auto f6 = al_if(al_truthy(catch_enter_p), [&]() { return (f5 | int64_t{64}); }, [&]() { return f5; });
    const auto flags = al_if(al_truthy(catch_exit_p), [&]() { return (f6 | int64_t{128}); }, [&]() { return f6; });
    const auto clobbers = [&]() -> AlVal {
      if (al_truthy(ext_call_p)) {
        return al_append(all_caller_clobs, xa_air_ra_tgt_root(target));
      } else if (al_truthy(call_p) ||
        al_truthy(arena_exit_p) ||
        al_truthy(safepoint_p) ||
        al_truthy(arena_enter_p)) {
        return all_caller_clobs;
      } else if (al_truthy(in_nurs_p)) {
        return al_list("r10", "flags");
      } else {
        return nullptr;
      }
    }();
    const auto var_rt_p = al_and(
      rt_call_p,
      [&]() -> AlVal {
        return ((!al_is_null(rt_callee)) && xa_be_x64_rt_variadic_p(rt_callee));
      }
    );
    const auto lay = al_if(al_truthy(call_p), [&]() { return xa_air_int_call_layout(ins, target); }, [&]() { return nullptr; });
    const auto fixed_call_p = al_and(
      call_p,
      [&]() -> AlVal {
        return ((!al_truthy(clo_call_p)) && (!al_truthy(var_rt_p)));
      }
    );
    const auto use_args = [&]() -> AlVal {
      if (al_truthy(ext_call_p) || al_truthy(ext_raw_p)) {
        if (al_is_pair(raw_args) && al_is_pair(al_tail(raw_args))) {
          return al_tail(al_tail(raw_args));
        } else {
          return nullptr;
        }
      } else {
        return raw_args;
      }
    }();
    const auto uses = [&]() -> AlVal {
      if (al_truthy(fixed_call_p)) {
        const auto ucfg = xa_be_x64_mir_call_use_cfg(target, nullptr, lay);
        return xa_be_x64_mir_add_uses_raw(
          use_args,
          int64_t{0},
          vmap,
          vrep_m,
          ucfg,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      } else if (al_is_null(vrep_m)) {
        return xa_be_x64_mir_add_uses_nofixed_int(use_args, vmap, nullptr);
      } else {
        return xa_be_x64_mir_add_uses_nofixed(use_args, vmap, vrep_m, nullptr);
      }
    }();
    const auto defs = al_if(al_is_null(def_vids), [&]() { return nullptr; }, [&]() { return xa_be_x64_mir_build_call_defs(def_vids, vrep_m, target, call_p, lay); });
    return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags);
  }
}

/// Convert a block's AIR instructions into a list of RA MIR instructions.
[[nodiscard]] AlVal xa_be_x64_mir_insts_loop(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_mir_insts_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      vrep_m,
      target,
      all_caller_clobs,
      al_cons(xa_be_x64_mir_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target, all_caller_clobs), acc)
    );
  }
}

/// Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
/// emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
/// `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
// local
[[nodiscard]] AlVal xa_be_x64_mir_try_mul_mulh(auto ins0, auto op0, auto ins1, auto vmap) {
  const auto op1_raw = xa_air_inst_op(ins1);
  const auto op1 = al_if(al_is_str(op1_raw), [&]() { return op1_raw; }, [&]() { return al_str(op1_raw); });
  const auto fwd_p = (al_equal(op0, "l.mul") && (al_equal(op1, "l.umulh") || al_equal(op1, "l.mulh")));
  const auto rev_p = ((!al_truthy(fwd_p)) &&
    al_equal(op1, "l.mul") &&
    (al_equal(op0, "l.umulh") || al_equal(op0, "l.mulh")));
  if (!(al_truthy(fwd_p) || al_truthy(rev_p))) {
    return nullptr;
  } else {
    const auto d0s = xa_air_inst_dsts(ins0);
    const auto d1s = xa_air_inst_dsts(ins1);
    if (!(al_is_pair(d0s) &&
      al_is_null(al_tail(d0s)) &&
      al_is_pair(d1s) &&
      al_is_null(al_tail(d1s)) &&
      al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d0s))))) &&
      al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_head(d1s))))))) {
      return nullptr;
    } else {
      const auto a0s = xa_air_inst_args(ins0);
      const auto a1s = xa_air_inst_args(ins1);
      const auto x0 = al_nth(int64_t{0}, a0s);
      const auto y0 = al_nth(int64_t{1}, a0s);
      const auto x1 = al_nth(int64_t{0}, a1s);
      const auto y1 = al_nth(int64_t{1}, a1s);
      if (!((al_equal(x0, x1) && al_equal(y0, y1)) || (al_equal(x0, y1) && al_equal(y0, x1)))) {
        return nullptr;
      } else {
        const auto lo_d = al_if(al_truthy(fwd_p), [&]() { return al_head(d0s); }, [&]() { return al_head(d1s); });
        const auto hi_d = al_if(al_truthy(fwd_p), [&]() { return al_head(d1s); }, [&]() { return al_head(d0s); });
        const auto lo_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(lo_d));
        const auto hi_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(hi_d));
        if (al_is_null(lo_v) || al_is_null(hi_v) || (lo_v == hi_v)) {
          return nullptr;
        } else {
          const auto u0 = [&]() -> AlVal {
            if (al_eq(xa_air_v_op_tag(x0), al_sym("var"))) {
              const auto v = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(x0));
              if (al_is_null(v)) {
                return nullptr;
              } else {
                return al_list(xa_air_ra_mk_use(v, al_list(al_sym("fixed"), "rax")));
              }
            } else {
              return nullptr;
            }
          }();
          const auto u1 = [&]() -> AlVal {
            if (al_eq(xa_air_v_op_tag(y0), al_sym("var"))) {
              const auto v = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(y0));
              if (al_is_null(v)) {
                return u0;
              } else {
                return xa_append_fast(u0, al_list(xa_air_ra_mk_use(v, al_sym("any"))));
              }
            } else {
              return u0;
            }
          }();
          const auto mi0 = xa_air_ra_mk_minst(op0, u1, nullptr, al_list("rax", "rdx"), int64_t{0});
          const auto mi1 = xa_air_ra_mk_minst(
            op1,
            nullptr,
            al_list(
              xa_air_ra_mk_def(lo_v, al_sym("any")),
              xa_air_ra_mk_def(hi_v, al_list(al_sym("fixed"), "rdx"))
            ),
            nullptr,
            int64_t{0}
          );
          return al_cons(mi0, mi1);
        }
      }
    }
  }
}

/// Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
/// Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
/// cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
/// calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
// local
[[nodiscard]] AlVal xa_be_x64_mir_insts_rev(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto all_caller_clobs, auto nogc_fns, auto acc, auto fmask, auto clo_rev) {
  if (i >= n) {
    return std::vector<AlVal>{acc, fmask, clo_rev};
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    const auto mm = [&]() -> AlVal {
      if ((c0 == int64_t{108}) &&
        (al_fx_add(i, int64_t{1}) < n) &&
        (al_equal(op, "l.mul") || al_equal(op, "l.umulh") || al_equal(op, "l.mulh"))) {
        return xa_be_x64_mir_try_mul_mulh(
          ins,
          op,
          xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})),
          vmap
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(mm)) {
      return xa_be_x64_mir_insts_rev(
        insts,
        al_fx_add(i, int64_t{2}),
        n,
        vmap,
        vrep_m,
        target,
        all_caller_clobs,
        nogc_fns,
        al_cons(al_tail(mm), al_cons(al_head(mm), acc)),
        fmask,
        clo_rev
      );
    } else {
      const auto mi0 = xa_be_x64_mir_inst_op(ins, op, c0, vmap, vrep_m, target, all_caller_clobs, nogc_fns);
      const auto mi = [&]() -> AlVal {
        if ((fmask & int64_t{13312}) == int64_t{1024}) {
          return xa_be_x64_mir_cold_call(op, mi0, nullptr);
        } else if ((fmask & int64_t{13312}) == int64_t{9216}) {
          return xa_be_x64_mir_cold_call(op, mi0, true);
        } else {
          return mi0;
        }
      }();
      const auto extra = [&]() -> AlVal {
        if ((c0 == int64_t{104}) && al_equal(op, "h.case")) {
          return int64_t{512};
        } else if ((c0 == int64_t{99}) &&
          ((fmask & int64_t{3072}) == int64_t{0}) &&
          (al_equal(op, "call.rt") || al_equal(op, "call") || al_equal(op, "call.u")) &&
          al_truthy(xa_be_x64_noreturn_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins))))) {
          return int64_t{1024};
        } else {
          return int64_t{0};
        }
      }();
      const auto clo1 = al_if(((c0 == int64_t{108}) && al_equal(op, "l.clo.self")), [&]() { return xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, nullptr), clo_rev); }, [&]() { return clo_rev; });
      return xa_be_x64_mir_insts_rev(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vmap,
        vrep_m,
        target,
        all_caller_clobs,
        nogc_fns,
        al_cons(mi, acc),
        (fmask | (xa_air_ra_minst_flags(mi) | extra)),
        clo1
      );
    }
  }
}

/// True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
/// cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
/// the arena scrub plan does not cover the save slots.
[[nodiscard]] AlVal xa_be_x64_cold_csp_ok_p(auto blocks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler"))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_insts_open_region_p(
    xa_air_blk_insts(xa_air_v_blk_at(blocks, i)),
    int64_t{0},
    xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blocks, i)))
  ))) {
    return nullptr;
  } else {
    return xa_be_x64_cold_csp_ok_p(blocks, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`.
[[nodiscard]] AlVal xa_be_x64_insts_open_region_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)));
    return (al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter"));
  }())) {
    return true;
  } else {
    return xa_be_x64_insts_open_region_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
/// live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
/// around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
[[nodiscard]] AlVal xa_be_x64_mir_cold_call(auto op, auto mi, auto nogc_only_p) {
  const auto fl = xa_air_ra_minst_flags(mi);
  if ((!((fl & int64_t{2}) == int64_t{0})) &&
    ((fl & int64_t{256}) == int64_t{0}) &&
    ((!al_truthy(nogc_only_p)) || ((fl & int64_t{1}) == int64_t{0})) &&
    (al_equal(op, "call.rt") ||
      al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo"))) {
    return xa_air_ra_mk_minst(
      al_at_c<0>(mi),
      al_at_c<1>(mi),
      al_at_c<2>(mi),
      nullptr,
      (fl | int64_t{256})
    );
  } else {
    return mi;
  }
}

/// True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
/// used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
[[nodiscard]] AlVal xa_be_x64_noreturn_rt_p(auto nm) {
  return al_and(
    al_is_str(nm),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(nm, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return al_or(
            ((al_len(nm) > int64_t{7}) && al_string_eq_at(nm, int64_t{0}, "rt_err_")),
            [&]() -> AlVal {
              return (al_equal(nm, "rt_prim_oob") ||
                al_equal(nm, "rt_prim_oob_val") ||
                al_equal(nm, "rt_div_zero") ||
                al_equal(nm, "rt_fatal_str") ||
                al_equal(nm, "rt_gc_oom") ||
                al_equal(nm, "rt_sb_stack_err") ||
                al_equal(nm, "rt_b_error") ||
                al_equal(nm, "rt_sandbox_fuel_err"));
            }
          );
        }
      );
    }
  );
}

/// Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
/// Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
// local
[[nodiscard]] AlVal xa_be_x64_mir_blocks_loop(auto blocks, auto i, auto n, auto bmap, auto bpvids, auto vmap, auto vrep_m, auto abn_edges_m, auto target, auto all_caller_clobs, auto nogc_fns, auto clo_rev, auto blk_acc, auto sp_p, auto catch_p, auto csp_off, auto fn_lay) {
  if (i >= n) {
    const auto clo_vids = al_reverse(clo_rev);
    const auto blks = xa_air_list_to_vec(al_reverse(blk_acc));
    const auto bs = [&]() -> AlVal {
      if (al_is_null(clo_vids)) {
        return blks;
      } else {
        const auto entry = al_at_c<0>(blks);
        return al_vec_set(blks, int64_t{0}, al_vec_set(entry, int64_t{3}, xa_append_fast(xa_air_ra_mblk_params(entry), clo_vids)));
      }
    }();
    return al_list(bs, sp_p, catch_p, clo_vids);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto cold_seed = (csp_off | [&]() -> AlVal {
      if (al_is_pair(battrs) &&
        (al_truthy(xa_air_v_has_attr_p(battrs, "cold")) ||
          al_truthy(xa_air_v_has_attr_p(battrs, "pwf-cold")))) {
        return int64_t{1024};
      } else if (i == int64_t{0}) {
        return int64_t{2048};
      } else {
        return int64_t{0};
      }
    }());
    const auto handler_p = al_and(
      al_is_pair(battrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "handler");
      }
    );
    const auto params = al_vec_ref(bpvids, i);
    const auto mi_res = xa_be_x64_mir_insts_rev(
      insts,
      int64_t{0},
      ni,
      vmap,
      vrep_m,
      target,
      all_caller_clobs,
      nogc_fns,
      nullptr,
      cold_seed,
      clo_rev
    );
    const auto minsts_rev = al_at_c<0>(mi_res);
    const auto body_fmask = al_at_c<1>(mi_res);
    const auto cold_p = (!((body_fmask & int64_t{1024}) == int64_t{0}));
    const auto tm = xa_air_blk_term(blk);
    const auto tm_op0 = xa_air_term_op(tm);
    const auto tm_op = al_if(al_is_str(tm_op0), [&]() { return tm_op0; }, [&]() { return al_str(tm_op0); });
    const auto tm_args = xa_air_term_args(tm);
    const auto tcall_p = xa_air_v_tailcall_op_p(tm_op);
    const auto clo_tcall_p = al_equal(tm_op, "tailcall.clo");
    const auto ret_p = al_equal(tm_op, "ret");
    const auto cret_p = al_equal(tm_op, "h.catch-ret");
    const auto user_trap_p = (al_equal(tm_op, "trap") &&
      al_is_pair(tm_args) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(tm_args))), "user"));
    const auto var_trt_p = (al_equal(tm_op, "tailcall.rt") &&
      al_is_pair(tm_args) &&
      xa_be_x64_rt_variadic_p(xa_air_v_callee_name(tm_args)));
    const auto tm_fixed_call_p = al_and(
      al_or(ret_p, [&]() -> AlVal { return tcall_p; }),
      [&]() -> AlVal {
        return ((!al_truthy(clo_tcall_p)) && (!al_truthy(var_trt_p)));
      }
    );
    const auto tm_uses = [&]() -> AlVal {
      if (al_truthy(tm_fixed_call_p)) {
        const auto tm_ucfg = xa_be_x64_mir_call_use_cfg(
          target,
          ret_p,
          xa_air_int_term_layout(tm, tm_op, fn_lay, target)
        );
        return xa_be_x64_mir_add_uses_raw(
          tm_args,
          int64_t{0},
          vmap,
          vrep_m,
          tm_ucfg,
          int64_t{0},
          int64_t{0},
          nullptr,
          nullptr
        );
      } else if (al_is_null(vrep_m)) {
        return xa_be_x64_mir_add_uses_nofixed_int(tm_args, vmap, nullptr);
      } else {
        return xa_be_x64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, nullptr);
      }
    }();
    const auto retaining_call_p = al_or(clo_tcall_p, [&]() -> AlVal { return var_trt_p; });
    const auto tm_flags = ((al_truthy(retaining_call_p) ? int64_t{2} : int64_t{0}) | ((al_truthy(retaining_call_p) || al_truthy(cret_p) || al_truthy(user_trap_p)) ? int64_t{1} : int64_t{0}));
    const auto tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, nullptr, nullptr, tm_flags);
    const auto minsts = al_reverse(al_cons(tm_minst, minsts_rev));
    const auto all_fmask = (body_fmask | tm_flags);
    const auto hcase_refs = [&]() -> AlVal {
      if ((body_fmask & int64_t{512}) == int64_t{0}) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_air_ra_bridge_hcase_refs_insts(
          insts,
          int64_t{0},
          ni,
          bmap,
          bpvids,
          vmap,
          nullptr,
          nullptr
        );
      }
    }();
    const auto trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, nullptr, nullptr);
    const auto abn_succs = al_get(abn_edges_m, i);
    const auto norm_succs = xa_air_ra_iset_from_list(xa_append_fast(al_head(hcase_refs), al_head(trefs)));
    const auto succs = al_if(al_is_null(abn_succs), [&]() { return norm_succs; }, [&]() { return xa_air_ra_iset_union(abn_succs, norm_succs); });
    const auto ecs = xa_append_fast(al_tail(hcase_refs), al_tail(trefs));
    const auto ce_targets = al_if((!((body_fmask & int64_t{64}) == int64_t{0})), [&]() { return xa_air_ra_bridge_catch_enters_insts(insts, int64_t{0}, ni, bmap, nullptr); }, [&]() { return nullptr; });
    const auto blk_catch = al_or(
      handler_p,
      [&]() -> AlVal {
        return al_or((!((all_fmask & int64_t{192}) == int64_t{0})), [&]() -> AlVal { return cret_p; });
      }
    );
    const auto blk_sp = al_or(blk_catch, [&]() -> AlVal { return (!((all_fmask & int64_t{1}) == int64_t{0})); });
    const auto mblk = [&]() -> AlVal {
      if (al_is_null(abn_succs)) {
        return xa_air_ra_mk_mblk_hc(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets
        );
      } else {
        return xa_air_ra_mk_mblk_hca(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets,
          norm_succs
        );
      }
    }();
    return xa_be_x64_mir_blocks_loop(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      bmap,
      bpvids,
      vmap,
      vrep_m,
      abn_edges_m,
      target,
      all_caller_clobs,
      nogc_fns,
      al_at_c<2>(mi_res),
      al_cons(mblk, blk_acc),
      al_or(sp_p, [&]() -> AlVal { return blk_sp; }),
      al_or(catch_p, [&]() -> AlVal { return blk_catch; }),
      csp_off,
      fn_lay
    );
  }
}

/// Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
/// vreg list needed to drive register allocation.
[[nodiscard]] AlVal xa_be_x64_build_mir_nogc(auto air_fn, auto target, auto nogc_fns) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nblks = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto vars = xa_air_v_ordered_vars(air_fn);
  const auto vr = xa_air_ra_bridge_vregs_v(vars, valtbl);
  const auto vmap = al_nth(int64_t{0}, vr);
  const auto vrep_m = al_nth(int64_t{1}, vr);
  const auto vregs = al_nth(int64_t{2}, vr);
  const auto bi0 = xa_air_fn_blkidx(air_fn);
  const auto bmap = al_if((al_is_map(bi0) && (al_len(bi0) == nblks)), [&]() { return bi0; }, [&]() { return xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nblks, AlMap{}); });
  const auto bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, int64_t{0}, nblks, vmap, nullptr);
  const auto all_caller_clobs = xa_air_ra_tgt_all_caller(target);
  const auto abn_edges_m = [&]() -> AlVal {
    if ((nblks == int64_t{0}) ||
      (!(al_truthy(xa_air_ra_blocks_have_handler_p(blocks, int64_t{0}, nblks))))) {
      return AlMap{};
    } else {
      return xa_air_ra_bridge_catch_wl(
        xa_air_ra_q_push(int64_t{0}, al_cons(nullptr, nullptr)),
        al_put(AlMap{}, int64_t{0}, true),
        blocks,
        bmap,
        al_put(AlMap{}, int64_t{0}, nullptr),
        AlMap{}
      );
    }
  }();
  const auto mir_vrep_m = al_if(al_truthy(xa_be_x64_vregs_has_fp_p(vregs, int64_t{0}, al_len(vregs))), [&]() { return vrep_m; }, [&]() { return nullptr; });
  const auto csp_off = [&]() -> AlVal {
    if (!(al_truthy(xa_be_x64_cold_csp_ok_p(blocks, int64_t{0}, nblks)))) {
      return int64_t{4096};
    } else if (al_truthy(xa_air_ra_tgt_is_pinned_p(target, "r12"))) {
      return int64_t{0};
    } else {
      return int64_t{8192};
    }
  }();
  const auto bres = xa_be_x64_mir_blocks_loop(
    blocks,
    int64_t{0},
    nblks,
    bmap,
    bpvids,
    vmap,
    mir_vrep_m,
    abn_edges_m,
    target,
    all_caller_clobs,
    nogc_fns,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    csp_off,
    xa_air_int_fn_layout(air_fn, target)
  );
  return al_list(
    xa_air_ra_mk_mfn(
      xa_air_fn_name(air_fn),
      vregs,
      al_nth(int64_t{0}, bres),
      al_nth(int64_t{1}, bres),
      al_nth(int64_t{2}, bres),
      xa_air_fn_attrs(air_fn)
    ),
    vmap,
    vrep_m,
    bmap,
    al_nth(int64_t{3}, bres)
  );
}

/// Build MIR for a single function without assuming anything about direct callees.
[[nodiscard]] AlVal xa_be_x64_build_mir(auto air_fn, auto target) {
  return xa_be_x64_build_mir_nogc(air_fn, target, nullptr);
}

/// Map the only two reserved feature words to their cached-flag selectors.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_feature(auto label) {
  if (al_equal(label, "rt_has_avx2_fma")) {
    return "avx2-fma";
  } else if (al_equal(label, "rt_has_f16c")) {
    return "f16c";
  } else if (al_equal(label, "rt_has_sse41")) {
    return "sse41";
  } else if (al_equal(label, "rt_has_avx512vl_dq")) {
    return "avx512vl-dq";
  } else {
    return nullptr;
  }
}

/// Recover the SSA name of an operand, without mistaking a symbolic immediate for a use.
[[nodiscard]] AlVal xa_be_x64_fpx_var(auto op) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_air_v_op_arg1(op);
  } else {
    return nullptr;
  }
}

/// Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_chain(auto ins, auto phase, auto addrs, auto acc) {
  const auto op = xa_air_inst_op(ins);
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto d = al_head(ds);
  const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_is_pair(args) && al_is_null(al_tail(args)));
  const auto feature = [&]() -> AlVal {
    if (phase == int64_t{0}) {
      if (al_truthy(one) &&
        al_equal(op, "l.sym.addr") &&
        al_equal(xa_air_v_dst_type(d), "i64") &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return xa_be_x64_fpx_feature(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    } else if (al_truthy(one) && al_equal(op, "l.i64.to.ptr") && al_equal(xa_air_v_dst_type(d), "ptr")) {
      return xa_sb_get_val(xa_be_x64_fpx_var(al_head(args)), addrs);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(feature)) {
    return xa_sb_put(xa_air_v_dst_name(d), feature, acc);
  } else {
    return acc;
  }
}

/// Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_chain_walk(auto bs, auto b, auto i, auto phase, auto addrs, auto acc) {
  if (b >= xa_air_v_nblks(bs)) {
    return acc;
  } else {
    const auto is = xa_air_blk_insts(xa_air_v_blk_at(bs, b));
    if (i >= xa_air_v_ninsts(is)) {
      return xa_be_x64_fpx_chain_walk(bs, al_fx_add(b, int64_t{1}), int64_t{0}, phase, addrs, acc);
    } else {
      return xa_be_x64_fpx_chain_walk(
        bs,
        b,
        al_fx_add(i, int64_t{1}),
        phase,
        addrs,
        xa_be_x64_fpx_chain(xa_air_v_inst_at(is, i), phase, addrs, acc)
      );
    }
  }
}

/// Reject any address/cast use outside the matching chain, including nested block arguments.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_check_uses(auto vars, auto except, auto addrs, auto casts) {
  if (al_is_null(vars)) {
    return true;
  } else if ((!(al_equal(al_head(vars), except))) &&
    (al_truthy(xa_sb_get_val(al_head(vars), addrs)) ||
      al_truthy(xa_sb_get_val(al_head(vars), casts)))) {
    throw std::runtime_error(al_str("x64 FP feature flag address escapes its offset-zero i64 load"));
  } else {
    return xa_be_x64_fpx_check_uses(al_tail(vars), except, addrs, casts);
  }
}

/// Reserved words may not be materialized by alternate symbolic address operands either.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_check_symbols(auto args) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    if ((al_eq(tag, al_sym("imm-data")) || al_eq(tag, al_sym("imm-sym"))) &&
      al_truthy(xa_be_x64_fpx_feature(xa_air_v_op_arg1(a)))) {
      throw std::runtime_error(al_str("x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load"));
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_be_x64_fpx_check_symbols(xa_append_fast(xa_air_v_op_arg2(a), al_tail(args)));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_be_x64_fpx_check_symbols(al_cons(xa_air_v_op_arg2(a), al_tail(args)));
    } else {
      return xa_be_x64_fpx_check_symbols(al_tail(args));
    }
  }
}

/// Fold every checked read to the existing cached RIP-load selector and discard its address definitions.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_fold_inst(auto ins, auto addrs, auto casts) {
  const auto op = xa_air_inst_op(ins);
  const auto a = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto dn = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
  const auto addr = al_and(dn, [&]() -> AlVal { return xa_sb_get_val(dn, addrs); });
  const auto cast = al_and(dn, [&]() -> AlVal { return xa_sb_get_val(dn, casts); });
  const auto base = xa_be_x64_fpx_var(al_nth(int64_t{1}, a));
  const auto load = al_and(
    al_equal(op, "l.load"),
    [&]() -> AlVal {
      return al_and(
        base,
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{0}, a), sexp(al_sym("imm-type"), "i64")),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(a) == int64_t{3}),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{2}, a), sexp(al_sym("imm-i"), int64_t{0})),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(al_tail(ds)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_v_dst_type(al_head(ds)), "i64"),
                            [&]() -> AlVal {
                              return xa_sb_get_val(base, casts);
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
  [[maybe_unused]] const auto _sym = al_if(al_truthy(addr), [&]() { return true; }, [&]() { return xa_be_x64_fpx_check_symbols(a); });
  [[maybe_unused]] const auto _use = [&]() -> AlVal {
    if (al_truthy(addrs)) {
      return xa_be_x64_fpx_check_uses(
        xa_air_v_inst_vars(ins),
        [&]() -> AlVal {
          if (al_truthy(cast)) {
            return xa_be_x64_fpx_var(al_head(a));
          } else if (al_truthy(load)) {
            return base;
          } else {
            return nullptr;
          }
        }(),
        addrs,
        casts
      );
    } else {
      return true;
    }
  }();
  if (al_truthy(addr) || al_truthy(cast)) {
    return nullptr;
  } else if (al_truthy(load)) {
    return xa_air_mk_inst(
      ds,
      "l.cpu.has",
      al_list(al_list(al_sym("imm-sym"), load)),
      nullptr,
      xa_air_inst_src(ins),
      nullptr
    );
  } else {
    return ins;
  }
}

/// Rewrite one instruction vector without retaining dead flag address vregs.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_fold_insts(auto is, auto i, auto addrs, auto casts, auto rev, auto changed) {
  if (i >= xa_air_v_ninsts(is)) {
    if (al_truthy(changed)) {
      return xa_air_list_to_vec(al_reverse(rev));
    } else {
      return is;
    }
  } else {
    const auto old = xa_air_v_inst_at(is, i);
    const auto new_ = xa_be_x64_fpx_fold_inst(old, addrs, casts);
    return xa_be_x64_fpx_fold_insts(
      is,
      al_fx_add(i, int64_t{1}),
      addrs,
      casts,
      al_if((al_truthy(addrs) && al_truthy(new_)), [&]() { return al_cons(new_, rev); }, [&]() { return rev; }),
      al_or(changed, [&]() -> AlVal { return (!(al_eq(old, new_))); })
    );
  }
}

/// Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_fold_blocks(auto bs, auto b, auto addrs, auto casts, auto rev, auto changed) {
  if (b >= xa_air_v_nblks(bs)) {
    if (al_truthy(changed)) {
      return xa_air_list_to_vec(al_reverse(rev));
    } else {
      return nullptr;
    }
  } else {
    const auto blk = xa_air_v_blk_at(bs, b);
    const auto tm = xa_air_blk_term(blk);
    const auto is = xa_air_blk_insts(blk);
    [[maybe_unused]] const auto _sym = xa_be_x64_fpx_check_symbols(xa_air_term_args(tm));
    [[maybe_unused]] const auto _use = al_if(al_truthy(addrs), [&]() { return xa_be_x64_fpx_check_uses(xa_air_v_term_vars(tm), nullptr, addrs, casts); }, [&]() { return true; });
    const auto out = xa_be_x64_fpx_fold_insts(is, int64_t{0}, addrs, casts, nullptr, nullptr);
    const auto same = al_eq(is, out);
    return xa_be_x64_fpx_fold_blocks(
      bs,
      al_fx_add(b, int64_t{1}),
      addrs,
      casts,
      [&]() -> AlVal {
        if (al_truthy(addrs)) {
          return al_cons([&]() -> AlVal {
            if (al_truthy(same)) {
              return blk;
            } else {
              return xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                out,
                tm,
                xa_air_blk_attrs(blk)
              );
            }
          }(), rev);
        } else {
          return nullptr;
        }
      }(),
      al_or(changed, [&]() -> AlVal { return (!al_truthy(same)); })
    );
  }
}

/// Share the same canonical interpretation of cached feature reads between analysis and code generation.
[[nodiscard]] AlVal xa_be_x64_fpx_fold(auto fn) {
  const auto bs = xa_air_fn_blocks(fn);
  const auto a = xa_be_x64_fpx_chain_walk(bs, int64_t{0}, int64_t{0}, int64_t{0}, nullptr, nullptr);
  const auto c = al_if(al_truthy(a), [&]() { return xa_be_x64_fpx_chain_walk(bs, int64_t{0}, int64_t{0}, int64_t{1}, a, nullptr); }, [&]() { return nullptr; });
  const auto out = xa_be_x64_fpx_fold_blocks(bs, int64_t{0}, a, c, nullptr, nullptr);
  if (al_truthy(out)) {
    return xa_air_opt_rebuild_fn(fn, out);
  } else {
    return fn;
  }
}

/// Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute.
[[nodiscard]] bool xa_be_x64_blks_has_lh_p(auto blks, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto attrs = xa_air_blk_attrs(xa_air_v_blk_at(blks, i));
    return al_and(
      al_is_pair(attrs),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(attrs, "loop-header");
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_x64_blks_has_lh_p(blks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking.
[[nodiscard]] AlVal xa_be_x64_fpx_width(auto ins) {
  if (!(al_equal(xa_air_inst_op(ins), "v.fma"))) {
    return int64_t{0};
  } else {
    const auto ty = xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)));
    if (al_truthy(xa_air_v_vec_type_p(ty)) &&
      al_truthy(xa_air_v_float_type_p(al_nth(int64_t{1}, ty)))) {
      return al_fx_mul((al_equal(al_str(al_nth(int64_t{1}, ty)), "f32") ? int64_t{4} : int64_t{8}), al_nth(int64_t{2}, ty));
    } else {
      return int64_t{0};
    }
  }
}

/// Identify native operations that require a backend-generated dispatch diamond.
[[nodiscard]] AlVal xa_be_x64_fpx_marker(auto op, auto width) {
  if (al_equal(op, "l.fma") || al_equal(op, "l.fmsub") || (width == int64_t{16})) {
    return "fma3";
  } else if (al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow")) {
    return "f16c";
  } else if (al_equal(op, "l.ffloor") || al_equal(op, "l.fceil") || al_equal(op, "l.ftrunc")) {
    return "sse41";
  } else {
    return nullptr;
  }
}

/// Allocate a name guaranteed not to collide with original SSA or block names.
[[nodiscard]] AlVal xa_be_x64_fpx_fresh(auto prefix, auto n, auto fn) {
  const auto s = al_cat(prefix, al_str(n));
  if (al_truthy(xa_sb_get_val(s, xa_air_fn_valtbl(fn))) ||
    al_truthy(xa_sb_get_val(s, xa_air_fn_blkidx(fn)))) {
    return xa_be_x64_fpx_fresh(prefix, al_fx_add(n, int64_t{1}), fn);
  } else {
    return al_cons(s, al_fx_add(n, int64_t{1}));
  }
}

/// Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
/// The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
[[nodiscard]] AlVal xa_be_x64_fpx_scratch(auto ins, auto ds, auto ptr, auto raw, auto ret, auto nm) {
  const auto op = xa_air_inst_op(ins);
  const auto args = xa_air_inst_args(ins);
  const auto w = al_equal(op, "v.f16.widen");
  const auto f = al_equal(op, "v.fma");
  const auto size = [&]() -> AlVal {
    if (al_truthy(w)) {
      return int64_t{16};
    } else if (al_truthy(f)) {
      return int64_t{48};
    } else {
      return int64_t{32};
    }
  }();
  const auto ty = xa_air_v_dst_type(al_head(ds));
  const auto stype = [&]() -> AlVal {
    if (al_truthy(f)) {
      return ty;
    } else if (al_truthy(w)) {
      return sexp(al_sym("vec"), "i16", int64_t{8});
    } else {
      return sexp(al_sym("vec"), "f32", int64_t{4});
    }
  }();
  const auto p = al_list(al_sym("var"), ptr);
  const auto r = al_list(al_sym("var"), raw);
  const auto mt = al_list(al_sym("imm-type"), stype);
  return al_append(al_append(al_append(al_list(
    xa_air_mk_inst(
      al_list(al_list(ptr, "ptr")),
      "l.alloca",
      al_list(al_list(al_sym("imm-i"), size)),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      nullptr,
      "v.store",
      al_list(mt, p, sexp(al_sym("imm-i"), int64_t{0}), al_head(args)),
      nullptr,
      nullptr,
      nullptr
    )
  ), [&]() -> AlVal {
    if (al_truthy(w)) {
      return nullptr;
    } else {
      return al_list(
        xa_air_mk_inst(
          nullptr,
          "v.store",
          al_list(mt, p, sexp(al_sym("imm-i"), int64_t{16}), al_nth(int64_t{1}, args)),
          nullptr,
          nullptr,
          nullptr
        )
      );
    }
  }()), [&]() -> AlVal {
    if (al_truthy(f)) {
      return al_list(
        xa_air_mk_inst(
          nullptr,
          "v.store",
          al_list(mt, p, sexp(al_sym("imm-i"), int64_t{32}), al_nth(int64_t{2}, args)),
          nullptr,
          nullptr,
          nullptr
        )
      );
    } else {
      return nullptr;
    }
  }()), al_list(
    xa_air_mk_inst(
      al_list(al_list(raw, "i64")),
      "l.ptr.to.i64",
      al_list(p),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list(al_head(ret), "i64")),
      "call.rt",
      al_cons(al_list(al_sym("imm-sym"), nm), al_if(al_truthy(w), [&]() { return al_list(r, al_nth(int64_t{1}, args)); }, [&]() { return al_list(r); })),
      nullptr,
      xa_air_inst_src(ins),
      sexp(sexp("nogc", true))
    ),
    xa_air_mk_inst(
      al_list(al_list(al_tail(ret), "ptr")),
      "l.i64.to.ptr",
      al_list(al_list(al_sym("var"), al_head(ret))),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      ds,
      "v.load",
      al_list(
        al_list(al_sym("imm-type"), ty),
        al_list(al_sym("var"), al_tail(ret)),
        sexp(al_sym("imm-i"), int64_t{0})
      ),
      nullptr,
      nullptr,
      nullptr
    )
  ));
}

/// Exact software helpers neither allocate nor use the moving heap.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_soft_nogc_p(auto nm) {
  return (al_equal(nm, "rt_fma_soft_f64") ||
    al_equal(nm, "rt_fma_soft_f32") ||
    al_equal(nm, "rt_fmsub_soft_f64") ||
    al_equal(nm, "rt_fmsub_soft_f32") ||
    al_equal(nm, "rt_fma_soft_v2f64") ||
    al_equal(nm, "rt_fma_soft_v4f32") ||
    al_equal(nm, "rt_f16_to_f32") ||
    al_equal(nm, "rt_f32_to_f16") ||
    al_equal(nm, "rt_f16_widen_v") ||
    al_equal(nm, "rt_f16_narrow_v") ||
    al_equal(nm, "rt_soft_f64_floor") ||
    al_equal(nm, "rt_soft_f64_ceil") ||
    al_equal(nm, "rt_soft_f64_trunc") ||
    al_equal(nm, "rt_soft_f64_round"));
}

/// Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
/// consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
/// redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
[[nodiscard]] AlVal xa_be_x64_peep_145_skip(auto w, auto d, auto s, auto r1, auto acc, auto ref_m) {
  if ((!(d == s)) || al_is_null(r1)) {
    return nullptr;
  } else {
    const auto nx = al_head(r1);
    const auto nop = al_head(nx);
    const auto prev = al_if(al_is_pair(acc), [&]() { return al_head(acc); }, [&]() { return nullptr; });
    const auto pop = al_if(al_is_pair(prev), [&]() { return al_head(prev); }, [&]() { return int64_t{-1}; });
    if ((w == int64_t{32}) &&
      (nop == int64_t{56}) &&
      (al_nth(int64_t{1}, nx) == d) &&
      (al_nth(int64_t{2}, nx) == d) &&
      ((pop == int64_t{138}) ||
        (pop == int64_t{135}) ||
        (pop == int64_t{42}) ||
        (pop == int64_t{247})) &&
      (al_nth(int64_t{1}, prev) == d)) {
      return al_sym("drop2");
    } else if ((w == int64_t{16}) &&
      (nop == int64_t{31}) &&
      (al_nth(int64_t{1}, nx) == d) &&
      (al_nth(int64_t{2}, nx) == int64_t{65535}) &&
      (pop == int64_t{35}) &&
      (al_nth(int64_t{1}, prev) == d) &&
      (al_nth(int64_t{2}, prev) == int64_t{16}) &&
      al_is_pair(al_tail(acc)) &&
      al_equal(al_head(al_tail(acc)), al_list(int64_t{138}, d)) &&
      al_truthy(xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{16}))) {
      return al_sym("drop2");
    } else if (((w == int64_t{8}) &&
        (nop == int64_t{31}) &&
        (al_nth(int64_t{1}, nx) == d) &&
        (al_nth(int64_t{2}, nx) == int64_t{255})) ||
      ((w == int64_t{16}) &&
        (nop == int64_t{31}) &&
        (al_nth(int64_t{1}, nx) == d) &&
        (al_nth(int64_t{2}, nx) == int64_t{65535})) ||
      ((w == int64_t{32}) && (nop == int64_t{138}) && (al_nth(int64_t{1}, nx) == d)) ||
      ((w == int64_t{32}) &&
        (nop == int64_t{56}) &&
        (al_nth(int64_t{1}, nx) == d) &&
        (al_nth(int64_t{2}, nx) == d)) ||
      ((w == int64_t{32}) &&
        ((nop == int64_t{43}) || (nop == int64_t{248})) &&
        (al_nth(int64_t{3}, nx) == d) &&
        (!(al_nth(int64_t{1}, nx) == d)) &&
        (!(al_nth(int64_t{2}, nx) == d)) &&
        al_truthy(xa_be_x64_peep_dead_after_p(d, al_tail(r1), int64_t{4})))) {
      return al_sym("drop1");
    } else {
      return nullptr;
    }
  }
}

/// Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
/// or nil when both operands and destination are memory slots (falling back to regular lowering).
// local
[[nodiscard]] AlVal xa_be_x64_emit_adc_pair(auto h2_xloc, auto hi_xloc, auto phi_xloc, auto st) {
  const auto dg = xa_be_x64_op_gpr_id(h2_xloc);
  const auto hg = xa_be_x64_op_gpr_id(hi_xloc);
  const auto pg = xa_be_x64_op_gpr_id(phi_xloc);
  if ((dg >= int64_t{0}) && (dg == hg) && (pg >= int64_t{0})) {
    return xa_be_x64_emit(al_list(int64_t{29}, dg, pg), st);
  } else if ((dg >= int64_t{0}) && (dg == hg)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(phi_xloc, int64_t{11}, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{29}, dg, int64_t{11}), _x_th_2);
  } else if ((dg >= int64_t{0}) && (dg == pg) && (hg >= int64_t{0})) {
    return xa_be_x64_emit(al_list(int64_t{29}, dg, hg), st);
  } else if ((dg >= int64_t{0}) && (dg == pg)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(hi_xloc, int64_t{11}, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{29}, dg, int64_t{11}), _x_th_2);
  } else if ((dg >= int64_t{0}) && (pg >= int64_t{0})) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(hi_xloc, dg, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{29}, dg, pg), _x_th_2);
  } else if (dg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(hi_xloc, dg, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_gpr(phi_xloc, int64_t{11}, _x_th_2);
    return xa_be_x64_emit(al_list(int64_t{29}, dg, int64_t{11}), _x_th_3);
  } else if (pg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(hi_xloc, int64_t{11}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{29}, int64_t{11}, pg), _x_th_2);
    return xa_be_x64_store_gpr(h2_xloc, int64_t{11}, _x_th_3);
  } else if (hg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_gpr(phi_xloc, int64_t{11}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{29}, int64_t{11}, hg), _x_th_2);
    return xa_be_x64_store_gpr(h2_xloc, int64_t{11}, _x_th_3);
  } else {
    return nullptr;
  }
}

/// True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS).
// local
[[nodiscard]] AlVal xa_be_x64_addc_xloc_ok_p(auto xloc) {
  return al_and(
    al_is_pair(xloc),
    [&]() -> AlVal {
      return al_or(
        al_eq(al_head(xloc), al_sym("gpr")),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(xloc), al_sym("mem")),
            [&]() -> AlVal {
              return xa_be_x64_i32_fits(al_tail(xloc));
            }
          );
        }
      );
    }
  );
}

/// Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
/// into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
[[nodiscard]] AlVal xa_be_x64_try_addc_adc(auto insts, auto i, auto n, auto ctx, auto st) {
  if (al_fx_add(i, int64_t{3}) >= n) {
    return nullptr;
  } else {
    const auto ins0 = xa_air_v_inst_at(insts, i);
    const auto ins1 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1}));
    const auto ins2 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{2}));
    const auto ins3 = xa_air_v_inst_at(insts, al_fx_add(i, int64_t{3}));
    if (!(al_equal(al_str(xa_air_inst_op(ins0)), "l.add.c") &&
      al_equal(al_str(xa_air_inst_op(ins1)), "l.zext") &&
      al_equal(al_str(xa_air_inst_op(ins2)), "l.add") &&
      al_equal(al_str(xa_air_inst_op(ins3)), "l.add"))) {
      return nullptr;
    } else {
      const auto d0s = xa_air_inst_dsts(ins0);
      const auto d1s = xa_air_inst_dsts(ins1);
      const auto d2s = xa_air_inst_dsts(ins2);
      const auto d3s = xa_air_inst_dsts(ins3);
      const auto a0s = xa_air_inst_args(ins0);
      const auto a1s = xa_air_inst_args(ins1);
      const auto a2s = xa_air_inst_args(ins2);
      const auto a3s = xa_air_inst_args(ins3);
      if (!(al_is_pair(d0s) &&
        al_is_pair(al_tail(d0s)) &&
        al_is_null(al_tail(al_tail(d0s))) &&
        al_is_pair(d1s) &&
        al_is_null(al_tail(d1s)) &&
        al_is_pair(d2s) &&
        al_is_null(al_tail(d2s)) &&
        al_is_pair(d3s) &&
        al_is_null(al_tail(d3s)) &&
        al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, d0s))), "i64") &&
        al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, d1s))), "i64") &&
        al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, d2s))), "i64") &&
        al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, d3s))), "i64") &&
        (xa_list_len(a0s) == int64_t{2}) &&
        (xa_list_len(a1s) == int64_t{2}) &&
        (xa_list_len(a2s) == int64_t{2}) &&
        (xa_list_len(a3s) == int64_t{2}))) {
        return nullptr;
      } else {
        const auto sn = xa_air_v_dst_name(al_nth(int64_t{0}, d0s));
        const auto cfn = xa_air_v_dst_name(al_nth(int64_t{1}, d0s));
        const auto czn = xa_air_v_dst_name(al_nth(int64_t{0}, d1s));
        const auto h1n = xa_air_v_dst_name(al_nth(int64_t{0}, d2s));
        const auto h2n = xa_air_v_dst_name(al_nth(int64_t{0}, d3s));
        const auto uc = al_at_c<8>(ctx);
        const auto hi = al_nth(int64_t{0}, a2s);
        const auto phi = al_nth(int64_t{1}, a2s);
        const auto u30 = al_nth(int64_t{0}, a3s);
        const auto u31 = al_nth(int64_t{1}, a3s);
        if (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1s)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1s)), cfn) &&
          (xa_be_x64_use_cnt(uc, cfn) == int64_t{1}) &&
          (xa_be_x64_use_cnt(uc, h1n) == int64_t{1}) &&
          (xa_be_x64_use_cnt(uc, czn) == int64_t{1}) &&
          al_eq(xa_air_v_op_tag(hi), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(phi), al_sym("var")) &&
          (!(al_equal(xa_air_v_op_arg1(hi), sn))) &&
          (!(al_equal(xa_air_v_op_arg1(phi), sn))) &&
          (!(al_equal(xa_air_v_op_arg1(hi), czn))) &&
          (!(al_equal(xa_air_v_op_arg1(phi), czn))) &&
          ((al_eq(xa_air_v_op_tag(u30), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(u30), h1n) &&
              al_eq(xa_air_v_op_tag(u31), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(u31), czn)) ||
            (al_eq(xa_air_v_op_tag(u30), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(u30), czn) &&
              al_eq(xa_air_v_op_tag(u31), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(u31), h1n))))) {
          return nullptr;
        } else {
          const auto data_map = al_at_c<1>(ctx);
          const auto loc_map = al_at_c<2>(ctx);
          const auto vmap = al_at_c<3>(ctx);
          const auto fr = al_at_c<4>(ctx);
          const auto s_xloc = xa_be_x64_vreg_loc(sn, loc_map, vmap, fr);
          const auto hi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(hi), loc_map, vmap, fr);
          const auto phi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(phi), loc_map, vmap, fr);
          const auto h2_xloc = xa_be_x64_vreg_loc(h2n, loc_map, vmap, fr);
          const auto dg = xa_be_x64_op_gpr_id(s_xloc);
          const auto hg = xa_be_x64_op_gpr_id(hi_xloc);
          const auto pg = xa_be_x64_op_gpr_id(phi_xloc);
          const auto dg2 = xa_be_x64_op_gpr_id(h2_xloc);
          if ((!al_truthy(xa_be_x64_addc_xloc_ok_p(s_xloc))) ||
            (!al_truthy(xa_be_x64_addc_xloc_ok_p(hi_xloc))) ||
            (!al_truthy(xa_be_x64_addc_xloc_ok_p(phi_xloc))) ||
            (!al_truthy(xa_be_x64_addc_xloc_ok_p(h2_xloc))) ||
            al_equal(s_xloc, hi_xloc) ||
            al_equal(s_xloc, phi_xloc) ||
            ((dg2 < int64_t{0}) && (hg < int64_t{0}) && (pg < int64_t{0}))) {
            return nullptr;
          } else {
            const auto op_a0 = al_nth(int64_t{0}, a0s);
            const auto op_b0 = al_nth(int64_t{1}, a0s);
            const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a0), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a0), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto bg = al_if(al_eq(xa_air_v_op_tag(op_b0), al_sym("var")), [&]() { return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b0), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
            const auto sw = ((dg >= int64_t{0}) && (bg == dg) && (!(ag == dg)));
            const auto st1 = xa_be_x64_emit_alu_ovf_core(
              int64_t{23},
              "b",
              s_xloc,
              nullptr,
              nullptr,
              al_if(al_truthy(sw), [&]() { return op_b0; }, [&]() { return op_a0; }),
              al_if(al_truthy(sw), [&]() { return op_a0; }, [&]() { return op_b0; }),
              loc_map,
              vmap,
              fr,
              data_map,
              st
            );
            return xa_be_x64_emit_adc_pair(h2_xloc, hi_xloc, phi_xloc, st1);
          }
        }
      }
    }
  }
}

/// Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels.
// local
[[nodiscard]] AlVal xa_be_x64_peep_dead_rr_p(auto d, auto xs, auto ref_m, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      if ((!al_is_null(ref_m)) && (!(al_has(al_head(ref_m), al_nth(int64_t{1}, ins))))) {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, fuel);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, fuel);
    } else if (op == int64_t{21}) {
      return xa_be_x64_peep_dead_at_ret_p(d);
    } else if (op == int64_t{4}) {
      if (al_head(al_tail(ins)) == d) {
        return true;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if (((op == int64_t{27}) || (op == int64_t{163})) &&
      (al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) {
      if (al_head(al_tail(ins)) == d) {
        return true;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{14}) ||
      (op == int64_t{38}) ||
      (op == int64_t{135}) ||
      (op == int64_t{143}) ||
      (op == int64_t{245}) ||
      (op == int64_t{261})) {
      if ((al_head(al_tail(ins)) == d) && (!(al_nth(int64_t{2}, ins) == d))) {
        return true;
      } else if (al_nth(int64_t{2}, ins) == d) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{40}) ||
      (op == int64_t{42}) ||
      (op == int64_t{44}) ||
      (op == int64_t{148}) ||
      (op == int64_t{187}) ||
      (op == int64_t{246}) ||
      (op == int64_t{247})) {
      if ((al_head(al_tail(ins)) == d) &&
        (!(al_nth(int64_t{2}, ins) == d)) &&
        (!(al_nth(int64_t{3}, ins) == d))) {
        return true;
      } else if ((al_nth(int64_t{2}, ins) == d) || (al_nth(int64_t{3}, ins) == d)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{22}) ||
      (op == int64_t{23}) ||
      (op == int64_t{24}) ||
      (op == int64_t{25}) ||
      (op == int64_t{26}) ||
      (op == int64_t{27}) ||
      (op == int64_t{28}) ||
      (op == int64_t{29}) ||
      (op == int64_t{30}) ||
      (op == int64_t{37}) ||
      (op == int64_t{263})) {
      if ((al_head(al_tail(ins)) == d) || (al_nth(int64_t{2}, ins) == d)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{10}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{13}) ||
      (op == int64_t{31}) ||
      (op == int64_t{32}) ||
      (op == int64_t{33}) ||
      (op == int64_t{34}) ||
      (op == int64_t{35}) ||
      (op == int64_t{36})) {
      if ((al_head(al_tail(ins)) == d) || (!(al_is_int(al_nth(int64_t{2}, ins))))) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else if ((op == int64_t{39}) || (op == int64_t{136}) || (op == int64_t{144}) || (op == int64_t{3})) {
      if ((al_head(al_tail(ins)) == d) || (al_nth(int64_t{3}, ins) == d)) {
        return nullptr;
      } else {
        return xa_be_x64_peep_dead_rr_p(d, al_tail(xs), ref_m, al_fx_sub(fuel, int64_t{1}));
      }
    } else {
      return nullptr;
    }
  }
}

/// Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
/// (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
[[nodiscard]] AlVal xa_be_x64_peep_try_comm_swap(auto tmp, auto dst, auto r1, auto ref_m) {
  if ((tmp == int64_t{4}) ||
    (tmp == int64_t{5}) ||
    (dst == int64_t{4}) ||
    (dst == int64_t{5}) ||
    (tmp == dst) ||
    (!al_is_pair(r1)) ||
    (!al_is_pair(al_tail(r1)))) {
    return nullptr;
  } else {
    const auto i1 = al_head(r1);
    const auto i2 = al_head(al_tail(r1));
    if ((al_head(i1) == int64_t{1}) &&
      (al_head(al_tail(i1)) == dst) &&
      al_truthy([&]() -> AlVal {
        const auto src = al_nth(int64_t{2}, i1);
        return ((!(src == dst)) && (!(src == tmp)));
      }()) &&
      al_truthy([&]() -> AlVal {
        const auto op2 = al_head(i2);
        return ((op2 == int64_t{23}) ||
          (op2 == int64_t{25}) ||
          (op2 == int64_t{26}) ||
          (op2 == int64_t{27}) ||
          (op2 == int64_t{37}));
      }()) &&
      (al_head(al_tail(i2)) == dst) &&
      (al_nth(int64_t{2}, i2) == tmp) &&
      al_truthy(xa_be_x64_peep_dead_rr_p(tmp, al_tail(al_tail(r1)), ref_m, int64_t{12}))) {
      return al_list(al_head(i2), dst, al_nth(int64_t{2}, i1));
    } else {
      return nullptr;
    }
  }
}

/// True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_sf_zf_cc_p(auto cc) {
  return (al_equal(cc, "s") || al_equal(cc, "ns") || al_equal(cc, "e") || al_equal(cc, "ne"));
}

/// Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`).
// local
[[nodiscard]] AlVal xa_be_x64_pp_flags_dead_jmp_p(auto xs, auto lt_m, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{63}) || (op == int64_t{64})) {
      return true;
    } else if (op == int64_t{7}) {
      return xa_be_x64_pp_flags_dead_jmp_p(
        al_get(lt_m, al_head(al_tail(ins))),
        lt_m,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_truthy(xa_be_x64_pp_flags_dead_p(al_list(ins), int64_t{2}))) {
      return true;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{3}) ||
      (op == int64_t{4}) ||
      (op == int64_t{14}) ||
      (op == int64_t{38}) ||
      (op == int64_t{39}) ||
      (op == int64_t{51}) ||
      (op == int64_t{186}) ||
      (op == int64_t{191}) ||
      (op == int64_t{148})) {
      return xa_be_x64_pp_flags_dead_jmp_p(al_tail(xs), lt_m, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_add_jcc_loop(auto xs, auto lt_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{11}) ||
        (op == int64_t{12}) ||
        ((op == int64_t{14}) &&
          (al_head(al_tail(ins)) == al_nth(int64_t{2}, ins)) &&
          (!(al_nth(int64_t{3}, ins) == int64_t{0})) &&
          al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, ins))))) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_head(al_tail(ins));
        return al_and(
          (!(d == int64_t{4})),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{5})),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(r1),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(r1)),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto i1 = al_head(r1);
                          const auto i2 = al_head(al_tail(r1));
                          return al_and(
                            (al_head(i1) == int64_t{28}),
                            [&]() -> AlVal {
                              return al_and(
                                (al_head(al_tail(i1)) == d),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_nth(int64_t{2}, i1) == d),
                                    [&]() -> AlVal {
                                      return al_and(
                                        ((al_head(i2) == int64_t{5}) || (al_head(i2) == int64_t{6})),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_pp_sf_zf_cc_p(al_head(al_tail(i2))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_pp_flags_dead_jmp_p(al_tail(al_tail(r1)), lt_m, int64_t{16}),
                                                [&]() -> AlVal {
                                                  return xa_be_x64_pp_flags_dead_jmp_p(al_get(lt_m, al_nth(int64_t{2}, i2)), lt_m, int64_t{16});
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
                        }();
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto d = al_head(al_tail(ins));
      const auto nins = al_if((op == int64_t{14}), [&]() { return al_list(int64_t{11}, d, al_nth(int64_t{3}, ins)); }, [&]() { return ins; });
      return xa_be_x64_pp_add_jcc_loop(
        al_tail(al_tail(r1)),
        lt_m,
        al_cons(al_head(al_tail(r1)), al_cons(nins, acc))
      );
    } else {
      return xa_be_x64_pp_add_jcc_loop(r1, lt_m, al_cons(ins, acc));
    }
  }
}

/// Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`.
[[nodiscard]] AlVal xa_be_x64_pp_add_jcc_pass(auto ir) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    return xa_be_x64_pp_add_jcc_loop(ir, xa_be_x64_pp_lbl_tails(ir, AlMap{}), nullptr);
  }
}

