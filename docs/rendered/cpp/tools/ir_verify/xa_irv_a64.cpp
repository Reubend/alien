// [Alien pure view (cpp) | 136 fns, 0 structs | 4 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] std::string xav_a64_chk_inst_g2(std::vector<AlVal> ins, std::string fn_name, int64_t idx, auto op, int64_t n);
[[nodiscard]] bool xav_a64_local_lbl_p(auto lbl);
[[nodiscard]] int64_t xav_a64_skip_lbl_idx(std::vector<AlVal> imap, int64_t i, int64_t n);
[[nodiscard]] bool xav_a64_clo_lbl_p(auto lbl);
[[nodiscard]] int64_t xav_a64_env_entry_mark();
[[nodiscard]] int64_t xav_a64_code_addr_mark(auto lbl, XaiStrSet fn_entries, bool strict_p);
[[nodiscard]] bool xav_a64_fp_to_gpr_op_p(auto op);
[[nodiscard]] bool xav_a64_load_reads_sa_p(std::vector<AlVal> ins, std::vector<AlVal> st);
[[nodiscard]] bool xav_a64_env_wr_p(std::vector<AlVal> st, auto r);
[[nodiscard]] std::vector<AlVal> xav_a64_st_with_ubnd(std::vector<AlVal> st, int64_t r, int64_t u);
[[nodiscard]] std::vector<AlVal> xav_a64_top_store_clear(std::vector<AlVal> nst);
[[nodiscard]] bool xav_a64_top_store_p(std::vector<AlVal> ins, std::vector<AlVal> st);
[[nodiscard]] std::tuple<bool, std::string, int64_t> xav_a64_verify_fn_cfg(std::vector<AlVal> fent, XaiStrSet fn_entries, bool strict_p, auto cfg, auto lmod, std::vector<AlVal> ctx);

/// Return true when `x` is a fixnum integer (not a float or BigInt).
// local
[[nodiscard]] bool xav_a64_fx_p(auto x) {
  return al_truthy(fixnump(x));
}

/// Return true when `r` is a valid AArch64 register index in `0..31`.
// local
[[nodiscard]] bool xav_a64_reg31_p(auto r) {
  return (al_truthy(fixnump(r)) && (r >= int64_t{0}) && (r <= int64_t{31}));
}

/// Return true when `r` is a valid non-SP/XZR GPR index in `0..30`.
// local
[[nodiscard]] bool xav_a64_gpr30_p(auto r) {
  return (al_truthy(fixnump(r)) && (r >= int64_t{0}) && (r <= int64_t{30}));
}

/// Return true when `cc` is a valid ARMv8 condition code string.
// local
[[nodiscard]] bool xav_a64_cc_p(auto cc) {
  return (al_is_str(cc) &&
    (al_equal(cc, "eq") ||
      al_equal(cc, "e") ||
      al_equal(cc, "ne") ||
      al_equal(cc, "cs") ||
      al_equal(cc, "hs") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "cc") ||
      al_equal(cc, "lo") ||
      al_equal(cc, "b") ||
      al_equal(cc, "mi") ||
      al_equal(cc, "s") ||
      al_equal(cc, "pl") ||
      al_equal(cc, "ns") ||
      al_equal(cc, "vs") ||
      al_equal(cc, "o") ||
      al_equal(cc, "vc") ||
      al_equal(cc, "no") ||
      al_equal(cc, "hi") ||
      al_equal(cc, "a") ||
      al_equal(cc, "ls") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "lt") ||
      al_equal(cc, "l") ||
      al_equal(cc, "gt") ||
      al_equal(cc, "g") ||
      al_equal(cc, "le") ||
      al_equal(cc, "al")));
}

/// Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic.
[[nodiscard]] bool xav_a64_priv_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc")) || al_equal(xar_case_k, al_sym("eret")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("msr")) || al_equal(xar_case_k, al_sym("mrs")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-zva")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("ic-iallu")) || al_equal(xar_case_k, al_sym("sys")) || al_equal(xar_case_k, al_sym("sysl")) || al_equal(xar_case_k, al_sym("at")) || al_equal(xar_case_k, al_sym("tlbi")) || al_equal(xar_case_k, al_sym("tlbi-aside1is")) || al_equal(xar_case_k, al_sym("tlbi-vae1is")) || al_equal(xar_case_k, al_sym("msr-daifset")) || al_equal(xar_case_k, al_sym("msr-daifclr")) || al_equal(xar_case_k, al_sym("paciasp")) || al_equal(xar_case_k, al_sym("autiasp")) || al_equal(xar_case_k, al_sym("pacibsp")) || al_equal(xar_case_k, al_sym("autibsp")) || al_equal(xar_case_k, al_sym("pacia")) || al_equal(xar_case_k, al_sym("autia")) || al_equal(xar_case_k, al_sym("pacib")) || al_equal(xar_case_k, al_sym("autib")) || al_equal(xar_case_k, al_sym("bti")) || al_equal(xar_case_k, al_sym("retaa")) || al_equal(xar_case_k, al_sym("retab")) || al_equal(xar_case_k, al_sym("braa")) || al_equal(xar_case_k, al_sym("brab")) || al_equal(xar_case_k, al_sym("blraa")) || al_equal(xar_case_k, al_sym("blrab")) || al_equal(xar_case_k, al_sym("xpaclri"))) {
    return true;
  } else {
    return false;
  }
}

/// Return true when `arr` is an encodable NEON arrangement for vector opcode `op`.
// local
[[nodiscard]] bool xav_a64_v_arr_p(auto op, auto arr) {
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

/// Return the element bit-width for a NEON arrangement symbol, or 0 if invalid.
// local
[[nodiscard]] int64_t xav_a64_v_ebits(auto arr) {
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

/// Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register.
// local
[[nodiscard]] bool xav_a64_v_lane_p(int64_t ebits, auto idx) {
  return (al_truthy(fixnump(idx)) &&
    (idx >= int64_t{0}) &&
    (idx <= [&]() -> AlVal {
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
    }()));
}

/// Return scaled byte alignment for a scaled AArch64 load/store mnemonic.
// local
[[nodiscard]] int64_t xav_a64_mem_scale(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("str-s"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    return int64_t{16};
  } else {
    return int64_t{1};
  }
}

/// Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory).
// local
[[nodiscard]] std::string xav_a64_chk_inst_g1(std::vector<AlVal> ins, std::string fn_name, int64_t idx, auto op) {
  const auto n = xav_list_len(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl"))) {
    const auto l = xav_i1(ins);
    if (!((n == int64_t{2}) && (!al_is_null(l)))) {
      return al_cat(fn_name, "@", al_str(idx), ": invalid lbl");
    } else if (al_truthy(fixnump(l))) {
      return "";
    } else if (!al_is_str(l)) {
      return al_cat(fn_name, "@", al_str(idx), ": invalid lbl");
    } else if (al_equal(l, fn_name) && ((idx == int64_t{0}) || (idx == int64_t{1}))) {
      return "";
    } else if (xav_a64_local_lbl_p(l) &&
      (!al_truthy(xav_amir_rt_reserved_lbl_p(l))) &&
      (!(al_truthy(xav_str_contains_p(l, "#"))))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden AArch64 label definition outside local code namespaces: ", l);
    }
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{65535}) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{3})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid movw operand");
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r"))) {
    if ((n == int64_t{3}) && xav_a64_reg31_p(xav_i1(ins)) && xav_a64_reg31_p(xav_i2(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid 2-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      (!(xav_i1(ins) == xav_i2(ins))) &&
      (!(xav_i1(ins) == xav_i3(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid stlxr operand");
    }
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid 3-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid shifted 3-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid shifted cmp/tst operand");
    }
  } else if (al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_reg31_p(xav_i4(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid 4-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{4095})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid imm12 operand");
    }
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12"))) {
    if ((n == int64_t{3}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{4095})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid cmp-i operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{31}) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{15}) &&
      xav_a64_cc_p(xav_i4(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid ccmp-i operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64"))) {
    const auto lim = (al_eq(op, al_sym("ror-i32")) ? int64_t{31} : int64_t{63});
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= lim)) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid rotate operand");
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
    if ((n == int64_t{5}) &&
      xav_a64_gpr30_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{63}) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid logical bitmask operand (rd=31 writes sp)");
    }
  } else if (al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{63}) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{0}) &&
      (xav_i4(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid bitfield operand");
    }
  } else if (al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{63}) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid tst-bm operand");
    }
  } else if (al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("fcsel-d"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_cc_p(xav_i4(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid csel operand");
    }
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    if ((n == int64_t{3}) && xav_a64_reg31_p(xav_i1(ins)) && xav_a64_cc_p(xav_i2(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid cset operand");
    }
  } else {
    return xav_a64_chk_inst_g2(ins, fn_name, idx, op, n);
  }
}

/// Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON).
// local
[[nodiscard]] std::string xav_a64_chk_inst_g2(std::vector<AlVal> ins, std::string fn_name, int64_t idx, auto op, int64_t n) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{-256}) &&
      (xav_i3(ins) <= int64_t{255})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid unscaled mem simm9 operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    const auto sc = xav_a64_mem_scale(op);
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= al_fx_mul(int64_t{4095}, sc)) &&
      (al_mod(xav_i3(ins), sc) == int64_t{0})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid scaled mem operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      ((xav_i4(ins) == int64_t{0}) || (xav_i4(ins) == int64_t{1}))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid reg-offset mem operand");
    }
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    if (!((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{-64}) &&
      (xav_i4(ins) <= int64_t{63}))) {
      return al_cat(fn_name, "@", al_str(idx), ": invalid stp-pre operand");
    } else if (!(xav_i3(ins) == int64_t{31})) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden stp-pre writeback on non-sp base x", al_str(xav_i3(ins)));
    } else {
      return "";
    }
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{-64}) &&
      (xav_i4(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid stp pair operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    if (!((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      (!(xav_i1(ins) == xav_i2(ins))) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{-64}) &&
      (xav_i4(ins) <= int64_t{63}))) {
      return al_cat(fn_name, "@", al_str(idx), ": invalid ldp-post operand");
    } else if (!(xav_i3(ins) == int64_t{31})) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden ldp-post writeback on non-sp base x", al_str(xav_i3(ins)));
    } else {
      return "";
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    if ((n == int64_t{5}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      (!(xav_i1(ins) == xav_i2(ins))) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{-64}) &&
      (xav_i4(ins) <= int64_t{63})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid ldp pair operand");
    }
  } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
    if ((n == int64_t{2}) && (!al_is_null(xav_i1(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": missing branch target");
    }
  } else if (al_equal(xar_case_k, al_sym("bcond"))) {
    if ((n == int64_t{3}) && xav_a64_cc_p(xav_i1(ins)) && (!al_is_null(xav_i2(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid bcond operand");
    }
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
    if ((n == int64_t{3}) && xav_a64_gpr30_p(xav_i1(ins)) && (!al_is_null(xav_i2(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid cbz/cbnz operand");
    }
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    if ((n == int64_t{4}) &&
      xav_a64_gpr30_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{63}) &&
      (!al_is_null(xav_i3(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid tbz/tbnz operand");
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
    if ((n == int64_t{3}) && xav_a64_reg31_p(xav_i1(ins)) && (!al_is_null(xav_i2(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid adr-lbl operand");
    }
  } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    if ((n == int64_t{4}) &&
      xav_a64_gpr30_p(xav_i1(ins)) &&
      (!al_is_null(xav_i2(ins))) &&
      xav_a64_fx_p(xav_i3(ins)) &&
      (xav_i3(ins) >= int64_t{0}) &&
      (xav_i3(ins) <= int64_t{7})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid adr-lbl-add operand");
    }
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    if ((n == int64_t{3}) && xav_a64_gpr30_p(xav_i1(ins)) && (!al_is_null(xav_i2(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid adr-ldr-x operand");
    }
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_gpr30_p(xav_i2(ins)) &&
      (!(xav_i1(ins) == xav_i2(ins))) &&
      (!al_is_null(xav_i3(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid adr-str-x operand");
    }
  } else if (al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("blr"))) {
    if ((n == int64_t{2}) && xav_a64_gpr30_p(xav_i1(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid indirect branch operand");
    }
  } else if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex"))) {
    if (n == int64_t{1}) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": unexpected operand on nullary op");
    }
  } else if (al_equal(xar_case_k, al_sym("align32"))) {
    if ((n == int64_t{1}) && (idx == int64_t{0})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": align32 is only allowed at function entry (index 0)");
    }
  } else if (al_equal(xar_case_k, al_sym("brk"))) {
    if ((n == int64_t{2}) && xav_a64_fx_p(xav_i1(ins)) && (xav_i1(ins) == int64_t{0})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid brk immediate");
    }
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    if ((n == int64_t{5}) &&
      xav_a64_v_arr_p(op, xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_reg31_p(xav_i4(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON 3-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-eor"))) {
    if (((n == int64_t{5}) &&
        xav_a64_v_arr_p(op, xav_i1(ins)) &&
        xav_a64_reg31_p(xav_i2(ins)) &&
        xav_a64_reg31_p(xav_i3(ins)) &&
        xav_a64_reg31_p(xav_i4(ins))) ||
      ((n == int64_t{4}) &&
        xav_a64_reg31_p(xav_i1(ins)) &&
        xav_a64_reg31_p(xav_i2(ins)) &&
        xav_a64_reg31_p(xav_i3(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON v-eor operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
    if ((n == int64_t{3}) && xav_a64_reg31_p(xav_i1(ins)) && xav_a64_reg31_p(xav_i2(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON 2-reg operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    if ((n == int64_t{4}) &&
      xav_a64_v_arr_p(op, xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON 2-reg-arr operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra"))) {
    if ((n == int64_t{5}) &&
      xav_a64_v_arr_p(op, xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_fx_p(xav_i4(ins)) &&
      (xav_i4(ins) >= int64_t{1}) &&
      (xav_i4(ins) <= xav_a64_v_ebits(xav_i1(ins)))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON shift operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    if ((n == int64_t{5}) &&
      xav_a64_v_arr_p(op, xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_reg31_p(xav_i3(ins)) &&
      xav_a64_v_lane_p(xav_a64_v_ebits(xav_i1(ins)), xav_i4(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON dup-elt operand");
    }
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
    if ((n == int64_t{4}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_reg31_p(xav_i2(ins)) &&
      xav_a64_v_lane_p(eb, xav_i3(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON lane operand");
    }
  } else if (al_equal(xar_case_k, al_sym("v-movi0"))) {
    if ((n == int64_t{2}) && xav_a64_reg31_p(xav_i1(ins))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid NEON movi0 operand");
    }
  } else if (al_equal(xar_case_k, al_sym("fmov-di"))) {
    if ((n == int64_t{3}) &&
      xav_a64_reg31_p(xav_i1(ins)) &&
      xav_a64_fx_p(xav_i2(ins)) &&
      (xav_i2(ins) >= int64_t{0}) &&
      (xav_i2(ins) <= int64_t{255})) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": invalid fmov immediate operand");
    }
  } else {
    return al_cat(fn_name, "@", al_str(idx), ": unknown or disallowed AArch64 opcode: ", al_str(op));
  }
}

/// Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality.
[[nodiscard]] std::string xav_a64_check_inst_op(auto ins, std::string fn_name, int64_t idx, bool prev_trap_bl, bool strict_p, bool allow_priv) {
  if (!al_is_pair(ins)) {
    return al_cat(fn_name, "@", al_str(idx), ": non-list AArch64 instruction");
  } else if (al_truthy(xav_a64_d4a_priv_op_p(al_head(ins)))) {
    return xav_a64_chk_d4a_op(ins, fn_name, idx, strict_p, allow_priv);
  } else if (xav_a64_priv_op_p(al_head(ins))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden privileged/system instruction: ", al_str(al_head(ins)));
  } else if (al_eq(al_head(ins), al_sym("brk")) && (!prev_trap_bl)) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden standalone brk instruction outside trap stub");
  } else {
    return xav_a64_chk_inst_g1(al_narrow<std::vector<AlVal>>(ins), fn_name, idx, al_head(ins));
  }
}

/// Return true when `lbl` names an intra-function local block or trampoline label.
[[nodiscard]] bool xav_a64_local_lbl_p(auto lbl) {
  if (al_truthy(fixnump(lbl))) {
    return true;
  } else if (!al_is_str(lbl)) {
    return false;
  } else if ((al_len(lbl) >= int64_t{2}) && al_string_eq_at(lbl, int64_t{0}, ".L")) {
    return true;
  } else if ((al_len(lbl) >= int64_t{5}) &&
    (al_string_eq_at(lbl, int64_t{0}, "xjta_") ||
      al_string_eq_at(lbl, int64_t{0}, "xjtd_") ||
      al_string_eq_at(lbl, int64_t{0}, "xjtb_"))) {
    return true;
  } else {
    return false;
  }
}

/// Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly.
// local
[[nodiscard]] bool xav_a64_data_lbl_p(auto lbl) {
  if (!al_is_str(lbl)) {
    return false;
  } else {
    return (al_truthy(xav_str_starts_with_p(lbl, "xjtbl_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xstr_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xraw_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xglb_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xbig_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xsym_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xquo_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xf64_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xclo_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xrt_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "rt_clo_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "rt_acr_clo_")));
  }
}

/// Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
/// `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
[[nodiscard]] bool xav_a64_trap_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (!(al_equal(lbl, "rt_err_i64_msg"))) &&
    (al_truthy(xav_trap_label_p(lbl)) ||
      al_truthy(xav_str_starts_with_p(lbl, "rt_err_")) ||
      al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_fx_ovf") ||
      al_equal(lbl, "rt_type_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_fatal_str") ||
      al_equal(lbl, "rt_bad_ret") ||
      al_equal(lbl, "rt_error") ||
      al_equal(lbl, "rt_b_error") ||
      al_equal(lbl, "rt_unwind_return")));
}

/// Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
/// callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
[[nodiscard]] std::string xav_a64_target_policy_err(auto tgt, XaiStrSet fn_entries, bool strict_p, std::string fn_name, int64_t idx) {
  if (!al_is_str(tgt)) {
    return al_cat(fn_name, "@", al_str(idx), ": invalid non-string external target: ", al_str(tgt));
  } else if (xav_a64_data_lbl_p(tgt)) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden transfer to data/closure label: ", tgt);
  } else if (al_truthy(xav_str_starts_with_p(tgt, "rt_"))) {
    if (xav_amir_vec_scratch_size(tgt) > int64_t{0}) {
      return al_cat(fn_name, "@", al_str(idx), ": x86-64-only scratch helper on AArch64: ", tgt);
    } else if (al_equal(tgt, "rt_x64_wr_slow")) {
      return al_cat(fn_name, "@", al_str(idx), ": x86-64-only helper on AArch64: ", tgt);
    } else if (!al_truthy(xav_amir_rt_callable_p(tgt))) {
      return al_cat(fn_name, "@", al_str(idx), ": non-user-callable runtime routine: ", tgt);
    } else if (strict_p && (!al_truthy(xav_amir_rt_strict_unpriv_p(tgt)))) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt);
    } else {
      return "";
    }
  } else if (al_has(fn_entries, tgt)) {
    return "";
  } else if (strict_p) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt);
  } else if (!al_truthy(xav_env_ext_call_p(tgt))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit call/jump to non-exported label: ", tgt);
  } else {
    return "";
  }
}

/// Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
/// reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
/// address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
// local
[[nodiscard]] std::string xav_a64_adr_policy_err(auto lbl, XaiStrSet fn_entries, XaiStrSet local_lbls, bool strict_p, std::string fn_name, int64_t idx) {
  if (!al_is_str(lbl)) {
    if (al_truthy(fixnump(lbl)) && al_has(local_lbls, xav_lbl_key(lbl))) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": adr-lbl references undefined local label: ", al_str(lbl));
    }
  } else if (xav_a64_local_lbl_p(lbl)) {
    if (al_has(local_lbls, lbl)) {
      return "";
    } else {
      return al_cat(fn_name, "@", al_str(idx), ": adr-lbl references undefined local label: ", lbl);
    }
  } else if (al_truthy(xav_amir_rt_reserved_lbl_p(lbl)) || al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-lbl of runtime or trampoline label: ", lbl);
  } else if (al_truthy(xav_str_starts_with_p(lbl, "rt_")) &&
    (!xav_a64_clo_lbl_p(lbl)) &&
    ((!al_truthy(xav_amir_rt_callable_p(lbl))) ||
      (xav_amir_vec_scratch_size(lbl) > int64_t{0}) ||
      al_equal(lbl, "rt_x64_wr_slow"))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-lbl of runtime data or internal label: ", lbl);
  } else if (strict_p && (!al_truthy(xav_amir_clo_strict_unpriv_p(lbl)))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: ", lbl);
  } else if ((al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) || al_truthy(xav_amir_user_ns_p(lbl, "xfn:"))) &&
    (!(al_has(fn_entries, lbl)))) {
    if (strict_p) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit code address under --strict-unpriv: ", lbl);
    } else if (!al_truthy(xav_env_ext_call_p(lbl))) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden cross-unit adr-lbl of non-exported code label: ", lbl);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
/// a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
/// `rt_sa_main_tc`, which would escape TC provenance tracking).
// local
[[nodiscard]] std::string xav_a64_adr_ldr_policy_err(auto lbl, XaiStrSet fn_entries, std::string fn_name, int64_t idx) {
  if (!al_is_str(lbl)) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-ldr-x of local code label: ", al_str(lbl));
  } else if (xav_a64_local_lbl_p(lbl) ||
    al_has(fn_entries, lbl) ||
    al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) ||
    al_truthy(xav_amir_user_ns_p(lbl, "xfn:")) ||
    al_truthy(xav_amir_user_ns_p(lbl, "xjtbl_")) ||
    al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-ldr-x of code or jump-table label: ", lbl);
  } else if (al_truthy(xav_amir_rt_reserved_lbl_p(lbl)) ||
    (al_truthy(xav_str_starts_with_p(lbl, "rt_")) &&
      (!(al_truthy(xav_str_starts_with_p(lbl, "rt_val_")))))) {
    return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-ldr-x of runtime cell: ", lbl);
  } else {
    return "";
  }
}

/// True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
/// `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
// local
[[nodiscard]] bool xav_a64_value_cell_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_truthy(xav_str_starts_with_p(lbl, "xglb_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xsym_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xq_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "xbig_")) ||
      al_truthy(xav_str_starts_with_p(lbl, "rt_val_"))));
}

/// Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
/// writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
// local
[[nodiscard]] int64_t xav_a64_gpr_write_mask(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv"))) {
    const auto r1 = xav_i1(ins);
    if (al_truthy(fixnump(r1)) && (r1 >= int64_t{0}) && (r1 < int64_t{31})) {
      return xav_bit(r1);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
    return (int64_t{262143} | xav_bit(int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    const auto r1 = xav_i1(ins);
    const auto r2 = xav_i2(ins);
    return (al_if((r1 < int64_t{31}), [&]() { return xav_bit(r1); }, [&]() { return int64_t{0}; }) | al_if((r2 < int64_t{31}), [&]() { return xav_bit(r2); }, [&]() { return int64_t{0}; }));
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    const auto rb = xav_i3(ins);
    if (rb < int64_t{31}) {
      return xav_bit(rb);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    const auto r1 = xav_i1(ins);
    const auto r2 = xav_i2(ins);
    const auto rb = xav_i3(ins);
    return (al_if((r1 < int64_t{31}), [&]() { return xav_bit(r1); }, [&]() { return int64_t{0}; }) | (al_if((r2 < int64_t{31}), [&]() { return xav_bit(r2); }, [&]() { return int64_t{0}; }) | al_if((rb < int64_t{31}), [&]() { return xav_bit(rb); }, [&]() { return int64_t{0}; })));
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("tlbi-aside1is")) || al_equal(xar_case_k, al_sym("tlbi-vae1is")) || al_equal(xar_case_k, al_sym("msr-daifset")) || al_equal(xar_case_k, al_sym("msr-daifclr")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    return int64_t{262143};
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    const auto r2 = xav_i2(ins);
    if (r2 < int64_t{31}) {
      return xav_bit(r2);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    const auto rs = xav_i1(ins);
    if (rs < int64_t{31}) {
      return xav_bit(rs);
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    const auto rt = xav_i2(ins);
    if (rt < int64_t{31}) {
      return xav_bit(rt);
    } else {
      return int64_t{0};
    }
  } else {
    const auto r1 = xav_i1(ins);
    if (al_truthy(fixnump(r1)) && (r1 >= int64_t{0}) && (r1 < int64_t{31})) {
      return xav_bit(r1);
    } else {
      return int64_t{0};
    }
  }
}

/// Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR).
// local
[[nodiscard]] int64_t xav_a64_reg_bit(int64_t r, bool sp_p) {
  if ((r < int64_t{0}) || (r > int64_t{31})) {
    return int64_t{0};
  } else if (r == int64_t{31}) {
    if (sp_p) {
      return xav_bit(int64_t{31});
    } else {
      return int64_t{0};
    }
  } else {
    return xav_bit(r);
  }
}

/// Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
/// and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
// local
[[nodiscard]] int64_t xav_a64_gpr_val_read_mask(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("brk"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("sub-i"))) {
    return xav_a64_reg_bit(xav_i2(ins), true);
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r"))) {
    return xav_a64_reg_bit(xav_i2(ins), false);
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r"))) {
    return (xav_a64_reg_bit(xav_i2(ins), false) | xav_a64_reg_bit(xav_i3(ins), false));
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return (xav_a64_reg_bit(xav_i1(ins), false) | xav_a64_reg_bit(xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("tlbi-aside1is")) || al_equal(xar_case_k, al_sym("tlbi-vae1is"))) {
    return xav_a64_reg_bit(xav_i1(ins), false);
  } else if (al_equal(xar_case_k, al_sym("cmp-i"))) {
    return xav_a64_reg_bit(xav_i1(ins), true);
  } else if (al_equal(xar_case_k, al_sym("hvc")) || al_equal(xar_case_k, al_sym("smc"))) {
    return int64_t{15};
  } else if (al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("msr-daifset")) || al_equal(xar_case_k, al_sym("msr-daifclr")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xav_a64_reg_bit(xav_i1(ins), false);
  } else if (al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    return xav_a64_reg_bit(xav_i2(ins), true);
  } else if (al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext"))) {
    return (xav_a64_reg_bit(xav_i2(ins), true) | xav_a64_reg_bit(xav_i3(ins), false));
  } else if (al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12"))) {
    return xav_a64_reg_bit(xav_i1(ins), true);
  } else if (al_equal(xar_case_k, al_sym("cmp-sp"))) {
    return (xav_a64_reg_bit(xav_i1(ins), true) | xav_a64_reg_bit(xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm0"))) {
    return xav_a64_reg_bit(xav_i2(ins), false);
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return xav_a64_reg_bit(xav_i3(ins), false);
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg"))) {
    return (xav_a64_reg_bit(xav_i2(ins), false) | xav_a64_reg_bit(xav_i3(ins), false));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return (xav_a64_reg_bit(xav_i2(ins), false) | (xav_a64_reg_bit(xav_i3(ins), false) | xav_a64_reg_bit(xav_i4(ins), false)));
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return (xav_a64_reg_bit(xav_i1(ins), false) | xav_a64_reg_bit(xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return xav_a64_reg_bit(xav_i1(ins), false);
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    return (xav_a64_reg_bit(xav_i1(ins), false) | xav_a64_reg_bit(xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return xav_a64_reg_bit(xav_i2(ins), false);
  } else if (al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    return (xav_a64_reg_bit(xav_i1(ins), false) | xav_a64_reg_bit(xav_i2(ins), false));
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xav_a64_reg_bit(xav_i1(ins), false);
  } else {
    return int64_t{0};
  }
}

/// Construct a 32-slot AArch64 abstract state vector:
///   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
///   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
///   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
///   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
///   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
///      a spilled dead scratch register, xav-a64-dead-spill-p)
///   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
///   25:sa-m (GPRs holding or derived from a static label address)
///   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
///   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
///   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
///   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
///      hold it minus a positive immediate)
///   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
///      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
///      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
///   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
///   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
///   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
// local
[[nodiscard]] std::vector<AlVal> xav_a64_mk_st(int64_t sp_off, auto framed, auto fp_saved, int64_t fp_off, int64_t cs_dirty, XaiIntIntMap cs_saves, XaiIntIntMap ubnds, int64_t um, XaiIntIntMap hp_pre, int64_t hp_cand, int64_t hp_rem, int64_t clo_m, int64_t clofn_m, XaiIntIntMap consts, XaiIntIntMap tc_ptrs, XaiIntIntMap stk_ptrs, int64_t unk_m, int64_t ctop_m, int64_t ccand_m, int64_t crec_m, int64_t flags, int64_t x9_save_sp, int64_t elig_m, XaiIntIntMap eslots, XaiIntIntMap tcf, int64_t sa_m, auto hstk, int64_t ftop_m, int64_t fsa_m, int64_t fuel_m, int64_t env_w, int64_t hdlv, auto us, int64_t cd_m) {
  return std::vector<AlVal>{
    sp_off,
    framed,
    fp_saved,
    fp_off,
    cs_dirty,
    cs_saves,
    ubnds,
    um,
    hp_pre,
    hp_cand,
    hp_rem,
    clo_m,
    clofn_m,
    consts,
    tc_ptrs,
    stk_ptrs,
    unk_m,
    ctop_m,
    ccand_m,
    crec_m,
    flags,
    x9_save_sp,
    elig_m,
    eslots,
    tcf,
    sa_m,
    hstk,
    ftop_m,
    fsa_m,
    fuel_m,
    env_w,
    hdlv,
    us,
    cd_m,
  };
}

/// Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
/// parameter registers x0..x7 closure-eligible).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_entry_st() {
  return xav_a64_mk_st(
    int64_t{0},
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    AlMap{},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    AlMap{},
    al_put(AlMap{}, int64_t{28}, int64_t{0}),
    AlMap{},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{31744},
    int64_t{0},
    int64_t{255},
    AlMap{},
    AlMap{},
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    int64_t{0}
  );
}

/// True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
/// be left and a potential throw reaches one of its handlers.
// local
[[nodiscard]] bool xav_a64_hstk_live_p(auto h) {
  return (al_eq(h, al_sym("unk")) || (al_is_pair(h) && al_is_pair(al_tail(h))));
}

/// Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
/// any other pair is a mismatch (`unk`, which the caller rejects).
// local
[[nodiscard]] AlVal xav_a64_hstk_merge(auto a, auto b) {
  if (al_equal(a, b)) {
    return a;
  } else if ((!xav_a64_hstk_live_p(a)) && (!xav_a64_hstk_live_p(b))) {
    return al_list(al_sym("h"));
  } else {
    return al_sym("unk");
  }
}

/// Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides.
// local
[[nodiscard]] XaiIntIntMap xav_a64_map_eq_inter_loop(XaiIntList ks, XaiIntIntMap a, XaiIntIntMap b, XaiIntIntMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(b, k) && (al_get(a, k) == al_get(b, k))) {
      return xav_a64_map_eq_inter_loop(al_tail(ks), a, b, al_put(acc, k, al_get(a, k)));
    } else {
      return xav_a64_map_eq_inter_loop(al_tail(ks), a, b, acc);
    }
  }
}

/// Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
/// value: an unordered map-fold, so no sorted key list is built).
// local
[[nodiscard]] bool xav_a64_imap_eq_p(XaiIntIntMap a, XaiIntIntMap b) {
  if (al_eq(a, b)) {
    return true;
  } else if (!(al_len(a) == al_len(b))) {
    return false;
  } else if (al_len(a) == int64_t{0}) {
    return true;
  } else {
    return al_truthy(al_map_fold([=](bool acc, int64_t k, auto v) -> bool {
      return (acc && al_has(b, k) && (v == al_get(b, k)));
    }, true, a));
  }
}

/// Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs.
// local
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_a64_ubnd_merge_loop(XaiIntList ks, XaiIntIntMap u1, XaiIntIntMap u2, XaiIntIntMap acc, int64_t am) {
  if (al_is_null(ks)) {
    return std::make_tuple(acc, am);
  } else {
    const auto r = al_head(ks);
    if (al_has(u2, r)) {
      const auto v1 = al_get(u1, r);
      const auto v2 = al_get(u2, r);
      if ((!(v1 == v2)) && ((v1 >= int64_t{2147483648LL}) || (v2 >= int64_t{2147483648LL}))) {
        return xav_a64_ubnd_merge_loop(al_tail(ks), u1, u2, acc, am);
      } else {
        return xav_a64_ubnd_merge_loop(
          al_tail(ks),
          u1,
          u2,
          al_put(acc, r, al_if((v2 > v1), [&]() { return v2; }, [&]() { return v1; })),
          (am | xav_bit(r))
        );
      }
    } else {
      return xav_a64_ubnd_merge_loop(al_tail(ks), u1, u2, acc, am);
    }
  }
}

/// Delete every GPR in 31-bit mask `kill` from an `int -> int` map.
// local
[[nodiscard]] XaiIntIntMap xav_a64_del_mask_loop(XaiIntIntMap m, int64_t kill, int64_t r) {
  if ((kill == int64_t{0}) || (al_len(m) == int64_t{0})) {
    return m;
  } else if ((kill & int64_t{1}) == int64_t{0}) {
    return xav_a64_del_mask_loop(m, al_shr(kill, int64_t{1}), al_fx_add(r, int64_t{1}));
  } else {
    return xav_a64_del_mask_loop(al_del(m, r), al_shr(kill, int64_t{1}), al_fx_add(r, int64_t{1}));
  }
}

/// Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`.
// local
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_a64_ubnd_kill(XaiIntIntMap ubnds, int64_t um, int64_t kill) {
  const auto k = (um & kill);
  if (k == int64_t{0}) {
    return std::make_tuple(ubnds, um);
  } else {
    return std::make_tuple(xav_a64_del_mask_loop(ubnds, k, int64_t{0}), (um & (k ^ int64_t{2147483647})));
  }
}

/// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`).
// local
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_a64_ubnd_tighten(XaiIntIntMap ubnds, int64_t um, int64_t r, int64_t u) {
  if ((r < int64_t{0}) || (r >= int64_t{31}) || (u <= int64_t{0})) {
    return std::make_tuple(ubnds, um);
  } else {
    const auto bit = xav_bit(r);
    if (!((um & bit) == int64_t{0})) {
      if (u < al_get(ubnds, r)) {
        return std::make_tuple(al_put(ubnds, r, u), um);
      } else {
        return std::make_tuple(ubnds, um);
      }
    } else {
      return std::make_tuple(al_put(ubnds, r, u), (um | bit));
    }
  }
}

/// Exact structural equality of two AArch64 abstract states.
// local
[[nodiscard]] bool xav_a64_st_eq_p(std::vector<AlVal> a, std::vector<AlVal> b) {
  return (al_eq(a, b) ||
    ((al_at_c<0>(a) == al_at_c<0>(b)) &&
      al_eq(al_at_c<1>(a), al_at_c<1>(b)) &&
      al_eq(al_at_c<2>(a), al_at_c<2>(b)) &&
      (al_at_c<3>(a) == al_at_c<3>(b)) &&
      (al_at_c<4>(a) == al_at_c<4>(b)) &&
      (al_at_c<7>(a) == al_at_c<7>(b)) &&
      (al_at_c<9>(a) == al_at_c<9>(b)) &&
      (al_at_c<10>(a) == al_at_c<10>(b)) &&
      (al_at_c<11>(a) == al_at_c<11>(b)) &&
      (al_at_c<12>(a) == al_at_c<12>(b)) &&
      (al_at_c<16>(a) == al_at_c<16>(b)) &&
      (al_at_c<17>(a) == al_at_c<17>(b)) &&
      (al_at_c<18>(a) == al_at_c<18>(b)) &&
      (al_at_c<19>(a) == al_at_c<19>(b)) &&
      (al_at_c<20>(a) == al_at_c<20>(b)) &&
      (al_at_c<21>(a) == al_at_c<21>(b)) &&
      (al_at_c<22>(a) == al_at_c<22>(b)) &&
      (al_at_c<25>(a) == al_at_c<25>(b)) &&
      (al_eq(al_at_c<26>(a), al_at_c<26>(b)) || al_equal(al_at_c<26>(a), al_at_c<26>(b))) &&
      (al_at_c<27>(a) == al_at_c<27>(b)) &&
      (al_at_c<28>(a) == al_at_c<28>(b)) &&
      (al_at_c<29>(a) == al_at_c<29>(b)) &&
      (al_at_c<30>(a) == al_at_c<30>(b)) &&
      (al_at_c<31>(a) == al_at_c<31>(b)) &&
      (al_at_c<33>(a) == al_at_c<33>(b)) &&
      (al_eq(al_at_c<32>(a), al_at_c<32>(b)) || al_equal(al_at_c<32>(a), al_at_c<32>(b))) &&
      (al_eq(al_at_c<23>(a), al_at_c<23>(b)) || xav_a64_imap_eq_p(al_at_c<23>(a), al_at_c<23>(b))) &&
      (al_eq(al_at_c<24>(a), al_at_c<24>(b)) || xav_a64_imap_eq_p(al_at_c<24>(a), al_at_c<24>(b))) &&
      (al_eq(al_at_c<5>(a), al_at_c<5>(b)) || xav_a64_imap_eq_p(al_at_c<5>(a), al_at_c<5>(b))) &&
      (al_eq(al_at_c<6>(a), al_at_c<6>(b)) || xav_a64_imap_eq_p(al_at_c<6>(a), al_at_c<6>(b))) &&
      (al_eq(al_at_c<8>(a), al_at_c<8>(b)) || xav_a64_imap_eq_p(al_at_c<8>(a), al_at_c<8>(b))) &&
      (al_eq(al_at_c<13>(a), al_at_c<13>(b)) || xav_a64_imap_eq_p(al_at_c<13>(a), al_at_c<13>(b))) &&
      (al_eq(al_at_c<14>(a), al_at_c<14>(b)) || xav_a64_imap_eq_p(al_at_c<14>(a), al_at_c<14>(b))) &&
      (al_eq(al_at_c<15>(a), al_at_c<15>(b)) || xav_a64_imap_eq_p(al_at_c<15>(a), al_at_c<15>(b)))));
}

/// Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge.
// local
[[nodiscard]] int64_t xav_a64_ptr_only_b_loop(XaiIntList ks, XaiIntIntMap other, int64_t unk) {
  if (al_is_null(ks)) {
    return unk;
  } else {
    const auto k = al_head(ks);
    return xav_a64_ptr_only_b_loop(
      al_tail(ks),
      other,
      al_if(al_has(other, k), [&]() { return unk; }, [&]() { return (unk | xav_bit(k)); })
    );
  }
}

/// Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
/// disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
// local
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_a64_ptr_merge_a(XaiIntList ks, XaiIntIntMap a, XaiIntIntMap b, int64_t crec_keep, XaiIntIntMap acc, int64_t unk) {
  if (al_is_null(ks)) {
    return std::make_tuple(acc, unk);
  } else {
    const auto k = al_head(ks);
    if (al_has(b, k) && (al_get(a, k) == al_get(b, k))) {
      return xav_a64_ptr_merge_a(al_tail(ks), a, b, crec_keep, al_put(acc, k, al_get(a, k)), unk);
    } else if (!((crec_keep & xav_bit(k)) == int64_t{0})) {
      return xav_a64_ptr_merge_a(al_tail(ks), a, b, crec_keep, acc, unk);
    } else {
      return xav_a64_ptr_merge_a(al_tail(ks), a, b, crec_keep, acc, (unk | xav_bit(k)));
    }
  }
}

/// Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`.
// local
[[nodiscard]] int64_t xav_a64_tc_crec_mask(XaiIntList ks, XaiIntIntMap tc, int64_t acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_a64_tc_crec_mask(
      al_tail(ks),
      tc,
      al_if((al_get(tc, k) == int64_t{8704}), [&]() { return (acc | xav_bit(k)); }, [&]() { return acc; })
    );
  }
}

/// Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_st_merge(std::vector<AlVal> a, std::vector<AlVal> b, std::string fn_name, int64_t blk) {
  if (!((al_at_c<0>(a) == al_at_c<0>(b)) &&
    al_eq(al_at_c<1>(a), al_at_c<1>(b)) &&
    al_eq(al_at_c<2>(a), al_at_c<2>(b)) &&
    (al_at_c<3>(a) == al_at_c<3>(b)))) {
    return std::make_tuple(false, a, al_cat(fn_name, "@B", al_str(blk), ": stack/frame mismatch at CFG merge (sp=", al_str(al_at_c<0>(a)), " vs ", al_str(al_at_c<0>(b)), ", framed=", al_str(al_at_c<1>(a)), " vs ", al_str(al_at_c<1>(b)), ")"));
  } else if (xav_a64_st_eq_p(a, b)) {
    return std::make_tuple(true, a, "");
  } else if (al_eq(xav_a64_hstk_merge(al_at_c<26>(a), al_at_c<26>(b)), al_sym("unk"))) {
    return std::make_tuple(false, a, al_cat(fn_name, "@B", al_str(blk), ": catch handler stack mismatch at CFG merge"));
  } else {
    const auto [nu, num] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_eq(al_at_c<6>(a), al_at_c<6>(b))) {
        return std::make_tuple(al_at_c<6>(a), al_at_c<7>(a));
      } else if ((al_at_c<7>(a) & al_at_c<7>(b)) == int64_t{0}) {
        return std::make_tuple(AlMap{}, int64_t{0});
      } else {
        return xav_a64_ubnd_merge_loop(
          al_map_keys(al_at_c<6>(a)),
          al_at_c<6>(a),
          al_at_c<6>(b),
          AlMap{},
          int64_t{0}
        );
      }
    }();
    const auto crec_a = (al_at_c<19>(a) | al_if(((al_at_c<20>(a) & int64_t{8}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_tc_crec_mask(al_map_keys(al_at_c<14>(a)), al_at_c<14>(a), int64_t{0}); }));
    const auto crec_b = (al_at_c<19>(b) | al_if(((al_at_c<20>(b) & int64_t{8}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_tc_crec_mask(al_map_keys(al_at_c<14>(b)), al_at_c<14>(b), int64_t{0}); }));
    const auto ncrec = (crec_a & crec_b);
    const auto not_crec = (ncrec ^ int64_t{2147483647});
    const auto diff_bm = (((al_at_c<17>(a) ^ al_at_c<17>(b)) | ((al_at_c<18>(a) ^ al_at_c<18>(b)) | (crec_a ^ crec_b))) & not_crec);
    const auto unk0 = (((al_at_c<16>(a) | al_at_c<16>(b)) & not_crec) | diff_bm);
    const auto [ntc, unk1b] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_eq(al_at_c<14>(a), al_at_c<14>(b))) {
        return std::make_tuple(al_at_c<14>(a), (unk0 & not_crec));
      } else {
        const auto [ntc0, unk1] = xav_a64_ptr_merge_a(
          al_map_keys(al_at_c<14>(a)),
          al_at_c<14>(a),
          al_at_c<14>(b),
          ncrec,
          AlMap{},
          unk0
        );
        return std::make_tuple(ntc0, (xav_a64_ptr_only_b_loop(al_map_keys(al_at_c<14>(b)), al_at_c<14>(a), unk1) & not_crec));
      }
    }();
    const auto [nstk, unk3] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_eq(al_at_c<15>(a), al_at_c<15>(b))) {
        return std::make_tuple(al_at_c<15>(a), unk1b);
      } else {
        const auto [nstk0, unk2] = xav_a64_ptr_merge_a(
          al_map_keys(al_at_c<15>(a)),
          al_at_c<15>(a),
          al_at_c<15>(b),
          int64_t{0},
          AlMap{},
          unk1b
        );
        return std::make_tuple(nstk0, xav_a64_ptr_only_b_loop(al_map_keys(al_at_c<15>(b)), al_at_c<15>(a), unk2));
      }
    }();
    const auto cs_saves = [&]() -> AlVal {
      if (al_eq(al_at_c<5>(a), al_at_c<5>(b))) {
        return al_at_c<5>(a);
      } else if ((al_len(al_at_c<5>(a)) == int64_t{0}) || (al_len(al_at_c<5>(b)) == int64_t{0})) {
        return AlMap{};
      } else {
        return xav_a64_map_eq_inter_loop(
          al_map_keys(al_at_c<5>(a)),
          al_at_c<5>(a),
          al_at_c<5>(b),
          AlMap{}
        );
      }
    }();
    const auto hp_pre = xav_a64_hp_pre_merge(al_at_c<8>(a), al_at_c<8>(b));
    const auto consts0 = [&]() -> AlVal {
      if (al_eq(al_at_c<13>(a), al_at_c<13>(b))) {
        return al_at_c<13>(a);
      } else if ((al_len(al_at_c<13>(a)) == int64_t{0}) || (al_len(al_at_c<13>(b)) == int64_t{0})) {
        return AlMap{};
      } else {
        return xav_a64_map_eq_inter_loop(
          al_map_keys(al_at_c<13>(a)),
          al_at_c<13>(a),
          al_at_c<13>(b),
          AlMap{}
        );
      }
    }();
    const auto consts = xav_a64_merge_disc_consts(
      consts0,
      al_at_c<13>(a),
      al_at_c<13>(b),
      al_at_c<23>(a),
      al_at_c<23>(b),
      al_at_c<25>(a),
      al_at_c<25>(b)
    );
    const auto hp_rem = al_if((al_at_c<10>(a) < al_at_c<10>(b)), [&]() { return al_at_c<10>(a); }, [&]() { return al_at_c<10>(b); });
    const auto same_x9s = ((al_at_c<21>(a) < int64_t{0}) && (al_at_c<21>(a) == al_at_c<21>(b)));
    const auto nx9s = al_if(al_truthy(same_x9s), [&]() { return al_at_c<21>(a); }, [&]() { return int64_t{0}; });
    const auto nflags = xav_a64_flags_merge(al_at_c<20>(a), al_at_c<20>(b), same_x9s);
    const auto [nelig, neslots, ntcf] = xav_a64_elig_merge(a, b);
    return std::make_tuple(true, xav_a64_mk_st(
      al_at_c<0>(a),
      al_at_c<1>(a),
      al_at_c<2>(a),
      al_at_c<3>(a),
      (al_at_c<4>(a) | al_at_c<4>(b)),
      cs_saves,
      nu,
      num,
      hp_pre,
      (al_at_c<9>(a) & al_at_c<9>(b)),
      hp_rem,
      (al_at_c<11>(a) & al_at_c<11>(b)),
      (al_at_c<12>(a) & al_at_c<12>(b)),
      consts,
      ntc,
      nstk,
      unk3,
      (al_at_c<17>(a) & al_at_c<17>(b)),
      (al_at_c<18>(a) & al_at_c<18>(b)),
      ncrec,
      nflags,
      nx9s,
      nelig,
      neslots,
      ntcf,
      (al_at_c<25>(a) | al_at_c<25>(b)),
      xav_a64_hstk_merge(al_at_c<26>(a), al_at_c<26>(b)),
      (al_at_c<27>(a) & al_at_c<27>(b)),
      (al_at_c<28>(a) | al_at_c<28>(b)),
      (al_at_c<29>(a) & al_at_c<29>(b)),
      (al_at_c<30>(a) & al_at_c<30>(b)),
      xav_a64_hdlv_merge(a, b),
      xav_us_union(al_at_c<32>(a), al_at_c<32>(b)),
      (al_at_c<33>(a) | al_at_c<33>(b))
    ), "");
  }
}

/// Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
/// (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
/// 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
/// catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
// local
[[nodiscard]] bool xav_a64_tc_store_span_ok_p(int64_t elo, int64_t ehi, bool strict_p) {
  const auto w = al_fx_sub(ehi, elo);
  return (((w == int64_t{8}) &&
      ((elo == int64_t{200}) ||
        (elo == int64_t{208}) ||
        (elo == int64_t{216}) ||
        (elo == int64_t{224}) ||
        (elo == int64_t{328}) ||
        ((!strict_p) &&
          ((elo == int64_t{70016}) || (elo == int64_t{70024}) || (elo == int64_t{70056}))))) ||
    ((elo >= int64_t{232}) && (ehi <= int64_t{264}) && ((elo & int64_t{7}) == int64_t{0})) ||
    ((elo >= int64_t{512}) && (ehi <= int64_t{8704}) && ((elo & int64_t{7}) == int64_t{0})) ||
    ((elo >= int64_t{8704}) && (ehi <= int64_t{8736}) && ((elo & int64_t{7}) == int64_t{0})));
}

/// Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`.
// local
[[nodiscard]] std::tuple<bool, int64_t, int64_t, int64_t> xav_a64_store_span(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{8}));
  } else if (al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{4}));
  } else if (al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{2}));
  } else if (al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{1}));
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off"))) {
    const auto o = al_fx_mul(int64_t{8}, xav_i4(ins));
    return std::make_tuple(true, xav_i3(ins), o, al_fx_add(o, int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    const auto o = al_fx_mul(int64_t{16}, xav_i4(ins));
    return std::make_tuple(true, xav_i3(ins), o, al_fx_add(o, int64_t{32}));
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    const auto o = al_fx_mul(int64_t{8}, xav_i4(ins));
    return std::make_tuple(true, xav_i3(ins), o, al_fx_add(o, int64_t{16}));
  } else {
    return std::make_tuple(false, int64_t{-1}, int64_t{0}, int64_t{0});
  }
}

/// Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
/// address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
// local
[[nodiscard]] int64_t xav_a64_dyn_index(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq"))) {
    return xav_i3(ins);
  } else {
    return int64_t{-1};
  }
}

/// True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
/// `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
// local
[[nodiscard]] bool xav_a64_frame_ptr_reg_p(int64_t r, std::vector<AlVal> st) {
  return ((r == int64_t{28}) ||
    (r == int64_t{29}) ||
    (r == int64_t{30}) ||
    al_has(al_at_c<14>(st), r) ||
    al_has(al_at_c<15>(st), r) ||
    ((r < int64_t{31}) &&
      (!(((al_at_c<16>(st) | (al_at_c<17>(st) | (al_at_c<18>(st) | al_at_c<19>(st)))) & xav_bit(r)) == int64_t{0}))));
}

/// Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1.
// local
[[nodiscard]] int64_t xav_a64_dyn_store_base(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return xav_i2(ins);
  } else if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xav_i3(ins);
  } else {
    return int64_t{-1};
  }
}

/// Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys).
// local
[[nodiscard]] int64_t xav_a64_map_bitmask(XaiIntIntMap m) {
  if (al_len(m) == int64_t{0}) {
    return int64_t{0};
  } else {
    return al_map_fold([=](int64_t acc, int64_t r, [[maybe_unused]] auto _v) -> int64_t {
      if ((r >= int64_t{0}) && (r < int64_t{31})) {
        return (acc | xav_bit(r));
      } else {
        return acc;
      }
    }, int64_t{0}, m);
  }
}

/// Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance.
// local
[[nodiscard]] int64_t xav_a64_all_ptr_mask(std::vector<AlVal> st) {
  return (int64_t{1879048192} | (al_at_c<16>(st) | (al_at_c<17>(st) | (al_at_c<18>(st) | (al_at_c<19>(st) | (al_if((al_len(al_at_c<14>(st)) <= int64_t{1}), [&]() { return int64_t{0}; }, [&]() { return xav_a64_map_bitmask(al_at_c<14>(st)); }) | xav_a64_map_bitmask(al_at_c<15>(st))))))));
}

/// Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset.
// local
[[nodiscard]] std::tuple<bool, int64_t> xav_a64_stk_base_off(int64_t base, std::vector<AlVal> st) {
  if (base == int64_t{31}) {
    return std::make_tuple(true, al_at_c<0>(st));
  } else if ((base == int64_t{29}) && al_truthy(al_at_c<1>(st))) {
    return std::make_tuple(true, al_at_c<3>(st));
  } else if (al_has(al_at_c<15>(st), base)) {
    return std::make_tuple(true, al_narrow<int64_t>(al_get(al_at_c<15>(st), base)));
  } else {
    return std::make_tuple(false, int64_t{0});
  }
}

/// True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
/// `tc-ptrs` copy of it).
// local
[[nodiscard]] bool xav_a64_tc_off_p(std::vector<AlVal> st, auto base, auto disp, int64_t off) {
  return (al_truthy(fixnump(base)) &&
    al_truthy(fixnump(disp)) &&
    (((base == int64_t{28}) && (disp == off)) ||
      (al_has(al_at_c<14>(st), base) && (al_fx_add(al_get(al_at_c<14>(st), base), disp) == off))));
}

/// True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
/// holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
/// can never reset or raise its own budget (W6-A R3).
// local
[[nodiscard]] bool xav_a64_fuel_store_ok_p(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t elo) {
  const auto rt = xav_i1(ins);
  return ((al_eq(al_head(ins), al_sym("str-x")) || al_eq(al_head(ins), al_sym("stur-x"))) &&
    (elo == int64_t{328}) &&
    al_truthy(fixnump(rt)) &&
    (rt < int64_t{30}) &&
    (!((al_shr(al_at_c<29>(st), int64_t{30}) & xav_bit(rt)) == int64_t{0})));
}

/// True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
/// rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
// local
[[nodiscard]] bool xav_a64_fuel_stub_p(std::vector<AlVal> imap, auto lbl, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_at(imap, i);
    return (al_eq(al_head(ins), al_sym("lbl")) && al_equal(xav_lbl_key(xav_i1(ins)), xav_lbl_key(lbl)));
  }())) {
    const auto j = xav_a64_skip_lbl_idx(imap, al_fx_add(i, int64_t{1}), n);
    return ((j < n) &&
      al_truthy([&]() -> AlVal {
        const auto nx = al_at(imap, j);
        return ((al_eq(al_head(nx), al_sym("bl")) || al_eq(al_head(nx), al_sym("b"))) &&
          al_equal(xav_i1(nx), "rt_sandbox_fuel_err"));
      }()));
  } else {
    return xav_a64_fuel_stub_p(imap, lbl, al_fx_add(i, int64_t{1}), n);
  }
}

/// First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction.
// local
[[nodiscard]] int64_t xav_a64_skip_lbl_idx(std::vector<AlVal> imap, int64_t i, int64_t n) {
  if ((i < n) && al_eq(al_head(al_at(imap, i)), al_sym("lbl"))) {
    return xav_a64_skip_lbl_idx(imap, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
/// fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
/// flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
/// fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
// local
[[nodiscard]] std::string xav_a64_fuel_tick_err(std::vector<AlVal> imap, int64_t s, int64_t i, std::vector<AlVal> st, std::string fn_name) {
  const auto ins = al_at(imap, i);
  if (!((al_eq(al_head(ins), al_sym("str-x")) || al_eq(al_head(ins), al_sym("stur-x"))) &&
    xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), int64_t{328}))) {
    return "";
  } else {
    const auto n = al_len(imap);
    const auto rt = xav_i1(ins);
    const auto pv = al_if((i > s), [&]() { return al_at(imap, al_fx_sub(i, int64_t{1})); }, [&]() { return al_list(al_sym("none")); });
    const auto nx = al_if((al_fx_add(i, int64_t{1}) < n), [&]() { return al_at(imap, al_fx_add(i, int64_t{1})); }, [&]() { return al_list(al_sym("none")); });
    const auto tgt = al_if(al_eq(al_head(nx), al_sym("bcond")), [&]() { return xav_i2(nx); }, [&]() { return nullptr; });
    if (!(al_eq(al_head(pv), al_sym("subs-i")) && al_equal(xav_i1(pv), rt))) {
      return al_cat(fn_name, "@", al_str(i), ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick");
    } else if (!(al_eq(al_head(nx), al_sym("bcond")) &&
      (al_equal(xav_i1(nx), "lt") || al_equal(xav_i1(nx), "l")) &&
      (al_equal(tgt, "rt_sandbox_fuel_err") || xav_a64_fuel_stub_p(imap, tgt, int64_t{0}, n)))) {
      return al_cat(fn_name, "@", al_str(i), ": sandbox fuel [x28 + 328] store not directly followed by the b.lt", " rt_sandbox_fuel_err trap of its fuel tick");
    } else {
      return "";
    }
  }
}

/// Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
/// equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
/// positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
/// leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
/// drops the marks.
// local
[[nodiscard]] int64_t xav_a64_step_fuel(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask) {
  const auto op = al_head(ins);
  const auto fm = al_at_c<29>(st);
  const auto keep = ((wmask ^ int64_t{-1}) & int64_t{1073741823});
  const auto f0 = ((fm & keep) | al_shl((al_shr(fm, int64_t{30}) & keep), int64_t{30}));
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    const auto rd = xav_i1(ins);
    if (al_truthy(fixnump(rd)) &&
      (rd < int64_t{30}) &&
      xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), int64_t{328})) {
      return (f0 | xav_bit(rd));
    } else {
      return f0;
    }
  } else if (al_equal(xar_case_k, al_sym("subs-i"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto k = xav_i3(ins);
    if ((rd < int64_t{30}) &&
      (rn < int64_t{30}) &&
      al_truthy(fixnump(k)) &&
      (k >= int64_t{1}) &&
      (!((fm & xav_bit(rn)) == int64_t{0}))) {
      return (f0 | al_shl(xav_bit(rd), int64_t{30}));
    } else {
      return f0;
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if ((rd < int64_t{30}) && (rn < int64_t{30})) {
      return (f0 | (al_if(((fm & xav_bit(rn)) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xav_bit(rd); }) | al_if(((al_shr(fm, int64_t{30}) & xav_bit(rn)) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_shl(xav_bit(rd), int64_t{30}); })));
    } else {
      return f0;
    }
  } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x"))) {
    const auto rt = xav_i1(ins);
    if (al_truthy(fixnump(rt)) &&
      (rt < int64_t{30}) &&
      xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), int64_t{328})) {
      return xav_bit(rt);
    } else {
      return f0;
    }
  } else {
    return f0;
  }
}

/// Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`).
// local
[[nodiscard]] XaiIntIntMap xav_a64_inval_cs_slots(XaiIntList ks, XaiIntIntMap cs, int64_t lo, int64_t hi, int64_t keep1, int64_t keep2) {
  if (al_is_null(ks)) {
    return cs;
  } else {
    const auto r = al_head(ks);
    const auto off = al_get(cs, r);
    if ((!(r == keep1)) && (!(r == keep2)) && (off < hi) && (al_fx_add(off, int64_t{8}) > lo)) {
      return xav_a64_inval_cs_slots(al_tail(ks), al_del(cs, r), lo, hi, keep1, keep2);
    } else {
      return xav_a64_inval_cs_slots(al_tail(ks), cs, lo, hi, keep1, keep2);
    }
  }
}

/// Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
/// (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
// local
[[nodiscard]] std::tuple<int64_t, XaiIntIntMap> xav_a64_step_cs(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask) {
  const auto op = al_head(ins);
  const auto dirty = al_at_c<4>(st);
  const auto saves = al_at_c<5>(st);
  if (al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("str-x"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
    if (!al_truthy(is_stk)) {
      return std::make_tuple(dirty, saves);
    } else {
      const auto rt = xav_i1(ins);
      const auto off = al_fx_add(boff, xav_i3(ins));
      const auto is_save = ((rt >= int64_t{19}) &&
        (rt <= int64_t{25}) &&
        ((dirty & xav_bit(al_fx_sub(rt, int64_t{19}))) == int64_t{0}));
      const auto s1 = xav_a64_inval_cs_slots(
        al_map_keys(saves),
        saves,
        off,
        al_fx_add(off, int64_t{8}),
        al_if(al_truthy(is_save), [&]() { return rt; }, [&]() { return int64_t{-1}; }),
        int64_t{-1}
      );
      return std::make_tuple(dirty, al_if(al_truthy(is_save), [&]() { return al_put(s1, rt, off); }, [&]() { return s1; }));
    }
  } else if (al_eq(op, al_sym("stp-off"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i3(ins), st);
    if (!al_truthy(is_stk)) {
      return std::make_tuple(dirty, saves);
    } else {
      const auto r1 = xav_i1(ins);
      const auto r2 = xav_i2(ins);
      const auto off = al_fx_add(boff, al_fx_mul(int64_t{8}, xav_i4(ins)));
      const auto s1_ok = ((r1 >= int64_t{19}) &&
        (r1 <= int64_t{25}) &&
        ((dirty & xav_bit(al_fx_sub(r1, int64_t{19}))) == int64_t{0}));
      const auto s2_ok = ((r2 >= int64_t{19}) &&
        (r2 <= int64_t{25}) &&
        ((dirty & xav_bit(al_fx_sub(r2, int64_t{19}))) == int64_t{0}));
      const auto s0 = xav_a64_inval_cs_slots(
        al_map_keys(saves),
        saves,
        off,
        al_fx_add(off, int64_t{16}),
        al_if(al_truthy(s1_ok), [&]() { return r1; }, [&]() { return int64_t{-1}; }),
        al_if(al_truthy(s2_ok), [&]() { return r2; }, [&]() { return int64_t{-1}; })
      );
      const auto s1 = al_if(al_truthy(s1_ok), [&]() { return al_put(s0, r1, off); }, [&]() { return s0; });
      const auto s2 = al_if(al_truthy(s2_ok), [&]() { return al_put(s1, r2, al_fx_add(off, int64_t{8})); }, [&]() { return s1; });
      return std::make_tuple(dirty, s2);
    }
  } else if (al_eq(op, al_sym("ldur-x")) || al_eq(op, al_sym("ldr-x"))) {
    const auto rt = xav_i1(ins);
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
    if (al_truthy(is_stk) && (rt >= int64_t{19}) && (rt <= int64_t{25})) {
      const auto b = xav_bit(al_fx_sub(rt, int64_t{19}));
      const auto off = al_fx_add(boff, xav_i3(ins));
      if (al_has(saves, rt) && (al_get(saves, rt) == off)) {
        return std::make_tuple((dirty & (b ^ int64_t{32767})), saves);
      } else {
        return std::make_tuple((dirty | b), saves);
      }
    } else {
      return std::make_tuple((dirty | (al_shr(wmask, int64_t{19}) & int64_t{127})), saves);
    }
  } else if (al_eq(op, al_sym("ldp-off"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i3(ins), st);
    if (!al_truthy(is_stk)) {
      return std::make_tuple((dirty | (al_shr(wmask, int64_t{19}) & int64_t{127})), saves);
    } else {
      const auto r1 = xav_i1(ins);
      const auto r2 = xav_i2(ins);
      const auto off = al_fx_add(boff, al_fx_mul(int64_t{8}, xav_i4(ins)));
      const auto d1 = [&]() -> AlVal {
        if ((r1 >= int64_t{19}) && (r1 <= int64_t{25})) {
          const auto b = xav_bit(al_fx_sub(r1, int64_t{19}));
          if (al_has(saves, r1) && (al_get(saves, r1) == off)) {
            return (dirty & (b ^ int64_t{32767}));
          } else {
            return (dirty | b);
          }
        } else {
          return dirty;
        }
      }();
      const auto d2 = [&]() -> AlVal {
        if ((r2 >= int64_t{19}) && (r2 <= int64_t{25})) {
          const auto b = xav_bit(al_fx_sub(r2, int64_t{19}));
          if (al_has(saves, r2) && (al_get(saves, r2) == al_fx_add(off, int64_t{8}))) {
            return (d1 & (b ^ int64_t{32767}));
          } else {
            return (d1 | b);
          }
        } else {
          return d1;
        }
      }();
      return std::make_tuple(d2, saves);
    }
  } else if (al_eq(op, al_sym("movz")) ||
    al_eq(op, al_sym("mov-rr")) ||
    al_eq(op, al_sym("add-i")) ||
    al_eq(op, al_sym("sub-i")) ||
    al_eq(op, al_sym("cmp-i")) ||
    al_eq(op, al_sym("cmp-r")) ||
    al_eq(op, al_sym("lbl")) ||
    al_eq(op, al_sym("bl")) ||
    al_eq(op, al_sym("blr")) ||
    al_eq(op, al_sym("tst-bm")) ||
    al_eq(op, al_sym("and-bm")) ||
    al_eq(op, al_sym("cset")) ||
    al_eq(op, al_sym("movk")) ||
    al_eq(op, al_sym("ubfm")) ||
    al_eq(op, al_sym("sbfm"))) {
    return std::make_tuple((dirty | (al_shr(wmask, int64_t{19}) & int64_t{127})), saves);
  } else {
    const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
    const auto [is_stk, boff] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(is_st)) {
        return xav_a64_stk_base_off(base, st);
      } else {
        return std::make_tuple(nullptr, int64_t{0});
      }
    }();
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(is_stk)) {
        return xav_a64_inval_cs_slots(
          al_map_keys(saves),
          saves,
          al_fx_add(boff, lo),
          al_fx_add(boff, hi),
          int64_t{-1},
          int64_t{-1}
        );
      } else {
        return saves;
      }
    }();
    const auto cs_w = (al_shr(wmask, int64_t{19}) & int64_t{127});
    return std::make_tuple((dirty | cs_w), s1);
  }
}

/// Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
/// d8..d15 of v8..v15), or 0 for any other register.
// local
[[nodiscard]] int64_t xav_a64_fp_cs_bit(auto r) {
  if (al_truthy(fixnump(r)) && (r >= int64_t{8}) && (r <= int64_t{15})) {
    return xav_bit(al_fx_sub(r, int64_t{1}));
  } else {
    return int64_t{0};
  }
}

/// Return the bit of FP/SIMD register `r` (0..31), or 0.
// local
[[nodiscard]] int64_t xav_a64_vbit(auto r) {
  if (al_truthy(fixnump(r)) && (r >= int64_t{0}) && (r <= int64_t{31})) {
    return xav_bit(r);
  } else {
    return int64_t{0};
  }
}

/// Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
/// vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
[[nodiscard]] int64_t xav_a64_fp_dest_mask(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("and-bm"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d")) || al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
    return xav_a64_vbit(xav_i1(ins));
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)));
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    return xav_a64_vbit(xav_i2(ins));
  } else if (al_equal(xar_case_k, al_sym("v-eor"))) {
    return xav_a64_vbit(al_if((xav_list_len(ins) == int64_t{4}), [&]() { return xav_i1(ins); }, [&]() { return xav_i2(ins); }));
  } else {
    return int64_t{0};
  }
}

/// Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask).
// local
[[nodiscard]] int64_t xav_a64_fp_cs_wmask(std::vector<AlVal> ins) {
  return (al_shr(xav_a64_fp_dest_mask(ins), int64_t{1}) & int64_t{32640});
}

/// Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
/// SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
// local
[[nodiscard]] int64_t xav_a64_fp_src_mask(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("v-saddlp-s4"))) {
    return xav_a64_vbit(xav_i2(ins));
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-zip1-d"))) {
    return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)));
  } else if (al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-sdot-s4"))) {
    return (xav_a64_vbit(xav_i1(ins)) | (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins))));
  } else if (al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h"))) {
    return (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)));
  } else if (al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmsub-s"))) {
    return (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))));
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and"))) {
    return (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)));
  } else if (al_equal(xar_case_k, al_sym("v-eor"))) {
    if (xav_list_len(ins) == int64_t{4}) {
      return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)));
    } else {
      return (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)));
    }
  } else if (al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-bsl"))) {
    return (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))));
  } else if (al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-fsqrt"))) {
    return xav_a64_vbit(xav_i3(ins));
  } else if (al_equal(xar_case_k, al_sym("v-usra"))) {
    return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)));
  } else {
    return int64_t{0};
  }
}

/// Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
/// `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
/// destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
// local
[[nodiscard]] int64_t xav_a64_step_fsa(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t csa) {
  const auto op = al_head(ins);
  const auto f = al_at_c<28>(st);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    return f;
  } else if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
    return ((f & int64_t{65280}) | (al_shr(csa, int64_t{8}) & int64_t{4294902015LL}));
  } else {
    const auto dm = xav_a64_fp_dest_mask(ins);
    if (dm == int64_t{0}) {
      return f;
    } else {
      const auto f0 = (f & (dm ^ int64_t{4294967295LL}));
      const auto sa_raw = al_at_c<25>(st);
      const auto sa_all = ((sa_raw & int64_t{1073741823}) | al_shr(sa_raw, int64_t{30}));
      const auto taint = [&]() -> AlVal {
        const auto xar_case_k_2 = op;
        if (al_equal(xar_case_k_2, al_sym("fmov-dx")) || al_equal(xar_case_k_2, al_sym("fmov-sx")) || al_equal(xar_case_k_2, al_sym("scvtf-dx"))) {
          return (!((sa_all & xav_a64_reg_bit(xav_i2(ins), false)) == int64_t{0}));
        } else if (al_equal(xar_case_k_2, al_sym("v-dup-gpr"))) {
          return (!((sa_all & xav_a64_reg_bit(xav_i3(ins), false)) == int64_t{0}));
        } else if (al_equal(xar_case_k_2, al_sym("ldr-d")) || al_equal(xar_case_k_2, al_sym("ldur-d")) || al_equal(xar_case_k_2, al_sym("ldr-s")) || al_equal(xar_case_k_2, al_sym("ldur-s")) || al_equal(xar_case_k_2, al_sym("ldr-q")) || al_equal(xar_case_k_2, al_sym("ldur-q")) || al_equal(xar_case_k_2, al_sym("ldr-rd")) || al_equal(xar_case_k_2, al_sym("ldr-rs")) || al_equal(xar_case_k_2, al_sym("ldr-rq")) || al_equal(xar_case_k_2, al_sym("ldp-d-off")) || al_equal(xar_case_k_2, al_sym("ldp-q-off"))) {
          const auto b = al_nth(((al_eq(op, al_sym("ldp-d-off")) || al_eq(op, al_sym("ldp-q-off"))) ? int64_t{3} : int64_t{2}), ins);
          const auto ro_f64 = xav_a64_ro_load_ok_p(
            ins,
            al_map_get_or(al_at_c<13>(st), b, int64_t{0}),
            al_at_c<6>(st),
            al_at_c<7>(st)
          );
          const auto b_t = al_if(al_truthy(ro_f64), [&]() { return int64_t{0}; }, [&]() { return xav_a64_reg_bit(b, false); });
          const auto i_t = al_if((xav_a64_dyn_index(ins) >= int64_t{0}), [&]() { return xav_a64_reg_bit(xav_i3(ins), false); }, [&]() { return int64_t{0}; });
          return al_or(
            al_and(
              (!al_truthy(ro_f64)),
              [&]() -> AlVal {
                return al_or(
                  xav_a64_load_reads_sa_p(ins, st),
                  [&]() -> AlVal {
                    return al_and(
                      (al_len(al_at_c<23>(st)) > int64_t{0}),
                      [&]() -> AlVal {
                        return xav_a64_load_reads_hi_p(ins, st);
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return (!((sa_all & (b_t | i_t)) == int64_t{0}));
            }
          );
        } else {
          return (!((f & xav_a64_fp_src_mask(ins)) == int64_t{0}));
        }
      }();
      if (al_truthy(taint)) {
        return (f0 | dm);
      } else {
        return f0;
      }
    }
  }
}

/// True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save.
// local
[[nodiscard]] bool xav_a64_fp_cs_clean_p(auto r, int64_t dirty) {
  const auto b = xav_a64_fp_cs_bit(r);
  return ((b > int64_t{0}) && ((dirty & b) == int64_t{0}));
}

/// Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
/// clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
// local
[[nodiscard]] int64_t xav_a64_fp_cs_reload(auto r, bool stk, int64_t off, int64_t dirty, XaiIntIntMap saves) {
  const auto b = xav_a64_fp_cs_bit(r);
  if (b == int64_t{0}) {
    return dirty;
  } else if (stk &&
    al_has(saves, al_fx_add(int64_t{100}, r)) &&
    (al_get(saves, al_fx_add(int64_t{100}, r)) == off)) {
    return (dirty & (b ^ int64_t{32767}));
  } else {
    return (dirty | b);
  }
}

/// Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
/// invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
/// `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
// local
[[nodiscard]] std::tuple<int64_t, XaiIntIntMap> xav_a64_step_cs_fp(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t dirty, XaiIntIntMap saves) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    return std::make_tuple(dirty, saves);
  } else if (al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
    if (al_truthy(is_stk) && xav_a64_fp_cs_clean_p(xav_i1(ins), dirty)) {
      return std::make_tuple(dirty, al_put(saves, al_fx_add(int64_t{100}, xav_i1(ins)), al_fx_add(boff, xav_i3(ins))));
    } else {
      return std::make_tuple(dirty, saves);
    }
  } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i3(ins), st);
    if (!al_truthy(is_stk)) {
      return std::make_tuple(dirty, saves);
    } else {
      const auto sc = (al_eq(op, al_sym("stp-d-off")) ? int64_t{8} : int64_t{16});
      const auto off = al_fx_add(boff, al_fx_mul(sc, xav_i4(ins)));
      const auto r1 = xav_i1(ins);
      const auto r2 = xav_i2(ins);
      const auto s1 = al_if(xav_a64_fp_cs_clean_p(r1, dirty), [&]() { return al_put(saves, al_fx_add(int64_t{100}, r1), off); }, [&]() { return saves; });
      return std::make_tuple(dirty, al_if(xav_a64_fp_cs_clean_p(r2, dirty), [&]() { return al_put(s1, al_fx_add(int64_t{100}, r2), al_fx_add(off, sc)); }, [&]() { return s1; }));
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i2(ins), st);
    return std::make_tuple(xav_a64_fp_cs_reload(
      xav_i1(ins),
      al_truthy(is_stk),
      al_fx_add(boff, xav_i3(ins)),
      dirty,
      saves
    ), saves);
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    const auto [is_stk, boff] = xav_a64_stk_base_off(xav_i3(ins), st);
    const auto sc = (al_eq(op, al_sym("ldp-d-off")) ? int64_t{8} : int64_t{16});
    const auto off = al_fx_add(boff, al_fx_mul(sc, xav_i4(ins)));
    const auto d1 = xav_a64_fp_cs_reload(xav_i1(ins), al_truthy(is_stk), off, dirty, saves);
    return std::make_tuple(xav_a64_fp_cs_reload(xav_i2(ins), al_truthy(is_stk), al_fx_add(off, sc), d1, saves), saves);
  } else {
    return std::make_tuple((dirty | xav_a64_fp_cs_wmask(ins)), saves);
  }
}

/// Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction.
// local
[[nodiscard]] std::tuple<XaiIntIntMap, int64_t> xav_a64_step_ubnds(std::vector<AlVal> ins, XaiIntIntMap ubnds, int64_t um, int64_t wmask) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz"))) {
    const auto rd = xav_i1(ins);
    const auto imm = xav_i2(ins);
    const auto hw = xav_i3(ins);
    if ((rd < int64_t{31}) && (hw == int64_t{0})) {
      return std::make_tuple(al_put(ubnds, rd, al_fx_add(imm, int64_t{1})), (um | xav_bit(rd)));
    } else {
      return xav_a64_ubnd_kill(ubnds, um, wmask);
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if ((rd < int64_t{31}) && (rn < int64_t{31}) && (!((um & xav_bit(rn)) == int64_t{0}))) {
      return std::make_tuple(al_put(ubnds, rd, al_get(ubnds, rn)), (um | xav_bit(rd)));
    } else {
      return xav_a64_ubnd_kill(ubnds, um, wmask);
    }
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("ubfm"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    const auto sub = al_if(((rn < int64_t{31}) && (!((um & xav_bit(rn)) == int64_t{0}))), [&]() { return al_get(ubnds, rn); }, [&]() { return int64_t{0}; });
    const auto ub = al_if((rd < int64_t{31}), [&]() { return xav_a64_ubnd_alu_val(op, ins, sub); }, [&]() { return int64_t{0}; });
    if (ub > int64_t{0}) {
      return std::make_tuple(al_put(ubnds, rd, ub), (um | xav_bit(rd)));
    } else {
      return xav_a64_ubnd_kill(ubnds, um, wmask);
    }
  } else if (al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("add-i"))) {
    const auto rd = xav_i1(ins);
    const auto rn = xav_i2(ins);
    if ((rd < int64_t{31}) && (rn < int64_t{31}) && (!((um & xav_bit(rn)) == int64_t{0}))) {
      const auto ub = xav_a64_ubnd_alu_val(op, ins, al_get(ubnds, rn));
      if (ub > int64_t{0}) {
        return std::make_tuple(al_put(ubnds, rd, ub), (um | xav_bit(rd)));
      } else {
        return xav_a64_ubnd_kill(ubnds, um, wmask);
      }
    } else {
      return xav_a64_ubnd_kill(ubnds, um, wmask);
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb"))) {
    const auto rd = xav_i1(ins);
    if (rd < int64_t{31}) {
      return std::make_tuple(al_put(ubnds, rd, int64_t{256}), (um | xav_bit(rd)));
    } else {
      return std::make_tuple(ubnds, um);
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh"))) {
    const auto rd = xav_i1(ins);
    if (rd < int64_t{31}) {
      return std::make_tuple(al_put(ubnds, rd, int64_t{65536}), (um | xav_bit(rd)));
    } else {
      return std::make_tuple(ubnds, um);
    }
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    const auto rd = xav_i1(ins);
    if (rd < int64_t{31}) {
      return std::make_tuple(al_put(ubnds, rd, int64_t{2}), (um | xav_bit(rd)));
    } else {
      return std::make_tuple(ubnds, um);
    }
  } else {
    return xav_a64_ubnd_kill(ubnds, um, wmask);
  }
}

/// Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
/// address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
/// x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
/// (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
/// exact constant (W9-3), so it untracks the register.
// local
[[nodiscard]] XaiIntIntMap xav_a64_step_consts(std::vector<AlVal> ins, XaiIntIntMap consts, int64_t wmask, XaiStrSet fn_entries, bool strict_p, std::string fn_name, bool ro_p, XaiStrIntMap xlens) {
  const auto op = al_head(ins);
  const auto c0 = xav_a64_consts_inval_cset(consts, wmask);
  if (al_eq(op, al_sym("adr-lbl")) &&
    (xav_i1(ins) < int64_t{31}) &&
    xav_a64_local_lbl_p(xav_i2(ins))) {
    return al_put(c0, xav_i1(ins), xav_a64_code_lbl_mark());
  } else if (al_eq(op, al_sym("adr-lbl")) &&
    (xav_i1(ins) < int64_t{31}) &&
    (!(xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p) == int64_t{0}))) {
    const auto mk = xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p);
    return al_put(c0, xav_i1(ins), al_if(((mk == xav_a64_env_entry_mark()) && al_equal(xav_i2(ins), fn_name)), [&]() { return xav_a64_self_entry_mark(); }, [&]() { return mk; }));
  } else if (ro_p &&
    al_eq(op, al_sym("adr-lbl")) &&
    (xav_i1(ins) < int64_t{31}) &&
    al_is_str(xav_i2(ins)) &&
    al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xba_dfk_"))) {
    return al_put(c0, xav_i1(ins), int64_t{-281474976710667LL});
  } else if (ro_p &&
    al_eq(op, al_sym("adr-lbl-add")) &&
    (xav_i1(ins) < int64_t{31}) &&
    al_equal(xav_i3(ins), int64_t{2}) &&
    al_is_str(xav_i2(ins)) &&
    al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))) {
    const auto bl = al_map_get_or(xlens, xav_i2(ins), int64_t{-1});
    if ((bl > int64_t{0}) && (bl <= int64_t{16777215})) {
      return al_put(c0, xav_i1(ins), al_fx_sub(int64_t{-281474976720000LL}, bl));
    } else {
      return xav_a64_del_mask_loop(c0, wmask, int64_t{0});
    }
  } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
    (xav_i1(ins) < int64_t{31}) &&
    (xav_i2(ins) < int64_t{31}) &&
    (!(xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), int64_t{0})) == int64_t{0}))) {
    return al_put(c0, xav_i1(ins), xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), int64_t{0})));
  } else if ((al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movn"))) && (xav_i1(ins) < int64_t{31})) {
    return xav_a64_put_k48(
      c0,
      xav_i1(ins),
      xav_a64_movw_lo(op, xav_i2(ins), xav_i3(ins)),
      xav_a64_movw_hi(op, xav_i2(ins), xav_i3(ins))
    );
  } else if (al_eq(op, al_sym("movk")) &&
    (xav_i1(ins) < int64_t{31}) &&
    al_has(c0, xav_i1(ins)) &&
    al_truthy(xav_a64_k48_p(al_get(c0, xav_i1(ins))))) {
    const auto rd = xav_i1(ins);
    const auto old = al_get(c0, rd);
    const auto hw = xav_i3(ins);
    const auto lo = (old & int64_t{281474976710655LL});
    if (hw <= int64_t{2}) {
      return xav_a64_put_k48(
        c0,
        rd,
        ((lo & (al_shl(int64_t{65535}, al_fx_mul(hw, int64_t{16})) ^ int64_t{281474976710655LL})) | al_shl(xav_i2(ins), al_fx_mul(hw, int64_t{16}))),
        ((old < int64_t{0}) ? int64_t{65535} : int64_t{0})
      );
    } else {
      return xav_a64_put_k48(c0, rd, lo, xav_i2(ins));
    }
  } else if (al_eq(op, al_sym("mov-rr")) &&
    (xav_i1(ins) < int64_t{31}) &&
    (xav_i2(ins) < int64_t{31}) &&
    al_has(c0, xav_i2(ins))) {
    return al_put(c0, xav_i1(ins), al_get(c0, xav_i2(ins)));
  } else {
    return xav_a64_del_mask_loop(c0, wmask, int64_t{0});
  }
}

/// Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants.
// local
[[nodiscard]] std::tuple<bool, int64_t, bool, bool, int64_t, std::string> xav_a64_step_frame(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, std::string fn_name, int64_t idx, bool next_brk) {
  const auto op = al_head(ins);
  const auto sp = al_at_c<0>(st);
  const auto fr = al_at_c<1>(st);
  const auto fps = al_at_c<2>(st);
  const auto fpo = al_at_c<3>(st);
  const auto consts = al_at_c<13>(st);
  if (al_eq(al_head(ins), al_sym("stp-pre")) &&
    al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
    if (al_truthy(fr) || al_truthy(fps)) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": nested stp-pre x29/x30 while frame is active"));
    } else {
      return std::make_tuple(true, al_fx_sub(sp, int64_t{16}), false, true, al_fx_sub(sp, int64_t{16}), "");
    }
  } else if (al_eq(op, al_sym("stp-pre")) && (xav_i3(ins) == int64_t{31})) {
    const auto d = al_fx_mul(int64_t{8}, xav_i4(ins));
    if ((d < int64_t{0}) && ((d & int64_t{15}) == int64_t{0})) {
      return std::make_tuple(true, al_fx_add(sp, d), al_truthy(fr), al_truthy(fps), fpo, "");
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unaligned or non-negative stp-pre on sp"));
    }
  } else if (al_eq(al_head(ins), al_sym("ldp-post")) &&
    al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
    if (al_truthy(fps) && (sp == fpo)) {
      return std::make_tuple(true, al_fx_add(sp, int64_t{16}), false, false, int64_t{0}, "");
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unbalanced ldp-post x29/x30 (fps=", al_str(fps), " sp=", al_str(sp), " fp=", al_str(fpo), ")"));
    }
  } else if (al_eq(op, al_sym("ldp-post")) && (xav_i3(ins) == int64_t{31})) {
    const auto d = al_fx_mul(int64_t{8}, xav_i4(ins));
    const auto nsp = al_fx_add(sp, d);
    if ((!((wmask & (xav_bit(int64_t{29}) | xav_bit(int64_t{30}))) == int64_t{0})) &&
      (!(al_eq(al_head(ins), al_sym("ldp-post")) &&
        al_equal(ins, sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2})) &&
        (!((al_at_c<20>(st) & int64_t{4}) == int64_t{0})) &&
        (al_at_c<21>(st) < int64_t{0}) &&
        (sp == al_at_c<21>(st))))) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": ldp-post reloads x29/x30 from an unverified stack slot"));
    } else if ((d > int64_t{0}) &&
      ((d & int64_t{15}) == int64_t{0}) &&
      (nsp <= al_if((al_truthy(fr) || al_truthy(fps)), [&]() { return fpo; }, [&]() { return int64_t{0}; }))) {
      return std::make_tuple(true, nsp, al_truthy(fr), al_truthy(fps), fpo, "");
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unbalanced ldp-post on sp"));
    }
  } else if (al_eq(al_head(ins), al_sym("mov-rr")) &&
    al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
    if (al_truthy(fps) && (!al_truthy(fr)) && (sp == fpo)) {
      return std::make_tuple(true, sp, true, true, fpo, "");
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": corrupted frame pointer x29 setup"));
    }
  } else if (al_eq(al_head(ins), al_sym("mov-rr")) &&
    al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}))) {
    if (al_truthy(fr)) {
      return std::make_tuple(true, fpo, al_truthy(fr), al_truthy(fps), fpo, "");
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": mov sp, x29 without active frame"));
    }
  } else if (al_eq(op, al_sym("mov-rr")) && (xav_i1(ins) == int64_t{31})) {
    return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": untracked modification of sp"));
  } else if ((al_eq(op, al_sym("sub-i")) ||
      al_eq(op, al_sym("sub-i12")) ||
      al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("add-i12"))) &&
    (xav_i1(ins) == int64_t{31})) {
    if (!(xav_i2(ins) == int64_t{31})) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": sp set from non-sp base register"));
    } else {
      const auto mag = al_if((al_eq(op, al_sym("sub-i12")) || al_eq(op, al_sym("add-i12"))), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
      const auto nsp = al_if((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))), [&]() { return al_fx_sub(sp, mag); }, [&]() { return al_fx_add(sp, mag); });
      if (!((nsp & int64_t{15}) == int64_t{0})) {
        return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unaligned stack pointer sp (", al_str(nsp), ")"));
      } else if (nsp > al_if((al_truthy(fr) || al_truthy(fps)), [&]() { return fpo; }, [&]() { return int64_t{0}; })) {
        return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": stack pointer sp raised above frame base"));
      } else {
        return std::make_tuple(true, nsp, al_truthy(fr), al_truthy(fps), fpo, "");
      }
    }
  } else if ((al_eq(op, al_sym("sub-ext")) || al_eq(op, al_sym("add-ext"))) &&
    (xav_i1(ins) == int64_t{31})) {
    if ((xav_i2(ins) == int64_t{31}) && al_has(consts, xav_i3(ins))) {
      const auto mag = al_get(consts, xav_i3(ins));
      const auto nsp = al_if(al_eq(op, al_sym("sub-ext")), [&]() { return al_fx_sub(sp, mag); }, [&]() { return al_fx_add(sp, mag); });
      if ((mag > int64_t{0}) &&
        ((nsp & int64_t{15}) == int64_t{0}) &&
        (nsp <= al_if((al_truthy(fr) || al_truthy(fps)), [&]() { return fpo; }, [&]() { return int64_t{0}; }))) {
        return std::make_tuple(true, nsp, al_truthy(fr), al_truthy(fps), fpo, "");
      } else {
        return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unaligned or out-of-range sp ext adjustment"));
      }
    } else {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unknown dynamic sp adjustment"));
    }
  } else if (!((wmask & xav_bit(int64_t{29})) == int64_t{0})) {
    return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": corrupted frame pointer x29"));
  } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    const auto noreturn_trap = al_and(
      al_eq(op, al_sym("bl")),
      [&]() -> AlVal {
        return al_and(xav_a64_trap_lbl_p(xav_i1(ins)), [&]() -> AlVal { return next_brk; });
      }
    );
    if (!((sp & int64_t{15}) == int64_t{0})) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": unaligned stack pointer sp at call"));
    } else if ((!al_truthy(fps)) && (!al_truthy(noreturn_trap))) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": call clobbers unsaved link register x30"));
    } else if ((!al_truthy(fr)) &&
      (!al_truthy(noreturn_trap)) &&
      (!(al_eq(op, al_sym("bl")) && al_truthy(xav_a64_rt_mv_clr_p(xav_i1(ins)))))) {
      return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": call before frame pointer x29 is set up"));
    } else {
      return std::make_tuple(true, sp, al_truthy(fr), al_truthy(fps), fpo, "");
    }
  } else if (!((wmask & xav_bit(int64_t{30})) == int64_t{0})) {
    return std::make_tuple(false, sp, al_truthy(fr), al_truthy(fps), fpo, al_cat(fn_name, "@", al_str(idx), ": corrupted link register x30"));
  } else {
    return std::make_tuple(true, sp, al_truthy(fr), al_truthy(fps), fpo, "");
  }
}

/// Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`.
// local
[[nodiscard]] std::string xav_a64_check_exit(std::vector<AlVal> st, std::string fn_name, int64_t idx, std::string what, int64_t ret_m) {
  if (al_truthy(al_at_c<1>(st)) || al_truthy(al_at_c<2>(st))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", what, " with unbalanced x29/x30 frame still active");
  } else if (!(al_at_c<0>(st) == int64_t{0})) {
    return al_cat(fn_name, "@", al_str(idx), ": ", what, " with unbalanced stack pointer sp (", al_str(al_at_c<0>(st)), ")");
  } else if (!(al_at_c<4>(st) == int64_t{0})) {
    return al_cat(fn_name, "@", al_str(idx), ": ", what, " with unrestored callee-saved register(s) mask=", al_str(al_at_c<4>(st)));
  } else if (xav_a64_hstk_live_p(al_at_c<26>(st))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", what, " with own catch record still installed");
  } else if (!(al_equal(xav_a64_exit_ptr_err(st, what, ret_m), ""))) {
    return al_cat(fn_name, "@", al_str(idx), ": ", xav_a64_exit_ptr_err(st, what, ret_m));
  } else {
    return "";
  }
}

/// Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
/// provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
/// taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
// local
[[nodiscard]] std::tuple<XaiIntIntMap, XaiIntIntMap, int64_t, int64_t, int64_t, int64_t> xav_a64_step_ptrs(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, bool framed, int64_t sp_off, int64_t fp_off, int64_t t2_in_b) {
  if ((wmask & int64_t{2147483647}) == int64_t{0}) {
    return std::make_tuple(al_at_c<14>(st), al_at_c<15>(st), al_at_c<16>(st), al_at_c<17>(st), al_at_c<18>(st), al_at_c<19>(st));
  } else {
    const auto op = al_head(ins);
    const auto keep = (wmask ^ int64_t{2147483647});
    const auto tc_in = al_at_c<14>(st);
    const auto stk_in = al_at_c<15>(st);
    const auto unk_in = al_at_c<16>(st);
    const auto ctop_in = al_at_c<17>(st);
    const auto ccand_in = al_at_c<18>(st);
    const auto crec_in = al_at_c<19>(st);
    const auto tc0 = al_if((al_len(tc_in) <= int64_t{1}), [&]() { return tc_in; }, [&]() { return al_put(xav_a64_del_mask_loop(tc_in, wmask, int64_t{0}), int64_t{28}, int64_t{0}); });
    const auto stk0 = xav_a64_del_mask_loop(stk_in, wmask, int64_t{0});
    const auto unk0 = (unk_in & keep);
    const auto ctop0 = (ctop_in & keep);
    const auto ccand0 = (ccand_in & keep);
    const auto crec0 = (crec_in & keep);
    const auto consts = al_at_c<13>(st);
    const auto rd = al_if((al_is_pair(al_tail(ins)) && al_truthy(fixnump(xav_i1(ins)))), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
    const auto rbit = al_if(((rd >= int64_t{0}) && (rd < int64_t{31})), [&]() { return xav_bit(rd); }, [&]() { return int64_t{0}; });
    if (al_eq(al_head(ins), al_sym("ldp-post")) &&
      al_equal(ins, sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      (!((al_at_c<20>(st) & int64_t{4}) == int64_t{0})) &&
      (al_at_c<21>(st) < int64_t{0}) &&
      (al_at_c<0>(st) == al_at_c<21>(st))) {
      return std::make_tuple(tc0, stk0, (unk0 | xav_bit(int64_t{9})), (ctop0 | xav_bit(int64_t{9})), ccand0, crec0);
    } else if ((al_eq(op, al_sym("ldr-x")) ||
        al_eq(op, al_sym("ldur-x")) ||
        al_eq(op, al_sym("ldr-w")) ||
        al_eq(op, al_sym("ldur-w")) ||
        al_eq(op, al_sym("ldrsw-x")) ||
        al_eq(op, al_sym("ldursw-x")) ||
        al_eq(op, al_sym("ldr-h")) ||
        al_eq(op, al_sym("ldur-h")) ||
        al_eq(op, al_sym("ldrsh-x")) ||
        al_eq(op, al_sym("ldursh-x")) ||
        al_eq(op, al_sym("ldr-b")) ||
        al_eq(op, al_sym("ldur-b")) ||
        al_eq(op, al_sym("ldrsb-x")) ||
        al_eq(op, al_sym("ldursb-x"))) &&
      (rbit > int64_t{0})) {
      const auto [is_tc, toff] = xav_a64_tc_base_off(xav_i2(ins), tc_in);
      if ((!al_truthy(is_tc)) &&
        al_eq(op, al_sym("ldr-x")) &&
        (xav_i3(ins) == int64_t{0}) &&
        (xav_i2(ins) < int64_t{31}) &&
        (!(((ctop_in | crec_in) & xav_bit(xav_i2(ins))) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0);
      } else if (!al_truthy(is_tc)) {
        return std::make_tuple(tc0, stk0, (unk0 | xav_a64_link_taint_mask(ins, st, wmask, t2_in_b)), ctop0, ccand0, crec0);
      } else if (al_eq(op, al_sym("ldr-x")) && (al_fx_add(toff, xav_i3(ins)) == int64_t{208})) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0);
      } else if (al_truthy(xav_a64_tc_plain_load_p(ins, toff))) {
        return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, crec0);
      } else {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
      }
    } else if ((al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("ldp-post"))) &&
      ((xav_i3(ins) == int64_t{28}) || al_has(tc_in, xav_i3(ins)))) {
      return std::make_tuple(tc0, stk0, (unk0 | wmask), ctop0, ccand0, crec0);
    } else if ((wmask & int64_t{2147483647}) == int64_t{0}) {
      return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, crec0);
    } else if (al_eq(op, al_sym("mov-rr")) && (rbit > int64_t{0})) {
      const auto rn = xav_i2(ins);
      if (rn == int64_t{28}) {
        return std::make_tuple(al_put(tc0, rd, int64_t{0}), stk0, unk0, ctop0, ccand0, crec0);
      } else if (al_has(tc_in, rn)) {
        return std::make_tuple(al_put(tc0, rd, al_get(tc_in, rn)), stk0, unk0, ctop0, ccand0, crec0);
      } else if (framed && (rn == int64_t{29})) {
        return std::make_tuple(tc0, al_put(stk0, rd, fp_off), unk0, ctop0, ccand0, crec0);
      } else if ((rn == int64_t{29}) || (rn == int64_t{30})) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
      } else if (rn == int64_t{31}) {
        return std::make_tuple(tc0, al_put(stk0, rd, sp_off), unk0, ctop0, ccand0, crec0);
      } else if (al_has(stk_in, rn)) {
        return std::make_tuple(tc0, al_put(stk0, rd, al_get(stk_in, rn)), unk0, ctop0, ccand0, crec0);
      } else if ((rn < int64_t{31}) && (!((crec_in & xav_bit(rn)) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, (crec0 | rbit));
      } else if ((rn < int64_t{31}) && (!((ctop_in & xav_bit(rn)) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0);
      } else if ((rn < int64_t{31}) && (!((ccand_in & xav_bit(rn)) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0);
      } else if ((rn < int64_t{31}) && (!((unk_in & xav_bit(rn)) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
      } else {
        return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, crec0);
      }
    } else if ((al_eq(op, al_sym("add-i")) ||
        al_eq(op, al_sym("add-i12")) ||
        al_eq(op, al_sym("sub-i")) ||
        al_eq(op, al_sym("sub-i12"))) &&
      (rbit > int64_t{0})) {
      const auto rn = xav_i2(ins);
      const auto mag = al_if((al_eq(op, al_sym("add-i12")) || al_eq(op, al_sym("sub-i12"))), [&]() { return al_fx_mul(xav_i3(ins), int64_t{4096}); }, [&]() { return xav_i3(ins); });
      const auto delta = al_if((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))), [&]() { return al_fx_sub(int64_t{0}, mag); }, [&]() { return mag; });
      if ((rn == int64_t{28}) || al_has(tc_in, rn)) {
        return std::make_tuple(al_put(tc0, rd, al_fx_add(al_if((rn == int64_t{28}), [&]() { return int64_t{0}; }, [&]() { return al_get(tc_in, rn); }), delta)), stk0, unk0, ctop0, ccand0, crec0);
      } else if ((framed && (rn == int64_t{29})) || (rn == int64_t{31}) || al_has(stk_in, rn)) {
        const auto bo = [&]() -> AlVal {
          if (rn == int64_t{29}) {
            return fp_off;
          } else if (rn == int64_t{31}) {
            return sp_off;
          } else {
            return al_get(stk_in, rn);
          }
        }();
        return std::make_tuple(tc0, al_put(stk0, rd, al_fx_add(bo, delta)), unk0, ctop0, ccand0, crec0);
      } else if (al_eq(op, al_sym("add-i")) &&
        (delta == int64_t{32}) &&
        (rn < int64_t{31}) &&
        (!((al_at_c<27>(st) & xav_bit(rn)) == int64_t{0}))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0);
      } else if ((rn == int64_t{29}) ||
        (rn == int64_t{30}) ||
        ((rn < int64_t{31}) &&
          (!(((unk_in | (ctop_in | (ccand_in | crec_in))) & xav_bit(rn)) == int64_t{0})))) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
      } else {
        return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, crec0);
      }
    } else if ((al_eq(op, al_sym("add-r")) ||
        al_eq(op, al_sym("sub-r")) ||
        al_eq(op, al_sym("add-ext")) ||
        al_eq(op, al_sym("sub-ext"))) &&
      (rbit > int64_t{0})) {
      const auto rn = xav_i2(ins);
      const auto rm = xav_i3(ins);
      const auto is_sub = (al_eq(op, al_sym("sub-r")) || al_eq(op, al_sym("sub-ext")));
      const auto has_c = (al_has(consts, rm) && (al_get(consts, rm) >= int64_t{0}));
      const auto delta = [&]() -> AlVal {
        if (al_truthy(has_c)) {
          if (al_truthy(is_sub)) {
            return al_fx_sub(int64_t{0}, al_get(consts, rm));
          } else {
            return al_get(consts, rm);
          }
        } else {
          return int64_t{0};
        }
      }();
      const auto pm = (xav_a64_all_ptr_mask(st) | al_if((al_eq(op, al_sym("add-ext")) || al_eq(op, al_sym("sub-ext"))), [&]() { return xav_bit(int64_t{31}); }, [&]() { return int64_t{0}; }));
      const auto rm_ptr = ((rm < int64_t{31}) && (!((pm & xav_bit(rm)) == int64_t{0})));
      if ((!al_truthy(rm_ptr)) && ((rn == int64_t{28}) || al_has(tc_in, rn))) {
        if (al_truthy(has_c)) {
          return std::make_tuple(al_put(tc0, rd, al_fx_add(al_if((rn == int64_t{28}), [&]() { return int64_t{0}; }, [&]() { return al_get(tc_in, rn); }), delta)), stk0, unk0, ctop0, ccand0, crec0);
        } else {
          return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
        }
      } else if ((!al_truthy(rm_ptr)) &&
        ((framed && (rn == int64_t{29})) ||
          ((al_eq(op, al_sym("add-ext")) || al_eq(op, al_sym("sub-ext"))) && (rn == int64_t{31})) ||
          al_has(stk_in, rn))) {
        if (al_truthy(has_c)) {
          const auto bo = [&]() -> AlVal {
            if (rn == int64_t{29}) {
              return fp_off;
            } else if (rn == int64_t{31}) {
              return sp_off;
            } else {
              return al_get(stk_in, rn);
            }
          }();
          return std::make_tuple(tc0, al_put(stk0, rd, al_fx_add(bo, delta)), unk0, ctop0, ccand0, crec0);
        } else {
          return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
        }
      } else if (!((xav_a64_gpr_val_read_mask(ins) & pm) == int64_t{0})) {
        return std::make_tuple(tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0);
      } else {
        return std::make_tuple(tc0, stk0, unk0, ctop0, ccand0, crec0);
      }
    } else {
      const auto pm = (xav_a64_all_ptr_mask(st) | xav_bit(int64_t{31}));
      const auto reads_ptr = (!((xav_a64_gpr_val_read_mask(ins) & pm) == int64_t{0}));
      return std::make_tuple(tc0, stk0, (unk0 | al_if(al_truthy(reads_ptr), [&]() { return (wmask & int64_t{2147483647}); }, [&]() { return xav_a64_link_taint_mask(ins, st, wmask, t2_in_b); })), ctop0, ccand0, crec0);
    }
  }
}

/// Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
/// moving `x27` and `x26`, so `bl`/`blr` count as writing both.
// local
[[nodiscard]] int64_t xav_a64_hp_wmask(std::vector<AlVal> ins, int64_t wmask) {
  if (al_eq(al_head(ins), al_sym("bl")) || al_eq(al_head(ins), al_sym("blr"))) {
    return (wmask | (xav_bit(int64_t{27}) | xav_bit(int64_t{26})));
  } else {
    return wmask;
  }
}

/// Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step).
// local
[[nodiscard]] XaiIntIntMap xav_a64_step_hp_pre(std::vector<AlVal> ins, XaiIntIntMap hp_pre, XaiIntIntMap consts, XaiIntIntMap ubnds, int64_t um, int64_t wmask) {
  const auto op = al_head(ins);
  if ((al_len(hp_pre) == int64_t{0}) &&
    (!(al_eq(op, al_sym("add-i")) ||
      al_eq(op, al_sym("add-i12")) ||
      al_eq(op, al_sym("add-r")) ||
      al_eq(op, al_sym("add-ext")) ||
      al_eq(op, al_sym("ubfm")) ||
      (al_eq(op, al_sym("and-bm")) &&
        al_equal(xav_i3(ins), int64_t{61}) &&
        al_equal(xav_i4(ins), int64_t{60}))))) {
    return hp_pre;
  } else {
    return xav_a64_hp_pre_step(ins, hp_pre, consts, ubnds, um, wmask);
  }
}

/// True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
/// `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
/// whose tagged address `+ 4` is a real closure value.
// local
[[nodiscard]] bool xav_a64_clo_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    ((al_truthy(xav_str_starts_with_p(lbl, "rt_clo_")) &&
        (!(al_equal(lbl, "rt_clo_name"))) &&
        (!(al_equal(lbl, "rt_clo_name_in_table")))) ||
      al_truthy(xav_str_starts_with_p(lbl, "rt_acr_clo_")) ||
      al_truthy(xav_sclo_lbl_p(lbl))));
}

/// Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
/// an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
/// `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
// local
[[nodiscard]] int64_t xav_a64_clo_disp_kind(auto lbl) {
  if (!al_is_str(lbl)) {
    return int64_t{0};
  } else if (al_equal(lbl, "rt_call_clo") ||
    al_equal(lbl, "rt_call_clo_vec") ||
    al_equal(lbl, "rt_call_clo_task") ||
    al_equal(lbl, "rt_call_clo_task_vec")) {
    return int64_t{1};
  } else if (al_equal(lbl, "rt_b_funcall") || al_equal(lbl, "rt_b_apply")) {
    return int64_t{2};
  } else {
    return int64_t{0};
  }
}

/// Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
/// from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
// local
[[nodiscard]] int64_t xav_a64_fn_entry_mark() {
  return int64_t{-1152921504606846973LL};
}

/// Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
/// closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
/// the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
// local
[[nodiscard]] int64_t xav_a64_env_entry_mark() {
  return int64_t{-1152921504606846972LL};
}

/// Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
/// from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
// local
[[nodiscard]] int64_t xav_a64_disp_mark(int64_t k) {
  return al_fx_add(int64_t{-1152921504606846973LL}, al_fx_mul(int64_t{2}, k));
}

/// Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
/// direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
/// trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
// local
[[nodiscard]] int64_t xav_a64_code_addr_mark(auto lbl, XaiStrSet fn_entries, bool strict_p) {
  if (!al_is_str(lbl)) {
    return int64_t{0};
  } else if (xav_a64_trap_lbl_p(lbl) ||
    al_truthy(xav_str_starts_with_p(lbl, "rt_tail_guard")) ||
    al_equal(lbl, "rt_alloc_clo") ||
    al_equal(lbl, "rt_arena_unwind_to")) {
    return int64_t{0};
  } else if (!(al_equal(xav_a64_target_policy_err(lbl, fn_entries, strict_p, "", int64_t{0}), ""))) {
    return int64_t{0};
  } else if (xav_a64_clo_disp_kind(lbl) > int64_t{0}) {
    return xav_a64_disp_mark(xav_a64_clo_disp_kind(lbl));
  } else if (al_truthy(xav_rt_variadic_name_p(lbl))) {
    return int64_t{0};
  } else if (al_truthy(xav_a64_env_fn_p(lbl, fn_entries))) {
    return xav_a64_env_entry_mark();
  } else {
    return xav_a64_fn_entry_mark();
  }
}

/// `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
/// deletions do not depend on the visiting order, so no sorted key list is built).
// local
[[nodiscard]] XaiIntIntMap xav_a64_del_overlap(XaiIntIntMap m, int64_t lo, int64_t hi) {
  if (al_len(m) == int64_t{0}) {
    return m;
  } else {
    return al_map_fold([=](XaiIntIntMap acc, int64_t k, [[maybe_unused]] auto _v) -> XaiIntIntMap {
      if ((k < hi) && (al_fx_add(k, int64_t{8}) > lo)) {
        return al_del(acc, k);
      } else {
        return acc;
      }
    }, m, m);
  }
}

/// `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
/// overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
/// taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
// local
[[nodiscard]] XaiIntIntMap xav_a64_del_below(XaiIntIntMap m, int64_t lim) {
  return al_map_fold([=](XaiIntIntMap acc, int64_t k, int64_t v) -> XaiIntIntMap {
    if (k >= lim) {
      return acc;
    } else if ((v & int64_t{6}) == int64_t{0}) {
      return al_del(acc, k);
    } else if ((v & int64_t{1}) == int64_t{0}) {
      return acc;
    } else {
      return al_put(acc, k, (v & int64_t{6}));
    }
  }, m, m);
}

/// True when GPR `r` (0..30) is closure-eligible in mask `em`.
// local
[[nodiscard]] bool xav_a64_elig_reg_p(auto r, int64_t em) {
  return (al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{31}) &&
    (!((em & xav_bit(r)) == int64_t{0})));
}

/// True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
/// written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
/// (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
/// offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
// local
[[nodiscard]] bool xav_a64_load_elig_p(int64_t base, int64_t off, std::vector<AlVal> st) {
  const auto [is_stk, boff] = xav_a64_stk_base_off(base, st);
  if (al_truthy(is_stk)) {
    return ((al_map_get_or(al_at_c<23>(st), al_fx_add(boff, off), int64_t{0}) & int64_t{1}) == int64_t{1});
  } else {
    const auto [is_tc, toff] = xav_a64_tc_base_off(base, al_at_c<14>(st));
    if (al_truthy(is_tc)) {
      const auto w = al_fx_add(toff, off);
      return (((w & int64_t{7}) == int64_t{0}) &&
        ((al_map_get_or(al_at_c<24>(st), w, int64_t{0}) & int64_t{1}) == int64_t{0}) &&
        (!(al_has(al_at_c<24>(st), int64_t{-16}))) &&
        (((w >= int64_t{232}) && (w < int64_t{264})) ||
          ((w >= int64_t{512}) && (w < int64_t{8704}))));
    } else {
      const auto sa_raw = al_at_c<25>(st);
      const auto sa_all = ((sa_raw & int64_t{1073741823}) | al_shr(sa_raw, int64_t{30}));
      return ((base < int64_t{31}) &&
        (!(base == int64_t{26})) &&
        (!(base == int64_t{27})) &&
        (((sa_all | xav_a64_all_ptr_mask(st)) & xav_bit(base)) == int64_t{0}));
    }
  }
}

/// True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
/// TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
// local
[[nodiscard]] bool xav_a64_heap_index_p(int64_t x, std::vector<AlVal> st) {
  return ((x == int64_t{31}) ||
    al_truthy([&]() -> AlVal {
      const auto sa_raw = al_at_c<25>(st);
      const auto sa_all = ((sa_raw & int64_t{1073741823}) | al_shr(sa_raw, int64_t{30}));
      return ((!(x == int64_t{26})) &&
        (!(x == int64_t{27})) &&
        (!(xav_a64_frame_ptr_reg_p(x, st))) &&
        ((sa_all & xav_bit(x)) == int64_t{0}));
    }()));
}

/// Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
/// bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
/// 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
/// label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
/// whose low 3 bits are not 4; 0 for every other op.
// local
[[nodiscard]] int64_t xav_a64_elig_gen(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t rbit, XaiIntIntMap nconsts) {
  const auto op = al_head(ins);
  const auto em = al_at_c<22>(st);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr"))) {
    return int64_t{255};
  } else if (al_equal(xar_case_k, al_sym("cset"))) {
    return rbit;
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk"))) {
    const auto rd = xav_i1(ins);
    if (al_has(nconsts, rd) &&
      (al_get(nconsts, rd) >= int64_t{0}) &&
      (!((al_get(nconsts, rd) & int64_t{7}) == int64_t{4}))) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    if (xav_a64_elig_reg_p(xav_i2(ins), em)) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("csel"))) {
    if (xav_a64_elig_reg_p(xav_i2(ins), em) && xav_a64_elig_reg_p(xav_i3(ins), em)) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
    if (xav_a64_load_elig_p(xav_i2(ins), xav_i3(ins), st)) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldaxr-x"))) {
    if (xav_a64_load_elig_p(xav_i2(ins), int64_t{0}, st)) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldr-rx"))) {
    const auto b = xav_i2(ins);
    const auto x = xav_i3(ins);
    if ((!(b == int64_t{31})) &&
      (!(b == int64_t{29})) &&
      (!(b == int64_t{28})) &&
      (!(al_has(al_at_c<14>(st), b))) &&
      (!(al_has(al_at_c<15>(st), b))) &&
      xav_a64_heap_index_p(x, st) &&
      xav_a64_load_elig_p(b, int64_t{0}, st)) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    const auto r1 = xav_i1(ins);
    const auto r2 = xav_i2(ins);
    const auto b = xav_i3(ins);
    const auto off = al_if(al_eq(op, al_sym("ldp-post")), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(int64_t{8}, xav_i4(ins)); });
    return (al_if(((r1 < int64_t{31}) && xav_a64_load_elig_p(b, off, st)), [&]() { return xav_bit(r1); }, [&]() { return int64_t{0}; }) | al_if(((r2 < int64_t{31}) && xav_a64_load_elig_p(b, al_fx_add(off, int64_t{8}), st)), [&]() { return xav_bit(r2); }, [&]() { return int64_t{0}; }));
  } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    if (xav_a64_clo_lbl_p(xav_i2(ins)) && (xav_i3(ins) == int64_t{4})) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    if (xav_a64_value_cell_lbl_p(xav_i2(ins))) {
      return rbit;
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op.
// local
[[nodiscard]] int64_t xav_a64_load_addr_mask(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return xav_a64_reg_bit(xav_i2(ins), false);
  } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return (xav_a64_reg_bit(xav_i2(ins), false) | xav_a64_reg_bit(xav_i3(ins), false));
  } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    return xav_a64_reg_bit(xav_i3(ins), false);
  } else {
    return int64_t{-1};
  }
}

/// Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
/// of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
// local
[[nodiscard]] int64_t xav_a64_step_ftop(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask) {
  const auto op = al_head(ins);
  const auto f0 = (al_at_c<27>(st) & ((wmask & int64_t{2147483647}) ^ int64_t{2147483647}));
  const auto rd = al_if((al_is_pair(al_tail(ins)) && al_truthy(fixnump(xav_i1(ins)))), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
  if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr")) || xav_a64_top_store_p(ins, st)) {
    return int64_t{0};
  } else if ((rd < int64_t{0}) || (rd >= int64_t{31})) {
    return f0;
  } else if (al_eq(op, al_sym("mov-rr")) &&
    (xav_i2(ins) < int64_t{31}) &&
    (!((al_at_c<27>(st) & xav_bit(xav_i2(ins))) == int64_t{0}))) {
    return (f0 | xav_bit(rd));
  } else if (al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) {
    const auto [is_tc, toff] = xav_a64_tc_base_off(xav_i2(ins), al_at_c<14>(st));
    if (al_truthy(is_tc) && (al_fx_add(toff, xav_i3(ins)) == int64_t{208})) {
      return (f0 | xav_bit(rd));
    } else {
      return f0;
    }
  } else {
    return f0;
  }
}

/// Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
/// 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
/// either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
/// eligibility (xav-a64-load-elig-p).
// local
[[nodiscard]] int64_t xav_a64_step_sa(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, int64_t csa, bool xstr_b) {
  const auto op = al_head(ins);
  const auto sa_raw = al_at_c<25>(st);
  const auto w30 = (wmask & int64_t{1073741823});
  if (w30 == int64_t{0}) {
    return sa_raw;
  } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    const auto keep = (w30 ^ int64_t{1073741823});
    const auto is_ind = (al_eq(op, al_sym("blr")) ||
      al_equal(xav_i1(ins), "rt_call_clo") ||
      al_equal(xav_i1(ins), "rt_b_funcall") ||
      al_equal(xav_i1(ins), "rt_b_apply"));
    const auto ind_hi = al_and(is_ind, [&]() -> AlVal { return ((csa & int64_t{2199023255552LL}) == int64_t{0}); });
    const auto g8 = (csa & int64_t{255});
    const auto x0_hi = (!((csa & int64_t{8796093022208LL}) == int64_t{0}));
    const auto x1_hi = (!((csa & int64_t{4398046511104LL}) == int64_t{0}));
    const auto hi_m = ((al_truthy(x0_hi) ? int64_t{1} : int64_t{0}) | (al_truthy(x1_hi) ? int64_t{2} : int64_t{0}));
    const auto lo = ((sa_raw & keep) | [&]() -> AlVal {
      if (al_truthy(ind_hi)) {
        return int64_t{0};
      } else if (al_truthy(is_ind)) {
        return g8;
      } else {
        return (g8 & (hi_m ^ int64_t{255}));
      }
    }());
    const auto hi = ((al_shr(sa_raw, int64_t{30}) & keep) | [&]() -> AlVal {
      if (al_truthy(ind_hi)) {
        return g8;
      } else if (al_truthy(is_ind)) {
        return int64_t{0};
      } else {
        return hi_m;
      }
    }());
    return (lo | al_shl(hi, int64_t{30}));
  } else if (al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-lbl-add"))) {
    const auto keep = (w30 ^ int64_t{1073741823});
    const auto lo = ((sa_raw & keep) | w30);
    const auto hi = (al_shr(sa_raw, int64_t{30}) & keep);
    return (lo | al_shl(hi, int64_t{30}));
  } else if ((sa_raw == int64_t{0}) &&
    (al_at_c<28>(st) == int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i"))) {
        return true;
      } else {
        return (xav_a64_load_addr_mask(ins) < int64_t{0});
      }
    }())) {
    return int64_t{0};
  } else {
    const auto keep = (w30 ^ int64_t{1073741823});
    const auto sa = (sa_raw & int64_t{1073741823});
    const auto hi = al_shr(sa_raw, int64_t{30});
    const auto sa0 = (sa & keep);
    const auto hi0 = (hi & keep);
    const auto lm = xav_a64_load_addr_mask(ins);
    if (xav_a64_fp_to_gpr_op_p(op)) {
      if ((al_at_c<28>(st) & xav_a64_fp_src_mask(ins)) == int64_t{0}) {
        return (sa0 | al_shl(hi0, int64_t{30}));
      } else {
        return ((sa0 | w30) | al_shl(hi0, int64_t{30}));
      }
    } else if (al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("ldp-post"))) {
      if ((sa_raw == int64_t{0}) &&
        (al_len(al_at_c<23>(st)) == int64_t{0}) &&
        (al_len(al_at_c<24>(st)) == int64_t{0}) &&
        al_eq(op, al_sym("ldp-off")) &&
        al_equal(xav_i3(ins), int64_t{29}) &&
        al_truthy(al_at_c<1>(st)) &&
        (al_fx_add(al_at_c<3>(st), al_fx_mul(int64_t{8}, xav_i4(ins))) >= al_at_c<0>(st))) {
        return int64_t{0};
      } else {
        return xav_a64_step_sa_ldp(ins, st, sa0, sa, hi0, hi, w30);
      }
    } else if (lm >= int64_t{0}) {
      const auto lm1 = al_if(xstr_b, [&]() { return (lm & (xav_a64_reg_bit(xav_i2(ins), false) ^ int64_t{2147483647})); }, [&]() { return lm; });
      const auto l_sa = al_or(
        (!((lm1 & sa) == int64_t{0})),
        [&]() -> AlVal {
          return ((!xstr_b) && xav_a64_load_reads_sa_p(ins, st));
        }
      );
      const auto l_hi = al_or(
        (!((lm1 & hi) == int64_t{0})),
        [&]() -> AlVal {
          return al_and(
            (!xstr_b),
            [&]() -> AlVal {
              return al_and(
                (al_len(al_at_c<23>(st)) > int64_t{0}),
                [&]() -> AlVal {
                  return xav_a64_load_reads_hi_p(ins, st);
                }
              );
            }
          );
        }
      );
      return (al_if(al_truthy(l_sa), [&]() { return (sa0 | w30); }, [&]() { return sa0; }) | al_shl(al_if(al_truthy(l_hi), [&]() { return (hi0 | w30); }, [&]() { return hi0; }), int64_t{30}));
    } else if (al_eq(op, al_sym("and-bm")) &&
      (xav_i4(ins) <= int64_t{15}) &&
      ((al_fx_add(xav_i4(ins), (al_fx_sub(int64_t{64}, xav_i3(ins)) & int64_t{63})) < int64_t{16}) ||
        (xav_i3(ins) == int64_t{61}))) {
      return (sa0 | al_shl(hi0, int64_t{30}));
    } else {
      const auto rm = xav_a64_gpr_val_read_mask(ins);
      const auto nlo = al_if(((rm & sa) == int64_t{0}), [&]() { return sa0; }, [&]() { return (sa0 | w30); });
      const auto nhi = al_if(((rm & hi) == int64_t{0}), [&]() { return hi0; }, [&]() { return (hi0 | w30); });
      return (nlo | al_shl(nhi, int64_t{30}));
    }
  }
}

/// True when `op` moves or converts an FP/SIMD register into a GPR.
// local
[[nodiscard]] bool xav_a64_fp_to_gpr_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return true;
  } else {
    return false;
  }
}

/// True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
/// stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
/// frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
// local
[[nodiscard]] bool xav_a64_load_reads_sa_p(std::vector<AlVal> ins, std::vector<AlVal> st) {
  const auto op = al_head(ins);
  const auto w = xav_a64_load_width(op);
  const auto di = xav_a64_dyn_index(ins);
  if (w == int64_t{0}) {
    return false;
  } else if (di >= int64_t{0}) {
    const auto b = xav_i2(ins);
    return ((b == int64_t{31}) ||
      xav_a64_frame_ptr_reg_p(b, st) ||
      ((di < int64_t{31}) && xav_a64_frame_ptr_reg_p(di, st)));
  } else {
    const auto b = [&]() -> AlVal {
      if (al_eq(op, al_sym("ldp-off")) ||
        al_eq(op, al_sym("ldp-post")) ||
        al_eq(op, al_sym("ldp-d-off")) ||
        al_eq(op, al_sym("ldp-q-off"))) {
        return xav_i3(ins);
      } else {
        return xav_i2(ins);
      }
    }();
    const auto off = xav_a64_load_off(ins);
    const auto [is_stk, boff] = xav_a64_stk_base_off(b, st);
    if (al_truthy(is_stk)) {
      const auto lo = al_fx_add(boff, off);
      return ((lo < al_at_c<0>(st)) ||
        al_truthy(xav_a64_word_bit_overlap_p(al_at_c<23>(st), lo, al_fx_add(lo, w), int64_t{2})));
    } else {
      const auto [is_tc, toff] = xav_a64_tc_base_off(b, al_at_c<14>(st));
      return (al_truthy(is_tc) &&
        al_truthy([&]() -> AlVal {
          const auto lo = al_fx_add(toff, off);
          return al_or(
            xav_a64_word_bit_overlap_p(al_at_c<24>(st), lo, al_fx_add(lo, w), int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_has(al_at_c<24>(st), int64_t{-16}),
                [&]() -> AlVal {
                  return xav_a64_tc_wr_overlap_p(lo, al_fx_add(lo, w));
                }
              );
            }
          );
        }()));
    }
  }
}

/// Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
/// (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
// local
[[nodiscard]] int64_t xav_a64_word_src(std::vector<AlVal> ins, int64_t w, int64_t elo) {
  const auto op = al_head(ins);
  if (!((elo & int64_t{7}) == int64_t{0})) {
    return int64_t{-1};
  } else if ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) && (w == elo)) {
    return xav_i1(ins);
  } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("stp-pre"))) && (w == elo)) {
    return xav_i1(ins);
  } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("stp-pre"))) &&
    (w == al_fx_add(elo, int64_t{8}))) {
    return xav_i2(ins);
  } else {
    return int64_t{-1};
  }
}

/// True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair).
// local
[[nodiscard]] bool xav_a64_store_data_sa_p(std::vector<AlVal> ins, int64_t sa) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b"))) {
    return (!((sa & xav_a64_reg_bit(xav_i1(ins), false)) == int64_t{0}));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
    return (!((sa & (xav_a64_reg_bit(xav_i1(ins), false) | xav_a64_reg_bit(xav_i2(ins), false))) == int64_t{0}));
  } else {
    return false;
  }
}

/// True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
/// which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
/// environment of a function that reads x9 (xav-sclo-err).
// local
[[nodiscard]] bool xav_a64_env_x9_ok_p(std::vector<AlVal> st) {
  return ((!((al_at_c<11>(st) & int64_t{512}) == int64_t{0})) &&
    ((al_at_c<25>(st) & int64_t{549755814400LL}) == int64_t{0}));
}

/// Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape).
// local
[[nodiscard]] std::string xav_a64_check_inst_policy(std::vector<AlVal> ins, std::vector<AlVal> st, XaiStrSet fn_entries, XaiStrSet local_lbls, bool strict_p, std::string fn_name, int64_t idx, std::vector<AlVal> ctx) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("bl"))) {
    const auto pe = xav_a64_target_policy_err(xav_i1(ins), fn_entries, strict_p, fn_name, idx);
    if (al_equal(pe, "")) {
      return xav_a64_sink_err(xav_i1(ins), st, fn_entries, ctx, fn_name, idx);
    } else {
      return pe;
    }
  } else if (al_eq(op, al_sym("blr"))) {
    const auto bad0 = (int64_t{255} & (xav_a64_all_ptr_mask(st) | al_at_c<33>(st)));
    const auto am = [&]() -> AlVal {
      if ((!(bad0 == int64_t{0})) || (!(al_at_c<4>(al_at_c<9>(ctx)) == int64_t{0}))) {
        return xav_env_a_clo_use(
          al_at_c<3>(ctx),
          al_fx_sub(idx, int64_t{1}),
          int64_t{32},
          xav_i1(ins),
          true
        );
      } else {
        return int64_t{0};
      }
    }();
    const auto bad = (bad0 & am);
    if ((al_at_c<12>(st) & xav_bit(xav_i1(ins))) == int64_t{0}) {
      return al_cat(fn_name, "@", al_str(idx), ": unvalidated indirect call blr x", al_str(xav_i1(ins)));
    } else if ((al_at_c<11>(st) & xav_bit(int64_t{9})) == int64_t{0}) {
      return al_cat(fn_name, "@", al_str(idx), ": closure call blr x", al_str(xav_i1(ins)), " without a guarded closure environment in x9");
    } else if (!(xav_a64_env_wr_p(st, xav_i1(ins)))) {
      return al_cat(fn_name, "@", al_str(idx), ": closure call blr x", al_str(xav_i1(ins)), " with the code word of a guarded closure", " other than the closure environment x9 (mixed closure code word and environment)");
    } else if (!(bad == int64_t{0})) {
      return al_cat(fn_name, "@", al_str(idx), ": frame/stack/TC pointer passed in x", al_str(xav_first_bit_loop(bad, int64_t{0})), " to closure call blr");
    } else {
      return xav_a64_sa_ind_store_err(st, ctx, am, fn_name, idx, "closure call blr");
    }
  } else if (al_eq(op, al_sym("adr-lbl")) || al_eq(op, al_sym("adr-lbl-add"))) {
    return xav_a64_adr_policy_err(xav_i2(ins), fn_entries, local_lbls, strict_p, fn_name, idx);
  } else if (al_eq(op, al_sym("adr-ldr-x"))) {
    return xav_a64_adr_ldr_policy_err(xav_i2(ins), fn_entries, fn_name, idx);
  } else if (al_eq(op, al_sym("adr-str-x"))) {
    const auto glbl = xav_i3(ins);
    if (!(al_is_str(glbl) &&
      (al_truthy(xav_str_starts_with_p(glbl, "xglb_")) ||
        al_truthy(xav_str_starts_with_p(glbl, "xpc_"))))) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-str-x to non-global/counter label: ", al_str(glbl));
    } else if (!((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at_c<33>(st))) == int64_t{0})) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden adr-str-x escaping TC/frame/stack pointer to global: ", glbl);
    } else {
      return "";
    }
  } else if (al_eq(op, al_sym("fmov-dx")) ||
    al_eq(op, al_sym("fmov-sx")) ||
    al_eq(op, al_sym("scvtf-dx")) ||
    al_eq(op, al_sym("v-dup-gpr"))) {
    if (!((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at_c<33>(st))) == int64_t{0})) {
      return al_cat(fn_name, "@", al_str(idx), ": forbidden move of TC/frame/stack pointer into FP/SIMD register");
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
/// if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
// local
[[nodiscard]] std::tuple<int64_t, int64_t> xav_a64_step_x9_save(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, int64_t nsp, int64_t f1) {
  const auto x9s = al_at_c<21>(st);
  if (al_eq(al_head(ins), al_sym("stp-pre")) &&
    al_equal(ins, sexp(al_sym("stp-pre"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
    (!((f1 & int64_t{2}) == int64_t{0}))) {
    return std::make_tuple((f1 | int64_t{4}), nsp);
  } else if (al_eq(al_head(ins), al_sym("ldp-post")) &&
    al_equal(ins, sexp(al_sym("ldp-post"), int64_t{9}, int64_t{30}, int64_t{31}, int64_t{2})) &&
    (!((f1 & int64_t{4}) == int64_t{0})) &&
    (x9s < int64_t{0}) &&
    (al_at_c<0>(st) == x9s)) {
    return std::make_tuple(((f1 & (int64_t{4} ^ int64_t{67108863})) | int64_t{2}), int64_t{0});
  } else {
    const auto f_w9 = al_if((!((wmask & xav_bit(int64_t{9})) == int64_t{0})), [&]() { return (f1 & (int64_t{2} ^ int64_t{67108863})); }, [&]() { return f1; });
    const auto clob = [&]() -> AlVal {
      if (x9s >= int64_t{0}) {
        return nullptr;
      } else {
        return al_or(
          (nsp > x9s),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
              if (!al_truthy(is_st)) {
                return nullptr;
              } else {
                const auto [is_stk, boff] = xav_a64_stk_base_off(base, st);
                return al_and(
                  is_stk,
                  [&]() -> AlVal {
                    return ((al_fx_add(boff, lo) < al_fx_add(x9s, int64_t{16})) && (al_fx_add(boff, hi) > x9s));
                  }
                );
              }
            }();
          }
        );
      }
    }();
    if (al_truthy(clob)) {
      return std::make_tuple((f_w9 & (int64_t{4} ^ int64_t{67108863})), int64_t{0});
    } else {
      return std::make_tuple(f_w9, x9s);
    }
  }
}

/// Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
/// loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
// local
[[nodiscard]] std::tuple<int64_t, int64_t, int64_t> xav_a64_step_clo(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, XaiIntIntMap nconsts) {
  const auto op = al_head(ins);
  const auto keep = (wmask ^ int64_t{2147483647});
  const auto rd = al_if((al_is_pair(al_tail(ins)) && al_truthy(fixnump(xav_i1(ins)))), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
  const auto rbit = al_if(((rd >= int64_t{0}) && (rd < int64_t{31}) && (!((wmask & xav_bit(rd)) == int64_t{0}))), [&]() { return xav_bit(rd); }, [&]() { return int64_t{0}; });
  const auto clo0 = (al_at_c<11>(st) & keep);
  const auto clofn0 = (al_at_c<12>(st) & keep);
  return std::make_tuple([&]() -> AlVal {
    if (al_eq(op, al_sym("mov-rr")) &&
      (rbit > int64_t{0}) &&
      (xav_i2(ins) < int64_t{31}) &&
      (!((al_at_c<11>(st) & xav_bit(xav_i2(ins))) == int64_t{0}))) {
      return (clo0 | rbit);
    } else if (al_eq(op, al_sym("adr-lbl-add")) &&
      (rbit > int64_t{0}) &&
      xav_a64_clo_lbl_p(xav_i2(ins)) &&
      (xav_i3(ins) == int64_t{4})) {
      return (clo0 | rbit);
    } else {
      return clo0;
    }
  }(), [&]() -> AlVal {
    if (al_eq(op, al_sym("ldur-x")) &&
      (rbit > int64_t{0}) &&
      (xav_i3(ins) == int64_t{4}) &&
      (!((al_at_c<11>(st) & xav_bit(xav_i2(ins))) == int64_t{0})) &&
      (((xav_a64_all_ptr_mask(st) | al_at_c<33>(st)) & xav_bit(xav_i2(ins))) == int64_t{0})) {
      return (clofn0 | rbit);
    } else {
      return clofn0;
    }
  }(), ((al_at_c<22>(st) & keep) | (xav_a64_elig_gen(ins, st, rbit, nconsts) & wmask)));
}

/// True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28).
// local
[[nodiscard]] bool xav_a64_env_x9_p(int64_t e, auto s) {
  return (al_truthy(fixnump(s)) &&
    (s >= int64_t{0}) &&
    (s < int64_t{29}) &&
    ((s == int64_t{9}) || (!((e & xav_bit(s)) == int64_t{0}))));
}

/// Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
/// write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
/// or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
/// code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
/// a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
/// EN survives exactly while x9 keeps its value.
// local
[[nodiscard]] int64_t xav_a64_step_env(std::vector<AlVal> ins, std::vector<AlVal> st, int64_t wmask, int64_t nclofn) {
  const auto ew = al_at_c<30>(st);
  if ((wmask & int64_t{1073741823}) == int64_t{0}) {
    return (ew & (int64_t{288230376151711744LL} | (int64_t{536870911} | al_shl((nclofn & int64_t{536870911}), int64_t{29}))));
  } else {
    const auto op = al_head(ins);
    const auto en = (ew & int64_t{288230376151711744LL});
    const auto q = (ew & int64_t{536870911});
    const auto wr = (al_shr(ew, int64_t{29}) & int64_t{536870911});
    const auto keep = ((wmask ^ int64_t{-1}) & int64_t{536870911});
    const auto q1 = (q & keep);
    const auto wr1 = ((wr & keep) & nclofn);
    const auto mv = al_eq(op, al_sym("mov-rr"));
    const auto d = al_if(al_is_pair(al_tail(ins)), [&]() { return xav_i1(ins); }, [&]() { return int64_t{-1}; });
    const auto s = al_if(((al_truthy(mv) || al_eq(op, al_sym("ldur-x"))) && al_is_pair(al_tail(al_tail(ins)))), [&]() { return xav_i2(ins); }, [&]() { return int64_t{-1}; });
    const auto s_x9 = xav_a64_env_x9_p(q, s);
    if (!((wmask & int64_t{512}) == int64_t{0})) {
      if (al_truthy(mv) && al_equal(d, int64_t{9}) && al_truthy(s_x9)) {
        return (en | (q | al_shl((wr & nclofn), int64_t{29})));
      } else if (al_truthy(mv) &&
        al_equal(d, int64_t{9}) &&
        al_truthy(fixnump(s)) &&
        (s >= int64_t{0}) &&
        (s < int64_t{29})) {
        return xav_bit(s);
      } else {
        return int64_t{0};
      }
    } else if (al_truthy(mv) &&
      al_truthy(s_x9) &&
      al_truthy(fixnump(d)) &&
      (d >= int64_t{0}) &&
      (d < int64_t{29})) {
      return (en | ((q1 | xav_bit(d)) | al_shl(wr1, int64_t{29})));
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_truthy(s_x9) &&
      al_equal(xav_i3(ins), int64_t{4}) &&
      al_truthy(fixnump(d)) &&
      (d >= int64_t{0}) &&
      (d < int64_t{29})) {
      return (en | (q1 | al_shl(((wr1 | xav_bit(d)) & nclofn), int64_t{29})));
    } else {
      return (en | (q1 | al_shl(wr1, int64_t{29})));
    }
  }
}

/// True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30).
// local
[[nodiscard]] bool xav_a64_env_wr_p(std::vector<AlVal> st, auto r) {
  return (al_truthy(fixnump(r)) &&
    (r >= int64_t{0}) &&
    (r < int64_t{29}) &&
    (!((al_shr(al_at_c<30>(st), int64_t{29}) & xav_bit(r)) == int64_t{0})));
}

/// Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_step_inst(std::vector<AlVal> ins, std::vector<AlVal> st, XaiStrSet fn_entries, XaiStrSet local_lbls, bool strict_p, std::string fn_name, int64_t idx, bool next_brk, bool in_pat, int64_t t2_in_b, std::vector<AlVal> ctx) {
  const auto op = al_head(ins);
  const auto wmask = xav_a64_gpr_write_mask(ins);
  const auto w30 = (wmask & int64_t{1073741823});
  const auto is_call = (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr")));
  const auto nonst_gpr = ((!(w30 == int64_t{0})) &&
    (!al_truthy(is_call)) &&
    (!(al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
        return true;
      } else {
        return nullptr;
      }
    }()))));
  const auto pure_alu = al_and(
    nonst_gpr,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv"))) {
          return true;
        } else {
          return nullptr;
        }
      }();
    }
  );
  const auto e_st = al_if(al_truthy(nonst_gpr), [&]() { return ""; }, [&]() { return xav_a64_check_store(ins, st, strict_p, fn_name, idx, in_pat, al_at_c<10>(ctx)); });
  if (!(al_equal(e_st, ""))) {
    return std::make_tuple(false, st, e_st);
  } else {
    const auto [e_res, nhp_rem] = [&]() -> std::tuple<AlVal, AlVal> {
      if (((wmask & int64_t{470024192}) == int64_t{0}) && (!al_truthy(is_call))) {
        return std::make_tuple("", al_at_c<10>(st));
      } else {
        return xav_a64_check_reserved_writes(ins, st, wmask, strict_p, fn_name, idx);
      }
    }();
    const auto e_pol = [&]() -> AlVal {
      if (!(al_equal(e_res, ""))) {
        return e_res;
      } else if (al_truthy(pure_alu)) {
        return "";
      } else {
        return xav_a64_inst_policy_err(
          ins,
          st,
          fn_entries,
          local_lbls,
          strict_p,
          fn_name,
          idx,
          t2_in_b,
          ctx
        );
      }
    }();
    if (!(al_equal(e_pol, ""))) {
      return std::make_tuple(false, st, e_pol);
    } else {
      const auto [okf, nsp, nfr, nfps, nfpo, ef] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
        if (((wmask & int64_t{1610612736}) == int64_t{0}) &&
          (!(al_eq(op, al_sym("stp-pre")) || al_eq(op, al_sym("ldp-post")) || al_truthy(is_call))) &&
          (!(al_is_pair(al_tail(ins)) && al_equal(xav_i1(ins), int64_t{31})))) {
          return std::make_tuple(true, al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st), al_at_c<3>(st), "");
        } else {
          return xav_a64_step_frame(ins, st, wmask, fn_name, idx, next_brk);
        }
      }();
      if (!al_truthy(okf)) {
        return std::make_tuple(false, st, ef);
      } else {
        const auto [ndirty0, nsaves0] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(nonst_gpr) && ((wmask & int64_t{66584576}) == int64_t{0})) {
            return std::make_tuple(al_at_c<4>(st), al_at_c<5>(st));
          } else {
            return xav_a64_step_cs(ins, st, wmask);
          }
        }();
        const auto [ndirty, nsaves1] = [&]() -> std::tuple<AlVal, AlVal> {
          if (!(w30 == int64_t{0})) {
            return std::make_tuple(ndirty0, nsaves0);
          } else {
            return xav_a64_step_cs_fp(ins, st, ndirty0, nsaves0);
          }
        }();
        const auto nsaves = al_if((al_truthy(al_at_c<2>(st)) && (!al_truthy(nfps))), [&]() { return AlMap{}; }, [&]() { return nsaves1; });
        const auto [nub, num] = [&]() -> std::tuple<AlVal, AlVal> {
          if (((wmask & int64_t{2147483647}) == int64_t{0}) ||
            ((al_at_c<7>(st) == int64_t{0}) &&
              al_truthy([&]() -> AlVal {
                const auto xar_case_k = op;
                if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
                  return true;
                } else {
                  return nullptr;
                }
              }()))) {
            return std::make_tuple(al_at_c<6>(st), al_at_c<7>(st));
          } else {
            return xav_a64_step_ubnds(ins, al_at_c<6>(st), al_at_c<7>(st), wmask);
          }
        }();
        const auto [ntc, nstk, nunk, nctop, nccand, ncrec] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
          if ((nsp == al_at_c<0>(st)) &&
            al_eq(nfr, al_at_c<1>(st)) &&
            (nfpo == al_at_c<3>(st)) &&
            (((wmask & int64_t{2147483647}) == int64_t{0}) ||
              ((al_len(al_at_c<14>(st)) == int64_t{0}) &&
                (al_len(al_at_c<15>(st)) == int64_t{0}) &&
                (al_at_c<16>(st) == int64_t{0}) &&
                (al_at_c<17>(st) == int64_t{0}) &&
                (al_at_c<18>(st) == int64_t{0}) &&
                (al_at_c<19>(st) == int64_t{0}) &&
                al_truthy([&]() -> AlVal {
                  const auto xar_case_k = op;
                  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
                    return true;
                  } else {
                    return nullptr;
                  }
                }())))) {
            return std::make_tuple(al_at_c<14>(st), al_at_c<15>(st), al_at_c<16>(st), al_at_c<17>(st), al_at_c<18>(st), al_at_c<19>(st));
          } else {
            return xav_a64_step_ptrs(ins, st, wmask, al_truthy(nfr), nsp, nfpo, t2_in_b);
          }
        }();
        const auto nconsts0 = [&]() -> AlVal {
          if (((wmask & int64_t{2147483647}) == int64_t{0}) ||
            ((al_len(al_at_c<13>(st)) == int64_t{0}) &&
              (!(al_eq(op, al_sym("movz")) ||
                al_eq(op, al_sym("movn")) ||
                al_eq(op, al_sym("adr-lbl")) ||
                al_eq(op, al_sym("adr-lbl-add")))))) {
            return al_at_c<13>(st);
          } else {
            return xav_a64_step_consts(
              ins,
              al_at_c<13>(st),
              wmask,
              fn_entries,
              strict_p,
              fn_name,
              al_has(al_at_c<7>(al_at_c<9>(ctx)), fn_name),
              al_at_c<9>(al_at_c<9>(ctx))
            );
          }
        }();
        const auto nconsts1 = al_if((!(al_has(nconsts0, int64_t{101}))), [&]() { return nconsts0; }, [&]() { return xav_a64_inval_disc_consts(nconsts0, ins, st, wmask, nsp); });
        const auto hwm = xav_a64_hp_wmask(ins, wmask);
        const auto nhp_pre = xav_a64_step_hp_pre(
          ins,
          al_at_c<8>(st),
          al_at_c<13>(st),
          al_at_c<6>(st),
          al_at_c<7>(st),
          hwm
        );
        const auto keep = (wmask ^ int64_t{2147483647});
        const auto hp_cand = al_if((!((hwm & (xav_bit(int64_t{27}) | xav_bit(int64_t{26}))) == int64_t{0})), [&]() { return int64_t{0}; }, [&]() { return (al_at_c<9>(st) & keep); });
        const auto f0 = (al_at_c<20>(st) & [&]() -> AlVal {
          if (al_truthy(is_call) ||
            ((al_eq(op, al_sym("str-x")) ||
                al_eq(op, al_sym("stur-x")) ||
                al_eq(op, al_sym("stp-off")) ||
                al_eq(op, al_sym("stp-pre"))) &&
              xav_a64_top_store_p(ins, st))) {
            return (int64_t{9} ^ int64_t{67108863});
          } else {
            return (int64_t{1} ^ int64_t{67108863});
          }
        }());
        const auto f0b = al_if((al_eq(op, al_sym("bl")) && al_equal(xav_i1(ins), "rt_alloc")), [&]() { return (f0 | int64_t{1}); }, [&]() { return f0; });
        const auto f1 = al_if(al_truthy(xav_a64_mv_flags_active_p(op, ins, f0b, is_call, ctx)), [&]() { return xav_a64_step_mv_flags(ins, st, f0b, wmask, al_at_c<4>(ctx), al_at_c<2>(ctx)); }, [&]() { return f0b; });
        const auto ncd = [&]() -> AlVal {
          if (al_truthy(is_call)) {
            return xav_a64_step_cd(ins, st, wmask, al_at_c<1>(ctx));
          } else if ((al_at_c<33>(st) == int64_t{0}) || ((wmask & int64_t{2147483647}) == int64_t{0})) {
            return al_at_c<33>(st);
          } else {
            return xav_a64_step_cd(ins, st, wmask, al_at_c<1>(ctx));
          }
        }();
        const auto nus = al_if((al_is_null(al_at_c<32>(st)) && (nsp == al_at_c<0>(st))), [&]() { return nullptr; }, [&]() { return xav_a64_step_us(ins, st, nsp); });
        const auto [clo_m, clofn_m, nelig] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if ((wmask & int64_t{2147483647}) == int64_t{0}) {
            return std::make_tuple(al_at_c<11>(st), al_at_c<12>(st), al_at_c<22>(st));
          } else if (al_truthy(pure_alu)) {
            return std::make_tuple((al_at_c<11>(st) & keep), (al_at_c<12>(st) & keep), (al_at_c<22>(st) & keep));
          } else {
            return xav_a64_step_clo(ins, st, wmask, nconsts1);
          }
        }();
        const auto csa = al_if(al_truthy(is_call), [&]() { return xav_a64_call_sa_pack(ins, st, ctx); }, [&]() { return int64_t{0}; });
        const auto [neslots, ntcf] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(nonst_gpr) && (nsp == al_at_c<0>(st))) {
            return std::make_tuple(al_at_c<23>(st), al_at_c<24>(st));
          } else {
            return xav_a64_step_words(ins, st, nsp, csa, al_at_c<8>(al_at_c<9>(ctx)));
          }
        }();
        const auto [f2, nx9s] = [&]() -> std::tuple<AlVal, AlVal> {
          if ((al_at_c<21>(st) >= int64_t{0}) &&
            ((wmask & int64_t{512}) == int64_t{0}) &&
            (!(al_eq(op, al_sym("stp-pre"))))) {
            return std::make_tuple(f1, al_at_c<21>(st));
          } else {
            return xav_a64_step_x9_save(ins, st, wmask, nsp, f1);
          }
        }();
        const auto f2b = al_if(al_truthy(is_call), [&]() { return ((f2 & (int64_t{33554432} ^ int64_t{67108863})) | ((!((csa & int64_t{2199023255552LL}) == int64_t{0})) ? int64_t{33554432} : int64_t{0})); }, [&]() { return f2; });
        const auto nconsts = [&]() -> AlVal {
          const auto nc1 = al_if(((!al_truthy(nonst_gpr)) && al_has(nconsts1, int64_t{4000})), [&]() { return xav_a64_consts_slot_inval(nconsts1, ins, st); }, [&]() { return nconsts1; });
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
            return xav_a64_step_consts_extra(op, ins, st, ctx, csa, nc1, idx);
          } else {
            return nc1;
          }
        }();
        const auto sa_zero = ((al_at_c<25>(st) == int64_t{0}) && (csa == int64_t{0}) && (al_at_c<28>(st) == int64_t{0}));
        const auto lw = [&]() -> AlVal {
          if (al_truthy(sa_zero) &&
            (!al_truthy(pure_alu)) &&
            (!(al_eq(op, al_sym("mov-rr")))) &&
            (!(al_eq(op, al_sym("add-i"))))) {
            return xav_a64_load_width(op);
          } else {
            return int64_t{0};
          }
        }();
        const auto nsa = [&]() -> AlVal {
          if (w30 == int64_t{0}) {
            return al_at_c<25>(st);
          } else if (al_truthy(sa_zero) &&
            (lw == int64_t{0}) &&
            (!(al_eq(op, al_sym("adr-lbl")))) &&
            (!(al_eq(op, al_sym("adr-lbl-add"))))) {
            return int64_t{0};
          } else {
            return xav_a64_step_sa(
              ins,
              st,
              wmask,
              csa,
              ((al_eq(op, al_sym("ldr-rb")) ||
                  al_eq(op, al_sym("ldr-rx")) ||
                  al_eq(op, al_sym("ldr-rw")) ||
                  al_eq(op, al_sym("ldr-rh"))) &&
                al_truthy(xav_a64_ro_load_ok_p(
                  ins,
                  al_map_get_or(al_at_c<13>(st), xav_i2(ins), int64_t{0}),
                  al_at_c<6>(st),
                  al_at_c<7>(st)
                )))
            );
          }
        }();
        const auto nfsa = al_if((al_truthy(sa_zero) && ((!(w30 == int64_t{0})) || (lw == int64_t{0}))), [&]() { return int64_t{0}; }, [&]() { return xav_a64_step_fsa(ins, st, csa); });
        const auto nst0 = xav_a64_mk_st(
          nsp,
          nfr,
          nfps,
          nfpo,
          ndirty,
          nsaves,
          nub,
          num,
          nhp_pre,
          hp_cand,
          nhp_rem,
          clo_m,
          clofn_m,
          nconsts,
          ntc,
          nstk,
          nunk,
          nctop,
          nccand,
          ncrec,
          f2b,
          nx9s,
          al_if((ncd == int64_t{0}), [&]() { return nelig; }, [&]() { return (nelig & (ncd ^ int64_t{2147483647})); }),
          neslots,
          ntcf,
          nsa,
          al_at_c<26>(st),
          [&]() -> AlVal {
            if ((al_at_c<27>(st) == int64_t{0}) &&
              (!(al_eq(op, al_sym("ldr-x")))) &&
              (!(al_eq(op, al_sym("ldur-x"))))) {
              return int64_t{0};
            } else {
              return xav_a64_step_ftop(ins, st, wmask);
            }
          }(),
          nfsa,
          [&]() -> AlVal {
            if ((al_at_c<29>(st) == int64_t{0}) &&
              (!(al_eq(op, al_sym("ldr-x")))) &&
              (!(al_eq(op, al_sym("ldur-x"))))) {
              return int64_t{0};
            } else {
              return xav_a64_step_fuel(ins, st, wmask);
            }
          }(),
          [&]() -> AlVal {
            if ((al_at_c<30>(st) == int64_t{0}) &&
              (!(al_eq(op, al_sym("mov-rr")))) &&
              (!(al_eq(op, al_sym("ldur-x"))))) {
              return int64_t{0};
            } else {
              return xav_a64_step_env(ins, st, wmask, clofn_m);
            }
          }(),
          al_at_c<31>(st),
          nus,
          ncd
        );
        return std::make_tuple(true, [&]() -> AlVal {
          if ((al_at_c<31>(st) == int64_t{0}) &&
            ((al_truthy(nonst_gpr) &&
                ((al_len(al_at_c<23>(st)) == int64_t{0}) ||
                  (!(al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x")))))) ||
              (!(al_truthy(is_call) ||
                al_eq(op, al_sym("str-x")) ||
                al_eq(op, al_sym("stur-x")) ||
                al_eq(op, al_sym("stp-off")) ||
                al_eq(op, al_sym("stp-pre")) ||
                ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) &&
                  (al_len(al_at_c<23>(st)) > int64_t{0})))))) {
            return nst0;
          } else {
            return xav_a64_step_post(ins, st, nst0, al_at_c<7>(ctx));
          }
        }(), "");
      }
    }
  }
}

/// Return true when AArch64 opcode `op` terminates a basic block.
// local
[[nodiscard]] bool xav_a64_term_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return false;
  }
}

/// Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_index_loop(std::vector<AlVal> insts, int64_t idx, int64_t cur_s, int64_t nb, bool prev_term, std::vector<AlVal> blks_rev, XaiStrIntMap l2b, XaiStrSet llbls) {
  if (al_list_empty(insts)) {
    const auto b2 = al_if((idx > cur_s), [&]() { return al_cons(al_cons(cur_s, idx), blks_rev); }, [&]() { return blks_rev; });
    return std::vector<AlVal>{al_reverse(b2), l2b, llbls};
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto is_lbl = al_eq(op, al_sym("lbl"));
    const auto split = al_and(
      (idx > cur_s),
      [&]() -> AlVal {
        return al_or(is_lbl, [&]() -> AlVal { return prev_term; });
      }
    );
    const auto blks1 = al_if(al_truthy(split), [&]() { return al_cons(al_cons(cur_s, idx), blks_rev); }, [&]() { return blks_rev; });
    const auto ns = (al_truthy(split) ? idx : cur_s);
    const auto nb1 = al_if(al_truthy(split), [&]() { return al_fx_add(nb, int64_t{1}); }, [&]() { return nb; });
    const auto lk = al_if(al_truthy(is_lbl), [&]() { return xav_lbl_key(xav_i1(ins)); }, [&]() { return nullptr; });
    const auto l2b1 = al_if(al_truthy(is_lbl), [&]() { return al_put(l2b, lk, nb1); }, [&]() { return l2b; });
    const auto ll1 = al_if(al_truthy(is_lbl), [&]() { return al_put(llbls, lk, true); }, [&]() { return llbls; });
    return xav_a64_index_loop(
      al_tail(insts),
      al_fx_add(idx, int64_t{1}),
      ns,
      nb1,
      xav_a64_term_op_p(op),
      blks1,
      l2b1,
      ll1
    );
  }
}

/// Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`).
// local
[[nodiscard]] std::string xav_a64_precheck_loop_opts(std::vector<AlVal> imap, int64_t i, int64_t n, bool prev_trap_bl, std::string fn_name, bool strict_p, bool allow_priv) {
  if (i >= n) {
    return "";
  } else {
    const auto ins = al_at(imap, i);
    const auto e = xav_a64_check_inst_op(ins, fn_name, i, prev_trap_bl, strict_p, allow_priv);
    if (!(al_equal(e, ""))) {
      return e;
    } else {
      const auto is_trap_bl = (al_is_pair(ins) && al_eq(al_head(ins), al_sym("bl")) && xav_a64_trap_lbl_p(xav_i1(ins)));
      return xav_a64_precheck_loop_opts(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        al_truthy(is_trap_bl),
        fn_name,
        strict_p,
        allow_priv
      );
    }
  }
}

/// Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint).
// local
[[nodiscard]] std::string xav_a64_precheck_loop(std::vector<AlVal> imap, int64_t i, int64_t n, bool prev_trap_bl, std::string fn_name, bool strict_p) {
  return xav_a64_precheck_loop_opts(imap, i, n, prev_trap_bl, fn_name, strict_p, false);
}

/// Clone an AArch64 34-slot abstract state vector for an edge refinement.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_clone(std::vector<AlVal> st) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    al_at_c<8>(st),
    al_at_c<9>(st),
    al_at_c<10>(st),
    al_at_c<11>(st),
    al_at_c<12>(st),
    al_at_c<13>(st),
    al_at_c<14>(st),
    al_at_c<15>(st),
    al_at_c<16>(st),
    al_at_c<17>(st),
    al_at_c<18>(st),
    al_at_c<19>(st),
    al_at_c<20>(st),
    al_at_c<21>(st),
    al_at_c<22>(st),
    al_at_c<23>(st),
    al_at_c<24>(st),
    al_at_c<25>(st),
    al_at_c<26>(st),
    al_at_c<27>(st),
    al_at_c<28>(st),
    al_at_c<29>(st),
    al_at_c<30>(st),
    al_at_c<31>(st),
    al_at_c<32>(st),
    al_at_c<33>(st),
  };
}

/// Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_with_ubnd_add(std::vector<AlVal> st, std::vector<AlVal> imap, int64_t s, int64_t i0, int64_t r, int64_t u) {
  const auto st1 = xav_a64_st_with_ubnd(st, r, u);
  if (i0 < al_fx_add(s, int64_t{2})) {
    return st1;
  } else {
    const auto p2 = al_at(imap, al_fx_sub(i0, int64_t{2}));
    if (al_eq(al_head(p2), al_sym("add-i")) &&
      al_equal(xav_i1(p2), r) &&
      al_truthy(fixnump(xav_i2(p2))) &&
      (xav_i2(p2) >= int64_t{0}) &&
      (xav_i2(p2) < int64_t{30}) &&
      (!(xav_i2(p2) == r)) &&
      al_truthy(fixnump(xav_i3(p2))) &&
      (xav_i3(p2) >= int64_t{1}) &&
      (xav_i3(p2) < u) &&
      (!((al_at_c<7>(st) & xav_bit(xav_i2(p2))) == int64_t{0}))) {
      return xav_a64_st_with_ubnd(st1, xav_i2(p2), al_fx_sub(u, xav_i3(p2)));
    } else {
      return st1;
    }
  }
}

/// Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_with_ubnd(std::vector<AlVal> st, int64_t r, int64_t u) {
  const auto [nu, nm] = xav_a64_ubnd_tighten(al_at_c<6>(st), al_at_c<7>(st), r, u);
  return al_put(al_put(xav_a64_st_clone(st), int64_t{6}, nu), int64_t{7}, nm);
}

/// `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
/// small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
/// `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_drop_sa(std::vector<AlVal> st, int64_t r) {
  const auto sa = al_at_c<25>(st);
  if ((!(sa == int64_t{0})) &&
    (r >= int64_t{0}) &&
    (r < int64_t{30}) &&
    (!((((sa & int64_t{1073741823}) | al_shr(sa, int64_t{30})) & xav_bit(r)) == int64_t{0}))) {
    const auto k = (xav_bit(r) ^ int64_t{1073741823});
    return al_put(xav_a64_st_clone(st), int64_t{25}, ((sa & k) | al_shl((al_shr(sa, int64_t{30}) & k), int64_t{30})));
  } else {
    return st;
  }
}

/// Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_set_bit(std::vector<AlVal> st, int64_t slot, int64_t bit) {
  const auto nv = xav_a64_st_clone(st);
  return al_put(nv, slot, (al_at(st, slot) | bit));
}

/// Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_promote_crec(std::vector<AlVal> st, int64_t r) {
  const auto b = xav_bit(r);
  const auto clr = (b ^ int64_t{2147483647});
  const auto nv = xav_a64_st_clone(st);
  return al_put(al_put(al_put(nv, int64_t{16}, (al_at_c<16>(st) & clr)), int64_t{18}, (al_at_c<18>(st) & clr)), int64_t{19}, (al_at_c<19>(st) | b));
}

/// Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_st_prove_hp(std::vector<AlVal> st, int64_t r) {
  const auto nv = xav_a64_st_set_bit(st, int64_t{9}, xav_bit(r));
  const auto d = al_map_get_or(al_at_c<8>(st), r, int64_t{0});
  if (d > al_at_c<10>(st)) {
    return al_put(nv, int64_t{10}, d);
  } else {
    return nv;
  }
}

/// Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`.
// local
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>> xav_a64_refine_branch(std::vector<AlVal> imap, int64_t s, int64_t e, std::vector<AlVal> st) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  const auto ins0 = al_at(imap, i0);
  const auto op0 = al_head(ins0);
  if (al_eq(op0, al_sym("cbz"))) {
    const auto r = xav_i1(ins0);
    const auto st_t0 = xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, int64_t{1}), r);
    const auto st_t = al_if(((r < int64_t{31}) && (!((al_at_c<27>(st) & xav_bit(r)) == int64_t{0}))), [&]() { return al_put(st_t0, int64_t{20}, (al_at_c<20>(st_t0) | int64_t{8})); }, [&]() { return st_t0; });
    const auto is_catch = ((r == int64_t{9}) && (!((al_at_c<17>(st) & xav_bit(int64_t{9})) == int64_t{0})));
    const auto st_f0 = al_if(al_truthy(is_catch), [&]() { return xav_a64_st_set_bit(st, int64_t{20}, int64_t{2}); }, [&]() { return st; });
    const auto wr = [&]() -> AlVal {
      if ((r == int64_t{0}) &&
        (i0 >= al_fx_add(s, int64_t{2})) &&
        al_eq(al_head(al_at(imap, al_fx_sub(i0, int64_t{1}))), al_sym("bl"))) {
        return xav_a64_sa_bl_wr_reg(
          xav_i1(al_at(imap, al_fx_sub(i0, int64_t{1}))),
          imap,
          s,
          al_fx_sub(i0, int64_t{1})
        );
      } else {
        return int64_t{31};
      }
    }();
    const auto st_f1 = al_if((wr < int64_t{31}), [&]() { return xav_a64_st_drop_sa(st_f0, wr); }, [&]() { return st_f0; });
    const auto st_f = [&]() -> AlVal {
      if (al_has(al_at_c<13>(st), int64_t{5030}) &&
        al_has(al_at_c<13>(st), al_fx_add(int64_t{5000}, r))) {
        const auto pv = al_get(al_at_c<13>(st), al_fx_add(int64_t{5000}, r));
        return xav_a64_st_with_ubnd(
          st_f1,
          (al_shr(pv, int64_t{12}) & int64_t{31}),
          (pv & int64_t{4095})
        );
      } else {
        return st_f1;
      }
    }();
    return std::make_tuple(st_t, st_f);
  } else if (al_eq(op0, al_sym("bcond"))) {
    const auto cc = xav_i1(ins0);
    if (i0 < al_fx_add(s, int64_t{1})) {
      return std::make_tuple(st, st);
    } else {
      const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
      const auto op1 = al_head(ins1);
      if (al_eq(op1, al_sym("cmp-i")) && (xav_i1(ins1) < int64_t{31})) {
        const auto r = xav_i1(ins1);
        const auto k = xav_i2(ins1);
        const auto clo_src = [&]() -> AlVal {
          if ((k == int64_t{4}) && (i0 >= al_fx_add(s, int64_t{2}))) {
            const auto ins2 = al_at(imap, al_fx_sub(i0, int64_t{2}));
            if (al_eq(al_head(ins2), al_sym("and-bm")) &&
              (xav_i1(ins2) == r) &&
              (xav_i2(ins2) < int64_t{31}) &&
              (!(xav_i2(ins2) == r)) &&
              (xav_i3(ins2) == int64_t{0}) &&
              (xav_i4(ins2) == int64_t{2}) &&
              xav_a64_elig_reg_p(xav_i2(ins2), al_at_c<22>(st))) {
              return xav_i2(ins2);
            } else {
              return int64_t{-1};
            }
          } else {
            return int64_t{-1};
          }
        }();
        if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) && (k >= int64_t{1})) {
          return std::make_tuple(st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k));
        } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
          return std::make_tuple(st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_fx_add(k, int64_t{1})));
        } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) && (k >= int64_t{1})) {
          return std::make_tuple(xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k), st);
        } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
          return std::make_tuple(xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_fx_add(k, int64_t{1})), st);
        } else if (al_equal(cc, "eq") || al_equal(cc, "e")) {
          const auto st_t1 = [&]() -> AlVal {
            if ((k >= int64_t{0}) && (k < int64_t{4096})) {
              return xav_a64_st_drop_slot_from_ld(
                xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1})), r),
                imap,
                al_fx_sub(i0, int64_t{2}),
                r,
                true
              );
            } else {
              return xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1}));
            }
          }();
          return std::make_tuple(al_if((clo_src >= int64_t{0}), [&]() { return xav_a64_st_set_bit(st_t1, int64_t{11}, xav_bit(clo_src)); }, [&]() { return st_t1; }), st);
        } else if (al_equal(cc, "ne")) {
          const auto st_f0 = [&]() -> AlVal {
            if ((k >= int64_t{0}) && (k < int64_t{4096})) {
              return xav_a64_st_drop_slot_from_ld(
                xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1})), r),
                imap,
                al_fx_sub(i0, int64_t{2}),
                r,
                true
              );
            } else {
              return xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1}));
            }
          }();
          return std::make_tuple(st, al_if((clo_src >= int64_t{0}), [&]() { return xav_a64_st_set_bit(st_f0, int64_t{11}, xav_bit(clo_src)); }, [&]() { return st_f0; }));
        } else {
          return std::make_tuple(st, st);
        }
      } else if (al_eq(op1, al_sym("cmp-r")) &&
        (xav_i2(ins1) == int64_t{26}) &&
        (xav_i1(ins1) < int64_t{31}) &&
        al_has(al_at_c<8>(st), xav_i1(ins1))) {
        const auto r = xav_i1(ins1);
        if (al_equal(cc, "hi") || al_equal(cc, "a")) {
          return std::make_tuple(st, xav_a64_st_prove_hp(st, r));
        } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
          return std::make_tuple(xav_a64_st_prove_hp(st, r), st);
        } else {
          return std::make_tuple(st, st);
        }
      } else if (al_eq(op1, al_sym("cmp-r")) &&
        (xav_i1(ins1) < int64_t{31}) &&
        (!((al_at_c<18>(st) & xav_bit(xav_i1(ins1))) == int64_t{0})) &&
        al_has(al_at_c<14>(st), xav_i2(ins1)) &&
        (al_get(al_at_c<14>(st), xav_i2(ins1)) == int64_t{63392})) {
        const auto r = xav_i1(ins1);
        if (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) {
          return std::make_tuple(st, xav_a64_st_promote_crec(st, r));
        } else if (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) {
          return std::make_tuple(xav_a64_st_promote_crec(st, r), st);
        } else {
          return std::make_tuple(st, st);
        }
      } else if (al_eq(op1, al_sym("cmp-r")) &&
        (xav_i1(ins1) < int64_t{31}) &&
        (xav_i2(ins1) < int64_t{31}) &&
        al_has(al_at_c<13>(st), xav_i2(ins1))) {
        const auto r = xav_i1(ins1);
        const auto k = al_get(al_at_c<13>(st), xav_i2(ins1));
        if ((k <= int64_t{0}) || (k > int64_t{1073741824})) {
          return std::make_tuple(st, st);
        } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
          return std::make_tuple(st, xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1})));
        } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
          return std::make_tuple(xav_a64_st_with_ubnd(st, r, al_fx_add(k, int64_t{1})), st);
        } else if (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) {
          return std::make_tuple(st, xav_a64_st_with_ubnd(st, r, k));
        } else if (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) {
          return std::make_tuple(xav_a64_st_with_ubnd(st, r, k), st);
        } else {
          return std::make_tuple(st, st);
        }
      } else {
        return std::make_tuple(st, st);
      }
    }
  } else {
    return std::make_tuple(st, st);
  }
}

/// Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
/// returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
// local
[[nodiscard]] std::tuple<bool, std::string, int64_t> xav_a64_match_jtbl_br(std::vector<AlVal> imap, int64_t s, int64_t i0, int64_t dst) {
  if (i0 < al_fx_add(s, int64_t{2})) {
    return std::make_tuple(false, "", int64_t{-1});
  } else {
    const auto ld = al_at(imap, al_fx_sub(i0, int64_t{1}));
    const auto ad = al_at(imap, al_fx_sub(i0, int64_t{2}));
    if (al_eq(al_head(ld), al_sym("ldr-rx")) &&
      (xav_i1(ld) == dst) &&
      (xav_i4(ld) == int64_t{1}) &&
      (xav_i3(ld) < int64_t{31}) &&
      (!(xav_i2(ld) == xav_i3(ld))) &&
      al_eq(al_head(ad), al_sym("adr-lbl")) &&
      (xav_i1(ad) == xav_i2(ld)) &&
      al_is_str(xav_i2(ad)) &&
      al_truthy(xav_str_starts_with_p(xav_i2(ad), "xjtbl_"))) {
      return std::make_tuple(true, xav_i2(ad), xav_i3(ld));
    } else {
      return std::make_tuple(false, "", int64_t{-1});
    }
  }
}

/// Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_jtbl_targets(std::vector<AlVal> slots, XaiStrIntMap l2b, std::vector<AlVal> st, std::string tlbl, std::string fn_name, int64_t idx, std::vector<AlVal> acc) {
  if (al_list_empty(slots)) {
    return std::make_tuple(true, acc, "");
  } else {
    const auto t0 = al_head(slots);
    const auto tk = xav_lbl_key(t0);
    if (!(al_has(l2b, tk))) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(idx), ": jump-table ", tlbl, " target ", al_str(t0), " is not a local label"));
    } else {
      return xav_a64_jtbl_targets(
        al_tail(slots),
        l2b,
        st,
        tlbl,
        fn_name,
        idx,
        al_cons(al_cons(al_get(l2b, tk), st), acc)
      );
    }
  }
}

/// True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
/// L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
/// holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
// local
[[nodiscard]] bool xav_a64_catch_enter_at_p(std::vector<AlVal> imap, int64_t s, int64_t lim, int64_t k) {
  return ((k >= s) &&
    (al_fx_add(k, int64_t{5}) < lim) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_at(imap, k);
      const auto i1 = al_at(imap, al_fx_add(k, int64_t{1}));
      const auto i3 = al_at(imap, al_fx_add(k, int64_t{3}));
      return al_and(
        al_eq(al_head(i0), al_sym("stp-off")),
        [&]() -> AlVal {
          return al_and(
            (xav_i2(i0) == int64_t{29}),
            [&]() -> AlVal {
              return al_and(
                (xav_i4(i0) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (xav_i3(i0) < int64_t{31}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(i1), al_sym("mov-rr")),
                        [&]() -> AlVal {
                          return al_and(
                            (xav_i2(i1) == int64_t{31}),
                            [&]() -> AlVal {
                              return al_and(
                                (xav_i1(i1) < int64_t{31}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(xav_i1(i1) == xav_i3(i0))),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto r = xav_i3(i0);
                                        const auto tt = xav_i1(i1);
                                        return (al_equal(al_at(imap, al_fx_add(k, int64_t{2})), al_list(al_sym("str-x"), tt, r, int64_t{16})) &&
                                          al_eq(al_head(i3), al_sym("adr-lbl")) &&
                                          (al_nth(int64_t{1}, i3) == tt) &&
                                          xav_a64_local_lbl_p(al_nth(int64_t{2}, i3)) &&
                                          al_equal(al_at(imap, al_fx_add(k, int64_t{4})), al_list(al_sym("str-x"), tt, r, int64_t{24})) &&
                                          al_equal(al_at(imap, al_fx_add(k, int64_t{5})), al_list(al_sym("str-x"), r, int64_t{28}, int64_t{208})));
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
    }()));
}

/// True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
/// `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
// local
[[nodiscard]] bool xav_a64_catch_enter_5_at_p(std::vector<AlVal> imap, int64_t s, int64_t lim, int64_t k) {
  return ((k >= s) &&
    (al_fx_add(k, int64_t{4}) < lim) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = al_at(imap, k);
      const auto i1 = al_at(imap, al_fx_add(k, int64_t{1}));
      const auto i2 = al_at(imap, al_fx_add(k, int64_t{2}));
      return al_and(
        al_eq(al_head(i0), al_sym("stp-off")),
        [&]() -> AlVal {
          return al_and(
            (xav_i2(i0) == int64_t{29}),
            [&]() -> AlVal {
              return al_and(
                (xav_i4(i0) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (xav_i3(i0) < int64_t{31}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_head(i1), al_sym("mov-rr")),
                        [&]() -> AlVal {
                          return al_and(
                            (xav_i2(i1) == int64_t{31}),
                            [&]() -> AlVal {
                              return al_and(
                                (xav_i1(i1) < int64_t{31}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(xav_i1(i1) == xav_i3(i0))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(al_head(i2), al_sym("adr-lbl")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (xav_i1(i2) < int64_t{31}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(xav_i1(i2) == xav_i3(i0))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(xav_i1(i2) == xav_i1(i1))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xav_a64_local_lbl_p(al_nth(int64_t{2}, i2)),
                                                        [&]() -> AlVal {
                                                          return [&]() -> AlVal {
                                                            const auto r = xav_i3(i0);
                                                            const auto t1 = xav_i1(i1);
                                                            const auto t2 = xav_i1(i2);
                                                            return (al_equal(al_at(imap, al_fx_add(k, int64_t{3})), al_list(al_sym("stp-off"), t1, t2, r, int64_t{2})) &&
                                                              al_equal(al_at(imap, al_fx_add(k, int64_t{4})), al_list(al_sym("str-x"), r, int64_t{28}, int64_t{208})));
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
                }
              );
            }
          );
        }
      );
    }()));
}

/// Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1.
// local
[[nodiscard]] int64_t xav_a64_catch_enter_k(std::vector<AlVal> imap, int64_t s, int64_t lim, int64_t i) {
  const auto op = al_head(al_at(imap, i));
  if (!(al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stp-off")))) {
    return int64_t{-1};
  } else if (xav_a64_catch_enter_at_p(imap, s, lim, i)) {
    return i;
  } else if (xav_a64_catch_enter_at_p(imap, s, lim, al_fx_sub(i, int64_t{2}))) {
    return al_fx_sub(i, int64_t{2});
  } else if (xav_a64_catch_enter_at_p(imap, s, lim, al_fx_sub(i, int64_t{4}))) {
    return al_fx_sub(i, int64_t{4});
  } else if (xav_a64_catch_enter_at_p(imap, s, lim, al_fx_sub(i, int64_t{5}))) {
    return al_fx_sub(i, int64_t{5});
  } else if (xav_a64_catch_enter_5_at_p(imap, s, lim, i)) {
    return i;
  } else if (xav_a64_catch_enter_5_at_p(imap, s, lim, al_fx_sub(i, int64_t{3}))) {
    return al_fx_sub(i, int64_t{3});
  } else if (xav_a64_catch_enter_5_at_p(imap, s, lim, al_fx_sub(i, int64_t{4}))) {
    return al_fx_sub(i, int64_t{4});
  } else {
    return int64_t{-1};
  }
}

/// True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
/// reinstalls the link word of the current catch top.
// local
[[nodiscard]] bool xav_a64_catch_pop_at_p(std::vector<AlVal> imap, int64_t s, int64_t i) {
  const auto ins = al_at(imap, i);
  return ((i >= al_fx_add(s, int64_t{2})) &&
    al_eq(al_head(ins), al_sym("str-x")) &&
    (xav_i2(ins) == int64_t{28}) &&
    (xav_i3(ins) == int64_t{208}) &&
    al_truthy([&]() -> AlVal {
      const auto r = xav_i1(ins);
      return ((r < int64_t{28}) &&
        al_equal(al_at(imap, al_fx_sub(i, int64_t{1})), al_list(al_sym("ldr-x"), r, r, int64_t{0})) &&
        al_equal(al_at(imap, al_fx_sub(i, int64_t{2})), al_list(al_sym("ldr-x"), r, int64_t{28}, int64_t{208})));
    }()));
}

/// Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
/// innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
/// callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
/// (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
/// verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
/// scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
/// static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
/// (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_unwind_edges(std::vector<AlVal> st, auto h, std::string fn_name, int64_t idx, bool trap_p) {
  if (al_eq(h, al_sym("unk"))) {
    return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(idx), ": potential throw with an unknown catch handler stack"));
  } else if (!xav_a64_hstk_live_p(h)) {
    return std::make_tuple(true, {}, "");
  } else {
    const auto e = al_head(al_tail(h));
    const auto hsp = al_nth(int64_t{1}, e);
    const auto hfp = al_nth(int64_t{2}, e);
    if (!(al_truthy(al_at_c<1>(st)) &&
      al_truthy(al_at_c<2>(st)) &&
      (al_at_c<3>(st) == hfp) &&
      (al_at_c<0>(st) <= hsp))) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(idx), ": potential throw outside the frame of its installed catch record"));
    } else {
      return std::make_tuple(true, std::vector<AlVal>{
        al_cons(al_head(e), xav_a64_mk_st(
          hsp,
          true,
          true,
          hfp,
          int64_t{32767},
          xav_a64_inval_cs_slots(
            al_map_keys(al_at_c<5>(st)),
            al_at_c<5>(st),
            int64_t{-1099511627776LL},
            hsp,
            int64_t{-1},
            int64_t{-1}
          ),
          AlMap{},
          int64_t{0},
          AlMap{},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          AlMap{},
          al_put(AlMap{}, int64_t{28}, int64_t{0}),
          AlMap{},
          xav_a64_hdl_unk_m(st, trap_p),
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{31744},
          int64_t{0},
          xav_a64_hdl_elig_m(st, trap_p),
          al_if((al_len(al_at_c<23>(st)) == int64_t{0}), [&]() { return al_at_c<23>(st); }, [&]() { return xav_a64_del_below(al_at_c<23>(st), hsp); }),
          al_at_c<24>(st),
          xav_a64_hdl_sa_m(st, trap_p),
          al_cons(al_sym("h"), al_tail(al_tail(h))),
          int64_t{0},
          al_at_c<28>(st),
          int64_t{0},
          int64_t{0},
          xav_a64_hdl_hdlv(st),
          xav_us_drop_below(al_at_c<32>(st), hsp),
          (al_at_c<33>(st) & (trap_p ? int64_t{2415918849LL} : int64_t{2415918848LL}))
        )),
      }, "");
    }
  }
}

/// Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
/// pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
/// unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
/// call of rt_unwind_return, which delivers this function's own x0).
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string, std::vector<AlVal>> xav_a64_catch_step(std::vector<AlVal> ins, std::vector<AlVal> st, std::vector<AlVal> nst, std::vector<AlVal> imap, int64_t s, int64_t lim, int64_t k, int64_t i, XaiStrIntMap l2b, std::string fn_name) {
  const auto op = al_head(ins);
  const auto h = al_at_c<26>(st);
  if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
    const auto [ok, edges, err] = xav_a64_unwind_edges(
      st,
      h,
      fn_name,
      i,
      (al_eq(op, al_sym("bl")) && al_equal(xav_i1(ins), "rt_unwind_return"))
    );
    return std::make_tuple(al_truthy(ok), nst, err, edges);
  } else if (!(xav_a64_top_store_p(ins, st))) {
    return std::make_tuple(true, nst, "", {});
  } else if ((k >= int64_t{0}) &&
    (((i == al_fx_add(k, int64_t{5})) && xav_a64_catch_enter_at_p(imap, s, lim, k)) ||
      ((i == al_fx_add(k, int64_t{4})) && xav_a64_catch_enter_5_at_p(imap, s, lim, k)))) {
    const auto lk = xav_lbl_key(al_nth(int64_t{2}, al_at(imap, al_fx_sub(i, int64_t{2}))));
    const auto r = xav_i1(ins);
    if (!(al_has(l2b, lk))) {
      return std::make_tuple(false, nst, al_cat(fn_name, "@", al_str(i), ": catch handler label is not a local block"), {});
    } else if (!al_truthy(al_at_c<1>(st))) {
      return std::make_tuple(false, nst, al_cat(fn_name, "@", al_str(i), ": catch record installed outside an active x29 frame"), {});
    } else if (((al_at_c<19>(st) & xav_bit(r)) == int64_t{0}) &&
      ((al_at_c<20>(st) & int64_t{8}) == int64_t{0})) {
      return std::make_tuple(false, nst, al_cat(fn_name, "@", al_str(i), ": TC initial catch frame installed while the catch top may be non-null"), {});
    } else if (al_eq(h, al_sym("unk"))) {
      return std::make_tuple(true, xav_a64_top_store_clear(nst), "", {});
    } else {
      return std::make_tuple(true, al_put(xav_a64_top_store_clear(nst), int64_t{26}, al_cons(al_sym("h"), al_cons(al_list(al_get(l2b, lk), al_at_c<0>(st), al_at_c<3>(st)), al_if(al_is_pair(h), [&]() { return al_tail(h); }, [&]() { return nullptr; })))), "", {});
    }
  } else if (xav_a64_catch_pop_at_p(imap, s, i)) {
    const auto n2 = xav_a64_top_store_clear(nst);
    return std::make_tuple(true, al_if(xav_a64_hstk_live_p(h), [&]() { return al_put(n2, int64_t{26}, al_if(al_eq(h, al_sym("unk")), [&]() { return h; }, [&]() { return al_cons(al_sym("h"), al_tail(al_tail(h))); })); }, [&]() { return n2; }), "", {});
  } else if (al_is_null(h)) {
    return std::make_tuple(true, xav_a64_top_store_clear(nst), "", {});
  } else {
    return std::make_tuple(true, al_put(xav_a64_top_store_clear(nst), int64_t{26}, al_sym("unk")), "", {});
  }
}

/// State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
/// a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
/// new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_top_store_clear(std::vector<AlVal> nst) {
  const auto n2 = xav_a64_st_clone(nst);
  return al_put(al_put(al_put(al_put(al_put(n2, int64_t{16}, (al_at_c<16>(nst) | (al_at_c<18>(nst) | al_at_c<19>(nst)))), int64_t{18}, int64_t{0}), int64_t{19}, int64_t{0}), int64_t{27}, int64_t{0}), int64_t{20}, (al_at_c<20>(nst) & (int64_t{8} ^ int64_t{67108863})));
}

/// True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer).
// local
[[nodiscard]] bool xav_a64_top_store_p(std::vector<AlVal> ins, std::vector<AlVal> st) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("str-x")) ||
    al_eq(op, al_sym("stur-x")) ||
    al_eq(op, al_sym("stp-off")) ||
    al_eq(op, al_sym("stp-pre")) ||
    al_eq(op, al_sym("str-w")) ||
    al_eq(op, al_sym("stur-w")) ||
    al_eq(op, al_sym("str-h")) ||
    al_eq(op, al_sym("stur-h")) ||
    al_eq(op, al_sym("str-b")) ||
    al_eq(op, al_sym("stur-b")) ||
    al_eq(op, al_sym("str-d")) ||
    al_eq(op, al_sym("stur-d")) ||
    al_eq(op, al_sym("str-s")) ||
    al_eq(op, al_sym("stur-s")) ||
    al_eq(op, al_sym("str-q")) ||
    al_eq(op, al_sym("stur-q")) ||
    al_eq(op, al_sym("stp-d-off")) ||
    al_eq(op, al_sym("stp-q-off"))) {
    const auto [is_st, base, lo, hi] = xav_a64_store_span(ins);
    return (al_truthy(is_st) &&
      al_truthy([&]() -> AlVal {
        const auto [is_tc, toff] = xav_a64_tc_base_off(base, al_at_c<14>(st));
        return al_and(
          is_tc,
          [&]() -> AlVal {
            return ((al_fx_add(toff, lo) < int64_t{216}) && (al_fx_add(toff, hi) > int64_t{208}));
          }
        );
      }()));
  } else {
    return false;
  }
}

/// Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
/// noreturn trap / unwind label), taken from the pre-terminator state `st`.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_term_throw_edges(std::vector<AlVal> ins0, std::vector<AlVal> st, std::string fn_name, int64_t idx) {
  const auto op0 = al_head(ins0);
  const auto tgt = [&]() -> AlVal {
    const auto xar_case_k = op0;
    if (al_equal(xar_case_k, al_sym("b"))) {
      return xav_i1(ins0);
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
      return xav_i2(ins0);
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
      return xav_i3(ins0);
    } else {
      return nullptr;
    }
  }();
  if (al_is_str(tgt) && xav_a64_trap_lbl_p(tgt)) {
    return xav_a64_trap_unwind_edges(st, tgt, fn_name, idx);
  } else {
    return std::make_tuple(true, {}, "");
  }
}

/// Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
/// extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
/// by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string, std::vector<AlVal>, bool> xav_a64_step_blk_body(std::vector<AlVal> imap, int64_t s, int64_t i, int64_t lim, std::vector<AlVal> st, XaiStrSet fn_entries, XaiStrSet local_lbls, XaiStrIntMap l2b, bool strict_p, std::string fn_name, std::vector<AlVal> acc, int64_t t2_in_b, std::vector<AlVal> ctx) {
  if (i >= lim) {
    return std::make_tuple(true, st, "", acc, false);
  } else {
    const auto ins = al_at(imap, i);
    const auto op = al_head(ins);
    if (al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-r"))) {
          return true;
        } else {
          return nullptr;
        }
      }()) &&
      ((al_at_c<20>(st) & int64_t{65537}) == int64_t{0}) &&
      (al_at_c<31>(st) == int64_t{0}) &&
      ((!al_truthy(al_at_c<8>(ctx))) ||
        ((al_shr(al_at_c<20>(st), int64_t{10}) & int64_t{31}) >= int64_t{30}))) {
      return xav_a64_step_blk_body(
        imap,
        s,
        al_fx_add(i, int64_t{1}),
        lim,
        st,
        fn_entries,
        local_lbls,
        l2b,
        strict_p,
        fn_name,
        acc,
        t2_in_b,
        ctx
      );
    } else {
      const auto next_brk = (al_eq(op, al_sym("bl")) &&
        (al_fx_add(i, int64_t{1}) < al_len(imap)) &&
        al_equal(al_at(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("brk"), int64_t{0})));
      const auto k = al_if((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stp-off"))), [&]() { return xav_a64_catch_enter_k(imap, s, lim, i); }, [&]() { return int64_t{-1}; });
      const auto [ok, nst, err] = xav_a64_step_inst(
        ins,
        st,
        fn_entries,
        local_lbls,
        strict_p,
        fn_name,
        i,
        al_truthy(next_brk),
        (k >= int64_t{0}),
        t2_in_b,
        ctx
      );
      const auto fe = al_if((al_truthy(ok) && (al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x")))), [&]() { return xav_a64_fuel_tick_err(imap, s, i, st, fn_name); }, [&]() { return ""; });
      if ((!al_truthy(ok)) || (!(al_equal(fe, "")))) {
        return std::make_tuple(false, st, ((!al_truthy(ok)) ? al_str(err) : al_str(fe)), acc, false);
      } else if (!(al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
          return true;
        } else {
          return nullptr;
        }
      }()))) {
        return xav_a64_step_blk_body(
          imap,
          s,
          al_fx_add(i, int64_t{1}),
          lim,
          nst,
          fn_entries,
          local_lbls,
          l2b,
          strict_p,
          fn_name,
          acc,
          t2_in_b,
          ctx
        );
      } else {
        const auto [okc, nst2, errc, edges] = xav_a64_catch_step(ins, st, nst, imap, s, lim, k, i, l2b, fn_name);
        const auto acc1 = al_if(al_is_null(edges), [&]() { return acc; }, [&]() { return al_append(edges, acc); });
        if (!al_truthy(okc)) {
          return std::make_tuple(false, st, errc, acc, false);
        } else if (al_eq(op, al_sym("bl")) && xav_a64_trap_lbl_p(xav_i1(ins))) {
          return std::make_tuple(true, nst2, "", acc1, true);
        } else {
          return xav_a64_step_blk_body(
            imap,
            s,
            al_fx_add(i, int64_t{1}),
            lim,
            nst2,
            fn_entries,
            local_lbls,
            l2b,
            strict_p,
            fn_name,
            acc1,
            t2_in_b,
            ctx
          );
        }
      }
    }
  }
}

/// Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::string> xav_a64_step_term(std::vector<AlVal> imap, int64_t b, int64_t nb, int64_t s, int64_t e, std::vector<AlVal> st, XaiStrIntMap l2b, std::unordered_map<std::string, std::vector<AlVal>> jtbl_m, XaiStrSet fn_entries, bool strict_p, std::string fn_name, std::vector<AlVal> ctx) {
  const auto i0 = al_fx_sub(e, int64_t{1});
  const auto ins0 = al_at(imap, i0);
  const auto op0 = al_head(ins0);
  const auto xar_case_k = op0;
  if (al_equal(xar_case_k, al_sym("ret"))) {
    const auto ee = xav_a64_check_exit(st, fn_name, i0, "ret", al_at_c<6>(ctx));
    if (al_equal(ee, "")) {
      return std::make_tuple(true, {}, "");
    } else {
      return std::make_tuple(false, {}, ee);
    }
  } else if (al_equal(xar_case_k, al_sym("brk"))) {
    return std::make_tuple(true, {}, "");
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    const auto tgt = xav_i1(ins0);
    const auto tk = xav_lbl_key(tgt);
    if (al_has(l2b, tk)) {
      return std::make_tuple(true, std::vector<AlVal>{al_cons(al_get(l2b, tk), st)}, "");
    } else if (xav_a64_local_lbl_p(tgt)) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": branch to undefined local label: ", al_str(tgt)));
    } else {
      const auto pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0);
      const auto ee = [&]() -> AlVal {
        if (xav_a64_trap_lbl_p(tgt)) {
          return "";
        } else {
          return xav_a64_check_exit(
            st,
            fn_name,
            i0,
            al_cat("tail branch to ", al_str(tgt)),
            al_at_c<6>(ctx)
          );
        }
      }();
      const auto se = xav_a64_sink_err(tgt, st, fn_entries, ctx, fn_name, i0);
      const auto re = xav_a64_rmv_tail_err(tgt, al_at_c<1>(ctx), al_at_c<6>(ctx), fn_name, i0);
      if (!(al_equal(pe, ""))) {
        return std::make_tuple(false, {}, pe);
      } else if ((!(al_equal(ee, ""))) &&
        (!(al_truthy(xav_str_starts_with_p(tgt, "rt_")))) &&
        (!(al_truthy(xav_a64_env_fn_p(tgt, fn_entries))))) {
        return std::make_tuple(false, {}, ee);
      } else if (!(al_equal(se, ""))) {
        return std::make_tuple(false, {}, se);
      } else if (xav_a64_trap_lbl_p(tgt)) {
        return std::make_tuple(true, {}, "");
      } else if (!(al_equal(ee, ""))) {
        return std::make_tuple(false, {}, ee);
      } else if (!(al_equal(re, ""))) {
        return std::make_tuple(false, {}, re);
      } else {
        return std::make_tuple(true, {}, "");
      }
    }
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    if (al_fx_add(b, int64_t{1}) >= nb) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": conditional branch falls off end of function"));
    } else {
      const auto tgt = al_if((al_eq(op0, al_sym("tbz")) || al_eq(op0, al_sym("tbnz"))), [&]() { return xav_i3(ins0); }, [&]() { return xav_i2(ins0); });
      const auto tk = xav_lbl_key(tgt);
      const auto [st_t, st_f] = xav_a64_refine_branch_mv(imap, s, e, st, al_at_c<9>(ctx));
      if (al_has(l2b, tk)) {
        const auto ck = [&]() -> AlVal {
          if (al_eq(op0, al_sym("bcond")) && (i0 >= al_fx_add(s, int64_t{1}))) {
            const auto ins1 = al_at(imap, al_fx_sub(i0, int64_t{1}));
            const auto cs = al_at_c<13>(st);
            if (al_eq(al_head(ins1), al_sym("cmp-r")) &&
              al_has(cs, xav_i1(ins1)) &&
              al_has(cs, xav_i2(ins1)) &&
              al_truthy(xav_a64_k48_p(al_get(cs, xav_i1(ins1)))) &&
              al_truthy(xav_a64_k48_p(al_get(cs, xav_i2(ins1))))) {
              const auto eqp = (al_get(cs, xav_i1(ins1)) == al_get(cs, xav_i2(ins1)));
              const auto cc = xav_i1(ins0);
              if ((al_equal(cc, "eq") && al_truthy(eqp)) || (al_equal(cc, "ne") && (!al_truthy(eqp)))) {
                return int64_t{1};
              } else if ((al_equal(cc, "eq") && (!al_truthy(eqp))) || (al_equal(cc, "ne") && al_truthy(eqp))) {
                return int64_t{2};
              } else {
                return int64_t{0};
              }
            } else {
              return int64_t{0};
            }
          } else {
            return int64_t{0};
          }
        }();
        if (ck == int64_t{1}) {
          return std::make_tuple(true, std::vector<AlVal>{al_cons(al_get(l2b, tk), st_t)}, "");
        } else if (ck == int64_t{2}) {
          return std::make_tuple(true, std::vector<AlVal>{al_cons(al_fx_add(b, int64_t{1}), st_f)}, "");
        } else {
          return std::make_tuple(true, std::vector<AlVal>{
            al_cons(al_get(l2b, tk), st_t),
            al_cons(al_fx_add(b, int64_t{1}), st_f),
          }, "");
        }
      } else if (xav_a64_local_lbl_p(tgt)) {
        return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": conditional branch to undefined local label: ", al_str(tgt)));
      } else {
        const auto pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0);
        const auto ee = [&]() -> AlVal {
          if (xav_a64_trap_lbl_p(tgt)) {
            return "";
          } else {
            return xav_a64_check_exit(
              st_t,
              fn_name,
              i0,
              al_cat("conditional tail branch to ", al_str(tgt)),
              al_at_c<6>(ctx)
            );
          }
        }();
        const auto se = xav_a64_sink_err(tgt, st_t, fn_entries, ctx, fn_name, i0);
        const auto re = xav_a64_rmv_tail_err(tgt, al_at_c<1>(ctx), al_at_c<6>(ctx), fn_name, i0);
        if (!(al_equal(pe, ""))) {
          return std::make_tuple(false, {}, pe);
        } else if ((!(al_equal(ee, ""))) &&
          (!(al_truthy(xav_str_starts_with_p(tgt, "rt_")))) &&
          (!(al_truthy(xav_a64_env_fn_p(tgt, fn_entries))))) {
          return std::make_tuple(false, {}, ee);
        } else if (!(al_equal(se, ""))) {
          return std::make_tuple(false, {}, se);
        } else if (xav_a64_trap_lbl_p(tgt)) {
          return std::make_tuple(true, std::vector<AlVal>{al_cons(al_fx_add(b, int64_t{1}), st_f)}, "");
        } else if (!(al_equal(ee, ""))) {
          return std::make_tuple(false, {}, ee);
        } else if (!(al_equal(re, ""))) {
          return std::make_tuple(false, {}, re);
        } else {
          return std::make_tuple(true, std::vector<AlVal>{al_cons(al_fx_add(b, int64_t{1}), st_f)}, "");
        }
      }
    }
  } else if (al_equal(xar_case_k, al_sym("br"))) {
    const auto r = xav_i1(ins0);
    const auto [is_jt, tlbl, ireg] = xav_a64_match_jtbl_br(imap, s, i0, r);
    if (al_truthy(is_jt)) {
      const auto slots = al_map_get_or(jtbl_m, tlbl, nullptr);
      if (!al_is_pair(slots)) {
        return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": missing jump-table metadata for ", al_str(tlbl)));
      } else {
        const auto span = xav_list_len(slots);
        const auto ubnds = al_at_c<6>(st);
        const auto um = al_at_c<7>(st);
        if ((um & xav_bit(ireg)) == int64_t{0}) {
          return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": jump-table ", al_str(tlbl), " index x", al_str(ireg), " not proven in [0, ", al_str(span), ")"));
        } else if (al_get(ubnds, ireg) > span) {
          return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": jump-table ", al_str(tlbl), " index x", al_str(ireg), " bound ", al_str(al_get(ubnds, ireg)), " exceeds table span ", al_str(span)));
        } else {
          return xav_a64_jtbl_targets(slots, l2b, st, tlbl, fn_name, i0, {});
        }
      }
    } else if ((!((al_at_c<12>(st) & xav_bit(r)) == int64_t{0})) &&
      ((al_at_c<11>(st) & xav_bit(int64_t{9})) == int64_t{0})) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": closure tail br x", al_str(r), " without a guarded closure environment in x9"));
    } else if ((!((al_at_c<12>(st) & xav_bit(r)) == int64_t{0})) && (!(xav_a64_env_wr_p(st, r)))) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": closure tail br x", al_str(r), " with the code word of a guarded", " closure other than the closure environment x9 (mixed closure code word and environment)"));
    } else if (!((al_at_c<12>(st) & xav_bit(r)) == int64_t{0})) {
      const auto ee = xav_a64_check_exit(st, fn_name, i0, "closure tail br", al_at_c<6>(ctx));
      const auto re = xav_a64_rmv_tail_err("closure", al_at_c<1>(ctx), al_at_c<6>(ctx), fn_name, i0);
      const auto bad0 = (int64_t{255} & (xav_a64_all_ptr_mask(st) | al_at_c<33>(st)));
      const auto am = al_if(((!(bad0 == int64_t{0})) || (!(al_at_c<4>(al_at_c<9>(ctx)) == int64_t{0}))), [&]() { return xav_env_a_clo_use(imap, al_fx_sub(i0, int64_t{1}), int64_t{32}, r, true); }, [&]() { return int64_t{0}; });
      const auto bad = (bad0 & am);
      const auto ie = xav_a64_sa_ind_store_err(st, ctx, am, fn_name, i0, "closure tail br");
      if (!(al_equal(ee, ""))) {
        return std::make_tuple(false, {}, ee);
      } else if (!(al_equal(re, ""))) {
        return std::make_tuple(false, {}, re);
      } else if (!(bad == int64_t{0})) {
        return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": frame/stack/TC pointer passed in x", al_str(xav_first_bit_loop(bad, int64_t{0})), " to closure tail br"));
      } else if (!(al_equal(ie, ""))) {
        return std::make_tuple(false, {}, ie);
      } else {
        return std::make_tuple(true, {}, "");
      }
    } else {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": unvalidated indirect branch br x", al_str(r)));
    }
  } else {
    if (al_fx_add(b, int64_t{1}) >= nb) {
      return std::make_tuple(false, {}, al_cat(fn_name, "@", al_str(i0), ": control falls off end of function"));
    } else {
      return std::make_tuple(true, std::vector<AlVal>{al_cons(al_fx_add(b, int64_t{1}), st)}, "");
    }
  }
}

/// Push outgoing CFG edges into the worklist, merging states at already-visited blocks.
// local
[[nodiscard]] std::tuple<bool, std::unordered_map<int64_t, std::vector<AlVal>>, std::vector<AlVal>, std::string> xav_a64_push_edges(std::vector<AlVal> edges, std::unordered_map<int64_t, std::vector<AlVal>> in_map, std::vector<AlVal> wl, std::string fn_name) {
  if (al_list_empty(edges)) {
    return std::make_tuple(true, in_map, wl, "");
  } else {
    const auto ed = al_head(edges);
    const auto dst = al_head(ed);
    const auto nst = al_tail(ed);
    if (!(al_has(in_map, dst))) {
      return xav_a64_push_edges(al_tail(edges), al_put(in_map, dst, nst), al_cons(dst, wl), fn_name);
    } else {
      const auto old = al_get(in_map, dst);
      const auto [okm, mst, em] = xav_a64_st_merge(old, nst, fn_name, dst);
      if (!al_truthy(okm)) {
        return std::make_tuple(false, in_map, {}, em);
      } else if (xav_a64_st_eq_p(old, mst)) {
        return xav_a64_push_edges(al_tail(edges), in_map, wl, fn_name);
      } else {
        return xav_a64_push_edges(al_tail(edges), al_put(in_map, dst, mst), al_cons(dst, wl), fn_name);
      }
    }
  }
}

/// The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
/// in x9 (EN, xav-a64-env-en-p), or nil.
// local
[[nodiscard]] AlVal xav_a64_entry_edges_bad(std::vector<AlVal> edges) {
  if (al_list_empty(edges)) {
    return nullptr;
  } else if ((al_head(al_head(edges)) == int64_t{0}) &&
    (!al_truthy(xav_a64_env_en_p(al_tail(al_head(edges)))))) {
    return al_tail(al_head(edges));
  } else {
    return xav_a64_entry_edges_bad(al_tail(edges));
  }
}

/// xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
/// its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
/// x9 (instruction `i` names the branch in the diagnostic).
// local
[[nodiscard]] std::tuple<bool, std::unordered_map<int64_t, std::vector<AlVal>>, std::vector<AlVal>, std::string> xav_a64_push_edges_env(std::vector<AlVal> edges, std::unordered_map<int64_t, std::vector<AlVal>> in_map, std::vector<AlVal> wl, std::string fn_name, XaiStrSet fn_entries, int64_t i) {
  const auto bad = xav_a64_entry_edges_bad(edges);
  if ((!al_is_null(bad)) && al_truthy(xav_a64_env_fn_p(fn_name, fn_entries))) {
    return std::make_tuple(false, in_map, {}, al_cat(fn_name, "@", al_str(i), ": branch back to the entry of a function that reads x9 as its closure", " environment with an x9 ", (xav_a64_env_x9_ok_p(bad) ? "other than its unmodified entry closure" : "that is not a guarded closure (or is a static closure record)")));
  } else {
    return xav_a64_push_edges(edges, in_map, wl, fn_name);
  }
}

/// Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_a64_wl_loop(std::vector<AlVal> wl, std::unordered_map<int64_t, std::vector<AlVal>> in_map, std::vector<AlVal> bmap, std::vector<AlVal> imap, XaiStrIntMap l2b, XaiStrSet llbls, std::unordered_map<std::string, std::vector<AlVal>> jtbl_m, XaiStrSet fn_entries, bool strict_p, std::string fn_name, int64_t steps, int64_t max_steps, int64_t t2_in_b, std::vector<AlVal> ctx) {
  if (al_list_empty(wl)) {
    return std::make_tuple(true, "OK");
  } else if (steps > max_steps) {
    return std::make_tuple(false, al_cat(fn_name, ": AArch64 CFG dataflow exceeded step budget"));
  } else {
    const auto b = al_head(wl);
    const auto nb = al_len(bmap);
    const auto rng = al_at(bmap, b);
    const auto s = al_head(rng);
    const auto e = al_tail(rng);
    const auto st0 = al_get(in_map, b);
    const auto tail_n = xav_a64_catch_unwind_len(imap, s, e);
    const auto is_catch_tail = (tail_n > int64_t{0});
    const auto last_op = al_head(al_at(imap, al_fx_sub(e, int64_t{1})));
    const auto body_end = [&]() -> AlVal {
      if (al_truthy(is_catch_tail)) {
        return al_fx_sub(e, tail_n);
      } else if (xav_a64_term_op_p(last_op)) {
        return al_fx_sub(e, int64_t{1});
      } else {
        return e;
      }
    }();
    const auto [okb, st1, eb, xedges, dead] = xav_a64_step_blk_body(
      imap,
      s,
      s,
      body_end,
      st0,
      fn_entries,
      llbls,
      l2b,
      strict_p,
      fn_name,
      {},
      t2_in_b,
      ctx
    );
    if (!al_truthy(okb)) {
      return std::make_tuple(false, eb);
    } else if (al_truthy(dead)) {
      const auto [okp, nim, nwl, ep] = xav_a64_push_edges_env(
        xedges,
        in_map,
        al_tail(wl),
        fn_name,
        fn_entries,
        al_fx_sub(e, int64_t{1})
      );
      if (!al_truthy(okp)) {
        return std::make_tuple(false, ep);
      } else {
        return xav_a64_wl_loop(
          nwl,
          nim,
          bmap,
          imap,
          l2b,
          llbls,
          jtbl_m,
          fn_entries,
          strict_p,
          fn_name,
          al_fx_add(steps, int64_t{1}),
          max_steps,
          t2_in_b,
          ctx
        );
      }
    } else if (al_truthy(is_catch_tail)) {
      const auto ce = xav_a64_catch_tail_err(st1, imap, s, body_end);
      if (!(al_equal(ce, ""))) {
        return std::make_tuple(false, al_cat(fn_name, "@", al_str(al_fx_sub(e, tail_n)), ": ", ce));
      } else {
        const auto [okp, nim, nwl, ep] = xav_a64_push_edges_env(
          xedges,
          in_map,
          al_tail(wl),
          fn_name,
          fn_entries,
          al_fx_sub(e, int64_t{1})
        );
        if (!al_truthy(okp)) {
          return std::make_tuple(false, ep);
        } else {
          return xav_a64_wl_loop(
            nwl,
            nim,
            bmap,
            imap,
            l2b,
            llbls,
            jtbl_m,
            fn_entries,
            strict_p,
            fn_name,
            al_fx_add(steps, int64_t{1}),
            max_steps,
            t2_in_b,
            ctx
          );
        }
      }
    } else {
      const auto [okt, edges, et] = xav_a64_step_term(
        imap,
        b,
        nb,
        s,
        e,
        st1,
        l2b,
        jtbl_m,
        fn_entries,
        strict_p,
        fn_name,
        ctx
      );
      const auto [okw, wedges, ew] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_truthy(okt)) {
          return xav_a64_term_throw_edges(
            al_at(imap, al_fx_sub(e, int64_t{1})),
            st1,
            fn_name,
            al_fx_sub(e, int64_t{1})
          );
        } else {
          return std::make_tuple(true, nullptr, "");
        }
      }();
      if (!al_truthy(okt)) {
        return std::make_tuple(false, et);
      } else if (!al_truthy(okw)) {
        return std::make_tuple(false, ew);
      } else {
        const auto [okp, nim, nwl, ep] = xav_a64_push_edges_env(
          al_append(wedges, al_append(xedges, edges)),
          in_map,
          al_tail(wl),
          fn_name,
          fn_entries,
          al_fx_sub(e, int64_t{1})
        );
        if (!al_truthy(okp)) {
          return std::make_tuple(false, ep);
        } else {
          return xav_a64_wl_loop(
            nwl,
            nim,
            bmap,
            imap,
            l2b,
            llbls,
            jtbl_m,
            fn_entries,
            strict_p,
            fn_name,
            al_fx_add(steps, int64_t{1}),
            max_steps,
            t2_in_b,
            ctx
          );
        }
      }
    }
  }
}

/// Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest.
// local
[[nodiscard]] std::unordered_map<std::string, std::vector<AlVal>> xav_a64_build_jtbl_map(auto jtbls, std::unordered_map<std::string, std::vector<AlVal>> acc) {
  if (!al_is_pair(jtbls)) {
    return acc;
  } else {
    const auto jt = al_head(jtbls);
    if (al_is_pair(jt) && al_is_str(al_head(jt))) {
      return xav_a64_build_jtbl_map(al_tail(jtbls), al_put(acc, al_head(jt), al_tail(jt)));
    } else {
      return xav_a64_build_jtbl_map(al_tail(jtbls), acc);
    }
  }
}

/// Collect all declared function entry labels from an AArch64 MIR function list.
// local
[[nodiscard]] XaiStrSet xav_a64_collect_entries(auto fents, XaiStrSet m) {
  if (!al_is_pair(fents)) {
    return m;
  } else {
    const auto fe = al_head(fents);
    if (al_is_pair(fe) && al_is_str(al_head(fe))) {
      return xav_a64_collect_entries(al_tail(fents), al_put(m, al_head(fe), true));
    } else {
      return xav_a64_collect_entries(al_tail(fents), m);
    }
  }
}

/// Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump.
// local
[[nodiscard]] std::optional<std::string> xav_a64_dup_entry_err(auto fents, XaiStrSet seen, bool s_mode_p) {
  if (!al_is_pair(fents)) {
    return std::nullopt;
  } else {
    const auto fe = al_head(fents);
    if (!(al_is_pair(fe) && al_is_str(al_head(fe)))) {
      return "malformed AArch64 MIR function entry";
    } else if (!(al_truthy(xav_a64_fn_lbl_ok_p(al_head(fe), s_mode_p)))) {
      return al_cat("forbidden AArch64 MIR function label outside the user code namespaces: ", al_head(fe));
    } else if (al_has(seen, al_head(fe))) {
      return al_cat("duplicate AArch64 MIR function label: ", al_head(fe));
    } else {
      return xav_a64_dup_entry_err(al_tail(fents), al_put(seen, al_head(fe), true), s_mode_p);
    }
  }
}

/// Verify one AArch64 MIR function entry `(fn-lbl n-gc tot-bytes noguard insts [jtbls])`.
[[nodiscard]] std::tuple<bool, std::string, int64_t> xav_a64_verify_fn(std::vector<AlVal> fent, XaiStrSet fn_entries, bool strict_p) {
  return xav_a64_verify_fn_cfg(
    fent,
    fn_entries,
    strict_p,
    nullptr,
    nullptr,
    std::vector<AlVal>{
      nullptr,
      AlMap{},
      nullptr,
      nullptr,
      std::vector<AlVal>{AlMap{}, AlMap{}, AlMap{}},
      AlMap{},
      int64_t{1},
      nullptr,
      true,
      std::vector<AlVal>{
        AlMap{},
        int64_t{0},
        AlMap{},
        AlMap{},
        int64_t{0},
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr,
      },
      AlMap{},
    }
  );
}

/// xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
/// passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
/// A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
// local
[[nodiscard]] std::tuple<bool, std::string, int64_t> xav_a64_verify_fn_cfg(std::vector<AlVal> fent, XaiStrSet fn_entries, bool strict_p, auto cfg, auto lmod, std::vector<AlVal> ctx) {
  const auto flen = xav_list_len(fent);
  if (!(((flen == int64_t{5}) ||
      (flen == int64_t{6}) ||
      ((flen == int64_t{7}) && al_truthy(xav_mir_ev_elem_p(al_nth(int64_t{6}, fent))))) &&
    al_is_str(al_nth(int64_t{0}, fent)) &&
    al_truthy(fixnump(al_nth(int64_t{1}, fent))) &&
    al_truthy(fixnump(al_nth(int64_t{2}, fent))) &&
    al_is_pair(al_nth(int64_t{4}, fent)))) {
    return std::make_tuple(false, "malformed AArch64 MIR function entry shape", int64_t{0});
  } else {
    const auto fn_name = al_nth(int64_t{0}, fent);
    const auto insts = al_nth(int64_t{4}, fent);
    const auto jtbls = al_if((flen >= int64_t{6}), [&]() { return al_nth(int64_t{5}, fent); }, [&]() { return nullptr; });
    const auto n = xav_list_len(insts);
    if (n <= int64_t{0}) {
      return std::make_tuple(false, al_cat(fn_name, ": empty or dotted AArch64 instruction list"), int64_t{0});
    } else {
      const auto imap = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{0}, cfg); }, [&]() { return al_vec_from_list(insts); });
      const auto i0 = al_at_c<0>(imap);
      const auto has_align = (al_is_pair(i0) && al_eq(al_head(i0), al_sym("align32")) && (n > int64_t{1}));
      const auto entry_ins = al_if(al_truthy(has_align), [&]() { return al_at_c<1>(imap); }, [&]() { return i0; });
      if (!(al_is_pair(entry_ins) &&
        al_eq(al_head(entry_ins), al_sym("lbl")) &&
        al_equal(al_nth(int64_t{1}, entry_ins), fn_name))) {
        return std::make_tuple(false, al_cat(fn_name, ": AArch64 function must start with (lbl \"", fn_name, "\")"), int64_t{0});
      } else {
        const auto allow_priv = ((al_len(ctx) > int64_t{11}) && (!al_is_null(al_at_c<11>(ctx))));
        const auto pe = [&]() -> AlVal {
          if (al_is_pair(cfg) && (!al_truthy(allow_priv))) {
            return "";
          } else {
            return xav_a64_precheck_loop_opts(
              imap,
              int64_t{0},
              n,
              false,
              fn_name,
              strict_p,
              al_truthy(allow_priv)
            );
          }
        }();
        if (!(al_equal(pe, ""))) {
          return std::make_tuple(false, pe, int64_t{0});
        } else {
          const auto ix = [&]() -> AlVal {
            if (al_is_pair(cfg)) {
              return nullptr;
            } else {
              return xav_a64_index_loop(
                insts,
                int64_t{0},
                int64_t{0},
                int64_t{0},
                false,
                {},
                AlMap{},
                AlMap{}
              );
            }
          }();
          const auto bmap = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{1}, cfg); }, [&]() { return al_vec_from_list(al_nth(int64_t{0}, ix)); });
          const auto l2b = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{3}, cfg); }, [&]() { return al_nth(int64_t{1}, ix); });
          const auto llbls = al_if(al_is_pair(cfg), [&]() { return al_nth(int64_t{7}, cfg); }, [&]() { return al_nth(int64_t{2}, ix); });
          const auto nb = al_len(bmap);
          const auto jtbl_m = xav_a64_build_jtbl_map(jtbls, {});
          const auto env_p = xav_a64_env_fn_p(fn_name, fn_entries);
          const auto t2_pm = al_at_c<5>(ctx);
          const auto ecd = ((al_truthy(env_p) ? int64_t{523520} : int64_t{524032}) | al_if(((!al_is_null(t2_pm)) && al_has(t2_pm, fn_name)), [&]() { return (int64_t{255} & (al_get(t2_pm, fn_name) ^ int64_t{255})); }, [&]() { return int64_t{0}; }));
          const auto est0 = [&]() -> AlVal {
            if (al_truthy(env_p)) {
              return xav_a64_st_set_bit(
                xav_a64_st_set_bit(xav_a64_entry_st(), int64_t{11}, xav_bit(int64_t{9})),
                int64_t{30},
                int64_t{288230376151711744LL}
              );
            } else {
              return xav_a64_entry_st();
            }
          }();
          const auto in_map = al_put(AlMap{}, int64_t{0}, xav_a64_st_set_bit(est0, int64_t{33}, ecd));
          const auto mv_en = al_if(al_is_pair(cfg), [&]() { return al_has(al_at_c<2>(al_at_c<4>(ctx)), fn_name); }, [&]() { return xav_a64_fn_reads_mv_p(imap, int64_t{0}, n); });
          const auto mv_wr = (al_is_pair(cfg) ? al_has(al_at_c<0>(al_at_c<4>(ctx)), fn_name) : true);
          const auto [ok, msg] = xav_a64_wl_loop(
            std::vector<AlVal>{int64_t{0}},
            in_map,
            bmap,
            imap,
            l2b,
            llbls,
            jtbl_m,
            fn_entries,
            strict_p,
            fn_name,
            int64_t{0},
            al_fx_add(int64_t{256}, al_fx_mul(nb, int64_t{32})),
            xav_t2_fn_in_bytes(fent, lmod),
            std::vector<AlVal>{
              al_at_c<0>(ctx),
              al_at_c<1>(ctx),
              al_at_c<2>(ctx),
              imap,
              al_at_c<4>(ctx),
              t2_pm,
              al_map_get_or(al_at_c<1>(ctx), fn_name, int64_t{1}),
              mv_en,
              mv_wr,
              al_at_c<9>(ctx),
              al_has(al_at_c<10>(ctx), fn_name),
              allow_priv,
            }
          );
          const auto [ok1, msg1] = [&]() -> std::tuple<AlVal, AlVal> {
            if (al_truthy(ok)) {
              return xav_a64_csp_check(fent, imap, cfg, lmod);
            } else {
              return std::make_tuple(ok, msg);
            }
          }();
          return std::make_tuple(al_truthy(ok1), msg1, n);
        }
      }
    }
  }
}

/// Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
/// that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
/// record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
/// CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
// local
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t> xav_a64_verify_fns_loop(auto fents, XaiStrSet fn_entries, bool strict_p, AlMap roots, AlMap cfgm, std::vector<AlVal> ctx, int64_t nf, int64_t ni, auto lmod) {
  if (al_is_null(fents)) {
    return std::make_tuple(true, "OK", nf, ni);
  } else {
    const auto [ok, msg, cnt] = xav_a64_verify_fn_cfg(
      al_head(fents),
      fn_entries,
      strict_p,
      al_if((al_is_pair(al_head(fents)) && al_is_str(al_nth(int64_t{0}, al_head(fents)))), [&]() { return al_map_get_or(cfgm, al_nth(int64_t{0}, al_head(fents)), nullptr); }, [&]() { return nullptr; }),
      lmod,
      ctx
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(false, msg, nf, ni);
    } else if ((al_len(roots) > int64_t{0}) &&
      al_is_str(al_map_get_or(roots, al_nth(int64_t{0}, al_head(fents)), nullptr))) {
      return std::make_tuple(false, al_cat(al_nth(int64_t{0}, al_head(fents)), al_get(roots, al_nth(int64_t{0}, al_head(fents)))), nf, ni);
    } else if ((al_len(roots) > int64_t{0}) && al_has(roots, al_nth(int64_t{0}, al_head(fents)))) {
      const auto fn = al_nth(int64_t{0}, al_head(fents));
      const auto rv = al_get(roots, fn);
      return std::make_tuple(false, [&]() -> AlVal {
        if (al_truthy(xav_env_ext_entry_p(fn))) {
          return al_cat(fn, ": externally callable entry reads x9 as its closure environment on entry;", " another unit can enter it without a verified environment");
        } else if (al_eq(rv, al_sym("wp-top"))) {
          return al_cat(fn, ": top-level function reads x9 as its closure environment on entry;", " the host enters it through its static closure record");
        } else {
          return al_cat(fn, ": root entrypoint reads x9 as its closure environment on entry, but no", " verified caller in this dump passes it one (no function that does not read x9 itself reaches it", " through direct transfers or entry addresses)");
        }
      }(), nf, ni);
    } else {
      return xav_a64_verify_fns_loop(
        al_tail(fents),
        fn_entries,
        strict_p,
        roots,
        cfgm,
        ctx,
        al_fx_add(nf, int64_t{1}),
        al_fx_add(ni, cnt),
        lmod
      );
    }
  }
}

/// Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence).
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_a64_verify_form_rt(auto form, std::vector<AlVal> rt_tbls) {
  if (!(al_is_pair(xav_mir_dump_root_of(form, "a64")) &&
    al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "a64"), form)) &&
    al_is_str(al_nth(int64_t{1}, form)))) {
    return std::make_tuple(false, "malformed xa-air-a64-mir-dump root form", int64_t{0}, int64_t{0}, int64_t{0});
  } else if (al_is_null(al_nth(int64_t{2}, form)) &&
    al_is_null(al_nth(int64_t{3}, form)) &&
    al_is_null(al_nth(int64_t{4}, form))) {
    return std::make_tuple(false, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", int64_t{0}, int64_t{0}, int64_t{0});
  } else if (al_equal(al_nth(int64_t{1}, xav_mir_dump_root_of(form, "a64")), int64_t{1}) &&
    (!al_truthy(xav_a64_csp_legacy_p(rt_tbls)))) {
    return std::make_tuple(false, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", int64_t{0}, int64_t{0}, int64_t{0});
  } else if (!(al_is_null(xav_mir_dump_form_ev_err(form, "a64")))) {
    return std::make_tuple(false, al_cat("[", al_nth(int64_t{1}, form), " A64-MIR] ", al_str(xav_mir_dump_form_ev_err(form, "a64"))), int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto mode = al_nth(int64_t{1}, form);
    const auto hmod = al_nth(int64_t{2}, form);
    const auto lmod = al_nth(int64_t{3}, form);
    const auto mir_fns = al_nth(int64_t{4}, form);
    const auto strict_p = xav_rt_strict_unpriv_p(rt_tbls);
    const auto allow_priv = xav_rt_allow_priv_isa_p(rt_tbls);
    const auto [ok_h, msg_h, nf_h] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
      if (al_is_null(hmod)) {
        return std::make_tuple(true, "OK", int64_t{0});
      } else {
        return xav_air_verify_mod_opts(hmod, al_is_null(mir_fns));
      }
    }();
    if (al_is_null(ok_h)) {
      return std::make_tuple(false, al_cat("[", mode, " AIR-H] ", msg_h), int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto [ok_l, msg_l, nf_l] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(lmod)) {
          return std::make_tuple(true, "OK", int64_t{0});
        } else {
          return xav_air_verify_mod_opts(lmod, al_is_null(mir_fns));
        }
      }();
      if (al_is_null(ok_l)) {
        return std::make_tuple(false, al_cat("[", mode, " AIR-L] ", msg_l), nf_h, int64_t{0}, int64_t{0});
      } else if ((!al_is_null(mir_fns)) && (xav_list_len(mir_fns) < int64_t{0})) {
        return std::make_tuple(false, al_cat("[", mode, " A64-MIR] malformed mir-fns list"), al_fx_add(nf_h, nf_l), int64_t{0}, int64_t{0});
      } else if (al_is_null(mir_fns)) {
        return std::make_tuple(true, "OK", al_fx_add(nf_h, nf_l), int64_t{0}, int64_t{0});
      } else {
        const auto dup = al_or(
          xav_a64_dup_entry_err(mir_fns, AlMap{}, al_equal(mode, "a64-alien-s")),
          [&]() -> AlVal {
            return al_if(((!al_truthy(strict_p)) && ((!al_is_null(hmod)) || (!al_is_null(lmod)))), [&]() { return xav_a64_check_unpriv_d4a_fns(mir_fns); }, [&]() { return nullptr; });
          }
        );
        if (!al_is_null(dup)) {
          return std::make_tuple(false, al_cat("[", mode, " A64-MIR] ", dup), al_fx_add(nf_h, nf_l), int64_t{0}, int64_t{0});
        } else {
          const auto [cfgs, env1, added] = xav_a64_env_cfgs(
            mir_fns,
            xav_a64_collect_entries(mir_fns, AlMap{}),
            al_and(strict_p, [&]() -> AlVal { return (!al_truthy(allow_priv)); })
          );
          const auto entries = al_if((al_len(added) == int64_t{0}), [&]() { return env1; }, [&]() { return xav_a64_env_fix_rounds(cfgs, env1, added, int64_t{63}); });
          const auto [roots, am] = xav_a64_alloc_roots_am(
            cfgs,
            entries,
            xav_a64_env_extents(cfgs, entries, AlMap{}),
            strict_p,
            xav_a64_env_roots(cfgs, entries, strict_p)
          );
          const auto cfgm = xav_list_fold(
            [=](AlMap acc, auto c) -> AlMap {
              if (al_is_pair(al_tail(c))) {
                return al_put(acc, al_head(c), al_tail(c));
              } else {
                return acc;
              }
            },
            AlMap{},
            cfgs
          );
          const auto am1 = [&]() -> AlVal {
            if (al_is_null(am) &&
              al_truthy(xav_list_fold(
                [=](bool acc, auto c) -> bool {
                  return (acc ||
                    (al_is_pair(al_tail(c)) &&
                      al_truthy(xav_a64_any_in_set_p(al_nth(int64_t{6}, al_tail(c)), cfgm))));
                },
                nullptr,
                cfgs
              ))) {
              return xav_a64_arg_masks(cfgs);
            } else {
              return am;
            }
          }();
          const auto mv_sets = xav_a64_build_mv_sets(cfgs, cfgm);
          const auto v2_p = al_equal(al_nth(int64_t{1}, xav_mir_dump_root_of(form, "a64")), int64_t{2});
          const auto [rmv_m, t2_pm] = xav_t2_a64_air_maps(mir_fns, lmod);
          const auto sa_info = xav_a64_build_sa_ret(cfgs, cfgm, mv_sets, rmv_m, mir_fns, lmod);
          const auto ctx = std::vector<AlVal>{
            am1,
            rmv_m,
            cfgm,
            nullptr,
            mv_sets,
            t2_pm,
            int64_t{1},
            nullptr,
            nullptr,
            sa_info,
            xav_t2_raw_mv_set(mir_fns, lmod),
            allow_priv,
          };
          const auto [ok_m, msg_m, mf, mi] = xav_a64_verify_fns_loop(
            mir_fns,
            entries,
            al_truthy(strict_p),
            roots,
            cfgm,
            ctx,
            int64_t{0},
            int64_t{0},
            xav_a64_csp_prep_form(form, lmod, mir_fns, rt_tbls)
          );
          if (!al_truthy(ok_m)) {
            return std::make_tuple(false, xav_a64_mir_fail_msg(mir_fns, lmod, v2_p, mode, msg_m), al_fx_add(nf_h, nf_l), mf, mi);
          } else {
            const auto [ok_t2, msg_t2] = xav_a64_tier2_verify_mod(mir_fns, lmod, v2_p);
            if (!al_truthy(ok_t2)) {
              return std::make_tuple(false, al_cat("[", mode, " A64-MIR-T2] ", msg_t2), al_fx_add(nf_h, nf_l), mf, mi);
            } else {
              const auto [ok_gc, msg_gc] = xav_a64_gc_r14_verify_mod(mir_fns, lmod, cfgm, xav_rt_strict_noalloc_set());
              if (!al_truthy(ok_gc)) {
                return std::make_tuple(false, al_cat("[", mode, " A64-MIR-GC] ", msg_gc), al_fx_add(nf_h, nf_l), mf, mi);
              } else {
                return std::make_tuple(true, "OK", al_fx_add(nf_h, nf_l), mf, mi);
              }
            }
          }
        }
      }
    }
  }
}

/// Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_a64_verify_air_file_rt(std::string air_path, std::vector<AlVal> rt_tbls) {
  if (!al_truthy(xav_file_exists_p(air_path))) {
    return std::make_tuple(false, al_cat("AIR file not found: ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto rf = al_try([=]() -> std::string {
      return al_read_file(air_path);
    });
    if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
      return std::make_tuple(false, al_cat("AIR read error in ", air_path, ": ", al_str(al_at_c<1>(rf))), int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto pr = al_try_parse_lisp(al_at_c<1>(rf));
      if (!(al_is_vec(pr) && al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return std::make_tuple(false, al_cat("AIR parse error in ", air_path, ": ", al_str(al_at_c<1>(pr))), int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        const auto forms = al_at_c<1>(pr);
        if (al_is_null(forms)) {
          return std::make_tuple(false, al_cat("empty AIR file: ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
        } else if (!al_is_null(al_tail(forms))) {
          return std::make_tuple(false, al_cat("unexpected top-level forms after the AIR dump in ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
        } else if (al_is_pair(xav_mir_dump_root_of(al_head(forms), "a64"))) {
          return xav_a64_verify_form_rt(al_head(forms), rt_tbls);
        } else {
          return xav_verify_air_forms_rt(forms, rt_tbls, air_path);
        }
      }
    }
  }
}

/// Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_a64_verify_lisp_rt(std::string comp, std::string lisp_path, std::string td, std::string tag, bool o2, std::vector<AlVal> rt_tbls) {
  const auto ap = xav_path_join(td, al_cat(tag, ".a64dump"));
  const auto fn_name = (o2 ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-a64-mir-to");
  const auto [ok_d, msg_d] = xav_run_cmd(
    al_list(comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap),
    al_cat("dump-a64 ", tag)
  );
  if (al_is_null(ok_d)) {
    return std::make_tuple(false, msg_d, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    return xav_a64_verify_air_file_rt(ap, rt_tbls);
  }
}

/// Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR.
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_a64_verify_s_lisp_rt(std::string comp, std::string s_path, std::string td, std::string tag, std::vector<AlVal> rt_tbls) {
  const auto ap = xav_path_join(td, al_cat(tag, ".a64sdump"));
  const auto [ok_d, msg_d] = xav_run_cmd(
    al_list(
      comp,
      "--call",
      "xa-dump-air-a64-s-mir-to",
      "--aln-file-arg",
      s_path,
      "--arg",
      ap
    ),
    al_cat("dump-a64-s ", tag)
  );
  if (al_is_null(ok_d)) {
    return std::make_tuple(false, msg_d, int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    return xav_a64_verify_air_file_rt(ap, rt_tbls);
  }
}

/// CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`.
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xav_a64_run_file_mode(XaiCfgMap cfg, std::string td, auto t0) {
  const auto comp = al_get(cfg, "compiler");
  const auto lp = al_get(cfg, "file");
  const auto lbl = xav_file_label(cfg);
  if (!al_truthy(xav_file_exists_p(lp))) {
    return xav_finish(td, t0, nullptr, al_cat("source file not found: ", lp));
  } else {
    const auto rt_tbls = xav_make_rt_tables_opts(al_get(cfg, "strict-unpriv"));
    const auto [ok1, m1, af1, mf1, mi1] = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o1", false, rt_tbls);
    if (al_is_null(ok1)) {
      return xav_finish(td, t0, nullptr, al_cat(lbl, " (AArch64 -O1): ", m1));
    } else {
      const auto [ok2, m2, af2, mf2, mi2] = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o2", true, rt_tbls);
      if (al_is_null(ok2)) {
        return xav_finish(td, t0, nullptr, al_cat(lbl, " (AArch64 -O2): ", m2));
      } else {
        return xav_finish(
          td,
          t0,
          true,
          al_cat("file=", lbl, " a64-o1(air_fns=", al_str(af1), ",mir_fns=", al_str(mf1), ",mir_insts=", al_str(mi1), ")", " a64-o2(air_fns=", al_str(af2), ",mir_fns=", al_str(mf2), ",mir_insts=", al_str(mi2), ")")
        );
      }
    }
  }
}

